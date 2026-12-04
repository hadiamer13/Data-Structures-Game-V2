#include "../engine/MinHeap.h"

#include "../contracts/Util.h"

// Start capacity of the heap buffer. Grows by doubling.
inline const int kHeapStartCapacity = 8;

MinHeap::MinHeap()
{
    m_items = nullptr;
    m_size = 0;
    m_capacity = 0;
}

MinHeap::~MinHeap()
{
    delete[] m_items;
}

void MinHeap::init(int capacityHint)
{
    delete[] m_items;
    m_capacity = maxI(capacityHint, kHeapStartCapacity);
    m_items = new HeapItem[m_capacity];
    m_size = 0;
}

void MinHeap::push(int key, int vertex)
{
    ensureStorage();
    if (m_size == m_capacity)
    {
        grow(m_capacity * 2);
    }
    m_items[m_size].key = key;
    m_items[m_size].vertex = vertex;
    siftUp(m_size);
    ++m_size;
}

bool MinHeap::pop(int* outKey, int* outVertex)
{
    if (m_size == 0)
    {
        return false;
    }

    *outKey = m_items[0].key;
    *outVertex = m_items[0].vertex;

    --m_size;
    if (m_size > 0)
    {
        m_items[0] = m_items[m_size];
        siftDown(0);
    }
    return true;
}

bool MinHeap::peek(int* outKey, int* outVertex) const
{
    if (m_size == 0)
    {
        return false;
    }
    *outKey = m_items[0].key;
    *outVertex = m_items[0].vertex;
    return true;
}

bool MinHeap::isEmpty() const
{
    return m_size == 0;
}

int MinHeap::size() const
{
    return m_size;
}

void MinHeap::clear()
{
    m_size = 0;
}

void MinHeap::ensureStorage()
{
    if (m_items == nullptr)
    {
        init(kHeapStartCapacity);
    }
}

void MinHeap::grow(int newCapacity)
{
    HeapItem* newItems = new HeapItem[newCapacity];
    for (int i = 0; i < m_size; ++i)
    {
        newItems[i] = m_items[i];
    }
    delete[] m_items;
    m_items = newItems;
    m_capacity = newCapacity;
}

void MinHeap::siftUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;
        if (m_items[parent].key <= m_items[index].key)
        {
            return;
        }
        swapItems(parent, index);
        index = parent;
    }
}

void MinHeap::siftDown(int index)
{
    while (true)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;

        if (left < m_size && m_items[left].key < m_items[smallest].key)
        {
            smallest = left;
        }
        if (right < m_size && m_items[right].key < m_items[smallest].key)
        {
            smallest = right;
        }
        if (smallest == index)
        {
            return;
        }
        swapItems(index, smallest);
        index = smallest;
    }
}

void MinHeap::swapItems(int a, int b)
{
    HeapItem tmp = m_items[a];
    m_items[a] = m_items[b];
    m_items[b] = tmp;
}