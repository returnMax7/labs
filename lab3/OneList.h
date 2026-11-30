#ifndef ONE_LIST_H
#define ONE_LIST_H

#include <stdexcept>

using namespace std;

template<typename T>
class OneList
{
protected:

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

    virtual Element* Move(int index) const;

public:
    class Iterator
    {
        friend class OneList;
        OneList* owner;
        Element* current;

        Iterator(OneList* owner, Element* current);

    public:

        Iterator();

        Iterator& operator++();

        Iterator& operator--();

    };

    OneList();
    virtual ~OneList();

    int size() const;
    bool empty() const;

    T& front();

    T& back();

    T& operator[](int index);
    const T& operator[](int index) const;

    const void* nodeAddress(int index) const;

    const void* nextAddress(int index) const;

    Iterator iterator_begin();
    Iterator iterator_end();

    virtual void push_front(const T& data);

    virtual void push_back(const T& data);

    virtual void pop_front();

    virtual void pop_back();

    void clear();

    virtual void insert(int index, const T& value);

    virtual void removeAt(int index);

    virtual void remove(const T& value);
};

template<typename T>
typename OneList<T>::Element* OneList<T>::Move(int index) const
{
    if (index < 0 || index >= count)
        throw out_of_range("Invalid");

    Element* current = begin;
    for (int i = 0; i < index; i++)
    {
        current = current->next;
    }
    return current;
}

template<typename T>
OneList<T>::Iterator::Iterator()
{
    owner = nullptr;
    current = nullptr;
}

template<typename T>
OneList<T>::Iterator::Iterator(OneList* owner, Element* current)
{
    this->owner = owner;
    this->current = current;
}

template<typename T>
typename OneList<T>::Iterator& OneList<T>::Iterator::operator++()
{
    current = current->next;
    return *this;
}

template<typename T>
typename OneList<T>::Iterator& OneList<T>::Iterator::operator--()
{
    if (current == nullptr)
    {
        current = owner->end;
    }
    else
    {
        Element* previous = owner->begin;
        while (previous->next != current)
        {
            previous = previous->next;
        }
        current = previous;
    }
    return *this;
}

template<typename T>
OneList<T>::OneList()
{
    begin = nullptr;
    end = nullptr;
    count = 0;
}

template<typename T>
OneList<T>::~OneList()
{
    clear();
}

template<typename T>
int OneList<T>::size() const
{
    return count;
}

template<typename T>
bool OneList<T>::empty() const
{
    return begin == nullptr;
}

template<typename T>
T& OneList<T>::front()
{
    if (empty())
        throw out_of_range("List is empty");
    return begin->data;
}

template<typename T>
T& OneList<T>::back()
{
    if (empty())
        throw out_of_range("List is empty");
    return end->data;
}

template<typename T>
T& OneList<T>::operator[](int index)
{
    return Move(index)->data;
}

template<typename T>
const T& OneList<T>::operator[](int index) const
{
    return Move(index)->data;
}

template<typename T>
const void* OneList<T>::nodeAddress(int index) const
{
    return Move(index);
}

template<typename T>
const void* OneList<T>::nextAddress(int index) const
{
    return Move(index)->next;
}

template<typename T>
typename OneList<T>::Iterator OneList<T>::iterator_begin()
{
    return Iterator(this, begin);
}

template<typename T>
typename OneList<T>::Iterator OneList<T>::iterator_end()
{
    return Iterator(this, nullptr);
}

template<typename T>
void OneList<T>::push_front(const T& data)
{
    begin = new Element(data, begin);
    if (end == nullptr)
        end = begin;
    count++;
}

template<typename T>
void OneList<T>::push_back(const T& data)
{
    Element* newElement = new Element(data);
    if (empty())
        begin = newElement;
    else
        end->next = newElement;
    end = newElement;
    count++;
}

template<typename T>
void OneList<T>::pop_front()
{
    if (empty())
        return;
    Element* toDelete = begin;
    begin = begin->next;
    delete toDelete;
    count--;
    if (empty())
        end = nullptr;
}

template<typename T>
void OneList<T>::pop_back()
{
    if (!empty())
        removeAt(count - 1);
}

template<typename T>
void OneList<T>::clear()
{
    while (count != 0)
        pop_front();
}

template<typename T>
void OneList<T>::insert(int index, const T& value)
{
    if (index < 0 || index > count)
        throw out_of_range("Invalid");
    if (index == 0)
        push_front(value);
    else if (index == count)
        push_back(value);
    else
    {
        Element* previous = Move(index - 1);
        previous->next = new Element(value, previous->next);
        count++;
    }
}

template<typename T>
void OneList<T>::removeAt(int index)
{
    if (index < 0 || index >= count)
        throw out_of_range("Invalid");
    if (index == 0)
        pop_front();
    else
    {
        Element* previous = Move(index - 1);
        Element* toDelete = previous->next;
        previous->next = toDelete->next;
        if (toDelete == end)
            end = previous;
        delete toDelete;
        count--;
    }
}

template<typename T>
void OneList<T>::remove(const T& value)
{
    T target = value;
    Element* previous = nullptr;
    Element* current = begin;
    while (current != nullptr)
    {
        Element* next = current->next;
        if (current->data == target)
        {
            if (previous == nullptr)
                begin = next;
            else
                previous->next = next;
            if (current == end)
                end = previous;
            delete current;
            count--;
        }
        else
        {
            previous = current;
        }
        current = next;
    }
}

#endif
