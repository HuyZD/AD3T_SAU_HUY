#ifndef __DEVICE_H__
#define __DEVICE_H__   

#include "stddefs.h"
#include <stdint.h>

#define SAU_M        0xFFFF0012 

#define SAU_S1       0xFFFF0112 
#define SAU_S2       0xFFFF0212 
#define SAU_S3       0xFFFF0312 
#define SAU_S4       0xFFFF0412 

#define DAU1         0xFFFF0011 
#define DAU2         0xFFFF0111 
#define DAU3         0xFFFF0211
#define MODEM        0xFFFFFFFF 
#define MODEM_AT     0xFFFFFFFF 

#define MU           0xFFFF0013 

#define RU_ID 		 0xFFFF0014

#define LMT             0xFFFFFFB0U

#define DAU_NUM_MAX        3
#define SAU_S_NUM_MAX      4
#define MU_NUM_MAX         4
#define RU_NUM_MAX         4

typedef enum {
    DEV_TYPE_UNKNOWN = 0,
    DEV_TYPE_LMT     = 0xB0,
    DEV_TYPE_MODEM   = 0x10,
    DEV_TYPE_DAU     = 0x11,
    DEV_TYPE_SAU     = 0x12,
    DEV_TYPE_MU      = 0x13,
    DEV_TYPE_RU      = 0x14
} DEVICE_TYPE;

typedef enum {
    TOPOLOGY_UNKNOWN = 0,
    TOPOLOGY_STARTED,
    TOPOLOGY_COMPLETED,
    TOPOLOGY_FAILED
} TOPOLOGY_STATUS;

typedef struct {
    uint8_t type;               // DEVICE_TYPE
    uint8_t device_id;          // device ID 1, 2, 3, 4
    uint8_t active;             // true if active, false if not
} dev_info;

typedef struct {
    // Info about current MU
    dev_info mu;

    uint8_t br1_ru_number;  // number of RU children in branch 1
    uint8_t br2_ru_number;  // number of RU children in branch 2
    uint8_t br3_ru_number;  // number of RU children in branch 3
    uint8_t br4_ru_number;  // number of RU children in branch 4

    // RU children info in each branch 
    dev_info ru_br1[RU_NUM_MAX];
    dev_info ru_br2[RU_NUM_MAX];
    dev_info ru_br3[RU_NUM_MAX];
    dev_info ru_br4[RU_NUM_MAX];
} mu_dev_info;

// SAU SLAVE
typedef struct  {
    dev_info    sau;                  // Info about current SAU
    mu_dev_info mu;                   // MU child info
} sau_sl_dev_info;

// SAU MASTER
typedef struct  {
    dev_info    sau;                  // Info about current SAU
    mu_dev_info mu;                   // MU child info
    dev_info        dau[DAU_NUM_MAX];
    sau_sl_dev_info sau_sl[SAU_S_NUM_MAX];       // 4 SAU SLAVES
} sau_dev_info;

#endif
