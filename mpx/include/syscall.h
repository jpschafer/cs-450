#ifndef _SYSCALL_H
#define _SYSCALL_H

#include <context.h>

u32int* sys_call(context* registers);
void idle_proc();

#endif
