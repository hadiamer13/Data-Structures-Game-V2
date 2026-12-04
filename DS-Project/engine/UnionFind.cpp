#include "../engine/UnionFind.h"

#include "../contracts/Util.h"

UnionFind::UnionFind()
{
    m_components = 0;
}

void UnionFind::init(int n)
{
    m_parent.clear();
    m_rank.clear();
    for (int i = 0; i < n; ++i)
    {
        m_parent.push(i);
        m_rank.push(0);
    }
    m_components = n;
}

int UnionFind::find(int x)
{
    if (x < 0 || x >= m_parent.size())
    {
        return kNull;
    }

    // First pass: walk up to the root.
    int root = x;
    while (m_parent.get(root) != root)
    {
        root = m_parent.get(root);
    }

    // Second pass: point every node on the path directly at the root.
    int current = x;
    while (current != root)
    {
        int next = m_parent.get(current);
        m_parent.set(current, root);
        current = next;
    }
    return root;
}

bool UnionFind::unite(int a, int b)
{
    int rootA = find(a);
    int rootB = find(b);
    if (rootA == kNull || rootB == kNull || rootA == rootB)
    {
        return false;
    }

    // Attach the root with the smaller rank under the other root.
    if (m_rank.get(rootA) < m_rank.get(rootB))
    {
        swapInt(&rootA, &rootB);
    }
    m_parent.set(rootB, rootA);
    if (m_rank.get(rootA) == m_rank.get(rootB))
    {
        m_rank.set(rootA, m_rank.get(rootA) + 1);
    }
    --m_components;
    return true;
}

bool UnionFind::connected(int a, int b)
{
    int rootA = find(a);
    int rootB = find(b);
    if (rootA == kNull || rootB == kNull)
    {
        return false;
    }
    return rootA == rootB;
}

int UnionFind::componentCount() const
{
    return m_components;
}