#ifndef BROWSER_H
#define BROWSER_H

#include <string>
using namespace std;

// 1. Stack Node for URLs
struct UrlNode {
  string url;
  UrlNode *next;
};

// 2. Browser State (Holds current page + two stacks)
struct BrowserState {
  string currentUrl = "https://google.com"; // Active page
  UrlNode *backStack = nullptr;             // Top of Back stack
  UrlNode *forwardStack = nullptr;          // Top of Forward stack
};

// 3. Core Browser Operations
void visitUrl(BrowserState &browser,
              string newUrl); // Push current to backStack, clear forwardStack
void goBack(
    BrowserState &browser); // Push current to forwardStack, pop from backStack
void goForward(
    BrowserState &browser); // Push current to backStack, pop from forwardStack
void viewBrowserHistory(
    const BrowserState
        &browser); // Display current page, back stack, and forward stack
void clearBrowserStacks(BrowserState &browser); // Free all allocated nodes

#endif
