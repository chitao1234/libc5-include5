#include "libioP.h"
#include "stdio.h"

FILE*
freopen(filename, mode, fp)
     const char* filename;
     const char* mode;
     FILE* fp;
{
  int ret;
  CHECK_FILE(fp, NULL);
  flockfile (fp);
  if (!(fp->_flags & _IO_IS_FILEBUF))
  {
    funlockfile (fp);
    return NULL;
  }
  __libc_lock_lock (__libc_libio_lock);
  _IO_file_close_it (fp);
  ret = _IO_freopen(filename, mode, fp);
  __libc_lock_unlock (__libc_libio_lock);
  funlockfile (fp);
  return ret;
}
