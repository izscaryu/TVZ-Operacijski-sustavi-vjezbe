#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/sched/signal.h>

MODULE_LICENSE("GPL");

// prilikom učitavanja modula.
int ucitavanje(void) {
    struct task_struct* task = NULL; // zbog for petlje
    int task_count = 0;

    for_each_process(task) {
        printk(KERN_INFO "Task: %s %d\n", task->comm, task->pid);
        if (task->parent) {
            printk(KERN_INFO "Parent: %s %d\n\n", task->parent->comm, task->parent->pid);
        }
        else {
            printk(KERN_INFO "Parent: (none) 0\n\n");
        }

        task_count++;
    }

    printk(KERN_INFO "Broj task-a: %d\n", task_count);
    return 0;
}

// prilikom uklanjanja modula. 
void brisanje(void) {
    
}

// Makro za registraciju modula. 
module_init(ucitavanje);
module_exit(brisanje);