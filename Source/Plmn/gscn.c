
#include <string.h>
#include <stdio.h>
#include "gscn.h"



// parameter for 4G LTE
#define LTE_NUMBAND 4
const char *lteband[LTE_NUMBAND]     = {"B2100","B1900","B800","B700"};
const unsigned F_LOW[LTE_NUMBAND]    = {2110000,1930000,869000,729000};
const unsigned LTE_STEP[LTE_NUMBAND] = {100,100,100,100};
const unsigned LTE_SCAN[LTE_NUMBAND] = {899,649,249,269};

// parameter for 5G NR
#define NUMBAND 19
const char *band[NUMBAND] = {"n1","n3","n8","n34","n38","n39","n40","n41","n50","n66","n25","n5","n12","n13","n48","n46","n77","n78","n79"};
const unsigned N[NUMBAND] = {1759,1505,772,1679,2146,1571,1921,2084,1197,1759,1609,724,608,622,385,1494,212,212,981};
const unsigned Step[NUMBAND] = {1,1,1,1,1,1,1,3,1,1,1,1,1,1,1,1,1,1,16};
const unsigned Scan[NUMBAND] = {149,185,83,14,101,77,227,154,191,224,161,60,41,23,98,537,618,340,25};
const int M[3] = {3,1,5};

int cal_ssref(char *tband,unsigned *ssref,unsigned *CenterFreqTemp, unsigned *nGSCN){

	int i,iband = -1;
	int m,n,k=0;

	for(i = 0;i < NUMBAND;i++)
	{
		if(0 == strcmp(tband, band[i]))
		{
			iband = i;
			break;
		}
	}

	if(iband < 0)
	{
		printf("Band %s is not available!",tband);
		return iband;
	}

	if(iband < 14) //  Freq  < 3000Mhz
	{
		for(n = 0;n <= Scan[iband];n++)
		{
			for(m = 0;m < 3;m=m+Step[iband])
			{
				nGSCN[k] = 3*(N[iband] + n) + (M[m] - 3) / 2;
				ssref[k] = 1200 * (N[iband] + n) + 50 * M[m];
				CenterFreqTemp[k] =  1200 * (N[iband] + n);
//				printf("N %d ,ssref %u, gscn %u\n",N[iband] + n,ssref[k],nGSCN[k]);
				k++;
			}
		}
	}
	else
	{
		for(n = 0;n <= Scan[iband];n++)
		{
			nGSCN[k] = (N[iband]+ n) + 7499;
			ssref[k] = (3000000  + 1440 * (N[iband]+ n));
			CenterFreqTemp[k] =  (3000000  + 1440 * (N[iband]+ n)) - (3000000  + 1440 * (N[iband]+ n)) % 100;
			k++;
		}
	}

	return k;
}

int lte_cal_ref(char *tband,unsigned *lteref)
{
	int i,iband = -1;
	int n,k = 0;
	for(i = 0;i < LTE_NUMBAND;i++)
	{
		if(0 == strcmp(tband, lteband[i]))
		{
			iband = i;
			break;
		}
	}
	if(iband < 0)
	{
		printf("Band %s is not available!",tband);
		return iband;
	}

	for(n = 0;n <= LTE_SCAN[iband];n++)
	{
		lteref[k] = F_LOW[iband] + 100*n;
		k++;
	}
	return k;
}










