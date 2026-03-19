//Номер 7
#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node* prev;
    Node(int value) : data(value), next(nullptr), prev(nullptr) {
    }
};

class LinkedList 
{
private:
    Node* head;
    Node* tail;
    int count;

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {
    }

    ~LinkedList() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        count = 0;
    }

    void pushBack(int value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
    }

    void pushFront(int value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        count++;
    }

    void popBack() {
        Node* toDelete = tail;
        if (head == tail) { 
            head = tail = nullptr;
        }
        else {
            tail = tail->prev;
            tail->next = nullptr;
        }
        delete toDelete;
        --count;
    }

    void popFront() {
        Node* toDelete = head;
        if (head == tail) { 
            head = tail = nullptr;
        }
        else {
            head = head->next;
            head->prev = nullptr;
        }
        delete toDelete;
        --count;
    }

    void printForward() const {
        cout <<  "\nList forward:  ";
        Node* current = head;
        while (current) {
            cout << current->data << " ";
            current = current->next;
        }
    }

    void printBackward() const {
        cout << "\nList backward: ";
        Node* current = tail;
        while (current) {
            cout << current->data << " ";
            current = current->prev;
        }
    }
    
    int getCount() const {
        return count;
    }

};


int main() {
    LinkedList list;

    list.pushBack(6);
    list.pushBack(7);
    list.pushBack(42);
    list.pushBack(322);
    list.pushBack(52);

    list.printForward();
    list.printBackward();


    list.popFront(); 
    list.popFront(); 
    list.popBack();  

    list.printForward();
    list.printBackward();


    return 0;
}
