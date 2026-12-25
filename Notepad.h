
#ifndef NOTEPADUNDO_H
#define NOTEPADUNDO_H

#include <string>
using namespace std;

// 1. Stack Node for a single line of text
struct LineNode {
    int lineNumber; // Line number
    string text;    // Line content
    LineNode *next; // Pointer to the next node
};

// 2. Notepad Undo Stack
class NotepadUndo {
private:
    LineNode *top; // Pointer to the top of the stack

    void displayInOrder(LineNode *node) const; // Display lines in order

public:
    NotepadUndo();  // Initialize the stack
    ~NotepadUndo(); // Clear the stack when destroyed

    void typeLine(string text); // Push a new line
    bool undoLastLine(string &undonetext); // Pop the last line
    bool retrieveLastLine(string &text) const; // Get the last line
    bool isEmpty() const; // Check if the stack is empty
    void displayDocument() const; // Display all lines
    void clearDocument(); // Delete all nodes
};

#endif
