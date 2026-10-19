#ifndef __TOPOLOGY_H__
#define __TOPOLOGY_H__

#include "device.h"

extern mu_dev_info  mu_info;
extern sau_dev_info *p_sau_info;

void InitSauTopology(void);

/* Parse MU Topology ACK */
int ReadMuTopology(const unsigned char *buf, mu_dev_info *pmu);

/* Build children_ru[] */
void BuildChildren(ru_info *ru, int count);


/* Clear topology */
void TopologyReset(void);

/* Debug */
//void PrintTopology(void);

int MUTopoReq(char *buf, int source_id, int dest_id,unsigned cmd);

int UpdateMuTopology(const unsigned char *buf);

int UpdateDauTopology(const unsigned char *buf, int dauIndex);

void AddMuTree(char *buf, unsigned short *len, const mu_dev_info *p_mu);

void AddSauSlTree(char *buf, unsigned short *len, const sau_sl_dev_info *p_sau);

#endif
