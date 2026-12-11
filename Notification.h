#ifndef NOTIFICATIONS_H
#define NOTIFICATIONS_H

#include <string>
using namespace std;

// 1. Single Notification Node
struct NotifNode {
  int id;           // Notification ID
  string appSource; // Which app sent it
  string message;   // The notification text
  NotifNode *next;
};

// 2. FIFO Queue
struct NotifQueue {
  NotifNode *front = nullptr; // Oldest notification
  NotifNode *rear = nullptr;  // Newest notification
  int count = 0;              // Total unread notifications
};

// 3. Core Functions
void addNotification(NotifQueue &q, int id, string appSource,
                     string message);           // Enqueue
void readNextNotification(NotifQueue &q);       // Dequeue & print
void viewAllNotifications(const NotifQueue &q); // Display without removing
void clearNotifications(NotifQueue &q);         // Delete all nodes safely

#endif
