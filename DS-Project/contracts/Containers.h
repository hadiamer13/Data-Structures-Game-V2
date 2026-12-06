#pragma once

#include <string>

#include "Types.h"
#include "Util.h"

inline const int kStartCapacity = 8;

class IntArray
{
public:
    IntArray()
    {
        m_capacity = kStartCapacity;
        m_size = 0;
        m_data = new int[m_capacity];
    }

    ~IntArray()
    {
        delete[] m_data;
    }

    IntArray(const IntArray& other) = delete;

    IntArray& operator=(const IntArray& other) = delete;

    void push(int value)
    {
        if (m_size == m_capacity)
        {
            grow(m_capacity * 2);
        }
        m_data[m_size] = value;
        ++m_size;
    }

    int get(int index) const
    {
        if (index < 0 || index >= m_size)
        {
            return kNull;
        }
        return m_data[index];
    }

    void set(int index, int value)
    {
        if (index < 0 || index >= m_size)
        {
            return;
        }
        m_data[index] = value;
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
        int* newData = new int[newCapacity];
        for (int i = 0; i < m_size; ++i)
        {
            newData[i] = m_data[i];
        }
        delete[] m_data;
        m_data = newData;
        m_capacity = newCapacity;
    }

    int* m_data;
    int m_size;
    int m_capacity;
};

class EdgeArray
{
public:
    EdgeArray()
    {
        m_capacity = kStartCapacity;
        m_size = 0;
        m_data = new int[m_capacity];
    }

    ~EdgeArray()
    {
        delete[] m_data;
    }

    EdgeArray(const EdgeArray& other) = delete;

    EdgeArray& operator=(const EdgeArray& other) = delete;

    void push(int value)
    {
        if (m_size == m_capacity)
        {
            grow(m_capacity * 2);
        }
        m_data[m_size] = value;
        ++m_size;
    }

    int get(int index) const
    {
        if (index < 0 || index >= m_size)
        {
            return kNull;
        }
        return m_data[index];
    }

    void set(int index, int value)
    {
        if (index < 0 || index >= m_size)
        {
            return;
        }
        m_data[index] = value;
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
        int* newData = new int[newCapacity];
        for (int i = 0; i < m_size; ++i)
        {
            newData[i] = m_data[i];
        }
        delete[] m_data;
        m_data = newData;
        m_capacity = newCapacity;
    }

    int* m_data;
    int m_size;
    int m_capacity;
};

class StringArray
{
public:
    StringArray()
    {
        m_capacity = kStartCapacity;
        m_size = 0;
        m_data = new std::string[m_capacity];
    }

    ~StringArray()
    {
        delete[] m_data;
    }

    StringArray(const StringArray& other) = delete;

    StringArray& operator=(const StringArray& other) = delete;

    void push(const std::string& value)
    {
        if (m_size == m_capacity)
        {
            grow(m_capacity * 2);
        }
        m_data[m_size] = value;
        ++m_size;
    }

    std::string get(int index) const
    {
        if (index < 0 || index >= m_size)
        {
            return std::string();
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

private:
    void grow(int newCapacity)
    {
        std::string* newData = new std::string[newCapacity];
        for (int i = 0; i < m_size; ++i)
        {
            newData[i] = m_data[i];
        }
        delete[] m_data;
        m_data = newData;
        m_capacity = newCapacity;
    }

    std::string* m_data;
    int m_size;
    int m_capacity;
};

class IntStack
{
public:
    IntStack()
    {
        m_capacity = kStartCapacity;
        m_size = 0;
        m_data = new int[m_capacity];
    }

    ~IntStack()
    {
        delete[] m_data;
    }

    IntStack(const IntStack& other) = delete;

    IntStack& operator=(const IntStack& other) = delete;

    void push(int value)
    {
        if (m_size == m_capacity)
        {
            grow(m_capacity * 2);
        }
        m_data[m_size] = value;
        ++m_size;
    }

    int pop()
    {
        if (m_size == 0)
        {
            return kNull;
        }
        --m_size;
        return m_data[m_size];
    }

    int top() const
    {
        if (m_size == 0)
        {
            return kNull;
        }
        return m_data[m_size - 1];
    }

    bool isEmpty() const
    {
        return m_size == 0;
    }

    int size() const
    {
        return m_size;
    }

    void clear()
    {
        m_size = 0;
    }

private:
    void grow(int newCapacity)
    {
        int* newData = new int[newCapacity];
        for (int i = 0; i < m_size; ++i)
        {
            newData[i] = m_data[i];
        }
        delete[] m_data;
        m_data = newData;
        m_capacity = newCapacity;
    }

    int* m_data;
    int m_size;
    int m_capacity;
};

class IntQueue
{
public:
    IntQueue()
    {
        m_capacity = kStartCapacity;
        m_size = 0;
        m_head = 0;
        m_data = new int[m_capacity];
    }

    ~IntQueue()
    {
        delete[] m_data;
    }

    IntQueue(const IntQueue& other) = delete;

    IntQueue& operator=(const IntQueue& other) = delete;

    void enqueue(int value)
    {
        if (m_size == m_capacity)
        {
            grow(m_capacity * 2);
        }
        int tail = (m_head + m_size) % m_capacity;
        m_data[tail] = value;
        ++m_size;
    }

    int dequeue()
    {
        if (m_size == 0)
        {
            return kNull;
        }
        int value = m_data[m_head];
        m_head = (m_head + 1) % m_capacity;
        --m_size;
        return value;
    }

    int front() const
    {
        if (m_size == 0)
        {
            return kNull;
        }
        return m_data[m_head];
    }

    bool isEmpty() const
    {
        return m_size == 0;
    }

    int size() const
    {
        return m_size;
    }

    void clear()
    {
        m_head = 0;
        m_size = 0;
    }

private:
    void grow(int newCapacity)
    {
        int* newData = new int[newCapacity];
        for (int i = 0; i < m_size; ++i)
        {
            newData[i] = m_data[(m_head + i) % m_capacity];
        }
        delete[] m_data;
        m_data = newData;
        m_capacity = newCapacity;
        m_head = 0;
    }

    int* m_data;
    int m_head;
    int m_size;
    int m_capacity;
};