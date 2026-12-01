#pragma once

// Growable log of AlgoEvent records written by algorithms.
// Same ownership rules as the other containers: raw memory, doubling growth, no copies.
#include "Types.h"
#include "AlgoEvent.h"

// Start capacity of the event log. Grows by doubling.
inline const int kEventStartCapacity = 8;

class AlgoEventArray
{
public:
    // Creates an empty log with the start capacity.
    AlgoEventArray()
    {
        m_capacity = kEventStartCapacity;
        m_size = 0;
        m_data = new AlgoEvent[m_capacity];
    }

    // Frees the owned buffer.
    ~AlgoEventArray()
    {
        delete[] m_data;
    }

    // Copying is not allowed, so ownership is never duplicated.
    AlgoEventArray(const AlgoEventArray& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    AlgoEventArray& operator=(const AlgoEventArray& other) = delete;

    // Appends an event at the end, growing if needed.
    void push(const AlgoEvent& event)
    {
        if (m_size == m_capacity)
        {
            grow(m_capacity * 2);
        }
        m_data[m_size] = event;
        ++m_size;
    }

    // Returns the event at index, or an event with type kNull if index is out of range.
    AlgoEvent get(int index) const
    {
        if (index < 0 || index >= m_size)
        {
            return makeEvent(kNull, kNull, kNull, kNull, kNull, kNull);
        }
        return m_data[index];
    }

    // Returns the number of stored events.
    int size() const
    {
        return m_size;
    }

    // Removes all events but keeps the capacity.
    void clear()
    {
        m_size = 0;
    }

    // Grows capacity to at least the given value; never shrinks.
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
    // Moves the stored events into a new buffer of the given capacity.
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