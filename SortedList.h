#pragma once

#include <stdexcept>

#include "Person.h"


namespace mtm{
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

    template <class T>
    class SortedList {
        /* Inner class Block
     *
     *
     *
     *
     *
     *
     *
     *
     */
        class Block {
            T data;
            Block* next;
            Block* prev;

        public:
            Block();
            Block(const T& data);
            Block(const Block& toCopy);
            ~Block() = default;
            bool operator<=(const Block& toCompare) const;
        };
        /*
         *
         *
         *end BLock
         *
         */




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
        template <class Condition>
        SortedList<T>& filter(Condition c) const;
        SortedList<T> apply(T (*function)(const T&));
    };






    //Block


    template <class T>
    SortedList<T>::Block::Block() : data(nullptr), next(nullptr), prev(nullptr) {
    }

    template <class T>
    SortedList<T>::Block::Block(const T& data) : data(&data), next(nullptr), prev(nullptr) {
    }


    template <class T>
    SortedList<T>::Block::Block(const Block& toCopy) {
        if (this == &toCopy) {
            return *this;
        }
        this->data = toCopy;
    }

    template <class T>
    bool SortedList<T>::Block::operator<=(const Block<T>& toCompare) const {
        if ((this->data) <= toCompare.data) {
            return true;
        }
        else {
            return false;
        }
    }


    //SortedList

    template <class T>
    SortedList<T>::SortedList() : head(nullptr) {
    }

    template <class T>
    SortedList<T>::~SortedList() {
        while (head != nullptr) {
            Block* temp = head;
            head = head->next;
            delete temp;
        }
    }

    template <class T>
    void SortedList<T>::insert(const T& element) {
        Block* newBlock = new Block<T>(element);

        if (head == nullptr || head->data <= element) {
            newBlock->next = head;
            head->prev = newBlock;
            newBlock->prev = nullptr;
            head = newBlock;
        }
        else {
            ConstIterator it = Begin();
            while (*it->next != nullptr && element <= *it)
            {
                ++it;
            }
            if (!(*it <= element))
            {
                *it.prev->next = newBlock;
                newBlock->prev = *it.prev;
                *it.prev = newBlock;
                newBlock->next = (*it);
            }
            else
            {
                newBlock->next = nullptr;
                newBlock->prev = *it;
                *it.next = newBlock;
            }
        }
        ++this->Length;
    }

    template <class T>
    SortedList<T>& SortedList<T>::operator=(const SortedList& toCopy) {
        if (this == &toCopy) {
            return *this;
        }

        while (head != nullptr) {
            Block* toDelete = this->head;
            head = head->next;
            delete toDelete;
        }

        this->Length = 0;

        Block* currentBlockCopy = toCopy.head;
        Block* currentBlockPaste = this->head;
        while (currentBlockCopy != nullptr) {
            Block* newBlock = new Block<T>(*(currentBlockCopy->data));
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


    template <class T>
    SortedList<T>::SortedList(const SortedList& toCopy) : Length(toCopy.length) {
        Block* currentBlock = toCopy.head;
        while (currentBlock != nullptr) {
            insert(*(currentBlock->data));
            currentBlock = currentBlock->next;
        }
    }

    template <class T>
    void SortedList<T>::remove(ConstIterator element) {
        if (this->head == element.current) {
            head = head->next;
            delete element.current;
        }
        else if (*element.next == nullptr)
        {
            *element.prev->next = nullptr;
            delete element.current;
        }
        else {

            *element.prev->next = *element.next;
            *element.next->prev = *element.prev;
            delete element.current;
        }
        Length--;
    }

    template <class T>
    int SortedList<T>::length() const {
        return this->Length;
    }

    template <class T>
    template <class Condition>
    SortedList<T>& SortedList<T>::filter(Condition c) const
    {
        SortedList newList;
        for (Block b : this)
        {
            if (c(b))
                newList.insert(b.Data);
        }
        return newList;
    }


    template <class T>
    SortedList<T> SortedList<T>::apply(T (*function)(const T&)) {
        Block* currentBlock = this->head;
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

    template <class T>
    class SortedList<T>::ConstIterator {
        const SortedList<T>* mySortedList;
        const Block<T>* current;

        ConstIterator(const SortedList<T>* myList, Block<T>* current);

        ConstIterator& operator++();
        bool operator!=(const ConstIterator& toCompare) const;
        const Block<T>& operator*() const;
        friend class SortedList;
    };

    template <class T>
    SortedList<T>::ConstIterator::ConstIterator(const SortedList* myList,
                                                const Block<T>* current) : mySortedList(myList),current(current)
    {

    }


    template <class T>
    class SortedList<T>::ConstIterator SortedList<T>::Begin() {
        return ConstIterator(this, this->head);
    }

    template <class T>
    class SortedList<T>::ConstIterator SortedList<T>::end() {
        return ConstIterator(this, nullptr);
    }

    template <class T>
    class SortedList<T>::ConstIterator& SortedList<T>::ConstIterator::operator++() {
        if (this->current != nullptr) {
            throw std::out_of_range("SortedList<T>::ConstIterator::operator++()");
        }
        this->current++;
        return this;
    }

    template <class T>
    bool SortedList<T>::ConstIterator::operator!=(const ConstIterator& toCompare) const {
        assrt(this->mySortedList == toCompare.mySortedList);
        return this->current != toCompare.current;
    }

    template <class T>
    const SortedList<T>::Block& SortedList<T>::ConstIterator::operator*() const {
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
