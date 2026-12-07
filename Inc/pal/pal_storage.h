#ifndef _FILE_MANAGEMENT_H
#define _FILE_MANAGEMENT_H

#include <posapi.h>
#include "app/primitive_types.h"
#include "app/transaction_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_FILE_LENGTH (16)

typedef enum {
    DIRECTION_OF_MOVE_IN_FILE_BACKWARD = -1,
    DIRECTION_OF_MOVE_IN_FILE_STOP     = 0,
    DIRECTION_OF_MOVE_IN_FILE_FORWARD  = +1
} DirectionOfMoveInFile;

typedef enum {
    FILE_SEEK_FROM_START = 0,
    FILE_SEEK_FROM_CURRENT,
    FILE_SEEK_FROM_END
} FileSeek;

typedef FILE_INFO FileInformation;

typedef struct {
    int  fileHandle;
    char fileName[MAX_FILE_LENGTH];
} FileManagement;

/* ==========================================================================
 * Generic Storage / File Interface (vtable pattern)
 * ========================================================================== */
typedef struct storage_ops_s {
    FileManagement *(*create)(const char *file_name);
    FileManagement *(*open)(const char *file_name);
    void            (*close)(FileManagement *handle);
    void            (*remove)(const char *file_name);
    bool            (*exists)(const char *file_name);
    int32_t         (*read)(FileManagement *handle, void *buf, int32_t len);
    int32_t         (*write)(FileManagement *handle, const void *buf, int32_t len);
    bool            (*seek)(FileManagement *handle, int32_t offset, FileSeek origin);
    int32_t         (*size_of)(const char *file_name);
    int32_t         (*rename)(const char *old_name, const char *new_name);
} storage_ops_t;

const storage_ops_t *storage_ops_get(void);

FileManagement *fileManagement_createFile(char *szFileName);
FileManagement *fileManagement_openFile(char *fileName);
void            fileManagement_closeFile(FileManagement *thisFileManagement);
long            fileManagement_getOffset(DirectionOfMoveInFile directionOfMoveInFile, long numberOfBytes);
void            fileManagement_deleteFile(FileManagement *thisFileManagement);
void            fileManagement_deleteFileByName(char *szFileName);
int             fileManagement_readFromFile(FileManagement *thisFileManagement, void *buffer, int nLength);
int             fileManagement_writeInFile(FileManagement *thisFileManagement, void *buffer, int nLength);
long            fileManagement_getFileSizeOnBytesByName(char *szFileName);
long            fileManagement_getFileSizeOnBytes(FileManagement *thisFileManagement);
int             fileManagement_seekInFile(FileManagement *thisFileManagement, int offset, FileSeek fromWhere);
int             file_GetFileSize(FileManagement *thisFileManagement);
int             fileManagement_getFileSizeByName(char *szFileName);
unsigned long   fileManagement_getFileSize(char *i_lpszFileName);
void           *fileManagement_allocateMemory(unsigned long i_dwMemorySize);
void            fileManagement_freeMemory(void *i_pvAllocatedMemory);
int             fileManagement_mulCreateFileName(char *i_lpszFileName);
int             fileManagement_renameFileIndex(char *i_lpszOldFileName, char *i_lpszNewFileName);
int             fileManagement_renameFile(char *i_lpszOldFileName, char *i_lpszNewFileName);
bool            fileManagement_isExistFile(char *fileName);
bool            fileManagement_saveTransactionObjectWithoutPassword(FileManagement *fileManagement, Transaction *inputTransaction);

#ifdef __cplusplus
}
#endif

#endif /* _FILE_MANAGEMENT_H */
