#include <pcb.h>
#include <string.h>

pcb* allocatePCB() {
	pcb *newPCB = sys_alloc_mem(sizeof(pcb));
	newPCB->stack_top = newPCB->stack + 1024 - sizeof(struct context);
	return newPCB;
}

void freePCB(pcb *object) {
	sys_free_mem(object);
}

pcb* setupPCB(char *name, int classs, int priority) {
	pcb *new_pcb = allocatePCB();
	if (priority > -1 && priority < 10 && (classs == 0 || classs == 1)) {
		strcpy( new_pcb->name, name); //Copy Name to Struct
		new_pcb->classs = classs;
		new_pcb->priority = priority;
		new_pcb->state = 0;
	}

	return new_pcb;
}

pcb* searchForPCB(char *pcbName) {
	pcb *object = 0;
	object = find_pcb(&ready_queue, pcbName);
	if (!object) object = find_pcb(&blocked_queue, pcbName);
	return object;
}

void insertPCB(pcb *object) {
	if (object->state == 2 || object->suspended == 1) {
		priority_insert(&blocked_queue, object);
	} else {
		priority_insert(&ready_queue, object);
	}
}

int removePCB(pcb *object) {
	object = remove_pcb(&ready_queue, object->name);
	if (!object) {
		object = remove_pcb(&blocked_queue, object->name);
	}
	
	if (object) {
		return 1;
	} else {
		return 404;
	}
}

void printPCB(pcb *object) {
	serial_println("\n---PCB PRINTOUT---");
	printf("Process Name: %s\n", object->name);
	printf("Class: %d\n", object->classs);
	printf("State: %d\n", object->state);
	printf("Suspended: %s\n", ((object->suspended) ? "Yes" : "No"));
	printf("Priority: %d\n", object->priority);
}
