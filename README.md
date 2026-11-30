# Red-Black Tree in C++ (Templates)

A generic **red-black tree** written in modern C++ as a teaching example.
It builds on a plain Binary Search Tree (BST) and adds the coloring and
rotations that keep the tree balanced, so search and insertion stay
**O(log n)** even when values arrive in sorted order.

> **Status: work in progress.** Insertion, rotations, the rule checker and the
> colored tree display are complete and tested. `remove` and `levelOrder` are
> still stubs (they compile but do nothing yet).

---

## What is a red-black tree?

A red-black tree is a binary search tree in which every node is colored **red**
or **black**, and the colors must follow three rules:

1. **The root is black.**
2. **A red node never has a red child.**
3. **Every path** from a node down to an empty (NIL) leaf passes through the
   **same number of black nodes** (the node's *black height*).

Empty children count as black leaves. Together the rules guarantee that the
longest path from the root is at most twice the shortest, so the tree's height
stays O(log n).

Inserting 1, 2, …, 10 in order shows the difference. A plain BST becomes a
chain of 10 nodes. The red-black tree stays balanced, with root 4 and height 5:

```
                        10(R)
                  9(B)
            8(R)
                  7(B)
      6(B)
            5(B)
4(B)
            3(B)
      2(B)
            1(B)
```

The tree is printed sideways: the root is on the left, and right subtrees
appear above their parent. Tilt your head to the left to read it.

---

## Features

| Operation | Method | Status |
|---|---|---|
| Insert | `insert(value)` | Done. Returns `false` for duplicates. |
| Search | `contains(value)` | Done |
| Size / empty | `size()`, `empty()` | Done |
| Colored sideways display | `showTree()` | Done. Each value is tagged `(R)` or `(B)`. |
| Rule checker | `isValid()` | Done |
| Delete | `remove(value)` | Planned |
| Breadth-first display | `levelOrder()` | Planned |

The tree works with any type `T` that supports `operator<` and printing with
`operator<<` (for example `int`, `double`, `std::string`).

---

## Files

| File | Contents |
|---|---|
| `RBNode.h` | `RBNode<T>`: data, `leftChild` / `rightChild` / `parent` pointers, and `extra`, which holds the color (0 = red, 1 = black) |
| `RedBlackTree.h` | `RedBlackTree<T>`: the tree. Every member function is defined inside the class. |
| `test_insert.cpp` | Test driver for insertion |

Both classes are templates, so the code lives entirely in headers.

---

## Building

### Visual Studio 2022
1. Create an empty C++ **Console App** project.
2. Add `RBNode.h`, `RedBlackTree.h` and `test_insert.cpp`.
3. C++14 (the Visual Studio default) is enough. C++17 is recommended
   (Project → Properties → C/C++ → Language).
4. Press **Ctrl+F5**.

### g++ / clang++
```bash
g++ -std=c++14 -Wall -Wextra test_insert.cpp -o rbtree
./rbtree
```

---

## Usage

```cpp
#include <iostream>
#include "RedBlackTree.h"

int main()
{
    RedBlackTree<int> tree;
    for (int v = 1; v <= 10; ++v)
        tree.insert(v);

    tree.showTree();
    std::cout << "Valid: " << (tree.isValid() ? "yes" : "no") << '\n';
}
```

---

## How insertion works

`insert` first places the value as an ordinary BST leaf. The new node is always
**red**, so it never changes a black height (rule 3). It can only break rule 2,
when its parent is also red, or rule 1, when it is the root.

`insertFixup` then repairs the tree, looking at the new node's **uncle** (its
parent's sibling):

| Case | Situation | Action |
|---|---|---|
| 1 | Uncle is **red** | Recolor the parent and uncle black and the grandparent red, then continue from the grandparent. |
| 2 | Uncle is **black**, node is an *inner* child (a triangle) | Rotate at the parent, turning it into Case 3. |
| 3 | Uncle is **black**, node is an *outer* child (a straight line) | Recolor the parent black and the grandparent red, and rotate at the grandparent. Done. |

Finally the root is colored black. Each case has a mirror image for when the
parent is a right child.

### Rotations

A rotation moves a child up and its parent down without breaking the BST order:

```
        x                 y
       / \               / \
      a   y      =>     x   c          rotateLeft(x)
         / \           / \
        b   c         a   b
```

`rotateRight` is the mirror image. Only three links change (plus their
`parent` pointers), so a rotation is O(1).

---

## Design notes

- **New nodes start red automatically.** The color is stored in `extra`, and
  0 means red, so a freshly constructed node already has the right color.
- **`nullptr` is a black leaf.** `isRed(nullptr)` returns `false`, so missing
  children behave exactly like the black NIL leaves of the theory. No sentinel
  node is needed.
- **Family helpers.** `grandparent`, `sibling` and `uncle` return `nullptr`
  when the relative does not exist, which keeps the fix-up code short.
- **Shared relinking.** Rotations reuse `replaceInParent`, the same helper the
  BST uses for deletion. It updates both directions of a link and handles a
  change of root.
- **`isValid()`** checks the three rules, the BST ordering and every `parent`
  pointer. Red-black bugs are usually silent, so the tests call it after every
  insertion.
- **No copying.** `RBNode` and `RedBlackTree` delete their copy constructor and
  copy assignment, because a copy would share node pointers (a shallow copy).

---

## Testing

`test_insert.cpp` checks:

- inserting 1 to 10 in ascending order, validating the tree after every insert,
- rejecting a duplicate without changing the size,
- a mixed set of values (60, 55, 100, 45, 57, 67, 107, 101, 59),
- a stress test of 2,000 random inserts, validating after each one.

Sample result:

```
Inserted 1..10 in ascending order. Size: 10   valid after every insert: yes
Insert 5 again: rejected (correct)   size: 10
Random stress test: 1633 distinct values, 0 invalid states
```

---

## Complexity

| Operation | Worst case |
|---|---|
| `insert`, `contains` | O(log n) |
| `showTree`, `isValid` | O(n) |
| Rotation | O(1) |

---

## Roadmap

- `remove(value)`: Hibbard deletion followed by `removeFixup`
- `levelOrder()`: breadth-first display, one level per line
