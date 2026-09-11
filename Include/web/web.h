/* web.h:
 *
 */
#include <linux/rtc.h>  // For struct rtc_time, RTC_SET_TIME

// Configuration for NTP
#define NTP_PORT        123
#define NTP_TIMESTAMP_DELTA 2208988800ull // Seconds between 1/1/1900 and 1/1/1970

// Configuration for the retry mechanism
#define MAX_NTP_ATTEMPTS          3 // Maximum number of attempts
#define NTP_RETRY_DELAY_SECONDS   5 // Wait time between attempts (seconds)
#define NTP_RECEIVE_TIMEOUT_SECONDS 10 // Timeout for receiving NTP response (seconds)

#define IPV4_WAN_PATH "/etc/init.d/ipv4_eth0_config.sh" /*Wan*/
#define IPV4_WAN_DNS_PATH "/etc/init.d/resolv.conf" /*Wan*/
#define IPV4_LAN_PATH "/etc/init.d/ipv4_eth1_config.sh" /*Lan*/

#define IPV6_WAN_PATH "/etc/init.d/ipv6_eth0_config.sh" /*Wan*/
#define IPV6_LAN_PATH "/etc/init.d/ipv6_eth1_config.sh" /*lan*/

#define IPV4_WAN_CONFIG "/etc/init.d/wan_config.sh" /*wan*/

// Using the renamed struct to avoid conflicts
typedef struct {
    uint8_t li_vn_mode;
    uint8_t stratum;
    uint8_t poll;
    uint8_t precision;
    uint32_t root_delay;
    uint32_t root_dispersion;
    uint32_t ref_id;
    uint32_t ref_ts_sec;
    uint32_t ref_ts_frac;
    uint32_t orig_ts_sec;
    uint32_t orig_ts_frac;
    uint32_t recv_ts_sec;
    uint32_t recv_ts_frac;
    uint32_t tx_ts_sec;
    uint32_t tx_ts_frac;
} my_ntp_packet_t;

// Difference between Jan 1, 1900 and Jan 1, 1970
#define UNIX_OFFSET 2208988800L
#define NTP_DEFAULT_PORT "123"

// Flags 00|100|011 for li=0, vn=4, mode=3
#define NTP_FLAGS 0x23

typedef struct {

    uint8_t flags;

    uint8_t stratum;
    uint8_t poll;

    uint8_t precision;

    uint32_t root_delay;
    uint32_t root_dispersion;

    uint8_t referenceID[4];

    uint32_t ref_ts_secs;
    uint32_t ref_ts_frac;

    uint32_t origin_ts_secs;
    uint32_t origin_ts_frac;

    uint32_t recv_ts_secs; // This is what we need mostly to get current time.
    uint32_t recv_ts_fracs;

    uint32_t transmit_ts_secs;
    uint32_t transmit_ts_frac;

} ntp_packet;           // Total: 384 bits or 48 bytes.