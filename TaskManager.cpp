#include "TaskManager.h"
#include <iomanip>
#include <iostream>
using namespace std;

static int findIndexById(const TaskList &list, int id) {
  for (int i = 0; i < list.count; i++)
    if (list.data[i].id == id)
      return i;
  return -1;
}

// ---------------- Core ----------------

bool addTask(TaskList &list, int id, string name, int priority, int ramUsage,
             int burstTime) {
  if (list.count >= MAX_TASKS) {
    cout << "Task list is full!\n";
    return false;
  }
  if (findIndexById(list, id) != -1) {
    cout << "Task ID already exists!\n";
    return false;
  }
  list.data[list.count++] = {id, name, priority, ramUsage, burstTime, "Ready"};
  return true;
}

bool addTaskFromApp(TaskList &list, const App &app, int burstTime) {
  return addTask(list, app.id, app.pkgName, app.priority, app.ramUsage,
                 burstTime);
}

bool removeTask(TaskList &list, int id) {
  int idx = findIndexById(list, id);
  if (idx == -1) {
    cout << "Task not found!\n";
    return false;
  }
  for (int i = idx; i < list.count - 1; i++) // shift left
    list.data[i] = list.data[i + 1];
  list.count--;
  return true;
}

bool setTaskStatus(TaskList &list, int id, string status) {
  int idx = findIndexById(list, id);
  if (idx == -1) {
    cout << "Task not found!\n";
    return false;
  }
  list.data[idx].status = status;
  return true;
}

bool killTask(TaskList &list, int id) {
  return setTaskStatus(list, id, "Terminated");
}

// ---------------- Sorting ----------------

// Bubble Sort (Lecture 3): priority 1 (High) first
void sortByPriority(TaskList &list) {
  for (int i = 0; i < list.count - 1; i++) {
    for (int j = 0; j < list.count - i - 1; j++) {
      if (list.data[j].priority > list.data[j + 1].priority) {
        Task temp = list.data[j];
        list.data[j] = list.data[j + 1];
        list.data[j + 1] = temp; // swapping
      }
    }
  }
}

// Bubble Sort: A-Z (same logic as Lecture 3, compares strings instead of ints)
void sortByName(TaskList &list) {
  for (int i = 0; i < list.count - 1; i++) {
    for (int j = 0; j < list.count - i - 1; j++) {
      if (list.data[j].name > list.data[j + 1].name) {
        Task temp = list.data[j];
        list.data[j] = list.data[j + 1];
        list.data[j + 1] = temp; // swapping
      }
    }
  }
}

// Insertion Sort (Lecture 3): shortest burst time first
void sortByBurstTime(TaskList &list) {
  for (int i = 1; i < list.count; i++) {
    Task key = list.data[i];
    int j = i - 1;
    while (j >= 0 && list.data[j].burstTime > key.burstTime) {
      list.data[j + 1] = list.data[j];
      j--;
    }
    list.data[j + 1] = key;
  }
}

// Insertion Sort (Lecture 3): by id
void sortById(TaskList &list) {
  for (int i = 1; i < list.count; i++) {
    Task key = list.data[i];
    int j = i - 1;
    while (j >= 0 && list.data[j].id > key.id) {
      list.data[j + 1] = list.data[j];
      j--;
    }
    list.data[j + 1] = key;
  }
}

// ---------------- Searching (Linear & Binary, Lecture 3) ----------------

int linearSearchByName(const TaskList &list, string name) {
  for (int i = 0; i < list.count; i++)
    if (list.data[i].name == name)
      return i;
  return -1;
}

int binarySearchById(TaskList &list, int id) {
  sortById(list); // binary search needs a sorted array
  int low = 0, high = list.count - 1;
  while (low <= high) {
    int mid = (low + high) / 2;
    if (list.data[mid].id == id)
      return mid;
    if (list.data[mid].id < id)
      low = mid + 1;
    else
      high = mid - 1;
  }
  return -1;
}

// ---------------- Info / Display ----------------

int getTotalTasksRAM(const TaskList &list) {
  int total = 0;
  for (int i = 0; i < list.count; i++)
    if (list.data[i].status != "Terminated")
      total += list.data[i].ramUsage;
  return total;
}

void displayTasks(const TaskList &list) {
  if (list.count == 0) {
    cout << "No tasks.\n";
    return;
  }
  cout << left << setw(6) << "ID" << setw(16) << "Name" << setw(10)
       << "Priority" << setw(8) << "RAM" << setw(8) << "Burst" << "Status\n";
  cout << string(58, '-') << "\n";
  for (int i = 0; i < list.count; i++) {
    const Task &t = list.data[i];
    cout << left << setw(6) << t.id << setw(16) << t.name << setw(10)
         << t.priority << setw(8) << t.ramUsage << setw(8) << t.burstTime
         << t.status << "\n";
  }
}
