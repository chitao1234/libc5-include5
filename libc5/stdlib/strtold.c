#undef HAVE_GNU_LD
#define HAVE_GNU_LD
#include <gnu-stabs.h>
#undef strtold
symbol_alias (__strtold, strtold);
