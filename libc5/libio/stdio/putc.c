#include "libioP.h"
#include "stdio.h"

#undef putc

int
putc(c, stream)
     int c;
     FILE *stream;
{
  int ret;
  flockfile (stream);
  ret = _IO_putc(c, stream);
  funlockfile (stream);
  return ret;
}
