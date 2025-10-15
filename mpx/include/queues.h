#ifndef CS_450_QUEUES_H
#define CS_450_QUEUES_H

#include <system.h>
#include <pcb.h>
#include <queue.h>
#include "../modules/mpx_supt.h"
#include <string.h>
#include "core/serial.h"

struct queue ready_queue;
struct queue blocked_queue;

void printReadyQueue();
void printBlockedQueue();
void printBothQueues();

#endif //CS_450_QUEUE_H
