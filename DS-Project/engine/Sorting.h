#pragma once

// Own sorting routines for Kruskal. No std::sort and no <algorithm>.
// Each routine sorts a key array ascending and moves a parallel id array with it.
// Both arrays must have the same size. If they differ, nothing is sorted.

#include "../contracts/Containers.h"

// Sorts keys ascending with insertion sort and moves ids with them.
// Stable, O(n^2), intended for small inputs.
void insertionSortByKey(IntArray* keys, IntArray* ids);

// Sorts keys ascending with merge sort and moves ids with them.
// Stable (equal keys keep their original order), O(n log n).
// Recursion depth is O(log n), which is allowed because sorting is not a stepping algorithm.
void mergeSortByKey(IntArray* keys, IntArray* ids);