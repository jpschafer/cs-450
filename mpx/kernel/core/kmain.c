/*
  ----- kmain.c -----
  Description..: Kernel main. The first function called after
  the bootloader. Initialization of hardware, system
  structures, devices, and initial processes happens here.
*/

#include <stdint.h>
#include <string.h>
#include <system.h>
#include <time.h>
#include <queues.h>

#include <core/io.h>
#include <core/serial.h>
#include <core/tables.h>
#include <core/interrupts.h>
#include <mem/heap.h>
#include <mem/paging.h>
#include <syscall.h>
#include <mem_manager.h>

#include <tempcommands.h>
#include <permcommands.h>
#include <pcb.h>

#include <userInputHandler.h>

#include "modules/mpx_supt.h"

void kmain(void) {
	extern uint32_t magic;
	// Uncomment if you want to access the multiboot header
	// extern void *mbd;
	// char *boot_loader_name = (char*)((long*)mbd)[16];

  	// 0) Initialize Serial I/O and call mpx_init
	set_serial_in(COM1);
	set_serial_out(COM1);
  	klogv("Starting MPX boot sequence...");
  	klogv("Initialized serial I/O on COM1 device...");

  	// 1) Check that the boot was successful and correct when using grub
  	// Comment this when booting the kernel directly using QEMU, etc.
	if ( magic != 0x2BADB002 ){
		//kpanic("Boot was not error free. Halting.");
	}
   
	// 2) Descriptor Tables
  	klogv("Initializing descriptor tables...");
	init_gdt();
	init_idt();
	init_irq();
	sti();
	init_paging();
	mpx_init(MODULE_R4);
	
  	// 4) Virtual Memory
	klogv("Initializing virtual memory...");
	init_heap(50000);
  	
	klogv("Adding Commhandler...");
	pcb *new_pcb = setupPCB("commhandler", 0, 9);
	//new_pcb->suspended = 1;
	context *cp = (context *)(new_pcb->stack_top);
	memset(cp, 0, sizeof(context));
	cp->fs = 0x10;
	cp->gs = 0x10;
	cp->ds = 0x10;
	cp->es = 0x10;
	cp->cs = 0x8;
	cp->ebp =(u32int)(new_pcb->stack);
	cp->esp =(u32int)(new_pcb->stack_top);
	cp->eip =(u32int)init_commhand;
	cp->eflags = 0x202;
	insertPCB(new_pcb);

	
	klogv("Adding Idle Process...");
	pcb *new_pcb2 = setupPCB("idleprocess", 0, 1);
	//new_pcb2->suspended = 1;
	context *cp2 = (context *)(new_pcb2->stack_top);
	memset(cp2, 0, sizeof(context));
	cp2->fs = 0x10;
	cp2->gs = 0x10;
	cp2->ds = 0x10;
	cp2->es = 0x10;
	cp2->cs = 0x8;
	cp2->ebp =(u32int)(new_pcb2->stack);
	cp2->esp =(u32int)(new_pcb2->stack_top);
	cp2->eip =(u32int)idle;
	cp2->eflags = 0x202;
	insertPCB(new_pcb2);
	
	// 5) Call Commhand
  	klogv("Transferring control to commhand...\n");

	asm volatile ("int $60");
	

	// 11) System Shutdown
	klogv("Starting system shutdown procedure...");

	/* Shutdown Procedure */
	klogv("Shutdown complete. You may now turn off the machine. (QEMU: C-a x)");
	hlt();
}
