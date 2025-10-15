#include <permcommands.h>
#include <procsr3.h>

void suspendPCB(char* pcbName) {
	pcb *matchingPCB;
	if ((matchingPCB = searchForPCB(pcbName))) {
		matchingPCB->suspended = 1;
		if (matchingPCB->state != 2) {
			remove_pcb(&ready_queue, pcbName);
			insert(&blocked_queue, matchingPCB);	
		}
		printf("Process %s suspended.\n", pcbName);
	} else {
		printf("No PCB with the given name %s exists.", pcbName);
	}
}

void resume(char* pcbName) {
	pcb *matchingPCB;
	if ((matchingPCB = searchForPCB(pcbName))) {
		matchingPCB->suspended = 0;
		if (matchingPCB->state != 2) {
			remove_pcb(&blocked_queue, pcbName);
			priority_insert(&ready_queue, matchingPCB);
		}
		printf("Process %s resumed.\n", pcbName);
	} else {
		printf("No PCB with the given name %s exists.", pcbName);
	}
}

void setPriority(char* pcbName, int newPriority) {
	pcb *matchingPCB;
	if ((matchingPCB = searchForPCB(pcbName)) != 0) {
		if (newPriority < 10 && newPriority >= 0) {
			matchingPCB->priority = newPriority;
			if (matchingPCB->suspended == 0) {
				remove_pcb(&blocked_queue, pcbName);
				priority_insert(&ready_queue, matchingPCB);
				printf("The priority of %s is %d.\n", pcbName, newPriority);
			} else if (matchingPCB->suspended == 1) {
				remove_pcb(&ready_queue, pcbName);
				priority_insert(&blocked_queue, matchingPCB);
				printf("The priority of %s is %d.\n", pcbName, newPriority);
			}
		} else {
			printf("The priority entered is invalid, it must be between 0 and 9.");
		}
	} else {
		printf("No PCB with the given name %s exists.", pcbName);
	}
}

void showPCB(char *pcbName) {
	pcb *matchingPCB;
	if ((matchingPCB = searchForPCB(pcbName)) != 0) {
		printPCB(matchingPCB);
	} else {
		printf("No PCB with the given name %s exists.", pcbName);
	}
}

void showReady() {
	printReadyQueue();
}

void showBlocked() {
	printBlockedQueue();
}

void showAll() {
	printBothQueues();
}

//R3 Perm Commands
void loadr3() {
	pcb *new_pcb = setupPCB("process1", 1, 1);
	new_pcb->suspended = 1;
	context *cp = (context *)(new_pcb->stack_top);
	memset(cp, 0, sizeof(context));
	cp->fs = 0x10;
	cp->gs = 0x10;
	cp->ds = 0x10;
	cp->es = 0x10;
	cp->cs = 0x8;
	cp->ebp =(u32int)(new_pcb->stack);
	cp->esp =(u32int)(new_pcb->stack_top);
	cp->eip =(u32int)proc1;
	cp->eflags = 0x202;
	insertPCB(new_pcb);

pcb *new_pcb2 = setupPCB("process2", 1, 1);
	new_pcb2->suspended = 1;
	context *cp2 = (context *)(new_pcb2->stack_top);
	memset(cp2, 0, sizeof(context));
	cp2->fs = 0x10;
	cp2->gs = 0x10;
	cp2->ds = 0x10;
	cp2->es = 0x10;
	cp2->cs = 0x8;
	cp2->ebp =(u32int)(new_pcb2->stack);
	cp2->esp =(u32int)(new_pcb2->stack_top);
	cp2->eip =(u32int)proc2;
	cp2->eflags = 0x202;
	insertPCB(new_pcb2);

       	pcb *new_pcb3 = setupPCB("process3", 1, 1);
	new_pcb3->suspended = 1;
	context *cp3 = (context *)(new_pcb3->stack_top);
	memset(cp3, 0, sizeof(context));
	cp3->fs = 0x10;
	cp3->gs = 0x10;
	cp3->ds = 0x10;
	cp3->es = 0x10;
	cp3->cs = 0x8;
	cp3->ebp =(u32int)(new_pcb3->stack);
	cp3->esp =(u32int)(new_pcb3->stack_top);
	cp3->eip =(u32int)proc3;
	cp3->eflags = 0x202;
	insertPCB(new_pcb3);

	pcb *new_pcb4 = setupPCB("process4", 1, 1);
	new_pcb4->suspended = 1;
	context *cp4 = (context *)(new_pcb4->stack_top);
	memset(cp4, 0, sizeof(context));
	cp4->fs = 0x10;
	cp4->gs = 0x10;
	cp4->ds = 0x10;
	cp4->es = 0x10;
	cp4->cs = 0x8;
	cp4->ebp =(u32int)(new_pcb4->stack);
	cp4->esp =(u32int)(new_pcb4->stack_top);
	cp4->eip =(u32int)proc4;
	cp4->eflags = 0x202;
	insertPCB(new_pcb4);

	pcb *new_pcb5 = setupPCB("process5", 1, 1);
	new_pcb5->suspended = 1;
	context *cp5 = (context *)(new_pcb5->stack_top);
	memset(cp5, 0, sizeof(context));
	cp5->fs = 0x10;
	cp5->gs = 0x10;
	cp5->ds = 0x10;
	cp5->es = 0x10;
	cp5->cs = 0x8;
	cp5->ebp =(u32int)(new_pcb5->stack);
	cp5->esp =(u32int)(new_pcb5->stack_top);
	cp5->eip =(u32int)proc5;
	cp5->eflags = 0x202;
	insertPCB(new_pcb5);
}

