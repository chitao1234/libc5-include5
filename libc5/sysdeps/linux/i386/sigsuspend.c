#include <syscall.h>
#include <gnu-stabs.h>
#include <sys/signal.h>

#pragma weak sigsuspend = __machdep_sys_sigsuspend

int
__machdep_sys_sigsuspend(sigset_t *sigmask)
{
	int res;

#if defined(__PIC__) || defined (__pic__)
	__asm__ volatile ("pushl %%ebx\n\t"
			  "movl %%esi,%%ebx\n\t"
			  "int $0x80\n\t"
			  "popl %%ebx"
		:"=a" (res)
		:"0" (SYS_sigsuspend), "S" (0), "c" (0), "d" (*sigmask));
#else
	__asm__("int $0x80"
		:"=a" (res)
		:"0" (SYS_sigsuspend), "b" (0), "c" (0), "d" (*sigmask));
#endif
	if (res >= 0)
		return res;
	errno = -res;
	return -1;
}

elf_aliase (__machdep_sys_sigsuspend, machdep_sys_sigsuspend);
