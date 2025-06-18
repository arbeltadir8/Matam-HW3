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
    template <class T>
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

        void DeleteAllBlocks();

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
        template <class Filter>
        SortedList<T> filter(Filter f) const;
        template <class Modify>
        SortedList<T> apply(Modify m) const;
    };


    /*
     *
     *
     *
     *
     *
     *Block funcs
     *
     *
     *
     */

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
    SortedList<T>::SortedList(const SortedList& toCopy) : head(nullptr), Length(0) {
        for (T t : toCopy) {
            this->insert(t);
        }
    }

    template <class T>
    void SortedList<T>::DeleteAllBlocks() {
        auto it = begin();
        const ConstIterator end = this->end();
        this->head = nullptr;
        while (it != end) {
            const Block<T>* temp = it.current;
            ++it;
            delete temp;
        }
    }

    template <class T>
    SortedList<T>::~SortedList() {
        DeleteAllBlocks();
        this->head = nullptr;
        this->Length = 0;
    }

    template <class T>
    void SortedList<T>::insert(const T& element) {
        Block<T>* newBlock = new Block<T>(element);

        if (head == nullptr || !(head->data > element)) {
            newBlock->next = head;
            head = newBlock;
            Length++;
            return;
        }
        Block<T>* temp = head;
        while (temp->next != nullptr && temp->next->data > element) {
            temp = temp->next;
        }

        newBlock->next = temp->next;
        temp->next = newBlock;
        Length++;
    }

    template <class T>
    SortedList<T>& SortedList<T>::operator=(const SortedList& toCopy) {
        if (this == &toCopy) {
            return *this;
        }

        SortedList<T> temp;
        try
        {
            for (const T &t : toCopy) {
                temp.insert(t);
            }
        }
        catch (...)
        {
            temp.DeleteAllBlocks();
            throw;
        }

        DeleteAllBlocks();
        head = temp.head;
        this->Length = temp.Length;
        temp.head = nullptr;

        return *this;
    }

    template <class T>
    void SortedList<T>::remove(ConstIterator it) {
        if (head == nullptr || it.current == nullptr) {
            return;
        }
        if (this->head == it.current) {
            head = head->next;
            delete it.current;
        }
        else {
            Block<T>* tempBlock = head;
            while (tempBlock != nullptr && tempBlock->next != it.current) {
                tempBlock = tempBlock->next;
            }
            if (tempBlock != nullptr) {
                tempBlock->next = it.current->next;
                delete it.current;
            }
        }
        Length--;
    }

    template <class T>
    int SortedList<T>::length() const {
        return this->Length;
    }

    template <class T>
    template <class Filter>
    SortedList<T> SortedList<T>::filter(Filter f) const {
        SortedList newList;
        for (const T& element : *this) {
            if (f(element))
                newList.insert(element);
        }
        return newList;
    }


    template <class T>
    template <class Modify>
    SortedList<T> SortedList<T>::apply(Modify m) const {
        SortedList<T> newList;
        for (const T& element : *this) {
            newList.insert(m(element));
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
                                                const Block<T>* current) : mySortedList(myList),
        current(current) {
    }


    template <class T>
    typename SortedList<T>::ConstIterator SortedList<T>::begin() const {
        return ConstIterator(this, this->head);
    }

    template <class T>
    typename SortedList<T>::ConstIterator SortedList<T>::end() const {
        return ConstIterator(this, nullptr);
    }

    template <class T>
    typename SortedList<T>::ConstIterator& SortedList<T>::ConstIterator::operator++() {
        if (this->current == nullptr) {
            throw std::out_of_range("SortedList<T>::ConstIterator::operator++()");
        }
        this->current = this->current->next;
        return *this;
    }

    template <class T>
    bool SortedList<T>::ConstIterator::operator!=(const ConstIterator& toCompare) const {
        if (toCompare.mySortedList != mySortedList) {
            return false;
        }
        return this->current != toCompare.current;
    }

    template <class T>
    const T& SortedList<T>::ConstIterator::operator*() const {
        return this->current->data;
    }
}
