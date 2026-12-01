#include "stddefs.h"  

#define	NUMB_TBL		12

#define	DL_HPA_TBL_SIZE	 (45+1)  //(16+1)
#define	UL_HPA_TBL_SIZE	 (45+1)  //(19+1)
#define	TMP_TBL_SIZE	 (22+1)  //(22+1)
#define	ATT_TBL_SIZE	 (60+1)
#define	FLAT_TBL_SIZE	 (4+1)
#define VSWR_TBL_SIZE    (36+1)
 

struct tbl_info {
	signed short	tblStart;
	short			tblRange;

	char				tbl_id;
	short 				step;
	short 				start;
	short 				end;
	char 				size;	
};

struct tbl_list {
	struct tbl_info		header;
//	int				    val;
//	short				idx;
//	short				reseverd;
	short				idx[81];	///11
	short				val[81];	///11
	short				reseverd;	
};


struct tbl_desc {
	char 				*fname;
	struct tbl_list 	*table;
	int 				size;
	int   				(*Load)(char *fname, struct tbl_list *ptbl);
	void   				(*Save)(char *fname, struct tbl_list *ptbl);
	void   				(*SaveDef)(char *fname, struct tbl_list *ptbl);   
	void   				(*Cal)(char *fname, char index, struct tbl_list *ptbl);

	int 				startVal;
};


extern struct tbl_desc *getTblDesc(unsigned char tblType);
extern int init_tbl(void);

extern char convertToS16FromS8(short val);


/*Temp Atten*/
/*0.*/	extern struct tbl_list dlTempAtt_B18[TMP_TBL_SIZE];
/*1.*/	extern struct tbl_list ulTempAtt_B18[TMP_TBL_SIZE];
/*2.*/	extern struct tbl_list dlTempAtt_B3[TMP_TBL_SIZE];
/*3.*/	extern struct tbl_list ulTempAtt_B3[TMP_TBL_SIZE];
/*4.*/	extern struct tbl_list dlTempAtt_B1[TMP_TBL_SIZE];
/*5.*/	extern struct tbl_list ulTempAtt_B1[TMP_TBL_SIZE];

/*6.*/  extern struct tbl_list dlPwrTbl_B18[DL_HPA_TBL_SIZE];
/*7.*/  extern struct tbl_list ulPwrTbl_B18[UL_HPA_TBL_SIZE];
/*8.*/  extern struct tbl_list dlPwrTbl_B3[DL_HPA_TBL_SIZE];
/*9.*/  extern struct tbl_list ulPwrTbl_B3[UL_HPA_TBL_SIZE];
/*10.*/ extern struct tbl_list dlPwrTbl_B1[DL_HPA_TBL_SIZE];
/*11.*/ extern struct tbl_list ulPwrTbl_B1[UL_HPA_TBL_SIZE];


extern short _getDetPwr(struct tbl_list *ptbl, unsigned short det);

#define	DL_OUT_MAX		(short)360		/* DL:+10dBm 정격(10dBm 10mW)+6dB */
#define	UL_OUT_MAX		(short)330		/* UL:+13dBm 정격(13dBm 20mW)+6dB */


