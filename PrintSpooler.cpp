#include <iostream>
#include <string>
using namespace std;

const int MAX = 10; // max number of jobs in the queue

struct Job {
  int id;
  string fileName;
  int pages;
};

Job queueArr[MAX];
int front = 0;
int rear = -1;
int count = 0;

bool isEmpty() { return count == 0; }

bool isFull() { return count == MAX; }

// add job at the end
void addJob(Job j) {
  if (isFull()) {
    cout << "Queue is full!" << endl;
    return;
  }
  rear = (rear + 1) % MAX;
  queueArr[rear] = j;
  count++;
  cout << "Job added: " << j.fileName << endl;
}

// print (remove) the first job
void printJob() {
  if (isEmpty()) {
    cout << "No jobs to print." << endl;
    return;
  }
  Job j = queueArr[front];
  front = (front + 1) % MAX;
  count--;
  cout << "Printing " << j.fileName << " (" << j.pages << " pages)..." << endl;
  cout << "Done." << endl;
}

// show all waiting jobs
void showQueue() {
  if (isEmpty()) {
    cout << "Queue is empty." << endl;
    return;
  }
  cout << "ID\tFile\t\tPages" << endl;
  for (int i = 0; i < count; i++) {
    int index = (front + i) % MAX;
    cout << queueArr[index].id << "\t" << queueArr[index].fileName << "\t\t"
         << queueArr[index].pages << endl;
  }
}

int main() {
  int choice;
  int nextId = 1;

  do {
    cout << "\n--- Print Spooler ---" << endl;
    cout << "1. Add job" << endl;
    cout << "2. Print next job" << endl;
    cout << "3. Show queue" << endl;
    cout << "4. Exit" << endl;
    cout << "Choice: ";
    cin >> choice;

    if (choice == 1) {
      Job j;
      j.id = nextId;
      cout << "File name: ";
      cin >> j.fileName;
      cout << "Pages: ";
      cin >> j.pages;
      addJob(j);
      nextId++;
    } else if (choice == 2) {
      printJob();
    } else if (choice == 3) {
      showQueue();
    } else if (choice == 4) {
      cout << "Bye!" << endl;
    } else {
      cout << "Wrong choice." << endl;
    }

  } while (choice != 4);

  return 0;
}
