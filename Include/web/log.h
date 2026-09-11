/* Log.h:
 *
 */

#define IR_LOG					0x0010


#define WEB_ACK_LOG				0x0001
#define WEB_REQ_LOG				0x0002
#define WEB_CTRL_LOG			0x0004
#define WEB_MEMINFO_LOG			0x0008

extern unsigned int debug_log;
extern unsigned int current_page;