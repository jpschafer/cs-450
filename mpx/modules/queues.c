#include <queues.h>

void printReadyQueue() {
	serial_println("");
	serial_println("---START PRINT READY QUEUE---");

	int end = 0;
	node *old_node = ready_queue.head;
	while (!end) {
		if (!old_node) {
			end = 1;
		}
		else {
			printPCB(old_node->val);
			old_node = old_node->next;
		}
	}
	serial_println("---STOP PRINT READY QUEUE---");
}

void printBlockedQueue() {
	serial_println("");
	serial_println("---START PRINT BLOCKED/SUSPENDED QUEUE---");
	int end = 0;
	node *old_node = blocked_queue.head;
	while (!end) {
		if (!old_node) {
			end = 1;
		}
		else {
			printPCB(old_node->val);
			old_node = old_node->next;
		}
	}
	serial_println("---STOP PRINT BLOCKED/SUSPENDED QUEUE---");
}

void printBothQueues() {
	printReadyQueue();
	printBlockedQueue();
}
