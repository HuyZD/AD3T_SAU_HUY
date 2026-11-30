#include <sys/types.h>

// 추가: IP 모드 선택
typedef enum {
    PDP_IP = 0,       // IPv4 only  → -4
    PDP_IPV6 = 1,     // IPv6 only  → -6
    PDP_IPV4V6 = 2    // Dual-stack → no -4/-6
} qcm_pdp_type_t;

#define USBNET_TYPE		0 // 0:RMnet, 3:RNDIS

// quectel-CM 실행 (이미 실행 중이면 0 리턴)
//  - cm_path: "/usr/bin/quectel-CM"
//  - apn/user/pass/auth: "-s apn,user,pass,auth" (auth: 0 none, 1 PAP, 2 CHAP)
//  - iface: "wwan0"
//  - wait_dev_secs: /dev/cdc-wdm0, wwan0 등장 대기 (초)
int qcm_start(const char *cm_path,
              const char *apn, const char *user, const char *pass, int auth,
              const char *iface, int wait_dev_secs);

int qcm_start_ex(const char *cm_path,
              	 const char *apn, const char *user, const char *pass, int auth,
                 const char *iface, int wait_dev_secs,
                 qcm_pdp_type_t pdp_type);

// quectel-CM 정지 (SIGTERM -> 대기 -> SIGKILL)
void qcm_stop(void);

// 종료 훅 설치(atexit + SIGTERM/SIGINT 핸들러)
//  - 설치하면 펌웨어가 종료될 때 quectel-CM도 자동 종료
void qcm_install_exit_hooks(void);
