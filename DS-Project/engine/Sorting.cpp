#include "../engine/Sorting.h"

namespace
{
    // Merges the sorted ranges [lo, mid) and [mid, hi) back into keys and ids.
    // Takes from the left range when keys are equal, which keeps the sort stable.
    void mergeRanges(IntArray* keys, IntArray* ids, IntArray* tmpKeys, IntArray* tmpIds,
        int lo, int mid, int hi)
    {
        int left = lo;
        int right = mid;
        int out = lo;

        while (left < mid && right < hi)
        {
            if (keys->get(left) <= keys->get(right))
            {
                tmpKeys->set(out, keys->get(left));
                tmpIds->set(out, ids->get(left));
                ++left;
            }
            else
            {
                tmpKeys->set(out, keys->get(right));
                tmpIds->set(out, ids->get(right));
                ++right;
            }
            ++out;
        }

        while (left < mid)
        {
            tmpKeys->set(out, keys->get(left));
            tmpIds->set(out, ids->get(left));
            ++left;
            ++out;
        }

        while (right < hi)
        {
            tmpKeys->set(out, keys->get(right));
            tmpIds->set(out, ids->get(right));
            ++right;
            ++out;
        }

        for (int i = lo; i < hi; ++i)
        {
            keys->set(i, tmpKeys->get(i));
            ids->set(i, tmpIds->get(i));
        }
    }

    // Sorts the half-open index range [lo, hi) by splitting it and merging the halves.
    void sortRange(IntArray* keys, IntArray* ids, IntArray* tmpKeys, IntArray* tmpIds, int lo, int hi)
    {
        if (hi - lo < 2)
        {
            return;
        }
        int mid = lo + (hi - lo) / 2;
        sortRange(keys, ids, tmpKeys, tmpIds, lo, mid);
        sortRange(keys, ids, tmpKeys, tmpIds, mid, hi);
        mergeRanges(keys, ids, tmpKeys, tmpIds, lo, mid, hi);
    }
}

void insertionSortByKey(IntArray* keys, IntArray* ids)
{
    int n = keys->size();
    if (n != ids->size())
    {
        return;
    }

    for (int i = 1; i < n; ++i)
    {
        int key = keys->get(i);
        int id = ids->get(i);
        int j = i - 1;
        while (j >= 0 && keys->get(j) > key)
        {
            keys->set(j + 1, keys->get(j));
            ids->set(j + 1, ids->get(j));
            --j;
        }
        keys->set(j + 1, key);
        ids->set(j + 1, id);
    }
}

void mergeSortByKey(IntArray* keys, IntArray* ids)
{
    int n = keys->size();
    if (n != ids->size() || n < 2)
    {
        return;
    }

    IntArray tmpKeys;
    IntArray tmpIds;
    for (int i = 0; i < n; ++i)
    {
        tmpKeys.push(0);
        tmpIds.push(0);
    }

    sortRange(keys, ids, &tmpKeys, &tmpIds, 0, n);
}