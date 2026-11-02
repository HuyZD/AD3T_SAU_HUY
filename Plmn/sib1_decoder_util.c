/*
 * Decode SIB1: Need to use 2 library (libasn1c_runtime_lib and libasn1c_sib1_lib)
 */

#include "sib1_decoder_util.h"
#include "printf.h"
#include "BCCH-DL-SCH-Message.h"
#include "asn_application.h"
#include "SIB1.h"
#include "PLMN-IdentityInfo.h"
#include "PLMN-Identity.h"
#include "MCC.h"
#include "MNC.h"
#include "ServingCellConfigCommonSIB.h"
#include "TDD-UL-DL-ConfigCommon.h"
#include "TDD-UL-DL-Pattern.h"
#include "plmn.h"
#include "DownlinkConfigCommonSIB.h"
#include "FrequencyInfoDL-SIB.h"
#include "MultiFrequencyBandListNR-SIB.h"
#include "FreqBandIndicatorNR.h"
#include "NR-MultiBandInfo.h"
#include "SubcarrierSpacing.h"
#include "SCS-SpecificCarrier.h"

int g_nrofDownlinkSlots = 0;
int g_n_dl_symbols = 0;
int g_period_ms_x1000 = 0;

static void print_mcc(const MCC_t *mcc) {
    if (mcc && mcc->list.count > 0) {
//    	printf ("Number of PLMN MCC: %d \n", mcc->list.count);
        for (int i = 0; i < mcc->list.count; i++) {
            // printf("%ld", *mcc->list.array[i]);
        }
    }
}

static void print_mnc(const MNC_t *mnc) {
    if (mnc && mnc->list.count > 0) {
//    	printf ("Number of PLMN MNC: %d \n", mnc->list.count);
        for (int i = 0; i < mnc->list.count; i++) {
            // printf("%ld", *mnc->list.array[i]);
        }
    }
}

/*
 * ============================================================================
 *
 * ============================================================================
 */
void print_row(int count, char symbol)
{
    for (int i = 0; i < count; i++) printf("+---");
    printf("+\n");

    for (int i = 0; i < count; i++) printf("| %c ", symbol);
    printf("|\n");
}

void print_mixed_row_old(int dl, int flex, int ul)
{
    int total = dl + flex + ul;

    for (int i = 0; i < total; i++) printf("+---");
    printf("+\n");

    for (int i = 0; i < dl; i++)   printf("| D ");
    for (int i = 0; i < flex; i++) printf("| F ");
    for (int i = 0; i < ul; i++)   printf("| U ");
    printf("|\n");

    for (int i = 0; i < total; i++) printf("+---");
    printf("+\n");
}
void print_mixed_row(int dl, int flex, int ul)
{
    int total = dl + flex + ul;

    const char* indent = "  ";

    printf("%s", indent);
    for (int i = 0; i < total; i++) printf("+---");
    printf("+\n");

    printf("%s", indent);
    for (int i = 0; i < dl; i++)   printf("| D ");
    for (int i = 0; i < flex; i++) printf("| F ");
    for (int i = 0; i < ul; i++)   printf("| U ");
    printf("|\n");

    printf("%s", indent);
    for (int i = 0; i < total; i++) printf("+---");
    printf("+\n");
}


void decode_and_print_sib1_old(uint8_t *sib1_payload, int payload_size) {
//    printf("\r\n--> Starting SIB1 payload decoding...\n\r");

    BCCH_DL_SCH_Message_t *pdu = NULL;

    asn_dec_rval_t rval = uper_decode(0, &asn_DEF_BCCH_DL_SCH_Message, (void **)&pdu, sib1_payload, payload_size, 0, 0);

    if (rval.code != RC_OK) {
        printf("--> DECODE FAILED! (Consumed %ld bits).\n\r", (long)rval.consumed);
    } else {
//        printf("--> DECODE SUCCESSFUL!\n\r");
        printf("\n\r-------------------------------------------\n\r");
        printf("--- Parsing SIB1 Information ---\n\r");

        if (pdu && pdu->message.present == BCCH_DL_SCH_MessageType_PR_c1 &&
            pdu->message.choice.c1.present == BCCH_DL_SCH_MessageType__c1_PR_systemInformationBlockType1) {

            SIB1_t *sib1 = &pdu->message.choice.c1.choice.systemInformationBlockType1;

            printf("[PLMN Info]\n\r");
            if (sib1->cellAccessRelatedInfo.plmn_IdentityList.list.count > 0) {
//            	printf ("Number of PLMN Identity List 1st: %d \n", sib1->cellAccessRelatedInfo.plmn_IdentityList.list.count);
//            	printf ("Number of PLMN MNC: %d \n", sib1->cellAccessRelatedInfo.plmn_IdentityList.list.array[0]);
//               	printf ("  Number of PLMN Identity List: %d \n", sib1->cellAccessRelatedInfo.plmn_IdentityList.list.count);
               	for(int i=0 ; i < sib1->cellAccessRelatedInfo.plmn_IdentityList.list.count ; i++)
               	{
					PLMN_IdentityInfo_t *plmn_info = sib1->cellAccessRelatedInfo.plmn_IdentityList.list.array[i];
					printf ("  PLMN Identity List #%d: \n", i);
					if (plmn_info && plmn_info->plmn_IdentityList.list.count > 0) {
//						printf ("    Number of PLMN ID: %d \n", plmn_info->plmn_IdentityList.list.count);
						for (int j = 0; j < plmn_info->plmn_IdentityList.list.count; j++ ) {
							PLMN_Identity_t *plmn_id = plmn_info->plmn_IdentityList.list.array[j];
							printf ("    PLMN ID [%d][%d] : \n", i, j);
							if (plmn_id->mcc) {
								printf("      MCC: ");
								print_mcc(plmn_id->mcc);
								printf("\n\r");
							}

							printf("      MNC: ");
							print_mnc(&plmn_id->mnc); //
							printf("\n\r");
						}
	//                    //  Duong try add to print plmn 2nd   ===============================
	//                    PLMN_Identity_t *plmn_id = plmn_info->plmn_IdentityList.list.array[0];
	//
	//                    if (plmn_id->mcc) {
	//                        printf("  MCC: ");
	//                        print_mcc(plmn_id->mcc);
	//                        printf("\n\r");
	//                    }
	//
	//                    printf("  MNC: ");
	//                    print_mnc(&plmn_id->mnc); //
	//                    printf("\n\r");
	//                    //====================================================================
					}

	//                for(int i = 0; i < plmn_info->cellIdentity.size; i++) {
	//                    printf("%.2X ", plmn_info->cellIdentity.buf[i]);
	//                }
					uint64_t cell_identity_val = 0;

					cell_identity_val = ((uint64_t)plmn_info->cellIdentity.buf[0] << 28) |
										((uint64_t)plmn_info->cellIdentity.buf[1] << 20) |
										((uint64_t)plmn_info->cellIdentity.buf[2] << 12) |
										((uint64_t)plmn_info->cellIdentity.buf[3] << 4)  |
										((uint64_t)plmn_info->cellIdentity.buf[4] >> 4);
					// Assuming gNB ID is 28 bits and local Cell ID is 8 bits
					const int gnb_id_length = 28;
					const int cell_id_length = 36 - gnb_id_length; // Should be 8

//					printf("    CellIdentity: %ld\n",cell_identity_val);
					uint32_t gnb_id = (uint32_t)(cell_identity_val >> cell_id_length);
					printf("    gNB ID: %d",gnb_id);
					printf("\n\r");

               	}
            }


            else
            {
                printf("  PLMN-IdentityList is empty.\n\r");
            }

            // --- 2.  TDD Pattern ---
            printf("[TDD Pattern Info]\n\r");
            if (sib1->servingCellConfigCommon) {
                ServingCellConfigCommonSIB_t *scc = sib1->servingCellConfigCommon;

                const long scs_values[] = {15, 30, 60, 120, 240, 0, 0, 0};
				const float periodicity_map[] = {
				        0.5,    // Index 0
				        0.625,  // Index 1
				        1.0,    // Index 2
				        1.25,   // Index 3
				        2.0,    // Index 4
				        2.5,    // Index 5
				        5.0,    // Index 6
				        10.0    // Index 7
				 };
                if (scc->tdd_UL_DL_ConfigurationCommon) {

                    TDD_UL_DL_Pattern_t *pattern = &scc->tdd_UL_DL_ConfigurationCommon->pattern1;
                    long indexScs = scc->tdd_UL_DL_ConfigurationCommon->referenceSubcarrierSpacing;

                    if(indexScs >= 0 && indexScs <= 5)
                    {
                    	printf("  SubcarrierSpacing: %ld kHz\n\r", scs_values[indexScs]);
                    }else {
                        printf("  Reference Subcarrier Spacing: Invalid value (%ld)\n\r", indexScs);
                    }
                    if(pattern->dl_UL_TransmissionPeriodicity >=0 && pattern->dl_UL_TransmissionPeriodicity <=7)
                    {
                    	 int period_ms_x1000 = (int)(periodicity_map[pattern->dl_UL_TransmissionPeriodicity] * 1000);
//                    	 g_period_ms_x1000 = period_ms_x1000;
                    	 printf("  dl-UL-TransmissionPeriodicity: %d.%03d ms\n\r", period_ms_x1000 / 1000, period_ms_x1000 % 1000);
                    }
                    printf("  nrofDownlinkSlots: %ld\n\r", pattern->nrofDownlinkSlots);
                    printf("  nrofDownlinkSymbols: %ld\n\r", pattern->nrofDownlinkSymbols);
                    printf("  nrofUplinkSlots: %ld\n\r", pattern->nrofUplinkSlots);
                    printf("  nrofUplinkSymbols: %ld\n\r", pattern->nrofUplinkSymbols);

                    int n_dl_slots =  pattern->nrofDownlinkSlots;
					int n_ul_slots =  pattern->nrofUplinkSlots;

					g_nrofDownlinkSlots =  pattern->nrofDownlinkSlots;
					g_n_dl_symbols = pattern->nrofDownlinkSymbols;
					g_period_ms_x1000 = pattern->dl_UL_TransmissionPeriodicity;

					int n_dl_symbols = pattern->nrofDownlinkSymbols;
					int n_ul_symbols = pattern->nrofUplinkSymbols;
					int symbols_per_slot = 14;

					int n_flex = symbols_per_slot - n_dl_symbols - n_ul_symbols;
					printf("-------------------------------------------\n\r");
					printf("\nTDD Pattern: %dD - %dS - %dU\n",n_dl_slots,1,n_ul_slots);

					// Print full slot pattern: DDDDDDDSUU
					int total_slots = n_dl_slots + 1 + n_ul_slots;

					for (int i = 0; i < total_slots; i++) printf("+---");
					printf("+\n");

					for (int i = 0; i < n_dl_slots; i++) printf("| D ");
					printf("| S ");
					for (int i = 0; i < n_ul_slots; i++) printf("| U ");
					printf("|\n");

					for (int i = 0; i < total_slots; i++) printf("+---");
					printf("+\n");

					// Special slot details
					printf("\nSpecial Slot: %dD - %dF - %dU\n", n_dl_symbols, n_flex, n_ul_symbols);
					print_mixed_row_old(n_dl_symbols, n_flex, n_ul_symbols);

                } else {
                    printf("  TDD-UL-DL-ConfigurationCommon not present.\n\r");
                }
            } else {
                printf("  ServingCellConfigCommon not present.\n\r");
            }

        } else {
            printf("  Decoded message is not SIB1.\n\r");
        }

        printf("-------------------------------------------\n\r");
    }

    ASN_STRUCT_FREE(asn_DEF_BCCH_DL_SCH_Message, pdu);
}

void decode_and_print_sib1_full(uint8_t *sib1_payload, int payload_size) {
    printf("\r\n--> Starting SIB1 payload decoding...\n\r");

    BCCH_DL_SCH_Message_t *pdu = NULL;

    asn_dec_rval_t rval = uper_decode(
        0,
        &asn_DEF_BCCH_DL_SCH_Message,
        (void **)&pdu,
        sib1_payload,
        payload_size,
        0, 0);

    if (rval.code != RC_OK) {
        printf("--> DECODE FAILED! (Consumed %ld bits).\n\r", (long)rval.consumed);
        ASN_STRUCT_FREE(asn_DEF_BCCH_DL_SCH_Message, pdu);
    } else {
        printf("--> DECODE SUCCESSFUL!\n\r");
        printf("-------------------------------------------\n\r");

        asn_fprint(stdout, &asn_DEF_BCCH_DL_SCH_Message, pdu);

        printf("\n\r-------------------------------------------\n\r");
        ASN_STRUCT_FREE(asn_DEF_BCCH_DL_SCH_Message, pdu);
    }
}



void decode_and_print_sib1(uint8_t *sib1_payload, int payload_size, int mode_sel, NR_SIB1_Info *NR_SIB1_Params) {
    BCCH_DL_SCH_Message_t *pdu = NULL;
    asn_dec_rval_t rval = uper_decode(0, &asn_DEF_BCCH_DL_SCH_Message, (void **)&pdu, sib1_payload, payload_size, 0, 0);

    if (rval.code != RC_OK) {
        printf("--> DECODE FAILED! (Consumed %ld bits).\n\r", (long)rval.consumed);
    } else {
//        printf("\n\r--------------------------------------------------\n\r");
        if(mode_sel==1)
        {
//        	printf("--- Parsing SIB1 Information for 5G NR TDD ---\n\r");
        }
        else
        {
//        	printf("--- Parsing SIB1 Information for 5G NR FDD ---\n\r");
        }


        if (pdu && pdu->message.present == BCCH_DL_SCH_MessageType_PR_c1 &&
            pdu->message.choice.c1.present == BCCH_DL_SCH_MessageType__c1_PR_systemInformationBlockType1) {

            SIB1_t *sib1 = &pdu->message.choice.c1.choice.systemInformationBlockType1;

            char mcc0[4];
            char mnc0[4];

            uint32_t gnb_id;
            // --- 1. PLMN Info ---
//            printf("[PLMN Info]\n\r");
            if (sib1->cellAccessRelatedInfo.plmn_IdentityList.list.count > 0) {
            	for(int i=0 ; i < sib1->cellAccessRelatedInfo.plmn_IdentityList.list.count ; i++)
            	{
					 PLMN_IdentityInfo_t *plmn_info = sib1->cellAccessRelatedInfo.plmn_IdentityList.list.array[i];
					 if (plmn_info && plmn_info->plmn_IdentityList.list.count > 0)
					 {
						 for (int j = 0; j < plmn_info->plmn_IdentityList.list.count; j++ )
						 {
							 PLMN_Identity_t *plmn_id = plmn_info->plmn_IdentityList.list.array[j];
//							 printf ("    PLMN ID [%d][%d] : \n", i, j);
							 if (plmn_id->mcc) {
//								 printf("     MCC: ");
//								 print_mcc(plmn_id->mcc);
//								 printf("\n\r");
							 }
//							 printf("     MNC: ");
//							 print_mnc(&plmn_id->mnc);
//							 printf("\n\r");

							 if(i==0 && j==0)
							 {
								 NR_SIB1_Params->mcc[0] = '\0';
								 NR_SIB1_Params->mnc[0] = '\0';
								 if (plmn_id->mcc) {
									 for (int k = 0; k < plmn_id->mcc->list.count; k++) {
										 sprintf(mcc0, "%ld", *plmn_id->mcc->list.array[k]);
										 strcat(NR_SIB1_Params->mcc, mcc0);
									 }
								 }
								 for (int k = 0; k < plmn_id->mnc.list.count; k++) {
									 sprintf(mnc0, "%ld", *plmn_id->mnc.list.array[k]);
									 strcat(NR_SIB1_Params->mnc, mnc0);
								 }

							 }

						 }
					 }

					 uint64_t cell_identity_val = 0;
					 cell_identity_val = ((uint64_t)plmn_info->cellIdentity.buf[0] << 28) | ((uint64_t)plmn_info->cellIdentity.buf[1] << 20) |
										 ((uint64_t)plmn_info->cellIdentity.buf[2] << 12) | ((uint64_t)plmn_info->cellIdentity.buf[3] << 4)  |
										 ((uint64_t)plmn_info->cellIdentity.buf[4] >> 4);
					 const int gnb_id_length = 28;
					 const int cell_id_length = 36 - gnb_id_length;
					 gnb_id = (uint32_t)(cell_identity_val >> cell_id_length);
//					 printf("  gNB ID: %u (0x%X)\n\r", gnb_id, gnb_id);
            	}
            }

            if(mode_sel==1)
            {
				// --- 2. TDD Pattern Info ---
				printf("[TDD Pattern Info]\n\r");
				if (sib1->servingCellConfigCommon) {
					ServingCellConfigCommonSIB_t *scc = sib1->servingCellConfigCommon;

					if (scc->tdd_UL_DL_ConfigurationCommon) {
						TDD_UL_DL_ConfigCommon_t *tdd_config = scc->tdd_UL_DL_ConfigurationCommon;
						const long scs_khz_map[] = {15, 30, 60, 120, 240, 0, 0, 0};
						const float periodicity_map[] = {0.5, 0.625, 1.0, 1.25, 2.0, 2.5, 5.0, 10.0};
						const float periodicity_map_v1530[] = {3.0, 4.0};

						float total_periodicity_ms = 0.0;

						long indexScs = tdd_config->referenceSubcarrierSpacing;
						if (indexScs >= 0 && indexScs < 5) {
							printf("  Reference Subcarrier Spacing: %ld kHz\n\r", scs_khz_map[indexScs]);
						}

						// --- Process and Print Pattern 1 ---
						TDD_UL_DL_Pattern_t *pattern1 = &tdd_config->pattern1;
						printf("\n  -- TDD Pattern 1 --\n\r");
						float periodicity_ms_p1 = 0.0;
						if (pattern1->ext1 && pattern1->ext1->dl_UL_TransmissionPeriodicity_v1530) {
							long index_ext = *pattern1->ext1->dl_UL_TransmissionPeriodicity_v1530;
							if (index_ext >= 0 && index_ext < 2) {
								periodicity_ms_p1 = periodicity_map_v1530[index_ext];
							}
						} else {
							long index_std = pattern1->dl_UL_TransmissionPeriodicity;
							if (index_std >= 0 && index_std < 8) {
								periodicity_ms_p1 = periodicity_map[index_std];
							}
						}
						total_periodicity_ms += periodicity_ms_p1;
						int p1_period_x1000 = (int)(periodicity_ms_p1 * 1000);
						printf("  dl-UL-TransmissionPeriodicity: %d.%03d ms\n\r", p1_period_x1000 / 1000, p1_period_x1000 % 1000);
						printf("  nrofDownlinkSlots: %ld\n\r", pattern1->nrofDownlinkSlots);
						printf("  nrofDownlinkSymbols: %ld\n\r", pattern1->nrofDownlinkSymbols);
						printf("  nrofUplinkSlots: %ld\n\r", pattern1->nrofUplinkSlots);
						printf("  nrofUplinkSymbols: %ld\n\r", pattern1->nrofUplinkSymbols);

						// --- Process and Print Pattern 2 ---
						TDD_UL_DL_Pattern_t *pattern2 = tdd_config->pattern2; // This will be NULL if not present
						if (pattern2) {
							printf("\n  -- TDD Pattern 2 --\n\r");
							float periodicity_ms_p2 = 0.0;
							if (pattern2->ext1 && pattern2->ext1->dl_UL_TransmissionPeriodicity_v1530) {
								long index_ext = *pattern2->ext1->dl_UL_TransmissionPeriodicity_v1530;
								if (index_ext >= 0 && index_ext < 2) {
									periodicity_ms_p2 = periodicity_map_v1530[index_ext];
								}
							} else {
								long index_std = pattern2->dl_UL_TransmissionPeriodicity;
								if (index_std >= 0 && index_std < 8) {
									periodicity_ms_p2 = periodicity_map[index_std];
								}
							}
							total_periodicity_ms += periodicity_ms_p2;
							int p2_period_x1000 = (int)(periodicity_ms_p2 * 1000);
							printf("  dl-UL-TransmissionPeriodicity: %d.%03d ms\n\r", p2_period_x1000 / 1000, p2_period_x1000 % 1000);
							printf("  nrofDownlinkSlots: %ld\n\r", pattern2->nrofDownlinkSlots);
							printf("  nrofDownlinkSymbols: %ld\n\r", pattern2->nrofDownlinkSymbols);
							printf("  nrofUplinkSlots: %ld\n\r", pattern2->nrofUplinkSlots);
							printf("  nrofUplinkSymbols: %ld\n\r", pattern2->nrofUplinkSymbols);
						}

						// --- Overall Configuration and Combined Drawing ---
						printf("\n  -- Overall TDD Configuration --\n\r");
						int total_period_x1000 = (int)(total_periodicity_ms * 1000);
						printf("  Overall Periodicity (Sum): %d.%03d ms\n\r", total_period_x1000 / 1000, total_period_x1000 % 1000);

						// Pattern 1 details
						int n_dl_slots_p1 = pattern1->nrofDownlinkSlots;
						int n_ul_slots_p1 = pattern1->nrofUplinkSlots;
						int n_dl_symbols_p1 = pattern1->nrofDownlinkSymbols;
						int n_ul_symbols_p1 = pattern1->nrofUplinkSymbols;
						int n_flex_p1 = 14 - n_dl_symbols_p1 - n_ul_symbols_p1;
						int has_special_slot = (n_flex_p1 >= 0);

						// Pattern 2 details (default to 0 if not present)
						int n_dl_slots_p2 = pattern2 ? pattern2->nrofDownlinkSlots : 0;
						int n_ul_slots_p2 = pattern2 ? pattern2->nrofUplinkSlots : 0;

						int total_dl_slots = n_dl_slots_p1 + n_dl_slots_p2;
						int total_ul_slots = n_ul_slots_p1 + n_ul_slots_p2;

						printf("\n  Combined Pattern Structure: %dD - %dS - %dU\n", total_dl_slots, has_special_slot ? 1 : 0, total_ul_slots);

						int total_slots = total_dl_slots + (has_special_slot ? 1 : 0) + total_ul_slots;

						printf("  "); for (int k = 0; k < total_slots; k++) printf("+---"); printf("+\n  ");

						for (int k = 0; k < n_dl_slots_p1; k++) printf("| D ");
						if (has_special_slot) printf("| S ");
						for (int k = 0; k < n_ul_slots_p1; k++) printf("| U ");
						for (int k = 0; k < n_dl_slots_p2; k++) printf("| D ");
						for (int k = 0; k < n_ul_slots_p2; k++) printf("| U ");
						printf("|\n  ");

						for (int k = 0; k < total_slots; k++) printf("+---"); printf("+\n");

						if (has_special_slot) {
							printf("\n  Special Slot Details: %dD - %dF - %dU\n", n_dl_symbols_p1, n_flex_p1, n_ul_symbols_p1);
	//                        printf("  ");
							print_mixed_row(n_dl_symbols_p1, n_flex_p1, n_ul_symbols_p1);
						}

					}
					else
					{
						printf("  TDD-UL-DL-ConfigurationCommon not present (FDD cell).\n\r");
					}

				}
				else
				{
					printf("  ServingCellConfigCommon not present.\n\r");
				}
            }
            else
            {
            	//
            }

            //=========================================================================================================================
            // Define output parameter for 5G NR PLMN
            //=========================================================================================================================
            //  Define main struct
            ServingCellConfigCommonSIB_t *scc1 = sib1->servingCellConfigCommon;
            if(scc1)
            {
				DownlinkConfigCommonSIB_t *dcc1 = &scc1 ->downlinkConfigCommon;
				FrequencyInfoDL_SIB_t *fIdl = &dcc1 ->frequencyInfoDL;
				MultiFrequencyBandListNR_SIB_t *fbl = &fIdl ->frequencyBandList;
//				FrequencyInfoDL_SIB__scs_SpecificCarrierList *fIdl_scs = &fIdl->scs_SpecificCarrierList;
				//================================================================================================
				//  1. Calculate freqBandIndicator, main freqBandIndicator[0] --> To print and calculate NR-ARFCN
					int long finalNRfreqIndicator;
					int long freqBandIndicator[16];
					 int m;
					 int numofFreqIndicator;
					 numofFreqIndicator = fbl->list.count;
					 for( m=0;m<numofFreqIndicator;m++)
					 {
						 int freqBandIndicatorNR_check = (fbl->list.array[m] != NULL) ? 1 : 0;
						 if(freqBandIndicatorNR_check)
						 {
							 freqBandIndicator[m] = *(fbl->list.array[m]->freqBandIndicatorNR); // fixed add (*) read to data
//							 printf("FreqBanđInicator [#%d]: %ld\n",m,freqBandIndicator[m]);
						 }
					 }
					 finalNRfreqIndicator = freqBandIndicator[0];
				 // Task 1. Done
				 //===============================================================================================


				 //===============================================================================================
				 // 2. Define carrierBandwidth
				 //			 carrierBW = SCS_SpecificCarrier.carrierBandwidth;

					 //===============================================================================================
					 //3. Define offsetToCarrier
					 //			 offsetTocarrier = SCS_SpecificCarrier.offsetToCarrier;
					 //===============================================================================================


					 //===============================================================================================
					 //4. Define subcarrierSpacing
					 //			 scs= SCS_SpecificCarrier.subcarrierSpacing;
					 //===============================================================================================

					 int long finalNRcarrierBW = 0;
					 int long carrierBW[16];
					 int long finalNRoffsetToCarrier = 0;
					 int long offsetToCarrier[16];
					 int long finalNRscs;
					 int long scs[16];

					 int n;
					 int numofscs_Specificcarrier;
					 numofscs_Specificcarrier = fIdl ->scs_SpecificCarrierList.list.count;
//					 printf("numofscs_Specificcarrier: %d\n",numofscs_Specificcarrier);

					 int long offsetToPointA = 0;
					 offsetToPointA = fIdl->offsetToPointA;
//					 printf("ofsetToPointA: %d\n",offsetToPointA);

					 for( n=0;n<numofscs_Specificcarrier;n++)
					 {

						 carrierBW[n] = (fIdl ->scs_SpecificCarrierList.list.array[n]->carrierBandwidth); // fixed add (*) read to data
//					 	 printf("carrierBW [#%d]: %ld\n",n,carrierBW[n]);

					 	 offsetToCarrier[n] = (fIdl ->scs_SpecificCarrierList.list.array[n]->offsetToCarrier); // fixed add (*) read to data
//					 	 printf("offsetToCarrier [#%d]: %ld\n",n,offsetToCarrier[n]);

					 	 scs[n] = (fIdl ->scs_SpecificCarrierList.list.array[n]->subcarrierSpacing); // fixed add (*) read to data
//					 	 printf("SCS [#%d]: %ld\n",n,scs[n]);

					 }

					 finalNRcarrierBW = carrierBW[0];
					 finalNRoffsetToCarrier = offsetToCarrier[0];
					 finalNRscs = scs[0];
				 //===============================================================================================

					 NR_SIB1_Params->gnb_id = gnb_id;
					 NR_SIB1_Params->finalNRfreqIndicator = finalNRfreqIndicator;
					 NR_SIB1_Params->finalNRcarrierBW = finalNRcarrierBW;
					 NR_SIB1_Params->offsetToPointA = offsetToPointA;
					 NR_SIB1_Params->finalNRscs = finalNRscs;
					 NR_SIB1_Params->finalNRoffsetToCarrier = finalNRoffsetToCarrier;

//					 printf("carrierBW: %ld\n",NR_SIB1_Params->finalNRcarrierBW);
//					 printf("NRfreqIndicator: %ld\n",NR_SIB1_Params->finalNRfreqIndicator);
//					 printf("offsetToPointA: %ld\n",NR_SIB1_Params->offsetToPointA);
//					 printf("gn_id: %d\n",NR_SIB1_Params->gnb_id);
//					 printf("MCC: %s\n",NR_SIB1_Params->mcc);
//					 printf("MNC: %s\n",NR_SIB1_Params->mnc);

            }
            else
            {
				printf("  ServingCellConfigCommon not present.\n\r");
            }
            //========================================================================================================================
        }
        else
        {
            printf("  Decoded message is not SIB1.\n\r");
        }
//        printf("--------------------------------------------------\n\r");b
    }





    ASN_STRUCT_FREE(asn_DEF_BCCH_DL_SCH_Message, pdu);
}
