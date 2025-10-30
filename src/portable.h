#pragma once

#define PACKAGE "dfu-util"
#define PACKAGE_VERSION "0.11-msvc"
#define PACKAGE_STRING "dfu-util 0.11-msvc"
#define PACKAGE_BUGREPORT "http://sourceforge.net/p/dfu-util/tickets/"

/**
 * Windows
 */
#if defined(_WIN32) || defined(_WIN64)

#include "getopt_win.h"

/**
 * Sleep
 */
#include <basetsd.h>
#include <sys/types.h>

#define milli_sleep(msec) do {\
if (msec != 0) {\
Sleep(msec);\
}\
} while (0)

/**
 * Errors
 */
#include <errno.h>
#include <string.h>

#define warnx(...) do {\
    fprintf(stderr, __VA_ARGS__);\
    fprintf(stderr, "\n");\
} while (0)

#define errx(eval, ...) do {\
    warnx(__VA_ARGS__);\
    exit(eval);\
} while (0)

#define warn(...) do {\
    fprintf(stderr, "%s: ", strerror(errno));\
    warnx(__VA_ARGS__); }\
while (0)

#define err(eval, ...) do {\
    warn(__VA_ARGS__);\
    exit(eval);\
} while (0)

/**
 * Types
 */
#include <io.h>

#ifndef SSIZE_MAX

#define SSIZE_MAX INTPTR_MAX

#endif

typedef SSIZE_T ssize_t;

/**
 * Defines
 */
#define EX_OK		0	/* successful termination */
#define EX_USAGE	64	/* command line usage error */
#define EX_DATAERR	65
#define EX_NOINPUT	66
#define EX_SOFTWARE	70	/* internal software error */
#define EX_CANTCREAT	73	/* input/output error */
#define EX_IOERR	74	/* input/output error */
#define EX_PROTOCOL	76	/* input/output error */

/**
 * UNIX/POSIX
 */
#else
#include <getopt.h>
#include <unistd.h>
#include <err.h>
#include <sysexits.h>
#include <inttypes.h>
#include <unistd.h>
#define __int64 int64_t
#define _close close
#define _read read
#define _lseek64 lseek64
#define _O_RDONLY O_RDONLY
#define _open open
#define _lseeki64 lseek64
#define _lseek lseek
#define stricmp strcasecmp

#endif

#ifndef O_BINARY

#define O_BINARY   0

#endif
