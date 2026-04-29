// main.cpp
#include <iostream>
#include "CircularSinglyListRecursive.h"

void readListRecursive(CircularSinglyListRecursive& list, int index, int total)
{
    if (index == total) return;

    int value = 0;
    std::cout << "Enter A[" << index << "]: ";
    std::cin >> value;
    list.append(value);

    readListRecursive(list, index + 1, total);
}

int main()
{
    std::cout << "Circular Singly Linked List (Recursive Lab)\n";
    std::cout << "Task: split source list by position\n\n";

    int n = 0;
    std::cout << "Enter number of elements: ";
    std::cin >> n;

    if (n < 0)
    {
        std::cout << "Invalid number.\n";
        return 1;
    }

    CircularSinglyListRecursive source;
    readListRecursive(source, 0, n);

    source.print("Source list");

    CircularSinglyListRecursive oddList;
    CircularSinglyListRecursive evenList;
    source.splitByPosition(oddList, evenList);

    oddList.print("Odd-position list");
    evenList.print("Even-position list");

    return 0;
}
