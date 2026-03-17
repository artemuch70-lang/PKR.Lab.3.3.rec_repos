// PKR.Lab.3.3.rec.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
};

Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->prev = nullptr;
    newNode->next = nullptr;
    return newNode;
}

void appendNode(Node*& head, Node*& tail, int value) {
    Node* newNode = createNode(value);
    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

void printList(const Node* head) {
    if (head == nullptr) {
        cout << "Список порожнiй." << endl;
        return;
    }
    const Node* current = head;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}

void freeList(Node*& head, Node*& tail) {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
}

void insertAfterValueRecursive(Node* current, Node*& tail, int v1, int v2) {
    if (current == nullptr) {
        return;
    }

    if (current->data == v1) {
        Node* newNode = createNode(v2);

        newNode->prev = current;
        newNode->next = current->next;

        if (current->next != nullptr) {
            current->next->prev = newNode;
        }
        else {
            tail = newNode;
        }

        current->next = newNode;

        insertAfterValueRecursive(newNode->next, tail, v1, v2);
    }
    else {
        insertAfterValueRecursive(current->next, tail, v1, v2);
    }
}


int main() {
    setlocale(LC_ALL, "Ukrainian");

    int v1 = 10;
    int v2 = 99;

    cout << "\n=== ДЕМОНСТРАЦIЯ РЕКУРСИВНОГО МЕТОДУ ===" << endl;
    Node* head = nullptr;
    Node* tail = nullptr;
    appendNode(head, tail, 10);
    appendNode(head, tail, 20);
    appendNode(head, tail, 10);

    cout << "Початковий список 2: ";
    printList(head);

    insertAfterValueRecursive(head, tail, v1, v2);

    cout << "Пiсля рекурсивної вставки: ";
    printList(head);
    freeList(head, tail);

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
