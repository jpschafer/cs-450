/*Declare a PCB* cop as a global variable, representing the currently operating process
Use the prototype u32int* sys_call(context* registers)
Check to see if sys call has been called before (i.e. if the currently-operating process (cop) is NULL, sys call has not been called).
If sys_call has not been called, save a reference to old (the caller's) context in a global variable.
If sys_call has been called check params.op code
If params.op code == IDLE, save the context (reassign cop's stack top)
If params.op code == EXIT, free cop
If there is a ready process:
Remove it from the ready queue, set state to running
Assign cop
Return cop's stack top
Otherwise, return the context saved in step 1*/
#include "../modules/mpx_supt.h"
#include <pcb.h>
#include <context.h>

u32int* sys_call(context*);
pcb* cop=NULL;
pcb* oldcop=NULL;
context* refcontext=NULL;
param params;//found in mpx_supt.h

u32int* sys_call(context* registers){

	if (cop == NULL) { //Check if sys Call Has not been Called Before
		refcontext = registers;
		oldcop=NULL;
	}
	else {
		if (params.op_code == EXIT) {
			sys_free_mem(cop);
			//oldcop 
		} else if (params.op_code == IDLE) {
			cop->stack_top = (unsigned char *)registers;
			oldcop = cop;
		}
	}
	//printf("yo");
	if (!isEmpty(&ready_queue)) {
		cop = pop_pcb(); //Get next PCB ready to process from ready queue

		cop->state = 1;

		if (oldcop!= NULL) {			
			insertPCB(oldcop);
			oldcop = NULL;
		}
		//Assign cop
		return (u32int *) cop->stack_top; 
	} else {
		//Otherwise, return the context saved in step 1*/
		cop=NULL;
		return (u32int *) refcontext;
	}
}
