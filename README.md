<img src="https://raw.githubusercontent.com/nabi-lang/nabi/main/assets/icons/icon-512-transparent.png" alt="Nabi" width="96">

# sqlite

[![CI](https://github.com/nabi-lang/sqlite/actions/workflows/ci.yml/badge.svg)](https://github.com/nabi-lang/sqlite/actions/workflows/ci.yml) [![packages.nabi-lang.org](https://img.shields.io/github/v/tag/nabi-lang/sqlite?label=packages.nabi-lang.org&sort=semver)](https://packages.nabi-lang.org/packages/sqlite) [![License: MIT OR Apache-2.0](https://img.shields.io/badge/license-MIT%20OR%20Apache--2.0-blue)](#license)

SQLite 3 for Nabi, with the library built in. The package carries
SQLite's amalgamation, which Nabi's own C compiler builds along with
it: nothing to install, and the same SQLite (3.55.0) on Linux, macOS,
Windows and wasm32-wasip2. A `Connection` runs SQL with its
parameters bound, never spliced into the text; `Statement`s are
prepared once and run many times; rows read as typed values, or as
your structs with `#[derive(Sql)]`; a `Transaction` rolls back unless
it is committed. FTS5, R*Tree, JSON and the math functions are
compiled in.

## Add it

```sh
nabi add sqlite
```

Needs Nabi 0.1.14 or later.

## Usage

```nabi
#[derive(sqlite::Sql)]
struct Note { id: i64; title: str; body: str | none; }

let db = try! sqlite::Connection::open_in_memory();
try! db.execute_batch("CREATE TABLE notes(id INTEGER PRIMARY KEY, title TEXT NOT NULL, body TEXT)");

let tx = try! db.begin();
let add = try! db.prepare("INSERT INTO notes(title, body) VALUES (?1, ?2)");
try! add.execute(["groceries", "eggs, flour"]);
try! add.execute(["ideas", none]);
try! tx.commit();

for n in try! db.query_as::<Note>("SELECT * FROM notes WHERE body IS NOT NULL") {
    println(f"{n.id}: {n.title}");                 // 1: groceries
}

let r = try! db.query_row("SELECT count(*) AS n, max(id) AS last FROM notes");
assert(try! r.get::<i64>("n") == 2 && try! r.get::<i64>("last") == db.last_insert_rowid());
```

Parameters are a list: literals fit as they are (`[1, 2.5, "a", true,
none, [0u8, 1u8]]`), other integer types go through `as i64`. Named
parameters (`:name`, `@name`, `$name`) bind with `execute_named` /
`query_named` or `Statement::bind`. A NULL column reads only as
`T | none`, and a value that does not fit says what to write instead:

```text
column `body` (2): expected str, found null; read it as `str | none`
```

A connection is closed and a statement finalized when its owner leaves
scope. SQLite is built in serialized mode (on wasm32, without threads):
a connection may move to another thread, and threads that write the
same file should each open their own and set `busy_timeout`.

The C sources build once per target and are cached. They need the
target's C headers, found as for any package C source: on Windows,
Visual Studio's and the Windows SDK's. `c/sqlite.c` holds the build's
two fixes and `vendor/README.md` the compile options.

## Docs

https://docs.nabi-lang.org/packages/sqlite/latest

## License

Licensed under either of [MIT](LICENSE-MIT) or [Apache-2.0](LICENSE-APACHE), at
your option. The SQLite sources in `vendor/` are in the public domain
(<https://sqlite.org/copyright.html>).
