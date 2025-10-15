#include <system.h>
#include <string.h>
#include <core/serial.h>

void help(char *response){
	if(strcmp(response,"version")==0) {
		serial_println("This command is used to print out version information.");
	}
	
	else if(strcmp(response,"help")==0) {
		printf("Help followed by one of the following commands tells you what it does:\n unblockPCB \n blockPCB \n deletePCB \n createPCB \n help \n showBlocked \n showReady \n showAll \n showPCB \n setPriority \n ");
		printf("resume \n suspend \n settime \n gettime \n setdate \n getdate \n shutdown \n version \n resumeAll \n loadr3 \n initHeap \n allocMem \n freeMem \n showAllocMem \n showFreeMem \n");
	}
	
	else if(strcmp(response,"shutdown")==0) {
		serial_println("Shutdown is executed by the super user to change the state of the machine.");
	}
	
	else if(strcmp(response,"getdate")==0) {
		serial_println("Gets the current date stored in the RTC. Call This after Setting the Date.");
	}
	
	else if(strcmp(response,"gettime")==0) {
		serial_println("Retrieves the Current Time stored in the RTC. Call this after Setting the Time.");
	}
	
	else if(strcmp(response,"setdate")==0) {
		serial_println("To set the RTC's Date, type the command in the following format: 'setdate MM DD YY' \n"
					   "The RTC does not (According to Standards) supply the Century and only stores \n"
					   "the last two digits Of The Year. So if you want to set the year to 2019, type 19 for year.");
	}
	
	else if(strcmp(response,"settime")==0) {
		serial_println("To Set the RTC's Time, Type the command in the folowing format: 'settime HH MM SS' \n"
		"RTC Stores the Time in 24 Hour Format, and appears to assume UTC time for consistency across OS' \n"
        "Possible values for hour are 0-23, anything above 23 just overflows back to 0 and counts up \n"
        "Meaning that the hour value of 24 would set the clock to hour 0 of 23");
	}
		
	else if(strcmp(response,"suspend")==0) {
		serial_println("Places a PCB in the suspended state and places it into the appropriate queue. Parameter must be a valid PCB name.");
	}
	
	else if(strcmp(response,"resume")==0) {
		serial_println("Places a PCB in the non-suspended state and places it into the appropriate queue. Parameter must be a valid PCB name.");
	}
	
	else if(strcmp(response,"setPriority")==0) {
		serial_println("Sets a PCB's priority and reinserts the process into the correct place in the correct queue. The parameters must be a valid name and a priority in the range 0-9.");
	}
	
	else if(strcmp(response,"showPCB")==0) {
		serial_println("Displays the following information for a PCB: Process Name, Class, State, Suspended Status, and Priority. The parameter must be a valid PCB name.");
	}
	
	else if(strcmp(response,"showAll")==0) {
		serial_println("Displays the following information for all of the PCB's in the ready and blocked queues: Process Name, Class, State, Suspended Status, and Priority.");
	}
	
	else if(strcmp(response,"showReady")==0) {
		serial_println("Displays the following information for all of the PCB's in the ready queue: Process Name, Class, State, Suspended Status, and Priority.");
	}
	
	else if(strcmp(response,"showBlocked")==0) {
		serial_println("Displays the following information for all of the PCB's in the blocked queue:Process Name, Class, State, Suspended Status, and Priority.");
	}
	
//	else if(strcmp(response,"createPCB")==0) {
//		serial_println("This command will call SetupPCB(), which allocates memory and initializes the PCB, and inserts the PCB into the ready queue. Parameters include the process name, class, and priority.");
//	}
	
//	else if(strcmp(response,"deletePCB")==0) {
//		serial_println("This command will remove a PCB from the system and then free all associated memory. Parameter must be a valid PCB name.");
//	}
	
//	else if(strcmp(response,"block")==0) {
//		serial_println("Places a PCB in the blocked state and inserts it into the appropriate queue. Parameter must be a valid PCB name.");
//	}
	
//	else if(strcmp(response,"unblock")==0) {
//		serial_println("Places a PCB in the unblocked state and inserts it into the appropriate queue. Parameter must be a valid PCB name.");
//	}
	else if(strcmp(response,"resumeAll")==0) {
		serial_println("Resumes all blocked/suspended processes");
	}
	else if(strcmp(response,"loadr3")==0) {
		serial_println("Creates the contexts and PCB's necessary to run the processes defined in procsr3.c");
	}
//	else if(strcmp(response,"initHeap")==0) {
//		serial_println("Takes in an integer value as the number of bytes to initialize the size of the heap to.");
//	}
//	else if(strcmp(response,"allocMem")==0) {
//		serial_println("Takes in an integer parameter to allocate that number of bytes of memory.");
//	}
//	else if(strcmp(response,"freeMem")==0) {
//		serial_println("Takes in an integer parameter representing a memory address of the block of memory we want to free.");
//	}
	else if(strcmp(response,"showAllocMem")==0) {
		serial_println("Shows a list of allocated memory blocks");
	}
	else if(strcmp(response,"showFreeMem")==0) {
		serial_println("Shows a list of free memory blocks");
	}

	else{ 
		serial_println("Type a command after help to see what it does. If you need a list of commands, type \'help help\'");
	}
}

