#include <sys/stat.h>

#pragma weak fstat=__fstat_phony

int
__fstat_phony (int fildes, struct stat *stat_buf)
{
  return __fstat (fildes, stat_buf);
}

#pragma weak stat=__stat_phony

int
__stat_phony (const char * path, struct stat *stat_buf)
{
  return __stat (path, stat_buf);
}

#pragma weak lstat=__lstat_phony

int
__lstat_phony (const char * path, struct stat *stat_buf)
{
  return __lstat (path, stat_buf);
}

#pragma weak mknod=__mknod_phony

int
__mknod_phony (const char * path, mode_t mode, dev_t dev)
{
  return __mknod (path, mode, dev);
}
