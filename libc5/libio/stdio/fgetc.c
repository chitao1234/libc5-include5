#include "libioP.h"
#include "stdio.h"

int
fgetc(fp)
     FILE *fp;
{
  int ret;
  CHECK_FILE(fp, EOF);
  flockfile (fp);
  ret = _IO_getc(fp);
  funlockfile (fp);
  return ret;
}
