// Name: [Your Full Name]
// ID: [Your Student ID]
// Task: FileExplorer

#include "FileExplorer.h"
#include <iostream>

namespace {
FileNode *makeNode(const std::string &name, bool isDirectory) {
  return new FileNode{name, isDirectory, nullptr, nullptr};
}

FileNode *findChild(FileNode *parent, const std::string &name) {
  if (!parent || !parent->isDirectory)
    return nullptr;
  for (FileNode *child = parent->firstChild; child;
       child = child->nextSibling) {
    if (child->name == name)
      return child;
  }
  return nullptr;
}

// All parent directories must already exist.
bool createEntry(FileNode *root, const std::string &path, bool directory) {
  if (!root || !root->isDirectory || path.empty())
    return false;
  if (!directory && path.back() == '/')
    return false;
  FileNode *current = root;
  std::size_t pos = 0;
  while (pos < path.size()) {
    while (pos < path.size() && path[pos] == '/')
      ++pos;
    if (pos == path.size())
      break;
    std::size_t end = path.find('/', pos);
    if (end == std::string::npos)
      end = path.size();
    std::string name = path.substr(pos, end - pos);
    if (name == "." || name == "..")
      return false;
    std::size_t next = end;
    while (next < path.size() && path[next] == '/')
      ++next;
    bool last = next == path.size();
    FileNode *child = findChild(current, name);
    if (last) {
      if (child)
        return false;
      FileNode **link = &current->firstChild;
      while (*link)
        link = &(*link)->nextSibling;
      *link = makeNode(name, directory);
      return true;
    }
    if (!child || !child->isDirectory)
      return false;
    current = child;
    pos = next;
  }
  return false;
}

void printChildren(const FileNode *node, std::size_t depth) {
  if (!node)
    return;
  for (const FileNode *child = node->firstChild; child;
       child = child->nextSibling) {
    std::cout << std::string(depth * 2, ' ') << child->name;
    if (child->isDirectory)
      std::cout << '/';
    std::cout << '\n';
    if (child->isDirectory)
      printChildren(child, depth + 1);
  }
}

void deleteSubtree(FileNode *node) {
  if (!node)
    return;
  FileNode *child = node->firstChild;
  while (child) {
    FileNode *next = child->nextSibling;
    deleteSubtree(child);
    child = next;
  }
  delete node;
}
} // namespace

FileNode *createRoot() { return makeNode("/", true); }

bool mkdir(FileNode *root, const std::string &path) {
  return createEntry(root, path, true);
}

bool touch(FileNode *root, const std::string &path) {
  return createEntry(root, path, false);
}

void printTree(const FileNode *root) {
  if (!root)
    return;
  std::cout << root->name << '\n';
  printChildren(root, 1);
}

void destroyTree(FileNode *&root) {
  deleteSubtree(root);
  root = nullptr;
}
