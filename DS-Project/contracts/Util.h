#pragma once

// Own replacements for std::min, std::max, std::swap and std::abs.
// Header-only: every function is inline.

// Returns the smaller of two ints.
inline int minI(int a, int b)
{
    if (a < b)
    {
        return a;
    }
    return b;
}

// Returns the larger of two ints.
inline int maxI(int a, int b)
{
    if (a > b)
    {
        return a;
    }
    return b;
}

// Returns the smaller of two floats.
inline float minF(float a, float b)
{
    if (a < b)
    {
        return a;
    }
    return b;
}

// Returns the larger of two floats.
inline float maxF(float a, float b)
{
    if (a > b)
    {
        return a;
    }
    return b;
}

// Returns the absolute value of an int.
inline int absI(int a)
{
    if (a < 0)
    {
        return -a;
    }
    return a;
}

// Swaps the two ints that the pointers refer to.
inline void swapInt(int* a, int* b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}