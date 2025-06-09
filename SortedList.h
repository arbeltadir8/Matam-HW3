#pragma once

#include <iostream>
#include <stdexcept>

namespace mtm{
    template <typename T>
    class Block {
        T* data;
        Block* next;

    public:
        Block();
        Block(T& data);
        ~Block() = default;
    };

    template <typename T>
    Block<T>::Block() : data(nullptr), next(nullptr) {
    }

    template <typename T>
    Block<T>::Block(T& data) : data(&data), next(nullptr) {
    }


    template <typename T>
    class SortedList {
        Block* head;

    public:
        SortedList();
        ~SortedList();
        void insert(T& element);
        void remove(ConstIterator element);

        template <class T>
        class SortedList<T>::ConstIterator {
        };
    };

    template <typename T>
    SortedList<T>::SortedList() : head(nullptr) {
    }

    template <typename T>
    SortedList<T>::~SortedList() {
    }

    template <typename T>
    void SortedList<T>::insert(T& element) {
        Block* newBlock = new Block;
        newBlock->data = element;
        newBlock->next = nullptr;
        Block* currentBlock = new Block;
        current block = head;
        while (currentBlock->next <= nullptr) {
            currentBlock = currentBlock->next;
        }
        newBlock->next = currentBlock->next;
        currentBlock->next = newBlock;
    }

    template <typename T>
    void SortredList<T>::remove(ConstIterator element) {
    }

    template <class T>
    class SortedList<T>::ConstIterator {
    };
}

//member function implementation


/**
 *
 * the class should support the following public interface:
 * if needed, use =defualt / =delete
 *
 * constructors and destructor:
 * 1. SortedList() - creates an empty list.
 * 2. copy constructor
 * 3. operator= - assignment operator
 * 4. ~SortedList() - destructor
 *
 * iterator:
 * 5. class ConstIterator;
 * 6. begin method
 * 7. end method
 *
 * functions:
 * 8. insert - inserts a new element to the list
 * 9. remove - removes an element from the list
 * 10. length - returns the number of elements in the list
 * 11. filter - returns a new list with elements that satisfy a given condition
 * 12. apply - returns a new list with elements that were modified by an operation
 */


/**
 * the class should support the following public interface:
 * if needed, use =defualt / =delete
 *
 * constructors and destructor:
 * 1. a ctor(or ctors) your implementation needs
 * 2. copy constructor
 * 3. operator= - assignment operator
 * 4. ~ConstIterator() - destructor
 *
 * operators:
 * 5. operator* - returns the element the iterator points to
 * 6. operator++ - advances the iterator to the next element
 * 7. operator!= - returns true if the iterator points to a different element
 *
 */
