#ifndef CS_450_permcommands_H
#define CS_450_permcommands_H

#include <string.h>
#include <system.h>
#include <queue.h>
#include <queues.h>
#include <pcb.h>
#include "../modules/mpx_supt.h"

void suspendPCB(char* pcbName);
void resume(char* pcbName);
void setPriority(char* pcbName,int newPriority);
void showPCB(char* pcbName);
void showBlocked();
void showReady();
void showAll();
void loadr3();

#endif //CS_450_permcommands_H
