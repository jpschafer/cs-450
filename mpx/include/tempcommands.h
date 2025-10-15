#ifndef CS_450_tempcommands_H
#define CS_450_tempcommands_H

#include <string.h>
#include <system.h>
#include <queue.h>
#include <queues.h>
#include <pcb.h>
#include "../modules/mpx_supt.h"

void createPCB(char *pcbName, int classs, int priority);
void deletePCB(char *pcbName);
void blockPCB(char *pcbName);
void unblockPCB(char *pcbName);
void yield();
void resumeAll();

#endif
