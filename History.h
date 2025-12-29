#pragma once
#ifndef HISTORY_H
#define HISTORY_H
#include "Common.h"

class History {
private:
    ActionNode* undoTop;
    ActionNode* redoTop;

    // Helper function for clearRedo()
    void clearStack(ActionNode*& topNode) {
        while (topNode != nullptr) {
            ActionNode* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
    };
public:

    History() : undoTop(nullptr), redoTop(nullptr) {}

    ~History() {
        clearStack(undoTop);
        clearStack(redoTop);
    }

    void pushUndo(std::string type, char c) {
        ActionNode* newNode = new ActionNode(type, c);
        newNode->next = undoTop;
        undoTop = newNode;
    }
    //user presses CTRL+Z
    ActionNode popUndo() {
        if (undoTop == nullptr) {
            return ActionNode("", '\0');
        }

        ActionNode result = *undoTop;
        ActionNode* temp = undoTop;
        undoTop = undoTop->next;

        delete temp;
        return result;
    }

    void pushRedo(std::string type, char c) {
        ActionNode* newNode = new ActionNode(type, c);
        newNode->next = redoTop;
        redoTop = newNode;
    }

    //user presses CTRL+Y
    ActionNode popRedo() {
        if (redoTop == nullptr) {
            return ActionNode("", '\0');
        }

        ActionNode result = *redoTop;
        ActionNode* temp = redoTop;
        redoTop = redoTop->next;
        delete temp;

        return result;
    }

    void clearRedo() {
        clearStack(redoTop);
    }

    bool isUndoEmpty() {
        return undoTop == nullptr;
    }

    bool isRedoEmpty()
    {
        return redoTop == nullptr;
    }
};

#endif