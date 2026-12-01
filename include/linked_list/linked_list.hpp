#pragma once
#include <cstddef>
#include <iosfwd>
#include <vector>

namespace ll {

class LinkedList {
public:
    LinkedList() = default;
    ~LinkedList();

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;
    LinkedList(LinkedList&& other) noexcept;
    LinkedList& operator=(LinkedList&& other) noexcept;

    void push_front(int value);
    void push_back(int value);
    int pop_front();               // throws std::out_of_range if empty
    void reverse() noexcept;
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    std::vector<int> to_vector() const;
    void print(std::ostream& os) const;
    void print() const;            // prints to std::cout

private:
    struct Node {
        int value;
        Node* next;
        explicit Node(int v, Node* n = nullptr);
    };

    Node* head_ = nullptr;
    std::size_t size_ = 0;
};

}  // namespace ll