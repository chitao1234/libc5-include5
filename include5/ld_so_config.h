#ifndef _LD_SO_CONFIG_H
#define _LD_SO_CONFIG_H

#ifdef DEBUG
#  define LDSO_IMAGE "ld.so"
#  define LDSO_CONF  "ld.so.conf"
#  define LDSO_CACHE "ld.so.cache"
#else
#  define LDSO_IMAGE "/lib/ld.so"
#  define LDSO_CONF  "/etc/ld.so.conf"
#  define LDSO_CACHE "/etc/ld.so.cache"
#endif

#define VERSION      "1.5.2"
#define LDD_ARGV0    "__LDD_ARGV0"
#define DIR_SEP      ":, \t\n"
#define MAX_DIRS     32
#define DEFAULT_PATH "/usr/lib:/lib"

typedef void (*loadptr)(int func, ...);

#define LIB_DLL      0
#define LIB_ELF      1

#define FUNC_VERS    0
#define FUNC_LDD     1
#define FUNC_LINK    2

#define LDSO_CACHE_MAGIC "ld.so-"
#define LDSO_CACHE_MAGIC_LEN (sizeof LDSO_CACHE_MAGIC -1)
#define LDSO_CACHE_VER VERSION
#define LDSO_CACHE_VER_LEN (sizeof LDSO_CACHE_VER -1)

typedef struct {
	char magic   [LDSO_CACHE_MAGIC_LEN];
	char version [LDSO_CACHE_VER_LEN];
	char ndirs;
	char nlibs;
	long liboffset;
	long diroffset;
} header_t;

typedef struct {
	char flags;
	short libnamelen;
	short dirnamelen;
	long liboffset;
	long diroffset;
} libentry_t;

#endif
