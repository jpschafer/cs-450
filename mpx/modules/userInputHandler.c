#include <system.h>
#include <string.h>
#include <time.h>
#include <permcommands.h>
#include <tempcommands.h>
#include <help.h>
#include <core/serial.h>
#include <mem_manager.h>
#include "mpx_supt.h"

#define VERSION 6

int shutdownProgress = 0;

//Boolean to prevent initHeap from running more than once
int initBool = 0;

int getLengthArrayOfStrings(char *array[]) {
	return (sizeof(array)/sizeof(*array));
}

void init_commhand() {
	klogv("Welcome to Not Applicable OS!\n");
	serial_print("$:");
	char input[100];
	input[99] = '\0';
	input[0] = '\0';
	int cursorPosition = 0;
	int exitCode = 0;
	while(1) {	
		if (exitCode == 2) {//First Determine if We Requested Shutdown
			sys_req(EXIT);
		}		
		else if(inb(COM1+5)&1) {
			char letter1 = inb(COM1);
			if (letter1 == '\r') { //enter key
				cursorPosition = 0;
				serial_println("");
				exitCode = handleInput(input);
				sys_req(IDLE);
				serial_print("$:");
				input[0] = '\0';
				if (exitCode == 1) {
					serial_print("Are you sure you wish to shutdown? (y/n)\n$:");
				}
			} else if (letter1 == 127) { //backspace key
				if (strlen(input) > 0 && cursorPosition > 0) {
					serial_print("\b \b");
					cursorPosition--;
					if (cursorPosition == strlen(input)) {
						input[cursorPosition] = '\0';
					} else {
						input[cursorPosition] = ' ';
					}
				}
			} else if (letter1 == '\033') {
				char letter2 = inb(COM1);
				char letter3 = inb(COM1);
				if (letter3 == '3') { //del key
					char letter4 = inb(COM1);
					serial_print("\033[100D");
					serial_print("\033[2C");
					serial_print("\033[K");
					input[0] = '\0';
				} else if (letter3 == 'D') { //Left arrow key
					serial_print("\033[1D");
					if (cursorPosition > 0) {
						cursorPosition--;
					}
				} else if (letter3 == 'C') { //right arrow key
					serial_print("\033[1C");
					if (cursorPosition < strlen(input)) {
						cursorPosition++;
					}
				} else if (letter3 == 'A') { //up arrow key
					serial_print("\033[1A");
				} else if (letter3 == 'B') { //down arrow key
					serial_print("\033[1B");
				}
			} else { //a-zA-Z0-9!-) keys
				if (cursorPosition == strlen(input)) {
					input[cursorPosition+1] = '\0';
				}
				input[cursorPosition] = letter1;
				char letter[] = {letter1, '\0'};
				serial_print(letter);				
				//printf("%c", letter1);
				cursorPosition++;
			}
		}
	}
} 


int handleInput(const char *input) {
	char inputParams[5][25] = {""}; //Sets first Param to empty string so we are not having to hit "Space" for code to finally add a return.
	int numOfArgs = 0;
	int currentStringIndex = 0;
	int inString = -1;
	for (; *input != '\0'; input++) {
		if (*input == '"') {
			inString = -inString;
		} else if (*input == ' ' && inString < 0) {
			inputParams[numOfArgs++][currentStringIndex] = '\0';
			currentStringIndex = 0;
		} else {
			inputParams[numOfArgs][currentStringIndex++] = *input;
		}
	}

	if (shutdownProgress) {
		if (strcmp(inputParams[0], "y") == 0 || strcmp(inputParams[0], "Y") == 0) {
			return ++shutdownProgress;
		} else if (strcmp(inputParams[0], "n") == 0 || strcmp(inputParams[0], "N") == 0) {
			return --shutdownProgress;
		}
	} else if (strcmp(inputParams[0], "help") == 0) {
		help(inputParams[1]);
		return 0;
	} else {
		if (strcmp(inputParams[0], "version") == 0) {
			printf("Version#: %d\n", VERSION);
		} else if (strcmp(inputParams[0], "shutdown") == 0) {
			return ++shutdownProgress;
		} else if (strcmp(inputParams[0], "setdate") == 0
               && isStringNumeric(inputParams[1])
               && isStringNumeric(inputParams[2])
               && isStringNumeric(inputParams[3])) {
            setdate(atoi(inputParams[1]), atoi(inputParams[2]), atoi(inputParams[3]));
        } else if (strcmp(inputParams[0], "getdate") == 0) {
            getdate();
		} else if (strcmp(inputParams[0], "settime") == 0
                   && isStringNumeric(inputParams[1])
                   && isStringNumeric(inputParams[2])
                   && isStringNumeric(inputParams[3])) {
            settime(atoi(inputParams[1]), atoi(inputParams[2]), atoi(inputParams[3]));
		} else if (strcmp(inputParams[0], "gettime") == 0) {
            gettime();
		} else if (strcmp(inputParams[0], "suspend") == 0) {
			 if(strlen(inputParams[1])<8){
				serial_println("The name is not long enough, it must be more than 8 characters long.");
			}else{
				suspendPCB(inputParams[1]);
			}
		} else if (strcmp(inputParams[0], "resume") == 0) {
 			if (strlen(inputParams[1]) < 8) {
				serial_println("The name is not long enough, it must be more than 8 characters long.");
			}else{
				resume(inputParams[1]);
			}
		} else if (strcmp(inputParams[0], "setPriority") == 0 &&isStringNumeric(inputParams[2])) {
          	if (strlen(inputParams[1]) < 8) {
				serial_println("The name is not long enough, it must be more than 8 characters long.");
			} else {
				setPriority(inputParams[1], atoi(inputParams[2]));
			}
		} else if (strcmp(inputParams[0], "showPCB") == 0) {
        	   	if (strlen(inputParams[1]) < 8) {
				serial_println("The name is not long enough, it must be more than 8 characters long.");
			}else{
				showPCB(inputParams[1]);
			}
		} else if (strcmp(inputParams[0], "showBlocked") == 0) {
        	   	showBlocked();
		} else if (strcmp(inputParams[0], "loadr3") == 0) {
			loadr3();
		} else if (strcmp(inputParams[0], "showReady") == 0) {
  			showReady();
		} else if (strcmp(inputParams[0], "showAll") == 0) {
        		showAll();
//		} else if (strcmp(inputParams[0], "createPCB") == 0) {
//			int classs = 0;
//			int priority = 0;
//			if (strlen(inputParams[1]) < 8) {
//				serial_println("The name is not long enough, it must be more than 8 characters long.");
//			} else if (!isStringNumeric(inputParams[2]) || !isStringNumeric(inputParams[3])) {
//				serial_println("Invalid input, class and priority must be integers.");
//			}else if ((classs = atoi(inputParams[2])) != 0 && classs != 1) {
//				printf("Invalid class of %d, must be either 0 for system process, or 1 for application process.", classs);
//			} else if ((priority = atoi(inputParams[3])) < 0 || priority > 9) {
//				serial_println("Invalid priority, must be in the range 0-9.");
//			} else {
//				createPCB(inputParams[1], classs, priority);
//			}
//		} else if (strcmp(inputParams[0], "deletePCB") == 0) {
//			if (strlen(inputParams[1]) < 8) {
//				serial_println("The name is not long enough, it must be more than 8 characters long.");
//			} else {
//				deletePCB(inputParams[1]);
//			}
//		} else if (strcmp(inputParams[0], "blockPCB") == 0) {
//			if (strlen(inputParams[1]) < 8) {
//				serial_println("The name is not long enough, it must be more than 8 characters long.");
//			} else {
//				blockPCB(inputParams[1]);
//			}
//		} else if (strcmp(inputParams[0], "unblockPCB") == 0) {
//			if (strlen(inputParams[1]) < 8) {
//				serial_println("The name is not long enough, it must be more than 8 characters long.");
//			} else {
//				unblockPCB(inputParams[1]);
//			}
		} else if (strcmp(inputParams[0], "resumeAll") == 0) {
			resumeAll();
//		} else if (strcmp(inputParams[0], "initHeap") == 0) {
//          if(initBool == 0)
//          {
//              int heapSize = atoi(inputParams[1]);
//              if (heapSize == 0) {
//                  serial_println("Heap size must be a number larger than 0.");
//              } else {
//                  init_heap(heapSize);
//                  initBool = 1;
//                  serial_println("Heap initialized");
//              }
//          }
//          else
//          {
//              serial_println("Heap has already been initialized");
//          }
//		} else if (strcmp(inputParams[0], "allocMem") == 0) {
//			int memSize = atoi(inputParams[1]);
//			if (memSize == 0) {
//				serial_println("Memory size must be a number larger than 0.");
//			} else {
//				alloc_mem(memSize);
//			}
//		} else if (strcmp(inputParams[0], "freeMem") == 0) {
//			free_mem((unsigned char*) atoi(inputParams[1]));
//		} else if (strcmp(inputParams[0], "isEmpty") == 0) {
//			if(is_heap_empty())
//            {
//                serial_println("True");
//            }
//            else
//            {
//                serial_println("False");
//            }
		} else if (strcmp(inputParams[0], "showFreeMem") == 0) {
			show_free_mem();
		} else if (strcmp(inputParams[0], "showAllocMem") == 0) {
			show_alloc_mem();
		} else {
			serial_println("Invalid syntax, try again noob.");
		}
	}

	return 0;
}
