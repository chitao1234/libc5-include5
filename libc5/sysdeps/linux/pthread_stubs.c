#include <libc-lock.h>

#pragma weak pthread_mutex_lock = __pthread_success
#pragma weak pthread_mutex_unlock =__pthread_success
#pragma weak pthread_cond_wait = __pthread_success
#pragma weak pthread_cond_signal = __pthread_success
#pragma weak ftrylockfile = __pthread_success


int
__pthread_success ()
{
  return 0;
}

#pragma weak flockfile = __pthread_void
#pragma weak funlockfile = __pthread_void
#pragma weak pthread_yield = __pthread_void
#pragma weak pthread_once = __pthread_void

void
__pthread_void ()
{
  return;
}

#pragma weak __pthreaded

/* It should never be changed. */
const int __pthreaded = 0;

/* libio lock. */
__libc_lock_define_initialized(, __libc_libio_lock);

/* malloc lock. */
__libc_lock_define_initialized(, __libc_malloc_lock);

/* localtime lock. */
__libc_lock_define_initialized(, __libc_localtime_lock);

/* gmtime lock. */
__libc_lock_define_initialized(, __libc_gmtime_lock);

#pragma weak __pthread_mutex_malloc = __pthread_void_ptr

/* It should return a malloced mutex. */
void *
__pthread_void_ptr ()
{
  return (void *)&__pthreaded;
}

#pragma weak __pthread_mutex_free = __pthread_void
