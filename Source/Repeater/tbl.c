#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include <sys/stat.h>
#include <fcntl.h>         
#include <unistd.h>        
#include "config.h"
//#include "genlib.h"
#include "repeater.h"
#include "tbl.h"
//#include "monlib.h"
//#include "tfs.h"


/* Global Buffer */
extern char fs_buff[];

//typedef struct _tbl_list {
//    uint8_t   max_pwr;
//    uint8_t   step;
//    uint16_t  volt[31];
//} tbl_list;


const int DL_B18_Temp_Tbl[19] = 
{
//	0,0,0,0,0,0,0,0,0,0,
//	0,0,0,0,0,0,0,0,0
//	0,0,0,0,0,0,500,500,1000,1000,
//	1500,1500,2000,2000,2500,2500,3000,3000,3000

	200,150,100,100,100,100,100,100,50,50,
	50,0,0,0,0,0,0,-50,-100,
};

const int UL_B18_Temp_Tbl[19] = 
{
//	0,0,0,0,0,0,0,0,0,0,
//	0,0,0,0,0,0,0,0,0
//	0,0,0,0,0,0,500,500,1000,1000,
//	1500,1500,2000,2000,2500,2500,3000,3000,3000

	-150,-100,-100,-50,-50,-50,-50,0,0,0,
	0,50,50,50,100,100,150,150,150
};


const int DL_B3_Temp_Tbl[19] = 
{
	450,450,400,400,350,300,250,250,150,150,
	100,50,0,-50,-100,-100,-150,-200,-200,
};
//
const int UL_B3_Temp_Tbl[19] = 
{
	450,450,400,400,400,350,300,250,250,150,100,
	50,0,0,-50,-100,-200,-200,-250

};

const int DL_B1_Temp_Tbl[19] = 
{
	400,350,350,350,350,300,250,200,150,150,
	100,50,0,-50,-50,-100,-150,-150,-200
};
/*
const int UL_B1_Temp_Tbl[19] = 
{
	450,450,400,400,400,350,300,250,250,200,
	150,100,0,50,-50,-50,-100,-100,-150

};
*/
const int UL_B1_Temp_Tbl[19] = 
{
	450,450,400,400,400,350,300,250,250,200,
	150,100,0,0,-50,-50,-100,-100,-150

};


const int Tx_800M_OutDet[17] = 
{
	1775,1537,1324,1142,982,843,720,608,511,425,
	361,295,247,202,166,139,114,
};

const int Tx_1700M_OutDet[29] = 
{
	1260,1116,986,887,798,721,655,598,550,506,
	474,438,410,382,360,339,323,307,295,283,
	273,264,255,242,237,233,230,228,226,
};


const int Tx_2100M_OutDet[29] = 
{
	1260,1116,986,887,806,730,663,607,558,512,
	474,438,410,382,360,339,323,307,295,283,
	273,264,255,242,237,233,230,228,226,
};

const int Rx_800M_OutDet[31] = 
{
//	1787,1726,1654,1576,1474,1376,1247,1104,957,823,
//	693,580,489,409,332,269,221,177,141,114,
//	92,73,59,46,37,30,24,19,15,12,
//	10,

	870,845,821,796,775,751,724,703,680,656,
	632,609,582,560,536,511,486,462,437,413,
	390,364,343,319,298,277,257,240,225,213,
	202,

	
};

const int Rx_1700M_OutDet[32] = 
{
	1253,1089,967,872,782,710,646,608,560,516,
	496,458,425,395,371,350,331,315,301,289,
	277,268,260,250,244,242,238,235,231,229,
	227,225,
};


const int Rx_2100M_OutDet[31] = 
{
//	1245,1080,958,861,780,703,640,585,535,496,
//	458,425,395,371,350,331,315,301,289,277,
//	268,260,250,244,242,238,235,231,229,227,
//	225,
	1200,1163,1125,1088,1053,1016,982,946,911,875,
	840,805,770,734,699,663,627,591,555,526,
	498,467,449,428,408,397,386,376,370,364,
	359,
	


	
};

/* 
 * loadFwdHpaTbl()
 * Filesystem으로 부터 Fwd Hpa Detet Table을 읽어온다. 
 */
static int loadFwdHpaTbl(char *fileName, struct tbl_list *ptbl)
{
	char					fname[128];
	int 					fd,error;	

	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/firmware/data/%s", fileName);
	
	if(0<(fd=open(fname,O_RDONLY)))
    {
      read(fd,(char *)ptbl,sizeof(struct tbl_list)*DL_HPA_TBL_SIZE);
    }
    else
    {
       printf("[open] loadFwdHpaTbl fail\n");
       return -1;
    }
    
    error=close(fd);
	if(error<0) {
	    printf("[close] loadFwdHpaTbl fail\n");
	}
	
    return (1);
}

/* 
 * saveFwdHpaTbl()
 * Filesystem으로 부터 중계기 정보를 저장한다.
 */
static void saveFwdHpaTbl(char *fileName, struct tbl_list *ptbl)
{
	int						err;
	char					fname[128];
	int                     fd,error;	


   /* Store To File System */
	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/firmware/data/%s", fileName);

	if(0<(fd=open(fname, O_WRONLY | O_SYNC | O_CREAT,777)))
    {
      write(fd,(char *)ptbl,sizeof(struct tbl_list)*DL_HPA_TBL_SIZE);
    }
    else
    {
       printf( "[open] saveFwdHpaTbl fail\n");
    }
    
    error=close(fd);
	if(error<0) {
	    printf("[close] saveFwdHpaTbl fail\n");
	}
}

/* 
 * saveFwdHpaTblDef()
 * Filesystem에 파일이 존재하지 않을 경우 중계기 설정의 기본값을 저장한다 .
 */
static void saveFwdHpaTblDef(char *fileName, struct tbl_list *ptbl)
{
	int i;
	if(fileName == "dlDet_B18")
	{
		ptbl->header.step  = 100;	
		ptbl->header.start = 16*2;
		ptbl->header.end	= -1000;
		ptbl->header.size  	= 17;
		ptbl->header.tbl_id = 6; 
		for(i=0;i<ptbl->header.size;i++) {
			ptbl->idx[i] = ptbl->header.start - ptbl->header.step*i;	
			ptbl->val[i] = Tx_800M_OutDet[i];
		}
	}
	
	if(fileName == "ulDet_B18")
	{
		ptbl->header.step  = 100;	
		ptbl->header.start = 30*2;
		ptbl->header.end	= -1000;
		ptbl->header.size  	= 31;
		ptbl->header.tbl_id = 7; 
		for(i=0;i<ptbl->header.size;i++) {
			ptbl->idx[i] = ptbl->header.start - ptbl->header.step*i;	
			ptbl->val[i] = Rx_800M_OutDet[i];
		}
	}

	if(fileName == "dlDet_B3")
	{
		ptbl->header.step  = 100;	
		ptbl->header.start = 30*2;
		ptbl->header.end	= -1000;
		ptbl->header.size  	= 29;
		ptbl->header.tbl_id = 8; 
		for(i=0;i<ptbl->header.size;i++) {
			ptbl->idx[i] = ptbl->header.start - ptbl->header.step*i;	
			ptbl->val[i] = Tx_1700M_OutDet[i];
		}
	}
	
	if(fileName == "ulDet_B3")
	{
		ptbl->header.step  = 100;	
		ptbl->header.start = 30*2;
		ptbl->header.end	= -1000;
		ptbl->header.size  	= 32;
		ptbl->header.tbl_id = 9; 
		for(i=0;i<ptbl->header.size;i++) {
			ptbl->idx[i] = ptbl->header.start - ptbl->header.step*i;	
			ptbl->val[i] = Rx_1700M_OutDet[i];
		}
	}

	if(fileName == "dlDet_B1")
	{
		ptbl->header.step  = 100;	
		ptbl->header.start = 28*2;
		ptbl->header.end	= -1000;
		ptbl->header.size  	= 29;
		ptbl->header.tbl_id = 10; 
		for(i=0;i<ptbl->header.size;i++) {
			ptbl->idx[i] = ptbl->header.start - ptbl->header.step*i;	
			ptbl->val[i] = Tx_2100M_OutDet[i];
		}
	}
	
	if(fileName == "ulDet_B1")
	{
		ptbl->header.step  = 100;	
		ptbl->header.start = 30*2;
		ptbl->header.end	= -1000;
		ptbl->header.size  	= 31;
		ptbl->header.tbl_id = 11; 
		for(i=0;i<ptbl->header.size;i++) {
			ptbl->idx[i] = ptbl->header.start - ptbl->header.step*i;	
			ptbl->val[i] = Rx_2100M_OutDet[i];
		}
	}

	saveFwdHpaTbl(fileName, ptbl);
}

/* 
 * loadRvsHpaTbl()
 * Filesystem으로 부터 Fwd Hpa Detet Table을 읽어온다. 
 */
static int loadRvsHpaTbl(char *fileName, struct tbl_list *ptbl)
{
	char					fname[128];
	int 					fd,error;	

	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/firmware/data/%s", fileName);
	
	if(0<(fd=open(fname,O_RDONLY)))
    {
      read(fd,(char *)ptbl,sizeof(struct tbl_list)*UL_HPA_TBL_SIZE);
    }
    else
    {
       printf("[open] loadRvsHpaTbl fail\n");
       return -1;
    }
    
    error=close(fd);
	if(error<0) {
	    printf("[close] loadRvsHpaTbl fail\n");
	}
	
    return (1);
}

/* 
 * saveRvsHpaTbl()
 * Filesystem으로 부터 중계기 정보를 저장한다.
 */
static void saveRvsHpaTbl(char *fileName, struct tbl_list *ptbl)
{
	int						err;
	char					fname[128];
	int                     fd,error;	


   /* Store To File System */
	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/firmware/data/%s", fileName);

	if(0<(fd=open(fname, O_WRONLY | O_SYNC | O_CREAT,777)))
    {
      write(fd,(char *)ptbl,sizeof(struct tbl_list)*UL_HPA_TBL_SIZE);
    }
    else
    {
       printf( "[open] saveRvsHpaTbl fail\n");
    }
    
    error=close(fd);
	if(error<0) 
	{
	    printf("[close] saveRvsHpaTbl fail\n");
	}

}

static int loadFwdTempAtt(char *fileName, struct tbl_list *ptbl)
{
	char					fname[128];
	int					    fd,error;	


	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/firmware/data/%s", fileName);

	if(0<(fd=open(fname,O_RDONLY)))
    {
      read(fd,(char *)ptbl,sizeof(struct tbl_list)*TMP_TBL_SIZE);
    }
    else
    {
       printf("[open] loadFwdTempAtt fail\n");
       return -1;
    }
    
    error=close(fd);
	if(error<0) {
	    printf("[close] loadFwdTempAtt fail\n");
	}

    return (1);
}

static void saveFwdTempAtt(char *fileName, struct tbl_list *ptbl)
{
	char					fname[128];
	int					    fd,error;	

  /* Store To File System */
	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/firmware/data/%s", fileName);

	if(0<(fd=open(fname, O_WRONLY | O_SYNC | O_CREAT,777)))
    {
      write(fd,(char *)ptbl,sizeof(struct tbl_list)*TMP_TBL_SIZE);
    }
    else
    {
       printf( "[open] saveFwdTempAtt fail\n");
    }
    
    error=close(fd);
	if(error<0) 
	{
	    printf("[close] saveFwdTempAtt fail\n");
	}
	
}


static void saveTempAttDef(char *fileName, struct tbl_list *ptbl)
{
	int 	i;

	if(fileName == "dlTemp_B18")
	{
		ptbl->header.step	= 5;	
		ptbl->header.start	= -20;
		ptbl->header.end	= 70;
		ptbl->header.size  	= 19;
		ptbl->header.tbl_id = 0; 

		for(i=0;i<ptbl->header.size;i++) {
			ptbl->idx[i] = ptbl->header.start + ptbl->header.step*i;	
			ptbl->val[i] = DL_B18_Temp_Tbl[i]/1;
		}
	}

	if(fileName == "ulTemp_B18")
	{
		ptbl->header.step	= 5;	
		ptbl->header.start	= -20;
		ptbl->header.end	= 70;
		ptbl->header.size  	= 19;
		ptbl->header.tbl_id = 1; 

		for(i=0;i<ptbl->header.size;i++) {
			ptbl->idx[i] = ptbl->header.start + ptbl->header.step*i;	
			ptbl->val[i] = UL_B18_Temp_Tbl[i]/1;
		}
	}

	if(fileName == "dlTemp_B3")
	{
		ptbl->header.step	= 5;	
		ptbl->header.start	= -20;
		ptbl->header.end	= 70;
		ptbl->header.size  	= 19;
		ptbl->header.tbl_id = 2; 

		for(i=0;i<ptbl->header.size;i++) {
			ptbl->idx[i] = ptbl->header.start + ptbl->header.step*i;	
			ptbl->val[i] = DL_B3_Temp_Tbl[i]/1;
		}
	}

	if(fileName == "ulTemp_B3")
	{
		ptbl->header.step	= 5;	
		ptbl->header.start	= -20;
		ptbl->header.end	= 70;
		ptbl->header.size  	= 19;
		ptbl->header.tbl_id = 3; 

		for(i=0;i<ptbl->header.size;i++) {
			ptbl->idx[i] = ptbl->header.start + ptbl->header.step*i;	
			ptbl->val[i] = UL_B3_Temp_Tbl[i]/1;
		}
	}

	if(fileName == "dlTemp_B1")
	{
		ptbl->header.step	= 5;	
		ptbl->header.start	= -20;
		ptbl->header.end	= 70;
		ptbl->header.size  	= 19;
		ptbl->header.tbl_id = 4; 

		for(i=0;i<ptbl->header.size;i++) {
			ptbl->idx[i] = ptbl->header.start + ptbl->header.step*i;	
			ptbl->val[i] = DL_B1_Temp_Tbl[i]/1;
		}
	}

	if(fileName == "ulTemp_B1")
	{
		ptbl->header.step	= 5;	
		ptbl->header.start	= -20;
		ptbl->header.end	= 70;
		ptbl->header.size  	= 19;
		ptbl->header.tbl_id = 5; 

		for(i=0;i<ptbl->header.size;i++) {
			ptbl->idx[i] = ptbl->header.start + ptbl->header.step*i;	
			ptbl->val[i] = UL_B1_Temp_Tbl[i]/1;
		}
	}

	saveFwdTempAtt(fileName, ptbl);
}


static int loadRvsTempAtt(char *fileName, struct tbl_list *ptbl)
{
	char					fname[128];
	int					    fd,error;	


	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/firmware/data/%s", fileName);

	if(0<(fd=open(fname,O_RDONLY)))
    {
      read(fd,(char *)ptbl,sizeof(struct tbl_list)*TMP_TBL_SIZE);
    }
    else
    {
       printf("[open] loadRvsTempAtt fail\n");
       return -1;
    }
    
    error=close(fd);
	if(error<0) {
	    printf("[close] loadRvsTempAtt fail\n");
	}

    return (1);
}

static void saveRvsTempAtt(char *fileName, struct tbl_list *ptbl)
{
	char					fname[128];
	int					    fd,error;	

  /* Store To File System */
	memset((void *)fname, 0, sizeof(fname));
	sprintf(fname, "/firmware/data/%s", fileName);

	if(0<(fd=open(fname, O_WRONLY | O_SYNC | O_CREAT,777)))
    {
      write(fd,(char *)ptbl,sizeof(struct tbl_list)*TMP_TBL_SIZE);
    }
    else
    {
       printf( "[open] saveRvsTempAtt fail\n");
    }
    
    error=close(fd);
	if(error<0) 
	{
	    printf("[close] saveRvsTempAtt fail\n");
	}
	
}

static void calNull(char *fileName, char index, struct tbl_list *ptbl)
{	
	return;
}

static struct tbl_desc tbl_desc[NUMB_TBL] = {
	{
		"dlTemp_B18",			//  Table 종류번호 : 0
		dlTempAtt_B18,
		TMP_TBL_SIZE,
		loadFwdTempAtt,
		saveFwdTempAtt,
		saveTempAttDef,
		calNull
	},
	{
		"ulTemp_B18",			//  Table 종류번호 : 1
		ulTempAtt_B18,
		TMP_TBL_SIZE,
		loadRvsTempAtt,
		saveRvsTempAtt,
		saveTempAttDef,
		calNull
	},
	
	{
		"dlTemp_B3", 		//	Table 종류번호 : 2
		dlTempAtt_B3,
		TMP_TBL_SIZE,
		loadFwdTempAtt,
		saveFwdTempAtt,
		saveTempAttDef,
		calNull
	},
	{
		"ulTemp_B3", 		//	Table 종류번호 : 3
		ulTempAtt_B3,
		TMP_TBL_SIZE,
		loadRvsTempAtt,
		saveRvsTempAtt,
		saveTempAttDef,
		calNull
	},
	{
		"dlTemp_B1", 		//	Table 종류번호 : 4
		dlTempAtt_B1,
		TMP_TBL_SIZE,
		loadFwdTempAtt,
		saveFwdTempAtt,
		saveTempAttDef,
		calNull
	},
	{
		"ulTemp_B1", 		//	Table 종류번호 : 5
		ulTempAtt_B1,
		TMP_TBL_SIZE,
		loadRvsTempAtt,
		saveRvsTempAtt,
		saveTempAttDef,
		calNull
	},
	
	{
		"dlDet_B18",			//	Table 종류번호 : 6 800M
		dlPwrTbl_B18,
		DL_HPA_TBL_SIZE,
		loadFwdHpaTbl,
		saveFwdHpaTbl,
		saveFwdHpaTblDef,
		calNull
	},
	
	{
		"ulDet_B18",			//	Table 종류번호 : 7	800M
		ulPwrTbl_B18,
		UL_HPA_TBL_SIZE,
		loadRvsHpaTbl,
		saveRvsHpaTbl,
		saveFwdHpaTblDef,
		calNull
	},
	
	{
		"ulDet_B3",			//	Table 종류번호 : 8 800M
		dlPwrTbl_B3,
		DL_HPA_TBL_SIZE,
		loadFwdHpaTbl,
		saveFwdHpaTbl,
		saveFwdHpaTblDef,
		calNull
	},
	{
		"ulDet_B3",			//	Table 종류번호 : 9	800M
		ulPwrTbl_B3,
		UL_HPA_TBL_SIZE,
		loadRvsHpaTbl,
		saveRvsHpaTbl,
		saveFwdHpaTblDef,
		calNull
	},
	
	{
		"dlDet_B1",			//	Table 종류번호 : 10 800M
		dlPwrTbl_B1,
		DL_HPA_TBL_SIZE,
		loadFwdHpaTbl,
		saveFwdHpaTbl,
		saveFwdHpaTblDef,
		calNull
	},
	{
		"ulDet_B1",			//	Table 종류번호 : 11	800M
		ulPwrTbl_B1,
		UL_HPA_TBL_SIZE,
		loadRvsHpaTbl,
		saveRvsHpaTbl,
		saveFwdHpaTblDef,
		calNull
	},

};

///////////////////////////////////////////////////////////////////////////
//	Public 함수들..
///////////////////////////////////////////////////////////////////////////
/* Global Memory For Table */
/*HPA*/



/*Temp Atten*/
/*0.*/ struct tbl_list dlTempAtt_B18[TMP_TBL_SIZE];
/*1.*/ struct tbl_list ulTempAtt_B18[TMP_TBL_SIZE];
/*2.*/ struct tbl_list dlTempAtt_B3[TMP_TBL_SIZE];
/*3.*/ struct tbl_list ulTempAtt_B3[TMP_TBL_SIZE];
/*4.*/ struct tbl_list dlTempAtt_B1[TMP_TBL_SIZE];
/*5.*/ struct tbl_list ulTempAtt_B1[TMP_TBL_SIZE];

/*6.*/ struct tbl_list dlPwrTbl_B18[DL_HPA_TBL_SIZE];
/*7.*/ struct tbl_list ulPwrTbl_B18[UL_HPA_TBL_SIZE];
/*8.*/ struct tbl_list dlPwrTbl_B3[DL_HPA_TBL_SIZE];
/*9.*/ struct tbl_list ulPwrTbl_B3[UL_HPA_TBL_SIZE];
/*10.*/struct tbl_list dlPwrTbl_B1[DL_HPA_TBL_SIZE];
/*11.*/struct tbl_list ulPwrTbl_B1[UL_HPA_TBL_SIZE];


struct tbl_desc *getTblDesc(unsigned char tblType)
{
	return (&tbl_desc[tblType]);
}

static char *showfloat(char *buf, int val)
{
	int 	ival,fval;
	char 	isNeg;
	char	sign[2]={'+','-'};
	char 	*str;
	
	str = buf;
	
	isNeg = (val&0x80000000) ? 1 : 0;
	
	ival = (int)val;
	fval = abs(ival)%10;
	ival = abs(ival/10);//;//;
	sprintf(buf, " %c%2d.%d",sign[isNeg],ival,fval);
	
	return (str);
}

void viewTable(struct tbl_desc *pdesc)
{
	int 	i;
	char 	buf1[32],buf2[32];
	
	printf("<Table %s>\n",pdesc->fname);
	printf("=============================\n");
	printf("Num | Index | Value  \n");
	printf("=============================\n");

	for (i=0;i<pdesc->size;i++) {
		printf("%2d> %4s : %4s\n",i, showfloat(buf1, pdesc->table->idx[i]), showfloat(buf2, pdesc->table->val[i]));
	}
}

int init_tbl(void)
{
	struct tbl_desc *pdesc;
	int				i;

	for (i=0;i<NUMB_TBL;i++) {
		pdesc = getTblDesc(i);
		if ((pdesc->Load)(pdesc->fname, pdesc->table) < 0) {
			(pdesc->SaveDef)(pdesc->fname, pdesc->table);  
			printf("Def table %s done..\n",pdesc->fname);
		}
		else{
//		printf("load table %s done..[%d][%d][%d]\n",pdesc->fname,pdesc->table->header.size,pdesc->table->header.tbl_id,pdesc->table->header.size);
		}
	}	
}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
static int TableType = 0;			/* 0 ~ 6 */

char *TblHelp[] = {
    "Table",
    "-[i:]-[p:]-[v:]",
    "",
    "Options:",
    "-i index",
    "-p dBm",
    "-v value",
    "",
    "Operations:",
    "type, adc, info, set, save",
    "0:FWD_700M_HPA_DET 1:FWD_800M_HPA_DET 2:RVS_HPA_DET 3:FWD_700M_DNC_ATT1 4:FWD_700M_DNC_ATT2\n5:FWD_800M_DNC_ATT1 6:FWD_800M_DNC_ATT2 7:FWD_UPC_ATT 8:RVS_DNC_ATT1\n9:RVS_DNC_ATT2 10:RVS_UPC_ATT 11:FWD_TEMP 12:RVS_TEMP\n",
    "NOTE: none",
    0
};

int 
Tbl(int argc, char *argv[])
{
    char 				*arg1,*arg2;
    int 				opt;
	int 				i;
	int 				val;
	int 				idx,dBm;
	struct tbl_desc 	*pdesc; 

    if (argc < 2) {
        printf("No arguments, exiting... use help\n");
        return(0);
    }

	
    while((opt=getopt(argc,argv,"v:p:i:")) != -1) {
        switch (opt) {
            case 'v':
            	val = (int)strtoul(optarg,0,0);
                break;
            case 'p':
            	dBm = (unsigned int)strtoul(optarg,0,0);
                break;
            case 'i':
            	idx = (unsigned int)strtoul(optarg,0,0);
                break;
            default:
                return(0);
        }
    }

    arg1 = argv[optind];
    arg2 = argv[optind+1];

	if (strcmp(arg1, "type") == 0) {
        int tmptype;
        if (argc == 3) {
            tmptype = atoi(argv[2]);
            if (tmptype < 16) {
                TableType = tmptype;
				pdesc = getTblDesc((unsigned char)TableType);
			}
			else {
			    printf("The range that can be set is exceeded.\n");
			    return -1;
			}    
            printf("Subsequent Table ops apply to %s\n",pdesc->fname);
        }
        else {
            pdesc = getTblDesc((unsigned char)TableType);
            printf("Current Table : %s\n",pdesc->fname);
        }
	}
    else if (strcmp(arg1, "adc") == 0) {
		printf("%12s |","FWD HPA DET1");
		printf("%12s |","FWD HPA DET2");
		printf("%12s |","RVS HPA DET");
		printf("\n");
		for(i=0;i<5;i++) {
			sleep(0.5);
			//printf("%12d", fwd_hpa_det);
			//printf("%12d", fwd_hpa_det);
			//printf("%12d", rvs_hpa_det);
			printf("\n");
		}
	}
	else if (strcmp(arg1, "info") == 0) {
		pdesc = getTblDesc((unsigned char)TableType);
		viewTable(pdesc);
	}
	else if (strcmp(arg1, "set") == 0) {
		pdesc = getTblDesc((unsigned char)TableType);
		viewTable(pdesc);

        printf("%d\n",argc);
    
        if (argc == 8) {
			pdesc->table->idx[idx] = dBm;
			pdesc->table->val[idx] = val;
		}
    
		viewTable(pdesc);
	}
	else if (strcmp(arg1, "save") == 0) {
		pdesc = getTblDesc((unsigned char)TableType);
		pdesc->Save(pdesc->fname,pdesc->table);
	}
	else {
		for (i=0;i<NUMB_TBL;i++) {
			printf("%d> %s\n",i,tbl_desc[i].fname);
		}
		pdesc = getTblDesc((unsigned char)TableType);
		printf("Current Table : %d, %s\n",TableType,pdesc->fname);
	}
	
	return 0;
}

