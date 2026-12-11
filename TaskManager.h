#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include "AppManager.h" // Needed for App and AppNode

// 1. Sorting Functions
void sortByRAM(App arr[],
               int count); // Sort highest RAM to lowest RAM (Descending)
void sortByPriority(
    App arr[],
    int count); // Sort highest priority (1) to lowest (3) (Ascending)
void sortByPkgName(App arr[],
                   int count); // Sort alphabetically A -> Z (Ascending)

// 2. Main Task Manager Runner
void showTaskManager(AppNode *head, int sortOption);

#endif
