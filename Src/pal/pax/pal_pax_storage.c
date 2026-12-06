#include "pal/pax/sdk/FileManagement.h"
#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/pax/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/pax/sdk/FileManagement.h"
#include "hps/hps_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/pax/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/pax/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pax/pal_pax_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "hps/hps_mempool.h"

HPS_MEMPOOL_DEFINE(storage_file_pool, FileManagement, 16u)
HPS_BUFFER_POOL_DEFINE(storage_mem_pool, 2048u, 4u)
#include <string.h>

FileManagement *fileManagement_createFile(char *fileName) {
    FileManagement *fileManagement;
    if (!fileName || fileName[0] == '\0') {
        return NULL;
    }
    fileManagement = (FileManagement *)storage_file_pool_malloc(sizeof(FileManagement));
    if (!fileManagement) {
        return NULL;
    }
    memset(fileManagement, 0, sizeof(FileManagement));
    strncpy(fileManagement->fileName, fileName, MAX_FILE_LENGTH - 1);
    fileManagement->fileName[MAX_FILE_LENGTH - 1] = '\0';
    fileManagement->fileHandle = open(fileName, O_RDWR | O_CREATE);
    if (fileManagement->fileHandle >= 0) {
        LOG_DBG(LOG_MOD_FILE, "file %s created successfully", fileManagement->fileName);
        return fileManagement;
    }
    LOG_DBG(LOG_MOD_FILE, "file %s did not create successfully", fileManagement->fileName);
    (void)storage_file_pool_free(fileManagement);
    return NULL;
}

FileManagement *fileManagement_openFile(char *fileName) {
    FileManagement *fileManagement;
    if (!fileName || fileName[0] == '\0') {
        return NULL;
    }
    fileManagement = (FileManagement *)storage_file_pool_malloc(sizeof(FileManagement));
    if (!fileManagement) {
        return NULL;
    }
    memset(fileManagement, 0, sizeof(FileManagement));
    strncpy(fileManagement->fileName, fileName, MAX_FILE_LENGTH - 1);
    fileManagement->fileName[MAX_FILE_LENGTH - 1] = '\0';
    fileManagement->fileHandle = open(fileName, O_RDWR);
    if (fileManagement->fileHandle >= 0) {
        LOG_DBG(LOG_MOD_FILE, "file %s opened successfully", fileManagement->fileName);
        return fileManagement;
    }
    LOG_DBG(LOG_MOD_FILE, "file %s did not open successfully", fileManagement->fileName);
    (void)storage_file_pool_free(fileManagement);
    return NULL;
}

void fileManagement_closeFile(FileManagement *thisFileManagement) {
    char savedName[MAX_FILE_LENGTH] = { 0 };
    LOG_MARK(LOG_MOD_FILE);
    if (!thisFileManagement) {
        return;
    }
    strncpy(savedName, thisFileManagement->fileName, MAX_FILE_LENGTH - 1);
    close(thisFileManagement->fileHandle);
    (void)storage_file_pool_free(thisFileManagement);
    LOG_DBG(LOG_MOD_FILE, "file %s closed successfully", savedName);
}

long fileManagement_getOffset(DirectionOfMoveInFile directionOfMoveInFile, long numberOfBytes) {
    long offset = 0;
    switch (directionOfMoveInFile) {
    case DIRECTION_OF_MOVE_IN_FILE_BACKWARD:
        offset = DIRECTION_OF_MOVE_IN_FILE_BACKWARD * numberOfBytes;
        break;
    case DIRECTION_OF_MOVE_IN_FILE_STOP:
        offset = DIRECTION_OF_MOVE_IN_FILE_STOP * numberOfBytes;
        break;
    case DIRECTION_OF_MOVE_IN_FILE_FORWARD:
        offset = DIRECTION_OF_MOVE_IN_FILE_FORWARD * numberOfBytes;
        break;
    }
    return offset;
}

void fileManagement_deleteFile(FileManagement *thisFileManagement) {
    char szFileName[MAX_FILE_LENGTH] = { 0 };
    if (!thisFileManagement) {
        return;
    }
    strncpy(szFileName, thisFileManagement->fileName, MAX_FILE_LENGTH - 1);
    fileManagement_closeFile(thisFileManagement);
    fileManagement_deleteFileByName(szFileName);
}

void fileManagement_deleteFileByName(char *szFileName) {
    if (!szFileName || szFileName[0] == '\0') {
        return;
    }
    (void)remove(szFileName);
}

int fileManagement_readFromFile(FileManagement *thisFileManagement, void *buffer, int nLength) {
    if (!thisFileManagement || !buffer || nLength <= 0) {
        return -1;
    }
    return read(thisFileManagement->fileHandle, (unsigned char *)buffer, nLength);
}

int fileManagement_writeInFile(FileManagement *thisFileManagement, void *buffer, int nLength) {
    if (!thisFileManagement || !buffer || nLength <= 0) {
        return -1;
    }
    return write(thisFileManagement->fileHandle, (unsigned char *)buffer, nLength);
}

long fileManagement_getFileSizeOnBytesByName(char *szFileName) {
    if (!szFileName || szFileName[0] == '\0') {
        return -1;
    }
    return filesize(szFileName);
}

long fileManagement_getFileSizeOnBytes(FileManagement *thisFileManagement) {
    if (!thisFileManagement) {
        return -1;
    }
    return fileManagement_getFileSizeOnBytesByName(thisFileManagement->fileName);
}

int fileManagement_seekInFile(FileManagement *thisFileManagement, int offset, FileSeek fromWhere) {
    unsigned char uSeekW;
    int response;

    if (!thisFileManagement) {
        return 0;
    }
    switch (fromWhere) {
    case FILE_SEEK_FROM_START:
        uSeekW = SEEK_SET;
        break;
    case FILE_SEEK_FROM_END:
        uSeekW = SEEK_END;
        break;
    default:
        uSeekW = SEEK_CUR;
        break;
    }

    response = seek(thisFileManagement->fileHandle, offset, uSeekW);
    return (response == 0);
}

int file_GetFileSize(FileManagement *thisFileManagement) {
    return (int)fileManagement_getFileSizeOnBytes(thisFileManagement);
}

int fileManagement_getFileSizeByName(char *szFileName) {
    return (int)fileManagement_getFileSizeOnBytesByName(szFileName);
}

unsigned long fileManagement_getFileSize(char *i_lpszFileName) {
    long lSize = fileManagement_getFileSizeOnBytesByName(i_lpszFileName);
    if (lSize <= 0) {
        return 0ul;
    }
    return (unsigned long)lSize;
}

void *fileManagement_allocateMemory(unsigned long i_dwMemorySize) {
    return storage_mem_pool_malloc((size_t)i_dwMemorySize);
}

void fileManagement_freeMemory(void *i_pvAllocatedMemory) {
    (void)storage_mem_pool_free_ptr(i_pvAllocatedMemory);
}

int fileManagement_mulCreateFileName(char *i_lpszFileName) {
    (void)i_lpszFileName;
    return 0;
}

int fileManagement_renameFileIndex(char *i_lpszOldFileName, char *i_lpszNewFileName) {
    char cOldFileName[24] = { 0 };
    char cNewFileName[24] = { 0 };
    if (!i_lpszOldFileName || !i_lpszNewFileName) {
        return -1;
    }
    strncpy(cOldFileName, i_lpszOldFileName, sizeof(cOldFileName) - 1u);
    strncpy(cNewFileName, i_lpszNewFileName, sizeof(cNewFileName) - 1u);
    fileManagement_mulCreateFileName(cOldFileName);
    fileManagement_mulCreateFileName(cNewFileName);
    return fileManagement_renameFile(cOldFileName, cNewFileName);
}

int fileManagement_renameFile(char *i_lpszOldFileName, char *i_lpszNewFileName) {
    FileManagement *pFile;
    FileManagement *pTempFile;
    unsigned char *pFileData;
    unsigned long dwFileLen = fileManagement_getFileSize(i_lpszOldFileName);
    unsigned long i = 0ul;

    if (!dwFileLen || !i_lpszNewFileName) {
        return -1;
    }

    pFileData = (unsigned char *)fileManagement_allocateMemory(dwFileLen);
    if (!pFileData) {
        return -1;
    }

    pTempFile = fileManagement_createFile(i_lpszNewFileName);
    if (!pTempFile) {
        fileManagement_freeMemory(pFileData);
        return -1;
    }

    pFile = fileManagement_openFile(i_lpszOldFileName);
    if (!pFile) {
        fileManagement_closeFile(pTempFile);
        fileManagement_freeMemory(pFileData);
        return -1;
    }

    while (i < dwFileLen) {
        unsigned short chunk = (unsigned short)((dwFileLen - i > 512ul) ? 512ul : (dwFileLen - i));
        fileManagement_seekInFile(pFile, (int)i, FILE_SEEK_FROM_START);
        fileManagement_readFromFile(pFile, pFileData, chunk);
        fileManagement_writeInFile(pTempFile, pFileData, chunk);
        i += chunk;
    }

    fileManagement_freeMemory(pFileData);
    fileManagement_closeFile(pFile);
    fileManagement_closeFile(pTempFile);
    fileManagement_deleteFileByName(i_lpszOldFileName);
    return 0;
}

bool fileManagement_isExistFile(char *fileName) {
    FileManagement *fileManagement = fileManagement_openFile(fileName);
    if (!fileManagement) {
        return false;
    }
    fileManagement_closeFile(fileManagement);
    return true;
}

bool fileManagement_saveTransactionObjectWithoutPassword(FileManagement *fileManagement, Transaction *inputTransaction) {
    int written;
    Transaction transaction;
    char szPin[16 + 1] = { 0 };

    if (!fileManagement || !inputTransaction) {
        return false;
    }
    LOG_MARK(LOG_MOD_FILE);
    strncpy(szPin, inputTransaction->encryptedPin1, sizeof(szPin) - 1u);
    memset(inputTransaction->encryptedPin1, 0, sizeof(inputTransaction->encryptedPin1));
    strcpy(inputTransaction->encryptedPin1, "xxxxxxxxxxxxxxxx");
    memcpy(&transaction, inputTransaction, sizeof(Transaction));

    written = write(fileManagement->fileHandle, (unsigned char *)&transaction, sizeof(transaction));
    LOG_DBG(LOG_MOD_FILE, "transaction wrote successfully in %s (bytes=%d)", fileManagement->fileName, written);

    memset(inputTransaction->encryptedPin1, 0, sizeof(inputTransaction->encryptedPin1));
    strncpy(inputTransaction->encryptedPin1, szPin, sizeof(inputTransaction->encryptedPin1) - 1u);
    return (written > 0);
}

/* ==========================================================================
 * Generic storage_i vtable adapter
 * ========================================================================== */
static FileManagement *st_if_create(const char *fn)                         { return fileManagement_createFile((char *)fn); }
static FileManagement *st_if_open(const char *fn)                           { return fileManagement_openFile((char *)fn); }
static void            st_if_close(FileManagement *h)                       { fileManagement_closeFile(h); }
static void            st_if_remove(const char *fn)                         { fileManagement_deleteFileByName((char *)fn); }
static bool            st_if_exists(const char *fn)                         { return fileManagement_isExistFile((char *)fn); }
static int32_t         st_if_read(FileManagement *h, void *b, int32_t n)    { return (int32_t)fileManagement_readFromFile(h, b, (int)n); }
static int32_t         st_if_write(FileManagement *h, const void *b, int32_t n) { return (int32_t)fileManagement_writeInFile(h, (void *)b, (int)n); }
static bool            st_if_seek(FileManagement *h, int32_t off, FileSeek o) { return (fileManagement_seekInFile(h, (int)off, o) != 0); }
static int32_t         st_if_size_of(const char *fn)                        { return (int32_t)fileManagement_getFileSizeOnBytesByName((char *)fn); }
static int32_t         st_if_rename(const char *o, const char *n)           { return (int32_t)fileManagement_renameFile((char *)o, (char *)n); }

static const storage_ops_t s_storage_ops = {
    st_if_create,
    st_if_open,
    st_if_close,
    st_if_remove,
    st_if_exists,
    st_if_read,
    st_if_write,
    st_if_seek,
    st_if_size_of,
    st_if_rename
};

const storage_ops_t *storage_ops_get(void) {
    return &s_storage_ops;
}
