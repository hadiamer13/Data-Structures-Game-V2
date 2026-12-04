#pragma once

// Binary min-heap of (key, vertex) items, used by Dijkstra and Prim.
// Uses lazy deletion: there is no decrease-key. Callers push again and skip stale entries.
// Smaller keys come out first. Equal keys have no required order.

// One heap entry: a priority key and the vertex it belongs to.
struct HeapItem
{
    int key;
    int vertex;
};

class MinHeap
{
public:
    // Creates an empty heap with no storage. Storage is allocated on first use.
    MinHeap();

    // Frees the owned buffer.
    ~MinHeap();

    // Copying is not allowed, so ownership is never duplicated.
    MinHeap(const MinHeap& other) = delete;

    // Copying is not allowed, so ownership is never duplicated.
    MinHeap& operator=(const MinHeap& other) = delete;

    // Clears the heap and allocates storage for at least capacityHint items.
    void init(int capacityHint);

    // Adds an item with the given key and vertex. Grows the buffer if needed.
    void push(int key, int vertex);

    // Removes the item with the smallest key. Returns false if the heap is empty.
    // outKey and outVertex must not be nullptr.
    bool pop(int* outKey, int* outVertex);

    // Reads the item with the smallest key without removing it. Returns false if empty.
    // outKey and outVertex must not be nullptr.
    bool peek(int* outKey, int* outVertex) const;

    // Returns true if the heap holds no items.
    bool isEmpty() const;

    // Returns the number of items in the heap.
    int size() const;

    // Removes all items but keeps the capacity.
    void clear();

private:
    // Allocates the start-size buffer if no storage exists yet.
    void ensureStorage();

    // Moves the items into a new buffer of the given capacity.
    void grow(int newCapacity);

    // Moves the item at index up until its parent is not larger.
    void siftUp(int index);

    // Moves the item at index down until both children are not smaller.
    void siftDown(int index);

    // Swaps the two items at the given indices.
    void swapItems(int a, int b);

    HeapItem* m_items;
    int m_size;
    int m_capacity;
};