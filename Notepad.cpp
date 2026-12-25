#include <iostream>
#include "Notepad.h"

using namespace std;

NotepadUndo::NotepadUndo(){
    top=0;
}

NotepadUndo::~NotepadUndo(){
    clearDocument();
}

bool NotepadUndo::isEmpty() const{
    return top==0;
}
void NotepadUndo::typeLine(string text){
    LineNode *newNode =new LineNode;
    
    if(top==0){
        newNode->lineNumber=1;
    }
    else{
        newNode->lineNumber=top->lineNumber+1;
    }
    newNode->text=text;
    newNode->next=top;
    top=newNode;
}

bool NotepadUndo::undoLastLine(string &undonetext){
    if(isEmpty()){
        return false;
    }
    LineNode *temp=top;
    undonetext=top->text;
    top=top->next;
    delete temp;
    
    return true;

}

bool NotepadUndo::retrieveLastLine(string &text) const{
    if(isEmpty()){
        return false;
    }
    text=top->text;
    return true;
}

void NotepadUndo::displayInOrder(LineNode *node) const{
    if(node==0){
        return;
    }

    displayInOrder(node->next);
    cout << node->lineNumber << ". "
          << node->text << endl;
    
}

void NotepadUndo::displayDocument() const{
    if(isEmpty()){
        cout<< " Document is empty.\n";
        return;
    }
    cout<<"\nNotepad Document:\n";
    displayInOrder(top);
}

void NotepadUndo::clearDocument(){
    while (!isEmpty()){
        LineNode *temp=top;
        top=top->next;
        delete temp;
    }
