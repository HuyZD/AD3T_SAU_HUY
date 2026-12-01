#ifndef __PROTOCOL_MU_H__
#define __PROTOCOL_MU_H__

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* AD3T MAIN command */
#define AD3T_MU_MAIN_READ_REQ             0x00U
#define AD3T_MU_MAIN_READ_RSP             0x80U
#define AD3T_MU_MAIN_CONTROL_REQ          0x01U
#define AD3T_MU_MAIN_CONTROL_RSP          0x81U

/* Protocol-defined response/request body sizes */
#define AD3T_MU_MAIN_RESPONSE_BODY_SIZE   310U
#define AD3T_MU_MAIN_CONTROL_BODY_SIZE     90U
#define AD3T_RU_MAIN_RESPONSE_BODY_SIZE   180U
#define AD3T_RU_MAIN_CONTROL_BODY_SIZE    100U

#define AD3T_MU_MAX_RU                    16U
#define AD3T_MU_WRITE_QUEUE_SIZE          32U

typedef enum
{
    MU_WRITE_TARGET_MU = 0,
    MU_WRITE_TARGET_RU = 1
} MU_WRITE_TARGET;

/*
 * Queue one complete, protocol-formatted MAIN CONTROL Body.
 *
 * MU Body: 90 bytes.
 * RU Body: 100 bytes.
 *
 * For RU requests, ru_index is zero-based:
 *   0..3   -> BR1 / RU1-1..RU1-4
 *   4..7   -> BR2 / RU2-1..RU2-4
 *   8..11  -> BR3 / RU3-1..RU3-4
 *   12..15 -> BR4 / RU4-1..RU4-4
 *
 * The caller may reuse its request object after MU_EnqueueWrite() returns.
 */
typedef struct
{
    MU_WRITE_TARGET target;
    uint8_t ru_index;
    uint16_t body_len;
    uint8_t body[AD3T_RU_MAIN_CONTROL_BODY_SIZE];
} MU_WRITE_QUEUE_ITEM;

/* Add one MU or RU MAIN CONTROL request to the bounded FIFO. */
int MU_EnqueueWrite(const MU_WRITE_QUEUE_ITEM *request);

/* Start the single MU UART protocol thread. */
void init_common_mu(void);

#ifdef __cplusplus
}
#endif

#endif /* __PROTOCOL_MU_H__ */
