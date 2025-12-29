#ifndef TEXTBUFFER_H
#define TEXTBUFFER_H
#include "Common.h"

class TextBufferList {
private:
	Node* head;
	Node* tail;
	Node* cursor;
public:
	TextBufferList() : head(nullptr), tail(nullptr), cursor(nullptr) {}
	//Destructor
	~TextBufferList() {
		Node* temp = head;
		while (temp != nullptr) {
			Node* nextNode = temp->next;
			delete temp;
			temp = nextNode;
		}
	}

	void insertNode(char c) {

		Node* newNode = new Node(c);
		//inserting at start
		if (head == nullptr) {
			head = tail = newNode;
			cursor = newNode;
		}
		else if(cursor == nullptr) {
			newNode->next = head;
			head->prev = newNode;
			head = newNode;
			cursor = newNode;
		}
		else {
			//inserting in mid or end
			newNode->next = cursor->next;
			newNode->prev = cursor;

			if (cursor->next != nullptr) {
				cursor->next->prev = newNode;
			}
			else {
				tail = newNode;
			}

			cursor->next = newNode;
			cursor = newNode;
		}
	};

	char deletePrev() {

		if (cursor == nullptr) {
			return '\0';
		}

		Node* toDelete = cursor;
		char deletedChar = toDelete->data;

		if (head == tail) {
			head = nullptr;
			tail = nullptr;
			cursor = nullptr;
		}
		else if(toDelete == head) {
			head = head->next;
			head->prev = nullptr;
			cursor = nullptr;
		}
		else if (toDelete == tail) {
			tail = tail->prev;
			tail->next = nullptr;
			cursor = tail;
		}
		else {
			Node* prevNode = toDelete->prev;
			Node* nextNode = toDelete->next;

			prevNode->next = nextNode;
			nextNode->prev = prevNode;
			cursor = prevNode;
		}

		delete toDelete;
		return deletedChar;
	};

	void moveLeft() {
		if (cursor != nullptr) {
			cursor = cursor->prev;
		}
	};

	void moveRight() {

		if (cursor == nullptr && head != nullptr) {
			cursor = head;
		}
		else if (cursor != nullptr && cursor->next != nullptr) {
			cursor = cursor->next;
		}
	};

	void display() {
		Node* temp = head;

		// If cursor is at the very start, print the line there
		if (cursor == nullptr) {
			std::cout << "|";
		}

		while (temp != nullptr) {
			std::cout << temp->data;

			if (temp == cursor) {
				std::cout << "|";
			}

			temp = temp->next;
		}
		std::cout << std::endl;
	};

};

#endif
