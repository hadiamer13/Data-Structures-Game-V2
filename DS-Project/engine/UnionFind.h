#pragma once

#include "../contracts/Containers.h"

class UnionFind
{
public:
    UnionFind();

    void init(int n);

    int find(int x);

    bool unite(int a, int b);

    bool connected(int a, int b);

    int componentCount() const;

private:
    IntArray m_parent;
    IntArray m_rank;
    int m_components;
};