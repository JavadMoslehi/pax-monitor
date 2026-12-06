#ifndef _EVENTMANAGEMENT_H__
#define _EVENTMANAGEMENT_H__
//===============================================================================================================================================
#include "PrimitiveTypes.h"
#include "../Inc/PiccReader.h"
#include "../Inc/Kahroba.h"
#include "../Inc/Iso14443.h"
#include "../Inc/UI.h"
#include "../Inc/Debug.h"
#include "tms.h"
//===============================================================================================================================================
typedef struct {
	unsigned char model;
	unsigned char hasContactlessReader;
	unsigned char hasContactReader;
} Device;
Device thisDevice;
//===============================================================================================================================================
void beh_InitializeDevice(void);
void beh_UninitializeDevice(void);
void beh_InitializeClasses(void);
void keyPressed_detectKey(char);
void beh_ResetStatusBar(void); 
void beh_ResetIdle(void);
void beh_ResetMenu(void);
void beh_ShowMenu(bool Index) ;
void beh_showmenuCard() ;
void beh_FeedPaper(void);
int onSleepWifi(void);

//===============================================================================================================================================
void eventManagement_manageAllEvents(void);
int eventManagement_detectHasTimersBeenTimedout(char* outputString, char* inputString);
int eventManagement_detectTimeToSendingReverseTransaction(char* outputString, char* inputString);
int eventManagement_detectContactlessDevice(char* outputString, char* inputString);
int eventManagement_detectMagneticCardSwipping(char* outputString, char* inputString);
int eventManagement_detectPcPos(char* outputString, char* inputString);
int eventManagement_detectkeyPressed(char* outputString, char* inputString);
int eventManagement_detectTimeToGettingSharing(char* outputString, char* inputString);
int eventManagement_detectTimeToGetUpdatingConfigFromManagementCenter(char* outputString, char* inputString);


int eventManagement_detectIsItTimeToSleepMode(char* const outputString, const char* const inputString);

//===============================================================================================================================================
#endif


