#include <syscall.h>

#define __KERNEL__ 
#undef asmlinkage
#define asmlinkage
#include <sys/msg.h>

int
msgget (key_t key, int msgflg)
{
    return __ipc (MSGGET, key, msgflg, 0, NULL);
}
