#include <mem_manager.h>
#include <system.h>
#include <mem/heap.h>
#include <core/serial.h>
#include <string.h>

void init_heap(int size) {
	heap_top = (unsigned char *) kmalloc(size);
	memset(heap_top, 0, size);
	heap_bottom = heap_top + size;
	
	cmcb *cmcb_top = (cmcb *) heap_top;
	cmcb_top->type = MEM_FREE;
	cmcb_top->size = size;
	cmcb_top->begin_addr = heap_top + sizeof(cmcb);
}

void *alloc_mem(int mem_size) {
	cmcb *curr_cm = (cmcb *) heap_top;
	while (curr_cm != NULL) {
		if (curr_cm->type == MEM_FREE) {
			if (curr_cm->size >= (mem_size + (int) sizeof(cmcb))) {
				curr_cm->type = MEM_ALLOCATED;
				
				//create new cmcb
				cmcb *new_cmcb = (cmcb *) ((unsigned char *) curr_cm + sizeof(cmcb) + mem_size);
				memset(new_cmcb, 0, sizeof(cmcb));
				new_cmcb->type = MEM_FREE;
				new_cmcb->size = curr_cm->size - sizeof(cmcb) - mem_size;
				new_cmcb->begin_addr = (unsigned char *) new_cmcb + sizeof(cmcb);
			
				new_cmcb->prev = curr_cm;
				new_cmcb->next = curr_cm->next;
			
				curr_cm->next = new_cmcb;
				curr_cm->size = mem_size;
			
				return curr_cm->begin_addr;
			} else if (curr_cm->size == mem_size) {
				curr_cm->type = MEM_ALLOCATED;
				memset(curr_cm->begin_addr, 0, curr_cm->size);
				return curr_cm->begin_addr;
			}
		} else {
			curr_cm = curr_cm->next;
		}
	}
	serial_println("There is not a large enough free block of space to allocate that much memory.");
	return NULL;
}

int free_mem(unsigned char *mem_address) {
	cmcb *curr_cmcb = (cmcb *) ((unsigned char *) mem_address - sizeof(cmcb));
	if (curr_cmcb->prev->type == MEM_FREE && curr_cmcb->next->type == MEM_FREE) {
		serial_println("Freeing crap...");
		cmcb* begin_cmcb = curr_cmcb->prev;
		cmcb* last_cmcb = curr_cmcb->next;
		
		//Update Begin CMCB's Size
		int new_size = begin_cmcb->size + curr_cmcb->size + last_cmcb->size + 2*sizeof(cmcb);
		begin_cmcb->size = new_size;
		
		//Point next CMCB to last Free CMCB of the group.
		begin_cmcb->next = last_cmcb->next;
	} else if (curr_cmcb->prev->type == MEM_FREE) {
		cmcb* begin_cmcb = curr_cmcb->prev;
		curr_cmcb->prev = begin_cmcb->prev;
		
		int new_size = begin_cmcb->size + sizeof(cmcb) + curr_cmcb->size;		
		curr_cmcb->size = new_size;
		curr_cmcb->type = MEM_FREE;
	} else if (curr_cmcb->next->type == MEM_FREE) {
		cmcb* last_cmcb = curr_cmcb->next;
		curr_cmcb->next = last_cmcb->next;
		
		int new_size = curr_cmcb->size + sizeof(cmcb) + last_cmcb->size;		
		curr_cmcb->size = new_size;
		curr_cmcb->type = MEM_FREE;
	} else {
		curr_cmcb->type = MEM_FREE;
	}
	return (int) curr_cmcb->begin_addr;
}

void show_free_mem() {
	serial_println("---START PRINT FREE MEMORY---\n");
	cmcb *curr_cm = (cmcb *) heap_top;
	while (curr_cm != NULL) {
		if (curr_cm->type == MEM_FREE) {
			serial_println("---MEMORY PRINT---");
			printf("Address: %d\n", curr_cm);
			printf("Size: %d\n", curr_cm->size);
			serial_println("");
		}
		curr_cm = curr_cm->next;
	}
	serial_println("---STOP PRINT FREE MEMORY---\n");
}

void show_alloc_mem() {
	serial_println("---START PRINT ALLOCATED MEMORY---\n");
	cmcb *curr_cm = (cmcb *) heap_top;
	while (curr_cm != NULL) {
		if (curr_cm->type == MEM_ALLOCATED) {
			serial_println("---MEMORY PRINT---");
			printf("Address: %d\n", curr_cm->begin_addr);
			printf("Size: %d\n", curr_cm->size);
			serial_println("");
		}
		curr_cm = curr_cm->next;
	}
	serial_println("---STOP PRINT ALLOCATED MEMORY---\n");
}


int is_heap_empty() {
	int isEmpty = 1;
	cmcb *curr_cm = (cmcb *) heap_top;
	while (curr_cm != NULL) {
		if (curr_cm->type == MEM_ALLOCATED) {
			isEmpty = 0;
			break;
		} else {
			curr_cm = curr_cm->next;
		}
	}
    return isEmpty;
}

