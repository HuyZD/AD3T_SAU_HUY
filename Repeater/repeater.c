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
            sizeof(mu_struct),
            &shm_id_mu,
            (void **)&rpt_mu) < 0) {
        goto ERROR;
    }

    /* 5. RU Shared Memory */
    if (attachSharedMemory(
            SHMKEY_RU,
            sizeof(ru_struct),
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



    /* 1. SAU Information */
    snprintf(rpt_sau->controls[0].serial_number_sn, sizeof(rpt_sau->controls[0].serial_number_sn), "%s", "SAU 2026");

       /* =========================================================
     * SAU MAIN - HARDCODE TEST DATA
     * Primary SAU: controls[0]
     * ========================================================= */

    /* ---------------------------------------------------------
     * 1. SAU INFORMATION
     * --------------------------------------------------------- */

    /* Model */
    snprintf((char *)rpt_sau->controls[0].repeater_model_name,
             sizeof(rpt_sau->controls[0].repeater_model_name),
             "%s", "AD3T-SAU");

    /* Type */
    snprintf((char *)rpt_sau->controls[0].repeater_type,
             sizeof(rpt_sau->controls[0].repeater_type),
             "%s", "SAU");

    /* Maker */
    snprintf((char *)rpt_sau->controls[0].repeater_maker,
             sizeof(rpt_sau->controls[0].repeater_maker),
             "%s", "AEROLINKA");

    /* Serial Number */
    snprintf((char *)rpt_sau->controls[0].serial_number_sn,
             sizeof(rpt_sau->controls[0].serial_number_sn),
             "%s", "SAU 2026");

    /* Firmware Version */
    rpt_sau->controls[0].firmware_version[0] = 1;
    rpt_sau->controls[0].firmware_version[1] = 0;

    /* FPGA Version */
    rpt_sau->controls[0].fpga_version[0] = 1;
    rpt_sau->controls[0].fpga_version[1] = 0;


    /* ---------------------------------------------------------
     * 2. STATUS & COMMON CONTROL
     * --------------------------------------------------------- */

    /* Topology */
    rpt_sau->controls[0].topology = 1;

    /* AGS */
    rpt_sau->controls[0].ags_onoff = 1;
    rpt_sau->controls[0].ags = 1;

    /* ISO */
    rpt_sau->controls[0].iso_onoff = 1;
    rpt_sau->controls[0].iso = 1;

    /* RU Install */
    rpt_sau->controls[0].ru_install = 1;

    /* PVT */
    rpt_sau->controls[0].pvt_onoff = 1;

    /* CW */
    rpt_sau->controls[0].cw_onoff = 0;

    /* Band Scan On/Off */
    rpt_sau->controls[0].band_scan_on_off = 1;

    /* Temp High: int16_t */
    rpt_sau->controls[0].temp_high = 45;

    /* Alarm Duration: uint16_t */
    rpt_sau->controls[0].alarm_duration = 10;

    /* Total Alarm */
    rpt_sau->controls[0].total_alarm = 0x0A;


    /* ---------------------------------------------------------
     * 3. PVT PANEL
     * PVT = independent fourth protocol position [3]
     * --------------------------------------------------------- */
    {
        int band_index;

        for (band_index = 0; band_index < MAX_BAND; band_index++)
        {
            /* DL Path - PVT */
            rpt_sau->controls[0].dl_path_on_off[band_index][3] = 1;

            /* DL PAM - PVT */
            rpt_sau->controls[0].dl_amp_on_off[band_index][3] = 1;

            /* UL PAM - PVT */
            rpt_sau->controls[0].ul_pam_on_off[band_index][3] = 1;

            /* UL Amp - PVT */
            rpt_sau->controls[0].ul_amp_on_off[band_index][3] = 1;
        }
    }


	/////////////////////////////////////

    /* =========================================================
     * SAU MAIN - BAND 700M HARDCODE TEST DATA
     *
     * band_index = 0 : 700M
     * sb_index   = 0 : SB0
     * sb_index   = 1 : SB1
     * sb_index   = 2 : SB2
     * ========================================================= */
    {
        int sb_index;
        const int band_index = 0;

        /* -----------------------------------------------------
         * 1. BAND COMMON STATUS
         * ----------------------------------------------------- */

        /* Band Use */
        rpt_sau->controls[0].band_use[band_index] = 1;

        /* DL ALC On/Off - Global */
        rpt_sau->controls[0].dl_alc_on_off[band_index] = 1;

        /* UL ALC On/Off - Global */
        rpt_sau->controls[0].ul_alc_on_off[band_index] = 1;

        /* Sleep On/Off - Global */
        rpt_sau->controls[0].ul_sleep_onoff[band_index] = 0;

        /* Sleep Level - Global */
        rpt_sau->controls[0].ul_sleep_level[band_index] = -10;

        /* Shutdown - Global */
        rpt_sau->controls[0].shutdown_on_off[band_index] = 0;


        /* -----------------------------------------------------
         * 2. SB0 / SB1 / SB2
         * ----------------------------------------------------- */

        for (sb_index = 0; sb_index < 3; sb_index++)
        {
            /* ================================================
             * DOWNLINK
             * ================================================ */

            /* Input Power */
            rpt_sau->controls[0].dl_input_power[band_index][sb_index]
                = -30 - (sb_index * 2);

            /* Output Power */
            rpt_sau->controls[0].dl_output_power[band_index][sb_index]
                = 20 + sb_index;

            /* Gain */
            rpt_sau->controls[0].dl_gain[band_index][sb_index]
                = 50 + sb_index;

            /* SYS ATT / DL ATT2 */
            rpt_sau->controls[0].dl_att2[band_index][sb_index]
                = 10 + sb_index;

            /* ALC Level */
            rpt_sau->controls[0].dl_alc_level[band_index][sb_index]
                = -5;

            /* ALC Offset */
            rpt_sau->controls[0].dl_alc_offset[band_index][sb_index]
                = 2 + sb_index;

            /* Path On/Off */
            rpt_sau->controls[0].dl_path_on_off[band_index][sb_index]
                = 1;

            /* PAM On/Off (DL Amp) */
            rpt_sau->controls[0].dl_amp_on_off[band_index][sb_index]
                = 1;

            /* Isolation */
            rpt_sau->controls[0].dl_isolation[band_index][sb_index]
                = 30 + sb_index;


            /* ================================================
             * UPLINK
             * ================================================ */

            /* Input Power */
            rpt_sau->controls[0].ul_input_power[band_index][sb_index]
                = -35 - (sb_index * 2);

            /* Output Power */
            rpt_sau->controls[0].ul_output_power[band_index][sb_index]
                = 18 + sb_index;

            /* Gain */
            rpt_sau->controls[0].ul_gain[band_index][sb_index]
                = 53 + sb_index;

            /* SYS ATT / UL ATT */
            rpt_sau->controls[0].ul_att[band_index][sb_index]
                = 12 + sb_index;

            /* ALC Level */
            rpt_sau->controls[0].ul_alc_level[band_index][sb_index]
                = -5;

            /* ALC Offset */
            rpt_sau->controls[0].ul_alc_offset[band_index][sb_index]
                = 2 + sb_index;

            /* AGC On/Off */
            rpt_sau->controls[0].ul_agc_on_off[band_index][sb_index]
                = 1;

            /* AGC Offset */
            rpt_sau->controls[0].ul_agc_offset[band_index][sb_index]
                = 1 + sb_index;

            /* PAM On/Off */
            rpt_sau->controls[0].ul_pam_on_off[band_index][sb_index]
                = 1;

            /* Amp On/Off */
            rpt_sau->controls[0].ul_amp_on_off[band_index][sb_index]
                = 1;
        }
    }


}