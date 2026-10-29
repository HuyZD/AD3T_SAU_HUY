
#include "plmn.h"
#include "xil_printf.h"

int PLMN_LOG_DEBGUG = 2 ;
// get_bits function
uint64_t get_bits(const unsigned char* buffer, size_t buffer_len, int* bit_offset, int num_bits_to_read) {
    if (num_bits_to_read > 64 || num_bits_to_read < 0) { return 0; }
    uint64_t result = 0, i;
    for (i = 0; i < num_bits_to_read; ++i) {
        int current_bit_pos = *bit_offset + i;
        int byte_index = current_bit_pos / 8;
        int bit_in_byte = current_bit_pos % 8;
        if (byte_index >= buffer_len) { return 0; }
        result <<= 1;
        if ((buffer[byte_index] >> (7 - bit_in_byte)) & 1) { result |= 1; }
    }
    *bit_offset += num_bits_to_read;
    return result;
}

/**
 * Decodes the SIB1 payload
 */
void decode_sib1_validated(const unsigned char* payload, size_t payload_len, SIB1_Info* info) {
    int bit_offset = 0, i;
    memset(info, 0, sizeof(SIB1_Info));

    // --- Common Configure and PLMN Info (32 bits / 4 bytes) ---
    get_bits(payload, payload_len, &bit_offset, 2); // Skip flags

    int p_Max_flag = get_bits(payload, payload_len, &bit_offset, 1);

    int tdd_Config_flag = get_bits(payload, payload_len, &bit_offset, 1);

    int nonCriExt_flag = get_bits(payload, payload_len, &bit_offset, 1);

    // --- Cell Acess Related Infor

    int csg_identity_flag = get_bits(payload, payload_len, &bit_offset, 1);

    int num_plmn = get_bits(payload, payload_len, &bit_offset, 3) + 1;

	if(PLMN_LOG_DEBGUG > 1)
	{
//		printf("  Number of PLMN: %d\n", num_plmn);
	}

    for ( i = 0; i < num_plmn; ++i) {
//		printf("   PLMN[%d]:\n",i);
        int mcc_present = get_bits(payload, payload_len, &bit_offset, 1);
        if (mcc_present) {
            uint64_t mcc_raw = get_bits(payload, payload_len, &bit_offset, 12);
			if(PLMN_LOG_DEBGUG > 1)
			{
//				printf("    MCC: %d%d%d\n", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);
//		        log_print_to_file("MCC: %d%d%d\n", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);
			}
			if (i == 0) snprintf(info->mcc, sizeof(info->mcc), "%d%d%d", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);
			if (i == 1) snprintf(info->mcc_2, sizeof(info->mcc_2), "%d%d%d", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);
			if (i == 2) snprintf(info->mcc_3, sizeof(info->mcc_3), "%d%d%d", (int)(mcc_raw>>8)&0xF, (int)(mcc_raw>>4)&0xF, (int)(mcc_raw)&0xF);

        } else {
            if (i == 0) snprintf(info->mcc, sizeof(info->mcc), "N/A");
        }
        int mnc_len_flag = get_bits(payload, payload_len, &bit_offset, 1);
		int mnc_digits = mnc_len_flag == 0 ? 2 : 3;
        uint64_t mnc_raw = get_bits(payload, payload_len, &bit_offset, mnc_digits * 4);

		if(PLMN_LOG_DEBGUG > 1)
		{
		//	printf("\n mnc_digits: %d[%d]\n", mnc_digits,mnc_len_flag);
		}

		if (i == 0) {
            if (mnc_digits == 2) snprintf(info->mnc, sizeof(info->mnc), "%02d", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
            else snprintf(info->mnc, sizeof(info->mnc), "%d%d%d", (int)(mnc_raw>>8)&0xF, (int)(mnc_raw>>4)&0xF, (int)(mnc_raw)&0xF);
        }

		if (i == 1) {
            if (mnc_digits == 2) snprintf(info->mnc_2, sizeof(info->mnc_2), "%02d", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
            else snprintf(info->mnc_2, sizeof(info->mnc_2), "%d%d%d", (int)(mnc_raw>>8)&0xF, (int)(mnc_raw>>4)&0xF, (int)(mnc_raw)&0xF);
        }
		if (i == 2) {
            if (mnc_digits == 2) snprintf(info->mnc_3, sizeof(info->mnc_3), "%02d", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
            else snprintf(info->mnc_3, sizeof(info->mnc_3), "%d%d%d", (int)(mnc_raw>>8)&0xF, (int)(mnc_raw>>4)&0xF, (int)(mnc_raw)&0xF);
        }


		if(PLMN_LOG_DEBGUG > 1)
		{
//		    printf("    MNC: %02d\n", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
//		    log_print_to_file("MNC: %02d\n", (int)(((mnc_raw>>4)&0xF)*10 + (mnc_raw&0xF)));
		}
        get_bits(payload, payload_len, &bit_offset, 1); // Skip reservedForOperatorUse
      //  break;
    }

    // --- The structure is now simple and confirmed ---
    // trackingAreaCode (16 bits) comes right after.
    info->tracking_area_code = (uint32_t)get_bits(payload, payload_len, &bit_offset, 16);

    // cellIdentity (28 bits) comes right after that.
    info->cell_identity = (uint32_t)get_bits(payload, payload_len, &bit_offset, 28);
    // cellIdentity (20 bits)
    info->cell_identity = info->cell_identity/256; // The last 8 bits are padding, so we shift right by 8 bits.

    unsigned int preCellselect;
    preCellselect = (uint32_t)get_bits(payload, payload_len, &bit_offset, 3);
//    printf ("preCellselect: %d\n",preCellselect);

    if (csg_identity_flag == 1)
    {
    	get_bits(payload, payload_len, &bit_offset,27); // skip csg_Identity field
    }


    int q_RxLevMinOffset_flag = get_bits(payload, payload_len, &bit_offset,1);
//    printf ("q_Rx_flag: %d\n",q_Rx_flag);

    int q_RxLevMin = get_bits(payload, payload_len, &bit_offset,6);

    if (q_RxLevMinOffset_flag == 1) {
    	int q_RxLevMinOffset = get_bits(payload, payload_len, &bit_offset, 3);
    }

    if (p_Max_flag == 1)
    {
    	int p_Max = get_bits(payload, payload_len, &bit_offset, 6);
    }

    int band_index = info -> band_id = (uint32_t)get_bits(payload, payload_len, &bit_offset, 6);
//    printf ("band_id: %d\n",band_index);
	if(PLMN_LOG_DEBGUG > 1)
	{
//		printf("  eNodeB ID: %u\n",info->cell_identity);
//		printf("NEID (Cell Identity): %u\n", info->cell_identity);
//		log_print_to_file("NEID (Cell Identity): %u\n", info->cell_identity);
	}

}

//bit reversal
//unsigned char reverse_byte_bits(unsigned char b) {
//    b = ((b & 0xF0) >> 4) | ((b & 0x0F) << 4);
//    b = ((b & 0xCC) >> 2) | ((b & 0x33) << 2);
//    b = ((b & 0xAA) >> 1) | ((b & 0x55) << 1);
//    return b;
//}
