#include <unistd.h>
#include <gnu-stabs.h>
#include <sys/syscall.h>

#pragma weak _exit = __machdep_sys__exit

void
__machdep_sys__exit(int exit_code)
{
#if defined(__PIC__) || defined(__pic__)
	__asm__("pushl %%ebx\n\t"
		"movl %%ecx,%%ebx\n\t"
		"int $0x80\n\t"
		"popl %%ebx"
		::"a" (SYS_exit),"c" (exit_code));
#else
	__asm__("int $0x80"
		::"a" (SYS_exit),"b" (exit_code));
#endif
}

elf_alias (__machdep_sys__exit, machdep_sys__exit);
