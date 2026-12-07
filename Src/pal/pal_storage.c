#include "pal/sdk/FileManagement.h"
#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/pal_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "hps/memory/hps_mempool.h"

HPS_MEMPOOL_DEFINE(storage_file_pool, file_management, 16u)
HPS_BUFFER_POOL_DEFINE(storage_mem_pool, 2048u, 4u)
#include <string.h>

file_management *file_management_create_file(char *fileName) {
    file_management *fileManagement;
    if (!fileName || fileName[0] == '\0') {
        return NULL;
    }
    fileManagement = (file_management *)storage_file_pool_malloc(sizeof(file_management));
    if (!fileManagement) {
        return NULL;
    }
    memset(fileManagement, 0, sizeof(file_management));
    strncpy(fileManagement->fileName, fileName, MAX_FILE_LENGTH - 1);
    fileManagement->fileName[MAX_FILE_LENGTH - 1] = '\0';
    fileManagement->file_handle = open(fileName, O_RDWR | O_CREATE);
    if (fileManagement->file_handle >= 0) {
        LOG_DBG(LOG_MOD_FILE, "file %s created successfully", fileManagement->fileName);
        return fileManagement;
    }
    LOG_DBG(LOG_MOD_FILE, "file %s did not create successfully", fileManagement->fileName);
    (void)storage_file_pool_free(fileManagement);
    return NULL;
}

file_management *file_management_open_file(char *fileName) {
    file_management *fileManagement;
    if (!fileName || fileName[0] == '\0') {
        return NULL;
    }
    fileManagement = (file_management *)storage_file_pool_malloc(sizeof(file_management));
    if (!fileManagement) {
        return NULL;
    }
    memset(fileManagement, 0, sizeof(file_management));
    strncpy(fileManagement->fileName, fileName, MAX_FILE_LENGTH - 1);
    fileManagement->fileName[MAX_FILE_LENGTH - 1] = '\0';
    fileManagement->file_handle = open(fileName, O_RDWR);
    if (fileManagement->file_handle >= 0) {
        LOG_DBG(LOG_MOD_FILE, "file %s opened successfully", fileManagement->fileName);
        return fileManagement;
    }
    LOG_DBG(LOG_MOD_FILE, "file %s did not open successfully", fileManagement->fileName);
    (void)storage_file_pool_free(fileManagement);
    return NULL;
}

void file_management_close_file(file_management *thisFileManagement) {
    char saved_name[MAX_FILE_LENGTH] = { 0 };
    LOG_MARK(LOG_MOD_FILE);
    if (!thisFileManagement) {
        return;
    }
    strncpy(saved_name, thisFileManagement->fileName, MAX_FILE_LENGTH - 1);
    close(thisFileManagement->file_handle);
    (void)storage_file_pool_free(thisFileManagement);
    LOG_DBG(LOG_MOD_FILE, "file %s closed successfully", saved_name);
}

long file_management_get_offset(direction_of_move_in_file directionOfMoveInFile, long number_of_bytes) {
    long offset = 0;
    switch (directionOfMoveInFile) {
    case DIRECTION_OF_MOVE_IN_FILE_BACKWARD:
        offset = DIRECTION_OF_MOVE_IN_FILE_BACKWARD * number_of_bytes;
        break;
    case DIRECTION_OF_MOVE_IN_FILE_STOP:
        offset = DIRECTION_OF_MOVE_IN_FILE_STOP * number_of_bytes;
        break;
    case DIRECTION_OF_MOVE_IN_FILE_FORWARD:
        offset = DIRECTION_OF_MOVE_IN_FILE_FORWARD * number_of_bytes;
        break;
    }
    return offset;
}

void file_management_delete_file(file_management *thisFileManagement) {
    char sz_file_name[MAX_FILE_LENGTH] = { 0 };
    if (!thisFileManagement) {
        return;
    }
    strncpy(sz_file_name, thisFileManagement->fileName, MAX_FILE_LENGTH - 1);
    file_management_close_file(thisFileManagement);
    file_management_delete_file_by_name(sz_file_name);
}

void file_management_delete_file_by_name(char *sz_file_name) {
    if (!sz_file_name || sz_file_name[0] == '\0') {
        return;
    }
    (void)remove(sz_file_name);
}

int file_management_read_from_file(file_management *thisFileManagement, void *buffer, int n_length) {
    if (!thisFileManagement || !buffer || n_length <= 0) {
        return -1;
    }
    return read(thisFileManagement->file_handle, (unsigned char *)buffer, n_length);
}

int file_management_write_in_file(file_management *thisFileManagement, void *buffer, int n_length) {
    if (!thisFileManagement || !buffer || n_length <= 0) {
        return -1;
    }
    return write(thisFileManagement->file_handle, (unsigned char *)buffer, n_length);
}

long file_management_get_file_size_on_bytes_by_name(char *sz_file_name) {
    if (!sz_file_name || sz_file_name[0] == '\0') {
        return -1;
    }
    return filesize(sz_file_name);
}

long file_management_get_file_size_on_bytes(file_management *thisFileManagement) {
    if (!thisFileManagement) {
        return -1;
    }
    return file_management_get_file_size_on_bytes_by_name(thisFileManagement->fileName);
}

int file_management_seek_in_file(file_management *thisFileManagement, int offset, file_seek fromWhere) {
    unsigned char u_seek_w;
    int response;

    if (!thisFileManagement) {
        return 0;
    }
    switch (fromWhere) {
    case FILE_SEEK_FROM_START:
        u_seek_w = SEEK_SET;
        break;
    case FILE_SEEK_FROM_END:
        u_seek_w = SEEK_END;
        break;
    default:
        u_seek_w = SEEK_CUR;
        break;
    }

    response = seek(thisFileManagement->file_handle, offset, u_seek_w);
    return (response == 0);
}

int file_get_file_size(file_management *thisFileManagement) {
    return (int)file_management_get_file_size_on_bytes(thisFileManagement);
}

int file_management_get_file_size_by_name(char *sz_file_name) {
    return (int)file_management_get_file_size_on_bytes_by_name(sz_file_name);
}

unsigned long file_management_get_file_size(char *i_lpsz_file_name) {
    long l_size = file_management_get_file_size_on_bytes_by_name(i_lpsz_file_name);
    if (l_size <= 0) {
        return 0ul;
    }
    return (unsigned long)l_size;
}

void *file_management_allocate_memory(unsigned long i_dw_memory_size) {
    return storage_mem_pool_malloc((size_t)i_dw_memory_size);
}

void file_management_free_memory(void *i_pv_allocated_memory) {
    (void)storage_mem_pool_free_ptr(i_pv_allocated_memory);
}

int file_management_mul_create_file_name(char *i_lpsz_file_name) {
    (void)i_lpsz_file_name;
    return 0;
}

int file_management_rename_file_index(char *i_lpsz_old_file_name, char *i_lpsz_new_file_name) {
    char c_old_file_name[24] = { 0 };
    char c_new_file_name[24] = { 0 };
    if (!i_lpsz_old_file_name || !i_lpsz_new_file_name) {
        return -1;
    }
    strncpy(c_old_file_name, i_lpsz_old_file_name, sizeof(c_old_file_name) - 1u);
    strncpy(c_new_file_name, i_lpsz_new_file_name, sizeof(c_new_file_name) - 1u);
    file_management_mul_create_file_name(c_old_file_name);
    file_management_mul_create_file_name(c_new_file_name);
    return file_management_rename_file(c_old_file_name, c_new_file_name);
}

int file_management_rename_file(char *i_lpsz_old_file_name, char *i_lpsz_new_file_name) {
    file_management *pFile;
    file_management *pTempFile;
    unsigned char *p_file_data;
    unsigned long dw_file_len = file_management_get_file_size(i_lpsz_old_file_name);
    unsigned long i = 0ul;

    if (!dw_file_len || !i_lpsz_new_file_name) {
        return -1;
    }

    p_file_data = (unsigned char *)file_management_allocate_memory(dw_file_len);
    if (!p_file_data) {
        return -1;
    }

    pTempFile = file_management_create_file(i_lpsz_new_file_name);
    if (!pTempFile) {
        file_management_free_memory(p_file_data);
        return -1;
    }

    pFile = file_management_open_file(i_lpsz_old_file_name);
    if (!pFile) {
        file_management_close_file(pTempFile);
        file_management_free_memory(p_file_data);
        return -1;
    }

    while (i < dw_file_len) {
        unsigned short chunk = (unsigned short)((dw_file_len - i > 512ul) ? 512ul : (dw_file_len - i));
        file_management_seek_in_file(pFile, (int)i, FILE_SEEK_FROM_START);
        file_management_read_from_file(pFile, p_file_data, chunk);
        file_management_write_in_file(pTempFile, p_file_data, chunk);
        i += chunk;
    }

    file_management_free_memory(p_file_data);
    file_management_close_file(pFile);
    file_management_close_file(pTempFile);
    file_management_delete_file_by_name(i_lpsz_old_file_name);
    return 0;
}

bool file_management_is_exist_file(char *fileName) {
    file_management *fileManagement = file_management_open_file(fileName);
    if (!fileManagement) {
        return false;
    }
    file_management_close_file(fileManagement);
    return true;
}

bool file_management_save_transaction_object_without_password(file_management *fileManagement, Transaction *inputTransaction) {
    int written;
    Transaction transaction;
    char sz_pin[16 + 1] = { 0 };

    if (!fileManagement || !inputTransaction) {
        return false;
    }
    LOG_MARK(LOG_MOD_FILE);
    strncpy(sz_pin, inputTransaction->encrypted_pin1, sizeof(sz_pin) - 1u);
    memset(inputTransaction->encrypted_pin1, 0, sizeof(inputTransaction->encrypted_pin1));
    strcpy(inputTransaction->encrypted_pin1, "xxxxxxxxxxxxxxxx");
    memcpy(&transaction, inputTransaction, sizeof(Transaction));

    written = write(fileManagement->file_handle, (unsigned char *)&transaction, sizeof(transaction));
    LOG_DBG(LOG_MOD_FILE, "transaction wrote successfully in %s (bytes=%d)", fileManagement->fileName, written);

    memset(inputTransaction->encrypted_pin1, 0, sizeof(inputTransaction->encrypted_pin1));
    strncpy(inputTransaction->encrypted_pin1, sz_pin, sizeof(inputTransaction->encrypted_pin1) - 1u);
    return (written > 0);
}

/* ==========================================================================
 * Generic storage_i vtable adapter
 * ========================================================================== */
static file_management *st_if_create(const char *fn)                         { return file_management_create_file((char *)fn); }
static file_management *st_if_open(const char *fn)                           { return file_management_open_file((char *)fn); }
static void            st_if_close(file_management *h)                       { file_management_close_file(h); }
static void            st_if_remove(const char *fn)                         { file_management_delete_file_by_name((char *)fn); }
static bool            st_if_exists(const char *fn)                         { return file_management_is_exist_file((char *)fn); }
static int32_t         st_if_read(file_management *h, void *b, int32_t n)    { return (int32_t)file_management_read_from_file(h, b, (int)n); }
static int32_t         st_if_write(file_management *h, const void *b, int32_t n) { return (int32_t)file_management_write_in_file(h, (void *)b, (int)n); }
static bool            st_if_seek(file_management *h, int32_t off, file_seek o) { return (file_management_seek_in_file(h, (int)off, o) != 0); }
static int32_t         st_if_size_of(const char *fn)                        { return (int32_t)file_management_get_file_size_on_bytes_by_name((char *)fn); }
static int32_t         st_if_rename(const char *o, const char *n)           { return (int32_t)file_management_rename_file((char *)o, (char *)n); }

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
