#ifndef _VERSION_H
#define _VERSION_H
//==================================================================================================================
//#define RELEASE
//==================================================================================================================
#ifdef RELEASE
#define VERSION_TYPE	"R"
#else 
#define VERSION_TYPE	"D"
#endif
//==================================================================================================================
//#define _PARMISS
//==================================================================================================================
#define VERSION_FUEL								"Pt25"//Fuel
#define VERSION_PCP_POS								"001P"//PCPOS
//==================================================================================================================
#define VERSION_APN									"2.4"//APN
#define VERSION_SEPARATOR_1							"."
#define VERSION_GENERAL								"P001"//About and Print and some transaction for switch
#define VERSION_SEPARATOR_2							"."
#define VERSION_SUB									"013"
#define VERSION_SEPARATOR_3							"."
//==================================================================================================================
#define VERSION_DETTAIL								VERSION_APN VERSION_SEPARATOR_1 VERSION_GENERAL VERSION_SEPARATOR_2 VERSION_SUB VERSION_SEPARATOR_3 VERSION_TYPE
//==================================================================================================================










#define E_FARDA
#define _TEST_NEW_OS



//#define _CFG_TST
//#define _DEBUG_PRINT_TRANS
//#define _DEBUG_ME

//#define _DEBUG_ON_RS232


#endif
