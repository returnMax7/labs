#ifndef DOUBLE_LIST_H
#define DOUBLE_LIST_H

#include <stdexcept>

using namespace std;

template<typename T>
class DoubleList
{
private:

    class Element
    {
    public:
        T data;
        Element* next;
        Element* prev;

        Element(const T& data, Element* next = nullptr, Element* prev = nullptr)
        {
            this->data = data;
            this->next = next;
            this->prev = prev;
        }
    };

    Element* begin = nullptr;
    Element* end = nullptr;
    int count = 0;

    Element* Move(int index) const;

public:
    class Iterator
    {
        friend class DoubleList;
        DoubleList* owner;
        Element* current;

        Iterator(DoubleList* owner, Element* current);

    public:

        Iterator();

        Iterator& operator++();

        Iterator& operator--();

    };

    DoubleList();
    ~DoubleList();

    int size() const;
    bool empty() const;

    T& front();

    T& back();

    T& operator[](int index);
    const T& operator[](int index) const;

    const void* nodeAddress(int index) const;

    const void* nextAddress(int index) const;

    const void* previousAddress(int index) const;

    Iterator iterator_begin();
    Iterator iterator_end();

    void push_front(const T& data);

    void push_back(const T& data);

    void pop_front();

    void pop_back();

    void clear();

    void insert(int index, const T& value);

    void removeAt(int index);

    void remove(const T& value);
};

template<typename T>
typename DoubleList<T>::Element* DoubleList<T>::Move(int index) const
{
    if (index < 0 || index >= count)
        throw out_of_range("Invalid ");

    Element* current;
    if (index <= (count - 1) / 2)
    {
        current = begin;
        for (int i = 0; i < index; i++)
        {
            current = current->next;
        }
    }
    else
    {
        current = end;
        for (int i = count - 1; i > index; i--)
        {
            current = current->prev;
        }
    }
    return current;
}

template<typename T>
DoubleList<T>::Iterator::Iterator()
{
    owner = nullptr;
    current = nullptr;
}

template<typename T>
DoubleList<T>::Iterator::Iterator(DoubleList* owner, Element* current)
{
    this->owner = owner;
    this->current = current;
}

template<typename T>
typename DoubleList<T>::Iterator& DoubleList<T>::Iterator::operator++()
{
    current = current->next;
    return *this;
}

template<typename T>
typename DoubleList<T>::Iterator& DoubleList<T>::Iterator::operator--()
{
    if (current == nullptr)
    {
        current = owner->end;
    }
    else
    {
        current = current->prev;
    }
    return *this;
}

template<typename T>
DoubleList<T>::DoubleList()
{
    begin = nullptr;
    end = nullptr;
    count = 0;
}

template<typename T>
DoubleList<T>::~DoubleList()
{
    clear();
}

template<typename T>
int DoubleList<T>::size() const
{
    return count;
}

template<typename T>
bool DoubleList<T>::empty() const
{
    return begin == nullptr;
}

template<typename T>
T& DoubleList<T>::front()
{
    if (empty())
        throw out_of_range(" empty");
    return begin->data;
}

template<typename T>
T& DoubleList<T>::back()
{
    if (empty())
        throw out_of_range(" empty");
    return end->data;
}

template<typename T>
T& DoubleList<T>::operator[](int index)
{
    return Move(index)->data;
}

template<typename T>
const T& DoubleList<T>::operator[](int index) const
{
    return Move(index)->data;
}

template<typename T>
const void* DoubleList<T>::nodeAddress(int index) const
{
    return Move(index);
}

template<typename T>
const void* DoubleList<T>::nextAddress(int index) const
{
    return Move(index)->next;
}

template<typename T>
const void* DoubleList<T>::previousAddress(int index) const
{
    return Move(index)->prev;
}

template<typename T>
typename DoubleList<T>::Iterator DoubleList<T>::iterator_begin()
{
    return Iterator(this, begin);
}

template<typename T>
typename DoubleList<T>::Iterator DoubleList<T>::iterator_end()
{
    return Iterator(this, nullptr);
}

template<typename T>
void DoubleList<T>::push_front(const T& data)
{
    Element* newElement = new Element(data, begin);
    if (begin != nullptr)
        begin->prev = newElement;
    else
        end = newElement;
    begin = newElement;
    count++;
}

template<typename T>
void DoubleList<T>::push_back(const T& data)
{
    Element* newElement = new Element(data, nullptr, end);
    if (empty())
        begin = newElement;
    else
        end->next = newElement;
    end = newElement;
    count++;
}

template<typename T>
void DoubleList<T>::pop_front()
{
    if (empty())
        return;
    Element* toDelete = begin;
    begin = begin->next;
    if (begin != nullptr)
        begin->prev = nullptr;
    else
        end = nullptr;
    delete toDelete;
    count--;
}

template<typename T>
void DoubleList<T>::pop_back()
{
    if (empty())
        return;
    Element* toDelete = end;
    end = end->prev;
    if (end != nullptr)
        end->next = nullptr;
    else
        begin = nullptr;
    delete toDelete;
    count--;
}

template<typename T>
void DoubleList<T>::clear()
{
    while (count != 0)
        pop_front();
}

template<typename T>
void DoubleList<T>::insert(int index, const T& value)
{
    if (index < 0 || index > count)
        throw out_of_range(" index");
    if (index == 0)
        push_front(value);
    else if (index == count)
        push_back(value);
    else
    {
        Element* previous = Move(index - 1);
        Element* next = previous->next;
        Element* newElement = new Element(value, next, previous);
        previous->next = newElement;
        next->prev = newElement;
        count++;
    }
}

template<typename T>
void DoubleList<T>::removeAt(int index)
{
    if (index < 0 || index >= count)
        throw out_of_range(" index");
    if (index == 0)
        pop_front();
    else if (index == count - 1)
        pop_back();
    else
    {
        Element* toDelete = Move(index);
        toDelete->prev->next = toDelete->next;
        toDelete->next->prev = toDelete->prev;
        delete toDelete;
        count--;
    }
}

template<typename T>
void DoubleList<T>::remove(const T& value)
{ 
    T target = value;
    Element* current = begin;
    while (current != nullptr)
    {
        Element* next = current->next;
        if (current->data == target)
        {
            if (current->prev != nullptr)
                current->prev->next = current->next;
            else
                begin = current->next;
            if (current->next != nullptr)
                current->next->prev = current->prev;
            else
                end = current->prev;
            delete current;
            count--;
        }
        current = next;
    }
}

#endif
