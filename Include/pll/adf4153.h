/* ADF4153 */
struct pll_struct {
	union {
		unsigned int	_intval;
		struct {
			unsigned int control		:  2;		/* open */
			unsigned int frac_12bit		: 12;		/* 12-BIT FRACTIONAL VALUE (FRAC) */
			unsigned int int_9bit		:  9;		/* 9-BIT INTEGER VALUE (INT) */
			unsigned int fastlock		:  1;		/* FASTLOCK */
			unsigned int notused		:  8;		/* Not USED */
		} _bitval;
	} _REG0;
	union {
		unsigned int	_intval;
		struct {
			unsigned int control		:  2;		/* open */
			unsigned int mod_12bit		: 12;		/* 12-BIT INTERPOLATOR MODULUS VALUE (MOD) */
			unsigned int r_count_4bit	:  4;		/* 4-BIT R COUNTER */
			unsigned int prescaler		:  1;		/* PRESCALER */
			unsigned int rsvd			:  1;		/* rsvd */
			unsigned int muxout			:  3;		/* MUXOUT */
			unsigned int load_ctrl		:  1;		/* LOAD CONTROL */
			unsigned int notused		:  8;		/* Not USED */
		} _bitval;
	} _REG1;
	union {
		unsigned int	_intval;
		struct {
			unsigned int control		:  2;		/* open */
			unsigned int cnt_rst		:  1;		/* counter reset */
			unsigned int cp_tri			:  1;		/* CP THREE-STATE */
			unsigned int pwr_dn			:  1;		/* power down */
			unsigned int ldp			:  1;		/* LDP */
			unsigned int pd_pol			:  1;		/* PD POLARITY */
			unsigned int cp_cur			:  3;		/* CP CURRENT SETTING */
			unsigned int cp2			:  1;		/* CP/2 */
			unsigned int ref_dou		:  1;		/* REFERENCE DOUBLER */
			unsigned int resync			:  4;		/* RESYNC */
			unsigned int notused		: 16;		/* Not USED */
		} _bitval;
	} _REG2;
	union {
		unsigned int	_intval;
		struct {
			unsigned int control		:  2;		/* open */
			unsigned int mode1			:  1;		/* NOISE AND SPUR MODE */
			unsigned int rsvd1			:  3;		/* RESERVED */
			unsigned int mode2			:  4;		/* NOISE AND SPUR MODE */
			unsigned int rsvd2			:  1;		/* RESERVED */
			unsigned int notused		: 21;		/* Not USED */
		} _bitval;
	} _REG3;
};

//extern void init_pll(struct repeater_struct *prpt);
//extern isPllLocked(void);
