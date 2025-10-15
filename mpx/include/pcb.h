#ifndef CS_450_PCB_H
#define CS_450_PCB_H

#include <system.h>
#include <queue.h>
#include <queues.h>
#include <context.h>
#include "../modules/mpx_supt.h"

typedef struct pcb {
    	char name[25];
	int classs; // 0 = System Process, 1 = Application process
	int priority; // 0-9
	int state; // 0 = Ready, 1 = Running, 2 = Blocked
	int suspended; // 0 = Not Suspended, 1 = Suspended
	unsigned char stack[1024];
	unsigned char* stack_top;
} pcb;

pcb* allocatePCB();
void freePCB(pcb *object);
pcb* setupPCB(char *name, int classs, int priority);
pcb* searchForPCB(char *pcbName);
void insertPCB(pcb *object);
int removePCB(pcb *object);
void printPCB(pcb *object);

#endif //CS_450_PCB_H
