#include <stdio.h>
#include <string.h>
#include "mno_db.h"

static const char *MNO_VERIZON_USA_LIST[] = {
	 "310010", "310012", "310013", "310350", "310590", "310591", "310592", "310593",
	 "310594", "310595", "310596", "310597", "310598", "310599", "310820", "310890",
	 "310891", "310892", "310893", "310894", "310895", "310896", "310897", "310898",
	 "310899", "310910", "311110", "311270", "311271", "311272", "311273", "311274",
	 "311275", "311276", "311277", "311278", "311279", "311280", "311281", "311282",
	 "311283", "311284", "311285", "311286", "311287", "311288", "311289", "311390",
	 "311440", "311480", "311481", "311482", "311483", "311484", "311485", "311486",
	 "311487", "311488", "311489", "311590", "311800", "311810", "312770"
};
static const char *MNO_ATT_USA_LIST[] = {
    "310016", "310070", "310080", "310090", "310150", "310170", "310280", "310380",
    "310410", "310670", "310680", "310950", "311070", "311090", "311180", "311190",
    "312090", "312670", "312680", "313030", "313100", "313110", "313120", "313130",
    "313140", "313210", "314260", "314270", "314390"
};


static const char *MNO_TMOBILE_USA_LIST[] = {
    "310120", "310160", "310200", "310210", "310220", "310230", "310240", "310250",
    "310260", "310270", "310310", "310490", "310530", "310660", "310770", "310800",
    "310830", "311260", "311490", "311870", "311880", "311882", "311940", "312190",
    "312250", "312530"
};

typedef struct {
	const char *name;
	const char **list;
	int count;
} MNO_Database_t;

static const MNO_Database_t MNO_DB[] = {
		{"Verizon", MNO_VERIZON_USA_LIST, sizeof(MNO_VERIZON_USA_LIST)/sizeof(MNO_VERIZON_USA_LIST[0]) },
		{"AT&T",    MNO_ATT_USA_LIST, sizeof(MNO_ATT_USA_LIST)/sizeof(MNO_ATT_USA_LIST[0]) },
		{"T-Mobile",MNO_TMOBILE_USA_LIST, sizeof(MNO_TMOBILE_USA_LIST)/sizeof(MNO_TMOBILE_USA_LIST[0]) },
};

#define TOTAL_MNO_SUPPORTED (sizeof(MNO_DB) / sizeof(MNO_DB[0]))

const char* lookup_mno_name(const char *mcc, const char *mnc)
{
	if (mcc == NULL || mnc == NULL || strlen(mcc) == 0 || strlen(mnc) == 0) {
		return "Unknown";
	}
	char full_plmn[16];
	snprintf(full_plmn, sizeof(full_plmn), "%s%s", mcc, mnc);

	for (int m = 0; m < TOTAL_MNO_SUPPORTED; m++ ) {
		for (int i = 0; i < MNO_DB[m].count; i++) {
			if(strcmp(full_plmn, MNO_DB[m].list[i]) == 0){
				return MNO_DB[m].name;
			}
		}
	}
	return "Unknown";
	}






