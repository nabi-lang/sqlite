# SQLite amalgamation

`sqlite3.c` and `sqlite3.h` are SQLite 3.55.0 (2026-12-07, check-in
`c63252be05c68d55`), unchanged, from
<https://sqlite.org/2026/sqlite-amalgamation-3550000.zip>
(SHA3-256 `d1ae05ff834bde94ce8d795034d3727ea12fae09711b96703539ba580b824214`,
as sqlite.org lists it). SQLite is in the public domain.

`c/sqlite.c` includes `sqlite3.c`; the package builds that one unit
with nabicc at `-O2` in every profile (SQLite is not debugged here, and
the object is cached).

## Update

1. Download the new `sqlite-amalgamation-*.zip` from
   <https://sqlite.org/download.html>, check its SHA3-256 against the
   page, and copy `sqlite3.c` and `sqlite3.h` here.
2. Update the version, check-in, URL and hash above, `CHANGELOG.md` and
   the version test in `tests/suite/basic.nabi`.
3. Run `nabi test` on a native target and with
   `--target wasm32-wasip2`.

## Compile options (`nabi.nabion`)

| Define                                                                      | Why                                                             |
| --------------------------------------------------------------------------- | --------------------------------------------------------------- |
| `SQLITE_DISABLE_INTRINSIC`                                                  | nabicc has no `__int128`, and no MSVC `__umulh`                 |
| `SQLITE_OMIT_SEH`                                                           | nabicc has no `__try` (Windows)                                 |
| `SQLITE_OMIT_LOAD_EXTENSION`                                                | no loading of native extensions at run time                     |
| `SQLITE_OMIT_DEPRECATED`, `SQLITE_OMIT_SHARED_CACHE`                        | unused, as SQLite recommends                                    |
| `SQLITE_DQS=0`                                                              | double quotes name identifiers only; strings take single quotes |
| `SQLITE_DEFAULT_MEMSTATUS=0`                                                | no global memory statistics (and their lock)                    |
| `SQLITE_DEFAULT_WAL_SYNCHRONOUS=1`                                          | `synchronous=NORMAL` in WAL mode, as SQLite recommends          |
| `SQLITE_LIKE_DOESNT_MATCH_BLOBS`                                            | `LIKE` and `GLOB` skip blobs                                    |
| `SQLITE_ENABLE_FTS5`, `SQLITE_ENABLE_RTREE`, `SQLITE_ENABLE_MATH_FUNCTIONS` | full-text search, R*Tree, `sqrt()` and friends                  |
| `HAVE_USLEEP`                                                               | busy waits sleep in milliseconds, not whole seconds             |

Threading is SQLite's default, serialized; on wasm32 `sqlite3.c` turns
threads off itself.
