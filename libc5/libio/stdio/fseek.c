#include "stdio.h"
#include "libioP.h"

int
fseek(fp, offset, whence)
     _IO_FILE* fp;
     long int offset;
     int whence;
{
  int ret;
  CHECK_FILE(fp, -1);
  flockfile (fp);
  ret = _IO_fseek(fp, offset, whence);
  funlockfile (fp);
  return ret;
}
