#include "libioP.h"
#include "stdio.h"

int
ferror(fp)
     FILE* fp;
{
  int ret;
  CHECK_FILE(fp, EOF);
  flockfile (fp);
  ret = _IO_ferror(fp);
  funlockfile (fp);
  return ret;
}
