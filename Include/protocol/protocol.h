

#pragma pack(1)	// 1byte로 정렬

/*	메세지 해더  
*/
struct  msg_header {
	unsigned char    			srcID[5];
	unsigned char     			destID[5];
	unsigned char    			type;	//= commad
	unsigned short  			size;
};

#pragma pack()

extern void init_protocol(void); 
