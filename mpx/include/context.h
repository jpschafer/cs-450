#ifndef CS_450_CONTEXT_H
#define CS_450_CONTEXT_H

#include <string.h>
#include <system.h>
#include <queue.h>
#include <queues.h>
#include <pcb.h>
#include "../modules/mpx_supt.h"


typedef struct context {
	u32int gs, fs, es, ds;
	u32int edi, esi, ebp, esp, ebx, edx, ecx, eax;
	u32int eip, cs, eflags;
}context;

#endif //CS_450_CONTEXT_H
