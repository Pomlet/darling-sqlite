# URI filenames

Build uri-filenames.c against libsqlite3 and run it under Darling. It creates and removes its own mkdtemp directory under /tmp and changes the working directory to `/`.

Checks:
1. `sqlite3_open_v2` opens a `file:` URI with a percent-escaped path when the flags lack `SQLITE_OPEN_URI`.
2. The opened database has the contents written through the plain path.
3. The `mode=ro` query parameter makes the connection read-only.

Without `SQLITE_USE_URI=1` the URI is taken as a relative filename, so all three checks fail.
