// CircularSinglyListRecursive.h
#pragma once
#include <vector>
#include <string>

class CircularSinglyListRecursive
{
private:
    struct Node
    {
        int data;
        Node* next;
        explicit Node(int value) : data(value), next(nullptr) {}
    };

    Node* tail;

    static void clearLinearRecursive(Node* node);
    static Node* findTailRecursive(Node* current, Node* head);

    void copyNodesRecursive(const Node* current, const Node* head);
    void printRecursive(const Node* current, const Node* head) const;
    void toVectorRecursive(const Node* current, const Node* head, std::vector<int>& out) const;
    int sizeRecursive(const Node* current, const Node* head) const;
    void splitRecursive(const Node* current, const Node* head, int index,
        CircularSinglyListRecursive& oddList,
        CircularSinglyListRecursive& evenList) const;

public:
    CircularSinglyListRecursive();
    CircularSinglyListRecursive(const CircularSinglyListRecursive& other);
    CircularSinglyListRecursive& operator=(const CircularSinglyListRecursive& other);
    CircularSinglyListRecursive(CircularSinglyListRecursive&& other) noexcept;
    CircularSinglyListRecursive& operator=(CircularSinglyListRecursive&& other) noexcept;
    ~CircularSinglyListRecursive();

    bool isEmpty() const;
    void append(int value); // recursive implementation inside
    void clear();
    int size() const;

    std::vector<int> toVector() const;
    void print(const std::string& label) const;

    // Split by POSITION: 0,2,4... -> oddList ; 1,3,5... -> evenList
    void splitByPosition(CircularSinglyListRecursive& oddList,
        CircularSinglyListRecursive& evenList) const;
};
