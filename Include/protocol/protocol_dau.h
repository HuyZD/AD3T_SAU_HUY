#ifndef __PROTOCOL_DAU_H__
#define __PROTOCOL_DAU_H__

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Protocol constants
 * ========================================================================= */

/* MAIN READ */
#define AD3T_DAU_MAIN_READ_REQ             0x00U
#define AD3T_DAU_MAIN_READ_ACK             0x80U
#define AD3T_DAU_MAIN_BODY_SIZE            240U

/* TOPOLOGY READ */
#define AD3T_DAU_TOPOLOGY_READ_REQ         0x60U
#define AD3T_DAU_TOPOLOGY_READ_RSP         0x61U
#define AD3T_DAU_TOPOLOGY_BODY_SIZE        93U

/* Common frame */
#define AD3T_PROTOCOL_SYNC                0x16U
#define AD3T_PROTOCOL_MAX_BODY             1500U

/* DEVICE ID LOOKUP */
#define AD3T_DAU_DEVICE_ID_LOOKUP_REQ      0x0AU
#define AD3T_DAU_DEVICE_ID_LOOKUP_RSP      0x8AU
#define AD3T_DAU_DEVICE_ID_BODY_SIZE       12U
#define AD3T_DAU_REPEATER_ID_SIZE          2U
#define AD3T_DAU_RESERVED_SIZE             10U

/* TABLE QUERY */
#define AD3T_DAU_TABLE_QUERY_REQ           0x04U
#define AD3T_DAU_TABLE_QUERY_RSP           0x84U
#define AD3T_DAU_TABLE_REQ_BODY_SIZE       2U
#define AD3T_DAU_TABLE_RSP_HEADER_SIZE     2U
#define AD3T_DAU_TABLE_ENTRY_SIZE          4U

/* ADC VALUE LOOKUP */
#define AD3T_DAU_ADC_LOOKUP_REQ            0x06U
#define AD3T_DAU_ADC_LOOKUP_RSP            0x86U
#define AD3T_DAU_ADC_REQ_BODY_SIZE         1U
#define AD3T_DAU_ADC_RSP_BODY_SIZE         10U

/* AGS STATUS LOOKUP */
#define AD3T_DAU_AGS_STATUS_REQ            0xACU
#define AD3T_DAU_AGS_STATUS_RSP            0xADU
#define AD3T_DAU_AGS_STATUS_REQ_BODY_SIZE  1U
#define AD3T_DAU_AGS_STATUS_RSP_BODY_SIZE  23U

/* Band IDs */
#define AD3T_BAND_700M                     0U
#define AD3T_BAND_800M                     1U
#define AD3T_BAND_1900M                    2U
#define AD3T_BAND_2100M                    3U

/* TABLE types */
#define AD3T_TABLE_DL_OUT_DET              0U
#define AD3T_TABLE_UL_OUT_DET              1U
#define AD3T_TABLE_DL_TEMP_ATT             2U
#define AD3T_TABLE_UL_TEMP_ATT             3U

/* MAIN CONTROL (Command 0x01) */
#define DAU_MAIN_CTRL_BODY_SIZE            150U
#define DAU_MAIN_CTRL_REQUEST_CMD          0x01U
#define DAU_MAIN_CTRL_RESPONSE_CMD         0x81U
#define DAU_MAIN_CTRL_SERIAL_SIZE          20U

/* =========================================================================
 * Public data types
 * ========================================================================= */

/*
 * One queued MAIN CONTROL request.
 * The queue implementation itself remains private to protocol_dau.c.
 */
typedef struct
{
    uint8_t dau_index;
    uint8_t body[DAU_MAIN_CTRL_BODY_SIZE];
} DAU_WRITE_QUEUE_ITEM;

/*
 * MAIN CONTROL field identifiers.
 * Scalar fields consume one value; array fields consume the Protocol-defined
 * number of values (currently four for the array fields).
 */
typedef enum
{
    DAU_FIELD_BOOT_INITIALIZATION = 0,

    DAU_FIELD_DL_ALC_LEVEL,
    DAU_FIELD_DL_ALC_OFFSET,
    DAU_FIELD_DL_ALC_ON_OFF,
    DAU_FIELD_UL_AGC_ON_OFF,
    DAU_FIELD_UL_AGC_OFFSET,

    DAU_FIELD_DL_AMP_ON_OFF_700M,
    DAU_FIELD_DL_AMP_ON_OFF_800M,
    DAU_FIELD_DL_AMP_ON_OFF_1900M,
    DAU_FIELD_DL_AMP_ON_OFF_2100M,
    DAU_FIELD_UL_AMP_ON_OFF_700M,
    DAU_FIELD_UL_AMP_ON_OFF_800M,
    DAU_FIELD_UL_AMP_ON_OFF_1900M,
    DAU_FIELD_UL_AMP_ON_OFF_2100M,

    DAU_FIELD_DL_ATT_700M,
    DAU_FIELD_DL_ATT_800M,
    DAU_FIELD_DL_ATT_1900M,
    DAU_FIELD_DL_ATT_2100M,
    DAU_FIELD_UL_ATT_700M_B12,
    DAU_FIELD_UL_ATT_700M_B13,
    DAU_FIELD_UL_ATT_800M,
    DAU_FIELD_UL_ATT_1900M,
    DAU_FIELD_UL_ATT_2100M,

    DAU_FIELD_DL_ATT_OFFSET_700M,
    DAU_FIELD_DL_ATT_OFFSET_800M,
    DAU_FIELD_DL_ATT_OFFSET_1900M,
    DAU_FIELD_DL_ATT_OFFSET_2100M,
    DAU_FIELD_UL_ATT_OFFSET_700M_B12,
    DAU_FIELD_UL_ATT_OFFSET_700M_B13,
    DAU_FIELD_UL_ATT_OFFSET_800M,
    DAU_FIELD_UL_ATT_OFFSET_1900M,
    DAU_FIELD_UL_ATT_OFFSET_2100M,

    DAU_FIELD_DL_AGS_LOW_ATT,
    DAU_FIELD_DL_AGS_HIGH_ATT,
    DAU_FIELD_TEMP_HIGH,
    DAU_FIELD_TEMP_OFFSET,
    DAU_FIELD_BAND_USE_700M,
    DAU_FIELD_BAND_USE_800M,
    DAU_FIELD_BAND_USE_1900M,
    DAU_FIELD_BAND_USE_2100M,
    DAU_FIELD_ALARM_DURATION,
    DAU_FIELD_IR_PWM,
    DAU_FIELD_IR_SEL,
    DAU_FIELD_LED_TEST,

    DAU_FIELD_DL_INPUT_LOW_LEVEL,

    DAU_MAIN_FIELD_COUNT
} DAU_MAIN_FIELD;

/* =========================================================================
 * Public APIs - MAIN CONTROL / WRITE QUEUE
 * ========================================================================= */

/*
 * Set one MAIN CONTROL field in a 150-byte Body.
 * The Body must be zero-initialized before the first Set call.
 * The function updates the associated Control Mask bit.
 */
int DAU_MainControl_Set(uint8_t *body,
                       DAU_MAIN_FIELD field,
                       const void *values);

/* Body[13..32], maximum 20 characters; sets Mask1 bit 0x40. */
int DAU_MainControl_SetSerialNumber(uint8_t *body,
                                   const char *serial_number);

/* Enqueue one complete MAIN CONTROL request; does not wait for DAU response. */
int DAU_EnqueueWrite(const DAU_WRITE_QUEUE_ITEM *request);

/* =========================================================================
 * Public initialization API
 * ========================================================================= */

/* Create and detach the DAU protocol thread. */
void init_common_dau(void);

#ifdef __cplusplus
}
#endif

#endif /* __PROTOCOL_DAU_H__ */
