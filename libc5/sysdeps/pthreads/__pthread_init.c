/* This is used by the linker to put on the constructor list. */
static void __pthread_init () __attribute__ ((constructor));

extern int __pthreaded;

static void
__pthread_init ()
{
  __pthreaded = 1;
  pthread_init ();
}
