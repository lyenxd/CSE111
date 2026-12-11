#ifndef PRINTSPOOLER_H
#define PRINTSPOOLER_H

#include <string>
using namespace std;

// 1. Single Print Job Node
struct PrintJobNode {
  int jobId;           // Unique job ID
  string documentName; // File name
  int pageCount;       // Number of pages to print
  PrintJobNode *next;
};

// 2. FIFO Print Queue Wrapper
struct PrintQueue {
  PrintJobNode *front = nullptr; // Next job to be printed
  PrintJobNode *rear = nullptr;  // Most recently added job
  int count = 0;                 // Total jobs waiting in queue
};

// 3. Core Functions
void addPrintJob(PrintQueue &pq, int jobId, string documentName,
                 int pageCount);           // Enqueue
void processNextPrintJob(PrintQueue &pq);  // Dequeue & print
void viewPrintQueue(const PrintQueue &pq); // Display waiting jobs
void clearPrintQueue(PrintQueue &pq);      // Safely free all memory

#endif
