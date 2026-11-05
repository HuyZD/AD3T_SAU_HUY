#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>
#include <string.h>
#include <pthread.h>
#include <termios.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <ifaddrs.h>
#include <signal.h>
#include <dirent.h>

#include "repeater.h"
 
#define SHMKEY_SAU	        2222
#define SHMKEY_DAU	        3333
#define SHMKEY_MU	        4444
#define SHMKEY_RU	        5555
#define SHMKEY_TOPOLOGY	    6666


/* =========================================================
 * Shared Memory Pointers
 * ========================================================= */
ad3t_topology *rpt_topology = NULL;
dau_struct *rpt_dau = NULL;
sau_struct *rpt_sau = NULL;
mu_struct *rpt_mu = NULL;
ru_struct *rpt_ru = NULL;

/*
 * SAU repeater structure variable acquisition function
 */
sau_struct  *getRptDev_Sau(void)
{	
	return rpt_sau;
}

/*
 * DAU repeater structure variable acquisition function
 */
dau_struct  *getRptDev_Dau(void)
{	
	return rpt_dau;
}

/*
 * MU repeater structure variable acquisition function
 */
mu_struct  *getRptDev_Mu(void)
{	
	return rpt_mu;
}

/*
 * RU repeater structure variable acquisition function
 */
ru_struct  *getRptDev_Ru(void)
{	
	return rpt_ru;
}

/*
 * Topolory repeater structure variable acquisition function
 */
ad3t_topology  *getRptDev_Top(void)
{	
	return rpt_topology;
}

/* =========================================================
 * Internal Function:
 * Create or attach one Shared Memory region
 * ========================================================= */
static int attachSharedMemory(
    key_t key,
    size_t shm_size,
    int *shmid,
    void **shm_ptr)
{
    struct shmid_ds shm_info;

    if (shmid == NULL || shm_ptr == NULL || shm_size == 0) {
        fprintf(stderr, "Invalid Shared Memory parameters.\n");
        return -1;
    }

    *shmid = -1;
    *shm_ptr = NULL;

    /* Create Shared Memory if it does not exist */
    *shmid = shmget(key, shm_size, IPC_CREAT | 0666);

    if (*shmid < 0) {
        fprintf(stderr,
                "shmget failed: Key=%d, Error=%s\n",
                (int)key, strerror(errno));
        return -1;
    }

    /* Get Shared Memory information */
    if (shmctl(*shmid, IPC_STAT, &shm_info) < 0) {
        fprintf(stderr,
                "shmctl IPC_STAT failed: Key=%d, Error=%s\n",
                (int)key, strerror(errno));
        return -1;
    }

    /* Check Shared Memory size */
    if (shm_info.shm_segsz != shm_size) {
        fprintf(stderr,
                "Shared Memory size mismatch!\n"
                "  Key      : %d\n"
                "  Existing : %lu bytes\n"
                "  Expected : %lu bytes\n",
                (int)key,
                (unsigned long)shm_info.shm_segsz,
                (unsigned long)shm_size);

        return -1;
    }

    /* Attach Shared Memory */
    *shm_ptr = shmat(*shmid, NULL, 0);

    if (*shm_ptr == (void *)-1) {
        *shm_ptr = NULL;

        fprintf(stderr,
                "shmat failed: Key=%d, Error=%s\n",
                (int)key, strerror(errno));

        return -1;
    }

    printf("Shared Memory attached successfully:\n");
    printf("  Key  : %d\n", (int)key);
    printf("  ID   : %d\n", *shmid);
    printf("  Size : %lu bytes\n",
           (unsigned long)shm_size);

    return 0;
}

/* =========================================================
 * Close all 5 Shared Memory regions
 * ========================================================= */
void closeSharedDeviceMem(void)
{
    int ret;

    printf("\n");
    printf("========================================\n");
    printf(" Closing AD3T Shared Memory\n");
    printf("========================================\n");

    /* 1. TOPOLOGY */
    if (rpt_topology != NULL) {
        ret = shmdt((void *)rpt_topology);

        if (ret < 0) {
            perror("[SHM] Detach TOPOLOGY failed");
        } else {
            printf("[SHM] TOPOLOGY detached successfully.\n");
        }

        rpt_topology = NULL;
    }


    /* 2. DAU */
    if (rpt_dau != NULL) {
        ret = shmdt((void *)rpt_dau);

        if (ret < 0) {
            perror("[SHM] Detach DAU failed");
        } else {
            printf("[SHM] DAU detached successfully.\n");
        }

        rpt_dau = NULL;
    }


    /* 3. SAU */
    if (rpt_sau != NULL) {
        ret = shmdt((void *)rpt_sau);

        if (ret < 0) {
            perror("[SHM] Detach SAU failed");
        } else {
            printf("[SHM] SAU detached successfully.\n");
        }

        rpt_sau = NULL;
    }


    /* 4. MU */
    if (rpt_mu != NULL) {
        ret = shmdt((void *)rpt_mu);

        if (ret < 0) {
            perror("[SHM] Detach MU failed");
        } else {
            printf("[SHM] MU detached successfully.\n");
        }

        rpt_mu = NULL;
    }


    /* 5. RU */
    if (rpt_ru != NULL) {
        ret = shmdt((void *)rpt_ru);

        if (ret < 0) {
            perror("[SHM] Detach RU failed");
        } else {
            printf("[SHM] RU detached successfully.\n");
        }

        rpt_ru = NULL;
    }


    printf("----------------------------------------\n");
    printf("[SHM] All Shared Memory pointers cleared.\n");
    printf("========================================\n");
}

/* =========================================================
 * Open all 5 Shared Memory regions
 * ========================================================= */
int openSharedDeviceMem(void)
{
    /* =========================================================
    * Shared Memory IDs
    * ========================================================= */
    int shm_id_topology = -1;
    int shm_id_dau      = -1;
    int shm_id_sau      = -1;
    int shm_id_mu       = -1;
    int shm_id_ru       = -1;

    printf("\n");
    printf("========================================\n");
    printf(" Opening AD3T Shared Memory\n");
    printf("========================================\n");

    /* 1. TOPOLOGY Shared Memory */
    if (attachSharedMemory(
            SHMKEY_TOPOLOGY,
            sizeof(ad3t_topology),
            &shm_id_topology,
            (void **)&rpt_topology) < 0) {
        goto ERROR;
    }

    /* 2. DAU Shared Memory */
    if (attachSharedMemory(
            SHMKEY_DAU,
            sizeof(dau_struct),
            &shm_id_dau,
            (void **)&rpt_dau) < 0) {
        goto ERROR;
    }

    /* 3. SAU Shared Memory */
    if (attachSharedMemory(
            SHMKEY_SAU,
            sizeof(sau_struct),
            &shm_id_sau,
            (void **)&rpt_sau) < 0) {
        goto ERROR;
    }

    /* 4. MU Shared Memory */
    if (attachSharedMemory(
            SHMKEY_MU,
            sizeof(mu_status_control_t) * MAX_MU,
            &shm_id_mu,
            (void **)&rpt_mu) < 0) {
        goto ERROR;
    }

    /* 5. RU Shared Memory */
    if (attachSharedMemory(
            SHMKEY_RU,
            sizeof(ru_status_control_t) *
                MAX_MU *
                MAX_RU_PER_MU,
            &shm_id_ru,
            (void **)&rpt_ru) < 0) {
        goto ERROR;
    }

    printf("\n");
    printf("========================================\n");
    printf(" All 5 Shared Memory regions attached\n");
    printf(" successfully.\n");
    printf("========================================\n");

    return 0;

ERROR:
    fprintf(stderr,
            "\nFailed to open AD3T Shared Memory.\n");

    closeSharedDeviceMem();
    return -1;
}


void init_repeater(void)
{
    /* Create / Attach 5 Shared Memory regions */
    if (openSharedDeviceMem() < 0) {
        printf("[ERROR] Open Shared Memory failed!\n");
        return;
    }

    /* Initialize TOPOLOGY */
    memset(rpt_topology, 0, sizeof(*rpt_topology));

    /* Initialize DAU: 3 devices */
    memset(rpt_dau, 0, sizeof(*rpt_dau));

    /* Initialize SAU: 5 devices */
    memset(rpt_sau, 0, sizeof(*rpt_sau));

    /* Initialize MU: 5 devices */
    memset(rpt_mu, 0, sizeof(*rpt_mu));

    /* Initialize RU: 5 MUs x 16 RUs */
    memset(rpt_ru, 0, sizeof(*rpt_ru));

    memset(rpt_topology, 1, sizeof(*rpt_topology));
    rpt_topology->dau[0] = 0;
    rpt_topology->dau[1] = 0;

    
    snprintf(rpt_sau->controls[0].serial_number_sn, sizeof(rpt_sau->controls[0].serial_number_sn), "%s", "SAU 2026");

}