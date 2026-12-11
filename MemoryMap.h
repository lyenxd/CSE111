#ifndef MEMORYMAP_H
#define MEMORYMAP_H

#include "AppManager.h" // important to read AppNode and MAX_RAM

// Calculates remaining free RAM
int getFreeRAM(AppNode *head);

// Prints Total RAM, Used RAM, Free RAM
void displayMemoryMap(AppNode *head);

#endif
