#include <iostream>
#include <limits>
#include <string>
using namespace std;

struct App {
  int id;
  string name;
  int size;
  bool running;
  App *next;
};

class AppManager {
  App *head = nullptr;
  int nextId = 1;

  App *find(int id) const {
    for (App *p = head; p != nullptr; p = p->next)
      if (p->id == id)
        return p;
    return nullptr;
  }

public:
  AppManager() = default;
  AppManager(const AppManager &) = delete;
  AppManager &operator=(const AppManager &) = delete;

  ~AppManager() {
    while (head != nullptr) {
      App *temp = head;
      head = head->next;
      delete temp;
    }
  }

  void install(const string &name, int size) {
    App *node = new App{nextId++, name, size, false, nullptr};
    App **link = &head;
    while (*link != nullptr)
      link = &(*link)->next;
    *link = node;
    cout << name << " installed with ID " << node->id << "\n";
  }

  void uninstall(int id) {
    App **link = &head;
    while (*link != nullptr && (*link)->id != id)
      link = &(*link)->next;
    if (*link == nullptr) {
      cout << "App not found\n";
      return;
    }
    if ((*link)->running) {
      cout << "Close the app first\n";
      return;
    }
    App *temp = *link;
    *link = temp->next;
    cout << temp->name << " uninstalled\n";
    delete temp;
  }

  void setRunning(int id, bool state) {
    App *p = find(id);
    if (p == nullptr) {
      cout << "App not found\n";
      return;
    }
    if (p->running == state) {
      cout << p->name
           << (state ? " is already open\n" : " is already closed\n");
      return;
    }
    p->running = state;
    cout << p->name << (state ? " opened\n" : " closed\n");
  }

  void search(const string &name) const {
    for (App *p = head; p != nullptr; p = p->next)
      if (p->name == name) {
        print(p);
        return;
      }
    cout << "App not found\n";
  }

  void print(const App *p) const {
    cout << p->id << " | " << p->name << " | " << p->size << " MB | "
         << (p->running ? "Running" : "Closed") << "\n";
  }

  void display() const {
    if (head == nullptr) {
      cout << "No apps installed\n";
      return;
    }
    for (App *p = head; p != nullptr; p = p->next)
      print(p);
  }
};

int readInt(const string &prompt) {
  int x;
  cout << prompt;
  while (!(cin >> x)) {
    if (cin.eof())
      return 0;
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter a number: ";
  }
  return x;
}

string readName() {
  string name;
  cout << "App name: ";
  getline(cin >> ws, name);
  return name;
}

int main() {
  AppManager manager;
  int choice;
  do {
    cout << "\n=== App Manager ===\n"
         << "1. Install\n2. Uninstall\n3. Open\n4. Close\n"
         << "5. Search\n6. Show all\n0. Exit\n";
    choice = readInt("Choice: ");
    switch (choice) {
    case 1: {
      string name = readName();
      int size = readInt("Size (MB): ");
      manager.install(name, size);
      break;
    }
    case 2:
      manager.uninstall(readInt("App ID: "));
      break;
    case 3:
      manager.setRunning(readInt("App ID: "), true);
      break;
    case 4:
      manager.setRunning(readInt("App ID: "), false);
      break;
    case 5:
      manager.search(readName());
      break;
    case 6:
      manager.display();
      brea
