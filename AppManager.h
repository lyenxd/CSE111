#ifndef APPMANAGER_H
#define APPMANAGER_H

#include <string>
using namespace std;

const int MAX_RAM = 1024;

// 1. App Data Structure
struct App {
  int id;         // ID for easy searching
  string pkgName; // Package or app name
  int ramUsage;   // RAM used in MB
  int priority;   // Priority level (1 = High, 2 = Medium, 3 = Low)
};

// 2. Singly Linked List Node
struct AppNode {
  App data;
  AppNode *next;
};

// 3. Core Functions
bool installApp(AppNode *&head, int id, string pkgName, int ramUsage,
                int priority);
bool uninstallApp(AppNode *&head, int id); // Uninstall using ID
AppNode *
findAppById(AppNode *head,
            int id); // Returns pointer to node, or nullptr if not found

int getTotalUsedRAM(AppNode *head);
int getAppCount(AppNode *head);
void displayRunningApps(AppNode *head);

#endif
