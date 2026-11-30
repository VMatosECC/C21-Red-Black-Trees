#pragma once
#include <iostream>
#include <queue>
#include <string>
#include "RBNode.h"

// ============================================================================
// RedBlackTree (Partial solution)
// Supports insert and search.
// ============================================================================
template <typename T>
class RedBlackTree
{
public:
    // --- Lifetime ------------------------------------------------------------
    RedBlackTree() = default;
    ~RedBlackTree() { destroy(root); }

    // Copying disabled: the tree owns its nodes.
    RedBlackTree(const RedBlackTree&) = delete;
    RedBlackTree& operator=(const RedBlackTree&) = delete;

    // --- Public interface ----------------------------------------------------
    
    // -------------------------------------------------------------------------
    // insert: ordinary BST insert of a RED leaf, then insertFixup repairs any
    // red-black rule the new node broke. Returns false for a duplicate.
    // -------------------------------------------------------------------------
    bool insert(const T& value)
    {
        RBNode<T>* parent = nullptr;            // will become the new node's parent
        RBNode<T>* current = root;

        // Walk down from the root: smaller values go left, larger go right.
        while (current != nullptr) {
            parent = current;
            if (value < current->data)
                current = current->leftChild;
            else if (current->data < value)
                current = current->rightChild;
            else
                return false;                   // duplicate: tree unchanged
        }

        // Attach the new leaf. It starts RED (extra = 0).
        RBNode<T>* newNode = new RBNode<T>(value);
        newNode->parent = parent;

        if (parent == nullptr)
            root = newNode;                     // tree was empty
        else if (value < parent->data)
            parent->leftChild = newNode;
        else
            parent->rightChild = newNode;

        ++count;
        insertFixup(newNode);                   // restore the red-black rules
        return true;
    }

    bool remove(const T& value) { (void)value; return false; }  // TODO: Hibbard delete + removeFixup
    bool contains(const T& value) const { return findNode(value) != nullptr; }

    int  size()  const { return count; }
    bool empty() const { return root == nullptr; }

    // -------------------------------------------------------------------------
    // showTree: reverse in-order (RIGHT, node, LEFT), the tree rotated 90
    // degrees counter-clockwise. Each value is tagged (R) red or (B) black.
    // -------------------------------------------------------------------------
    void showTree(std::ostream& sout = std::cout) const
    {
        if (root == nullptr) {
            sout << "(empty tree)\n";
            return;
        }
        showTree(sout, root, 0);
    }

    void levelOrder(std::ostream& sout = std::cout) const { (void)sout; }  // TODO

    // -------------------------------------------------------------------------
    // isValid: checks every red-black rule; call it after each insert/remove
    // in tests.
    //   1. The root is black.
    //   2. A red node never has a red child.
    //   3. Every path from a node down to a NIL leaf has the same number of
    //      black nodes (the black height).
    // It also checks the BST order and the parent pointers.
    // -------------------------------------------------------------------------
    bool isValid() const
    {
        if (root == nullptr) return true;
        if (root->parent != nullptr || isRed(root)) return false;   // rule 1
        return blackHeight(root) != -1;                             // rules 2, 3
    }

private:
    // --- Data ----------------------------------------------------------------
    RBNode<T>* root = nullptr;
    int        count = 0;

    static constexpr int RED = 0;    // new nodes start RED (extra = 0)
    static constexpr int BLACK = 1;

    // --- Color helpers (nullptr counts as a black NIL leaf) ------------------
    static bool isRed(const RBNode<T>* n)   { return n != nullptr && n->extra == RED; }
    static bool isBlack(const RBNode<T>* n) { return !isRed(n); }

    // --- Family helpers --------------------------------------------------------
    // Each returns nullptr when the relative does not exist. They are static:
    // they follow the node's own links and never touch root.

    // grandparent: the parent's parent.
    static RBNode<T>* grandparent(const RBNode<T>* node)
    {
        if (node == nullptr || node->parent == nullptr)
            return nullptr;
        return node->parent->parent;
    }

    // sibling: the parent's OTHER child (may be nullptr, a black NIL leaf).
    // Used by removeFixup.
    static RBNode<T>* sibling(const RBNode<T>* node)
    {
        if (node == nullptr || node->parent == nullptr)
            return nullptr;                       // the root has no sibling
        if (node == node->parent->leftChild)
            return node->parent->rightChild;
        else
            return node->parent->leftChild;
    }

    // uncle: the parent's sibling. Used by insertFixup.
    static RBNode<T>* uncle(const RBNode<T>* node)
    {
        if (node == nullptr)
            return nullptr;
        return sibling(node->parent);
    }

    // --- Structural helpers ---------------------------------------------------

    // replaceInParent: makes node's parent point to 'replacement' instead of
    // node. If node is the root, 'replacement' becomes the new root.
    void replaceInParent(RBNode<T>* node, RBNode<T>* replacement)
    {
        RBNode<T>* parent = node->parent;

        if (parent == nullptr)                    // node is the root
            root = replacement;
        else if (parent->leftChild == node)       // node is a left child
            parent->leftChild = replacement;
        else                                      // node is a right child
            parent->rightChild = replacement;

        if (replacement != nullptr)               // the link goes both ways
            replacement->parent = parent;
    }

    /* rotateLeft: x's right child y moves up and x becomes y's left child.

              x                 y
             / \               / \
            a   y      =>     x   c
               / \           / \
              b   c         a   b

       Subtree b changes parents (y -> x). The BST order is unchanged.
       (Block comment: a // line ending in a backslash would swallow
       the next line.) */
    void rotateLeft(RBNode<T>* x)
    {
        RBNode<T>* y = x->rightChild;

        x->rightChild = y->leftChild;             // b moves to x
        if (y->leftChild != nullptr)
            y->leftChild->parent = x;

        replaceInParent(x, y);                    // y takes x's place

        y->leftChild = x;                         // x goes below y
        x->parent = y;
    }

    /* rotateRight: the mirror image. x's left child y moves up.

                x             y
               / \           / \
              y   c   =>    a   x
             / \               / \
            a   b             b   c
    */
    void rotateRight(RBNode<T>* x)
    {
        RBNode<T>* y = x->leftChild;

        x->leftChild = y->rightChild;             // b moves to x
        if (y->rightChild != nullptr)
            y->rightChild->parent = x;

        replaceInParent(x, y);                    // y takes x's place

        y->rightChild = x;                        // x goes below y
        x->parent = y;
    }

    // --- Repair after insert / remove ---------------------------------------

    // insertFixup: the new node z is RED. The only rule it can break is
    // "a red node never has a red child" (when its parent is also red),
    // plus "the root is black" when z is the root.
    //
    // While z's parent is red, look at z's UNCLE (the parent's sibling):
    //   Case 1  uncle RED:   recolor parent and uncle BLACK, grandparent RED,
    //                        then continue from the grandparent.
    //   Case 2  uncle BLACK, z is an "inner" child (a triangle):
    //                        rotate at the parent to turn it into Case 3.
    //   Case 3  uncle BLACK, z is an "outer" child (a straight line):
    //                        recolor parent BLACK, grandparent RED, and
    //                        rotate at the grandparent. Done.
    void insertFixup(RBNode<T>* z)
    {
        while (isRed(z->parent)) {
            RBNode<T>* p = z->parent;
            RBNode<T>* g = grandparent(z);     // exists: a red parent is never the root
            RBNode<T>* u = uncle(z);           // may be nullptr (a black NIL leaf)

            if (p == g->leftChild) {
                if (isRed(u)) {                               // Case 1
                    p->extra = BLACK;
                    u->extra = BLACK;
                    g->extra = RED;
                    z = g;
                }
                else {
                    if (z == p->rightChild) {                 // Case 2
                        z = p;
                        rotateLeft(z);
                        p = z->parent;
                    }
                    p->extra = BLACK;                         // Case 3
                    g->extra = RED;
                    rotateRight(g);
                }
            }
            else {                                            // mirror image
                if (isRed(u)) {                               // Case 1
                    p->extra = BLACK;
                    u->extra = BLACK;
                    g->extra = RED;
                    z = g;
                }
                else {
                    if (z == p->leftChild) {                  // Case 2
                        z = p;
                        rotateRight(z);
                        p = z->parent;
                    }
                    p->extra = BLACK;                         // Case 3
                    g->extra = RED;
                    rotateLeft(g);
                }
            }
        }
        root->extra = BLACK;                    // rule 1: the root is black
    }

    // removeFixup()                                                      // TODO

    // --- BST helpers reused as-is --------------------------------------------

    // findNode: returns a pointer to the node holding value, or nullptr.
    // Same walk as insert: smaller goes left, larger goes right.
    RBNode<T>* findNode(const T& value) const
    {
        RBNode<T>* current = root;
        while (current != nullptr) {
            if (value < current->data)
                current = current->leftChild;
            else if (current->data < value)
                current = current->rightChild;
            else
                return current;       // found
        }
        return nullptr;               // not in the tree
    }

    // showTree helper: RIGHT, node, LEFT, indented 6 spaces per level.
    void showTree(std::ostream& sout, const RBNode<T>* node, int level) const
    {
        if (node == nullptr) return;

        showTree(sout, node->rightChild, level + 1);          // right side on top
        sout << std::string(6 * level, ' ') << node->data
            << (isRed(node) ? "(R)" : "(B)") << '\n';
        showTree(sout, node->leftChild, level + 1);           // left side below
    }

    // blackHeight: number of black nodes on every path from node down to a
    // NIL leaf, or -1 if any rule (red-red, black height, order, parent
    // pointers) is broken in this subtree.
    int blackHeight(const RBNode<T>* node) const
    {
        if (node == nullptr) return 1;                         // NIL leaves are black

        const RBNode<T>* L = node->leftChild;
        const RBNode<T>* R = node->rightChild;

        if (isRed(node) && (isRed(L) || isRed(R))) return -1;          // red-red
        if (L != nullptr && (L->parent != node || !(L->data < node->data))) return -1;
        if (R != nullptr && (R->parent != node || !(node->data < R->data))) return -1;

        int left  = blackHeight(L);
        int right = blackHeight(R);
        if (left == -1 || right == -1 || left != right) return -1;      // unequal paths

        return left + (isBlack(node) ? 1 : 0);
    }

    // destroy: deletes every node (post-order: children before parent).
    void destroy(RBNode<T>* node)
    {
        if (node == nullptr) return;
        destroy(node->leftChild);
        destroy(node->rightChild);
        delete node;
    }
};
