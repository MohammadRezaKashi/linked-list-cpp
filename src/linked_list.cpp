#include "linked_list/linked_list.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace ll {

LinkedList::Node::Node(int v, Node* n) : value(v), next(n) {}

LinkedList::~LinkedList() { clear(); }

LinkedList::LinkedList(LinkedList&& other) noexcept
    : head_(std::exchange(other.head_, nullptr)),
      size_(std::exchange(other.size_, 0)) {}

LinkedList& LinkedList::operator=(LinkedList&& other) noexcept {
    if (this != &other) {
        clear();
        head_ = std::exchange(other.head_, nullptr);
        size_ = std::exchange(other.size_, 0);
    }
    return *this;
}

void LinkedList::push_front(int value) {
    head_ = new Node(value, head_);
    ++size_;
}

void LinkedList::push_back(int value) {
    Node* n = new Node(value);
    if (!head_) {
        head_ = n;
    } else {
        Node* cur = head_;
        while (cur->next) cur = cur->next;
        cur->next = n;
    }
    ++size_;
}

int LinkedList::pop_front() {
    if (!head_) throw std::out_of_range("pop_front on empty list");
    Node* old = head_;
    int v = old->value;
    head_ = old->next;
    delete old;
    --size_;
    return v;
}

void LinkedList::reverse() noexcept {
    Node* prev = nullptr;
    Node* cur = head_;
    while (cur) {
        Node* next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    head_ = prev;
}

void LinkedList::clear() noexcept {
    while (head_) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    size_ = 0;
}

std::size_t LinkedList::size() const noexcept { return size_; }
bool LinkedList::empty() const noexcept { return size_ == 0; }

std::vector<int> LinkedList::to_vector() const {
    std::vector<int> out;
    out.reserve(size_);
    for (Node* c = head_; c; c = c->next) out.push_back(c->value);
    return out;
}

void LinkedList::print(std::ostream& os) const {
    for (Node* c = head_; c; c = c->next) {
        os << c->value << (c->next ? " -> " : "");
    }
    os << '\n';
}

void LinkedList::print() const { print(std::cout); }

}  // namespace ll