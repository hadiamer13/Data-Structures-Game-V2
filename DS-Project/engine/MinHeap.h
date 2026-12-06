#pragma once

struct HeapItem
{
    int key;
    int vertex;
};

class MinHeap
{
public:
    MinHeap();

    ~MinHeap();

    MinHeap(const MinHeap& other) = delete;

    MinHeap& operator=(const MinHeap& other) = delete;

    void init(int capacityHint);

    void push(int key, int vertex);

    bool pop(int* outKey, int* outVertex);

    bool peek(int* outKey, int* outVertex) const;

    bool isEmpty() const;

    int size() const;

    void clear();

private:
    void ensureStorage();

    void grow(int newCapacity);

    void siftUp(int index);

    void siftDown(int index);

    void swapItems(int a, int b);

    HeapItem* m_items;
    int m_size;
    int m_capacity;
};