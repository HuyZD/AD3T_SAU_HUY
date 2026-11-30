#ifndef _ics_h
#define _ics_h

#include "stddefs.h"   

//extern void closeMemDevFd(void);

#define BASE_REG_D		(0x48000000)
#define BASE_REG_U		(0x48000040)
#define SYSBIT_SIZE 	(0x100000)

#define MU_LVL					0x3C
#define MU_CFG					0x44

#define LTE_ADC_PWR				0x18

//#define SLEEP_PERIOD			0x04

#define LTE_SLEEP_PERIOD		0x04//	0x1E

#define NUMB_SB					4

//#define DL						0
//#define UL						1

#define LTE_VERSION				0x00
#define LTE_CONFIG1				0x02
#define LTE_CONFIG2				0x04
#define LTE_CONFIG3				0x06
#define LTE_DELAY1				0x08
#define LTE_DELAY2				0x0A
#define	FA_THR_LVL				0x0C

#define LTE_AGC_SETP			0x18
#define LTE_ILC_TGET			0x3C

#define LMS_TGET				0x1C
#define LMS_STEP				0x1E

#define LTE_ALC_SETP			0x10

#define LTE_USR_GAIN			0x20
#define LTE_ATT_GAIN			0x22
#define LTE_ALC_GAIN			0x24
#define LTE_LIM_GAIN			0x26
#define LTE_MAN_GAIN			0x28
#define LTE_REF_GAIN			0x2A
#define LTE_TMP_ATT				0x3A

#define LTE_LIM_SETP			0x3C
#define LTE_ILC_GAIN			0x0A
#define LTE_ILC_TATT			0x3A
#define LTE_ILC_XTH				0x1C

#define LTE_IF_NCO				0x40

#define LTE_DDC_PWR				0x00
#define LTE_DDC_PK				0x04
#define LTE_LMS_PWR				0x08
#define LTE_LMS_PK				0x0C
#define LTE_ATT_PWR				0x10
#define LTE_ATT_PK				0x14
#define LTE_ALC_PWR				0x18
#define LTE_ALC_PK				0x1C
#define LTE_LIM_PWR				0x20
#define LTE_LIM_PK				0x24
#define LTE_AGC_PWR				0x28
#define LTE_AGC_PK				0x2C
#define LTE_ERR_PWR				0x20
#define LTE_FBK_PWR				0x28
#define LTE_FBK_PK				0x2C

#define ICS_ON      			0x0001		//
#define AGC_ON      			0x0002		//
#define ALC_ON      			0x0004		//
#define DAC_ON      			0x0008		//
#define LTE_MASK				0x0010		//
#define LPC_ON      			0x0080		//
#define FA_MODE      			0x0100		//
#define ILC_ON      			0x0200		//

struct band_info {
	int 	index;
	char	*band;
	char	type;
	char	*desc;
	ushort	firsel;
	uchar	fa;
	uchar	nco;
	char	*rname; /*repater struct name*/
};

struct lte_struct {
	/* Public Parameter */
    char 				*bd_name;					/* band name : BAND_FB18, */
    char 				*sb_name;					/* service block name : SB0,SB1,SB2 */
    unsigned char		bd_id;
    unsigned char		sb_id;
    unsigned char 		supported;					/* '1'->FPGA가 지원, '0'->지원하지 않음.*/

    short				alc_gain[2];
    short				man_gain[2];
    short				ref_gain[2];
                    	
	short				ddc_pwr[2];
	short				lms_pwr[2];
	short				att_pwr[2];
	short				alc_pwr[2];
	short				usr_pwr[2];
	short				lim_pwr[2];
                    	
	short				ddc_pk[2];
	short				lms_pk[2];
	short				att_pk[2];
	short				alc_pk[2];
	short				usr_pk[2];
	short				lim_pk[2];
                    	
	short				iso[2];
	short				papr[2];

	/* */
	unsigned char		alc_onoff[2];
	unsigned char		agc_onoff[2];
		            	
    short	    		att_gain[2];
    short	    		alc_setp[2];
    short	    		agc_setp[2];
    short	    		ilc_tget[2];
    short	    		lim_setp[2];
    short	    		usr_gain[2];
    short	    		ilc_xth[2];
                    	
    short	    		delay[4];
    short	    		delay1;
    short	    		delay2;
                    	
    short	    		lms_tget_def;
    short	    		lms_tget_run;
    short	    		lms_step_def;
    short	    		lms_step_run;
    short	    		lpc_step_def;
    short	    		lpc_step_run;
    short	    		lms_tget[2];
    short	    		lms_step[2];
    short	    		lpc_step[2];

	unsigned char		bwsel;

	unsigned char		numb_tap;
	unsigned char		unit_tap;

	/* LTE Public Parameter */
    char 				*lte_name;

    unsigned int    	lte_reg_base[2];
    unsigned int    	lte_reg_size;
                    	
    unsigned int    	lte_pwr_base[2];
    unsigned int    	lte_pwr_size;
                    	
    unsigned int    	coe_reg_base[2]; 
    unsigned int    	coe_reg_size;

    unsigned int    	lte_nco_base;
    unsigned int    	lte_nco_size;

#if !CONFIG_PSR_LTE
	unsigned int		*reg_VirtAddr[2];
#else
	//unsigned int		*virt_addr; //challi                    	
#endif	
	unsigned char		nco_type;
	unsigned char		fir_type;
	int					fco;

	unsigned char		dac_on;
	unsigned short		lte_mask;

	struct band_info 	band_info;

////////20250926
	short				AdjPwr[2];
    short				ilc_gain[2];

	unsigned int    	ics_reg_base;
};


/*
 */
//typedef struct {
struct lte_info {
	unsigned char		alc_onoff[2];
	unsigned char		agc_onoff[2];
		            	
    short	    		att_gain[2];
    short	    		alc_setp[2];
    short	    		agc_setp[2];
    short	    		lim_setp[2];
    short	    		usr_gain[2];
                    	
    short	    		delay1;
    short	    		delay2;
                    	
	unsigned char		bwsel;
	                	
	unsigned char		nco_type;
	unsigned char		fir_type;
	int					fco;
                    	
	unsigned char		dac_on;
	unsigned short		lte_mask;
};

extern void init_ics(void);

/* LTE Handle */
extern struct lte_struct *getLteDev(int band, int sb);

/* Power Monitor */
extern short cal_power(int val);
//extern short cal_iso(int val1,int val2);
//extern short cal_papr(int peak,int mean);

extern int getLteAdcPwr(uchar path);

extern int getLteDdcPwr(struct lte_struct *pdev, uchar path);
extern int getLteLmsPwr(struct lte_struct *pdev, uchar path);
extern int getLteAttPwr(struct lte_struct *pdev, uchar path);
extern int getLteUsrPwr(struct lte_struct *pdev, uchar path);
extern int getLteAlcPwr(struct lte_struct *pdev, uchar path);
extern int getLteLimPwr(struct lte_struct *pdev, uchar path);
extern int getLteDucPwr(struct lte_struct *pdev, uchar path);
extern int getLteSetPwr(struct lte_struct *pdev, uchar path);
extern int getLteFbkPwr(struct lte_struct *pdev, uchar path);

extern int getLteDdcPk(struct lte_struct *pdev, uchar path);
extern int getLteLmsPk(struct lte_struct *pdev, uchar path);
extern int getLteAttPk(struct lte_struct *pdev, uchar path);
extern int getLteUsrPk(struct lte_struct *pdev, uchar path);
extern int getLteAlcPk(struct lte_struct *pdev, uchar path);
extern int getLteLimPk(struct lte_struct *pdev, uchar path);
extern int getLteDucPk(struct lte_struct *pdev, uchar path);
extern int getLteSetPk(struct lte_struct *pdev, uchar path);
extern int getLteFbkPk(struct lte_struct *pdev, uchar path);

/* Gain & Setp */
extern void setLteManSetp(struct lte_struct *pdev, uchar path, short set);
extern void setLteRefSetp(struct lte_struct *pdev, uchar path, short set);
extern void setLteUsrGain(struct lte_struct *pdev, uchar path, short gain);
extern void setLteTmpAtt (struct lte_struct *pdev, uchar path, short gain);

extern int getLteAlcSetp(struct lte_struct *pdev, uchar path);
extern int getLteManSetp(struct lte_struct *pdev, uchar path);
extern int getLteRefSetp(struct lte_struct *pdev, uchar path);
extern int getLteAlcGain(struct lte_struct *pdev, uchar path);
extern int getLteManGain(struct lte_struct *pdev, uchar path);
extern int getLteRefGain(struct lte_struct *pdev, uchar path);
extern int getLteAttGain(struct lte_struct *pdev, uchar path);
extern int getLteUsrGain(struct lte_struct *pdev, uchar path);
extern int getLteTmpGain(struct lte_struct *pdev, uchar path);
extern int getLteLimGain(struct lte_struct *pdev, uchar path);

extern void setLteDacOnOff(struct lte_struct *pdev, uchar path, uchar onoff);
extern unsigned char getLteDacOnOff(struct lte_struct *pdev, uchar path);

extern void confFwdIcsOn(unsigned char onoff);
extern void confRvsIcsOn(unsigned char onoff);

/* ILC */
extern void setIlcOnOff(struct lte_struct *pdev, uchar path, int onoff);
extern void setLteIlcXth(struct lte_struct *pdev, uchar path, short gain);
extern int getLteIlcXth(struct lte_struct *pdev, uchar path);
extern int getLteIlcGain(struct lte_struct *pdev, uchar path);
extern int getLteIlcTatt(struct lte_struct *pdev, uchar path);
extern void setLteIlcTget(struct lte_struct *pdev, uchar path, short set);
extern int getLteIlcSetp(struct lte_struct *pdev, uchar path);

/* FA Alloc & Sleep */
extern void setLteFaMode(struct lte_struct *pdev,uchar path, int onoff);

extern void confFaAlloc(unsigned char fa_mode, unsigned char fa_stat, short fa_alloc_lvl, 
					short dnc_gain, short dnc_gain_offset, short dnc_attn);
 
/* ISO & ICS */
//extern int getLteIso(struct lte_struct *pdev, uchar path);

extern void setLteMuLvl(short lvl1, short lvl2, short lvl3);
extern void getLteMuLvl(short *lvl1, short *lvl2, short *lvl3);

extern void init_console(void);
extern void run_lte(short xth);

/* lte_cli.c */
extern void setLteFaThrLvl(struct lte_struct *pdev, uchar path, int target);
extern int getLteFaThrLvl(struct lte_struct *pdev, uchar path);

extern unsigned int getLteOffset (struct lte_struct *pdev);
extern unsigned int getLteUnitTap(struct lte_struct *pdev);
extern unsigned int getLteNumbTap(struct lte_struct *pdev);
extern unsigned int getLteNumbFa (struct lte_struct *pdev);

extern void setLteFirType(struct lte_struct *pdev, unsigned short type);
extern int getLteFirType(struct lte_struct *pdev, int *type);
extern void setNcoType(struct lte_struct *pdev, uchar type); 

extern int getNcoType(struct lte_struct *pdev);

/* LPC ���� ���� */
extern unsigned int getLpcOffset(struct lte_struct *pdev);
extern unsigned int getLpcNumbTap(struct lte_struct *pdev);
extern unsigned int getLpcUnitTap(struct lte_struct *pdev);

/* Delay ���� ���� */
extern void setLteDelay1(struct lte_struct *pdev, unsigned int delay);
extern void setLteDelay2(struct lte_struct *pdev, unsigned int delay);
extern unsigned int getLteDelay1(struct lte_struct *pdev);
extern unsigned int getLteDelay2(struct lte_struct *pdev);
extern void setFbkDelay(struct lte_struct *pdev, uchar path, unsigned int delay);
extern unsigned int getFbkDelay(struct lte_struct *pdev, uchar path);
extern void setSysDelay(struct lte_struct *pdev, uchar path, unsigned int delay);
extern unsigned int getSysDelay(struct lte_struct *pdev, uchar path);

extern void clrLteAlarm(struct lte_struct *pdev, uchar path);
extern unsigned int getLteAlarm(struct lte_struct *pdev, uchar path);

/* LED ALARM */
extern void setLteIsoLed(struct lte_struct *pdev, uchar path, unsigned short level);
//extern void setLteSleepOnOff(struct lte_struct *pdev, int onoff);

/* Sleep Mode */
extern void setLteSleepOnOff(struct lte_struct *pdev, uchar path, int onoff);
extern int getLteSleepOnOff(struct lte_struct *pdev, uchar path);
extern void setLteSleepSetup(struct lte_struct *pdev, int setup);     // s
extern void setLteSleepTurnOnOffLvl(struct lte_struct *pdev, uchar path, int target);

/* Loop Control */
extern void setLteLoop1OnOff(uchar val);
extern void setLteLoop2OnOff(uchar val);
extern void setAdcPsc(void);


/////////////////////////////////////////////////////////////////////////
//	Public ���� & �Լ�
//	������ �Ǿ� ���� �ʴ��� Body�� �ݵ�� NULL�̶� �����Ǿ�� ��. 
/////////////////////////////////////////////////////////////////////////
extern void setLteAlcSetp(struct lte_struct *pdev, uchar path, short set);
extern void setLteLimSetp(struct lte_struct *pdev, uchar path, short set);
extern void setLteAgcOnOff(struct lte_struct *pdev, uchar path, int onoff);
extern void setLteAlcOnOff(struct lte_struct *pdev, uchar path, int onoff);
extern int getLteAlcOnOff(struct lte_struct *pdev, uchar path);
extern void setLteAlcMask(struct lte_struct *pdev, uchar path, int onoff);
extern int getLteAlcMask(struct lte_struct *pdev, uchar path);
extern void setLteMask(struct lte_struct *pdev,uchar path, int onoff);
extern void setLteAttGain(struct lte_struct *pdev, uchar path, short gain);
extern void setLteFaAlloc(struct lte_struct *pdev, unsigned short set);
extern void setLteOnOff(struct lte_struct *pdev,uchar path, int onoff);
extern void setLpcOnOff(struct lte_struct *pdev,uchar path, int onoff);

extern int loadLteInfo(struct lte_struct *pdev);
extern void saveLteInfo(struct lte_struct *pdev);
extern void saveLteInfoDef(struct lte_struct *pdev);
extern void confLteSleepOn(struct lte_struct *pdev, unsigned char sleep_on, short sleep_lvl, 
					short dnc_gain, short dnc_gain_offset, short dnc_attn);

extern ushort getLteVersion(struct lte_struct *pdev);
extern uchar isLteBandAlive(struct lte_struct *pdev);
extern uchar getSbType(struct lte_struct *pdev, int *index, char **band, char *type, char **desc, ushort *firsel, uchar *fa, uchar *nco);

extern void setLpcTarget(struct lte_struct *pdev, uchar path, short set);
extern ushort getLpcTarget(struct lte_struct *pdev, uchar path);
extern void setLpcStep(struct lte_struct *pdev, uchar path, short set);
extern ushort getLpcStep(struct lte_struct *pdev, uchar path);
extern ushort getLpcStepDef(struct lte_struct *pdev);
extern ushort getLpcStepRun(struct lte_struct *pdev);

extern void setLmsTget(struct lte_struct *pdev, uchar path, short set);
extern ushort getLmsTget(struct lte_struct *pdev, uchar path);
extern void setLmsStep(struct lte_struct *pdev, uchar path, short set);
extern ushort getLmsStep(struct lte_struct *pdev, uchar path);
extern ushort getLmsTgetRun(struct lte_struct *pdev);
extern ushort getLmsTgetDef(struct lte_struct *pdev);
extern ushort getLmsStepRun(struct lte_struct *pdev);
extern ushort getLmsStepDef(struct lte_struct *pdev);

extern unsigned int getLteFaAlloc(struct lte_struct *pdev);

extern void calCoefAndUpdate(struct lte_struct *pdev, ushort fa_sel, int verbose);

extern int getLteLmsTotal(uchar path,uchar chan);
extern int getLteUsrTotal(uchar path,uchar chan);
extern int getLteIsoTotal(uchar path,uchar chan);
extern int getLtePapr(struct lte_struct *pdev, uchar path);

extern uchar getLteBandType(struct lte_struct *pdev, int *index, char **band,
						 char *type, char **desc, ushort *firsel, uchar *fa, uchar *nco, char **name);

extern void setLteFcoType(struct lte_struct *pdev, int set);
//extern short getLteFcoType(struct lte_struct *pdev);

extern int isLteSleeping(struct lte_struct *pdev);

extern int getLteSB01LimTotPwr(uchar path);
extern int getLteSB2LimTotPwr(uchar path);
extern int getLteSB3LimTotPwr(uchar path);

extern int getLteDlTotLmsPwr(uchar band);
extern int getLteUlTotLmsPwr(uchar band);
extern int getLteDlTotUsrPwr(uchar band);
extern int getLteUlTotUsrPwr(uchar band);

extern void setBandwidth(struct lte_struct *pdev, unsigned short sel);
extern void setLteNco(struct lte_struct *pdev, uchar path, int set);
extern int getTrsUsrTotPwr(struct lte_struct *pdev, uchar path);

extern void setModemResetKey(uchar onoff);

#endif
