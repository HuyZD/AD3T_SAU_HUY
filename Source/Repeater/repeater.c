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
#include <errno.h>
#include "ics.h"
#include "tbl.h"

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

/* =========================================================
 * Map dummy/test values to Shared Memory for SAU.
 * ========================================================= */
void dummy_sau(void)
{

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

	}
    /* =========================================================
     * SAU MAIN - HARDCODE TEST DATA FOR ALL 4 BANDS
     *
     * band_index: 0=700M, 1=800M, 2=1.9G, 3=2.1G
     * sb_index:   0=SB0, 1=SB1, 2=SB2
     * ========================================================= */
    {
        int band_index;
        int sb_index;
        int max_sb;
        int mno_index;

        for (band_index = 0; band_index < MAX_BAND; band_index++)
        {
            /* Band common status */
            rpt_sau->controls[0].band_use[band_index] = 1;
            rpt_sau->controls[0].dl_alc_on_off[band_index] = 1;
            rpt_sau->controls[0].ul_alc_on_off[band_index] = 1;
            rpt_sau->controls[0].ul_sleep_onoff[band_index] = 1;
            rpt_sau->controls[0].ul_sleep_level[band_index] = -10;
            rpt_sau->controls[0].shutdown_on_off[band_index] = 0;

            /* Select number of Sub-Bands */
            if (band_index < 2)
                max_sb = 3;     /* 700M, 800M */
            else
                max_sb = 6;     /* 1.9G, 2.1G */

            for (sb_index = 0; sb_index < max_sb; sb_index++)
            {
                /* DOWNLINK */
                rpt_sau->controls[0].dl_input_power[band_index][sb_index]
                    = -30 - (band_index * 5) - (sb_index * 2);
                rpt_sau->controls[0].dl_output_power[band_index][sb_index]
                    = 20 + (band_index * 2) + sb_index;
                rpt_sau->controls[0].dl_gain[band_index][sb_index]
                    = 50 + (band_index * 2) + sb_index;
                rpt_sau->controls[0].dl_att2[band_index][sb_index]
                    = 10 + band_index + sb_index;
                rpt_sau->controls[0].dl_alc_level[band_index][sb_index] = -5;
                rpt_sau->controls[0].dl_alc_offset[band_index][sb_index]
                    = 2 + sb_index;
                rpt_sau->controls[0].dl_path_on_off[band_index][sb_index] = 1;
                rpt_sau->controls[0].dl_amp_on_off[band_index][sb_index] = 1;
                rpt_sau->controls[0].dl_isolation[band_index][sb_index]
                    = 30 + band_index + sb_index;

                /* UPLINK */
                rpt_sau->controls[0].ul_input_power[band_index][sb_index]
                    = -35 - (band_index * 5) - (sb_index * 2);
                rpt_sau->controls[0].ul_output_power[band_index][sb_index]
                    = 18 + (band_index * 2) + sb_index;
                rpt_sau->controls[0].ul_gain[band_index][sb_index]
                    = 53 + (band_index * 2) + sb_index;
                rpt_sau->controls[0].ul_att[band_index][sb_index]
                    = 12 + band_index + sb_index;
                rpt_sau->controls[0].ul_alc_level[band_index][sb_index] = -5;
                rpt_sau->controls[0].ul_alc_offset[band_index][sb_index]
                    = 2 + sb_index;
                rpt_sau->controls[0].ul_agc_on_off[band_index][sb_index] = 1;
                rpt_sau->controls[0].ul_agc_offset[band_index][sb_index]
                    = 1 + sb_index;
                rpt_sau->controls[0].ul_pam_on_off[band_index][sb_index] = 1;
                rpt_sau->controls[0].ul_amp_on_off[band_index][sb_index] = 1;
            }
        }

        /*
         * bw is declared bw[MAX_MNO][MAX_SB], not
         * bw[MAX_BAND][MAX_SB]. Set valid MNO rows only.
         * Existing test value 1 displays as 10MHz in the WebUI.
         */
        for (mno_index = 0; mno_index < MAX_MNO; mno_index++)
        {
            for (sb_index = 0; sb_index < 3; sb_index++)
            {
                rpt_sau->controls[0].bw[mno_index][sb_index] = 1;
            }
        }
    }

}



/* =========================================================
 * Map dummy/test values to Shared Memory for DAU.
 * ========================================================= */
void dummy_dau(void)
{
    int dau_index;
    int band_index;
    int sb_index;
    int sb_count;

    if (rpt_dau == NULL)
    {
        printf("[ERROR] DAU Shared Memory is NULL!\n");
        return;
    }

    /* =========================================================
     * DAU HARDCODE TEST DATA
     *
     * DAU:
     *   0 = DAU 1
     *   1 = DAU 2
     *   2 = DAU 3
     *
     * BAND:
     *   0 = 700M
     *   1 = 800M
     *   2 = 1.9G
     *   3 = 2.1G
     *
     * SERVICE BLOCK:
     *   700M / 800M : SB1 ~ SB3
     *   1.9G / 2.1G : SB1 ~ SB6
     * ========================================================= */

    for (dau_index = 0; dau_index < MAX_DAU; dau_index++)
    {
        /* =====================================================
         * 1. DAU INFORMATION
         * ===================================================== */

        snprintf((char *)rpt_dau->controls[dau_index].repeater_model_name,
                 sizeof(rpt_dau->controls[dau_index].repeater_model_name),
                 "%s", "AD3T-DAU");

        snprintf((char *)rpt_dau->controls[dau_index].repeater_type,
                 sizeof(rpt_dau->controls[dau_index].repeater_type),
                 "%s", "DAU");

        snprintf((char *)rpt_dau->controls[dau_index].repeater_maker,
                 sizeof(rpt_dau->controls[dau_index].repeater_maker),
                 "%s", "AEROLINKA");

        snprintf((char *)rpt_dau->controls[dau_index].serial_number_sn,
                 sizeof(rpt_dau->controls[dau_index].serial_number_sn),
                 "DAU 2026-%02d", dau_index + 1);

        rpt_dau->controls[dau_index].repeater_id[0] = 0;
        rpt_dau->controls[dau_index].repeater_id[1] = dau_index + 1;

        rpt_dau->controls[dau_index].id = dau_index + 1;

        rpt_dau->controls[dau_index].boot_initialization = 1;
        rpt_dau->controls[dau_index].is_booted = 1;

        /* Firmware Version: 1.0 */
        rpt_dau->controls[dau_index].firmware_version[0] = 1;
        rpt_dau->controls[dau_index].firmware_version[1] = 0;

        /* FPGA Version: 1.0 */
        rpt_dau->controls[dau_index].fpga_version[0] = 1;
        rpt_dau->controls[dau_index].fpga_version[1] = 0;

        /* Temperature */
        rpt_dau->controls[dau_index].temperature = 35 + dau_index;


        /* =====================================================
         * 2. COMMON CONTROL / CONFIGURATION
         * ===================================================== */

        /* Alarm and IR Control */
        rpt_dau->controls[dau_index].alarm_duration = 10;
        rpt_dau->controls[dau_index].ir_pwm = 100;
        rpt_dau->controls[dau_index].ir_sel = 1;
        rpt_dau->controls[dau_index].ir_txcount = 100;
        rpt_dau->controls[dau_index].ir_rxcount = 95;

        /* Temperature */
        rpt_dau->controls[dau_index].temp_high = 60;
        rpt_dau->controls[dau_index].temp_offset = 2;
        rpt_dau->controls[dau_index].high_temperature_alarm = 0;

        /* AGS Attenuation */
        rpt_dau->controls[dau_index].dl_ags_low_att_ags_1_700_800_ags_atten = 5;
        rpt_dau->controls[dau_index].dl_ags_high_att_ags_2_ags_1_1900_2100_ags_atten = 8;

        /* UL Output Power - Lowband / Highband */
        rpt_dau->controls[dau_index].ul_output_power_lowband = 20 + dau_index;
        rpt_dau->controls[dau_index].ul_output_power_highband = 22 + dau_index;

        /* ADC */
        rpt_dau->controls[dau_index].ul_800m_adc = 1200;
        rpt_dau->controls[dau_index].ul_2100m_adc = 1300;
        rpt_dau->controls[dau_index].dc_det_adc = 1500;

        /* Alarm Status */
        rpt_dau->controls[dau_index].plmn_fail_alarm = 0;
        rpt_dau->controls[dau_index].ask_fail_alarm = 0;
        rpt_dau->controls[dau_index].cable_loss_alarm = 0;
        rpt_dau->controls[dau_index].dc_low_alarm = 0;

        /* LED Test: Disabled */
        rpt_dau->controls[dau_index].led_test = 0;


        /* =====================================================
         * 3. LED STATUS
         * ===================================================== */

        for (sb_index = 0; sb_index < 8; sb_index++)
        {
            rpt_dau->controls[dau_index].led_status[sb_index] = 1;
        }


        /* =====================================================
         * 4. FOUR BAND PARAMETERS
         * ===================================================== */

        for (band_index = 0; band_index < MAX_BAND; band_index++)
        {
            /* Band Use */
            rpt_dau->controls[dau_index].band_use[band_index] = 1;

            /* -------------------------------------------------
             * DOWNLINK
             * ------------------------------------------------- */

            /* DL Input Power */
            rpt_dau->controls[dau_index].dl_input_power[band_index]
                = -30 - (band_index * 5) - dau_index;

            /* DL ALC Level */
            rpt_dau->controls[dau_index].dl_alc_level[band_index] = -5;

            /* DL ALC Offset */
            rpt_dau->controls[dau_index].dl_alc_offset[band_index]
                = 2 + band_index;

            /* DL ALC On/Off */
            rpt_dau->controls[dau_index].dl_alc_on_off[band_index] = 1;

            /* DL AMP On/Off */
            rpt_dau->controls[dau_index].dl_amp_on_off[band_index] = 1;

            /* DL SYS ATT */
            rpt_dau->controls[dau_index].dl_att[band_index]
                = 10 + band_index;

            /* DL ATT Offset */
            rpt_dau->controls[dau_index].dl_att_offset[band_index]
                = 3 + band_index;

            /* DL Temperature ATT */
            rpt_dau->controls[dau_index].dl_temp_att[band_index]
                = 1 + band_index;

            /* DL Input Low Level */
            rpt_dau->controls[dau_index].dl_input_low_level[band_index] = -50;

            /* DL Input Low Alarm */
            rpt_dau->controls[dau_index].dl_input_low_alarm[band_index] = 0;


            /* -------------------------------------------------
             * UPLINK
             * ------------------------------------------------- */

            /* UL Output Power */
            rpt_dau->controls[dau_index].ul_output_power[band_index]
                = 18 + (band_index * 2) + dau_index;

            /* UL AGC On/Off */
            rpt_dau->controls[dau_index].ul_agc_on_off[band_index] = 1;

            /* UL AGC Offset */
            rpt_dau->controls[dau_index].ul_agc_offset[band_index]
                = 1 + band_index;

            /* UL AMP On/Off */
            rpt_dau->controls[dau_index].ul_amp_on_off[band_index] = 1;
        }


        /* =====================================================
         * 5. UL ATT / UL ATT OFFSET / UL TEMP ATT
         *
         * Index:
         *   0 = 700M
         *   1 = 800M
         *   2 = 1.9G
         *   3 = 2.1G
         *   4 = Reserved (B13)
         * ===================================================== */

        /* UL ATT */
        rpt_dau->controls[dau_index].ul_att[0] = 12;
        rpt_dau->controls[dau_index].ul_att[1] = 13;
        rpt_dau->controls[dau_index].ul_att[2] = 14;
        rpt_dau->controls[dau_index].ul_att[3] = 15;
        rpt_dau->controls[dau_index].ul_att[4] = 0;

        /* UL ATT Offset */
        rpt_dau->controls[dau_index].ul_att_offset[0] = 4;
        rpt_dau->controls[dau_index].ul_att_offset[1] = 5;
        rpt_dau->controls[dau_index].ul_att_offset[2] = 6;
        rpt_dau->controls[dau_index].ul_att_offset[3] = 7;
        rpt_dau->controls[dau_index].ul_att_offset[4] = 0;

        /* UL Temperature ATT */
        rpt_dau->controls[dau_index].ul_temp_att[0] = 2;
        rpt_dau->controls[dau_index].ul_temp_att[1] = 3;
        rpt_dau->controls[dau_index].ul_temp_att[2] = 4;
        rpt_dau->controls[dau_index].ul_temp_att[3] = 5;
        rpt_dau->controls[dau_index].ul_temp_att[4] = 0;

        /* DL ATT Offset - 4 System Bands + Reserved */
        rpt_dau->controls[dau_index].dl_att_offset[4] = 0;


        /* =====================================================
         * 6. BAND SELECT - BAND INFO
         * ===================================================== */

        for (band_index = 0; band_index < MAX_BAND; band_index++)
        {
            /* 700M / 800M: 3 SB
             * 1.9G / 2.1G: 6 SB
             */
            sb_count = (band_index < 2) ? 3 : 6;

            /* Manual Scan */
            rpt_dau->band_info[dau_index].manual_scan_on_off[band_index] = 1;

            /* LTE / NR Scan Progress */
            rpt_dau->band_info[dau_index].lte_progress[band_index] = 100;
            rpt_dau->band_info[dau_index].nr_progress[band_index] = 100;

            for (sb_index = 0; sb_index < sb_count; sb_index++)
            {
                /* MNO */
                rpt_dau->band_info[dau_index].mno_carrier[band_index][sb_index]
                    = (sb_index % 4) + 1;

                rpt_dau->band_info[dau_index].mno_location[band_index][sb_index] = 1;

                /* PLMN */
                rpt_dau->band_info[dau_index].mcc_mnc[band_index][sb_index]
                    = 310410;

                /* EARFCN */
                rpt_dau->band_info[dau_index].earfcn[band_index][sb_index]
                    = 1000 + (band_index * 100) + sb_index;

                /* Frequency */
                rpt_dau->band_info[dau_index].freq[band_index][sb_index]
                    = 700000 + (band_index * 100000) + (sb_index * 100);

                /* RAT */
                rpt_dau->band_info[dau_index].rat[band_index][sb_index] = 4;

                /* PCI */
                rpt_dau->band_info[dau_index].pci[band_index][sb_index]
                    = 100 + (band_index * 10) + sb_index;

                /* gNBID / eNBID */
                rpt_dau->band_info[dau_index].gnbid_enbid[band_index][sb_index]
                    = 10000 + (band_index * 100) + sb_index;

                /* SS-RSRP */
                rpt_dau->band_info[dau_index].rsrp[band_index][sb_index]
                    = -80 - sb_index;

                /* SS-RSRQ */
                rpt_dau->band_info[dau_index].rsrq[band_index][sb_index]
                    = -10 - sb_index;

                /* SS-SINR */
                rpt_dau->band_info[dau_index].snnr[band_index][sb_index]
                    = 20 - sb_index;

                /* BW / RBs */
                rpt_dau->band_info[dau_index].bw_rbs[band_index][sb_index] = 50;

                /* Enable */
				rpt_dau->band_info[dau_index].bw_rbs[band_index][sb_index] = 1;

            }
        }

        /* Scan Mode */
        rpt_dau->band_info[dau_index].scan_mode = 1;
    }
}



/* =========================================================
 * Map dummy/test values to Shared Memory for MU.
 *
 * MU index:
 *   0 = MU Primary
 *   1 = MU Secondary 1
 *   2 = MU Secondary 2
 *   3 = MU Secondary 3
 *   4 = MU Secondary 4
 *
 * Only initialize MU-level data.
 * RU individual data is handled separately.
 * ========================================================= */

void dummy_mu(void)
{
    int mu_index;
    int led_index;
    int ru_index;

    if (rpt_mu == NULL)
        return;

    for (mu_index = 0; mu_index < MAX_MU; mu_index++)
    {
        /* =====================================================
         * 1. MU MAIN - COMMON
         * ===================================================== */

        /* MU Information */

        /* Firmware Version */
        rpt_mu->controls[mu_index].firmware_version[0] = 1;
        rpt_mu->controls[mu_index].firmware_version[1] = 0;

        /* FPGA Version */
        rpt_mu->controls[mu_index].fpga_version[0] = 1;
        rpt_mu->controls[mu_index].fpga_version[1] = 0;

        /* Serial Number */
        snprintf((char *)rpt_mu->controls[mu_index].serial_number_sn,
                 sizeof(rpt_mu->controls[mu_index].serial_number_sn),
                 "MU-2026-%02d", mu_index + 1);

        /* Temperature */
        rpt_mu->controls[mu_index].temperature[0] = 0;
        rpt_mu->controls[mu_index].temperature[1] = 35 + mu_index;


        /* Branch / Alarm Summary */

        /* Branch Status */
        rpt_mu->controls[mu_index].br1_onoff = 1;
        rpt_mu->controls[mu_index].br2_onoff = 1;
        rpt_mu->controls[mu_index].br3_onoff = 1;
        rpt_mu->controls[mu_index].br4_onoff = 1;

        /* RU Count per Branch */
        rpt_mu->controls[mu_index].number_of_br1 = 4;
        rpt_mu->controls[mu_index].number_of_br2 = 4;
        rpt_mu->controls[mu_index].number_of_br3 = 4;
        rpt_mu->controls[mu_index].number_of_br4 = 4;

        /* Total RU */
        rpt_mu->controls[mu_index].number_of_rus = 16;

        /* RU Alarm Count */
        rpt_mu->controls[mu_index].number_of_rus_alarm = 0;


        /* =====================================================
         * 2. MU MAIN - OFFSET
         * ===================================================== */

        /* Communication / Offset */

        /* TR PWM */
        rpt_mu->controls[mu_index].tr_pwm = 100;

        /* IR PWM BR1 ~ BR4 */
        rpt_mu->controls[mu_index].ir_pwm_br1 = 100;
        rpt_mu->controls[mu_index].ir_pwm_br2 = 110;
        rpt_mu->controls[mu_index].ir_pwm_br3 = 120;
        rpt_mu->controls[mu_index].ir_pwm_br4 = 130;

        /* Alarm Duration */
        rpt_mu->controls[mu_index].alarm_duration = 13;

        /* Temperature Offset */
        rpt_mu->controls[mu_index].temp_offset = 45;

        /* Temperature High Limit */
        rpt_mu->controls[mu_index].temp_high = 60;

        /* Boot Initialization */
        rpt_mu->controls[mu_index].boot_initialization = 1;


        /* LED Status */

        for (led_index = 0; led_index < 20; led_index++)
        {
            rpt_mu->controls[mu_index].led_status[led_index] = 1;
        }

        /* LED Test */
        rpt_mu->controls[mu_index].led_test = 0;


        /* Status / Diagnostics */

        /* PSU Status */
        rpt_mu->controls[mu_index].psu_status = 1;

        /* TR Tx Count */
        rpt_mu->controls[mu_index].tr_txcount = 100;

        /* TR Rx Count */
        rpt_mu->controls[mu_index].tr_rxcount = 95;


        /* =====================================================
         * 3. RU CONNECTION STATE
         * ===================================================== */

        /* 4 bytes: Dummy - all bits set */
        rpt_mu->controls[mu_index].ru_connection_state[0] = 0xFF;
        rpt_mu->controls[mu_index].ru_connection_state[1] = 0xFF;
        rpt_mu->controls[mu_index].ru_connection_state[2] = 0xFF;
        rpt_mu->controls[mu_index].ru_connection_state[3] = 0xFF;


        /* =====================================================
         * 4. RU LINK FAIL
         * ===================================================== */

        /* 0: No link failure */

        /* BR1 */
        rpt_mu->controls[mu_index].ru1_1_link_fail = 1;
        rpt_mu->controls[mu_index].ru1_2_link_fail = 1;
        rpt_mu->controls[mu_index].ru1_3_link_fail = 1;
        rpt_mu->controls[mu_index].ru1_4_link_fail = 1;

        /* BR2 */
        rpt_mu->controls[mu_index].ru2_1_link_fail = 1;
        rpt_mu->controls[mu_index].ru2_2_link_fail = 1;
        rpt_mu->controls[mu_index].ru2_3_link_fail = 1;
        rpt_mu->controls[mu_index].ru2_4_link_fail = 1;

        /* BR3 */
        rpt_mu->controls[mu_index].ru3_1_link_fail = 1;
        rpt_mu->controls[mu_index].ru3_2_link_fail = 1;
        rpt_mu->controls[mu_index].ru3_3_link_fail = 1;
        rpt_mu->controls[mu_index].ru3_4_link_fail = 1;

        /* BR4 */
        rpt_mu->controls[mu_index].ru4_1_link_fail = 1;
        rpt_mu->controls[mu_index].ru4_2_link_fail = 1;
        rpt_mu->controls[mu_index].ru4_3_link_fail = 1;
        rpt_mu->controls[mu_index].ru4_4_link_fail = 1;


        /* =====================================================
         * 5. RU ISOLATION
         * ===================================================== */

        /* 16 RUs x 2 bytes = 32 bytes */
        for (ru_index = 0; ru_index < MAX_RU_PER_MU; ru_index++)
        {
            rpt_mu->controls[mu_index].ru_isolation[ru_index] = 50;
        }
    }
}

/* =========================================================
 * Map dummy/test values to Shared Memory for RU.
 *
 * Maximum capacity:
 *   5 MUs x 16 RUs = 80 RUs
 *
 * RU index:
 *   rpt_ru->controls[mu_index][ru_index]
 *
 * Band index:
 *   0 = 700M
 *   1 = 800M
 *   2 = 1.7G
 *   3 = 2.1G
 * ========================================================= */
void dummy_ru(void)
{
    int mu_index;
    int ru_index;
    int band;

    if (rpt_ru == NULL)
        return;

    for (mu_index = 0; mu_index < MAX_MU; mu_index++)
    {
        for (ru_index = 0; ru_index < MAX_RU_PER_MU; ru_index++)
        {
            /* =====================================================
             * 1. RU MAIN - COMMON
             * ===================================================== */

            /* -----------------------------------------------------
             * RU Information
             * ----------------------------------------------------- */

            /* Firmware Version */
            rpt_ru->controls[mu_index][ru_index].firmware_version[0] = 1;
            rpt_ru->controls[mu_index][ru_index].firmware_version[1] = 0;

            /* FPGA Version */
            rpt_ru->controls[mu_index][ru_index].fpga_version[0] = 1;
            rpt_ru->controls[mu_index][ru_index].fpga_version[1] = 0;

            /* Serial Number */
            snprintf(
                (char *)rpt_ru->controls[mu_index][ru_index].serial_number_sn,
                sizeof(rpt_ru->controls[mu_index][ru_index].serial_number_sn),
                "RU-%d-%02d",
                mu_index + 1,
                ru_index + 1
            );

            /* RU ID */
            rpt_ru->controls[mu_index][ru_index].ru_id = ru_index + 1;

            /* Temperature */
            rpt_ru->controls[mu_index][ru_index].temperature = 35 + ru_index % 5;


            /* -----------------------------------------------------
             * Band Information
             * 700M / 800M / 1.7G / 2.1G
             * ----------------------------------------------------- */

            for (band = 0; band < MAX_BAND; band++)
            {
                /* Output Power */
                rpt_ru->controls[mu_index][ru_index].dl_output_power[band]
                    = 20 + band;

                /* DL AMP */
                rpt_ru->controls[mu_index][ru_index].dl_amp_onoff[band] = 1;

                /* UL AMP */
                rpt_ru->controls[mu_index][ru_index].ul_amp_onoff[band] = 1;

                /* Band Use */
                rpt_ru->controls[mu_index][ru_index].band_use[band] = 1;
            }


            /* -----------------------------------------------------
             * Low / High
             * ----------------------------------------------------- */

            /* AGS ATT */
            rpt_ru->controls[mu_index][ru_index].dl_ags_att_lowband = 5;
            rpt_ru->controls[mu_index][ru_index].dl_ags_att_highband = 10;

            /* AGS Level */
            rpt_ru->controls[mu_index][ru_index].ags_level_lowband = 20;
            rpt_ru->controls[mu_index][ru_index].ags_level_highband = 25;

            /* Output Power Offset */
            rpt_ru->controls[mu_index][ru_index].dl_output_power_offset_lowband = 2;
            rpt_ru->controls[mu_index][ru_index].dl_output_power_offset_highband = 3;

            /* Gain Offset */
            rpt_ru->controls[mu_index][ru_index].dl_att_gain_offset_lowband = 1;
            rpt_ru->controls[mu_index][ru_index].ul_att_gain_offset_highband = 1;

            /* DL ADC */
            rpt_ru->controls[mu_index][ru_index].dl_adc_lowband = 100;
            rpt_ru->controls[mu_index][ru_index].dl_adc_highband = 120;


            /* -----------------------------------------------------
             * Status
             * ----------------------------------------------------- */

            /* Topology */
            rpt_ru->controls[mu_index][ru_index].topology_set = 1;

            /* AGS On/Off */
            rpt_ru->controls[mu_index][ru_index].ags_onoff = 1;

            /* AGS Status */
            rpt_ru->controls[mu_index][ru_index].ags_status = 1;

            /* IR Link:
             * 0 = No link failure
             */
            rpt_ru->controls[mu_index][ru_index].ir_link_fail_alarm = 0;

            /* Temperature Alarm:
             * 0 = No alarm
             */
            rpt_ru->controls[mu_index][ru_index].high_temperature_alarm = 0;


            /* -----------------------------------------------------
             * Diagnostics
             * ----------------------------------------------------- */

            /* Distance */
            rpt_ru->controls[mu_index][ru_index].distance = 10 + ru_index;

            /* DC DET ADC */
            rpt_ru->controls[mu_index][ru_index].dc_det_adc = 100;

            /* TR Tx Count */
            rpt_ru->controls[mu_index][ru_index].tr_txcount = 100;

            /* TR Rx Count */
            rpt_ru->controls[mu_index][ru_index].tr_rxcount = 95;

            /* IR Tx Count */
            rpt_ru->controls[mu_index][ru_index].ir_txcount = 100;

            /* IR Rx Count */
            rpt_ru->controls[mu_index][ru_index].ir_rxcount = 95;


            /* =====================================================
             * 2. RU MAIN - OFFSET
             * ===================================================== */

            /* -----------------------------------------------------
             * Communication / Offset
             * ----------------------------------------------------- */

            /* TR PWM */
            rpt_ru->controls[mu_index][ru_index].tr_pwm[0] = 0;
            rpt_ru->controls[mu_index][ru_index].tr_pwm[1] = 100;

            /* IR PWM */
            rpt_ru->controls[mu_index][ru_index].ir_pwm[0] = 0;
            rpt_ru->controls[mu_index][ru_index].ir_pwm[1] = 100;

            /* AGS ATT Low / High */
            rpt_ru->controls[mu_index][ru_index].dl_ags_att_lowband = 5;
            rpt_ru->controls[mu_index][ru_index].dl_ags_att_highband = 10;

            /* Output Power Offset Low / High */
            rpt_ru->controls[mu_index][ru_index].dl_output_power_offset_lowband = 2;
            rpt_ru->controls[mu_index][ru_index].dl_output_power_offset_highband = 3;

            /* Gain Offset Low / High */
            rpt_ru->controls[mu_index][ru_index].dl_att_gain_offset_lowband = 1;
            rpt_ru->controls[mu_index][ru_index].ul_att_gain_offset_highband = 1;

            /* Boot Initialization */
            rpt_ru->controls[mu_index][ru_index].boot_initialization = 1;

            /* Temperature High Limit */
            rpt_ru->controls[mu_index][ru_index].temp_high = 60;

            /* Temperature Offset */
            rpt_ru->controls[mu_index][ru_index].temp_offset = 2;

            /* Alarm Duration */
            rpt_ru->controls[mu_index][ru_index].alarm_duration = 10;


            /* -----------------------------------------------------
             * LED / Status
             * ----------------------------------------------------- */

            /* Alarm LED / LED Status */
            rpt_ru->controls[mu_index][ru_index].led_status = 1;

            /* LED Test */
            rpt_ru->controls[mu_index][ru_index].led_test = 0;
        }
    }
}


/* =========================================================
 * Map dummy/test values to Shared Memory.
 * This function is called periodically by the repeater task.
 * ========================================================= */
void run_repeater(void)
{
	dummy_sau();
	dummy_dau();
	dummy_mu();
	dummy_ru();
}

/* =========================================================
 * Repeater task: update Shared Memory every second.
 * ========================================================= */

void *repeater()
{
	while (1) {
		run_repeater();
        sleep(1); //1s
	}
}

void init_repeater(void)
{
	pthread_t p_thread;
	char msg[] = "Repeater thread";

    /* Create / Attach 5 Shared Memory regions */
    if (openSharedDeviceMem() < 0) {
        printf("[ERROR] Open Shared Memory failed!\n");
        return;
    }

    /* Initialize TOPOLOGY */
    memset(rpt_topology, 0, sizeof(*rpt_topology));

    // /* Initialize DAU: 3 devices */
    // memset(rpt_dau, 0, sizeof(*rpt_dau));

    // /* Initialize SAU: 5 devices */
    // memset(rpt_sau, 0, sizeof(*rpt_sau));

    // /* Initialize MU: 5 devices */
    // memset(rpt_mu, 0, sizeof(*rpt_mu));

    // /* Initialize RU: 5 MUs x 16 RUs */
    // memset(rpt_ru, 0, sizeof(*rpt_ru));

    memset(rpt_topology, 0, sizeof(*rpt_topology));

	if (0 != pthread_create(&p_thread, NULL, repeater, (void *)msg)) {
		printf("repeater thread create fail! \n");
		exit(1);
	}

	printf("repeater thread start... \n");	
	pthread_detach(p_thread);

}