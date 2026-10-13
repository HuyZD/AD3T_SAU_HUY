#ifndef __DEVICE_H__
#define __DEVICE_H__   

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
#define SAU_S_NUM_MAX      3
#define MU_NUM_MAX         4
#define RU_NUM_MAX         4

typedef enum {
    DEV_TYPE_UNKNOWN = 0,
    DEV_TYPE_DAU     = 1,
    DEV_TYPE_SAU_M   = 2,
    DEV_TYPE_SAU_S   = 3,
    DEV_TYPE_MU      = 4,
    DEV_TYPE_RU      = 5
} DEVICE_TYPE;

typedef enum {
    TOPOLOGY_UNKNOWN = 0,
    TOPOLOGY_STARTED,
    TOPOLOGY_COMPLETED,
    TOPOLOGY_FAILED
} TOPOLOGY_STATUS;

typedef struct {
    DEVICE_TYPE type;
    short device_id;         // device ID 1, 2, 3, 4
} dev_info;

typedef struct {
    dev_info info;
    short branch_id;         // branch ID 1, 2, 3, 4  
} ru_info;

typedef struct {    
    ru_info ru;                      // Info about current RU
    short children_ru_number;        // number of following RU children in same branch     
    ru_info children_ru[RU_NUM_MAX]; // RU children info in same  branch 
} ru_dev_info;

typedef struct {
    // Info about current MU
    dev_info mu;

    short br1_ru_number;  // number of RU children in branch 1
    short br2_ru_number;  // number of RU children in branch 2
    short br3_ru_number;  // number of RU children in branch 3
    short br4_ru_number;  // number of RU children in branch 4

    // RU children info in each branch 
    ru_dev_info ru_br1[RU_NUM_MAX];
    ru_dev_info ru_br2[RU_NUM_MAX];
    ru_dev_info ru_br3[RU_NUM_MAX];
    ru_dev_info ru_br4[RU_NUM_MAX];
} mu_dev_info;

struct _sau_dev_info{
    dev_info    sau;                  // Info about current SAU
    mu_dev_info *p_mu;                   // MU info

    dev_info *p_dau1;                 // DAU 1
    dev_info *p_dau2;                 // DAU 2
    dev_info *p_dau3;                 // DAU 3
  
    struct _sau_dev_info *p_sau_s1;           // SAU-S 1 info if available
    struct _sau_dev_info *p_sau_s2;           // SAU-S 2 info if available
    struct _sau_dev_info *p_sau_s3;           // SAU-S 3 info if available
    struct _sau_dev_info *p_sau_s4;           // SAU-S 4 info if available
};

typedef struct _sau_dev_info sau_dev_info;

#endif
