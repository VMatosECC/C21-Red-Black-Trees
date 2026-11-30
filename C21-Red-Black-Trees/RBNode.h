#pragma once
#pragma once
#include <ostream>
#include <sstream>
#include <string>
using namespace std;

static const int RED = 0;       // new nodes start RED (extra = 0)
static const int BLACK = 1;

template <typename T>
class RBNode
{
public:
    T       data;
    RBNode* leftChild   = nullptr;
    RBNode* rightChild  = nullptr;
    RBNode* parent      = nullptr;
    int     extra       = 0;        // Red-black convention: 0 = RED, 1 = BLACK,
                                    // a new node starts RED, as insertion requires.

    // Constructor (uses an initializer list).
    // 'explicit' prevents implicit conversions such as  RBNode<int> n = 5;
    explicit RBNode(const T& value) : data(value) {}

    // CAUTION: node copying is disabled.
    // A copy would duplicate the pointers, so two nodes would claim the same
    // children and parent (the classic shallow-copy bug).
    // "= delete" (since C++11) turns any attempt to copy into a compile error.
    RBNode(const RBNode&) = delete;
    RBNode& operator=(const RBNode&) = delete;

    friend std::ostream& operator<<(std::ostream& sout, const RBNode& node) {
        sout
            << "  A: " << &node
            << "  Data: " << node.data
            << ((node.extra == BLACK) ? "(B)" : "(R)")
            << "  L: " << label(node.leftChild)
            << "  R: " << label(node.rightChild)
            << "  P: " << label(node.parent);
        return sout;
    }

private:

    // Helper: converts a node's data value to a string, or "null" for no node.
    // Works for any type T that supports  stream << value.
    static std::string label(const RBNode* n) {
        if (n == nullptr) return "null";
        std::ostringstream sout;
        sout << n->data << ((n->extra == BLACK) ? "(B)" : "(R)");
        return sout.str();
    }


};


