#ifndef CS_450_QUEUE_H
#define CS_450_QUEUE_H

#include <system.h>
#include <pcb.h>
#include "../modules/mpx_supt.h"

typedef struct queue {
    struct node *head;
    struct node *last;
    int count;
} queue;

typedef struct node {
    struct pcb *val;
    struct node *next;
    struct node *prev;
    int priority;
} node;

queue create_queue();
node insert(queue* q, struct pcb* val);
node priority_insert(queue* q, struct pcb* val);
struct pcb* remove_pcb(queue *q, char *pcb_name);
struct pcb* find_pcb(queue *q, char *pcb_name);
struct pcb* pop_pcb();
int isEmpty(queue *q);

#endif //CS_450_QUEUE_H
