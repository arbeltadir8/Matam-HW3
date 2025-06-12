#pragma once

#include <iostream>
#include <stdexcept>

#include "Person.h"


namespace mtm{
    template <typename T>
    class Block {
        T data;
        Block* next;

    public:
        Block();
        explicit Block<T>(const T& data);
        Block(const Block& toCopy);
        ~Block() = default;
        bool operator<=(const Block& toCompare) const;
    };

    template <typename T>
    Block<T>::Block() : data(nullptr), next(nullptr) {
    }

    template <typename T>
    Block<T>::Block(const T& data) : data(&data), next(nullptr) {
    }


    template <typename T>
    Block<T>::Block(const Block& toCopy) {
        if (this == &toCopy) {
            return *this;
        }
        this->data = toCopy;
    }

    template <typename T>
    bool Block<T>::operator<=(const Block<T>& toCompare) const {
        if ((this->data) <= toCompare.data) {
            return true;
        }
        else {
            return false;
        }
    }

    /*
     *
     *
     *
     *
     *
     *
     * SortedList Class implementation
     *
     *
     *
     *
     *
     *
     *
     *
     */

    template <typename T>
    class SortedList {
        Block<T>* head;
        int Length = 0;

    public:
        class ConstIterator;
        ConstIterator Begin();
        ConstIterator end();

        SortedList();
        ~SortedList();
        SortedList(const SortedList& toCopy);
        void insert(const T& element);
        void remove(ConstIterator element);
        int length() const;
        SortedList<T>& operator=(const SortedList& toCopy);
        SortedList<T> filter(bool (*function)(const T&));
        SortedList<T> apply(T (*function)(const T&));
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
            Block<T>* currentBlock = this->head;
            while (currentBlock->next != nullptr && *(currentBlock->next->data) <= element) {
                currentBlock = currentBlock->next;
            }
            newBlock->next = currentBlock->next;
            currentBlock->next = newBlock;
        }
        ++this->Length;
    }

    template <typename T>
    SortedList<T>& SortedList<T>::operator=(const SortedList& toCopy) {
        if (this == &toCopy) {
            return *this;
        }

        while (head != nullptr) {
            Block<T>* toDelete = this->head;
            head = head->next;
            delete toDelete;
        }

        this->Length = 0;

        Block<T>* currentBlockCopy = toCopy.head;
        Block<T>* currentBlockPaste = this->head;
        while (currentBlockCopy != nullptr) {
            Block<T>* newBlock = new Block<T>(*(currentBlockCopy->data));
            if (this->head == nullptr) {
                this->head = newBlock;
            }
            else {
                newBlock->next = nullptr;
                currentBlockPaste->next = newBlock;
            }
            currentBlockPaste = newBlock;
            currentBlockCopy = currentBlockCopy->next;
            ++(this->Length);
        }

        return *this;
    }


    template <typename T>
    SortedList<T>::SortedList(const SortedList& toCopy) : Length(toCopy.length) {
        Block<T>* currentBlock = toCopy.head;
        while (currentBlock != nullptr) {
            insert(*(currentBlock->data));
            currentBlock = currentBlock->next;
        }
    }

    template <typename T>
    void SortedList<T>::remove(ConstIterator it) {
        if (it.current == nullptr) {
            return;
        }

        if (this->head == it.current) {
            head = head->next;
        }
        else {
            Block<T>* tempBlock = head;
            while (tempBlock != nullptr && tempBlock->next != it.current) {
                tempBlock = tempBlock->next;
            }
            tempBlock->next = it.current->next;
            delete it.current;
        }
        Length--;
    }

    template <typename T>
    int SortedList<T>::length() const {
        return this->Length;
    }

    template <typename T>
    SortedList<T> SortedList<T>::filter(bool (*function)(const T&)) {
        Block<T>* currentBlock = this->head;
        SortedList<T> newList;
        while (currentBlock != nullptr) {
            if (function(*(currentBlock->data))) {
                newList.insert(*(currentBlock->data));
            }
            currentBlock = currentBlock->next;
        }
        return *newList;
    }

    template <typename T>
    SortedList<T> SortedList<T>::apply(T (*function)(const T&)) {
        Block<T>* currentBlock = this->head;
        SortedList<T> newList;
        while (currentBlock != nullptr) {
            newList.insert(function(*(currentBlock->data)));
            currentBlock = currentBlock->next;
        }
        return newList;
    }


    /*




        ConstIterator Class implementation







    */

    template <typename T>
    class SortedList<T>::ConstIterator {
        const SortedList<T>* mySortedList;
        const Block<T>* current;

        ConstIterator(const SortedList<T>* myList, const Block<T>* current);

        ConstIterator& operator++();
        bool operator!=(const ConstIterator& toCompare) const;
        const Block<T>& operator*() const;
        friend class SortedList<T>;
    };

    template <typename T>
    SortedList<T>::ConstIterator::ConstIterator(const SortedList<T>* myList,
                                                const Block<T>* current) : mySortedList(myList),
        current(current) {
    }


    template <typename T>
    typename SortedList<T>::ConstIterator SortedList<T>::Begin() {
        return ConstIterator(this, this->head);
    }

    template <typename T>
    typename SortedList<T>::ConstIterator SortedList<T>::end() {
        return ConstIterator(this, nullptr);
    }

    template <typename T>
    typename SortedList<T>::ConstIterator& SortedList<T>::ConstIterator::operator++() {
        if (this->current != nullptr) {
            throw std::out_of_range("SortedList<T>::ConstIterator::operator++()");
        }
        this->current++;
        return this;
    }

    template <typename T>
    bool SortedList<T>::ConstIterator::operator!=(const ConstIterator& toCompare) const {
        assrt(this->mySortedList == toCompare.mySortedList);
        return this->current != toCompare.current;
    }

    template <typename T>
    const Block<T>& SortedList<T>::ConstIterator::operator*() const {
        return *this->current;
    }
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
