/* psa.h  */
#ifndef __PSA_H__
#define __PSA_H__

/* register map */
#define 		PSA_VERSION			0x00
#define 		PSA_CONIFIG			0x02
/* register map */
#define 		PSA_CFG0			0x00
#define 		PSA_CFG1			0x02

/* dfe_struct */
struct psa_struct {
    unsigned int    psa_reg_base;
    unsigned int    psa_reg_size;

    unsigned int    psa_ram_base;
    unsigned int    psa_ram_size;


	int				dl_center_freq;
	int				dl_start_freq;
	int				dl_stop_freq;

	int				ul_center_freq;
	int				ul_start_freq;
	int				ul_stop_freq;

	int				fc;
	int				rfc;
	int				fstart;
	int				fstop;
	int				span;
	int				inc;
	int				rbw;

	int				fcount;

	int				mode;
	int				trace;
	int				tmin;
	int				tmax;
	
	unsigned char   init[2];

	short			offset[12];
};

struct psa_info {
	short			offset[12];
}strPsa;


/* exported function */
extern struct psa_struct *getPsaDev(void);

/* defined @led.c */
// extern void setRunLedOnOff(int onoff);
// extern void setAlmLedOnOff(int onoff);

// extern void confPsaChpwr(unsigned char Channel, short Xstart, short Xend);
// extern void confPsaSisoChpwr(unsigned char Channel, short Xstart, short Xend);
// extern void confPsaMimoChpwr(unsigned char Channel, short Xstart, short Xend);
// extern int getPsaData(char *buf, int path);
// extern int getPsa(char *buf);
// extern int getPsaSiso(char *buf);
// extern int getPsaMimo(char *buf);

#endif

