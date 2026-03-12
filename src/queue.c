#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

int empty(struct queue_t * q) {
        if (q == NULL) return 1;
	return (q->size == 0);
}

void enqueue(struct queue_t * q, struct pcb_t * proc) {
        /* TODO: put a new process to queue [q] */
        if (q->size == MAX_QUEUE_SIZE) {
                printf("Queue full, can't enqueue PID %d\n", proc->pid);
                return;
        }
        q->proc[q->size] = proc;    // put new process at end
        q->size++;
}

struct pcb_t * dequeue(struct queue_t * q) {
        /* TODO: return a pcb whose prioprity is the highest
         * in the queue [q] and remember to remove it from q
         * */
        if (q->size == 0) return NULL;  // Empty queue
    
        // Find index of the highest priority process (lowest prio number)
        int best_index = 0;
        uint32_t best_prio = q->proc[0]->prio;
        for (int i = 1; i < q->size; ++i) {
                if (q->proc[i]->prio < best_prio) {
                        best_prio = q->proc[i]->prio;
                        best_index = i;
                }
        }
    
        struct pcb_t * chosen_proc = q->proc[best_index];
    
        // Shift elements down in the array
        for (int j = best_index; j < q->size - 1; ++j) {
                q->proc[j] = q->proc[j+1];
        }
        q->proc[q->size-1] = NULL;
        q->size--;
        return chosen_proc;
}

