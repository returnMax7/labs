#ifndef DOUBLE_LIST_H
#define DOUBLE_LIST_H

#include "OneList.h"

using namespace std;

template<typename T>
class DoubleList : public OneList<T>
{
protected:
    using Element = typename OneList<T>::Element;
    using OneList<T>::begin;
    using OneList<T>::end;
    using OneList<T>::count;

    Element* Move(int index) const override;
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

    const void* previousAddress(int index) const;

    Iterator iterator_begin();
    Iterator iterator_end();

    void push_front(const T& data) override;

    void push_back(const T& data) override;

    void pop_front() override;

    void pop_back() override;

    void insert(int index, const T& value) override;

    void removeAt(int index) override;

    void remove(const T& value) override;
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
    if (this->empty())
        begin = newElement;
    else
        end->next = newElement;
    end = newElement;
    count++;
}

template<typename T>
void DoubleList<T>::pop_front()
{
    if (this->empty())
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
    if (this->empty())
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
