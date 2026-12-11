#include "pal/storage/pal_storage.h"

/* ==========================================================================
 * Generic storage_i vtable adapter
 * ========================================================================== */
static file_management* st_if_create(const char* fn) {
    return file_management_create_file((char*)fn);
}
static file_management* st_if_open(const char* fn) {
    return file_management_open_file((char*)fn);
}
static void st_if_close(file_management* h) {
    file_management_close_file(h);
}
static void st_if_remove(const char* fn) {
    file_management_delete_file_by_name((char*)fn);
}
static bool st_if_exists(const char* fn) {
    return file_management_is_exist_file((char*)fn);
}
static int32_t st_if_read(file_management* h, void* b, int32_t n) {
    return (int32_t)file_management_read_from_file(h, b, (int)n);
}
static int32_t st_if_write(file_management* h, const void* b, int32_t n) {
    return (int32_t)file_management_write_in_file(h, (void*)b, (int)n);
}
static bool st_if_seek(file_management* h, int32_t off, file_seek o) {
    return (file_management_seek_in_file(h, (int)off, o) != 0);
}
static int32_t st_if_size_of(const char* fn) {
    return (int32_t)file_management_get_file_size_on_bytes_by_name((char*)fn);
}
static int32_t st_if_rename(const char* o, const char* n) {
    return (int32_t)file_management_rename_file((char*)o, (char*)n);
}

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
