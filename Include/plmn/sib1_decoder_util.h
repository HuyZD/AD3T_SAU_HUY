#ifndef SIB1_DECODER_UTIL_H_
#define SIB1_DECODER_UTIL_H_

#include <stdint.h>
#include <stdio.h>

extern int g_nrofDownlinkSlots;
extern int g_n_dl_symbols;
extern int g_period_ms_x1000;

typedef struct {
    char mcc[4];
    char mnc[4];
//    uint32_t tracking_area_code;
    uint32_t gnb_id;
    int long finalNRfreqIndicator;
    int long finalNRcarrierBW;
    int long finalNRoffsetToCarrier;
    int long offsetToPointA;
    int long finalNRscs;

} NR_SIB1_Info;

void decode_and_print_sib1(uint8_t *sib1_payload, int payload_size, int mode_sel, NR_SIB1_Info *NR_SIB1_Params);



#endif /* SIB1_DECODER_UTIL_H_ */
