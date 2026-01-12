#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/jiffies.h>

MODULE_LICENSE("GPL");

// prilikom učitavanja modula. 
int ucitavanje(void) {
	printk(KERN_INFO "Ucitavam jezgreni modul \n");
	printk(KERN_INFO "%lu\n", jiffies / HZ);
	return 0;
}

// prilikom uklanjanja modula. 
void brisanje(void) {
	printk(KERN_INFO "Uklanjanje jezgrenog modula \n");
	printk(KERN_INFO "%lu %d\n", jiffies / HZ, HZ);
}

// Makro za registraciju modula.
module_init(ucitavanje);
module_exit(brisanje);
