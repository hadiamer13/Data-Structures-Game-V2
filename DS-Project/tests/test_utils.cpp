#include "..\third_party\doctest\doctest.h"

#include "../contracts/Containers.h"
#include "../contracts/Types.h"
#include "../engine/MinHeap.h"
#include "../engine/Sorting.h"
#include "../engine/UnionFind.h"

namespace
{
    // Copies n values from a plain array into an IntArray.
    void fillArray(IntArray* arr, const int* values, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            arr->push(values[i]);
        }
    }

    // Checks that keys are ascending and that each id still points to its original key.
    // originalKeys is the key array before sorting.
    void checkAligned(const IntArray& keys, const IntArray& ids, const int* originalKeys)
    {
        for (int i = 0; i + 1 < keys.size(); ++i)
        {
            CHECK(keys.get(i) <= keys.get(i + 1));
        }
        for (int i = 0; i < keys.size(); ++i)
        {
            CHECK(keys.get(i) == originalKeys[ids.get(i)]);
        }
    }
}

// ---------------------------------------------------------------- Sorting

TEST_CASE("Sorting: insertion sort orders [5,3,8,1,1,9] and keeps ids aligned")
{
    const int original[] = { 5, 3, 8, 1, 1, 9 };
    IntArray keys;
    IntArray ids;
    fillArray(&keys, original, 6);
    for (int i = 0; i < 6; ++i)
    {
        ids.push(i);
    }

    insertionSortByKey(&keys, &ids);

    CHECK(keys.get(0) == 1);
    CHECK(keys.get(1) == 1);
    CHECK(keys.get(2) == 3);
    CHECK(keys.get(3) == 5);
    CHECK(keys.get(4) == 8);
    CHECK(keys.get(5) == 9);
    checkAligned(keys, ids, original);
}

TEST_CASE("Sorting: merge sort orders [5,3,8,1,1,9] and keeps ids aligned")
{
    const int original[] = { 5, 3, 8, 1, 1, 9 };
    IntArray keys;
    IntArray ids;
    fillArray(&keys, original, 6);
    for (int i = 0; i < 6; ++i)
    {
        ids.push(i);
    }

    mergeSortByKey(&keys, &ids);

    CHECK(keys.get(0) == 1);
    CHECK(keys.get(1) == 1);
    CHECK(keys.get(2) == 3);
    CHECK(keys.get(3) == 5);
    CHECK(keys.get(4) == 8);
    CHECK(keys.get(5) == 9);
    checkAligned(keys, ids, original);
}

TEST_CASE("Sorting: merge sort is stable for equal keys")
{
    // Keys 1 appear at ids 1 and 3; keys 2 appear at ids 0 and 2.
    // A stable sort keeps 1,3 in that order and 0,2 in that order.
    const int original[] = { 2, 1, 2, 1 };
    IntArray keys;
    IntArray ids;
    fillArray(&keys, original, 4);
    for (int i = 0; i < 4; ++i)
    {
        ids.push(i);
    }

    mergeSortByKey(&keys, &ids);

    CHECK(ids.get(0) == 1);
    CHECK(ids.get(1) == 3);
    CHECK(ids.get(2) == 0);
    CHECK(ids.get(3) == 2);
}

TEST_CASE("Sorting: empty and single-element inputs are unchanged")
{
    IntArray keys;
    IntArray ids;
    insertionSortByKey(&keys, &ids);
    mergeSortByKey(&keys, &ids);
    CHECK(keys.size() == 0);
    CHECK(ids.size() == 0);

    keys.push(7);
    ids.push(0);
    insertionSortByKey(&keys, &ids);
    CHECK(keys.get(0) == 7);
    CHECK(ids.get(0) == 0);

    mergeSortByKey(&keys, &ids);
    CHECK(keys.get(0) == 7);
    CHECK(ids.get(0) == 0);
}

// ---------------------------------------------------------------- MinHeap

TEST_CASE("MinHeap: pops 15 shuffled keys in ascending order")
{
    const int keysIn[] = { 9, 4, 12, 1, 7, 15, 3, 8, 11, 2, 14, 6, 5, 13, 10 };
    MinHeap heap;
    heap.init(4);
    for (int i = 0; i < 15; ++i)
    {
        heap.push(keysIn[i], i);
    }
    CHECK(heap.size() == 15);

    int previous = kNull;
    for (int i = 0; i < 15; ++i)
    {
        int key = kNull;
        int vertex = kNull;
        REQUIRE(heap.pop(&key, &vertex) == true);
        CHECK(key == i + 1);
        CHECK(key >= previous);
        CHECK(keysIn[vertex] == key);
        previous = key;
    }
    CHECK(heap.isEmpty() == true);
}

TEST_CASE("MinHeap: pop on empty returns false and peek does not remove")
{
    MinHeap heap;
    int key = kNull;
    int vertex = kNull;
    CHECK(heap.pop(&key, &vertex) == false);
    CHECK(heap.peek(&key, &vertex) == false);

    heap.push(5, 42);
    CHECK(heap.peek(&key, &vertex) == true);
    CHECK(key == 5);
    CHECK(vertex == 42);
    CHECK(heap.size() == 1);

    CHECK(heap.pop(&key, &vertex) == true);
    CHECK(key == 5);
    CHECK(vertex == 42);
    CHECK(heap.isEmpty() == true);
}

TEST_CASE("MinHeap: growth past the initial capacity keeps heap order")
{
    MinHeap heap;
    heap.init(2);
    for (int i = 20; i >= 1; --i)
    {
        heap.push(i, i);
    }
    CHECK(heap.size() == 20);

    for (int i = 1; i <= 20; ++i)
    {
        int key = kNull;
        int vertex = kNull;
        REQUIRE(heap.pop(&key, &vertex) == true);
        CHECK(key == i);
    }
}

TEST_CASE("MinHeap: clear empties the heap")
{
    MinHeap heap;
    heap.push(1, 1);
    heap.push(2, 2);
    heap.clear();
    CHECK(heap.size() == 0);
    CHECK(heap.isEmpty() == true);
}

// ---------------------------------------------------------------- UnionFind

TEST_CASE("UnionFind: two unions on five elements leave three components")
{
    UnionFind uf;
    uf.init(5);
    CHECK(uf.componentCount() == 5);
    CHECK(uf.unite(0, 1) == true);
    CHECK(uf.unite(2, 3) == true);
    CHECK(uf.componentCount() == 3);
}

TEST_CASE("UnionFind: uniting two members of the same set returns false")
{
    UnionFind uf;
    uf.init(5);
    CHECK(uf.unite(0, 1) == true);
    CHECK(uf.unite(0, 1) == false);
    CHECK(uf.unite(1, 0) == false);
    CHECK(uf.componentCount() == 4);
}

TEST_CASE("UnionFind: members of one set share a root")
{
    UnionFind uf;
    uf.init(5);
    uf.unite(0, 1);
    uf.unite(1, 2);
    int root = uf.find(0);
    CHECK(uf.find(1) == root);
    CHECK(uf.find(2) == root);
    CHECK(uf.componentCount() == 3);
}

TEST_CASE("UnionFind: connected is false until the sets are united")
{
    UnionFind uf;
    uf.init(5);
    uf.unite(0, 1);
    CHECK(uf.connected(0, 4) == false);
    CHECK(uf.connected(0, 1) == true);
    uf.unite(1, 4);
    CHECK(uf.connected(0, 4) == true);
}

TEST_CASE("UnionFind: find returns kNull for an out-of-range id")
{
    UnionFind uf;
    uf.init(3);
    CHECK(uf.find(-1) == kNull);
    CHECK(uf.find(3) == kNull);
    CHECK(uf.unite(-1, 0) == false);
    CHECK(uf.connected(-1, 0) == false);
}