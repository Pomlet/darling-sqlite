// sqlite3_open_v2 interprets "file:" filenames as URIs even without
// SQLITE_OPEN_URI, as the system SQLite on macOS is built with SQLITE_USE_URI=1.
// https://sqlite.org/uri.html
#include <sqlite3.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int failures;

static void expect(int ok, const char *what)
{
    printf("%s %s\n", ok ? "PASS" : "FAIL", what);
    if (!ok)
        failures++;
}

int main(void)
{
    char dir[] = "/tmp/sqlite-uri-XXXXXX";
    if (mkdtemp(dir) == NULL)
        return 2;

    char path[256], uri[300];
    snprintf(path, sizeof path, "%s/a b.db", dir);
    snprintf(uri, sizeof uri, "file:%s/a%%20b.db?mode=ro", dir);

    sqlite3 *db;
    if (sqlite3_open(path, &db) != SQLITE_OK || sqlite3_exec(db, "create table t(x); insert into t values(7);", NULL, NULL, NULL) != SQLITE_OK)
        return 2;
    sqlite3_close(db);

    // The URI is absolute; nothing it names exists relative to the working directory.
    chdir("/");

    int rc = sqlite3_open_v2(uri, &db, SQLITE_OPEN_READONLY, NULL);
    expect(rc == SQLITE_OK, "a file: URI opens the database it names without SQLITE_OPEN_URI");

    sqlite3_stmt *stmt = NULL;
    expect(rc == SQLITE_OK && sqlite3_prepare_v2(db, "select x from t", -1, &stmt, NULL) == SQLITE_OK
           && sqlite3_step(stmt) == SQLITE_ROW && sqlite3_column_int(stmt, 0) == 7, "the database opened through the URI has its contents");
    sqlite3_finalize(stmt);

    expect(rc == SQLITE_OK && sqlite3_exec(db, "insert into t values(8)", NULL, NULL, NULL) == SQLITE_READONLY, "mode=ro opens the database read-only");
    sqlite3_close(db);

    unlink(path);
    rmdir(dir);

    printf(failures ? "FAIL (%d)\n" : "PASS\n", failures);
    return failures != 0;
}
