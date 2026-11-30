#ifndef _plmn_h
#define _plmn_h

#include "stddefs.h"   

extern int PLMN_LOG_DEBGUG;
struct plmn_struct {

	/* 800M */
    unsigned int    	pci;
    unsigned int    	pci_adj;
    unsigned int    	plmn_id;

	/* 1.7G */
	/* 2.1G */

    short	    		fc;
    short	    		band_sel;
    short	    		fir_sel;
    short	    		att_gain[3];

	unsigned char		alc_onoff;
    short	    		alc_setp;

	/* Public Parameter */
    unsigned int    	plmn_reg_base;
    unsigned int    	plmn_reg_size;

    unsigned int    	plmn_nco_base;
    unsigned int    	plmn_nco_size;
};

struct plmn_info {

};
/* define 4G data type*/
typedef struct 
{
    // Word 0
    unsigned int detected:1;
	unsigned int count:4;
	unsigned int rsv:27;

}lpss_t ;

typedef struct
{
    // Word 0
    unsigned int detected:1;
	unsigned int ncellid:9;
	unsigned int count:6;//4->6
	unsigned int duplexmode:1;
	unsigned int to:15;
	// unsigned int rsv:2;
}lsss_t;

typedef struct
{
    // Word 0
    unsigned int detected:1;
	unsigned int mib:24;
	unsigned int nfmod4:2;
	unsigned int ncrs_ports:3;
	unsigned int rsv:2;
	
}lbch_t;

typedef struct
{
    // Word 0
	unsigned int crs_pwr;
	unsigned int rssi;
	unsigned int ni_pwr;

}lpwr_t;

typedef struct 
{
	lsss_t	 sss;
	lbch_t	 bch;
	lpwr_t    pwr;
	short int fo;
	short int rsv;
	int idxBwMan;
	
}lcellinfo_t;

/* --- Decoded NR SIB1 Results --- */
typedef struct NR_TABLE_struct{
        char        RAT[8];
        char        NRFreqIndicator[10];
        int             centerFreq;
        char            scs[8];
        char        MCC[4];
        char        MNC[4];
        char            plmn[10];
        char        MNO_Name[20];
        int         PCI;
        int         nRBDL;
        int         gNodeB_ID;
        int         NR_ARFCN;
        short       SS_RSRP;
        short       SS_RSRQ;
        short       SS_SINR;
}NR_TABLE_t;

#define MAX_CELL 3 //Maximum 3 cells are stored
#define MAX_BW	4 // 0: 5Mhz, 1: 10Mhz, 2: 15Mhz, 3: 20Mhz
// #define MAX_BAND 3 // 0: Band 1, 1: Band 3, 2: Band 7
#define MAX_MNO 6
#define MAX_BAND 4

struct {
	short pci[MAX_CELL];//3 cell
	short rb[MAX_CELL];
	short rsrp[MAX_CELL]; 
	short rsrq[MAX_CELL];
	short rssi[MAX_CELL];
	short sinr[MAX_CELL];
	int plmnCenterFrequency[MAX_CELL];
	unsigned int plmn;
	unsigned int eNbId;
	int sss_idx[MAX_CELL];
	int sss_main_idx;
	int cell_main;
	unsigned int SubPlmn[MAX_CELL];

	int FreqOffset[3];
}finalCellInfo;



struct strFullPlmnTable {
	short pci[MAX_BAND][MAX_BW];
	short rsrp[MAX_BAND][MAX_BW];
	short rsrq[MAX_BAND][MAX_BW];
	short sinr[MAX_BAND][MAX_BW];
	short rssi[MAX_BAND][MAX_BW];
	float sinrAvg[MAX_BAND][MAX_BW];      //SINR Average value     
	unsigned int sinrSampleCount[MAX_BAND][MAX_BW];  

	int freqCenter[MAX_BAND][MAX_BW];
	unsigned int plmn[MAX_BAND][MAX_BW];
	unsigned int eNbId[MAX_BAND][MAX_BW];
	unsigned int cntMiBDetected[MAX_BAND][MAX_BW];
	unsigned int cntDciDetected[MAX_BAND][MAX_BW];
	unsigned int cntSib1Detected[MAX_BAND][MAX_BW];

	unsigned char missCount[MAX_BAND][MAX_BW]; // count of consecutive miss detections

};

typedef struct
{
    // Word 0
    unsigned int cfi;

}lcfi_t;

typedef struct
{
    // Word 0
 	unsigned int detected:1;
	unsigned int dci:31;

}ldlcch_t;

typedef struct
{
    // Word 0
  	unsigned int G:16;
	unsigned int nRB:7;
	unsigned int startRB:7;
	unsigned int rv:2;
	// Word 1
    unsigned int crc_err:1;
	unsigned int tbs:9;
	unsigned int rsv1:22;

}ldlsch_t;

typedef struct
{
    // Word 0
  	unsigned int G:16;
	unsigned int nRB:7;
	unsigned int startRB:7;
	unsigned int rv:2;
}ldlsch1_t;

typedef struct
{
    // Word 0
	unsigned int crc_err:1;
	unsigned int tbs:11;
	unsigned int rsv1:20;
}ldlsch2_t;

/* define 5G data type*/

typedef struct 
{
    // Word 0
	unsigned int done:1;
    unsigned int detected:1;
	unsigned int ncellid:10;
	unsigned int idx:4;
	unsigned int rsv:16;

}nsss_t;


typedef struct
{
    // Word 0
	unsigned int done:1;
	unsigned int detected:1;
	unsigned int cellbarred:1;
	unsigned int sib1Config:8;
	unsigned int scsCommon:1;
	unsigned int typeAPos:2;
	unsigned int issb:3;
	unsigned int kssb:5;
	unsigned int sfn:10;

}nbch_t;

typedef struct
{
    // Word 0
        unsigned int done:1;
    unsigned int detected:1;
        unsigned int ncellid2:2;
        unsigned int count:4;
        unsigned int rsv:24;

}npss_t;

// Struct to store the validated results
typedef struct {
    char mcc[4];
    char mnc[4];
	char plmn[10];

    char mcc_1[4];
    char mnc_1[4];
    char mcc_2[4];
    char mnc_2[4];
    char mcc_3[4];
    char mnc_3[4];
	
	char subplmn_1[10];
	char subplmn_2[10];
	char subplmn_3[10];
    unsigned int tracking_area_code;
    unsigned int cell_identity;
	unsigned int band_id;
} SIB1_Info;

// --- PLMN CACHE SYSTEM ---
typedef struct plmn_cache_entry1 {
    int is_valid;
    int pci;
    int bw;
    int band;
    char mcc[4];
    char mnc[4];
    unsigned int cell_identity;
    float rsrp;
    float rsrq;
    float sinr;
    int cpri_status;
//    char timestamp[16];
}g_plmn_cacheObj;

typedef struct LTE_TABLE_struct {
        char        RAT[8];
        char        FreqBandIndicator[8];
        int             centerFreq;
        char        MCC[4];
        char        MNC[4];
        char            plmn[10];
        char        MNO_Name[20];
        int         PCI;
        int         nRBDL;
        int         eNodeB_ID;
        int         EARFCN;
        short       RSRP;
        short       RSRQ;
        short       SINR;
}LTE_TABLE_t;

// END. Define 4G LTE struct
// ==================================================================================


// ==================================================================================
// Define 5G NR struct
// ==================================================================================
typedef struct {
        short pci[3];
        short rb[3];
        short rsrp[3];
        short rsrq[3];
        short rssi[3];
        short sinr[3];
        int plmnCenterFrequency[3];
        short eNbId[3];
} FinalCellInfo_t;

typedef struct
{
        unsigned int done:1;
        unsigned int detected:1;
        unsigned int siindicator:1;
        unsigned int rv:2;
        unsigned int mcs:5;
        unsigned int vrb2prbmapping:1;
        unsigned int timeres:4;
        unsigned int freqres:13;
        unsigned int rsv:4;
}ndlcch_t;

typedef struct
{
        unsigned int valid:1;
        unsigned int mappingtype:1;
        unsigned int lsym:4;
        unsigned int fsym:4;
        unsigned int vrblen:7;
        unsigned int vrbstart:7;
        unsigned int rsv:8;
}npdsch_t;


typedef struct
{
        unsigned int done:1;
        unsigned int crc_err:1;
        unsigned int tbs:16;
        unsigned int rsv:14;
}ndlsch_t;


typedef struct
{
    // Word 0
        unsigned int sss_pwr;
        unsigned int rssi;
        unsigned int ni_pwr;

}npwr_t;

typedef struct
{
        nsss_t   sss;
        nbch_t   bch;
        npwr_t    pwr;

}ncellinfo_t;

extern LTE_TABLE_t gLteTable[MAX_BAND][MAX_MNO];
extern NR_TABLE_t gNRTable[MAX_BAND][MAX_MNO];

extern void init_plmn(void);
extern void run_plmn(void);

/*** define extern API function  ***/ 
extern void setPlmnOnOff(struct plmn_struct *pdev, int onoff);

extern void setPlmnBandSel(struct plmn_struct *pdev, unsigned short type);
extern int getPlmnBandSel(struct plmn_struct *pdev, int *type);

extern void setPlmnFirSel(struct plmn_struct *pdev, unsigned short type);
extern int getPlmnFirSel(struct plmn_struct *pdev, int *type);

extern void setPlmnAttGain(struct plmn_struct *pdev, uchar path, short gain);
extern int getPlmnAttGain(struct plmn_struct *pdev, uchar path);

extern void setPlmnAlcOnOff(struct plmn_struct *pdev, int onoff);
extern int getPlmnAlcOnOff(struct plmn_struct *pdev);

extern void setPlmnAlcSetp(struct plmn_struct *pdev, short set);
extern int getPlmnAlcSetp(struct plmn_struct *pdev);

extern int getPlmnAlcGain(struct plmn_struct *pdev);
extern int getPlmnAlcPwr(struct plmn_struct *pdev);
extern int getPlmnAlcPk(struct plmn_struct *pdev);

extern int getPlmn4gCtrlReg(struct plmn_struct *pdev);
extern int getPlmn4gPssStatus(struct plmn_struct *pdev);
extern int getPlmn4gSssStatus(struct plmn_struct *pdev);
extern int getPlmn4gMibStatus(struct plmn_struct *pdev);
extern int getPlmn4gCfiStatus(struct plmn_struct *pdev);
extern int getPlmn4gSch1Status(struct plmn_struct *pdev);
extern int getPlmn4gSch2Status(struct plmn_struct *pdev);
extern long long int  getPlmn4gSchStatus(struct plmn_struct *pdev);
extern int getPlmn4gDciStatus(struct plmn_struct *pdev);
extern int getPlmn4gCrsPwr(struct plmn_struct *pdev);
extern int getPlmn4gNiPwr(struct plmn_struct *pdev);
extern int getPlmn4gRssi(struct plmn_struct *pdev);
extern int getPlmn4gSib1Data(struct plmn_struct *pdev);
extern int runPlmn4gSib1AllCell(struct plmn_struct *pdev, int plmnCenterFrequency);

extern int getPlmn4gFreqOffset(struct plmn_struct *pdev);  // Dương add thử thêm phần đọc Frequency Offset trong 4G Cell Search
extern int getPlmn4gDoneStatus(struct plmn_struct *pdev);
extern int runPlmn4gCellsearch(struct plmn_struct *pdev,int plmnCenterFrequency);
extern int lshow_cell_info(lcellinfo_t *cellPtr,int ncell, int plmnCenterFrequency);
extern int runPlmn4gSib1(struct plmn_struct *pdev,unsigned int tcell); //tidx is the index of SSS cell to decode SIB1
extern int runPlmn4gSib1_new(struct plmn_struct *pdev,unsigned int tcell, int tidx); //tidx is the index of SSS cell to decode SIB1
extern void setPlmn5gSSBPeriod(struct plmn_struct *pdev, int SP);
extern int getPlmn5gPssStatus(struct plmn_struct *pdev);
extern int getPlmn5gSssStatus(struct plmn_struct *pdev);
extern int getPlmn5gMibStatus(struct plmn_struct *pdev);
extern int getPlmn5gCoresetStatus(struct plmn_struct *pdev);
extern long long int getPlmn5gSchStatus(struct plmn_struct *pdev);
extern int getPlmn5gDciStatus(struct plmn_struct *pdev);
extern int getPlmn5gSssPwr(struct plmn_struct *pdev);
extern int getPlmn5gNiPwr(struct plmn_struct *pdev);
extern int getPlmn5gRssi(struct plmn_struct *pdev);
extern int nshow_cell_info(ncellinfo_t *cellPtr,int ncell, int plmnCenterFrequency, int bandwidth);
extern int runPlmn5gCellsearch(struct plmn_struct *pdev, int plmnCenterFrequency, int bandwidth);
#endif
