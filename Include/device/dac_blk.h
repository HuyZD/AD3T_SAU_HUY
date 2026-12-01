#define INCLUDE_DAC3484        	1

struct dac_struct {
    char    			*dac_name;
    int    				dac_id;
    void     			(*init_dac)();
    int     			(*reset_dac)();
    void     			(*showRegInfo)();
    void     			(*showAdcInfo)();
    int     			(*txDac)();
    void 				*dac_type;
};

#if INCLUDE_DAC3484
//extern void init_dac3484(struct dac_struct *pdac);
extern int init_dac3484(struct dac_struct *pdac);
#endif
