#pragma once

#include <stdexcept>

namespace mtm{


    template <class T>
    class SortedList;

    /*
     *
     *
     *
     *
     *
     *
     *
     *Class Block
     *
     *
     *
     *
     *
     *
     *
     */
    template<class T>
     class Block {

        friend class SortedList<T>;

    public:
        T data;
        Block* next;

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
        Block<T>* head;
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
        SortedList<T> filter(bool (*function)(const T&)) const;
        SortedList<T> apply(T (*function)(const T&));
    };



    //Block
    template <class T>
    Block<T>::Block() : data(nullptr), next(nullptr) {
    }

    template <class T>
    Block<T>::Block(const T& data) : data(data), next(nullptr) {
    }


    template <class T>
    Block<T>::Block(const Block& toCopy) {
        if (this == &toCopy) {
            return;
        }
        this->data = toCopy.data;
        this->next = toCopy.next;
    }

    template <class T>
    Block<T>::Block(const Block* toCopy) {
        if (this == toCopy) {
            return;
        }
        this->data = toCopy->data;
        this->next = toCopy->next;
    }

    template <class T>
    bool Block<T>::operator<=(const Block& toCompare) const {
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
     *SortedList Funcs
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
            Block<T>* temp = head;
            head = head->next;
            delete temp;
        }
    }

    template <class T>
    void SortedList<T>::insert(const T& element) {
        Block<T>* newBlock = new Block<T>(element);

        if (head == nullptr || !(element <= head->data)) {
            head = newBlock;
            newBlock->next = nullptr;
            Length++;
            return;
        }
        Block<T>* temp = head;
        while (temp->next != nullptr)
        {
            if (!(newBlock <= temp->next))
            {
                newBlock->next = temp->next;
                temp->next = newBlock;
                Length++;
                return;
            }
        }
        temp->next = newBlock;
        Length++;
    }
    template <class T>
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
            Block<T>* newBlock = new Block<T>(currentBlockCopy->data);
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
    void SortedList<T>::remove(ConstIterator it) {
        if (this->head == it.current) {
            head = head->next;
            delete it.current;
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

    template <class T>
    int SortedList<T>::length() const {
        return this->Length;
    }

    template <class T>
    SortedList<T> SortedList<T>::filter(bool (*function)(const T&)) const
    {
        SortedList newList;
        for (Block<T> b : this)
        {
            if (function(b))
                newList.insert(b.Data);
        }
        return newList;
    }


    template <class T>
    SortedList<T> SortedList<T>::apply(T (*function)(const T&)) {
        SortedList<T> newList;
        for (Block<T> b : this)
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
        const Block<T>* current;

        ConstIterator(const SortedList* myList, const Block<T>* current);

    public:
        ConstIterator& operator++();
        bool operator!=(const ConstIterator& toCompare) const;
        const T& operator*() const;
    };

    template <class T>
    SortedList<T>::ConstIterator::ConstIterator(const SortedList* myList,
                                                const Block<T>* current) : mySortedList(myList),current(current)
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
