#ifndef LINKED_LIST_SRC_HPP
#define LINKED_LIST_SRC_HPP

#include <iostream>

template <class T>
class LinkedList {
protected:
    struct Node {
        T value;
        Node *prev;
        Node *next;
        explicit Node(const T &v) : value(v), prev(nullptr), next(nullptr) {}
    };

    Node *head;
    Node *tail;
    int count;

private:
    void clear() {
        while (head) {
            Node *next = head->next;
            delete head;
            head = next;
        }
        tail = nullptr;
        count = 0;
    }

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    LinkedList(const LinkedList &other) : head(nullptr), tail(nullptr), count(0) {
        try {
            for (Node *p = other.head; p; p = p->next) pushBack(p->value);
        } catch (...) {
            clear();
            throw;
        }
    }

    LinkedList &operator=(const LinkedList &other) {
        if (this != &other) {
            LinkedList copy(other);
            Node *oldHead = head;
            Node *oldTail = tail;
            int oldCount = count;
            head = copy.head;
            tail = copy.tail;
            count = copy.count;
            copy.head = oldHead;
            copy.tail = oldTail;
            copy.count = oldCount;
        }
        return *this;
    }

    virtual ~LinkedList() { clear(); }

    void pushFront(const T &value) {
        Node *node = new Node(value);
        node->next = head;
        if (head) head->prev = node;
        else tail = node;
        head = node;
        ++count;
    }

    void pushBack(const T &value) {
        Node *node = new Node(value);
        node->prev = tail;
        if (tail) tail->next = node;
        else head = node;
        tail = node;
        ++count;
    }

    T popFront() {
        if (!head) return T();
        Node *node = head;
        T result(node->value);
        head = node->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
        delete node;
        --count;
        return result;
    }

    T popBack() {
        if (!tail) return T();
        Node *node = tail;
        T result(node->value);
        tail = node->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr;
        delete node;
        --count;
        return result;
    }

    int size() const { return count; }

    void print() const {
        for (Node *p = head; p; p = p->next) {
            if (p != head) std::cout << ' ';
            std::cout << p->value;
        }
        std::cout << '\n';
    }

    virtual const char *name() { return "LinkedList"; }
    virtual T peak() { return head->value; }
    virtual T pop() { return popFront(); }
    virtual void push(T value) { pushBack(value); }
};

template <class T>
class Stack : public LinkedList<T> {
public:
    const char *name() override { return "Stack"; }
    T peak() override { return this->tail->value; }
    T pop() override { return this->popBack(); }
    void push(T value) override { this->pushBack(value); }
};

template <class T>
class Queue : public LinkedList<T> {
public:
    const char *name() override { return "Queue"; }
    T peak() override { return this->head->value; }
    T pop() override { return this->popFront(); }
    void push(T value) override { this->pushBack(value); }
};

#endif
