#ifndef CS_450_MEM_MANAGER_H
#define CS_450_MEM_MANAGER_H

#define MEM_FREE 0
#define MEM_ALLOCATED 1

#include <system.h>

unsigned char *heap_top;
unsigned char *heap_bottom;

typedef struct cmcb {
	int type; // MEM_FREE = 0, MEM_ALLOCATED = 1
	int size; //Number of Bytes in block
	unsigned char *begin_addr; //Pointer to Beginning Address of Block
	char pcb_name[25]; //Copied from PCB Structure
	struct cmcb *next; //Pointer to Next Block
	struct cmcb *prev; //Pointer to Next Block
} cmcb;

typedef struct lmcb {
	int type; // MEM_FREE = 0, MEM_ALLOCATED = 1
	int size; //Number of Bytes in block	
} lmcb;

void init_heap(int size);
void *alloc_mem(int mem_size);
int free_mem(unsigned char *mem_address);
void show_free_mem();
void show_alloc_mem();
int is_heap_empty();

#endif //CS_450_MEM_MANAGER_H
