
#if 1
////////////////////////////
#include "quectel_cm_mgr.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/prctl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <errno.h>
#include <dirent.h>   // /proc 스캔용

static pid_t g_cm_pid = -1;
static char  g_iface[32] = "wwan0";

static int wait_path_exists(const char *path, int secs) {
	int i;
    for (i=0; i<secs; ++i) {
        if (access(path, F_OK) == 0) return 0;
        sleep(1);
    }
    return -1;
}
static int wait_netif_exists(const char *ifname, int secs) {
    char p[128]; snprintf(p, sizeof(p), "/sys/class/net/%s", ifname);
    return wait_path_exists(p, secs);
}

static void _stop_now(void) {
	int i;

    if (g_cm_pid <= 0) return;
    kill(g_cm_pid, SIGTERM);
    // 최대 2초 대기
    for (i=0; i<20; ++i) {
        int st; pid_t r = waitpid(g_cm_pid, &st, WNOHANG);
        if (r == g_cm_pid) { g_cm_pid = -1; return; }
        usleep(100*1000);
    }
    kill(g_cm_pid, SIGKILL);
    waitpid(g_cm_pid, NULL, 0);
    g_cm_pid = -1;
}
static void _atexit_cleanup(void){ _stop_now(); }

static void _sig_handler(int sig){
    _stop_now();
    _exit(128+sig);
}

void qcm_install_exit_hooks(void){
    atexit(_atexit_cleanup);
    signal(SIGTERM, _sig_handler);
    signal(SIGINT,  _sig_handler);
}

static int find_quectel_cm_pid(pid_t *out_pid) {
    DIR *dp;
    struct dirent *de;
    char path[64];
    char buf[256];
    FILE *fp;
    long pid;

    dp = opendir("/proc");
    if (!dp) return 0;

    while ((de = readdir(dp)) != NULL) {
        char *endptr;
        pid = strtol(de->d_name, &endptr, 10);
        if (*endptr != '\0') continue;  // 숫자 PID만

        // 우선 /proc/PID/comm 확인 (프로그램명)
        snprintf(path, sizeof(path), "/proc/%ld/comm", pid);
        fp = fopen(path, "r");
        if (fp) {
            if (fgets(buf, sizeof(buf), fp)) {
                size_t n = strcspn(buf, "\n");
                buf[n] = '\0';
                if (strcmp(buf, "quectel-CM") == 0) {
                    if (out_pid) *out_pid = (pid_t)pid;
                    fclose(fp);
                    closedir(dp);
                    return 1;
                }
            }
            fclose(fp);
        }

        // 보조: /proc/PID/cmdline에 "quectel-CM" 포함 여부
        snprintf(path, sizeof(path), "/proc/%ld/cmdline", pid);
        fp = fopen(path, "r");
        if (fp) {
            if (fgets(buf, sizeof(buf), fp)) {
                if (strstr(buf, "quectel-CM") != NULL) {
                    if (out_pid) *out_pid = (pid_t)pid;
                    fclose(fp);
                    closedir(dp);
                    return 1;
                }
            }
            fclose(fp);
        }
    }

    closedir(dp);
    return 0;
}

// quectel-CM 실행 (APN/USER/PASS/AUTH/PDP 개별 인자 전달)
int qcm_start_ex(const char *cm_path,
                 const char *apn, const char *user, const char *pass, int auth,
                 const char *iface, int wait_dev_secs,
                 qcm_pdp_type_t pdp_type)
{
    pid_t other = -1;
    pid_t pid;
    int fd, nullfd;
    char *argv[20];
    int n;

    if (!cm_path || !iface) { errno = EINVAL; return -1; }
    strncpy(g_iface, iface, sizeof(g_iface)-1);
    g_iface[sizeof(g_iface)-1] = '\0';

    // 이미 우리가 띄운 인스턴스가 있으면 재시작 안 함
    if (g_cm_pid > 0) return 0;

    // 외부에서 quectel-CM가 떠 있으면 건너뜀 (/proc 스캔 함수는 기존 그대로 사용)
    if (find_quectel_cm_pid(&other)) {
        g_cm_pid = -1;  // 외부 프로세스
        return 0;
    }

    // 디바이스 등장 대기
    if (wait_path_exists("/dev/cdc-wdm0", wait_dev_secs) != 0)
        fprintf(stderr, "WARN: /dev/cdc-wdm0 not found after %d s\n", wait_dev_secs);
    if (wait_netif_exists(g_iface, wait_dev_secs) != 0)
        fprintf(stderr, "WARN: iface %s not found after %d s\n", g_iface, wait_dev_secs);

    pid = fork();
    if (pid < 0) return -1;
    if (pid == 0) {
        // 자식: 부모 종료 시 SIGTERM 전달
        prctl(PR_SET_PDEATHSIG, SIGTERM);
        setsid();

		// ★ 여기 추가
		setenv("PATH", "/sbin:/bin:/usr/sbin:/usr/bin", 1);

        // 로그 리다이렉션
        //fd = open("/var/log/quectel-CM.log", O_WRONLY|O_CREAT|O_APPEND, 0644);
        fd = open("/dev/null", O_WRONLY);
        if (fd >= 0) {
        	dup2(fd, 1); 
        	dup2(fd, 2); 
        	if (fd > 2) 
        		close(fd);
        }
        
        nullfd = open("/dev/null", O_RDONLY);
        if (nullfd >= 0) {
        	dup2(nullfd, 0); 
        	if (nullfd > 2) 
        		close(nullfd); 
        }

        // argv 구성: -s apn [user pass auth]
        n = 0;
        argv[n++] = (char*)"quectel-CM";

        if (apn && apn[0]) {
            // quectel-CM은 -s 뒤에 공백으로 구분된 인자들을 받습니다.
            // 예: -s apn user pass auth
            char auth_buf[8];
            snprintf(auth_buf, sizeof(auth_buf), "%d", auth);

            argv[n++] = (char*)"-s";
            argv[n++] = (char*)apn;                       // APN
            if (user && user[0]) argv[n++] = (char*)user; // USER (옵션)
            if (pass && pass[0]) argv[n++] = (char*)pass; // PASS (옵션)
            if ((user && user[0]) || (pass && pass[0])) {
                // USER/PASS를 쓴다면 AUTH도 같이 넘겨주는 편이 안전
                argv[n++] = auth_buf;                     // AUTH (문자열)
            }
        }
        else {
            // apn이 비었으면 -s 생략 → 모뎀 저장 프로파일 사용
        }

        // PDP 타입 → quectel-CM 플래그 매핑
        if (pdp_type == PDP_IP)        argv[n++] = (char*)"-4"; // IPv4-only
        else if (pdp_type == PDP_IPV6) argv[n++] = (char*)"-6"; // IPv6-only
        // PDP_IPV4V6면(듀얼) 추가 플래그 없음

        argv[n++] = (char*)"-i"; argv[n++] = (char*)g_iface;
        argv[n++] = (char*)"-v";
        argv[n]   = NULL;

        execv(cm_path, argv);
        _exit(127); // exec 실패
    }

    g_cm_pid = pid;
    return 0;
}

void qcm_stop(void){
    _stop_now();
}
#endif
////////////////////////////