#include "libioP.h"
#include "stdio.h"

#undef getchar

int
getchar ()
{
  int ret;
  flockfile (stdin);
  ret = _IO_getc (stdin);
  funlockfile (stdin);
  return ret;
}
