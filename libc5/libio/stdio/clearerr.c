#include "libioP.h"
#include "stdio.h"

void
clearerr(fp)
     FILE* fp;
{
  CHECK_FILE(fp, /*nothing*/);
  flockfile (fp);
  _IO_clearerr(fp);
  funlockfile (fp);
}
