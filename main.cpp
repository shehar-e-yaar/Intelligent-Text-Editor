#include "TextBuffer.h"
#include "History.h"
#include <conio.h>
#include <stdlib.h>
#include <windows.h>

#define KEY_CTRL_Z 26
#define KEY_CTRL_Y 25
#define KEY_BACKSPACE 8
#define KEY_ENTER 13
#define KEY_ESC 27
#define KEY_ARROW_PREFIX 224
#define KEY_LEFT 75
#define KEY_RIGHT 77

class Editor {
private:
    TextBufferList buffer;
    History history;


    void performUndo() {

        if (history.isUndoEmpty()) {
            return;
        };
        ActionNode action = history.popUndo();

        if (action.type == "INSERT") {
            buffer.deletePrev();
            history.pushRedo("INSERT", action.charData);
        }
        else if (action.type == "DELETE") {
            buffer.insertNode(action.charData);
            history.pushRedo("DELETE", action.charData);
        }
    }

    void performRedo() {

        if (history.isRedoEmpty()) {
            return;
        };
        ActionNode action = history.popRedo();

        if (action.type == "INSERT") {
            buffer.insertNode(action.charData);
            history.pushUndo("INSERT", action.charData);
        }
        else if (action.type == "DELETE") {
            buffer.deletePrev();
            history.pushUndo("DELETE", action.charData);
        }
    }

public:

    void run() {
        while (true) {
            system("cls");
            std::cout << "C++ Project:  TEXT EDITOR\n\n";
            std::cout << "Commands: [CTRL+Z] Undo  |  [CTRL+Y] Redo  |  [ESC] Exit\n\n";

            buffer.display();

            char ch = _getch();

            if (ch == -32 || ch == KEY_ARROW_PREFIX) {
                char arrow = _getch();
                if (arrow == KEY_LEFT) buffer.moveLeft();
                if (arrow == KEY_RIGHT) buffer.moveRight();
                continue;
            }

            switch (ch) {
            case KEY_ESC:
                return;

            case KEY_CTRL_Z:
                performUndo();
                break;

            case KEY_CTRL_Y:
                performRedo();
                break;

            case KEY_BACKSPACE: {
                char deleted = buffer.deletePrev();
                if (deleted != '\0') {
                    history.pushUndo("DELETE", deleted);
                    history.clearRedo();
                }
                break;
            }

            case KEY_ENTER:
                break;

            default:
                if (ch >= 32 && ch <= 126) {
                    buffer.insertNode(ch);
                    history.pushUndo("INSERT", ch);
                    history.clearRedo();
                }
                break;
            }
        }
    }
};

void HideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

int main()
{
    //Hiding the CMD original cursor
    HideCursor();
    //Running The Editor
    Editor E1;
    E1.run();
}
