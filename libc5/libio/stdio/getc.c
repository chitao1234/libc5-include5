#include "libioP.h"
#include "stdio.h"

#undef getc

int
getc(stream)
  FILE *stream;
{
  int ret;
  flockfile (stream);
  ret = _IO_getc (stream);
  funlockfile (stream);
  return ret;
}
