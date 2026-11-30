#include "topology.h"
#include <string.h>
#include "repeater.h"

mu_dev_info  mu_info;
sau_dev_info *p_sau_info = NULL;
static dev_info dau_info;

// extern struct repeater_struct *getRptDev(void);

void InitSauTopology(void)
{
    // struct repeater_struct	*prpt;
	// prpt = getRptDev();  

    // p_sau_info = &prpt->sau_info;
    memset(p_sau_info, 0, sizeof(sau_dev_info));
    memset(&mu_info, 0, sizeof(mu_info));
    memset(&dau_info, 0, sizeof(dau_info));

    /* Current SAU */
    p_sau_info->sau.type = DEV_TYPE_SAU;
    p_sau_info->sau.device_id = 1;
}

int ReadDauTopology(const unsigned char *buf, dev_info *pdau)
{
    if(buf == NULL || pdau == NULL)
        return -1;

    pdau->type = (DEVICE_TYPE)buf[0];
    pdau->device_id = buf[1];

    return 0;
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

        switch (branch)
        {
        case 1:
        	if(idx_br1 >= RU_NUM_MAX)
        	  break;

            pmu->ru_br1[idx_br1].type = DEV_TYPE_RU;
            pmu->ru_br1[idx_br1].device_id = dev_id;
            idx_br1++;

            break;

        case 2:
        	if(idx_br2 >= RU_NUM_MAX)
        	  break;

            pmu->ru_br2[idx_br2].type = DEV_TYPE_RU;
            pmu->ru_br2[idx_br2].device_id = dev_id;
            idx_br2++;

            break;

        case 3:
        	if(idx_br3 >= RU_NUM_MAX)
        	  break;

            pmu->ru_br3[idx_br3].type = DEV_TYPE_RU;
            pmu->ru_br3[idx_br3].device_id = dev_id;
            idx_br3++;

            break;

        case 4:
        	if(idx_br4 >= RU_NUM_MAX)
        	  break;

            pmu->ru_br4[idx_br4].type = DEV_TYPE_RU;
            pmu->ru_br4[idx_br4].device_id = dev_id; 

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

    return 0;
}

void TopologyReset(void)
{
    memset(&mu_info, 0, sizeof(mu_info));
    memset(&dau_info, 0, sizeof(dau_info));
    memset(p_sau_info, 0, sizeof(sau_dev_info));
}

int UpdateMuTopology(const unsigned char *buf)
{
    if(ReadMuTopology(buf, &mu_info) < 0)
        return -1;

    memcpy(&p_sau_info->mu, &mu_info, sizeof(mu_info));

    return 0;
}

int UpdateDauTopology(const unsigned char *buf, int source_id)
{
    if(ReadDauTopology(buf, &dau_info) < 0)
        return -1;

    if (source_id == DAU1)
    {
        memcpy(&p_sau_info->dau[0], &dau_info, sizeof(dau_info));
    }
    else if (source_id == DAU2)
    {
        memcpy(&p_sau_info->dau[1], &dau_info, sizeof(dau_info));
    }
    else if (source_id == DAU3)
    {
        memcpy(&p_sau_info->dau[2], &dau_info, sizeof(dau_info));
    }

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
    printf("  ID   : %d\r\n", p_sau_info->sau.device_id);
    printf("  Type : %d\r\n", p_sau_info->sau.type);

    printf("----------------------------------------\r\n");

    /* ================= DAU ================= */

    printf("[DAU]\r\n");

    for (int i = 0; i < DAU_NUM_MAX; i++)
    {
        /* DAU1 */
        if(p_sau_info->dau[i].active)
        {
            printf("  DAU%d : ID=%d | Type=%d\r\n",
                i + 1,
                p_sau_info->dau[i].device_id,
                p_sau_info->dau[i].type);
        }
        else
        {
            printf("  DAU%d : NONE\r\n", i + 1);
        }
    }
    printf("----------------------------------------\r\n");

    /* ================= MU ================= */

    printf("[MU]\r\n");

    if (!p_sau_info->mu.mu.active)
    {
        printf("  MU : NONE\r\n");
    }
    else
    {
        printf("  MU : ID=%d | Type=%d\r\n",
               p_sau_info->mu.mu.device_id,
               p_sau_info->mu.mu.type);

        /* ---------- Branch 1 ---------- */

        printf("  Branch 1 : %d RU\r\n",
               p_sau_info->mu.br1_ru_number);

        for(i = 0; i < p_sau_info->mu.br1_ru_number; i++)
        {
            dev_info *ru = &p_sau_info->mu.ru_br1[i];

            printf("    RU%d : ID=%d \r\n",
                   i + 1,
                   ru->device_id);

        }

        /* ---------- Branch 2 ---------- */

        printf("  Branch 2 : %d RU\r\n",
               p_sau_info->mu.br2_ru_number);

         for(i = 0; i < p_sau_info->mu.br2_ru_number; i++)
        {
            dev_info *ru = &p_sau_info->mu.ru_br2[i];

            printf("    RU%d : ID=%d \r\n",
                   i + 1,
                   ru->device_id);

        }

        /* ---------- Branch 3 ---------- */            

        printf("  Branch 3 : %d RU\r\n",
               p_sau_info->mu.br3_ru_number);

         for(i = 0; i < p_sau_info->mu.br3_ru_number; i++)
        {
            dev_info *ru = &p_sau_info->mu.ru_br3[i];

            printf("    RU%d : ID=%d \r\n",
                   i + 1,
                   ru->device_id);

        }

        /* ---------- Branch 4 ---------- */

        printf("  Branch 4 : %d RU\r\n",
               p_sau_info->mu.br4_ru_number);

         for(i = 0; i < p_sau_info->mu.br4_ru_number; i++)
        {
            dev_info *ru = &p_sau_info->mu.ru_br4[i];

            printf("    RU%d : ID=%d \r\n",
                   i + 1,
                   ru->device_id);
        }
    }

    printf("========================================\r\n");
    printf("          END SAU TOPOLOGY              \r\n");
    printf("========================================\r\n");
    printf("\r\n");
}



// void AddMuTree(char *buf, unsigned short *len,
//                       const sau_dev_info *sau)
// {
//     int i;

//     /* MU */
//     if (sau != NULL && sau->p_mu != NULL)
//         buf[(*len)++] = 0x01;
//     else
//         buf[(*len)++] = 0x00;

//     /* RU11 -> RU14 */
//     for (i = 0; i < RU_NUM_MAX; i++)
//     {
//         if (sau != NULL &&
//             sau->p_mu != NULL &&
//             i < sau->p_mu->br1_ru_number)
//             buf[(*len)++] = 0x01;
//         else
//             buf[(*len)++] = 0x00;
//     }

//     /* RU21 -> RU24 */
//     for (i = 0; i < RU_NUM_MAX; i++)
//     {
//         if (sau != NULL &&
//             sau->p_mu != NULL &&
//             i < sau->p_mu->br2_ru_number)
//             buf[(*len)++] = 0x01;
//         else
//             buf[(*len)++] = 0x00;
//     }

//     /* RU31 -> RU34 */
//     for (i = 0; i < RU_NUM_MAX; i++)
//     {
//         if (sau != NULL &&
//             sau->p_mu != NULL &&
//             i < sau->p_mu->br3_ru_number)
//             buf[(*len)++] = 0x01;
//         else
//             buf[(*len)++] = 0x00;
//     }

//     /* RU41 -> RU44 */
//     for (i = 0; i < RU_NUM_MAX; i++)
//     {
//         if (sau != NULL &&
//             sau->p_mu != NULL &&
//             i < sau->p_mu->br4_ru_number)
//             buf[(*len)++] = 0x01;
//         else
//             buf[(*len)++] = 0x00;
//     }
// }


void AddSauSlTree(char *buf, unsigned short *len, const sau_sl_dev_info *p_sau)
{
    if (p_sau->sau.active)
    {
        buf[(*len)++] = 0x01;
    }
    else
    {
        buf[(*len)++] = 0x00;
    }

    AddMuTree(buf, len, &p_sau->mu);
}

void AddMuTree(char *buf, unsigned short *len, const mu_dev_info *p_mu)
{
    int i;

    /* MU */
    if (p_mu->mu.active)
    {
        buf[(*len)++] = 0x01;
    }
    else
    {
        buf[(*len)++] = 0x00;
    }

    /* RU11 -> RU14 */
    for (i = 0; i < RU_NUM_MAX; i++)
    {
        if (p_mu->ru_br1[i].active)
        {
            buf[(*len)++] = 0x01;
        }
        else
        {
            buf[(*len)++] = 0x00;
        }
    }

    /* RU21 -> RU24 */
    for (i = 0; i < RU_NUM_MAX; i++)
    {
        if (p_mu->ru_br2[i].active)
        {
            buf[(*len)++] = 0x01;
        }
        else
        {
            buf[(*len)++] = 0x00;
        }
    }

    /* RU31 -> RU34 */
    for (i = 0; i < RU_NUM_MAX; i++)
    {
        if (p_mu->ru_br3[i].active)
        {
            buf[(*len)++] = 0x01;
        }
        else
        {
            buf[(*len)++] = 0x00;
        }
    }

    /* RU41 -> RU44 */
    for (i = 0; i < RU_NUM_MAX; i++)
    {
        if (p_mu->ru_br4[i].active)
        {
            buf[(*len)++] = 0x01;
        }
        else
        {
            buf[(*len)++] = 0x00;
        }
    }
}
