

#include <stdio.h>
#include "xparameters.h"
#include "xil_exception.h"
#include "xdebug.h"
#include "xscugic.h"

#include "xsdps.h"
//#include "parameters.h"
#include "ff.h"

int load_data(const TCHAR* pathFileName, u32 Base_Addr);
int log_data(const TCHAR* pathFileName,  u32 Base_Addr, u32 FileSize);
