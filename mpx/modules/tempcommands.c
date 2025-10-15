#include <tempcommands.h>
#include <permcommands.h>
#include <queue.h>
#include <queues.h>

void createPCB(char *pcbName, int classs, int priority) {
	if (searchForPCB(pcbName)) {
		printf("A PCB with the name %s already exists, duplicate names are not allowed.", pcbName);
	} else {
		printf("Creating pcb with name %s.\n", pcbName);
		pcb *newPCB = setupPCB(pcbName, classs, priority);
		priority_insert(&ready_queue, newPCB);
	}
}

void resumeAll() {
	//Iterate through blocked_queue and call resume() on each PC
	node *curr_node = blocked_queue.head;
		while (curr_node) {
			node *next_node = curr_node->next;			
			if (curr_node->val->state != 2 && curr_node->val->suspended == 1) {
				resume(curr_node->val->name);
			}			
			curr_node = next_node;
		}
			
	//if (pcb->state != 2 && pcb->suspended == 1)
	//NOTE: Might want to grab the node->next pointer before calling resume()
	//since resume() essentially removes the pcb from the blocked_queue.
}

void deletePCB(char *pcbName) {
	pcb *removedPCB = remove_pcb(&ready_queue, pcbName);
	if (!removedPCB) {
		removedPCB = remove_pcb(&blocked_queue, pcbName);
	}
	
	if (removedPCB) {
		freePCB(removedPCB);
		printf("Deleting pcb with name %s.\n", pcbName);
	} else {
		printf("No PCB with the given name %s exists.", pcbName);
	}
}

void blockPCB(char *pcbName) {
	pcb *matchingPCB;
	if ((matchingPCB = searchForPCB(pcbName))) {
		matchingPCB->state = 2;
		if (matchingPCB->suspended != 1) {
			remove_pcb(&ready_queue, pcbName);
			insert(&blocked_queue, matchingPCB);	
		}
		printf("Process %s suspended.\n", pcbName);
	} else {
		printf("No PCB with the given name %s exists.", pcbName);
	}
}

void unblockPCB(char *pcbName) {
	pcb *matchingPCB = remove_pcb(&blocked_queue, pcbName);
	if (matchingPCB->state != 2) {
		insert(&blocked_queue, matchingPCB);
		matchingPCB = 0;
	}
	
	if (!matchingPCB) {
		printf("No PCB with the given name %s exists in the blocked state.", pcbName);
	} else {
		matchingPCB->state = 0;
		if (matchingPCB->suspended == 1) {
			insert(&blocked_queue, matchingPCB);
		} else {
			priority_insert(&ready_queue, matchingPCB);
		}
		printf("Process %s unblocked.\n", pcbName);
	}
}

void yield() {
	asm volatile ("int $60");
}
