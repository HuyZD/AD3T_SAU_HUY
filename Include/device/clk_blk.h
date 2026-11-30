#define INCLUDE_LMK04906	1

struct clk_struct {
    char    			*clk_name;
    int    				clk_id;
    void     			(*init_clk)();
    void     			(*showRegInfo)();
    int     			(*spiWriteClkDev)();
    int     			(*spiReadClkDev)();
    void 				*clk_type;
};

#if INCLUDE_LMK04906
extern void init_lmk0490x(struct clk_struct *pclk);
#endif
