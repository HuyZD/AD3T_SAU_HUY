#include "topology.h"
#include <string.h>


mu_dev_info  mu_info;
sau_dev_info sau_info;
static dev_info dau1_info;

void InitSauTopology(void)
{
    memset(&sau_info, 0, sizeof(sau_info));
    memset(&mu_info, 0, sizeof(mu_info));
    memset(&dau1_info, 0, sizeof(dau1_info));

    /* Current SAU */
    sau_info.sau.type = DEV_TYPE_SAU_M;
    sau_info.sau.device_id = 1;

    /* Chưa nhận topology */
    sau_info.p_mu = NULL;

    sau_info.p_dau1 = NULL;
    sau_info.p_dau2 = NULL;
    sau_info.p_dau3 = NULL;

    sau_info.p_sau_s1 = NULL;
    sau_info.p_sau_s2 = NULL;
    sau_info.p_sau_s3 = NULL;
    sau_info.p_sau_s4 = NULL;
}

int ReadDauTopology(const unsigned char *buf, dev_info *pdau)
{
    if(buf == NULL || pdau == NULL)
        return -1;

    pdau->type = (DEVICE_TYPE)buf[0];
    pdau->device_id = buf[1];

    return 0;
}

void BuildChildren(ru_dev_info *ru, int count)
{
    int i,j;

    for(i=0;i<count;i++)
    {
        ru[i].children_ru_number = count-i-1;

        for(j=i+1;j<count;j++)
        {
            ru[i].children_ru[j-i-1] = ru[j].ru;
        }
    }
}

int ReadMuTopology(const unsigned char *buf, mu_dev_info *pmu)
{
    int i, j;
    int len = 0;

    int branch;
    int dev_id;

    int idx_br1 = 0;
    int idx_br2 = 0;
    int idx_br3 = 0;
    int idx_br4 = 0;

    if(buf == NULL || pmu == NULL)
        return -1;

    memset(pmu, 0, sizeof(mu_dev_info));

    /* MU ID */
    pmu->mu.type = DEV_TYPE_MU;
    pmu->mu.device_id = buf[len++];

    /* Number of RU */
    int ru_num = buf[len++];

    /* Parse RU list */
    for(i = 0; i < ru_num; i++)
    {
        dev_id = buf[len++];
        branch = buf[len++];

        switch(branch)
        {
        case 1:

        	if(idx_br1 >= RU_NUM_MAX)
        	  break;

            pmu->ru_br1[idx_br1].ru.info.type = DEV_TYPE_RU;
            pmu->ru_br1[idx_br1].ru.info.device_id = dev_id;
            pmu->ru_br1[idx_br1].ru.branch_id = 1;

            idx_br1++;

            break;

        case 2:

        	if(idx_br2 >= RU_NUM_MAX)
        	  break;

            pmu->ru_br2[idx_br2].ru.info.type = DEV_TYPE_RU;
            pmu->ru_br2[idx_br2].ru.info.device_id = dev_id;
            pmu->ru_br2[idx_br2].ru.branch_id = 2;

            idx_br2++;

            break;

        case 3:

        	if(idx_br3 >= RU_NUM_MAX)
        	  break;

            pmu->ru_br3[idx_br3].ru.info.type = DEV_TYPE_RU;
            pmu->ru_br3[idx_br3].ru.info.device_id = dev_id;
            pmu->ru_br3[idx_br3].ru.branch_id = 3;

            idx_br3++;

            break;

        case 4:

        	if(idx_br4 >= RU_NUM_MAX)
        	  break;

            pmu->ru_br4[idx_br4].ru.info.type = DEV_TYPE_RU;
            pmu->ru_br4[idx_br4].ru.info.device_id = dev_id;
            pmu->ru_br4[idx_br4].ru.branch_id = 4;

            idx_br4++;

            break;

        default:
            break;
        }
    }

    /* Save number of RU in each branch */
    pmu->br1_ru_number = idx_br1;
    pmu->br2_ru_number = idx_br2;
    pmu->br3_ru_number = idx_br3;
    pmu->br4_ru_number = idx_br4;

    /**************************************************
     * Build children_ru[]
     **************************************************/

    BuildChildren(pmu->ru_br1, idx_br1);

    BuildChildren(pmu->ru_br2, idx_br2);

    BuildChildren(pmu->ru_br3, idx_br3);

    BuildChildren(pmu->ru_br4, idx_br4);

    return 0;
}

void TopologyReset(void)
{
    memset(&mu_info, 0, sizeof(mu_info));
    memset(&dau1_info, 0, sizeof(dau1_info));

    sau_info.p_mu = NULL;
    sau_info.p_dau1 = NULL;
    sau_info.p_dau2 = NULL;
    sau_info.p_dau3 = NULL;

    sau_info.p_sau_s1 = NULL;
    sau_info.p_sau_s2 = NULL;
    sau_info.p_sau_s3 = NULL;
    sau_info.p_sau_s4 = NULL;
}

int UpdateMuTopology(const unsigned char *buf)
{
    if(ReadMuTopology(buf, &mu_info) < 0)
        return -1;

    sau_info.p_mu = &mu_info;

    return 0;
}

int UpdateDauTopology(const unsigned char *buf)
{
    if(ReadDauTopology(buf, &dau1_info) < 0)
        return -1;

    sau_info.p_dau1 = &dau1_info;

    return 0;
}

void PrintTopology(void)
{
    int i, j;

    printf("\r\n");
    printf("========================================\r\n");
    printf("            SAU TOPOLOGY                \r\n");
    printf("========================================\r\n");

    /* ================= SAU ================= */

    printf("[SAU]\r\n");
    printf("  ID   : %d\r\n", sau_info.sau.device_id);
    printf("  Type : %d\r\n", sau_info.sau.type);

    printf("----------------------------------------\r\n");

    /* ================= DAU ================= */

    printf("[DAU]\r\n");

    /* DAU1 */
    if(sau_info.p_dau1 != NULL)
    {
        printf("  DAU1 : ID=%d | Type=%d\r\n",
               sau_info.p_dau1->device_id,
               sau_info.p_dau1->type);
    }
    else
    {
        printf("  DAU1 : NONE\r\n");
    }

    /* DAU2 */
    if(sau_info.p_dau2 != NULL)
    {
        printf("  DAU2 : ID=%d | Type=%d\r\n",
               sau_info.p_dau2->device_id,
               sau_info.p_dau2->type);
    }
    else
    {
        printf("  DAU2 : NONE\r\n");
    }

    /* DAU3 */
    if(sau_info.p_dau3 != NULL)
    {
        printf("  DAU3 : ID=%d | Type=%d\r\n",
               sau_info.p_dau3->device_id,
               sau_info.p_dau3->type);
    }
    else
    {
        printf("  DAU3 : NONE\r\n");
    }

    printf("----------------------------------------\r\n");

    /* ================= MU ================= */

    printf("[MU]\r\n");

    if(sau_info.p_mu == NULL)
    {
        printf("  MU : NONE\r\n");
    }
    else
    {
        printf("  MU : ID=%d | Type=%d\r\n",
               sau_info.p_mu->mu.device_id,
               sau_info.p_mu->mu.type);

        /* ---------- Branch 1 ---------- */

        printf("  Branch 1 : %d RU\r\n",
               sau_info.p_mu->br1_ru_number);

        for(i = 0; i < sau_info.p_mu->br1_ru_number; i++)
        {
            ru_dev_info *ru = &sau_info.p_mu->ru_br1[i];

            printf("    RU%d : ID=%d | Children=%d",
                   i + 1,
                   ru->ru.info.device_id,
                   ru->children_ru_number);

            if(ru->children_ru_number > 0)
            {
                printf(" | Children: ");

                for(j = 0; j < ru->children_ru_number; j++)
                {
                    printf("%d ",
                           ru->children_ru[j].info.device_id);
                }
            }

            printf("\r\n");
        }

        /* ---------- Branch 2 ---------- */

        printf("  Branch 2 : %d RU\r\n",
               sau_info.p_mu->br2_ru_number);

        for(i = 0; i < sau_info.p_mu->br2_ru_number; i++)
        {
            ru_dev_info *ru = &sau_info.p_mu->ru_br2[i];

            printf("    RU%d : ID=%d | Children=%d",
                   i + 1,
                   ru->ru.info.device_id,
                   ru->children_ru_number);

            if(ru->children_ru_number > 0)
            {
                printf(" | Children: ");

                for(j = 0; j < ru->children_ru_number; j++)
                {
                    printf("%d ",
                           ru->children_ru[j].info.device_id);
                }
            }

            printf("\r\n");
        }

        /* ---------- Branch 3 ---------- */

        printf("  Branch 3 : %d RU\r\n",
               sau_info.p_mu->br3_ru_number);

        for(i = 0; i < sau_info.p_mu->br3_ru_number; i++)
        {
            ru_dev_info *ru = &sau_info.p_mu->ru_br3[i];

            printf("    RU%d : ID=%d | Children=%d",
                   i + 1,
                   ru->ru.info.device_id,
                   ru->children_ru_number);

            if(ru->children_ru_number > 0)
            {
                printf(" | Children: ");

                for(j = 0; j < ru->children_ru_number; j++)
                {
                    printf("%d ",
                           ru->children_ru[j].info.device_id);
                }
            }

            printf("\r\n");
        }

        /* ---------- Branch 4 ---------- */

        printf("  Branch 4 : %d RU\r\n",
               sau_info.p_mu->br4_ru_number);

        for(i = 0; i < sau_info.p_mu->br4_ru_number; i++)
        {
            ru_dev_info *ru = &sau_info.p_mu->ru_br4[i];

            printf("    RU%d : ID=%d | Children=%d",
                   i + 1,
                   ru->ru.info.device_id,
                   ru->children_ru_number);

            if(ru->children_ru_number > 0)
            {
                printf(" | Children: ");

                for(j = 0; j < ru->children_ru_number; j++)
                {
                    printf("%d ",
                           ru->children_ru[j].info.device_id);
                }
            }

            printf("\r\n");
        }
    }

    printf("========================================\r\n");
    printf("          END SAU TOPOLOGY              \r\n");
    printf("========================================\r\n");
    printf("\r\n");
}



void AddMuTree(char *buf, unsigned short *len,
                      const sau_dev_info *sau)
{
    int i;

    /* MU */
    if (sau != NULL && sau->p_mu != NULL)
        buf[(*len)++] = 0x01;
    else
        buf[(*len)++] = 0x00;

    /* RU11 -> RU14 */
    for (i = 0; i < RU_NUM_MAX; i++)
    {
        if (sau != NULL &&
            sau->p_mu != NULL &&
            i < sau->p_mu->br1_ru_number)
            buf[(*len)++] = 0x01;
        else
            buf[(*len)++] = 0x00;
    }

    /* RU21 -> RU24 */
    for (i = 0; i < RU_NUM_MAX; i++)
    {
        if (sau != NULL &&
            sau->p_mu != NULL &&
            i < sau->p_mu->br2_ru_number)
            buf[(*len)++] = 0x01;
        else
            buf[(*len)++] = 0x00;
    }

    /* RU31 -> RU34 */
    for (i = 0; i < RU_NUM_MAX; i++)
    {
        if (sau != NULL &&
            sau->p_mu != NULL &&
            i < sau->p_mu->br3_ru_number)
            buf[(*len)++] = 0x01;
        else
            buf[(*len)++] = 0x00;
    }

    /* RU41 -> RU44 */
    for (i = 0; i < RU_NUM_MAX; i++)
    {
        if (sau != NULL &&
            sau->p_mu != NULL &&
            i < sau->p_mu->br4_ru_number)
            buf[(*len)++] = 0x01;
        else
            buf[(*len)++] = 0x00;
    }
}
