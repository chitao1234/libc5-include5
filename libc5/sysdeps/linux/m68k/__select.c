#include <errno.h>
#include <sys/syscall.h>
#include <sys/time.h>

int
__select(int nd, fd_set * in, fd_set * out, fd_set * ex,
	struct timeval * tv)
{
	register long __res asm ("%d0") = SYS_select;
	__asm__ volatile ("movel %2,%/d1\n\t"
			  "trap  #0\n\t"
		: "=g" (__res)
		: "0" (SYS_select),"g" ((long) &nd) : "%d0", "%d1");
	if (__res >= 0)
		return (int) __res;
	errno = -__res;
	return -1;
}

#include <gnu-stabs.h>
#ifdef weak_alias
weak_alias (__select, select);
#endif
