#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <inttypes.h>
#include <time.h>
#include <stdarg.h>
#include <sys/stat.h>
#include <errno.h>

#include "plmn.h"
#include "fpga.h"
#include "lte_sib1_parsing.h"
#include "band_config.h"
#include "gscn.h"
#include "sib1_decoder_util.h"
#include "bit_utils.h"
#include "task_config.h"
#include "headless.h"
g_plmn_cacheObj g_plmn_cache[11];// = {0};
LTE_TABLE_t gLteTable[MAX_BAND][MAX_MNO];
NR_TABLE_t gNRTable[MAX_BAND][MAX_MNO];


int freqCenter = 0;
int nrFreqOffset = 0;

#define PRINTF_EN 1

#define PI              3.1415926535897932

#define PLMN_BASEADDRESS			0x86038000

#define PLMN_NUMBER_WATIING_STATUS 1000


// ========================================================================================
//  Define 4G LTE Register
// ========================================================================================
/* define for 4G Cell Search*/
#define PLMN_4G_PSS_STATUS      0x26
#define PLMN_4G_SSS_STATUS      0x2A
#define PLMN_4G_MIB_STATUS      0x2E
#define PLMN_4G_CFI_STATUS      0x32
#define PLMN_4G_DCI_STATUS      0x36
#define PLMN_4G_SCH_STATUS      0x3A
#define PLMN_4G_DONE_STATUS     0x42
#define PLMN_4G_CRS_PWR         0x46
#define PLMN_4G_NI_PWR          0x4A
#define PLMN_4G_RSSI            0x4E
#define PLMN_4G_SIB1_DATA       0x52
#define PLMN_4G_FREQ_OFFSET     0x54
//#define PLMN_4G_CTRL_1          0x70
#define PLMN_4G_CTRL		    0x56
// #define PLMN_4G_SSS_THRES_SCALE 0x74
#define PLMN_4G_PSS_THRES_LIMIT 0x5C
// #define PLMN_4G_SSS_COR         0x78
// #define PLMN_4G_SSS_THRES       0x7C
// #define PLMN_4G_PSS_IDX         0x04
// #define PLMN_4G_PCI_IDX         0x06
#define PLMN_4G_PSS_SCALE       0x6E
//#define PLMN_4G_PSS_THRES       0x7C
#define PLMN_4G_PSS_COR0        0x5E
#define PLMN_4G_PSS_COR1        0x62
#define PLMN_4G_PSS_COR2        0x66
#define PLMN_4G_SSS_SCALE       0x5A
#define PLMN_4G_PCI_IDX         0x6C
#define PLMN_4G_PCI_COR         0x6A
#define PLMN_4G_CTRL_STR_PSS    0
#define PLMN_4G_CTRL_PSS_IDX    1
#define PLMN_4G_CTRL_STR_SSS    5
#define PLMN_4G_CTRL_SSS_IDX    6
// #define PLMN_4G_CTRL_START_MIB  10
// #define PLMN_4G_CTRL_MODE       11
// #define PLMN_4G_CTRL_FO_ENA     13
// #define PLMN_4G_CTRL_SIB1       14
#define PLMN_4G_CTRL_START_MIB  12
#define PLMN_4G_CTRL_MODE       13
#define PLMN_4G_CTRL_FO_ENA     15
#define PLMN_4G_CTRL_SIB1       16
#define PLMN_4G_CTRL_NDLRB_MAN  17
#define PLMN_4G_CTRL_MAN_RSRP   20

#define PLMN_4G_CPRI_ENA		0xEE
#define PLMN_4G_CTRL_2          0x56
#define PLMN_4G_BAND_LTE_SEL	0x24
#define PLMN_4G_LTE_BAND_FREQ	0x20


// ========================================================================================
//  Define 5G NR Register
// ========================================================================================
#define PLMN_5G_CTRL 					0xBC
#define PLMN_5G_NSAMP_PER_SSB_PERIOD	0xB8
#define PLMN_5G_PHASESYM0				0x80
#define PLMN_5G_PHASESYM1				0x84
#define PLMN_5G_PHASESYM2				0x88
#define PLMN_5G_PHASESYM3				0x8C
#define PLMN_5G_PHASESYM4				0x90
#define PLMN_5G_PHASESYM5				0x94
#define PLMN_5G_PHASESYM6				0x98
#define PLMN_5G_PHASESYM7				0x9C
#define PLMN_5G_PHASESYM8				0xA0
#define PLMN_5G_PHASESYM9				0xA4
#define PLMN_5G_PHASESYM10				0xA8
#define PLMN_5G_PHASESYM11				0xAC
#define PLMN_5G_PHASESYM12				0xB0
#define PLMN_5G_PHASESYM13				0xB4
#define PLMN_5G_SIB1_DATA				0xC0
#define PLMN_5G_PSS_DATABASE			0xC2
#define PLMN_5G_SSS_DATABASE			0xC6
#define PLMN_5G_MIB_DATABASE			0xCA
#define PLMN_5G_CORESET_DB				0xCE
#define PLMN_5G_DCI_DATABASE			0xD2
#define PLMN_5G_SCH0_DATABASE			0xD6
#define PLMN_5G_SCH1_DATABASE			0xDA
#define PLMN_5G_SSS_PWR					0xDE
#define PLMN_5G_RSSI					0xE2
#define PLMN_5G_SS_NI_PWR				0xE6
#define PLMN_5G_SSB_FREQ_OFFSET			0xEA
#define PLMN_5G_CPRI_ENA				0xEE
#define PLMN_5G_nrfreqOffs_O			0xF0
#define PLMN_5G_CTRL_STR_PSS    	0
#define PLMN_5G_CTRL_PSS_IDX    	1
#define PLMN_5G_CTRL_STR_SSS   		5
#define PLMN_5G_CTRL_SSS_IDX    	6
#define PLMN_5G_CTRL_START_MIB  	10
#define PLMN_5G_CTRL_MODE       	11
#define PLMN_5G_CTRL_SCALEFACTOR    13
#define PLMN_5G_CTRL_FO_ENA     	16
#define PLMN_5G_CTRL_AGC_ENA     	17
#define PLMN_5G_CTRL_LMAX     		18
#define PLMN_5G_CTRL_SIB1       	22
#define PLMN_5G_BAND_NR_SEL				0xF2
#define PLMN_5G_NR_BAND_FREQ			0xF4


// ========================================================================================
//  Define General Function for bolt 4G and 5G PLMN
// ========================================================================================
int getDataAllRegister(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    unsigned int offset;

    printf("+-----------+----------+\n");
    printf("| Address   |   Data   | \n");
    printf("+-----------+----------+\n");

    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;

    for (offset = 0x00; offset <= 0xFE; offset += 0x02)
    {
        ioaddr = pdev->plmn_reg_base + offset;
        iodata = FPGA_inw(ioaddr);
        printf("|  0x%02X     |  0x%04X  | \n", offset, iodata);
    }

    printf("+-----------+----------+\n");
    return 0;
}

//bit reversal
unsigned char reverse_byte_bits(unsigned char b) {
    b = ((b & 0xF0) >> 4) | ((b & 0x0F) << 4);
    b = ((b & 0xCC) >> 2) | ((b & 0x33) << 2);
    b = ((b & 0xAA) >> 1) | ((b & 0x55) << 1);
    return b;
}

void reverse_payload_bits(const unsigned char* input_payload, unsigned char* output_payload, size_t len) {
    int i = 0;
    for (i = 0; i < len; ++i) {
        output_payload[i] = reverse_byte_bits(input_payload[i]);
    }
}

// ========================================================================================
//  Define 4G LTE PLMN Funtions
// ========================================================================================
int getPlmn4gPSSCor0(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_COR0;
    iodata = FPGA_inl(ioaddr);
    printf("PSS COR0: %d, 0x%x\n", iodata, iodata);
    return (iodata);
}

int getPlmn4gPSSCor1(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_COR1;
    iodata = FPGA_inl(ioaddr);
    printf("PSS COR1: %d, 0x%x\n", iodata, iodata);
    return (iodata);
}

int getPlmn4gPSSCor2(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_COR2;
    iodata = FPGA_inl(ioaddr);
    printf("PSS COR2: %d, 0x%x\n", iodata, iodata);
    return (iodata);
};

//int getPlmn4gPSSThreshold(struct plmn_struct *pdev)
//{
//    unsigned int ioaddr, iodata;
//    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
//    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_THRES;
//    iodata = FPGA_inl(ioaddr);
//    // printf("PSS Threshold: %d, 0x%x\n", iodata, iodata);
//    return (iodata);
//}

int getPlmn4gPCIIndex(struct plmn_struct *pdev)
{
    unsigned int ioaddr;
    unsigned short int iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PCI_IDX;
    iodata = FPGA_inl(ioaddr);
    // printf("PCI INDEX: %d, 0x%x\n", iodata, iodata);
    return (iodata);
}

int getPlmn4gPCICor(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PCI_COR;
    iodata = FPGA_inl(ioaddr);
    // printf("PCI Correlation value: %d, 0x%x\n", iodata, iodata);
    return (iodata);
}

void getPlmn4gPSSThresLimit(struct plmn_struct *pdev)
{
    unsigned int ioaddr;
    unsigned short int iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_THRES_LIMIT;
    iodata = FPGA_inl(ioaddr);
    printf("PSS THRES LIMIT: %d, 0x%x\n", iodata, iodata);
//    return (iodata);
}

void setPlmn4gPSSThresLimit(struct plmn_struct *pdev, unsigned short val)
{
    unsigned int ioaddr;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_THRES_LIMIT;
    FPGA_outw(ioaddr, val);
}

void getPlmn4gPSSThresScale(struct plmn_struct *pdev)
{
    unsigned int ioaddr;
    unsigned short int iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_SCALE;
    iodata = FPGA_inw(ioaddr);
    printf("PSS THRES Scale: %d, 0x%x\n", iodata, iodata);
}

void setPlmn4gPSSThresScale(struct plmn_struct *pdev, unsigned short val)
{
    unsigned int ioaddr;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_SCALE;
    FPGA_outw(ioaddr, val);    // FPGA_out  , FPGA_in
}

void getPlmn4gSSSThresScale(struct plmn_struct *pdev)
{
    unsigned int ioaddr;
    unsigned short int iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_SSS_SCALE;
    iodata = FPGA_inl(ioaddr);
    printf("SSS THRES Scale: %d, 0x%x\n", iodata, iodata);
}

void setPlmn4gSSSThresScale(struct plmn_struct *pdev, unsigned short val)
{
    unsigned int ioaddr;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_SSS_SCALE;
    FPGA_outw(ioaddr, val);
}

int getPlmn4gCtrlReg_1(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
//    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_CTRL;
    iodata = FPGA_inw(ioaddr);
    return (iodata);
}

int getPlmn4gCtrlReg(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_CTRL;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

int getPlmn4gCtrlReg_2(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
//    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_CTRL_2;
    iodata = FPGA_inw(ioaddr);
    return (iodata);
}

int getPlmn4gPssStatus(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_PSS_STATUS;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

int getPlmn4gSssStatus(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_SSS_STATUS;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}



int getPlmn4gMibStatus(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_MIB_STATUS;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

int getPlmn4gCfiStatus(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_CFI_STATUS;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

long long int  getPlmn4gSchStatus(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata1,iodata2;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_SCH_STATUS;
    iodata1 = FPGA_inl(ioaddr);
    iodata2 = FPGA_inl(ioaddr+4);
    return ((long long int)(iodata2) << 32 | iodata1);
}

int  getPlmn4gSch1Status(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_SCH_STATUS;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

int  getPlmn4gSch2Status(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + (PLMN_4G_SCH_STATUS + 4);
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

int getPlmn4gDciStatus(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_DCI_STATUS;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

int getPlmn4gCrsPwr(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_CRS_PWR;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

int getPlmn4gNiPwr(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_NI_PWR;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

int getPlmn4gRssi(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_RSSI;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

int getPlmn4gSib1Data(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_SIB1_DATA;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

int getPlmn4gFreqOffset(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_FREQ_OFFSET;
    iodata = FPGA_inw(ioaddr);
    return (iodata);
}

int getPlmn4gDoneStatus(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_DONE_STATUS;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

void setEnaCPRI(struct plmn_struct *pdev, unsigned short val)
{
    unsigned int ioaddr;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_CPRI_ENA;
    FPGA_outw(ioaddr, val);
}

void setPlmn4gBandLTE(struct plmn_struct *pdev, unsigned short val)
{
    unsigned int ioaddr;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_BAND_LTE_SEL;
    FPGA_outw(ioaddr, val);
}

void setPlmn4gFreqShift(struct plmn_struct *pdev, int LTEBandFreqShift)  // LTEBandFreqShift[kHz]
{
    /* data */
    unsigned int ioaddr;
    int offset;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_LTE_BAND_FREQ;
//    printf("LTEBandFreqShift: %d \n",LTEBandFreqShift);
    offset = (int)(((double)LTEBandFreqShift * 262144.0 / 15.0) + 0.5);         // 2*delta(f)/Fs*2^30
//    printf("Offset: %d \n\r", offset);
//    printf("FreqOffset: %d\n",offset);
    FPGA_outl(ioaddr,offset);
}

int getPlmn4gFreqShift(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_LTE_BAND_FREQ;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

void dci4G_Parser(
    uint32_t dci,
    uint8_t bw_idx,
    uint8_t duplexmode,
    uint16_t *dci_fmt,
    uint16_t* fmt1A_flag,
    uint16_t* allocationType,
    uint16_t *NGap,
    uint16_t* RIV,
    uint16_t* mcs,
    uint16_t* harqProc,
    uint16_t* nDI,
    uint16_t* RV,
    uint16_t* tpcPUCCH)
{
    // dci parser
	*dci_fmt = (dci >> 0) & ((1<<1) - 1);
    if(*dci_fmt)
    {
        switch(bw_idx)
        {
            case 0:
            {
                *fmt1A_flag     =   0;
                *allocationType =   1;
                *RIV            =   (dci >> 28) & ((1<<3) - 1);
                *mcs            =   (dci >> 23) & ((1<<5) - 1);
                *NGap			=   0;
                *harqProc       =   0;
                *nDI            =   0;
                *RV             =   0;
                *tpcPUCCH       =   0;
                break;
            }
            case 1:
            {
                *fmt1A_flag     =   0;
                *allocationType =   1;
                *RIV            =   (dci >> 26) & ((1<<5) - 1);
                *mcs            =   (dci >> 21) & ((1<<5) - 1);
                *NGap		    =   0;
                *harqProc       =   0;
                *nDI            =   0;
                *RV             =   0;
                *tpcPUCCH       =   0;
                break;
            }
            case 2:
            {
                *fmt1A_flag     =   0;
                *allocationType =   1;
                *RIV            =   (dci >> 24) & ((1<<7) - 1);
                *mcs            =   (dci >> 19) & ((1<<5) - 1);
                *NGap			=   0;
                *harqProc       =   0;
                *nDI            =   0;
                *RV             =   0;
                *tpcPUCCH       =   0;
                break;
            }
            case 3:
            {
                *fmt1A_flag     =   0;
                *allocationType =   1;
                *RIV            =   (dci >> 23) & ((1<<7) - 1);
                *mcs            =   (dci >> 17) & ((1<<5) - 1);
                *NGap			=   (dci >> 30) & ((1<<1) - 1);
                *harqProc       =   0;
                *nDI            =   0;
                *RV             =   0;
                *tpcPUCCH       =   0;
                break;
            }

            case 4:
            {
                *fmt1A_flag     =   0;
                *allocationType =   1;
                *RIV            =   (dci >> 22) & ((1<<8) - 1);
                *mcs            =   (dci >> 16) & ((1<<5) - 1);
                *NGap			=   (dci >> 30) & ((1<<1) - 1);
                *harqProc       =   0;
                *nDI            =   0;
                *RV             =   0;
                *tpcPUCCH       =   0;
                break;
            }
            case 5:
            {
                *fmt1A_flag     =   0;
                *allocationType =   1;
                *RIV            =   (dci >> 21) & ((1<<9) - 1);
                *mcs            =   (dci >> 16) & ((1<<5) - 1);
                *NGap			=   (dci >> 30) & ((1<<1) - 1);
                *harqProc       =   0;
                *nDI            =   0;
                *RV             =   0;
                *tpcPUCCH       =   0;
                break;
            }
        }
    }
    else
    {
        switch(bw_idx)
        {
            case 0:
            {
                *fmt1A_flag     =   (dci >> 30) & ((1<<1) - 1);
                *allocationType =   (dci >> 29) & ((1<<1) - 1);
                *RIV            =   (dci >> 24) & ((1<<5) - 1);
                *mcs            =   (dci >> 19) & ((1<<5) - 1);
                *harqProc       =   (dci >> (16-duplexmode)) & ((1<<4) - 1);
                *nDI            =   (dci >> (15-duplexmode)) & ((1<<1) - 1);
                *RV             =   (dci >> (13-duplexmode)) & ((1<<2) - 1);
                *tpcPUCCH       =   (dci >> (11-duplexmode)) & ((1<<2) - 1);
                break;
            }
            case 1:
            {
                *fmt1A_flag     =   (dci >> 30) & ((1<<1) - 1);
                *allocationType =   (dci >> 29) & ((1<<1) - 1);
                *RIV            =   (dci >> 22) & ((1<<7) - 1);
                *mcs            =   (dci >> 17) & ((1<<5) - 1);
                *harqProc       =   (dci >> (14-duplexmode)) & ((1<<4) - 1);
                *nDI            =   (dci >> (13-duplexmode)) & ((1<<1) - 1);
                *RV             =   (dci >> (11-duplexmode)) & ((1<<2) - 1);
                *tpcPUCCH       =   (dci >> (9-duplexmode)) & ((1<<2) - 1);
                break;
            }
            case 2:
            {
                *fmt1A_flag     =   (dci >> 30) & ((1<<1) - 1);
                *allocationType =   (dci >> 29) & ((1<<1) - 1);
                *RIV            =   (dci >> 20) & ((1<<9) - 1);
                *mcs            =   (dci >> 15) & ((1<<5) - 1);
                *harqProc       =   (dci >> (12-duplexmode)) & ((1<<4) - 1);
                *nDI            =   (dci >> (11-duplexmode)) & ((1<<1) - 1);
                *RV             =   (dci >> (9-duplexmode)) & ((1<<2) - 1);
                *tpcPUCCH       =   (dci >> (7-duplexmode)) & ((1<<2) - 1);
                break;
            }
            case 3:
            {
                *fmt1A_flag     =   (dci >> 30) & ((1<<1) - 1);
                *allocationType =   (dci >> 29) & ((1<<1) - 1);
                *RIV            =   (dci >> 18) & ((1<<11) - 1);
                *mcs            =   (dci >> 13) & ((1<<5) - 1);
                *harqProc       =   (dci >> (10-duplexmode)) & ((1<<4) - 1);
                *nDI            =   (dci >> (9-duplexmode)) & ((1<<1) - 1);
                *RV             =   (dci >> (7-duplexmode)) & ((1<<2) - 1);
                *tpcPUCCH       =   (dci >> (5-duplexmode)) & ((1<<2) - 1);
                break;
            }

            case 4:
            {
                *fmt1A_flag     =   (dci >> 30) & ((1<<1) - 1);
                *allocationType =   (dci >> 29) & ((1<<1) - 1);
                *RIV            =   (dci >> 17) & ((1<<12) - 1);
                *mcs            =   (dci >> 12) & ((1<<5) - 1);
                *harqProc       =   (dci >> (9-duplexmode)) & ((1<<4) - 1);
                *nDI            =   (dci >> (8-duplexmode)) & ((1<<1) - 1);
                *RV             =   (dci >> (6-duplexmode)) & ((1<<2) - 1);
                *tpcPUCCH       =   (dci >> (4-duplexmode)) & ((1<<2) - 1);
                break;
            }
            case 5:
            {
                *fmt1A_flag     =   (dci >> 30) & ((1<<1) - 1);
                *allocationType =   (dci >> 29) & ((1<<1) - 1);
                *RIV            =   (dci >> 16) & ((1<<13) - 1);
                *mcs            =   (dci >> 11) & ((1<<5) - 1);
                *harqProc       =   (dci >> (8-duplexmode)) & ((1<<4) - 1);
                *nDI            =   (dci >> (7-duplexmode)) & ((1<<1) - 1);
                *RV             =   (dci >> (5-duplexmode)) & ((1<<2) - 1);
                *tpcPUCCH       =   (dci >> (3-duplexmode)) & ((1<<2) - 1);
                break;
            }
        }
    }
}

void show4gTable(char bandName[], int total_MNO, LTE_TABLE_t LTE_TABLE[])
{
    int i;
    printf("\n===============================================================================================================\n");
    printf(" AD3T PLMN DETECTION - LTE\n");
    printf(" BAND %s \n",bandName);
    printf("===============================================================================================================\n");
    printf("%-3s | %-6s | %-5s | %-3s-%-3s | %-15s | %-3s | %-5s | %-9s | %-6s | %-7s | %-7s | %-6s\n",
           "No.", "RAT", "BAND", "MCC", "MNC", "OPERATOR", "PCI", "NRBDL", "EnodeB_ID", "EARFCN", "RSRP", "RSRQ", "SINR");
    printf("---------------------------------------------------------------------------------------------------------------\n");
    for (i = 0; i < total_MNO; i++)
    {
        printf("%-3d | %-6s | %-5s | %-3s-%-3s | %-15s | %-3d | %-5d | %-9d | %-6d | %-7d | %-7d | %-6d\n",
               i,
               LTE_TABLE[i].RAT               ? LTE_TABLE[i].RAT               : "N/A",
               LTE_TABLE[i].FreqBandIndicator ? LTE_TABLE[i].FreqBandIndicator : "N/A",
               LTE_TABLE[i].MCC               ? LTE_TABLE[i].MCC               : "000",
               LTE_TABLE[i].MNC               ? LTE_TABLE[i].MNC               : "00",
               LTE_TABLE[i].MNO_Name          ? LTE_TABLE[i].MNO_Name          : "UNKNOWN",
               LTE_TABLE[i].PCI,
               LTE_TABLE[i].nRBDL,
               LTE_TABLE[i].eNodeB_ID,
               LTE_TABLE[i].EARFCN,
               LTE_TABLE[i].RSRP,
               LTE_TABLE[i].RSRQ,
               LTE_TABLE[i].SINR);
    }
    printf("===============================================================================================================\n\n");
}

int runPlmn4gSIB1(struct plmn_struct *pdev, int bandIdx) //current_band_idx
{
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;

    unsigned int ioaddr, iodata;
    int donests;
//    unsigned int tidx;
    int i = 0;

    int *datasts = calloc(1,sizeof(int));
    int *datapdsch1 = calloc(1,sizeof(int));
    int *datapdsch2 = calloc(1,sizeof(int));
    lpss_t *pss = calloc(1,sizeof(lpss_t));
    lsss_t *sss = calloc(1,sizeof(lsss_t));;
    lbch_t *bch = calloc(1,sizeof(lbch_t));
    lpwr_t *pwr = calloc(1,sizeof(lpwr_t));
    lcfi_t *cfi = calloc(1,sizeof(lcfi_t));;
    ldlcch_t *dci = calloc(1,sizeof(ldlcch_t));
//    ldlsch_t *sch = calloc(1,sizeof(ldlsch_t));
    ldlsch1_t *sch1 = calloc(1,sizeof(ldlsch1_t));
    ldlsch2_t *sch2 = calloc(1,sizeof(ldlsch2_t));
    lcellinfo_t cellTable = {0};
    char *sib1;
    char *sib1Reverse;
//    char sib1data[47] = {0};
//    int cell_detected = 0;

    // waiting for completing DCI detection
    uint16_t dci_fmt;
    uint16_t fmt1A_flag;
    uint16_t allocationType;
    uint16_t NGap;
    uint16_t RIV;
    uint16_t mcs;
    uint16_t harqProc;
    uint16_t nDI;
    uint16_t RV;
    uint16_t tpcPUCCH;


	float crs_pwr_o;
	float rssi_o;
    float ni_o;
    float rsrq_o;
    float sinr_o;
	unsigned short bw_idx;
	unsigned short BW;
    unsigned short NDLRB;

    unsigned short CPRI_ENA = 0;
//    printf("PLMN Base Address: %p\n", (void*)(pdev->plmn_reg_base));
//    getDataAllRegister(pdev);
//	printf(":----------------------------------------------------------------------------------------------------------------------------------------:\n");
//	printf(":-----------------------------------------------------------------------------------------------------:\n");
    printf("  START PLMN 4G SIB1 Demodulation ...                                                                 \n");
    iodata = 0;
    ioaddr = pdev->plmn_reg_base + PLMN_4G_CTRL;
//    printf("iodata 1st %x\n",iodata);
    //set mode 0 and freq compensation enable
    iodata = (1 << PLMN_4G_CTRL_MODE) | (1 << PLMN_4G_CTRL_FO_ENA);
//    printf("iodata 2nd %x\n",iodata);
    FPGA_outl(ioaddr,iodata);

    int lte_numref = 0;
    int lterefIndex;
    unsigned lteref[1000];
    char ltebandName[8];
    int lteCenterFreq;

    int numberMNO_detected = 0;
    const char *bandName;

	 if(bandIdx == 4)
	 {
		lte_numref = lte_cal_ref("B2100",lteref);
		lteCenterFreq = 2155000;
		bandName = "2.1G";
		strncpy(ltebandName, "2.1G", sizeof(ltebandName) - 1);
		ltebandName[sizeof(ltebandName) - 1] = '\0';
	 }
	 else if (bandIdx == 3)
	 {
		lte_numref = lte_cal_ref("B1900",lteref);
		lteCenterFreq = 1962500;
		bandName = "1.9G";
		strncpy(ltebandName, "1.9G", sizeof(ltebandName) - 1);
		ltebandName[sizeof(ltebandName) - 1] = '\0';
	 }
	 else if (bandIdx == 2)
	 {
		lte_numref = lte_cal_ref("B800",lteref);
		lteCenterFreq = 881500;
		bandName = "800M";
		strncpy(ltebandName, "800M", sizeof(ltebandName) - 1);
		ltebandName[sizeof(ltebandName) - 1] = '\0';
	 }
	 else if (bandIdx == 1)
	 {
		lte_numref = lte_cal_ref("B700",lteref);
		lteCenterFreq = 742500;
		bandName = "700M";
		strncpy(ltebandName, "700M", sizeof(ltebandName) - 1);
		ltebandName[sizeof(ltebandName) - 1] = '\0';
	 }

	 printf("AD3T IS DETECTING for BAND %s ...\n\n", bandName);

 for(lterefIndex = 0; lterefIndex <lte_numref; lterefIndex++)
  {
     int lteFreqShift = 0;
     lteFreqShift = (int)lteCenterFreq -(int)lteref[lterefIndex];
	 setPlmn4gFreqShift(pdev,lteFreqShift);
	 usleep(100); // sleep 1ms
// define freq searching
    // start PSS (4G PLMN processing)
    iodata |=  (1 << PLMN_4G_CTRL_STR_PSS);
    FPGA_outl(ioaddr,iodata);
//    printf("iodata 3rd %x\n",iodata);
//    unsigned int data_ctrl;
//    data_ctrl=FPGA_inl(ioaddr);
//    printf("data ctrl 1st %x\n",data_ctrl);
    iodata &=  ~(1 << PLMN_4G_CTRL_STR_PSS);
    FPGA_outl(ioaddr,iodata);
	 usleep(100); // sleep 0.1ms
//    printf("iodata 4th %x\n",iodata);
//    data_ctrl=FPGA_inl(ioaddr);
//    printf("data ctrl 2nd %x\n",data_ctrl);

    // wait pss done
    donests = getPlmn4gDoneStatus(pdev);
//    printf("PSS Status before decode: %x\n",donests);
    for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
    {
        donests = getPlmn4gDoneStatus(pdev);
        if(donests & 1<<0)
        {
//            printf("PSS Status after decode: %x\n",donests);
            break;
        }
        usleep(100); // sleep 0.1ms
    }

    *datasts = getPlmn4gPssStatus(pdev);
    memcpy((void *) pss,(void *) datasts,sizeof(lpss_t));
//    printf("pss detected %d, pss count %d\n",pss->detected, pss->count);

    if(pss->count == 0)
    {
//    	printf("PSS IS NOT DETECTED!\n");
    }
    else
    {

        *datasts = getPlmn4gSssStatus(pdev);
//        printf("SSS Status before decode: %x\n",getPlmn4gSssStatus(pdev));
//        printf("SSS Done Status before decode: %x\n",getPlmn4gDoneStatus(pdev));
        donests = getPlmn4gDoneStatus(pdev);
        for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
        {
            donests = getPlmn4gDoneStatus(pdev);
            if(donests & 1<<1)
            {
//                printf("SSS Done Status after decode: %x\n",donests);
                break;
            }
            usleep(100); // sleep 0.1ms
        }

        usleep(1000); // sleep 0.1ms

        *datasts = getPlmn4gSssStatus(pdev);
//        printf("SSS Status after decode: %x\n",getPlmn4gSssStatus(pdev));

//        getDataAllRegister(pdev);

        memcpy((void *) sss,(void *) datasts,sizeof(lsss_t));
//        printf("sss detected %d, sss count: %d\n, cellID %d\n",sss->detected,sss->count, sss->ncellid);

        if(sss->count == 0)
        {
//        	printf("SSS IS NOT DETECTED!\n");
        }
        else
        {
            // wait mib done
            donests = getPlmn4gDoneStatus(pdev);
//            printf("MIB Status before decode: %x\n",donests);
            for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
            {
                donests = getPlmn4gDoneStatus(pdev);
//                printf("MIB Status after decode: %x\n",donests);
                if(donests & 1<<2)
                {
                	break;
                }
                usleep(100); // sleep 0.1ms
            }
            *datasts = getPlmn4gMibStatus(pdev);
            memcpy((void *) bch,(void *) datasts,sizeof(lbch_t));
//            printf("mib done, mib: %d\n",bch->detected);
            cellTable.bch = *bch;
//            getDataAllRegister(pdev);

            if(bch->detected == 0)
            {
//                printf("MIB IS NOT DETECTED!\n");
            }
            else
            {
//            	printf("MIB infor: %x\n",cellTable.bch.mib);
                bw_idx = (cellTable.bch.mib >> 21) & ((1<<3) - 1);
//            	printf("BW index: %d\n", bw_idx);
                switch(bw_idx){
                     case 0:
                         NDLRB = 6;
                         BW = 1;
                         break;
                     case 1:
                         NDLRB = 15;
                         BW = 3;
                         break;
                     case 2:
                         NDLRB = 25;
                         BW = 5;
                         break;
                     case 3:
                         NDLRB = 50;
                         BW = 10;
                         break;
                     case 4:
                         NDLRB = 75;
                         BW = 15;
                         break;
                     case 5:
                         NDLRB = 100;
                         BW = 20;
                         break;
                 }
//        	    cellTable.bch = *bch;
                // wait power done
                donests = getPlmn4gDoneStatus(pdev);
                for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
                {
                    donests = getPlmn4gDoneStatus(pdev);
                    if(donests & 1<<3)
                    {
                    	break;
                    }
                    usleep(100); // sleep 0.1ms
                }
        	    pwr->crs_pwr = getPlmn4gCrsPwr(pdev);
        	    pwr->rssi = getPlmn4gRssi (pdev);
        	    pwr->ni_pwr = getPlmn4gNiPwr(pdev);
        	    cellTable.pwr = *pwr;

                crs_pwr_o = 10*log10((float)(pwr->crs_pwr)/4194304) - 10*log10(2048) - 47.07;
                rssi_o = 10*log10((float)(pwr->rssi)/4096) -  10*log10(2048) - 47.07;
        		ni_o 	= 10*log10((float)(pwr->ni_pwr)/4194304) - 10*log10(2048) - 47.07;

        		rsrq_o = crs_pwr_o - rssi_o + 10*log10((float)NDLRB);
        		sinr_o = crs_pwr_o - ni_o;

        	    //wait cfi done
        	    donests = getPlmn4gDoneStatus(pdev);
        	    for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
        	    {
        	        donests = getPlmn4gDoneStatus(pdev);
        	        if(donests & 1<<4)
        	        {
        	           break;
        	        }
        	        usleep(100); // sleep 0.1ms
        	    }
        	    *datasts = getPlmn4gCfiStatus(pdev);
        	    memcpy((void *) cfi,(void *) datasts,sizeof(lcfi_t));
//        	    printf("CFI done, cfi: %d\n",cfi->cfi);

        	    //wait dci done
        	    donests = getPlmn4gDoneStatus(pdev);
        	    for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
        	    {
        	        donests = getPlmn4gDoneStatus(pdev);
        	        if(donests & 1<<5)
        	        {
        	           break;
        	        }
        	        //milliseconds_sleep(1);
        	        usleep(100); // sleep 0.1ms
        	    }
        	    *datasts = getPlmn4gDciStatus(pdev);
        	    memcpy((void *) dci,(void *) datasts,sizeof(ldlcch_t));
//                printf("dci done, dci: %d\n",dci->detected);
                if(dci->detected)
                {
                    dci4G_Parser(dci->dci, cellTable.bch.mib >> 21 &((1<<3)-1), sss->duplexmode, &dci_fmt, &fmt1A_flag, &allocationType, &NGap, &RIV, &mcs, &harqProc, &nDI, &RV, &tpcPUCCH);
                }
                else
                {
//                    printf("DCI IS NOT DETECTED!\n");
                }

                //wait sch done
                donests = getPlmn4gDoneStatus(pdev);
                for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
                {
                    donests = getPlmn4gDoneStatus(pdev);
                    if(donests & 1<<6)
                    {
//                        printf("SCH Status after decode: %x\n",donests);
                        break;
                    }
                    //milliseconds_sleep(1);
                    usleep(100); // sleep 0.1ms
                }

                *datapdsch1 = getPlmn4gSch1Status(pdev);
                memcpy((void *) sch1, (void *) datapdsch1, sizeof(ldlsch1_t));
                *datapdsch2 = getPlmn4gSch2Status(pdev);
                memcpy((void *) sch2, (void *) datapdsch2, sizeof(ldlsch2_t));
                // read sib1
                if(sch2->crc_err == 0)
                {
                	int is_all_zero;
                    sib1 = malloc(sch2->tbs/8);
//                    printf("SIB1 DATA: \n");
                    for(i=0;i<sch2->tbs/8;i++)
                    {
         		        ioaddr = pdev->plmn_reg_base + PLMN_4G_CTRL;
                    	// set ctrl sib1 = 1
                        iodata |=  (1 << PLMN_4G_CTRL_SIB1);
                        FPGA_outl(ioaddr,iodata);
                        iodata &=  ~(1 << PLMN_4G_CTRL_SIB1);
                        FPGA_outl(ioaddr,iodata);
                    	sib1[i] = (char) getPlmn4gSib1Data(pdev);
//                	    printf("%x ", sib1[i]);
                    	usleep(100); // sleep 0.1ms
                    }
//                    printf("\n");
                    sib1Reverse = malloc(sch2->tbs/8);
                    reverse_payload_bits((const unsigned char*)sib1, (unsigned char*)sib1Reverse, sch2->tbs/8);

                    is_all_zero = 1;
                    for (i = 0; i < sch2->tbs/8; ++i)
                    {
                    	if (sib1Reverse[i] != 0x00)
                    	{
                    		is_all_zero = 0;
                            break;
                        }
                    }

//                    printf("SIB1 Reverse DATA: \n");
//                    for ( i = 0; i < sch2->tbs/8; ++i) {
//                        printf("%02x", sib1Reverse[i]);
//                    }
//        			printf("\n");

                    if(is_all_zero == 0)
                    {
        			SIB1_Info resultsSib1;
        	        // SIB1_Info resultsSib1;
        	        decode_sib1_validated(sib1Reverse, sch2->tbs/8, &resultsSib1);
        	        strcpy(resultsSib1.plmn, resultsSib1.mcc);
        	        strcat(resultsSib1.plmn, resultsSib1.mnc);

        	        strcpy(resultsSib1.subplmn_1, resultsSib1.mcc);
        	        strcat(resultsSib1.subplmn_1, resultsSib1.mnc);

        	        strcpy(resultsSib1.subplmn_2, resultsSib1.mcc_2);
        	        strcat(resultsSib1.subplmn_2, resultsSib1.mnc_2);

        	        strcpy(resultsSib1.subplmn_3, resultsSib1.mcc_3);
        	        strcat(resultsSib1.subplmn_3, resultsSib1.mnc_3);

                    if((strcmp(resultsSib1.mcc,"452")==0) && ((strcmp(resultsSib1.mnc,"02")==0))) // or 440 50
                    {
                    	CPRI_ENA = 1;
                    }

                    const char *permitted_signal;
                    const char *allow_signal;
                    permitted_signal = malloc(10);
                    allow_signal = malloc(20);
                    if(CPRI_ENA)
                    {
                    	permitted_signal = "Yes";
                    	allow_signal = "Enable";
                    }
                    else
                    {
                    	permitted_signal = "No";
                    	allow_signal = "Disable";
                    }

////                    printf("|  SIB1 DECODE SUCCESSFUL                                                                             |\n");
//            		printf("+-------------------------------------------------------------------------------------------------------+\n");
//            		printf("|  LTE CELL SYSTEM INFORMATION  - Mobile Network Operator  MNO #%d                                       |\n",numberMNO_detected);
//            		printf("+------+-----------+-----+-----+--------------+-------------+-----------+----------+--------------------+\n");
//            		printf("| PCI  | Bandwidth | MCC | MNC | CellIdentity |     RSRP    |   RSRQ    |   SINR   | Permitted Signal   |\n");
//            		printf("+------+-----------+-----+-----+--------------+-------------+-----------+----------+--------------------+\n");
//            		printf("| %4d | %5d MHz |%4s | %3s | %12u | %5.2f dBm | %6.2f dB  | %5.2f dB | %10s         |\n",
//            		       sss->ncellid,
//            		       BW,
//            		       resultsSib1.mcc,
//            		       resultsSib1.mnc,
//            		       resultsSib1.cell_identity,
//            		       crs_pwr_o,
//            		       rsrq_o,
//            		       sinr_o,
//            		       permitted_signal);
//            		printf("+------+-----------+-----+-----+--------------+-------------+-----------+----------+--------------------+\n");


        	        // Save PLMN Cache
//            			printf("current band: %d", current_band_idx);


//            			if (bandIdx >= 1 && bandIdx <= 10) {
//            			    g_plmn_cache[bandIdx].is_valid = 1;
//            			    g_plmn_cache[bandIdx].band = bandIdx;
//            			    g_plmn_cache[bandIdx].pci = sss->ncellid;
//            			    g_plmn_cache[bandIdx].bw = BW;
//            			    strncpy(g_plmn_cache[bandIdx].mcc, resultsSib1.mcc, 3);
//            			    strncpy(g_plmn_cache[bandIdx].mnc, resultsSib1.mnc, 3);
//            			    g_plmn_cache[bandIdx].cell_identity = resultsSib1.cell_identity;
//            			    g_plmn_cache[bandIdx].rsrp = crs_pwr_o;
//            			    g_plmn_cache[bandIdx].rsrq = rsrq_o;
//            			    g_plmn_cache[bandIdx].sinr = sinr_o;
//            			    g_plmn_cache[bandIdx].cpri_status = CPRI_ENA;
//
////            			    time_t t = time(NULL);
////            			    struct tm *tm_info = localtime(&t);
////            			    strftime(g_plmn_cache[bandIdx].timestamp, 16, "%y%m%d-%H:%M", tm_info);
//            			}
//                        printf("LTE Center Frequency is detected: %d \n\n",(int)lteref[lterefIndex]);

                        int eNodeB_ID, bandIndicator;
                        eNodeB_ID = resultsSib1.cell_identity;
                        bandIndicator = resultsSib1.band_id;

//                        printf("Band Indicator: %d \n",bandIndicator);
                        // =============================================================================
                        // Define RAT and LTE Frequency Band that detected: Example: band "b4/b5/b12/b13/b25"
                        int EARFCN;
                        const char *ltebandIndicator;
                        const char *lteRAT;
                        lteRAT = "LTE";
                        int half_bw = (BW == 1) ? 700 :(BW*500);

                        if(bandIdx == 4)
						 {
							int current_freq = (int)lteref[lterefIndex];
							if ((current_freq + half_bw) > 2155000)
							{
								ltebandIndicator = "b66";
								EARFCN = ((int)lteref[lterefIndex] - 2110000)/100 + 66436;

							}
							else
							{
								ltebandIndicator = "b4";
								EARFCN = ((int)lteref[lterefIndex] - 2110000)/100 + 1950;

							}
						 }
						 if(bandIdx == 3)
						 {
							int current_freq = (int)lteref[lterefIndex];
							if ((current_freq + half_bw)  > 1990000 )
							{
								ltebandIndicator = "b25";
								EARFCN = ((int)lteref[lterefIndex] - 1930000)/100 + 8040;

							}
							else
							{
								ltebandIndicator = "b2";
								EARFCN = ((int)lteref[lterefIndex] - 1930000)/100 + 600;
							}
	//							else
	//							{
	//								ltebandIndicator = "N/A";
	//								EARFCN = 0;
	//							}
						 }
						 if(bandIdx == 2)
						 {
							if (bandIndicator == 4)
							{
								ltebandIndicator = "b5";
								EARFCN = ((int)lteref[lterefIndex] - 869000)/100 + 824;
							}
							else
							{
								ltebandIndicator = "N/A";
								EARFCN = 0;
							}
						 }
						 if(bandIdx == 1)
						 {
							if (bandIndicator == 12)
							{
								ltebandIndicator = "b13";
								EARFCN = ((int)lteref[lterefIndex] - 746000)/100 + 5180;
							}
							else if (bandIndicator == 11)
							{
								ltebandIndicator = "b12";
								EARFCN = ((int)lteref[lterefIndex] - 729000)/100 + 5010;
							}
							else
							{
								ltebandIndicator = "N/A";
								EARFCN = 0;
							}
						 }
                        // =============================================================================


                        // =============================================================================
                        // Define Mobile Network Operator Name
                        const char *LTE_MCC;
                        const char *LTE_MNC;
                        const char *MNO_Name;
                        LTE_MCC = resultsSib1.mcc;
                        LTE_MNC = resultsSib1.mnc;
//                        if ((strcmp(LTE_MCC, "310") == 0) && (strcmp(LTE_MNC, "410") == 0))
//                        {
//                            MNO_Name = "AT&T";
//                        }
//                        else if ((strcmp(LTE_MCC, "311") == 0) && (strcmp(LTE_MNC, "480") == 0))
//                        {
//                            MNO_Name = "Verizon";
//                        }
//                        else if ((strcmp(LTE_MCC, "310") == 0) && (strcmp(LTE_MNC, "160") == 0))
//                        {
//                            MNO_Name = "T-Mobile";
//                        }
//                        else if ((strcmp(LTE_MCC, "313") == 0) && (strcmp(LTE_MNC, "340") == 0))
//                        {
//                            MNO_Name = "Dish Network";
//                        }
//                        else
//                        {
//                            MNO_Name = "N/A";
//                        }
                        MNO_Name = lookup_mno_name(LTE_MCC, LTE_MNC);
                        //============================================================================

                        // =============================================================================
                        // Define Final Decoding Table for each Band
                        if(bandIdx == 1)
                        {
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].RAT, lteRAT, sizeof(gLteTable[bandIdx-1][numberMNO_detected].RAT) - 1);
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].FreqBandIndicator, ltebandIndicator, sizeof(gLteTable[bandIdx-1][numberMNO_detected].FreqBandIndicator) - 1);
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].MCC, resultsSib1.mcc, sizeof(gLteTable[bandIdx-1][numberMNO_detected].MCC) - 1);
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].MNC, resultsSib1.mnc, sizeof(gLteTable[bandIdx-1][numberMNO_detected].MNC) - 1);

							strcpy(gLteTable[bandIdx-1][numberMNO_detected].plmn, gLteTable[bandIdx-1][numberMNO_detected].MCC);
					        strcat(gLteTable[bandIdx-1][numberMNO_detected].plmn, gLteTable[bandIdx-1][numberMNO_detected].MNC);

							strncpy(gLteTable[bandIdx-1][numberMNO_detected].MNO_Name, MNO_Name, sizeof(gLteTable[bandIdx-1][numberMNO_detected].MNO_Name) - 1);
							gLteTable[bandIdx-1][numberMNO_detected].PCI = sss->ncellid;
							gLteTable[bandIdx-1][numberMNO_detected].nRBDL = (int)NDLRB;
							gLteTable[bandIdx-1][numberMNO_detected].eNodeB_ID = eNodeB_ID;
							gLteTable[bandIdx-1][numberMNO_detected].EARFCN = EARFCN;
							gLteTable[bandIdx-1][numberMNO_detected].RSRP = (short)roundf(crs_pwr_o);
							gLteTable[bandIdx-1][numberMNO_detected].RSRQ = (short)roundf(rsrq_o);
							gLteTable[bandIdx-1][numberMNO_detected].SINR = (short)roundf(sinr_o);
							gLteTable[bandIdx-1][numberMNO_detected].centerFreq = (int)lteref[lterefIndex];
                        }


                        if(bandIdx == 2)
                        {
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].RAT, lteRAT, sizeof(gLteTable[bandIdx-1][numberMNO_detected].RAT) - 1);
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].FreqBandIndicator, ltebandIndicator, sizeof(gLteTable[bandIdx-1][numberMNO_detected].FreqBandIndicator) - 1);
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].MCC, resultsSib1.mcc, sizeof(gLteTable[bandIdx-1][numberMNO_detected].MCC) - 1);
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].MNC, resultsSib1.mnc, sizeof(gLteTable[bandIdx-1][numberMNO_detected].MNC) - 1);

							strcpy(gLteTable[bandIdx-1][numberMNO_detected].plmn, gLteTable[bandIdx-1][numberMNO_detected].MCC);
							strcat(gLteTable[bandIdx-1][numberMNO_detected].plmn, gLteTable[bandIdx-1][numberMNO_detected].MNC);

							strncpy(gLteTable[bandIdx-1][numberMNO_detected].MNO_Name, MNO_Name, sizeof(gLteTable[bandIdx-1][numberMNO_detected].MNO_Name) - 1);
							gLteTable[bandIdx-1][numberMNO_detected].PCI = sss->ncellid;
							gLteTable[bandIdx-1][numberMNO_detected].nRBDL = (int)NDLRB;
							gLteTable[bandIdx-1][numberMNO_detected].eNodeB_ID = eNodeB_ID;
							gLteTable[bandIdx-1][numberMNO_detected].EARFCN = EARFCN;
							gLteTable[bandIdx-1][numberMNO_detected].RSRP = (short)roundf(crs_pwr_o);
							gLteTable[bandIdx-1][numberMNO_detected].RSRQ = (short)roundf(rsrq_o);
							gLteTable[bandIdx-1][numberMNO_detected].SINR = (short)roundf(sinr_o);
							gLteTable[bandIdx-1][numberMNO_detected].centerFreq = (int)lteref[lterefIndex];
                        }

                        if(bandIdx == 3)
                        {
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].RAT, lteRAT, sizeof(gLteTable[bandIdx-1][numberMNO_detected].RAT) - 1);
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].FreqBandIndicator, ltebandIndicator, sizeof(gLteTable[bandIdx-1][numberMNO_detected].FreqBandIndicator) - 1);
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].MCC, resultsSib1.mcc, sizeof(gLteTable[bandIdx-1][numberMNO_detected].MCC) - 1);
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].MNC, resultsSib1.mnc, sizeof(gLteTable[bandIdx-1][numberMNO_detected].MNC) - 1);

							strcpy(gLteTable[bandIdx-1][numberMNO_detected].plmn, gLteTable[bandIdx-1][numberMNO_detected].MCC);
							strcat(gLteTable[bandIdx-1][numberMNO_detected].plmn, gLteTable[bandIdx-1][numberMNO_detected].MNC);

							strncpy(gLteTable[bandIdx-1][numberMNO_detected].MNO_Name, MNO_Name, sizeof(gLteTable[bandIdx-1][numberMNO_detected].MNO_Name) - 1);
							gLteTable[bandIdx-1][numberMNO_detected].PCI = sss->ncellid;
							gLteTable[bandIdx-1][numberMNO_detected].nRBDL = (int)NDLRB;
							gLteTable[bandIdx-1][numberMNO_detected].eNodeB_ID = eNodeB_ID;
							gLteTable[bandIdx-1][numberMNO_detected].EARFCN = EARFCN;
							gLteTable[bandIdx-1][numberMNO_detected].RSRP = (short)roundf(crs_pwr_o);
							gLteTable[bandIdx-1][numberMNO_detected].RSRQ =(short)roundf(rsrq_o);
							gLteTable[bandIdx-1][numberMNO_detected].SINR = (short)roundf(sinr_o);
							gLteTable[bandIdx-1][numberMNO_detected].centerFreq = (int)lteref[lterefIndex];
                        }

                        if(bandIdx == 4)
                        {
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].RAT, lteRAT, sizeof(gLteTable[bandIdx-1][numberMNO_detected].RAT) - 1);
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].FreqBandIndicator, ltebandIndicator, sizeof(gLteTable[bandIdx-1][numberMNO_detected].FreqBandIndicator) - 1);
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].MCC, resultsSib1.mcc, sizeof(gLteTable[bandIdx-1][numberMNO_detected].MCC) - 1);
							strncpy(gLteTable[bandIdx-1][numberMNO_detected].MNC, resultsSib1.mnc, sizeof(gLteTable[bandIdx-1][numberMNO_detected].MNC) - 1);
							strcpy(gLteTable[bandIdx-1][numberMNO_detected].plmn, gLteTable[bandIdx-1][numberMNO_detected].MCC);
							strcat(gLteTable[bandIdx-1][numberMNO_detected].plmn, gLteTable[bandIdx-1][numberMNO_detected].MNC);

							strncpy(gLteTable[bandIdx-1][numberMNO_detected].MNO_Name, MNO_Name, sizeof(gLteTable[bandIdx-1][numberMNO_detected].MNO_Name) - 1);
							gLteTable[bandIdx-1][numberMNO_detected].PCI = sss->ncellid;
							gLteTable[bandIdx-1][numberMNO_detected].nRBDL = (int)NDLRB;
							gLteTable[bandIdx-1][numberMNO_detected].eNodeB_ID = eNodeB_ID;
							gLteTable[bandIdx-1][numberMNO_detected].EARFCN = EARFCN;
							gLteTable[bandIdx-1][numberMNO_detected].RSRP = (short)roundf(crs_pwr_o);
							gLteTable[bandIdx-1][numberMNO_detected].RSRQ = (short)roundf(rsrq_o);
							gLteTable[bandIdx-1][numberMNO_detected].SINR = (short)roundf(sinr_o);
							gLteTable[bandIdx-1][numberMNO_detected].centerFreq = (int)lteref[lterefIndex];
                        }
                        numberMNO_detected ++;
                    }
                    else
                    {
//                      printf("SIB1 IS NOT DETECTED!\n");
                        CPRI_ENA = 0;
                    }
                }
                else
                {
                    printf("SIB1 IS NOT DETECTED!\n");
                    CPRI_ENA = 0;
                }
            }
        }
    }
  }

 	printf("Total Mobile Network Operator is detected in BAND %s : %d MNOs \n\n",bandName,numberMNO_detected);
#if PRINTF_EN
    if(bandIdx == 1)
    {
    	show4gTable(ltebandName,numberMNO_detected,gLteTable[bandIdx-1]);
    }

    if(bandIdx == 2)
    {
    	show4gTable(ltebandName,numberMNO_detected,gLteTable[bandIdx-1]);
    }

    if(bandIdx == 3)
    {
    	show4gTable(ltebandName,numberMNO_detected,gLteTable[bandIdx-1]);
    }

    if(bandIdx == 4)
    {
    	show4gTable(ltebandName,numberMNO_detected,gLteTable[bandIdx-1]);
    }

#endif
//    printf("CPRI Enable after decoding: %d \n\n", CPRI_ENA);
    setEnaCPRI(pdev, CPRI_ENA);
//    getDataAllRegister(pdev);



    //free memory
    free(datasts);
    free(datapdsch1);
    free(datapdsch2);
    free(pss);
    free(sss);
    free(bch);
    free(pwr);
    free(cfi);
    free(dci);
    free(sch1);
    free(sch2);

    return 0;
}

 //List PLMN Cache
void list_plmn_lte_cache_all(void) {
    int found = 0;

    printf("\n+-----------+------+-----------+-----+-----+--------------+------------+-----------+----------+--------------------+\n");
    printf("| Band_idx  | PCI  | Bandwidth | MCC | MNC | CellIdentity |     RSRP   |    RSRQ   |   SINR   | Permitted Signal   |\n");
    printf("+-----------+------+-----------+-----+-----+--------------+------------+-----------+----------+--------------------+\n");

    for (int i = 1; i <= 10; i++) {
        if (g_plmn_cache[i].is_valid) {
            found = 1;
            g_plmn_cacheObj *s = &g_plmn_cache[i];
            printf("| %9d | %4d | %5d MHz | %3s | %3s | %12u | %7.2f dBm | %6.2f dB | %5.2f dB | %-18s |\n",
        		 s->band,
        		 s->pci,
    			 s->bw,
    			 s->mcc,
    			 s->mnc,
    			 s->cell_identity,
    			 s->rsrp,
    			 s->rsrq,
    			 s->sinr,
    			 s->cpri_status ? "Enable" : "Disable");
        }
    }

    if (!found) {
        printf("|                        No band has been successfully detected yet. !                                  |\n");
    }

    printf("+-----------+------+-----------+-----+-----+--------------+------------+-----------+----------+--------------------+\n");
}

//  END. Define 4G LTE PLMN Funtions
// ========================================================================================




// ========================================================================================
//  Define 5G NR PLMN Funtions
// ========================================================================================
static int mode_sel = 0; // mode:0 FDD, mode:1 TDD

int getPlmn5gCtrlReg(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_CTRL;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

void setPlmn5gSSBOffset(struct plmn_struct *pdev, int SSBOffset)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_SSB_FREQ_OFFSET;
    FPGA_outl(ioaddr,SSBOffset);
}

void setPlmn5gPhase0(struct plmn_struct *pdev, uint32_t phase0)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PHASESYM0;
    FPGA_outl(ioaddr,phase0);
}

void setPlmn5gPhase1(struct plmn_struct *pdev, uint32_t phase1)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PHASESYM1;
    FPGA_outl(ioaddr,phase1);
}

void setPlmn5gPhase2(struct plmn_struct *pdev, uint32_t phase2)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PHASESYM2;
    FPGA_outl(ioaddr,phase2);
}

void setPlmn5gPhase3(struct plmn_struct *pdev, uint32_t phase3)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PHASESYM3;
    FPGA_outl(ioaddr,phase3);
}

void setPlmn5gPhase4(struct plmn_struct *pdev, uint32_t phase4)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PHASESYM4;
    FPGA_outl(ioaddr,phase4);
}

void setPlmn5gPhase5(struct plmn_struct *pdev, uint32_t phase5)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PHASESYM5;
    FPGA_outl(ioaddr,phase5);
}

void setPlmn5gPhase6(struct plmn_struct *pdev, uint32_t phase6)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PHASESYM6;
    FPGA_outl(ioaddr,phase6);
}

void setPlmn5gPhase7(struct plmn_struct *pdev, uint32_t phase7)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PHASESYM7;
    FPGA_outl(ioaddr,phase7);
}

void setPlmn5gPhase8(struct plmn_struct *pdev, uint32_t phase8)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PHASESYM8;
    FPGA_outl(ioaddr,phase8);
}

void setPlmn5gPhase9(struct plmn_struct *pdev, uint32_t phase9)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PHASESYM9;
    FPGA_outl(ioaddr,phase9);
}

void setPlmn5gPhase10(struct plmn_struct *pdev, uint32_t phase10)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PHASESYM10;
    FPGA_outl(ioaddr,phase10);
}

void setPlmn5gPhase11(struct plmn_struct *pdev, uint32_t phase11)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PHASESYM11;
    FPGA_outl(ioaddr,phase11);
}

void setPlmn5gPhase12(struct plmn_struct *pdev, uint32_t phase12)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PHASESYM12;
    FPGA_outl(ioaddr,phase12);
}

void setPlmn5gPhase13(struct plmn_struct *pdev, uint32_t phase13)
{
    /* data */
    unsigned int ioaddr;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PHASESYM13;
    FPGA_outl(ioaddr,phase13);
}

void setPlmn5gSSBPeriod(struct plmn_struct *pdev, int SP)  // SP value denotes:  5: 5ms | 10: 10ms | 20: 20ms | 40: 40ms | 80: 80ms | 160: 160ms
{
    unsigned int ioaddr;
    unsigned int period;
    period = SP * 3840;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_NSAMP_PER_SSB_PERIOD;
    FPGA_outl(ioaddr, period);
}

int getPlmn5gPssStatus(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_PSS_DATABASE;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}
int getPlmn5gSssStatus(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_SSS_DATABASE;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}
int getPlmn5gMibStatus(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_MIB_DATABASE;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

int getPlmn5gCoresetStatus(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_CORESET_DB;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}
int getPlmn5gDciStatus(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_DCI_DATABASE;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}
int getPlmn5gSssPwr(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_SSS_PWR;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}
int getPlmn5gNiPwr(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_SS_NI_PWR;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}
int getPlmn5gRssi(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_RSSI;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}


long long int getPlmn5gSchStatus(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata1,iodata2;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_SCH0_DATABASE;
    iodata1 = FPGA_inl(ioaddr);
    iodata2 = FPGA_inl(ioaddr+4);
    return ((long long int)(iodata2) << 32 | iodata1);
}

int  getPlmn5gSch1Status(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_SCH0_DATABASE;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}
int  getPlmn5gSch2Status(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    ioaddr = pdev->plmn_reg_base + (PLMN_5G_SCH0_DATABASE + 4);
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}

int getPlmn5gSib1Data(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_SIB1_DATA;
    iodata = FPGA_inl(ioaddr);
    return (iodata);
}


int getPlmn5gFreqOffset(struct plmn_struct *pdev)
{
    unsigned int ioaddr, iodata;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_nrfreqOffs_O;
    iodata = FPGA_inw(ioaddr);
    return (iodata);
}


void setEnaCPRI_5g(struct plmn_struct *pdev, unsigned short val)
{
    unsigned int ioaddr;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_CPRI_ENA;
    FPGA_outw(ioaddr, val);
}

void setPlmn5gBandNR(struct plmn_struct *pdev, unsigned short val)
{
    unsigned int ioaddr;
    pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_BAND_NR_SEL;
    FPGA_outw(ioaddr, val);
}

void setPlmn5gFreqShift(struct plmn_struct *pdev, int NRBandFreqShift)
{
    /* data */
    unsigned int ioaddr;
    int offset;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_NR_BAND_FREQ;
    offset = (int)(((double)NRBandFreqShift * 262144.0 / 15.0) + 0.5);         // 2*delta(f)/Fs*2^30
    FPGA_outl(ioaddr,offset);
}


uint16_t float2fi(float num)
{
	if(num == 1.0)
		return 16384;
	else if(num < 0)
		return (uint16_t)((int16_t)(num * 16384) + 65536);
	else
		return (uint16_t)(num * 16384);
}

void nrOfdmPhaseCompute_fdd(uint32_t center_freq, uint32_t *phase)
{
	int32_t cp[] = {160,144,144,144,144,144,144,160,144,144,144,144,144,144};
	int i;
	float phase_real;
	float phase_imag;
	int32_t mu_start = 0;
	for(i = 0;i < 14; i++)
	{
		phase_real = cos(2 * PI * center_freq * (float)(-mu_start - cp[i]) / 30720);
		phase_imag = -sin(2 * PI * center_freq * (float)(-mu_start - cp[i]) / 30720);
		mu_start = mu_start + cp[i] + 2048;
		phase[i] = (float2fi(phase_imag) << 16) | float2fi(phase_real);
	}
}


void nr_show_MIB_info(ncellinfo_t *cellPtr)
{
    unsigned int cellbarred;
    unsigned int sib1Config;
    unsigned int scsCommon;
    unsigned int typeAPos;
    unsigned int issb;
    unsigned int kssb;
    unsigned int sfn;

 	printf(":------------------------------------------------------------------------------------------:\n");
	printf(":         :                                MIB INFO                                        :\n");
	printf(": CELL ID :--------------------------------------------------------------------------------:\n");
	printf(":         :  SFN : kssb : issb : TypeAPos : scsCommon : sib1Config : cellBarred            :\n");
	printf(":------------------------------------------------------------------------------------------:\n");


    cellbarred = cellPtr->bch.cellbarred;
    sib1Config = cellPtr->bch.sib1Config;
    scsCommon = cellPtr->bch.scsCommon;
    typeAPos = cellPtr->bch.typeAPos;
    issb = cellPtr->bch.issb;
    kssb = cellPtr->bch.kssb;
    sfn = cellPtr->bch.sfn;

	printf(":  %4d   : %4d : %4d : %4d : %8d : %9d : %10d : %10d            :\n",cellPtr->sss.ncellid,sfn,kssb,issb,typeAPos,scsCommon,sib1Config,cellbarred);
	printf(":------------------------------------------------------------------------------------------:\n");
}

void nr_show_DCI_info(ndlcch_t *dciPtr, unsigned int nCellID)
{
    unsigned int freqres;
    unsigned int timeres;
    unsigned int mcs;
    unsigned int vrb2prbmapping;
    unsigned int rv;
    unsigned int siindicator;

    freqres = dciPtr->freqres;
    timeres = dciPtr->timeres;
    mcs = dciPtr->mcs;
    vrb2prbmapping = dciPtr->vrb2prbmapping;
    rv = dciPtr->rv;
    siindicator = dciPtr->siindicator;

	printf(":------------------------------------------------------------------------------------------:\n");
	printf(":         :                                DCI INFO                                        :\n");
	printf(": CELL ID :--------------------------------------------------------------------------------:\n");
	printf(":         : Freq Domain res : Time Domain res : Mcs : VrbtoPrb Mapping : RV : SI Indicator :\n");
	printf(":------------------------------------------------------------------------------------------:\n");
	printf(":  %4d   : %15d : %15d : %3d : %16d : %2d : %12d :\n",nCellID,freqres,timeres,mcs,vrb2prbmapping,rv,siindicator);
	printf(":------------------------------------------------------------------------------------------:\n");

}

void nr_show_PDSCH_info(npdsch_t *pdschPtr, ndlsch_t *dlschPtr , unsigned int nCellID)
{
    unsigned int vrblen;
    unsigned int vrbstart;
    unsigned int fsym;
    unsigned int lsym;
    unsigned int tbs;
    char *mappingtype;

    vrblen = pdschPtr->vrblen;
    vrbstart = pdschPtr->vrbstart;
    fsym = pdschPtr->fsym;
    lsym = pdschPtr->lsym;
    tbs = dlschPtr->tbs;

    if(pdschPtr->mappingtype == 0)
        mappingtype = "A";
    else
        mappingtype = "B";

    printf(":------------------------------------------------------------------------------------------:\n");
	printf(":         :                           PDSCH CONFIGURATION                                  :\n");
	printf(": CELL ID :--------------------------------------------------------------------------------:\n");
	printf(":         : VRB Length : VRB Start : First Symbol : Symbol Length : Mapping Type :   TBS   :\n");
	printf(":------------------------------------------------------------------------------------------:\n");
	printf(":  %4d   : %10d : %9d : %12d : %13d :%12s  : %5d   :\n",nCellID,vrblen,vrbstart,fsym,lsym,mappingtype,tbs);
	printf(":------------------------------------------------------------------------------------------:\n");
}


void show5gTable(char bandName[], int total_MNO, NR_TABLE_t NR_TABLE[])
{
    int i;
    printf("\n===============================================================================================================================\n");
    printf(" AD3T PLMN DETECTION - NR \n");
    printf(" BAND %s \n", bandName);
    printf("===============================================================================================================================\n");

    printf("%-3s | %-6s | %-5s | %-6s | %-7s | %-15s | %-3s | %-5s | %-10s | %-8s | %-7s | %-7s | %-6s\n",
           "No.", "RAT", "BAND", "SCS", "MCC-MNC", "OPERATOR", "PCI", "NRBDL", "gNodeB_ID", "NR-ARFCN", "RSRP", "RSRQ", "SINR");
    printf("-------------------------------------------------------------------------------------------------------------------------------\n");

    for (i = 0; i < total_MNO; i++)
    {
        printf("%-3d | %-6s | %-5s | %-6s | %3s-%-3s | %-15s | %-3d | %-5d | %-10d | %-8d | %-7d | %-7d | %-6d\n",
               i,
               (NR_TABLE[i].RAT[0] != '\0')             ? NR_TABLE[i].RAT             : "N/A",
               (NR_TABLE[i].NRFreqIndicator[0] != '\0') ? NR_TABLE[i].NRFreqIndicator : "N/A",
               (NR_TABLE[i].scs[0] != '\0')             ? NR_TABLE[i].scs             : "N/A",
               (NR_TABLE[i].MCC[0] != '\0')             ? NR_TABLE[i].MCC             : "000",
               (NR_TABLE[i].MNC[0] != '\0')             ? NR_TABLE[i].MNC             : "00",
               (NR_TABLE[i].MNO_Name[0] != '\0')        ? NR_TABLE[i].MNO_Name        : "UNKNOWN",
               NR_TABLE[i].PCI,
               NR_TABLE[i].nRBDL,
               NR_TABLE[i].gNodeB_ID,
               NR_TABLE[i].NR_ARFCN,
               NR_TABLE[i].SS_RSRP,
               NR_TABLE[i].SS_RSRQ,
               NR_TABLE[i].SS_SINR);
    }
    printf("===============================================================================================================================\n\n");
}

NR_SIB1_Info nr_results;


int runPlmn5gSIB1(struct plmn_struct *pdev, int bandIdx) // plmnCenterFrequency in KHz
{
    // struct plmn5g_struct *pdev;
    // pdev = getPlmnDev();
//    int bandIdx = 0;
    int numref = 0;
    unsigned ssref[1000];
    unsigned nGscn[1000];
    unsigned nrCenterFreqTemp[1000];
    ncellinfo_t cellTable;

    int plmnCenterFrequency;

    const char *bandName;
    char nrbandName[8];

    unsigned int ioaddr, iodata;

     pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;

//     printf("Current band index: %d\n\n", bandIdx);
	 if(bandIdx == 4)
	 {
		numref = cal_ssref("n66",ssref,nrCenterFreqTemp,nGscn);
		plmnCenterFrequency = 2155000;
		bandName = "2.1G";
		strncpy(nrbandName, "2.1G", sizeof(nrbandName) - 1);
		nrbandName[sizeof(nrbandName) - 1] = '\0';
	 }
	 else if (bandIdx == 3)
	 {
		numref = cal_ssref("n25",ssref,nrCenterFreqTemp,nGscn);
		plmnCenterFrequency = 1962500;
		bandName = "1.9G";
		strncpy(nrbandName, "1.9G", sizeof(nrbandName) - 1);
		nrbandName[sizeof(nrbandName) - 1] = '\0';
	 }
	 else if (bandIdx == 2)
	 {
		numref = cal_ssref("n5",ssref,nrCenterFreqTemp,nGscn);
		plmnCenterFrequency = 881500;
		bandName = "800M";
		strncpy(nrbandName, "N/A", sizeof(nrbandName) - 1);
		nrbandName[sizeof(nrbandName) - 1] = '\0';
	 }
	 else if (bandIdx == 1)
	 {
		numref = cal_ssref("n12",ssref,nrCenterFreqTemp,nGscn);
		plmnCenterFrequency = 742500;
		bandName = "700M";
		strncpy(nrbandName, "N/A", sizeof(nrbandName) - 1);
		nrbandName[sizeof(nrbandName) - 1] = '\0';
	 }
    // printf("Number of SSB reference for band %d is %d\n", bandIdx, numref);

//    printf("Current NR Center Frequency : %d [kHz]\n\n", plmnCenterFrequency);
    int SSB_period;
    SSB_period = 10;
    setPlmn5gSSBPeriod(pdev,SSB_period);

    int Lmax;
    Lmax= 4;
    int mode_i;
    mode_i = 1;
    ioaddr = pdev->plmn_reg_base + PLMN_5G_CTRL;
   //set mode 1, freq compensation enable and Lmax = 4
    iodata = (mode_i << PLMN_5G_CTRL_MODE) | (1 << PLMN_5G_CTRL_FO_ENA) | (1 << PLMN_5G_CTRL_AGC_ENA) | (Lmax << PLMN_5G_CTRL_LMAX);
    FPGA_outl(ioaddr,iodata);

    int i, issref,nFreq;
    unsigned int freq_ref;
//    float foffset;
    uint32_t phase[14];
    int doneStatus=0;
//    int targetCell;

    int *dataStatus = malloc(sizeof(int));
    npss_t *pss = malloc(sizeof(npss_t));
    nsss_t *sss = malloc(sizeof(nsss_t));;
    nbch_t *bch = malloc(sizeof(nbch_t));
    ndlcch_t *dlcch = malloc(sizeof(ndlcch_t));
    npdsch_t *pdsch = malloc(sizeof(npdsch_t));
    ndlsch_t *dlsch = malloc(sizeof(ndlsch_t));
    npwr_t *pwr = malloc(sizeof(npwr_t));

    char *nr_sib1;
    int numberCarrierDecoded = 0;
      for(issref = 0; issref <numref; issref++)
      {
        freq_ref = ssref[issref];
//         printf("Start searching with SSB reference %d, freq_ref %u KHz\n", issref, freq_ref);
//         printf("plmnCenterFrequency %d KHz\n", plmnCenterFrequency);
//         printf("freq offset %d KHz\n", plmnCenterFrequency - freq_ref);
        if (abs((int)plmnCenterFrequency - (int)freq_ref) > 49140)
        {
            continue;
        }


        int nrFreqShift = 0;
        nrFreqShift = (int)plmnCenterFrequency -(int)nrCenterFreqTemp[issref];
//        printf("nrFreqShift: %d [kHz]\n",nrFreqShift);
		setPlmn5gFreqShift(pdev,nrFreqShift);
		usleep(100); // sleep 0.1ms

//		printf("nrCenterFreqTemp of nr search: %d [kHz] \n",(int)nrCenterFreqTemp[issref]);
//		printf("FreqOffset of nr search: %d [kHz] \n",(int)plmnCenterFrequency -(int)nrCenterFreqTemp[issref]);

        int SSBOffset;
        SSBOffset = (int)((float)((float)(nrCenterFreqTemp[issref]) - (int)freq_ref)*1048576/15);
//        printf("freq offset %d in unit of subcarrier spacing\n", SSBOffset);

//        SSBOffset = (int)(foffset * 1073741824); // FreqOffset_i 32.30  , 1073741824=2^30

        // SSBOffset = -88368836;

        setPlmn5gSSBOffset(pdev, SSBOffset);

//         printf("SSB offset %d\n", SSBOffset);

        // Setup phase compensation for each symbol (cause by SSB shift)
        nrOfdmPhaseCompute_fdd((uint32_t)freq_ref, phase);  // Calculate PHASE_SYM0 -> 13

        // printf("Phase compensation values for each symbol:\n");
        // for(i = 0; i < 14; i++)        {
        //     printf("Symbol %d: Phase compensation value: %u\n", i, phase[i]);
        // }

        setPlmn5gPhase0(pdev, phase[0]);  // send PHASE_SYM0 to FPGA
        setPlmn5gPhase1(pdev, phase[1]);  ///.......
        setPlmn5gPhase2(pdev, phase[2]);
        setPlmn5gPhase3(pdev, phase[3]);
        setPlmn5gPhase4(pdev, phase[4]);
        setPlmn5gPhase5(pdev, phase[5]);
        setPlmn5gPhase6(pdev, phase[6]);
        setPlmn5gPhase7(pdev, phase[7]);
        setPlmn5gPhase8(pdev, phase[8]);
        setPlmn5gPhase9(pdev, phase[9]);
        setPlmn5gPhase10(pdev, phase[10]);
        setPlmn5gPhase11(pdev, phase[11]);
        setPlmn5gPhase12(pdev, phase[12]);
        setPlmn5gPhase13(pdev, phase[13]);

        *dataStatus = getPlmn5gPssStatus(pdev);    // check PSS register before decoding
        // printf("PSS status before decoding SIB1 %x\n", *dataStatus);
        // Start SIB1 decoding with mode 1 (only main Cell)
        ioaddr = pdev->plmn_reg_base + PLMN_5G_CTRL;
        // start pss
        iodata |=  (1 << PLMN_5G_CTRL_STR_PSS);  // send bit "1"
        FPGA_outl(ioaddr,iodata);
        iodata &=  ~(1 << PLMN_5G_CTRL_STR_PSS); // send bit "0"
        FPGA_outl(ioaddr,iodata);

        *dataStatus = getPlmn5gPssStatus(pdev);   // read PSS status
        // printf("PSS status before decoding SIB1 2nd %x\n", *dataStatus);

        doneStatus = getPlmn5gPssStatus(pdev);    // PSS Status:  detected | PSS_count |....|PSSdone
        for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
        {
            doneStatus = getPlmn5gPssStatus(pdev);
            if((doneStatus & 0x1))
            {
                break;
            }
            //milliseconds_sleep(1);
             usleep(100); // sleep 0.1ms
        }

        *dataStatus = getPlmn5gPssStatus(pdev);          //
        // printf("PSS status %x\n", *dataStatus);
        memcpy((void *) pss,(void *) dataStatus,sizeof(npss_t)); // parsing data into fields
        // printf("PSS count %d\n",pss->count);
        if(pss->count == 0)
        {
            // printf("Offset between SSB ref frequency and channel center frequency is %d KHz\n", (int)freq_ref-plmnCenterFrequency);
            if((((int)freq_ref-plmnCenterFrequency) > 46400) || (issref == numref))
            {
//                printf("PSS is NOT detected! \n");
                break;
            }
            else
            {
                continue;
            }
        }

        // printf("Start SSS decoding with SSB reference %d\n", issref);
        doneStatus = getPlmn5gSssStatus(pdev);
        for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
        {
            doneStatus = getPlmn5gSssStatus(pdev);
            if((doneStatus & 0x1))
            {
                break;
            }
            //milliseconds_sleep(1);
             usleep(100); // sleep 0.1ms
        }
        // printf("SSS decoding DONE \n");
        // printf("SSS status %x\n", *dataStatus);
        *dataStatus = getPlmn5gSssStatus(pdev);
        memcpy((void *) sss,(void *) dataStatus,sizeof(nsss_t));

        if((((int)freq_ref-plmnCenterFrequency) > 46400) || (issref == numref))
        {
            if(sss->detected == 0)
            {
//                printf("SSS is NOT detected! \n");
                break;
            }
            else
            {
                //
                cellTable.sss = *sss;
//                targetCell = sss->ncellid;
                break;  // break because search done for all ssref
            }
        }
        else
        {
            if(sss->detected == 0)
            {
                continue;
            }
            else
            {
                //
                cellTable.sss = *sss;
//                targetCell = sss->ncellid;
                // not break in here, need to find SSB location with best SSS RSRP
            }
        }

        // check MIB decoding status
        doneStatus = getPlmn5gMibStatus(pdev);
        for (i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
        {
            doneStatus = getPlmn5gMibStatus(pdev);
            if((doneStatus & 0x1))
            {
                break;
            }
            usleep(100); // sleep 0.1ms
        }
        *dataStatus = getPlmn5gMibStatus(pdev);
        memcpy((void *) bch,(void *) dataStatus,sizeof(nbch_t));

        if((((int)freq_ref-plmnCenterFrequency) > 46400) || (issref == numref))
        {
            if(bch->detected == 0)
            {
                break;
            }
        }
        else
        {
            if(bch->detected == 0)
            {
                continue;
            }
        }

        pwr->sss_pwr = getPlmn5gSssPwr(pdev);
        pwr->rssi = getPlmn5gRssi (pdev);
        pwr->ni_pwr = getPlmn5gNiPwr(pdev);

		float sss_pwr;
		float rssi;
		float sss_ni;
		float ss_rsrq;
		float ss_sinr;
		sss_pwr = 10*log10((float)(pwr->sss_pwr) / 4194304) - 49.51 - 27;   // 27 = 10*log(512)
		rssi = 10*log10((float)(pwr->rssi) / 65536) - 49.51 - 27;
		sss_ni 	= 10*log10((float)(pwr->ni_pwr) / 4194304) - 49.51 - 27;
		ss_rsrq = sss_pwr - rssi + 10*log10(20);
		ss_sinr = sss_pwr - sss_ni;

//		printf("SS-RSRP: %.2f \n",sss_pwr);
//		printf("SS-RSRQ: %.2f \n",ss_rsrq);
//		printf("SS-SINR: %.2f \n",ss_sinr);

//        nr_show_MIB_info(&cellTable);

        //check DCI decoding status
        doneStatus = getPlmn5gDciStatus(pdev);
        for(i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
        {
            doneStatus = getPlmn5gDciStatus(pdev);
            // printf("DCI decoding status %x\n", doneStatus);
            if((doneStatus & 0x1))
            {
                // printf("DCI is DONE! \n");
                break;
            }
            usleep(100); // sleep 0.1ms
        }
        // printf("DCI decoding DONE \n");

        *dataStatus = getPlmn5gDciStatus(pdev);
        // printf("DCI status %x\n", *dataStatus);
        memcpy((void*) dlcch,(void *) dataStatus,sizeof(ndlcch_t));

        if(dlcch->detected == 1)
        {
//            nr_show_DCI_info(dlcch,sss->ncellid);
        }
        else
        {
            break;
        }

        // check PDSCH Param parsing done
        doneStatus = getPlmn5gSch1Status(pdev);
        for(i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
        {
            doneStatus = getPlmn5gSch1Status(pdev);
            if((doneStatus & 0x1))
            {
                break;
            }
             usleep(100); // sleep 0.1ms
        }
        *dataStatus = getPlmn5gSch1Status(pdev);
        memcpy((void*) pdsch,(void *) dataStatus,sizeof(npdsch_t));
        // nr_show_PDSCH_infor(pdsch, sss->ncellid);

        // check SIB1 decoding status
        doneStatus = getPlmn5gSch2Status(pdev);
        for(i = 0; i < PLMN_NUMBER_WATIING_STATUS; ++i)
        {
            doneStatus = getPlmn5gSch2Status(pdev);
            if((doneStatus & 0x1))
            {
                break;
            }
            usleep(100); // sleep 0.1ms
        }

        *dataStatus = getPlmn5gSch2Status(pdev);
        memcpy((void*) dlsch,(void *) dataStatus,sizeof(ndlsch_t));

        if(dlsch->crc_err == 0)
        {
//            nr_show_PDSCH_info(pdsch, dlsch, sss->ncellid);
//        }

	  uint8_t sib1_payload_buffer[2048];
	  uint8_t nr_sib1_byte;

//      printf("SIB1 Data: \n");
      for(i = 0; i < dlsch->tbs/8; i++)
      {
          ioaddr = pdev->plmn_reg_base + PLMN_5G_CTRL;
          iodata |=  (1 << PLMN_5G_CTRL_SIB1);
          FPGA_outl(ioaddr,iodata);
          iodata &=  ~(1 << PLMN_5G_CTRL_SIB1);
          FPGA_outl(ioaddr,iodata);
          nr_sib1_byte = (uint8_t) getPlmn5gSib1Data(pdev);
          uint8_t swapByteData = swap_bytes(nr_sib1_byte);
		  sib1_payload_buffer[i] = swapByteData;
//		  xil_printf("%02x",swapByteData);
      }
      int payload_size_in_bytes;
      payload_size_in_bytes =  dlsch->tbs/8;

      NR_SIB1_Info NR_SIB1_Params;
      memset(&NR_SIB1_Params, 0, sizeof(NR_SIB1_Info));
      decode_and_print_sib1(sib1_payload_buffer, payload_size_in_bytes, mode_sel, &NR_SIB1_Params);
//      printf("SSB Frequency that detected: %d [kHz]\n", freq_ref);


      // ============================================================================
      // Define the NR-ARFCN
      int kssb;
	 kssb = bch->kssb;
	 int fc_kHz;
	 int f_low;
	 int f_kssb;
	 int f_PointA;

	 f_kssb = freq_ref - (120*15) - kssb*15;
	 f_PointA = f_kssb - NR_SIB1_Params.offsetToPointA *15*12;
	 f_low = f_PointA + 15*12*NR_SIB1_Params.finalNRoffsetToCarrier;
	 fc_kHz = f_low + (NR_SIB1_Params.finalNRcarrierBW*15*6);

	 int arfcn;
	 arfcn = (int)(float)(fc_kHz /5); //b66. b25 < 3000Mhz


//            break;
//       printf("NR-ARFCN %d\n",arfcn);

       // ============================================================================
       // Define the final parameters of 5G NR PLMN
       const char *RAT_Name;
       RAT_Name = "NR";

       char NRFreqIndicator[10];
       sprintf(NRFreqIndicator, "n%ld", NR_SIB1_Params.finalNRfreqIndicator);

       const char *scsName;
       if(NR_SIB1_Params.finalNRscs == 0)
       {
    	   scsName = "15kHz";
       }
       else if(NR_SIB1_Params.finalNRscs == 1)
       {
    	   scsName = "30kHz";
       }
       else if(NR_SIB1_Params.finalNRscs == 2)
       {
    	   scsName = "60kHz";
       }
       else
       {
    	   scsName = "N/A";
       }

       int nRBDL;
       nRBDL = NR_SIB1_Params.finalNRcarrierBW;

       int gNodeB_ID;
       gNodeB_ID = NR_SIB1_Params.gnb_id;

       // Define Mobile Network Operator Name
       const char *NR_MCC;
       const char *NR_MNC;
       const char *MNO_Name;
       NR_MCC = NR_SIB1_Params.mcc;
       NR_MNC = NR_SIB1_Params.mnc;
//       if ((strcmp(NR_MCC, "310") == 0) && (strcmp(NR_MNC, "410") == 0))
//       {
//           MNO_Name = "AT&T";
//       }
//       else if ((strcmp(NR_MCC, "311") == 0) && (strcmp(NR_MNC, "480") == 0))
//       {
//           MNO_Name = "Verizon";
//       }
//       else if ((strcmp(NR_MCC, "310") == 0) && (strcmp(NR_MNC, "160") == 0))
//       {
//           MNO_Name = "T-Mobile";
//       }
//       else if ((strcmp(NR_MCC, "313") == 0) && (strcmp(NR_MNC, "340") == 0))
//       {
//           MNO_Name = "Dish Network";
//       }
//       else
//       {
//           MNO_Name = "N/A";
//       }
       MNO_Name = lookup_mno_name(NR_MCC, NR_MNC);
       // Define Final Decoding Table for each Band
       if(bandIdx == 3)
       {
			strncpy(gNRTable[bandIdx-1][numberCarrierDecoded].RAT, RAT_Name, sizeof(gNRTable[bandIdx-1][numberCarrierDecoded].RAT) - 1);
			strncpy(gNRTable[bandIdx-1][numberCarrierDecoded].NRFreqIndicator, NRFreqIndicator, sizeof(gNRTable[bandIdx-1][numberCarrierDecoded].RAT) - 1);
			strncpy(gNRTable[bandIdx-1][numberCarrierDecoded].scs, scsName, sizeof(gNRTable[bandIdx-1][numberCarrierDecoded].RAT) - 1);
			strncpy(gNRTable[bandIdx-1][numberCarrierDecoded].MCC, NR_SIB1_Params.mcc, sizeof(gNRTable[bandIdx-1][numberCarrierDecoded].MCC) - 1);
			strncpy(gNRTable[bandIdx-1][numberCarrierDecoded].MNC, NR_SIB1_Params.mnc, sizeof(gNRTable[bandIdx-1][numberCarrierDecoded].MNC) - 1);

			strcpy(gNRTable[bandIdx-1][numberCarrierDecoded].plmn, gNRTable[bandIdx-1][numberCarrierDecoded].MCC);
			strcat(gNRTable[bandIdx-1][numberCarrierDecoded].plmn, gNRTable[bandIdx-1][numberCarrierDecoded].MNC);

			strncpy(gNRTable[bandIdx-1][numberCarrierDecoded].MNO_Name, MNO_Name, sizeof(gNRTable[bandIdx-1][numberCarrierDecoded].MNO_Name) - 1);
			gNRTable[bandIdx-1][numberCarrierDecoded].PCI = sss->ncellid;
			gNRTable[bandIdx-1][numberCarrierDecoded].nRBDL = (int)nRBDL;
			gNRTable[bandIdx-1][numberCarrierDecoded].gNodeB_ID = gNodeB_ID;
			gNRTable[bandIdx-1][numberCarrierDecoded].NR_ARFCN = arfcn;
			gNRTable[bandIdx-1][numberCarrierDecoded].SS_RSRP = (short)roundf(sss_pwr);
			gNRTable[bandIdx-1][numberCarrierDecoded].SS_RSRQ = (short)roundf(ss_rsrq);
			gNRTable[bandIdx-1][numberCarrierDecoded].SS_SINR = (short)roundf(ss_sinr);
			gNRTable[bandIdx-1][numberCarrierDecoded].centerFreq = fc_kHz;
       }


       if(bandIdx == 4)
       {
			strncpy(gNRTable[bandIdx-1][numberCarrierDecoded].RAT, RAT_Name, sizeof(gNRTable[bandIdx-1][numberCarrierDecoded].RAT) - 1);
			strncpy(gNRTable[bandIdx-1][numberCarrierDecoded].NRFreqIndicator, NRFreqIndicator, sizeof(gNRTable[bandIdx-1][numberCarrierDecoded].RAT) - 1);
			strncpy(gNRTable[bandIdx-1][numberCarrierDecoded].scs, scsName, sizeof(gNRTable[bandIdx-1][numberCarrierDecoded].RAT) - 1);
			strncpy(gNRTable[bandIdx-1][numberCarrierDecoded].MCC, NR_SIB1_Params.mcc, sizeof(gNRTable[bandIdx-1][numberCarrierDecoded].MCC) - 1);
			strncpy(gNRTable[bandIdx-1][numberCarrierDecoded].MNC, NR_SIB1_Params.mnc, sizeof(gNRTable[bandIdx-1][numberCarrierDecoded].MNC) - 1);

			strcpy(gNRTable[bandIdx-1][numberCarrierDecoded].plmn, gNRTable[bandIdx-1][numberCarrierDecoded].MCC);
			strcat(gNRTable[bandIdx-1][numberCarrierDecoded].plmn, gNRTable[bandIdx-1][numberCarrierDecoded].MNC);

			strncpy(gNRTable[bandIdx-1][numberCarrierDecoded].MNO_Name, MNO_Name, sizeof(gNRTable[bandIdx-1][numberCarrierDecoded].MNO_Name) - 1);
			gNRTable[bandIdx-1][numberCarrierDecoded].PCI = sss->ncellid;
			gNRTable[bandIdx-1][numberCarrierDecoded].nRBDL = (int)nRBDL;
			gNRTable[bandIdx-1][numberCarrierDecoded].gNodeB_ID = gNodeB_ID;
			gNRTable[bandIdx-1][numberCarrierDecoded].NR_ARFCN = arfcn;
			gNRTable[bandIdx-1][numberCarrierDecoded].SS_RSRP = (short)roundf(sss_pwr);
			gNRTable[bandIdx-1][numberCarrierDecoded].SS_RSRQ = (short)roundf(ss_rsrq);
			gNRTable[bandIdx-1][numberCarrierDecoded].SS_SINR = (short)roundf(ss_sinr);
			gNRTable[bandIdx-1][numberCarrierDecoded].centerFreq = fc_kHz;
       }



       numberCarrierDecoded ++;

        }
    }

#if PRINTF_EN
    printf("Number of carrier that decoded for BAND %s :  %d Carriers [MNOs] \n", bandName, numberCarrierDecoded);

    if(bandIdx == 3)
    {
    	show5gTable(nrbandName,numberCarrierDecoded,gNRTable[bandIdx-1]);
    }

    if(bandIdx == 4)
    {
    	show5gTable(nrbandName,numberCarrierDecoded,gNRTable[bandIdx-1]);
    }
#endif
	free(dataStatus);
	free(pss);
	free(sss);
	free(bch);
	free(dlcch);
	free(pdsch);
	free(dlsch);
	free(pwr);

	return 0;
};



// extern void setBandSelect(int band_idx);
void mainPLmn(struct plmn_struct *pdev)
{
	int bandId = 0;
	pdev->plmn_reg_base = (unsigned int)PLMN_BASEADDRESS;

	for(bandId = 1 ; bandId <= 4; bandId++)
	{
		sleep(0.1);
		setPlmn4gBandLTE(pdev,bandId - 1); //select Band for LTE PLMN
		sleep(0.1);
		runPlmn4gSIB1(pdev, bandId); // For LTE

		if(bandId > 2)
		{
			setPlmn5gBandNR(pdev,bandId - 1); //select Band for NR PLMN
			sleep(0.1);
			runPlmn5gSIB1(pdev, bandId); // For NR
		}
	}
}



