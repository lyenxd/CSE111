#ifndef NOTEPADUNDO_H
#define NOTEPADUNDO_H

#include <string>
using namespace std;

// 1. Stack Node for a single line of text
struct LineNode {
  int lineNumber; // Line index
  string text;    // Content of the line
  LineNode *next;
};

// 2. Core Stack Operations
void typeLine(LineNode *&top,
              string text);        // Push a new line onto the top of the stack
void undoLastLine(LineNode *&top); // Pop and delete the most recent line
void displayDocument(LineNode *top); // Show all typed lines
void clearDocument(LineNode *&top);  // Free all nodes safely

#endif
