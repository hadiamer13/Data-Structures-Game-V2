#include "..\third_party\doctest\doctest.h"

#include <string>

#include "..\contracts\Containers.h"
#include "..\contracts\Types.h"

TEST_CASE("IntArray: push 20 values forces growth and keeps order")
{
    IntArray arr;
    for (int i = 0; i < 20; ++i)
    {
        arr.push(i * 10);
    }
    REQUIRE(arr.size() == 20);
    for (int i = 0; i < 20; ++i)
    {
        CHECK(arr.get(i) == i * 10);
    }
}

TEST_CASE("IntArray: out-of-range get returns kNull")
{
    IntArray arr;
    arr.push(5);
    arr.push(6);
    CHECK(arr.get(-1) == kNull);
    CHECK(arr.get(arr.size()) == kNull);
    CHECK(arr.get(100) == kNull);
}

TEST_CASE("IntArray: set changes a valid index and ignores an invalid one")
{
    IntArray arr;
    arr.push(1);
    arr.push(2);
    arr.set(0, 99);
    arr.set(5, 77);
    CHECK(arr.get(0) == 99);
    CHECK(arr.get(1) == 2);
    CHECK(arr.size() == 2);
}

TEST_CASE("IntArray: clear sets size to 0 and push works again")
{
    IntArray arr;
    for (int i = 0; i < 12; ++i)
    {
        arr.push(i);
    }
    arr.clear();
    CHECK(arr.size() == 0);
    CHECK(arr.get(0) == kNull);
    arr.push(7);
    CHECK(arr.size() == 1);
    CHECK(arr.get(0) == 7);
}

TEST_CASE("IntArray: reserve grows capacity without changing values")
{
    IntArray arr;
    arr.push(3);
    arr.push(4);
    arr.reserve(50);
    CHECK(arr.size() == 2);
    CHECK(arr.get(0) == 3);
    CHECK(arr.get(1) == 4);
    for (int i = 0; i < 48; ++i)
    {
        arr.push(i);
    }
    CHECK(arr.size() == 50);
}

TEST_CASE("EdgeArray: push 20 values forces growth and keeps order")
{
    EdgeArray arr;
    for (int i = 0; i < 20; ++i)
    {
        arr.push(i + 100);
    }
    REQUIRE(arr.size() == 20);
    for (int i = 0; i < 20; ++i)
    {
        CHECK(arr.get(i) == i + 100);
    }
    CHECK(arr.get(-1) == kNull);
    CHECK(arr.get(20) == kNull);
}

TEST_CASE("EdgeArray: clear sets size to 0 and push works again")
{
    EdgeArray arr;
    arr.push(4);
    arr.clear();
    CHECK(arr.size() == 0);
    arr.push(8);
    CHECK(arr.get(0) == 8);
}

TEST_CASE("StringArray: push and get, including growth")
{
    StringArray arr;
    arr.push("Vault");
    arr.push("Airfield");
    CHECK(arr.size() == 2);
    CHECK(arr.get(0) == "Vault");
    CHECK(arr.get(1) == "Airfield");

    for (int i = 0; i < 15; ++i)
    {
        arr.push("district");
    }
    CHECK(arr.size() == 17);
    CHECK(arr.get(0) == "Vault");
    CHECK(arr.get(16) == "district");
}

TEST_CASE("StringArray: out-of-range get returns an empty string")
{
    StringArray arr;
    arr.push("only");
    CHECK(arr.get(-1) == std::string());
    CHECK(arr.get(1) == std::string());
    CHECK(arr.get(50) == std::string());
}

TEST_CASE("StringArray: clear sets size to 0")
{
    StringArray arr;
    arr.push("a");
    arr.clear();
    CHECK(arr.size() == 0);
    CHECK(arr.get(0) == std::string());
}

TEST_CASE("IntStack: LIFO order for 5 pushes")
{
    IntStack st;
    for (int i = 1; i <= 5; ++i)
    {
        st.push(i);
    }
    CHECK(st.size() == 5);
    CHECK(st.isEmpty() == false);
    CHECK(st.top() == 5);
    CHECK(st.pop() == 5);
    CHECK(st.pop() == 4);
    CHECK(st.pop() == 3);
    CHECK(st.pop() == 2);
    CHECK(st.pop() == 1);
    CHECK(st.isEmpty() == true);
}

TEST_CASE("IntStack: pop and top on empty return kNull")
{
    IntStack st;
    CHECK(st.pop() == kNull);
    CHECK(st.top() == kNull);
    CHECK(st.size() == 0);
}

TEST_CASE("IntStack: growth past start capacity keeps LIFO order")
{
    IntStack st;
    for (int i = 0; i < 20; ++i)
    {
        st.push(i);
    }
    CHECK(st.size() == 20);
    for (int i = 19; i >= 0; --i)
    {
        CHECK(st.pop() == i);
    }
    CHECK(st.isEmpty() == true);
}

TEST_CASE("IntQueue: FIFO order over 20 enqueues with interleaved dequeues")
{
    IntQueue q;
    int expected = 0;
    for (int i = 0; i < 20; ++i)
    {
        q.enqueue(i);
        if (i % 3 == 2)
        {
            CHECK(q.dequeue() == expected);
            ++expected;
        }
    }
    while (q.isEmpty() == false)
    {
        CHECK(q.dequeue() == expected);
        ++expected;
    }
    CHECK(expected == 20);
}

TEST_CASE("IntQueue: dequeue and front on empty return kNull")
{
    IntQueue q;
    CHECK(q.dequeue() == kNull);
    CHECK(q.front() == kNull);
    CHECK(q.isEmpty() == true);
    CHECK(q.size() == 0);
}

TEST_CASE("IntQueue: wrap-around keeps order (enqueue 6, dequeue 4, enqueue 10)")
{
    IntQueue q;
    for (int i = 1; i <= 6; ++i)
    {
        q.enqueue(i);
    }
    for (int k = 0; k < 4; ++k)
    {
        CHECK(q.dequeue() == 1 + k);
    }
    CHECK(q.size() == 2);
    CHECK(q.front() == 5);

    for (int i = 7; i <= 16; ++i)
    {
        q.enqueue(i);
    }
    CHECK(q.size() == 12);
    for (int v = 5; v <= 16; ++v)
    {
        CHECK(q.dequeue() == v);
    }
    CHECK(q.isEmpty() == true);
}

TEST_CASE("IntQueue: wrap and growth happen together and keep FIFO order")
{
    // Start capacity 8. After the first 6 enqueues and 4 dequeues, head is 4.
    // Enqueuing 7..12 wraps the tail around index 0. Enqueuing 13 then finds
    // the buffer full (size 8) and must grow while the contents are wrapped.
    IntQueue q;
    for (int i = 1; i <= 6; ++i)
    {
        q.enqueue(i);
    }
    for (int k = 0; k < 4; ++k)
    {
        q.dequeue();
    }
    for (int i = 7; i <= 13; ++i)
    {
        q.enqueue(i);
    }
    CHECK(q.size() == 9);
    CHECK(q.front() == 5);

    for (int i = 14; i <= 30; ++i)
    {
        q.enqueue(i);
    }
    CHECK(q.size() == 26);

    int expected = 5;
    while (q.isEmpty() == false)
    {
        CHECK(q.dequeue() == expected);
        ++expected;
    }
    CHECK(expected == 31);
}