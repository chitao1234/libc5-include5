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

/* It will be only changed once before thread starts by libpthreads. */
int __pthreaded = 0;
