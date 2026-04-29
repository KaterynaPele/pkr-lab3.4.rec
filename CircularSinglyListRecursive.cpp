// CircularSinglyListRecursive.cpp
#include "CircularSinglyListRecursive.h"
#include <iostream>

CircularSinglyListRecursive::CircularSinglyListRecursive() : tail(nullptr) {}

CircularSinglyListRecursive::CircularSinglyListRecursive(const CircularSinglyListRecursive& other)
    : tail(nullptr)
{
    if (!other.isEmpty())
    {
        const Node* head = other.tail->next;
        copyNodesRecursive(head, head);
    }
}

CircularSinglyListRecursive& CircularSinglyListRecursive::operator=(const CircularSinglyListRecursive& other)
{
    if (this != &other)
    {
        clear();
        if (!other.isEmpty())
        {
            const Node* head = other.tail->next;
            copyNodesRecursive(head, head);
        }
    }
    return *this;
}

CircularSinglyListRecursive::CircularSinglyListRecursive(CircularSinglyListRecursive&& other) noexcept
    : tail(other.tail)
{
    other.tail = nullptr;
}

CircularSinglyListRecursive& CircularSinglyListRecursive::operator=(CircularSinglyListRecursive&& other) noexcept
{
    if (this != &other)
    {
        clear();
        tail = other.tail;
        other.tail = nullptr;
    }
    return *this;
}

CircularSinglyListRecursive::~CircularSinglyListRecursive()
{
    clear();
}

bool CircularSinglyListRecursive::isEmpty() const
{
    return tail == nullptr;
}

void CircularSinglyListRecursive::clearLinearRecursive(Node* node)
{
    if (node == nullptr) return;
    Node* next = node->next;
    delete node;
    clearLinearRecursive(next);
}

CircularSinglyListRecursive::Node* CircularSinglyListRecursive::findTailRecursive(Node* current, Node* head)
{
    if (current->next == head) return current;
    return findTailRecursive(current->next, head);
}

void CircularSinglyListRecursive::append(int value)
{
    Node* node = new Node(value);

    if (tail == nullptr)
    {
        node->next = node;
        tail = node;
        return;
    }

    Node* head = tail->next;
    Node* last = findTailRecursive(head, head); // recursive search of last node
    node->next = head;
    last->next = node;
    tail = node;
}

void CircularSinglyListRecursive::clear()
{
    if (tail == nullptr) return;

    Node* head = tail->next;
    tail->next = nullptr; // break cycle first
    clearLinearRecursive(head);
    tail = nullptr;
}

void CircularSinglyListRecursive::copyNodesRecursive(const Node* current, const Node* head)
{
    append(current->data);
    if (current->next == head) return;
    copyNodesRecursive(current->next, head);
}

int CircularSinglyListRecursive::sizeRecursive(const Node* current, const Node* head) const
{
    if (current->next == head) return 1;
    return 1 + sizeRecursive(current->next, head);
}

int CircularSinglyListRecursive::size() const
{
    if (tail == nullptr) return 0;
    const Node* head = tail->next;
    return sizeRecursive(head, head);
}

void CircularSinglyListRecursive::printRecursive(const Node* current, const Node* head) const
{
    std::cout << current->data << " ";
    if (current->next == head) return;
    printRecursive(current->next, head);
}

void CircularSinglyListRecursive::print(const std::string& label) const
{
    std::cout << label << ": ";
    if (tail == nullptr)
    {
        std::cout << "(empty)\n";
        return;
    }

    const Node* head = tail->next;
    printRecursive(head, head);
    std::cout << "\n";
}

void CircularSinglyListRecursive::toVectorRecursive(const Node* current, const Node* head, std::vector<int>& out) const
{
    out.push_back(current->data);
    if (current->next == head) return;
    toVectorRecursive(current->next, head, out);
}

std::vector<int> CircularSinglyListRecursive::toVector() const
{
    std::vector<int> result;
    if (tail == nullptr) return result;

    const Node* head = tail->next;
    toVectorRecursive(head, head, result);
    return result;
}

void CircularSinglyListRecursive::splitRecursive(const Node* current, const Node* head, int index,
    CircularSinglyListRecursive& oddList,
    CircularSinglyListRecursive& evenList) const
{
    if (index % 2 == 0) oddList.append(current->data);
    else evenList.append(current->data);

    if (current->next == head) return;
    splitRecursive(current->next, head, index + 1, oddList, evenList);
}

void CircularSinglyListRecursive::splitByPosition(CircularSinglyListRecursive& oddList,
    CircularSinglyListRecursive& evenList) const
{
    oddList.clear();
    evenList.clear();

    if (tail == nullptr) return;

    const Node* head = tail->next;
    splitRecursive(head, head, 0, oddList, evenList);
}