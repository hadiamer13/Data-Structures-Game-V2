#pragma once

#include "Types.h"
#include "AlgoEvent.h"

inline const int kEventStartCapacity = 8;

class AlgoEventArray
{
public:
    AlgoEventArray()
    {
        m_capacity = kEventStartCapacity;
        m_size = 0;
        m_data = new AlgoEvent[m_capacity];
    }

    ~AlgoEventArray()
    {
        delete[] m_data;
    }

    AlgoEventArray(const AlgoEventArray& other) = delete;

    AlgoEventArray& operator=(const AlgoEventArray& other) = delete;

    void push(const AlgoEvent& event)
    {
        if (m_size == m_capacity)
        {
            grow(m_capacity * 2);
        }
        m_data[m_size] = event;
        ++m_size;
    }

    AlgoEvent get(int index) const
    {
        if (index < 0 || index >= m_size)
        {
            return makeEvent(kNull, kNull, kNull, kNull, kNull, kNull);
        }
        return m_data[index];
    }

    int size() const
    {
        return m_size;
    }

    void clear()
    {
        m_size = 0;
    }

    void reserve(int capacity)
    {
        if (capacity <= m_capacity)
        {
            return;
        }
        int newCapacity = m_capacity;
        while (newCapacity < capacity)
        {
            newCapacity = newCapacity * 2;
        }
        grow(newCapacity);
    }

private:
    void grow(int newCapacity)
    {
        AlgoEvent* newData = new AlgoEvent[newCapacity];
        for (int i = 0; i < m_size; ++i)
        {
            newData[i] = m_data[i];
        }
        delete[] m_data;
        m_data = newData;
        m_capacity = newCapacity;
    }

    AlgoEvent* m_data;
    int m_size;
    int m_capacity;
};