
#include "../Inc/Common.h"
#include "../Inc/Serial.h"

#define PACKAGE_TYPE_FORMAT_DATA		(1)
#define PACKAGE_TYPE_DATETIME_DATA		(2)

void baseinfo_WaitForInformation(void) {
    char buffer;
    ser_OpenPort();
    ser_Config();
    ser_ClearReadBuffer();
    ui_ShowWaitforInformation();
    while (true) {
        if (kb_CancelPressed()) {
            break;
        }
        if (ser_ReadCharWait(&buffer, 1 SECONDS)) {
            if (buffer == STX) {
                char type;
                int length;
                char szTemp[1024] = {0};
                if (baseinfo_ReadInformation(&type, szTemp, &length)) {
                    if (baseinfo_ProcessInformation(type, szTemp, length)) {
                        baseinfo_WriteAck();
                        ui_ProcessInformationWasSuccessfull();
                        
                        file_DeleteFileByName(terminalConfig_getMainAllTransactionsFileName());
                        //file_DeleteFileByName(SECONDARY_PRINT_FILENAME);
                        //file_DeleteFileByName(LASTTRANSACTION_FILENAME);
                        
                    }
                    else {
                        baseinfo_WriteNak();
                        ui_ProcessInformationWasNotSuccessfull();
                    }
                    ui_ShowWaitforInformation();
                    ser_ClearReadBuffer();
                }
            }
        }
    }
    ser_ClosePort();
}

bool baseinfo_ReadInformation(char* type, char* bData, int* length) {
    char szTemp[5] = {0};
    char crc, etx;
    if (ser_ReadCharWait(type, 5 SECONDS)) {
        if (ser_ReadBuffer(szTemp, 4, 5 SECONDS)) {
            *length = atol(szTemp);
            if (ser_ReadBuffer(bData, *length, 5 SECONDS)) {
                if (ser_ReadCharWait(&crc, 5 SECONDS)) {
                    if (pv_CalculateCRC(bData, *length) == crc) {
                        if (ser_ReadCharWait(&etx, 5 SECONDS)) {
                            if (etx == ETX) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool baseinfo_ProcessInformation(int type, char* bData, int length) {
    switch (type) {
        
        case PACKAGE_TYPE_FORMAT_DATA:
            if (length == sizeof(TerminalConfig)) {
                memcpy(&terminalConfig, bData, length);
                return merchant_SaveInfo();
            }
            else {
                return false;
            }
        case PACKAGE_TYPE_DATETIME_DATA:
            if (length == sizeof(DateTime)) {
                DateTime dtTime;
                memcpy(&dtTime, bData, length);
                rtc_SetCurrentDateTime(&dtTime);
                return true;
            }
            else {
                return false;
            }
        default:
            return false;
    }
}

void baseinfo_WriteAck(void) {
    char sz[] = {ACK, NULL};
    ser_Write(sz);
}
void baseinfo_WriteNak(void) {
    char sz[] = {NAK, NULL};
    ser_Write(sz);
}

char pv_CalculateCRC(char* bData, int length) {
    int i;
    char c = 0;
    for (i = 0; i < length ; i++) {
        c ^= bData[i];
    }
    return c;
}
