#undef HAVE_GNU_LD
#define HAVE_GNU_LD
#include <gnu-stabs.h>
#undef strtof
symbol_alias (__strtof, strtof);
