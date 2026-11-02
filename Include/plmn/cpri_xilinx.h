
/*
 * ---------------------------------------------------------------------------------------------------------
 * The memory map for the management register block is below.
 * Address | AXI Address | Name                                                         | Mode
 *    0x0  |      0x0    | Status_Code_and_Alarm_Register				                | Read Only  
 *    0x1  |      0x4    | Miscellaneous_Status_Register								| Read Only  
 *    0x2  |      0x8    | Current_HDLC_Rate_Register								    | Read Only 
 *    0x3  |      0xC    | Current_Ethernet_Pointer_Register						    | Read Only
 *    0x4  |      0x10   | Received_Subchannel_2_Word_0_Register						| Read Only  
 *    0x5  |      0x14   | Received_Subchannel_2_Word_1_Register						| Read Only  
 *    0x6  |      0x18   | Received_Subchannel_2_Word_2_Register						| Read Only  
 *    0x7  |      0x1C   | Received_Subchannel_2_Word_3_Register						| Read Only  
 *    0x8  |      0x20   | Transceiver_Loopback_and_Ethernet_Reset_Request_Register		| Read/Write 
 *    0x9  |      0x24   | Transceiver_Barrel_Shift_Position_Register					| Read Only
 *    0xA  |      0x28   | Preferred_HDLC_Rate_Register									| Read/Write 
 *    0xB  |      0x2C   | Preferred_Ethernet_Pointer_Register							| Read/Write
 *    0xC  |      0x30   | Current_Line_Speed_Register									| Read Only  
 *    0xD  |      0x34   | Line_Speed_Capability_Register								| Read/Write
 *    0xE  |      0x38   | General_Configuration_and_Transmit_CPRI_Alarms_Register		| Read/Write 
 *    0xF  |      0x3C   | R21_Timers_Register											| Read Only  
 *    0x10 |      0x40   | Current_Protocol_Version_Register							| Read Only  
 *    0x11 |      0x44   | Preferred_Protocol_Version_Register							| Read/Write 
 *    0x12 |      0x48   | Scrambler_Seed_Register										| Read/Write
 *    0x13 |      0x4C   | Descrambler_Seed_Register									| Read Only  
 *    0x14 |      0x50   | Transmit_FIFO_Transit_Time_Register							| Read Only  
 *    0x15 |      0x54   | Watchdog_Timeout_Value_Register								| Read/Write 
 *    0x16 |      0x58   | Gearbox_Latency_Register										| Read Only  
 *    0x17 |      0x5C   | FIFO_Fill_Level_Register										| Read/Write 
 *    0x18 |      0x60   | General_Debug_Register										| Read Only  
 *    0x19 |      0x64   | High_Resolution_FIFO_Transit_Time?Integer_Part_Register		| Read Only  
 *    0x1A |      0x68   | High_Resolution_FIFO_Transit_Time?Fractional_Part_Register	| Read Only  
 *    0x1B |      0x6C   | FEC_Status_Register											| Read Only  
 *    0x1C |      0x70   | FEC_CW_Count_Register										| Read Only  
 *    0x1D |      0x74   | FEC_Corrected_CW_Count_Register								| Read Only  
 *    0x1E |      0x78   | FEC_Uncorrected_CW_Count_Register							| Read Only  
 *    0x1F |      0x7C   | FEC_Control_Register											| Read/Write 
 *    0x20 |      0x80   | Hard FEC Variable Latency Register 		 					| Read Only
 * ---------------------------------------------------------------------------------------------------------
 * 1. Present only in cores that support operation at 4,915.2 Mb/s or higher.
 * 2. Present only in Kintex-7, Virtex-7 and Zynq-7000 SoC-based cores supporting 10,137.6 or 12,165.12 Mb/s.
 * 3. Present only in UltraScale-based cores supporting line rates up to 10,137.6, 12,165.12, or 24,330.24 Mb/s.
 * 4. Present only in UltraScale-based cores supporting line rates up to 24,330.24Mb/s with FEC Enabled mode.
 * 5. Present only in UltraScale and 7 series-based cores at 8b10b line rates.
 * 6. Present only in UltraScale+ based cores supporting Hard FEC Enabled mode.
 */
struct xil_cpri_struct {
	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned char		_intval;							//	
		struct {												//	
			unsigned int 	stat_code				:  4;		//	Status Code
																//	The Status Code indicates the current state of the core. It is identical to the stat_code port on
																//  the Status and Alarm interface. The status code ports are as follows:                            
																//	0000: Reset                                    
																//	0001: Attempting L1 synchronization            
																//	0010: Protocol version setup
																//	0011: C&M parameter setup
																//	1011: Passive Mode
																//	1110: Interface and vendor-specific negotiation
																//	1111: Operational state: link is up
																////////////////////////////////////////////////////////////////////////////////////////////////////////
			unsigned int 	alrm_summary			:  1;		//	Summary Alarm
																//	The summary alarm bit is identical to the stat_alarm bit on the Status and Alarm interface. It
																//	is set whenever any of the following conditions occur:        
																//	- If the SDI bit or the Reset bit is set in the Transmit CPRI Alarms register.                                
																//	- Local Loss Of Frame (LOF), Loss of Signal (LOS) or Remote Alarm Indication (RAI) bits set. A 
																//	  local LOF or LOS results in the LOF or LOS bit being set in the transmitted Z.130.0 bits     
																//	  respectively. A local LOF or LOS also causes a local RAI which is returned in the transmitted
																//	  Z.130.0 RAI bit.                                                                             
																//	-  LOF, LOS or RAI bit set in received Z.130.0. When any of these alarms are seen for the first
																//	  time the core returns to carrying out L1 Synchronization and rate negotiation. If the alarm  
																//	  persists, a slave CPRI core can still become operational albeit with the summary alarm bit   
																//	  set. A master CPRI core also completes L1 synchronization and rate negotiation regardless    
																//	  of received alarms.                                                                          
			unsigned int 	reserved				: 27;		//	
		} _bitval;												//	
	} REG00;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned char		_intval;							//  Miscellaneous Status Register (0x1)                                                                 
		struct {												// 	Bits 31:16 of this register carry read-only information on the version of the core. Bits 15:8       
																//	are the latched error register bits and are set High when the relevant error condition is           
																//	detected. They are reset when register 0x1 is read through the management interface.                
			unsigned int 	LOS						:  1;		//	0 Local loss of signal
			unsigned int 	LOF						:  1;		//	1 Local loss of frame synchronization
			unsigned int 	reserved				:  4;		//  
			unsigned int 	license					:  1;		//	When 1, core has been generated using a hardware evaluation license
			unsigned int 	coremode				:  1;		//	When 1, core is a master port; when 0, core is a slave port.
			unsigned int 	remote_reset			:  1;		//	Latched version of remote Reset
			unsigned int 	remote_rai				:  1;		//	Latched version of remote RAI
			unsigned int 	remote_sap_di			:  1;		//	Latched version of remote Service Access Point (SAP) Defect Indication
			unsigned int 	remote_los				:  1;		//	Latched version of remote loss of signal (LOS)
			unsigned int 	remote_lof				:  1;		//	Latched version of remote loss of frame synchronization (LOF)
			unsigned int 	local_rai				:  1;		//	Latched version of local RAI
			unsigned int 	local_los				:  1;		//	Latched version of local loss of signal (LOS)
			unsigned int 	local_lof				:  1;		//	Latched version of local loss of frame synchronization (LOF)
			unsigned int 	Revision				:  4;		//	Revision
			unsigned int 	MINOR_VER				:  4;		//	Minor version
			unsigned int 	MAJOR_VER				:  8;		//	Major version
		} _bitval;												//	Notes:                                                                         
	} REG01;													//	1. Bits 0 and 1 are not latched and clear by themselves when LOS and LOF clear.
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned char		_intval;							//	Current HDLC Rate Register (0x2)	
		struct {												//	
			unsigned int 	hdlc_rate				:  3;		//	Current HDLC Rate Encoding                                                              
																//    000: No HDLC channel                                                                  
																//    001: 240 kb/s                                                                         
																//    010: 480 kb/s                                                                         
																//    011: 960 kb/s                                                                         
																//    100: 1,920 kb/s                                                                       
																//    101: 2,400 kb/s                                                                       
																//    110: Highest possible HDLC bit rate for line rates above 3,072.0 Mb/s.                
																//    		3,840 kb/s when core is operating at 4,915.2 Mb/s                               
																//    		4,800 kb/s when core is operating at 6,144.0 Mb/s                               
																//    		7,680 kb/s when core is operating at 8,110.08, 9,830.4, 10,137.6, 12,165.12, and
																//    24,330.24 Mb/s                                                                        
																//    111: User defined HDLC rate                                                           
			unsigned int 	reserved				: 29;		//	
		} _bitval;												//	
	} REG02;													//
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned char		_intval;							//	Current Ethernet Pointer Register (0x3)	
		struct {												//	
			unsigned int 	cur_enet_pt				:  6;		//	Current Ethernet pointer. Value from 20 to 63, where 20 is the highest bandwidth, or 0 if a
			unsigned int 	reserved				: 26;		//	passive link is required, or is in operation.
		} _bitval;												//	
	} REG03;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Received Subchannel 2, Word 0 Register (0x4)	
		struct {												//
			unsigned int 	rcvd_sub_ch2			: 32;		//	Received value of control word Z.2.0. See CPRI Specification v7.0 [Ref 1], Section 4.2.7.6, ¡°L1
																//	Inband Protocol.¡± 										
		} _bitval;												//	
	} REG04;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Received Subchannel 2, Word 1 Register (0x5)	
		struct {												//	
			unsigned int 	rcvd_sub_ch2			: 32;		//	Received value of control word Z.2.0. See CPRI Specification v7.0 [Ref 1], Section 4.2.7.6, ¡°L1
																//	Inband Protocol.¡± 										
		} _bitval;												//	
	} REG05;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Received Subchannel 2, Word 2 Register (0x6)	
		struct {												//	
			unsigned int 	rcvd_sub_ch2			: 32;		//	Received value of control word Z.2.0. See CPRI Specification v7.0 [Ref 1], Section 4.2.7.6, ¡°L1
																//	Inband Protocol.¡± 										
		} _bitval;												//	
	} REG06;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Received Subchannel 2, Word 3 Register (0x7)	
		struct {												//	
			unsigned int 	rcvd_sub_ch2			: 32;		//	Received value of control word Z.2.0. See CPRI Specification v7.0 [Ref 1], Section 4.2.7.6, ¡°L1
																//	Inband Protocol.¡± 										
		} _bitval;												//	
	} REG07;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Transceiver Loopback and Ethernet Reset Request Register (0x8)	
		struct {												//	
			unsigned int 	reset_enet_tx			:  1;		//	Reset the Ethernet transmit block. Although this bit is writable, it is always read as 0 as the
																//	reset is immediate.                                                                            
			unsigned int 	reset_enet_rx			:  1;		//	Reset the Ethernet transmit block. Although this bit is writable, it is always read as 0 as the
																//	reset is immediate.                                                                            
			unsigned int 	loopback				:  2;		//	Loopback (defaults to 00)                             
																//	00: Normal Operation                                  
																//  10: Near-end physical medium attachment (PMA) Loopback
																//  01,11: Reserved                                       
			unsigned int 	reserved				: 28;		//	
		} _bitval;												//	
	} REG08;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Transceiver Barrel Shift Position Register(0x9)	
		struct {												//	
			unsigned int 	curPosBS				:  7;		//	Current position of the transceiver receive barrel shifter. See R21 Calculation for more details.
			unsigned int 	reserved				: 25;		//	
		} _bitval;												//	
	} REG09;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Preferred HDLC Rate Register (0xA)	
		struct {												//	
			unsigned int 	prfrdHdlcrate			:  3;		//	The preferred HDLC rate for the link. This sets the initial value the core uses in negotiating a
																//	common rate with a peer. To ensure correct operation it should be set before link initialization.
																//	Typically, this is achieved by disabling the core through the line-speed capability register. For
																//	valid values, see Table 2-5. Defaults to 480 kb/s.
			unsigned int 	hdlcValidVec			: 10;		//	HDLC byte valid vector. These bits provide support for the user-defined HDLC rate, see    
																//  Table 2-5. The vector value indicates which bytes in the HDLC codeword contain valid data.
			unsigned int 	reserved				: 19;		//	
		} _bitval;												//	
	} REG0A;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Preferred Ethernet Pointer Register (0xB)	
		struct {												//	
			unsigned int 	prfrdEnetPt				:  6;		//	The preferred value of the Ethernet pointer.
																//	The preferred value is used by the core in negotiating a common rate with its peer. The value
																//	must be between 20 and 63 decimal, where 20 is the highest bandwidth, or 0 to indicate no
																//	Ethernet channel. To ensure correct operation it should be set before link initialization.
																//	Typically this is achieved by disabling the core through the line speed capability register.
																//	Defaults to 20 in non-ORI cores and to 53 in cores supporting ORI.
			unsigned int 	reserved				: 26;		//	
		} _bitval;												//	
	} REG0B;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Current Line Speed Register (0xC)	
		struct {												//	
			unsigned int 	line_speed_0			:  1;		//	614.4 Mb/s
			unsigned int 	line_speed_1			:  1;		//	1,228.8 Mb/s
			unsigned int 	line_speed_2			:  1;		//	2,457.6 Mb/s
			unsigned int 	line_speed_3			:  1;		//	3,072.0 Mb/s
			unsigned int 	line_speed_4			:  1;		//	4,915.2 Mb/s
			unsigned int 	line_speed_5			:  1;		//	6,144.0 Mb/s
			unsigned int 	line_speed_6			:  1;		//	9,830.4 Mb/s
			unsigned int 	line_speed_7			:  1;		//	10,137.6 Mb/s
			unsigned int 	line_speed_8			:  1;		//	8,110.08 Mb/s
			unsigned int 	line_speed_9			:  1;		//	12,165.12 Mb/s
			unsigned int 	line_speed_10			:  1;		//	24,330.24 Mb/s (Versal GTY or UltraScale GTYE3/GTYE4 only)
			unsigned int 	line_speed_11			:  1;		//	 8,110.08 Mb/s FEC Enabled Mode (Versal GTY or UltraScale GTYE3/GTYE4 only)
			unsigned int 	line_speed_12			:  1;		//	 10,137.6 Mb/s FEC Enabled Mode (Versal GTY or UltraScale GTYE3/GTYE4 only)
			unsigned int 	line_speed_13			:  1;		//	12,165.12 Mb/s FEC Enabled Mode (Versal GTY or UltraScale GTYE3/GTYE4 only)
			unsigned int 	line_speed_14			:  1;		//	24,330.24 Mb/s FEC Enabled Mode (Versal GTY or UltraScale GTYE3/GTYE4 only)
			unsigned int 	reserved				: 17;		//	
		} _bitval;												//	
	} REG0C;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Line Speed Capability Register (0xD)
		struct {												//	
			unsigned int 	capability_0			:  1;		//	Capable of 614.4 Mb/s
			unsigned int 	capability_1			:  1;		//	Capable of 1,228.8 Mb/s
			unsigned int 	capability_2			:  1;		//	Capable of 2,457.6 Mb/s
			unsigned int 	capability_3			:  1;		//	Capable of 3,072.0 Mb/s
			unsigned int 	capability_4			:  1;		//	Capable of 4,915.2 Mb/s
			unsigned int 	capability_5			:  1;		//	Capable of 6,144.0 Mb/s
			unsigned int 	capability_6			:  1;		//	Capable of 9,830.4 Mb/s
			unsigned int 	capability_7			:  1;		//	Capable of 10,137.6 Mb/s
			unsigned int 	capability_8			:  1;		//	Capable of 8,110.08 Mb/s
			unsigned int 	capability_9			:  1;		//	Capable of 12,165.12 Mb/s
			unsigned int 	capability_10			:  1;		//	Capable of 24,330.24 Mb/s (Versal GTY or UltraScale GTYE3/GTYE4 only)
			unsigned int 	capability_11			:  1;		//	Capable of 8,110.08 Mb/s FEC Enabled Mode (Versal GTY or UltraScale GTYE3/GTYE4 only)
			unsigned int 	capability_12			:  1;		//	Capable of 10,137.6 Mb/s FEC Enabled Mode (Versal GTY or UltraScale GTYE3/GTYE4 only)
			unsigned int 	capability_13			:  1;		//	Capable of 12,165.12 Mb/s FEC Enabled Mode (Versal GTY or UltraScale GTYE3/GTYE4 only)
			unsigned int 	capability_14			:  1;		//	Capable of 24,330.24 Mb/s FEC Enabled Mode (Versal GTY or UltraScale GTYE3/GTYE4 only)
			unsigned int 	reserved				: 17;		//	
		} _bitval;												//	
	} REG0D;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	General Configuration and Transmit CPRI Alarms Register (0xE)	
		struct {												//	
			unsigned int 	reset					:  1;		//	Reset (Downlink-Request, Uplink-Acknowledge)
																//	When this bit is set to 1 on a core configured as a Master, a 1 is transmitted in the
																//	reset bit of control word Z.130.0 of the outbound CPRI frame. When the Reset bit is
																//	then set to 0, the core continues to transmit a 1 for the Z.130.0 reset bit for 10
																//	Hyperframes and then reverts to transmitting 0.
																//	When the core is configured as a slave, setting this bit to 1 causes the Reset bit in
																//	Z.130.0 to be asserted as reset acknowledge. After a 0 is written the core transmits a
																//	1 for the Z.130.0 Reset bit for 5 Hyperframes and then reverts to transmitting 0.
																//	Other than obeying the requirements specified previously for performing two writes
																//	on the management interface (that is, wait for mgmnt_ack and then deassert
																//	mgmnt_req signal for at least one clock cycle before starting a subsequent write)
																//	there is no delay requirement between writing 1 and writing 0 to the Reset bit, bit 0.
																//	See section 4.2.7.6.1 of CPRI Specification 7.0 [Ref 1] for more information				
			unsigned int 	reserved0				:  1;		//	
			unsigned int 	SDI						:  1;		//	SAP Defect Indicator (SDI)
			unsigned int 	reserved1				:  5;		//	
			unsigned int 	slaveTxEn				:  1;		//	Slave Transmit Enable
																//	When the Slave Transmit Enable bit is set to 0, the slave does not turn on its     
																//	transmitted output until HFNSYNC is achieved. When set to 1, the slave does turn   
																//	on its transmitted output immediately on start-up. This bit is read when the design
																//	enters the L1 synchronization state.                                               
			unsigned int 	reserved2				:  6;		//	
			unsigned int 	syncHeadRemoval			:  1;		//	Sync Header Reversal                                                               
																//	When set to 1 the txheader(1:0) and rxheader(1:0) bits are reversed if 64B66B
																//	encoding is enabled.                                                         
			unsigned int 	HdlcRateAdapt			:  1;		//	HDLC Rate Adaptation
																//	When set to 1, the enable for the transmit data and the valid signals for the receive
																//	data are pulsed High at regular intervals. This maintains the average HDLC data rate
																//	negotiated at start-up. When set to 0, the core outputs enable and valid signals that
																//	frame a burst of HDLC data. The length of the burst is dependent on the HDLC rate
																//	negotiated at start-up
			unsigned int 	EnetGapInCMChan			:  1;		//	Ethernet Gap in C&M Channel
																//	When set to 1, the core inserts Ethernet interpacket gaps across the CPRI fast C&M
																//	channel. When set to 0, the core does not insert interpacket gaps on the CPRI Fast
																//	C&M channel but sends frames as fast as they are supplied on the Ethernet interface.
			unsigned int 	EnetRecvrIgnTxEn		:  1;		//	Ethernet Receiver Ignores TX_EN
																//	When set to 0, the core does not attempt to source a frame on the Ethernet receive
																//	interface if a transmission is in progress (true half-duplex). When set to 1, the
																//	receiver ignores the transmitter and sources a frame on the receive interface if one
																//	is available.
			unsigned int 	EnetTransIgnTxEn		:  1;		//	Ethernet Transmitter Ignores RX_DV
																//	When set to 0, the core asserts eth_col if eth_tx_en is asserted at the same time as
																//	eth_rx_dv. When set to 1, eth_col does not depend on the state of eth_rx_dv.
			unsigned int 	EnetGapByteCnt			:  4;		//	Ethernet Gap Byte Count
																//	If the Ethernet Gap in C&M Channel bit (bit 17) is set to 1, this field defines the
																//	number of bytes of Interframe Gap. The valid range is 3 to 15. This functionality is
																//	not supported when the GMII interface is selected.
			unsigned int 	EnetJamByteCnt			:  4;		//	Ethernet Jam Byte Count
																//	If Ethernet Receiver Ignores TX_EN is FALSE, this field defines the number of bytes
																//	the core asserts the eth_rx_er signal on the Ethernet interface. Valid values: 1 to 15.
			unsigned int 	GmiiMode				:  1;		//	GMII mode
																//	If the GMII interface is selected and this field is set to 1 then 8-bit GMII data is
																//	transferred over the GMII interface. If this field is set to 0 4-bit MII data is transferred.
			unsigned int 	reserved3				:  2;		//	Reserved
			unsigned int 	SoftReset				:  1;		//	Software reset
																//	When set to 1 the core performs a reset. The bit reads back a 1 while reset is in
																//	progress and 0 when complete. The reset is considered complete when clk_ok is
																//	asserted. The software reset does not affect the other management register settings.
																//	clk_ok remains Low until a valid line rate is selected by the core. Setting the line
																//	speed capability register to 0 does not disable the management interface.
		} _bitval;												//	                       
	} REG0E;													//
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	R21 Timers Register (0xF)
		struct {												//	
			unsigned int 	CoarseTimerVal			: 18;		//	Coarse timer value
			unsigned int 	FifoTxTimeVal			: 14;		//	FIFO transit time value
		} _bitval;												//	
	} REG0F;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Current Protocol Version Register (0x10)
		struct {												//	
			unsigned int 	CurProtocolVer			:  8;		//	Current protocol version
			unsigned int 	reserved				: 24;		//	Reserved
		} _bitval;												//	
	} REG10;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Preferred Protocol Version Register (0x11)
		struct {												//	
			unsigned int 	PreferdPVer				:  8;		//	Preferred Protocol Version
																//	At speeds of 3,072.0 Mb/s and under and at 10,137.6 Mb/s, 12,165.12, and 24,330.24 Mb/s,
																//	protocol version 1 is supported. At other speeds protocol versions 1 and 2 are supported.
																//	Default is protocol version 2.
																//	At line rates of 4,915.2, 6,144.0 and 9,830.4 Mb/s data scrambling is enabled when the protocol
																//	version on the link has been negotiated to version 2 and there is a non-zero value
																//	programmed into the Scrambler Seed register at address 0x12. To ensure correct operation it
																//	should be set before link initialization. Typically this is achieved by disabling the core through
																//	the line speed capability register.
			unsigned int 	reserved				: 24;		//	Reserved
		} _bitval;												//	
	} REG11;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Scrambler Seed Register (0x12)
		struct {												//	
			unsigned int 	init_seed				: 31;		//	If the protocol on the CPRI link is set to 2, the data is scrambled by a side-stream scrambler
																//	prior to encoding. This field sets the seed value that the scrambler is initialized to.
			unsigned int 	reserved				: 1;		//	Reserved
		} _bitval;												//	
	} REG12;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Descrambler Seed Register (0x13)
		struct {												//	
			unsigned int 	rcvd_seed 				: 30;			//	This field holds the received seed value when the protocol on the CPRI link is set to 2. If the
																//	protocol version is set to 1 on the link, this field is invalid.
			unsigned int 	reserved				: 1;		//	Reserved
		} _bitval;												//	
	} REG13;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Current Protocol Version Register (0x10)
		struct {												//	
			unsigned int 	fifo_time	 			: 14;		//	Transmit FIFO transit time
			unsigned int 	reserved				: 18;		//	Reserved
		} _bitval;												//	
	} REG14;		
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Watchdog Timeout Value Register (0x15)
		struct {												//	
			unsigned int 	wdt_val		 			: 32;		//	Watchdog Timeout Value
																//	A timer in the core resets the transceiver after a certain amount of time has passed with no
																//	valid data received. This register holds the number of management clock cycles for the timer
																//	to wait before resetting the core. With a management clock speed of 125 MHz, the register
																//	times out after around 2s default for 7 series devices. When the register is set to 0x00000000,
																//	the watchdog timer is disabled. This is the default condition for UltraScale devices.
		} _bitval;												//	
	} REG15;													//
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Gearbox Latency Register (0x16)
		struct {												//	
			unsigned int 	trans_gb_lat			: 16;		//	Transmit FIFO transit time
			unsigned int 	rcvd_gb_lat				: 16;		//	Receiver Gearbox Latency
		} _bitval;												//	
	} REG16;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	FIFO Fill Level Register (0x17)
		struct {												//	
			unsigned int 	fifo_fill_lvl 			:  9;		//	FIFO Fill Level
																//	In master cores the starting level of the clock-domain crossing (CDC) FIFO can be set using
																//	this register. By default the CDC FIFO fills to fill_level=64 before reading is enabled. The half
																//	full level for Standard CDC FIFO depth is 64 and for Extended CDC FIFO is 256. These values
																//	maximize the cores ability to buffer against transmission line jitter. To reduce latency, at the
																//	expense of reduced cable length support, the FIFO fill level can be reduced.
			unsigned int 	reserved				: 23;		//	Reserved
		} _bitval;												//	
	} REG17;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	General Debug Register (0x18)
		struct {												//	
			unsigned int 	protocol_rcvd 			:  1;		//	Invalid Protocol Received
			unsigned int 	hdlc_rate_rcvd 			:  1;		//	Invalid HDLC Rate Received
			unsigned int 	eth_ptr_rcvd			:  1;		//	Invalid Ethernet Pointer Received
			unsigned int 	cdc_fifo_err 			:  1;		//	CDC FIFO Error
			unsigned int 	reserved				: 28;		//	Reserved
		} _bitval;												//	
	} REG18;													//	
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	High Resolution FIFO Transit Time-Integer Part Register (0x19)
		struct {												//	
			unsigned int 	fifo_time	 			:  9;		//	FIFO transit time (Integer part)
			unsigned int 	reserved				: 23;		//	Reserved
		} _bitval;												//	
	} REG19;													//
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	High Resolution FIFO Transit Time-Fractional Part Register (0x1A)
		struct {												//	
			unsigned int 	fifo_time	 			: 16;		//	FIFO transit time (Fractional part)
			unsigned int 	reserved				: 16;		//	Reserved
		} _bitval;												//	
	} REG1A;		
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Current Protocol Version Register (0x1B)
		struct {												//	
			unsigned int 	stat_rx_align_status	:  1;		//	When High this signal indicates that alignment to the incoming codeword boundary position
																//	has been achieved and the receiver is accepting and processing data
			unsigned int 	stat_rx_delay			:  7;		//	Indicates the fraction of a clock cycle delay that is added to the RX datapath latency by the
																//	FEC input gearbox. A value of 0 means no additional delay, a value of 65 means 65/66 of a
																//	clock cycle is being added
			unsigned int 	stat_symbol_errors		:  3;		//	Indicates the number of symbol errors corrected in each codeword
			unsigned int 	reserved				: 21;		//	Reserved
		} _bitval;												//	
	} REG1B;
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	FEC CW Count Register (0x1C)
		struct {												//	
			unsigned int 	cw_count	 			: 32;		//	Indicates the number of received RS-FEC codewords
		} _bitval;												//	
	} REG1C;
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	FEC Corrected CW Count Register (0x1D)
		struct {												//	
			unsigned int 	corr_cw_count 			: 32;		//	Indicates the number of corrected RS-FEC codewords
		} _bitval;												//	
	} REG1D;
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	FEC Uncorrected CW Count Register (0x1E)
		struct {												//	
			unsigned int 	uncorr_cw_count	 		: 32;		//	Indicates the number of uncorrected RS-FEC codewords
		} _bitval;												//	
	} REG1E;
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	FEC Control Register (0x1F)
		struct {												//	
			unsigned int 	fec_err_inject	 		:  4;		//	Transmit FIFO transit time
			unsigned int 	fec_err_inject_seed		:  6;		//	Transmit FIFO transit time
			unsigned int 	reserved				: 22;		//	Reserved
		} _bitval;												//	
	} REG1F;
	union {														////////////////////////////////////////////////////////////////////////////////////////////////////////
		unsigned int		_intval;							//	Hard FEC Variable Latency Register (0x20)
		struct {												//	
			unsigned int 	fec_lat	 				: 16;		//	Hard FEC Variable Latency (in integer clock cycles)
			unsigned int 	reserved				: 16;		//	Reserved
		} _bitval;												//	
	} REG20;


};
