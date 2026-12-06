#pragma once

inline int minI(int a, int b)
{
    if (a < b)
    {
        return a;
    }
    return b;
}

inline int maxI(int a, int b)
{
    if (a > b)
    {
        return a;
    }
    return b;
}

inline float minF(float a, float b)
{
    if (a < b)
    {
        return a;
    }
    return b;
}

inline float maxF(float a, float b)
{
    if (a > b)
    {
        return a;
    }
    return b;
}

inline int absI(int a)
{
    if (a < 0)
    {
        return -a;
    }
    return a;
}

inline void swapInt(int* a, int* b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}