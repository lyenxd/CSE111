#include "Notification.h"
#include <iostream>
using namespace std;

// Enqueue: add a new notification at the rear of the queue (O(1)).
void addNotification(NotifQueue &q, int id, string appSource, string message) {
  NotifNode *node = new NotifNode;
  node->id = id;
  node->appSource = appSource;
  node->message = message;
  node->next = nullptr;

  if (q.rear == nullptr) {
    q.front = node;
    q.rear = node;
  } else {
    q.rear->next = node;
    q.rear = node;
  }
  q.count++;

  cout << "[Notifications] New notification added (ID " << id << ") from "
       << appSource << ".\n";
}

// Dequeue: remove the oldest notification from the front and print it.
void readNextNotification(NotifQueue &q) {
  if (q.front == nullptr) {
    cout << "[Notifications] No unread notifications.\n";
    return;
  }

  NotifNode *node = q.front;
  cout << "--- Reading Notification ---\n"
       << "ID     : " << node->id << "\n"
       << "From   : " << node->appSource << "\n"
       << "Message: " << node->message << "\n"
       << "----------------------------\n";

  q.front = node->next;
  if (q.front == nullptr) { // queue is now empty
    q.rear = nullptr;
  }
  delete node;
  q.count--;

  cout << "Unread remaining: " << q.count << "\n";
}

// Display every notification from oldest to newest without removing any.
void viewAllNotifications(const NotifQueue &q) {
  if (q.front == nullptr) {
    cout << "[Notifications] No unread notifications.\n";
    return;
  }

  cout << "=== Unread Notifications (" << q.count << ") ===\n";
  int position = 1;
  for (NotifNode *cur = q.front; cur != nullptr; cur = cur->next) {
    cout << position++ << ". [ID " << cur->id << "] " << cur->appSource << ": "
         << cur->message << "\n";
  }
  cout << "=================================\n";
}

// Delete every node so no memory is leaked, then reset the queue.
void clearNotifications(NotifQueue &q) {
  if (q.front == nullptr) {
    cout << "[Notifications] Queue is already empty.\n";
    return;
  }

  int removed = q.count;
  while (q.front != nullptr) {
    NotifNode *temp = q.front;
    q.front = q.front->next;
    delete temp;
  }
  q.rear = nullptr;
  q.count = 0;

  cout << "[Notifications] Cleared " << removed << " notification(s).\n";
}
