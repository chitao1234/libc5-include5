/* This is used by the linker to put on the constructor list. */
static void __pthread_init () __attribute__ ((constructor));

const int __pthreaded = 1;

static void
__pthread_init ()
{
  pthread_init ();
}
