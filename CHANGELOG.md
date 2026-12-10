# Changelog

All notable changes to this package. Versions follow semver, independent of the Nabi toolchain.

## 0.2.0 (2026-12-10)

- Builds with the Nabi 0.2 series (`toolchain: "0.2"`). Projects on 0.1
  keep resolving the 0.1 releases.

## 0.1.0 (2026-12-08)

First release.

- SQLite 3.55.0 built in from its amalgamation by Nabi's C compiler: no
  system library, the same SQLite on every target with a C library,
  wasm32-wasip2 included. FTS5, R*Tree, JSON and math functions on.
- `Connection`: `open`, `open_in_memory`, `open_with` (`OpenFlags`:
  read-only, create, URI, memory); `execute`, `execute_named`,
  `execute_batch`, `query`, `query_named`, `query_row`, `query_opt`,
  `query_value`, `query_as`; `last_insert_rowid`, `changes`,
  `total_changes`, `busy_timeout`, `interrupt`, `backup_to`.
- `Statement`: parameters by position or name, step, reset, column
  names and declared types; reusable `execute` / `query` / `query_as`.
- `Row` with typed `get` by position or column name; `Value`, `Param`,
  `ToSql` / `FromSql` for integers, floats, `bool`, `char`, `str`,
  `List<u8>` and `T | none`; `#[derive(Sql)]` reads rows into structs.
- `Transaction` (`begin`, `begin_immediate`, `savepoint`): rolls back
  unless committed.
- `SqliteError` with SQLite's primary and extended codes, `ErrorKind`,
  the SQL and the `line:col` of the failing token.
- Needs Nabi 0.1.14 or later.
