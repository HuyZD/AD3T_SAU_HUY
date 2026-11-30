/* ADF4153 */

typedef struct {
	unsigned int RFNDividerReg;
	unsigned int RFRDividerReg;
	unsigned int RFControlReg;
	unsigned int RFNoiseSpurReg;

} _ADF4153Reg;

enum {

	__RFNDividerRegSel = 0,
	__RFRDividerRegSel,
	__RFControlRegSel,
	__RFNoiseSpurRegSet,
};



/// N DIVIDER REG

typedef union {
	unsigned int Data;

	struct {
		unsigned int tot			:24;
	} Grp;

	struct {
		unsigned int control		:2;			///  CONTROL BITS
		unsigned int FRACVAL		:12;		///  12-BIT FRACTIONAL VALUE  (FRAC)
		unsigned int INTVAL			:9;			///  9-BIT INTEGER VALUE (INT

			#define __NOR		0
			#define __FL		1
		unsigned int FL				:1;			/// FASTLOCK
	} Bit;

} _RFNDividerReg;

///  R DIVIDER REG
typedef union {
	unsigned int Data;

	struct {
		unsigned int tot			:24;
	} Grp;

	struct {
		unsigned int control		:2;			///  CONTROL BITS
		unsigned int MODVAL			:12;		///  12-BIT INTERPOLATOR  MODULUS VALUE (MOD)
		unsigned int r_count		:4;			///  4-BIT R COUNTER

			#define __RF_PR4			0		// RF prescaler 4/5
			#define __RF_PR8			1		// RF prescaler 8/9
		unsigned int RFPRESCALER	:1;			/// PRESCALER
		unsigned int 				:1;			/// RESERVED

			#define __3STATE		0
			#define __DIGLock		1
			#define	__NDIVOut		2
			#define __LogicHigh		3
			#define __RDIVOut		4
			#define __ANGLock		5
			#define __FLSwitch		6
			#define __LogicLow		7

	
		unsigned int MUXOUT			:3;			/// MUXOUT

			#define __NOR			0
			#define __LOADRsync		1
		unsigned int LOADCTRL		:1;			/// LOAD CONTROL

	} Bit;

} _RFRDividerReg;


enum {
    __ICP2_7K_1_09mA=0,		//	0
    __ICP2_7K_2_18mA,		//	1
    __ICP2_7K_3_26mA,		//	2
    __ICP2_7K_4_35mA,		//	3
    __ICP2_7K_5_44mA,		//	4
    __ICP2_7K_6_53mA,		//	5
    __ICP2_7K_7_62mA,		//	6
    __ICP2_7K_8_70mA,		//	7
    __ICP2_7K_0_54mA,		//	8
    __ICP2_7K_1_10mA,		//	9
    __ICP2_7K_1_64mA,		//	10
    __ICP2_7K_2_18_1mA,		//	11
    __ICP2_7K_2_73mA,		//	12
    __ICP2_7K_3_27mA,		//	13
    __ICP2_7K_3_81mA = 14,	//	14
    __ICP2_7K_4_35_1mA		//	15
};

enum {
    __ICP5_1K_0_63mA = 0,	// 	0
    __ICP5_1K_1_25mA,		// 	1
    __ICP5_1K_1_88mA,		// 	2
    __ICP5_1K_2_50mA,		// 	3
    __ICP5_1K_3_13mA,		// 	4
    __ICP5_1K_3_75mA,		// 	5
    __ICP5_1K_4_38mA,		// 	6
    __ICP5_1K_5_00mA = 7,	// 	7
    __ICP5_1K_0_31mA,		// 	8
    __ICP5_1K_0_63_1mA,		// 	9
    __ICP5_1K_0_94mA,		// 	10
    __ICP5_1K_1_25_1mA,		// 	11
    __ICP5_1K_1_57mA = 12,	// 	12
    __ICP5_1K_1_88_1mA,		// 	13
    __ICP5_1K_2_19mA = 14,	// 	14
    __ICP5_1K_2_50_1mA,		// 	15
};

enum {
    __ICP10K_0_29mA = 0,	// 	0
    __ICP10K_0_59mA,		// 	1
    __ICP10K_0_88mA,		// 	2
    __ICP10K_1_15mA,		// 	3
    __ICP10K_1_47mA,		// 	4
    __ICP10K_1_76mA,		// 	5
    __ICP10K_2_06mA,		// 	6
    __ICP10K_2_35mA,		// 	7
    __ICP10K_0_15mA,		// 	8
    __ICP10K_0_30mA,		// 	9
    __ICP10K_0_44mA = 10,	// 	10
    __ICP10K_0_58mA,		// 	11
    __ICP10K_0_74mA = 12,	// 	12
    __ICP10K_0_88_1mA,		// 	13
    __ICP10K_1_03mA = 14,	// 	14
    __ICP10K_1_18mA,		// 	15
};



///  CONTROL REG
typedef union {
	unsigned int	Data;

	struct {
		unsigned int tot		:16;
	} Grp;

	struct {
		unsigned int control		:2;			///  CONTROL BITS

			#define __DISABLE		0
			#define __ENABLE		1
		unsigned int RFCOUNTERRst	:1;			/// COUNTER RESET

			#define __DISABLE		0
			#define __RFThreeState	1
		unsigned int RFCPThreeSts	:1;			/// CP THREE-STATE

			#define __NOR			0
			#define __RFPWRDN		1
		unsigned int RFPWRDN		:1;			/// POWER DOWN

			#define __24PFD			0
			#define __40PFD			1
		unsigned int LDP			:1;			/// LDP

			#define __NEG			0
			#define __POS			1
		unsigned int RFPDPOL		:1;			/// PD POLARITY

		unsigned int RFCPCURSet		:4;			/// CP CURRENT SETTING
//		unsigned int CP2			:1;			/// CP/2

			#define __DISABLE			0
			#define __ENABLE			1
		unsigned int RFDOUBLER		:1;			/// REFERENCE DOUBLER
		unsigned int RFRYNC			:4;			/// RESYNC
	} Bit;

} _RFControlReg;


/// NOISE AND SPUR REG
typedef union {
	unsigned int	Data;

	struct {
		unsigned int tot			:11;
	} Grp;


	struct {
		unsigned int control		:2;			///  CONTROL BITS

		//// DB9, DB8, DB7, DB6, DB2
		//// 00000 LOWEST SPUR MODE
		//// 11100 LOW NOISE AND SPUR MODE
		//// 11111 LOWEST NOISE MODE

		unsigned int NOISEMODE_DB2 	:1; 		/// NOISE AND SPUR MODE
		unsigned int				:3; 		///  RESERVED
		unsigned int NOISEMODE_DB6 	:4; 		/// NOISE AND SPUR MODE
		unsigned int 				:1;			///  RESERVED
	} Bit;

} _RFNoiseReg;


////////////////////////////////////////////


struct adf4153_struct {
	union {
		unsigned int	_intval;
		struct {
			unsigned int CONTROL		:  2;		/* */
			unsigned int FRAC		 	: 12;		/* */
			unsigned int INT			:  9;		/* */
			unsigned int FAST_LOCK		:  1;		/* */
			unsigned int NOTUSED		:  8;		/* */
		} _bitval;
	} _R0;
	union {
		unsigned int	_intval;
		struct {
			unsigned int CONTROL		:  2;		/* */
			unsigned int MOD			: 12;		/* */
			unsigned int R				:  4;		/* */
			unsigned int PRESCALER		:  1;		/* */
			unsigned int RSVD			:  1;		/* */
			unsigned int MUXOUT			:  3;		/* */
			unsigned int LOAD_CONTROL	:  1;		/* */
			unsigned int NOTUSED		:  8;		/* */
		} _bitval;
	} _R1;
	union {
		unsigned int	_intval;
		struct {
			unsigned int CONTROL		:  2;		/* open */
			unsigned int COUNTER_RESET	:  1;		/* counter reset */
			unsigned int CP_TRI			:  1;		/* CP Tri-State */
			unsigned int PWR_DOWN		:  1;		/* power down */
			unsigned int LDP			:  1;		/* Fast Lock Enable */
			unsigned int PD_POL			:  1;		/* CP Polarity */
			unsigned int CP_CURRENT		:  3;		/* current setting 1 */
			unsigned int CP_CENTER		:  1;		/* current setting 1 */
			unsigned int REF_DOUBLER	:  1;		/* Mux_Out Control */
			unsigned int RESYNC			:  4;		/* Fast Lock Enable */
			unsigned int NOTUSED		: 16;		/*  */
		} _bitval;
	} _R2;
	union {
		unsigned int	_intval;
		struct {
			unsigned int CONTROL		:  2;		/* */
			unsigned int NOISE_MODE0	:  1;		/* */
			unsigned int RSVD0			:  3;		/* */
			unsigned int NOISE_MODE1	:  4;		/* */
			unsigned int RSVD1			:  1;		/* */
			unsigned int NOTUSED		: 21;		/* */
		} _bitval;
	} _R3;
};
