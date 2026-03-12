/*
 * Copyright (C) 2025 pdnguyen of HCMC University of Technology VNU-HCM
 */

/* Sierra release
 * Source Code License Grant: The authors hereby grant to Licensee
 * personal permission to use and modify the Licensed Source Code
 * for the sole purpose of studying while attending the course CO2018.
 */

#include "common.h"
#include "syscall.h"
#include "stdio.h"
#include "libmem.h"
#include "queue.h"
#include "stdlib.h"
#include "string.h"
#include <stdint.h>

int __sys_killall(struct pcb_t *caller, struct sc_regs* regs)
{
    char proc_name[100];
    uint32_t data;

    //hardcode for demo only
    uint32_t memrg = regs->a1;
    
    /* TODO: Get name of the target proc */
    //proc_name = libread..
    int i = 0;
    data = 0;
    while((int)data != -1){
        libread(caller, memrg, i, &data);
        proc_name[i]= data;
        if((int)data == -1) proc_name[i]='\0';
        i++;
    }
    printf("The procname retrieved from memregion_id %d is \"%s\"\n", memrg, proc_name);

    /* TODO: Traverse proclist to terminate the proc
     *       stcmp to check the process match proc_name
     */
    //caller->running_list
    //caller->mlq_ready_queu

    /* TODO Maching and terminating 
     *       all processes with given
     *        name in var proc_name
     */

    // kill in running_list queue
    // for (int j = 0; j < caller->running_list->size; j++)
    // {
    //     struct pcb_t *proc = caller->running_list->proc[j];
    //     if (proc && strcmp(proc->path, proc_name) == 0)
    //         caller->running_list->proc[j] = NULL;
    // }

    // kill in mlq_ready_queue
#ifdef MLQ_SCHED
    struct queue_t *ready_q_array = caller->mlq_ready_queue;
    for (int p = 0; p < MAX_PRIO; p++)
    {
        struct queue_t *q = &ready_q_array[p];
        for (int h = 0; h < q->size; h++)
        {
            struct pcb_t *proc = q->proc[h];
            char name[100];
            strcpy(name, proc->path+11);
            strcat(name,"\0");
            if (proc && strcmp(name, proc_name) == 0)
            {
                free(q->proc[h]);
                for (int k = h; k<q->size-1; k++) 
                    q->proc[k] = q->proc[k+1];

                q->size--;
            }
                
        }

    }
    printf("Kill all process with %s name\n", proc_name);
   
#endif


    return 0; 
}
