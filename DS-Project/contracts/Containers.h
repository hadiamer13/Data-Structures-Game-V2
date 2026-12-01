#pragma once

// Own fixed-type containers. No templates and no STL containers, except std::string.
// Each class owns its raw memory and cannot be copied.
// Header-only: all member functions are defined in the class body.

#include <string>

#include "Types.h"
#include "Util.h"

// Starting capacity of every container. Grows by doubling.
inline const int kStartCapacity = 8;

// Growable array of ints (vertex ids, distances, parents, flows).
class IntArray
{
public:
    // Creates an empty array with the start capacity.
    IntArray()
    {
        m_capacity = kStartCapacity;
        m_size = 0;
        m_data = new int[m_capacity];
    }

    // Frees the owned buffer.
    ~IntArray()
    {
        delete[] m_data;
    }

    // Copying is not allowed, so ownership is never duplicated.
    IntArray(const IntArray& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    IntArray& operator=(const IntArray& other) = delete;

    // Appends a value at the end, growing if needed.
    void push(int value)
    {
        if (m_size == m_capacity)
        {
            grow(m_capacity * 2);
        }
        m_data[m_size] = value;
        ++m_size;
    }

    // Returns the value at index, or kNull if index is out of range.
    int get(int index) const
    {
        if (index < 0 || index >= m_size)
        {
            return kNull;
        }
        return m_data[index];
    }

    // Overwrites the value at index; ignored if index is out of range.
    void set(int index, int value)
    {
        if (index < 0 || index >= m_size)
        {
            return;
        }
        m_data[index] = value;
    }

    // Returns the number of stored values.
    int size() const
    {
        return m_size;
    }

    // Removes all values but keeps the capacity.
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
    // Moves the stored values into a new buffer of the given capacity.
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

// Growable array of edge ids. Same behaviour as IntArray, kept as its own class.
class EdgeArray
{
public:
    // Creates an empty array with the start capacity.
    EdgeArray()
    {
        m_capacity = kStartCapacity;
        m_size = 0;
        m_data = new int[m_capacity];
    }

    // Frees the owned buffer.
    ~EdgeArray()
    {
        delete[] m_data;
    }

    // Copying is not allowed, so ownership is never duplicated.
    EdgeArray(const EdgeArray& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    EdgeArray& operator=(const EdgeArray& other) = delete;

    // Appends an edge id at the end, growing if needed.
    void push(int value)
    {
        if (m_size == m_capacity)
        {
            grow(m_capacity * 2);
        }
        m_data[m_size] = value;
        ++m_size;
    }

    // Returns the edge id at index, or kNull if index is out of range.
    int get(int index) const
    {
        if (index < 0 || index >= m_size)
        {
            return kNull;
        }
        return m_data[index];
    }

    // Overwrites the edge id at index; ignored if index is out of range.
    void set(int index, int value)
    {
        if (index < 0 || index >= m_size)
        {
            return;
        }
        m_data[index] = value;
    }

    // Returns the number of stored edge ids.
    int size() const
    {
        return m_size;
    }

    // Removes all edge ids but keeps the capacity.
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
    // Moves the stored edge ids into a new buffer of the given capacity.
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

// Growable array of strings (labels, messages).
class StringArray
{
public:
    // Creates an empty array with the start capacity.
    StringArray()
    {
        m_capacity = kStartCapacity;
        m_size = 0;
        m_data = new std::string[m_capacity];
    }

    // Frees the owned buffer.
    ~StringArray()
    {
        delete[] m_data;
    }

    // Copying is not allowed, so ownership is never duplicated.
    StringArray(const StringArray& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    StringArray& operator=(const StringArray& other) = delete;

    // Appends a string at the end, growing if needed.
    void push(const std::string& value)
    {
        if (m_size == m_capacity)
        {
            grow(m_capacity * 2);
        }
        m_data[m_size] = value;
        ++m_size;
    }

    // Returns the string at index, or an empty string if index is out of range.
    std::string get(int index) const
    {
        if (index < 0 || index >= m_size)
        {
            return std::string();
        }
        return m_data[index];
    }

    // Returns the number of stored strings.
    int size() const
    {
        return m_size;
    }

    // Removes all strings but keeps the capacity.
    void clear()
    {
        m_size = 0;
    }

private:
    // Moves the stored strings into a new buffer of the given capacity.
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

// Last-in, first-out stack of ints (used for DFS).
class IntStack
{
public:
    // Creates an empty stack with the start capacity.
    IntStack()
    {
        m_capacity = kStartCapacity;
        m_size = 0;
        m_data = new int[m_capacity];
    }

    // Frees the owned buffer.
    ~IntStack()
    {
        delete[] m_data;
    }

    // Copying is not allowed, so ownership is never duplicated.
    IntStack(const IntStack& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    IntStack& operator=(const IntStack& other) = delete;

    // Pushes a value on top, growing if needed.
    void push(int value)
    {
        if (m_size == m_capacity)
        {
            grow(m_capacity * 2);
        }
        m_data[m_size] = value;
        ++m_size;
    }

    // Removes and returns the top value, or kNull if the stack is empty.
    int pop()
    {
        if (m_size == 0)
        {
            return kNull;
        }
        --m_size;
        return m_data[m_size];
    }

    // Returns the top value without removing it, or kNull if the stack is empty.
    int top() const
    {
        if (m_size == 0)
        {
            return kNull;
        }
        return m_data[m_size - 1];
    }

    // Returns true if the stack holds no values.
    bool isEmpty() const
    {
        return m_size == 0;
    }

    // Returns the number of stored values.
    int size() const
    {
        return m_size;
    }

    // Removes all values but keeps the capacity.
    void clear()
    {
        m_size = 0;
    }

private:
    // Moves the stored values into a new buffer of the given capacity.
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

// First-in, first-out queue of ints (used for BFS and Kahn). Circular buffer.
class IntQueue
{
public:
    // Creates an empty queue with the start capacity.
    IntQueue()
    {
        m_capacity = kStartCapacity;
        m_size = 0;
        m_head = 0;
        m_data = new int[m_capacity];
    }

    // Frees the owned buffer.
    ~IntQueue()
    {
        delete[] m_data;
    }

    // Copying is not allowed, so ownership is never duplicated.
    IntQueue(const IntQueue& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    IntQueue& operator=(const IntQueue& other) = delete;

    // Adds a value at the back, growing if the buffer is full.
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

    // Removes and returns the front value, or kNull if the queue is empty.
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

    // Returns the front value without removing it, or kNull if the queue is empty.
    int front() const
    {
        if (m_size == 0)
        {
            return kNull;
        }
        return m_data[m_head];
    }

    // Returns true if the queue holds no values.
    bool isEmpty() const
    {
        return m_size == 0;
    }

    // Returns the number of stored values.
    int size() const
    {
        return m_size;
    }

    // Removes all values but keeps the capacity.
    void clear()
    {
        m_head = 0;
        m_size = 0;
    }

private:
    // Copies values into a new buffer in FIFO order, starting at index 0.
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