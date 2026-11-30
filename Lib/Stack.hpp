#pragma once

#include <iostream>
#include <stdexcept>

template<typename T>
class Stack{
private:
    struct Node{
        T val;
        struct Node* next;
    };

    Node* head = nullptr;
    size_t size_;

    void free() {
        Node* temp = head;
        while (head != nullptr) {
            head = head->next;
            delete(temp);
            temp = head;
        }
    }

    Node* init(T val) {
        Node* new_node = new Node;
        new_node->val = val;
        new_node->next = nullptr;

        return new_node;
    } 
public:
    Stack(): size_(0) {}
    ~Stack() { free();}

    void push(T val) {
        Node* temp = head;

        head = init(val);
        head->next = temp;
        size_++;
    }

    size_t size() {
        return size_;
    }

    bool empty() {
        if (size_ == 0) return true;

        return false;
    }

    void pop() {
        if (empty()) {
            std::cerr << "warning: stack is already empty!";
            return;
        }

        Node* temp = head;
        head = head->next;
        delete temp;
        size_--;
    }

    T top() {
        if (empty()) {
            throw std::runtime_error("Stack is empty, cannot access top!");
        }

        return head->val; // nhớ dùng empty() trước rồi mới top, sai thì k chịu trách nhiệm!
    }

};