# CS111 Final Project: Mini-OS Simulator (C++)

## Project Rules

1. **No STL Containers:** Do not use C++ Standard Template Library containers (`std::vector`, `std::list`, `std::stack`, `std::queue`). Implement all data structures manually using pointers, structs, or arrays.
    
2. **One Member, One File:** Each team member is responsible for implementing exactly one `.cpp` module (plus its matching `.h` header file, if needed).
    
3. **Thorough Testing:** Test all edge cases (e.g., empty lists/queues/stacks, exceeding RAM limits, invalid inputs) before submitting your code.
    

## Task Assignments & Module Specifications

|        |                       |                              |                                                                                               |
| ------ | --------------------- | ---------------------------- | --------------------------------------------------------------------------------------------- |
| **#**  | **Module File**       | **Data Structure / Concept** | **Core Requirements**                                                                         |
| **1**  | `AppManager.cpp`      | Linked List                  | Install and uninstall apps while enforcing a **1024 MB** maximum RAM limit.                   |
| **2**  | `MemoryMap.cpp`       | Linked List                  | Display total and free RAM alongside an ASCII memory usage bar.                               |
| **3**  | `Notifications.cpp`   | Queue (FIFO)                 | Add notifications, read the next notification, view all, and clear the queue.                 |
| **4**  | `PrintSpooler.cpp`    | Queue (FIFO)                 | Add print jobs (with page count) and process the next job in line.                            |
| **5**  | `Browser.cpp`         | Two Stacks (Back / Forward)  | Visit a URL, navigate back, navigate forward, and view browsing history.                      |
| **6**  | `NotepadUndo.cpp`     | Stack (LIFO)                 | Type/append lines of text and undo (pop) the most recent line.                                |
| **7**  | `FileExplorer.cpp`    | Recursion (Tree)             | Create nested folders (`mkdir`) and files (`touch`), and display hierarchy via `printTree()`. |
| **8**  | `FileSearchTools.cpp` | Recursion (Tree)             | Implement recursive `searchFile()`, `countFiles()`, and `deleteAll()` functions.              |
| **9**  | `TaskManager.cpp`     | Sorting & Arrays             | Copy active apps into an array and sort by RAM, priority, or name (Selection or Bubble Sort). |
| **10** | `main.cpp`            | Kernel & Main UI             | Handle boot screen, login (`admin` / `1234`), live status bar, and main menu loop.            |

## Submission Guidelines

### Option A: GitHub (Recommended)

- Push your work to the shared team repository so progress is organized and traceable.
    
- Use clear commit messages that include your task name (e.g., `Add AppManager linked list logic`).

### Option B: Direct File Submission (If not using GitHub)

1. Ensure your `.cpp` file compiles without errors before submitting.
    
2. Name your file after your assigned task (e.g., `AppManager.cpp`, `Browser.cpp`).
    
3. Add a header comment at the very top of your file containing your **Full Name**, **Student ID**, and **Assigned Task** so your contribution can be verified in the final report:

    ```
    // Name: [Your Full Name]
    // ID: [Your Student ID]
    // Task: [Task Name, e.g., AppManager]
    ```


### Deliverables Checklist

- `AppManager.cpp`
    
- `MemoryMap.cpp`
    
- `Notifications.cpp`
    
- `PrintSpooler.cpp`
    
- `Browser.cpp`
    
- `NotepadUndo.cpp`
    
- `FileExplorer.cpp`
    
- `FileSearchTools.cpp`
    
- `TaskManager.cpp`
    
- `main.cpp` _(plus any shared `.h` header files used to connect the modules)


>> Once everyone selects their task, I will share the header files (`.h`) along with a simple guide explaining what they are and how to use them in your code.

### Simple Breakdown: What is a Header File & How Do You Use It?

- **What it is:** Think of a header file (`.h`) as a **contract** or **table of contents**. It lists the function names and data structures your code provides, without showing the actual code inside.
    
- **Why we use it:** It lets all 10 team members connect their separate `.cpp` files together without getting compiler errors.
    
- **How to use it (3 simple steps):**
    
    1. **Download** the `.h` files into the exact same folder as your `.cpp` file.
        
    2. **Add `#include "FileName.h"`** at the top of your `.cpp` file (for example, `#include "AppManager.h"`).
        
    3. **Write your code** using the exact function names and structs listed inside that header file.p
