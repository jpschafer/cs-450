#include <queue.h>

/**
 * Inserts a PCB into a new node which simply contains the pointer to reference the PCB.
 * This one just Places a PCB At the end of the queue. This one needs fixed to manage priorities
 * @param q Pointer to Q structure
 * @return Pointer to new Node
 */
node insert(queue *q, pcb *val) {
    node *new_node = sys_alloc_mem(sizeof(node));
    new_node->val = val;
    new_node->priority = 0;

    if (q->head) {
        node* old_node = q->last;
        old_node->next = new_node;
        new_node->prev = old_node;
        q->last = new_node;
    }
    else { //Edge Case: No Head Node Yet
        q->head = new_node;
        q->last = new_node;
    }
    return *new_node;
}

/**
 * Inserts a PCB into a new node which simply contains the pointer to reference the PCB.
 * This one places it based on a priority. If the priorities are equal, the new one will get inserted
 * after the old one(s).
 * @param q Pointer to Q structure
 * @return node Pointer to new Node
 */
node priority_insert(queue *q, pcb *val) {
    node *new_node = sys_alloc_mem(sizeof(struct node)); //Please note this is what causes a full heap on constant CPU-speed based interleaving!
    new_node->val = val;
    new_node->priority = val->priority;

	if (isEmpty(q)) { //Check if Queue is Empty
        q->head = new_node;
        q->last = new_node;
    }
	else if(new_node->val->priority > q->last->priority) { //Check if Priority is greater than Head Node
		q->head->prev = new_node;
		new_node->next = q->head;
		q->head = new_node;
	}
	else if(new_node->val->priority <= q->last->val->priority) { //Check if Priority is Less than Tail Node
		q->last->next = new_node;
		new_node->prev = q->last;
		q->last = new_node;
	}
    else { //Traverse List to find "Middle" to insert into
        int end = 0;
        node *old_node = q->head->next;
		printf("We traversing!");
        while(old_node != q->last && !end) { //Traverse Nodes and search for position
            if (new_node->priority > old_node->priority) { //Determine if Priority is greater
                    node* prev_node = old_node->prev; //Temp Copy Pointer to Old Node Prev
                    old_node->prev = new_node; //Point Old Node's Prev to new Node
                    new_node->next = old_node; //Point New Node's Next to Old Node
                    new_node->prev = prev_node; //Point New Node's next to Old's orig Prev Node
                    prev_node->next = new_node; //Let Previous Node Know It's new Neighbor!
                	end = 1;
            }
            else { //Otherwise check next node
                old_node = old_node->next;
            }
        }
    }
    return *new_node;
}

pcb* remove_pcb(queue *q, char *pcb_name) {
    node *old_node = q->head;
    pcb *return_pcb = 0;

    int end = 0;
    while (!end) { //Traverse Nodes and search for position
        if (!old_node) { //If we reach end with lowest priority
            end = 1;
        } else if(strcmp(old_node->val->name, pcb_name) == 0) {
            if (old_node == q->head && old_node == q->last) {
                q->head = 0;
                q->last = 0;
            } else if (old_node == q->head) {
                node *new_head = old_node->next;
                new_head->prev = 0;
                q->head = new_head;
            } else if (old_node == q->last) {
                node *new_last = old_node->prev;
                new_last->next = 0;
                q->last = new_last;
            } else {
                old_node->prev->next = old_node->next;
                old_node->next->prev = old_node->prev;
            }

            //TO-DO Deallocation with sys_mem_dealloc or something like that. Module R5
			//Without Dealloc, this will break constant interweaving
            return_pcb = old_node->val;
            sys_free_mem(old_node);
            end = 1;
        } else {
            old_node = old_node->next;
        }
    }
    return return_pcb;
}

pcb* find_pcb(queue *q, char *pcb_name) {
    node *old_node = q->head;
    pcb *return_pcb = 0;

    int end = 0;
    while (!end) { //Traverse Nodes and search for position
        if (!old_node) { //If we reach end with lowest priority
            end = 1;
        } else if(strcmp(old_node->val->name, pcb_name) == 0) {
            return_pcb = old_node->val;
            end = 1;
        } else {
            old_node = old_node->next;
        }
    }
    return return_pcb;
}

/**
	Pops "Head PCB" off of Head Node from Stack. (Head Node is removed).
*/
pcb* pop_pcb() {
	node *head_node = ready_queue.head;
	if (isEmpty(&ready_queue)) {
		return NULL;
	}
	
	if (ready_queue.head == ready_queue.last) {
		ready_queue.head = NULL;
    	ready_queue.last = NULL;
	} else {
    	head_node->next->prev = NULL;
    	ready_queue.head = head_node->next;
	}
	
	pcb* ret_pcb = head_node->val;
	sys_free_mem(head_node);
	return ret_pcb;	
}

/**
 * Returns whather a que is empty or not.
 * @param q Queue We Want to Check
 * @return int Whether it's empty or not.
 */
int isEmpty(queue *q) {
    if( q->head ) {
        return 0;
    }
    else {
        return 1;
    }
}


