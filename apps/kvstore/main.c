// kvstore - a simple key-value store backed by an SQLite database.
//
// Requires SQLite (libsqlite3):
//   make build example=apps/kvstore libs=-lsqlite3
//   ./build/kvstore -db build/kvstore.db -op set -key name -val alice
//   ./build/kvstore -db build/kvstore.db -op get -key name
//   ./build/kvstore -db build/kvstore.db -op del -key name

#include <sqlite3.h>

#include "so/flag/flag.h"
#include "so/fmt/fmt.h"
#include "so/mem/mem.h"
#include "so/os/os.h"
#include "so/strings/strings.h"

static so_error err_create = errors_new("kvstore: create schema failed");
static so_error err_exec = errors_new("kvstore: exec failed");
static so_error err_not_found = errors_new("kvstore: not found");
static so_error err_prepare = errors_new("kvstore: prepare failed");

static const char* sql_create = "create table if not exists kv (key text primary key, val)";
static const char* sql_get = "select val from kv where key = ?";
static const char* sql_set = "insert or replace into kv (key, val) values (?, ?)";
static const char* sql_delete = "delete from kv where key = ?";

// kv_store is a simple key-value store backed by an SQLite database.
typedef struct {
    sqlite3* db;
} kv_store;

// store_open opens the SQLite database at path and creates the kv table if needed.
// Call store_close when done to release resources.
static so_error* store_open(so_string path, kv_store* s) {
    char cpath[os_max_path_len + 1];
    if (!so_string_cstr(path, cpath, so_countof(cpath))) {
        return &err_create;
    }

    sqlite3* db = NULL;
    if (sqlite3_open(cpath, &db) != SQLITE_OK) {
        if (db != NULL) sqlite3_close(db);
        return &err_create;
    }

    if (sqlite3_exec(db, sql_create, NULL, NULL, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return &err_create;
    }

    s->db = db;
    return NULL;
}

// store_close releases resources associated with s.
static void store_close(kv_store* s) {
    sqlite3_close(s->db);
    s->db = NULL;
}

// store_get fetches the string value for key.
// On success, *val is allocated with a; the caller owns it.
static so_error* store_get(kv_store* s, mem_allocator* a, so_string key, so_string* val) {
    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(s->db, sql_get, -1, &stmt, NULL) != SQLITE_OK) {
        return &err_prepare;
    }

    const char* kptr = key.len > 0 ? (const char*)key.data : "";
    sqlite3_bind_text(stmt, 1, kptr, (int)key.len, SQLITE_STATIC);

    int rc = sqlite3_step(stmt);
    if (rc == SQLITE_DONE) {
        sqlite3_finalize(stmt);
        return &err_not_found;
    }
    if (rc != SQLITE_ROW) {
        sqlite3_finalize(stmt);
        return &err_exec;
    }

    const so_byte* text = (const so_byte*)sqlite3_column_text(stmt, 0);
    so_int len = sqlite3_column_bytes(stmt, 0);
    so_string src = {.data = text, .len = len};
    *val = strings_clone(a, src);
    sqlite3_finalize(stmt);
    return NULL;
}

// store_set stores val for key, replacing any existing value.
static so_error* store_set(kv_store* s, so_string key, so_string val) {
    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(s->db, sql_set, -1, &stmt, NULL) != SQLITE_OK) {
        return &err_prepare;
    }

    const char* kptr = key.len > 0 ? (const char*)key.data : "";
    const char* vptr = val.len > 0 ? (const char*)val.data : "";
    sqlite3_bind_text(stmt, 1, kptr, (int)key.len, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, vptr, (int)val.len, SQLITE_STATIC);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    return rc == SQLITE_DONE ? NULL : &err_exec;
}

// store_delete removes the entry for key.
static so_error* store_delete(kv_store* s, so_string key) {
    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(s->db, sql_delete, -1, &stmt, NULL) != SQLITE_OK) {
        return &err_prepare;
    }

    const char* kptr = key.len > 0 ? (const char*)key.data : "";
    sqlite3_bind_text(stmt, 1, kptr, (int)key.len, SQLITE_STATIC);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    return rc == SQLITE_DONE ? NULL : &err_exec;
}

static void write_err(so_error* err) {
    os_file serr = os_stderr();
    fmt_fprintf(os_file_as_writer(&serr), "Error: %v\n", fmt_err(err));
}

int main(int argc, char** argv) {
    int exit_code = 0;
    so_strings args = os_args(&mem_system, argc, argv);

    flag_set fs = flag_new_set(so_at(args, 0));
    so_string db = {0};
    so_string op = {0};
    so_string key = {0};
    so_string val = {0};
    flag_set_string(&fs, &db, so_str("db"), so_str("kvstore.db"), so_str("database file"));
    flag_set_string(&fs, &op, so_str("op"), so_str(""), so_str("operation: get, set, or del"));
    flag_set_string(&fs, &key, so_str("key"), so_str(""), so_str("key name"));
    flag_set_string(&fs, &val, so_str("val"), so_str(""), so_str("value (for set operation)"));

    so_error* err = flag_set_parse(&fs, so_slice(args, 1, args.len));
    if (err == &flag_err_help) goto cleanup;
    if (err != NULL) {
        exit_code = 2;
        goto cleanup;
    }

    bool valid_op = so_string_eq(op, so_str("set")) || so_string_eq(op, so_str("get")) ||
                    so_string_eq(op, so_str("del"));
    if (!valid_op) {
        flag_set_usage(&fs);
        exit_code = 1;
        goto cleanup;
    }

    kv_store s = {0};
    err = store_open(db, &s);
    if (err != NULL) {
        write_err(err);
        exit_code = 1;
        goto cleanup;
    }

    if (so_string_eq(op, so_str("set"))) {
        err = store_set(&s, key, val);
        if (err != NULL) {
            write_err(err);
            exit_code = 1;
        }
    } else if (so_string_eq(op, so_str("get"))) {
        so_string got = {0};
        err = store_get(&s, &mem_system, key, &got);
        if (err == &err_not_found) {
            fmt_println(fmt_str(so_str("(none)")));
        } else if (err != NULL) {
            write_err(err);
            exit_code = 1;
        } else {
            fmt_println(fmt_str(got));
            mem_delete_string(&mem_system, got);
        }
    } else {
        err = store_delete(&s, key);
        if (err != NULL) {
            write_err(err);
            exit_code = 1;
        }
    }

    store_close(&s);

cleanup:
    mem_delete_slice(&mem_system, args);
    return exit_code;
}
