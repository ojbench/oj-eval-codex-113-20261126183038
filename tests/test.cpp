#include "../src.hpp"
#include <cassert>
#include <deque>
#include <sstream>

struct Value {
    int n;
    explicit Value(int v = 0) : n(v) {}
    Value(const Value &) = default;
    Value &operator=(const Value &) = delete;
    friend std::ostream &operator<<(std::ostream &out, const Value &v) {
        return out << v.n;
    }
};

int main() {
    LinkedList<int> list;
    std::deque<int> reference;
    unsigned seed = 12345;
    for (int i = 0; i < 100000; ++i) {
        seed = seed * 1664525u + 1013904223u;
        unsigned op = seed >> 29;
        if (op < 2) { list.pushFront(i); reference.push_front(i); }
        else if (op < 4) { list.pushBack(i); reference.push_back(i); }
        else if (op < 6) {
            int expected = reference.empty() ? 0 : reference.front();
            assert(list.popFront() == expected);
            if (!reference.empty()) reference.pop_front();
        } else {
            int expected = reference.empty() ? 0 : reference.back();
            assert(list.popBack() == expected);
            if (!reference.empty()) reference.pop_back();
        }
        assert(list.size() == static_cast<int>(reference.size()));
    }
    LinkedList<int> copy(list), assigned;
    assigned = list;
    assigned = assigned;
    for (int v : reference) {
        assert(copy.popFront() == v);
        assert(assigned.popFront() == v);
    }
    assert(copy.popFront() == 0 && copy.popBack() == 0);
    copy.pushFront(7);
    assert(copy.popBack() == 7);
    copy.pushBack(8);
    assert(copy.popFront() == 8);

    LinkedList<Value> values;
    values.pushBack(Value(1));
    values.pushFront(Value(2));
    LinkedList<Value> valueCopy(values);
    values = valueCopy;
    std::ostringstream out;
    std::streambuf *old = std::cout.rdbuf(out.rdbuf());
    values.print();
    std::cout.rdbuf(old);
    assert(out.str() == "2 1\n");
    assert(values.popBack().n == 1);

    LinkedList<int> *stack = new Stack<int>;
    LinkedList<int> *queue = new Queue<int>;
    for (int i = 0; i < 10000; ++i) { stack->push(i); queue->push(i); }
    for (int i = 0; i < 10000; ++i) {
        assert(stack->peak() == 9999 - i && stack->pop() == 9999 - i);
        assert(queue->peak() == i && queue->pop() == i);
    }
    stack->push(1);
    queue->push(1);
    delete stack;
    delete queue;
}
