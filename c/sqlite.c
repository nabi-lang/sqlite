/*
 * The SQLite amalgamation, built as one unit with fixes for two nabicc
 * bugs: a call through a variadic function pointer passes the variadic
 * arguments as if the function were not variadic. That breaks SQLite's
 * fcntl(2) calls, which go through its system call table (osFcntl):
 *
 * - wasm32: the call traps (indirect call type mismatch). The only one
 *   WASI builds make is robust_open's FD_CLOEXEC fallback, which WASI
 *   has no use for (no exec): hiding FD_CLOEXEC before the amalgamation
 *   reads <fcntl.h> leaves it out.
 * - aarch64 Apple targets: the argument goes in a register where the
 *   ABI wants it on the stack, so the lock probe fails, every file falls
 *   back to dot-file locking and WAL is refused. nabi_sqlite_setup()
 *   probes for the bug and, when it is there, swaps fcntl in the unix
 *   VFS for a wrapper that takes the argument from that register.
 */
#if defined(__wasi__)
#include <fcntl.h>
#undef FD_CLOEXEC
#endif

#include "sqlite3.c"

#if defined(__APPLE__) && defined(__aarch64__)
#include <stdint.h>

static int nabi_fcntl(int fd, int op, intptr_t arg)
{
	return fcntl(fd, op, arg);
}

static int nabi_probe(int a, int b, intptr_t c)
{
	return a == 1 && b == 2 && c == 0x5ca1ab1e;
}

static int (*volatile nabi_probe_ptr)(int, int, intptr_t) = nabi_probe;

/* Whether a three-argument function called through a variadic pointer
 * gets its third argument: only with the bug. */
static int nabi_needs_fcntl(void)
{
	int (*f)(int, int, ...) = (int (*)(int, int, ...))nabi_probe_ptr;
	return f(1, 2, (intptr_t)0x5ca1ab1e);
}
#endif

/* Runs once, before the first connection opens. */
int nabi_sqlite_setup(void)
{
	int rc = sqlite3_initialize();
	if (rc != SQLITE_OK)
		return rc;
#if defined(__APPLE__) && defined(__aarch64__)
	if (nabi_needs_fcntl()) {
		sqlite3_vfs *v = sqlite3_vfs_find("unix");
		if (v && v->iVersion >= 3 && v->xSetSystemCall)
			rc = v->xSetSystemCall(v, "fcntl", (sqlite3_syscall_ptr)nabi_fcntl);
	}
#endif
	return rc;
}
