#pragma once

#include <stdexcept>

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

        public:

            T data;
            Block* next;
            Block* prev;

            Block();
            Block(const T& data);
            Block(const Block& toCopy);
            Block(const Block* toCopy);
            ~Block() = default;
            bool operator<=(const Block& toCompare) const;
        };
        /*
         *
         *
         *end BLock
         *
         */




        Block* head;
        int Length = 0;

    public:
        class ConstIterator;
        ConstIterator begin() const;
        ConstIterator end() const;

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
    SortedList<T>::Block::Block(const T& data) : data(data), next(nullptr), prev(nullptr) {
    }


    template <class T>
    SortedList<T>::Block::Block(const Block& toCopy) {
        if (this == &toCopy) {
            return;
        }
        this->data = toCopy.data;
        this->next = toCopy.next;
        this->prev = toCopy.prev;
    }

    template <class T>
    SortedList<T>::Block::Block(const Block* toCopy) {
        if (this == toCopy) {
            return;
        }
        this->data = toCopy->data;
        this->next = toCopy->next;
        this->prev = toCopy->prev;
    }

    template <class T>
    bool SortedList<T>::Block::operator<=(const Block& toCompare) const {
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
     *SortedList Implementation
     *
     *
     *
     */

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
        Block* newBlock = new Block(element);

        if (head == nullptr) {
            head = newBlock;
            newBlock->prev = nullptr;
            newBlock->next = nullptr;
            return;
        }
        ConstIterator it = begin();
        while (it.current->next != nullptr && element <= *it)
        {
            ++it;
        }
        if (it.current->prev == nullptr)
        {
            head = newBlock;
            newBlock->prev = nullptr;
            newBlock->next = nullptr;
            return;
        }
        if (!(*it <= element))
        {
            Block* temp = new Block(it.current);
            it.current->next->prev = temp;
            it.current->prev->next = temp;
            delete it.current;
            temp->prev->next = newBlock;
            newBlock->prev = temp->prev;
            temp->prev = newBlock;
            newBlock->next = temp;
        }
        else
        {
            Block* temp = new Block(it.current);
            it.current->next->prev = temp;
            it.current->prev->next = temp;
            delete it.current;
            newBlock->next = nullptr;
            newBlock->prev = temp;
            temp->next = newBlock;
        }
    Length++;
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
            Block* newBlock = new Block(currentBlockCopy->data);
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
    SortedList<T>::SortedList(const SortedList& toCopy) : Length(toCopy.Length) {
        for (T t : toCopy)
        {
            this->insert(t);
        }
    }

    template <class T>
    void SortedList<T>::remove(ConstIterator element) {
        if (this->head == element.current) {
            head = head->next;
            delete element.current;
        }
        else if (element.current->next == nullptr)
        {
            element.current->prev->next = nullptr;
            delete element.current;
        }
        else {

            element.current->prev->next = element.current->next;
            element.current->next->prev = element.current->prev;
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
        SortedList<T> newList;
        for (Block b : this)
        {
            newList.insert(function(b->data));
        }
        return newList;
    }


    /*




        ConstIterator Class implementation







    */

    template <class T>
    class SortedList<T>::ConstIterator {
        friend class SortedList;
        const SortedList<T>* mySortedList;
        const Block* current;

        ConstIterator(const SortedList* myList, const Block* current);

    public:
        ConstIterator& operator++();
        bool operator!=(const ConstIterator& toCompare) const;
        const T& operator*() const;
    };

    template <class T>
    SortedList<T>::ConstIterator::ConstIterator(const SortedList* myList,
                                                const Block* current) : mySortedList(myList),current(current)
    {

    }


    template <class T>
    class SortedList<T>::ConstIterator SortedList<T>::begin() const{
        return ConstIterator(this, this->head);
    }

    template <class T>
    class SortedList<T>::ConstIterator SortedList<T>::end() const{
        return ConstIterator(this, nullptr);
    }

    template <class T>
    typename SortedList<T>::ConstIterator& SortedList<T>::ConstIterator::operator++() {
        if (this->current != nullptr) {
            throw std::out_of_range("SortedList<T>::ConstIterator::operator++()");
        }
        this->current++;
        return *this;
    }

    template <class T>
    bool SortedList<T>::ConstIterator::operator!=(const ConstIterator& toCompare) const {
        if (toCompare.mySortedList != mySortedList) return false;
        return this->current != toCompare.current;
    }

    template <class T>
    const T& SortedList<T>::ConstIterator::operator*() const {
        return this->current->data;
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
