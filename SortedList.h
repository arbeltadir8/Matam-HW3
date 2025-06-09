#pragma once

#include <iostream>
#include <stdexcept>

namespace mtm{
    template <typename T>
    class Block {
        T data;
        Block* next;

    public:
        Block();
        Block(T& data);
        Block(const Block& toCopy);
        ~Block() = default;
        bool operator<=(const Block& toCompare) const;
    };

    template <typename T>
    Block<T>::Block() : data(nullptr), next(nullptr) {
    }

    template <typename T>
    Block<T>::Block(T& data) : data(&data), next(nullptr) {
    }


    template <typename T>
    Block<T>::Block(const Block& toCopy) {
        if (this == &toCopy) {
            return *this;
        }
        this->data = toCopy;
    }


    template <typename T>
    bool operator<=(const Block& toCompare) const {
        if ((this->data) <= toCompare.data) {
            return true;
        }
        else {
            return false;
        }
    }


    template <typename T>
    class SortedList {
        Block* head;
        int length = 0;

    public:
        SortedList();
        ~SortedList();
        void insert(const T& element);
        void remove(ConstIterator element);
        int length() const;
        SortedList<T>& operator=(const SortedList& toCopy);
    };

    template <typename T>
    SortedList<T>::SortedList() : head(nullptr) {
    }

    template <typename T>
    SortedList<T>::~SortedList() {
        while (head != nullptr) {
            Block<T>* temp = head;
            head = head->next;
            delete temp;
        }
    }

    template <typename T>
    void SortedList<T>::insert(const T& element) {
        Block<T>* newBlock = new Block<T>(element);

        if (head == nullptr || element <= head->data) {
            newBlock->next = head;
            head = newBlock;
        }
        else {
            Block<T>* currentBlock = new Block;
            currentBlock = head;
            while (currentBlock->next != nullptr && *(currentBlock->next->data) <= element) {
                currentBlock = currentBlock->next;
            }
            newBlock->next = currentBlock->next;
            currentBlock->next = newBlock;
        }
        this.length++;
    }

    template <typename T>
    SortedList& SortedList<T>::operator=(const SortedList& toCopy) {
        if (this == &toCopy) {
            return *this;
        }

        while (head != nullptr) {
            remove(this->head);
        }

        this->length = 0;

        Block<T>* currentBlock = toCopy.head;
        while (currentBlock != nullptr) {
            insert(currentBlock->data);
            currentBlock = currentBlock->next;
        }

        return *this;
    }

    template <typename T>
    void SortedList<T>::remove(ConstIterator element) {
    }

    template <typename T>
    int SortedList<T>::length() const {
        return this->length;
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
