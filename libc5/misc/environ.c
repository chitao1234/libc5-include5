#pragma weak __environ
#pragma weak environ = __environ

char **__environ = 0;
