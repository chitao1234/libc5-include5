#include "libioP.h"
#include "stdio.h"

int
fputc(c, fp)
     int c;
     FILE *fp;
{
  int ret;
  CHECK_FILE(fp, EOF);
  flockfile (fp);
  ret = _IO_putc(c, fp);
  funlockfile (fp);
  return ret;
}
