#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include <sys/stat.h>
#include <fcntl.h>         // O_WRONLY
#include <unistd.h>        // write(), close()
#include "stddefs.h"
#include "config.h"
//#include "genlib.h"
#include "lte.h"
#include "repeater.h"
#include "fpga.h"
#include "psa.h"

#define DL_AMP_REG 		0x0008//0x70008/4
#define UL_AMP_REG 		0x000C//0x7000C/4
#define DL_LNA_REG 		0x0008//0x70008/4
#define UL_LNA_REG 		0x000C//0x7000C/4

extern int 				CurrentBand;

#define AMP_EN0 		0x10	//800M AMP DL
#define AMP_EN1 		0x20	//800M AMP UL
#define AMP_EN2 		0x40	//2100M AMP DL
#define AMP_EN3 		0x80	//2100M AMP UL
#define AMP_EN4 		0x100   //1700M AMP DL
#define AMP_EN5 		0x200   //1700M AMP UL



static char *bandType[3] = {"800M","1.7G","2.1G"};
static char *pathType[2] = {"DL","UL"};

extern int CurrentBand;


static void _AMP_EN(unsigned char path,unsigned short en_bit, unsigned char val)
{
}

static void _LNA_EN(unsigned char path,unsigned short en_bit, unsigned char val)
{
}

#define	PAM_CTL			0x0006
#define	LNA_CTL			0x0008

void confHpaOn(uchar band, uchar path, uchar onoff)
{
	struct repeater_struct 	*prpt;	
    struct psa_struct 	*ppsa;
	char 				idx;
	unsigned int 		ctrl;

    prpt = getRptDev();
	/* idx
	 * 0 : 800M DL		On 1
	 * 1 : 800M UL    	ON 2
	 * 2 : 1.7G DL      ON 4
	 * 3 : 1.7G UL      ON 8
	 * 4 : 2.1G DL      ON 10
	 * 5 : 2.1G UL      ON 20

	 */
    if (band >= 3 && path >= 2) {
    	printf("out of range for Band[%d], Path[%d]\n", band, path);
    }
    
    ppsa = getPsaDev();
	idx = band*2+path;
	ctrl = FPGA_inw(ppsa->psa_reg_base + PAM_CTL);

	ctrl = (onoff == 1) ? (ctrl | (0x1 << idx)) : (ctrl & ~(0x1 << idx));			
//	ctrl = (onoff == 0) ? (ctrl | (0x1 << idx)) : (ctrl & ~(0x1 << idx));			
	FPGA_outw(ppsa->psa_reg_base + PAM_CTL, ctrl);
}

void confLnaOn(uchar band, uchar path, uchar onoff)
{
	struct repeater_struct 	*prpt;	
    struct psa_struct 	*ppsa;
	char 				idx;
	unsigned int 		ctrl;

    prpt = getRptDev();
	/* idx
	 * 0 : 800M DL
	 * 1 : 800M UL
	 * 2 : 1.7G DL
	 * 3 : 1.7G UL
	 * 4 : 2.1G DL
	 * 5 : 2.1G UL
	 */
    if (band >= 3 && path >= 2) {
    	printf("out of range for Band[%d], Path[%d]\n", band, path);
    }
    
    ppsa = getPsaDev();
	idx = band*2+path;
	ctrl = FPGA_inw(ppsa->psa_reg_base + LNA_CTL);
//	ctrl = (onoff == 1) ? (ctrl | (0x1 << idx)) : (ctrl & ~(0x1 << idx));
	ctrl = (onoff == 0) ? (ctrl | (0x1 << idx)) : (ctrl & ~(0x1 << idx));
	FPGA_outw(ppsa->psa_reg_base + LNA_CTL, ctrl);

	//prpt->AmpOnoff[band][path] = onoff;
}

void _resetHPA(uchar idx, uchar onoff)
{
//    setHpaReset(idx, onoff);
	if(idx == 0)
	{
		confHpaOn(B18, DL,0);
		confHpaOn(B18, UL,0);
		usleep(3000000);	
		confHpaOn(B18, DL,1);
		confHpaOn(B18, UL,1);
	}
	else if(idx == 1)
	{
		confHpaOn(B3, DL,0);
		confHpaOn(B3, UL,0);
		usleep(3000000);	
		confHpaOn(B3, DL,1);
		confHpaOn(B3, UL,1);
	}
	else if(idx == 2)
	{
		confHpaOn(B1, DL,0);
		confHpaOn(B1, UL,0);
		usleep(3000000);	
		confHpaOn(B1, DL,1);
		confHpaOn(B1, UL,1);
	}
	
}

static struct hpa_info 		hpa_info;


/*
 * loadHpaInfo()
 * Filesystem���� ���� �߰�� ������ �о�´�.
 */
int loadHpaInfo(struct repeater_struct *pdev)
{
	int						fd,path;
	char					fname[128];

	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/rpt_info/%s", "Amp");

	if(0<(fd=open(fname,O_RDONLY)))
    {
      read(fd,(char *)&hpa_info,sizeof(struct hpa_info));
    }
    else
    {
       printf("[load] open file fail\n");
       return -1;
    }

    for(path=0;path<MAX_PATH;path++) {
        pdev->AmpOnoff[path] = hpa_info.sys_hpa_onoff[path];
    }
    return (1);
}

/*
 * saveHpaInfo()
 * Filesystem���� ���� �߰�� ������ �����Ѵ�.
 */
void saveHpaInfo(struct repeater_struct *pdev)
{
	int						fd,path;
    char					fname[128];

    for(path=0;path<MAX_PATH;path++) {
	    hpa_info.sys_hpa_onoff[path]          =	pdev->AmpOnoff[path];
	}

	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/rpt_info/%s", "Amp");


	if(0<(fd=open(fname, O_WRONLY | O_SYNC | O_CREAT,777)))
    {
		write(fd,(char *)&hpa_info,sizeof(struct hpa_info));
    }
    else
    {
       printf( "[save] open file fail\n");
    }
	close(fd);

}

/*
 * saveHpaInfoDef()
 * Filesystem�� ������ �������� ���� ��� �߰�� ������ �⺻���� �����Ѵ� .
 */
void saveHpaInfoDef(struct repeater_struct *pdev)
{
//	int i;

	pdev->AmpOnoff[0] =	0;
	pdev->AmpOnoff[1] =	0;
	pdev->AmpOnoff[2] =	0;

	saveHpaInfo(pdev);
}

void resetHPA(void)
{
//	struct repeater_struct	*prpt;
//
//	prpt = getRptDev();
//
//	if(prpt->hpa_link_alarm == 1) {
//		prpt->sys_dl_hpa_reset_onoff_flag = 1;
//		prpt->sys_ul_hpa_reset_onoff_flag = 1;
//		OSTimeDly(500);
//		printf("Reset HPA Module\n");
//		GPIO_WriteBit(GPIOG, GPIO_Pin_15, Bit_SET);  //
//		OSTimeDly(1000);
//		GPIO_WriteBit(GPIOG, GPIO_Pin_15, Bit_RESET);  //
//		OSTimeDly(1000);
//		prpt->sys_dl_hpa_reset_onoff_flag = 0;
//		prpt->sys_ul_hpa_reset_onoff_flag = 0;
//		OSTimeDly(7000);
//	}
}


char *HpaHelp[] = {
    "Hpa",
    "-[fr]",
    "",
    "Options:",
    "-f dl path",
    "-r ul path",
    "",
    "Operations:",
    "hpa -f on/off, hpa on/off",
    "hpa -r on/off",
    "hpa save",
    "NOTE: none",
    0
};

void run_Amp(struct repeater_struct *prpt)
{
//	run_AmpOnOff(prpt);
}


int
Hpa(int argc, char *argv[])
{
	char                    *arg1,*arg2;
    int                     val;
    int 					opt;
	int						downup=0,path=0;
	struct repeater_struct 	*prpt;

    if (argc < 2) {
        printf("No arguments, exiting... use help\n");
        return(0);
    }

    while((opt=getopt(argc,argv,"v:dufr")) != -1) {
        switch (opt) {
            case 'd':					/* down */
				downup = 0;
                break;
            case 'u':					/* up  	*/
				downup = 1;
                break;
            case 'f':					/* Forward 	*/
				downup = 0;
                break;
            case 'r':					/* Reverse 	*/
				downup = 1;
                break;
            case 'v':
            	val = (int)strtoul(optarg,0,0);
                break;
            default:
                return(0);
        }
    }

    prpt = getRptDev();

    arg1 = argv[optind];
    arg2 = argv[optind+1];

	if (strcmp(arg1, "band") == 0) {
        int tmpdev;
        if (argc == 3) {
            tmpdev = atoi(argv[2]);
            if (tmpdev < MAX_BAND) {
                CurrentBand = tmpdev;
			}
//            printf("Subsequent Ops apply to dev %d\n",CurrentBand);
            printf("Subsequent rpt ops apply to Band[%s]\n",bandType[CurrentBand]);
        }
        else 
            printf("Current Band dev[%s]\n",bandType[CurrentBand]);
	}
	else if (strcmp(arg1, "on") == 0) {
		confHpaOn(CurrentBand, downup, (uchar)1);
		printf("Current Band dev[%s][%s] Hpa On\n",bandType[CurrentBand],pathType[downup]);
		
	}
	else if (strcmp(arg1, "off") == 0) {
		confHpaOn(CurrentBand, downup, (uchar)0);
		
//		printf("Current Band dev: %d  Hpa Off\n",CurrentBand);
		printf("Current Band dev[%s][%s] Hpa Off\n",bandType[CurrentBand],pathType[downup]);

	}
//	else if (strcmp(arg1, "save") == 0) {
//		saveRepeaterInfo(prpt);
//	}
//
//	else if (strcmp(arg1, "info") == 0) {
//		showHpaInfo(prpt, 0, 0);
//	}
	else if (strcmp(arg1, "reset") == 0) {
		if (strcmp(arg2, "on") == 0) {
            _resetHPA(val,1);
            printf("hpa reset : %d : on\n",val);
        }
		else if (strcmp(arg2, "off") == 0) {
            _resetHPA(val,0);
            printf("hpa reset %d : off\n",val);
        }
	}
	return 0;
}

char *LnaHelp[] = {
    "Lna",
    "-[fr]",
    "",
    "Options:",
    "-f dl path",
    "-r ul path",
    "",
    "Operations:",
    "hpa -f on/off, hpa on/off",
    "hpa -r on/off",
    "hpa save",
    "NOTE: none",
    0
};

int
Lna(int argc, char *argv[])
{
	char                    *arg1,*arg2;
    int                     val;
    int 					opt;
	int						downup=0,path=0;
	struct repeater_struct 	*prpt;

    if (argc < 2) {
        printf("No arguments, exiting... use help\n");
        return(0);
    }

    while((opt=getopt(argc,argv,"v:dufr")) != -1) {
        switch (opt) {
            case 'd':					/* down */
				downup = 0;
                break;
            case 'u':					/* up  	*/
				downup = 1;
                break;

            case 'f':					/* Forward 	*/
				downup = 0;
                break;
            case 'r':					/* Reverse 	*/
				downup = 1;
                break;
            case 'v':
            	val = (int)strtoul(optarg,0,0);
                break;
            default:
                return(0);
        }
    }

    prpt = getRptDev();

    arg1 = argv[optind];
    arg2 = argv[optind+1];

	if (strcmp(arg1, "band") == 0) {
        int tmpdev;
        if (argc == 3) {
            tmpdev = atoi(argv[2]);
            if (tmpdev < MAX_BAND) {
                CurrentBand = tmpdev;
			}
            printf("Subsequent rpt ops apply to Band[%s]\n",bandType[CurrentBand]);
        }
        else 
            printf("Current Band dev[%s]\n",bandType[CurrentBand]);
	}
	else if (strcmp(arg1, "on") == 0) {
		confLnaOn(CurrentBand, downup, (uchar)1);
		
		printf("Current Band dev[%s][%s] lna On\n",bandType[CurrentBand],pathType[downup]);
	}
	else if (strcmp(arg1, "off") == 0) {
		confLnaOn(CurrentBand, downup, (uchar)0);
		
		printf("Current Band dev[%s][%s] lna Off\n",bandType[CurrentBand],pathType[downup]);
	}
	return 0;
}

extern char fs_buff[];

unsigned char amp_ctrl_flag = 0;


struct dl_hpa_info {
	u8  sys_dl_hpa_onoff;               //1: on 0: off
};

struct ul_hpa_info {
	u8  sys_ul_hpa_onoff;               //1: on 0: off
};

/*
 * loadUlHpaInfo()
 * Filesystem���� ���� �߰�� ������ �о�´�.
 */
int loadUlHpaInfo(struct repeater_struct *pdev)
{
	int							fd;

//	fd = mon_tfsopen("ULHpaOn", TFS_RDONLY, NULL);
//	if (fd < 0) {
//#if 0
//		printf("%s:%s\n",(char *)mon_tfsctrl(TFS_ERRMSG,fd,0),"ULHpaOn");
//#endif
//		return (-1);
//	}
//	mon_tfsread(fd, (char *)(&ul_hpa_info), sizeof(struct ul_hpa_info));
//	mon_tfsclose(fd,NULL);
//
//	pdev->sys_ul_hpa_onoff          =	ul_hpa_info.sys_ul_hpa_onoff;
//
   return (1);
}

/*
 * saveRvsHpaInfo()
 * Filesystem���� ���� �߰�� ������ �����Ѵ�.
 */
void saveUlHpaInfo(struct repeater_struct *pdev)
{
//	int							fd;
//
//	ul_hpa_info.sys_ul_hpa_onoff          =	pdev->sys_ul_hpa_onoff;
//
//    /* Store To File System */
//	fd = mon_tfsopen("ULHpaOn", TFS_CREATE, (char *)fs_buff);
//	if (fd < 0) {
//#if 0
//		printf("%s:%s\n",(char *)mon_tfsctrl(TFS_ERRMSG,fd,0),"ULHpaOn");
//#endif
//		mon_tfsunlink("ULHpaOn");
//		fd = mon_tfsopen("ULHpaOn", TFS_CREATE, (char *)fs_buff);
//	}
//	mon_tfswrite(fd, (char *)&ul_hpa_info, sizeof(struct ul_hpa_info));
//	mon_tfsclose(fd,NULL);
}

/*
 * saveUlHpaInfoDef()
 * Filesystem�� ������ �������� ���� ��� �߰�� ������ �⺻���� �����Ѵ� .
 */
void saveUlHpaInfoDef(struct repeater_struct *pdev)
{
//
//	pdev->sys_ul_hpa_onoff          =	0;
//
//	saveUlHpaInfo(pdev);
}
