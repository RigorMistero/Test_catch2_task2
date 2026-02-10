#include <catch2/catch_test_macros.hpp>
#include <stdexcept>

struct ListNode
{
public:
    ListNode(int value, ListNode* prev = nullptr, ListNode* next = nullptr)
        : value(value), prev(prev), next(next)
    {
        if (prev != nullptr) prev->next = this;
        if (next != nullptr) next->prev = this;
    }

public:
    int value;
    ListNode* prev;
    ListNode* next;
};


class List
{
public:
    List()
        : m_head(new ListNode(static_cast<int>(0))), m_size(0),
        m_tail(new ListNode(0, m_head))
    {
    }

    virtual ~List()
    {
        Clear();
        delete m_head;
        delete m_tail;
    }

    bool Empty() { return m_size == 0; }

    unsigned long Size() { return m_size; }

    void PushFront(int value)
    {
        new ListNode(value, m_head, m_head->next);
        ++m_size;
    }

    void PushBack(int value)
    {
        new ListNode(value, m_tail->prev, m_tail);
        ++m_size;
    }

    int PopFront()
    {
        if (Empty()) throw std::runtime_error("list is empty");
        auto node = extractPrev(m_head->next->next);
        int ret = node->value;
        delete node;
        return ret;
    }

    int PopBack()
    {
        if (Empty()) throw std::runtime_error("list is empty");
        auto node = extractPrev(m_tail);
        int ret = node->value;
        delete node;
        return ret;
    }

    void Clear()
    {
        auto current = m_head->next;
        while (current != m_tail)
        {
            current = current->next;
            delete extractPrev(current);
        }
    }

private:
    ListNode* extractPrev(ListNode* node)
    {
        auto target = node->prev;
        target->prev->next = target->next;
        target->next->prev = target->prev;
        --m_size;
        return target;
    }

private:
    ListNode* m_head;
    ListNode* m_tail;
    unsigned long m_size;
};

// Testing PushBack
TEST_CASE("PushBack adds elements to the end of list", "[List]")
{
    List list;

    SECTION("Single element added with PushBack")
    {
        list.PushBack(42);
        REQUIRE(list.Size() == 1);
        REQUIRE_FALSE(list.Empty());
    }

    SECTION("Multiple elements maintain order with PushBack")
    {
        list.PushBack(1);
        list.PushBack(2);
        list.PushBack(3);

        REQUIRE(list.Size() == 3);
        REQUIRE(list.PopFront() == 1);  // First added
        REQUIRE(list.PopFront() == 2);
        REQUIRE(list.PopFront() == 3);  // Last added
    }

    SECTION("PushBack correctly updates size")
    {
        REQUIRE(list.Size() == 0);
        list.PushBack(10);
        REQUIRE(list.Size() == 1);
        list.PushBack(20);
        REQUIRE(list.Size() == 2);
        list.PushBack(30);
        REQUIRE(list.Size() == 3);
    }
}

// Testing PushFront
TEST_CASE("PushFront adds elements to the beginning of list", "[List]")
{
    List list;

    SECTION("Single element added with PushFront")
    {
        list.PushFront(99);
        REQUIRE(list.Size() == 1);
        REQUIRE_FALSE(list.Empty());
    }

    SECTION("Multiple elements maintain reverse order with PushFront")
    {
        list.PushFront(1);
        list.PushFront(2);
        list.PushFront(3);

        REQUIRE(list.Size() == 3);
        REQUIRE(list.PopFront() == 3);  // Last added (1st in list)
        REQUIRE(list.PopFront() == 2);
        REQUIRE(list.PopFront() == 1);  // first added (last in list)
    }

    SECTION("PushFront correctly updates size")
    {
        REQUIRE(list.Size() == 0);
        list.PushFront(10);
        REQUIRE(list.Size() == 1);
        list.PushFront(20);
        REQUIRE(list.Size() == 2);
        list.PushFront(30);
        REQUIRE(list.Size() == 3);
    }
}

// Testing PopBack
TEST_CASE("PopBack removes elements from the end of list", "[List]")
{
    SECTION("PopBack on empty list throws exception")
    {
        List list;
        REQUIRE_THROWS_AS(list.PopBack(), std::runtime_error);
        REQUIRE(list.Empty());
    }

    SECTION("PopBack returns correct value for single element")
    {
        List list;
        list.PushBack(42);
        REQUIRE(list.PopBack() == 42);
        REQUIRE(list.Empty());
    }

    SECTION("PopBack returns elements in reverse order of PushBack")
    {
        List list;
        list.PushBack(1);
        list.PushBack(2);
        list.PushBack(3);

        REQUIRE(list.PopBack() == 3);  // Last added
        REQUIRE(list.PopBack() == 2);
        REQUIRE(list.PopBack() == 1);  // First added
        REQUIRE(list.Empty());
    }

    SECTION("PopBack correctly updates size")
    {
        List list;
        list.PushBack(10);
        list.PushBack(20);
        list.PushBack(30);

        REQUIRE(list.Size() == 3);
        list.PopBack();
        REQUIRE(list.Size() == 2);
        list.PopBack();
        REQUIRE(list.Size() == 1);
        list.PopBack();
        REQUIRE(list.Size() == 0);
    }

    SECTION("PopBack works after PushFront")
    {
        List list;
        list.PushFront(3);
        list.PushFront(2);
        list.PushFront(1);

        REQUIRE(list.PopBack() == 3);  // First added with PushFront
        REQUIRE(list.PopBack() == 2);
        REQUIRE(list.PopBack() == 1);  // Last added with PushFront
    }
}

// Testing PopFront
TEST_CASE("PopFront removes elements from the beginning of list", "[List]")
{
    SECTION("PopFront on empty list throws exception")
    {
        List list;
        REQUIRE_THROWS_AS(list.PopFront(), std::runtime_error);
        REQUIRE(list.Empty());
    }

    SECTION("PopFront returns correct value for single element")
    {
        List list;
        list.PushFront(42);
        REQUIRE(list.PopFront() == 42);
        REQUIRE(list.Empty());
    }

    SECTION("PopFront returns elements in order of PushBack")
    {
        List list;
        list.PushBack(1);
        list.PushBack(2);
        list.PushBack(3);

        REQUIRE(list.PopFront() == 1);  // 1st added
        REQUIRE(list.PopFront() == 2);
        REQUIRE(list.PopFront() == 3);  // last added
        REQUIRE(list.Empty());
    }

    SECTION("PopFront correctly updates size")
    {
        List list;
        list.PushBack(10);
        list.PushBack(20);
        list.PushBack(30);

        REQUIRE(list.Size() == 3);
        list.PopFront();
        REQUIRE(list.Size() == 2);
        list.PopFront();
        REQUIRE(list.Size() == 1);
        list.PopFront();
        REQUIRE(list.Size() == 0);
    }

    SECTION("PopFront works after PushFront")
    {
        List list;
        list.PushFront(3);
        list.PushFront(2);
        list.PushFront(1);

        REQUIRE(list.PopFront() == 1);  // Last added with PushFront
        REQUIRE(list.PopFront() == 2);
        REQUIRE(list.PopFront() == 3);  // First added with PushFront
    }
}

// Complex scenario 
TEST_CASE("Complex usage scenario with all operations", "[List]")
{
    List list;

    SECTION("Scenario 1: Mixed PushBack and PushFront with PopBack and PopFront")
    {
        // Adding elements as first and last 
        list.PushBack(1);     // [1]
        list.PushFront(2);    // [2, 1]
        list.PushBack(3);     // [2, 1, 3]
        list.PushFront(4);    // [4, 2, 1, 3]

        REQUIRE(list.Size() == 4);

        // Deleting first and last
        REQUIRE(list.PopFront() == 4);  // [2, 1, 3]
        REQUIRE(list.PopBack() == 3);   // [2, 1]
        REQUIRE(list.PopFront() == 2);  // [1]
        REQUIRE(list.PopBack() == 1);   // []

        REQUIRE(list.Empty());
    }

    SECTION("Scenario 2: Queue-like behavior (FIFO)")
    {
        // using as queue: PushBack + PopFront
        list.PushBack(10); 
        list.PushBack(20);
        list.PushBack(30);

        REQUIRE(list.PopFront() == 10);  
        REQUIRE(list.PopFront() == 20);
        REQUIRE(list.PopFront() == 30);

        REQUIRE(list.Empty());

        // More added
        list.PushBack(40);
        list.PushBack(50);

        REQUIRE(list.PopFront() == 40);
        REQUIRE(list.PopFront() == 50);

        REQUIRE(list.Empty());
    }

    SECTION("Scenario 3: Stack-like behavior (LIFO) using one end")
    {
        // Using as stack: PushFront + PopFront
        list.PushFront(100);  // to stack
        list.PushFront(200);
        list.PushFront(300);

        REQUIRE(list.PopFront() == 300);  // from stack
        REQUIRE(list.PopFront() == 200);
        REQUIRE(list.PopFront() == 100);

        REQUIRE(list.Empty());
    }

    SECTION("Scenario 4: Another stack-like behavior using other end")
    {
        // Using as stack: PushBack + PopBack
        list.PushBack(100);  
        list.PushBack(200);
        list.PushBack(300);

        REQUIRE(list.PopBack() == 300);  
        REQUIRE(list.PopBack() == 200);
        REQUIRE(list.PopBack() == 100);

        REQUIRE(list.Empty());
    }

    SECTION("Scenario 5: Complex sequence with exceptions")
    {
        // Emty list
        REQUIRE(list.Empty());
        REQUIRE_THROWS_AS(list.PopFront(), std::runtime_error);
        REQUIRE_THROWS_AS(list.PopBack(), std::runtime_error);

        // adding elements
        list.PushBack(5);
        list.PushFront(6);
        list.PushBack(7);

        REQUIRE(list.Size() == 3);

        // delete all
        list.PopFront();
        list.PopBack();
        list.PopFront();  

        REQUIRE(list.Empty());

        // Deleting from empty
        REQUIRE_THROWS_AS(list.PopBack(), std::runtime_error);

        // Adding
        list.PushFront(8);
        list.PushBack(9);

        REQUIRE(list.Size() == 2);
        REQUIRE(list.PopBack() == 9);
        REQUIRE(list.PopFront() == 8);
        REQUIRE(list.Empty());
    }

    SECTION("Scenario 6: Large number of operations")
    {
        const int NUM_OPERATIONS = 1000;

        // adding many with PushBack
        for (int i = 0; i < NUM_OPERATIONS; ++i)
        {
            list.PushBack(i);
        }
        REQUIRE(list.Size() == NUM_OPERATIONS);

        // deleting half with PopFront
        for (int i = 0; i < NUM_OPERATIONS / 2; ++i)
        {
            REQUIRE(list.PopFront() == i);
        }
        REQUIRE(list.Size() == NUM_OPERATIONS / 2);

        // adding with PushFront
        for (int i = 0; i < NUM_OPERATIONS / 4; ++i)
        {
            list.PushFront(i + 1000);
        }
        REQUIRE(list.Size() == NUM_OPERATIONS / 2 + NUM_OPERATIONS / 4);

        // deleting all with PopBack
        while (!list.Empty())
        {
            list.PopBack();
        }

        REQUIRE(list.Empty());
        REQUIRE(list.Size() == 0);
    }

    SECTION("Scenario 7: Alternating operations")
    {
        // PushBack -> PopFront -> PushFront -> PopBack 
        list.PushBack(1);
        REQUIRE(list.PopFront() == 1);

        list.PushFront(2);
        REQUIRE(list.PopBack() == 2);

        list.PushBack(3);
        list.PushFront(4);
        REQUIRE(list.PopFront() == 4);
        REQUIRE(list.PopBack() == 3);

        REQUIRE(list.Empty());

    }
}

