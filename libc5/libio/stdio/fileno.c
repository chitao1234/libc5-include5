#include "libioP.h"
#include "stdio.h"

int
fileno(fp)
     _IO_FILE* fp;
{
  int ret;
  CHECK_FILE(fp, EOF);
  flockfile (fp);
  ret = (fp->_flags & _IO_IS_FILEBUF) ? _IO_fileno(fp) : EOF;
  funlockfile (fp);
  return ret;
}
