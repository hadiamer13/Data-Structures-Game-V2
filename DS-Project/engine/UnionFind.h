#pragma once

// Disjoint-set structure for Kruskal and connectivity checks.
// Uses path compression (two-pass, no recursion) and union by rank.

#include "../contracts/Containers.h"

class UnionFind
{
public:
    // Creates an empty structure. Call init before use.
    UnionFind();

    // Makes n elements, each in its own set, numbered 0 to n-1.
    void init(int n);

    // Returns the root of the set containing x, or kNull if x is out of range.
    int find(int x);

    // Merges the sets of a and b. Returns true if they were in different sets.
    bool unite(int a, int b);

    // Returns true if a and b are in the same set.
    bool connected(int a, int b);

    // Returns the number of disjoint sets.
    int componentCount() const;

private:
    IntArray m_parent;
    IntArray m_rank;
    int m_components;
};