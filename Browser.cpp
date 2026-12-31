#include <iostream>
#include <string>
using namespace std;

class Stack {
private:
  struct Node {
    string data;
    Node *next;

    Node(string value) {
      data = value;
      next = nullptr;
    }
  };

  Node *topNode;

public:
  Stack() { topNode = nullptr; }

  void push(string value) {
    Node *newNode = new Node(value);
    newNode->next = topNode;
    topNode = newNode;
  }

  string pop() {
    if (empty()) {
      return "";
    }

    Node *temp = topNode;
    string value = temp->data;

    topNode = topNode->next;
    delete temp;

    return value;
  }

  string top() {
    if (empty()) {
      return "";
    }

    return topNode->data;
  }

  bool empty() { return topNode == nullptr; }

  void clear() {
    while (!empty()) {
      pop();
    }
  }

  ~Stack() { clear(); }
};

class Browser {
private:
  Stack backStack;
  Stack forwardStack;
  string currentPage;

public:
  Browser() { currentPage = "Home"; }

  void visitPage(string page) {
    backStack.push(currentPage);

    currentPage = page;

    forwardStack.clear();

    cout << "Visited: " << currentPage << endl;
  }

  void goBack() {
    if (backStack.empty()) {
      cout << "No previous page available!" << endl;
      return;
    }

    forwardStack.push(currentPage);

    currentPage = backStack.pop();

    cout << "Current Page: " << currentPage << endl;
  }

  void goForward() {
    if (forwardStack.empty()) {
      cout << "No next page available!" << endl;
      return;
    }

    backStack.push(currentPage);

    currentPage = forwardStack.pop();

    cout << "Current Page: " << currentPage << endl;
  }

  void showCurrentPage() { cout << "Current Page: " << currentPage << endl; }
};

int main() {
  Browser browser;

  int choice;
  string page;

  do {
    cout << "\n===== Browser Simulation =====" << endl;
    cout << "1. Visit New Page" << endl;
    cout << "2. Go Back" << endl;
    cout << "3. Go Forward" << endl;
    cout << "4. Show Current Page" << endl;
    cout << "5. Exit" << endl;

    cout << "Enter your choice: ";
    cin >> choice;

    switch (choice) {
    case 1:
      cout << "Enter page name: ";
      cin >> page;
      browser.visitPage(page);
      break;

    case 2:
      browser.goBack();
      break;

    case 3:
      browser.goForward();
      break;

    case 4:
      browser.showCurrentPage();
      break;

    case 5:
      cout << "Browser closed." << endl;
      break;

    default:
      cout << "Invalid choice!" << endl;
    }

  } while (choice != 5);

  return 0;
}
