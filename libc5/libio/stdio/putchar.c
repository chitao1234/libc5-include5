#include "libioP.h"
#include "stdio.h"
#undef putchar

int
putchar(c)
     int c;
{
  int ret;
  flockfile (stdout);
  ret = _IO_putc(c, stdout);
  funlockfile (stdout);
  return ret;
}
