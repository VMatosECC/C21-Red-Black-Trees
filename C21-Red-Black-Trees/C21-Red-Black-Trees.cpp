// C21-Red-Black-Trees.cpp 


#include <iostream>
#include "RBNode.h"
#include "RedBlackTree.h"

using namespace std;

// -------------------------------------------------------------------------------------------------
void experiment01() {
	
	cout << "=== Test: RedBlackTree insert ===\n";

	// Create a RedBlack Tree using the sequence 1 2 3 4 5 6 7 8 9 10
	// Ascending input: For contrast, a plain BST would become a 10-node chain.
	RedBlackTree<int> tree;
	bool allValid = true;
	for (int v = 1; v <= 10; ++v) {
		tree.insert(v);
		if (!tree.isValid()) { allValid = false; cout << "INVALID after inserting " << v << '\n'; }
	}
	cout << "\nInserted 1..10 in ascending order. Size: " << tree.size()
		<< "   valid after every insert: " << (allValid ? "yes" : "NO") << "\n\n";
	tree.showTree();

	cout << "\nInsert 5 again: " << (tree.insert(5) ? "added (WRONG)" : "rejected (correct)")
		<< "   size: " << tree.size() << '\n';

	// Create RedBlack Tree using the sequence 60, 55, 100, 45, 57, 67, 107, 101, 59 
	RedBlackTree<int> t2;
	for (int v : { 60, 55, 100, 45, 57, 67, 107, 101, 59 })
		t2.insert(v);
	cout << "\nBST test data 60 55 100 45 57 67 107 101 59   valid: "
		<< (t2.isValid() ? "yes" : "NO") << "\n\n";
	t2.showTree();

	// Stress test: many random values, checking the rules after each insert.
	RedBlackTree<int> t3;
	srand(12345);
	int bad = 0;
	for (int i = 0; i < 2000; ++i) {
		t3.insert(rand() % 5000);
		if (!t3.isValid()) ++bad;
	}
	cout << "\nRandom stress test: " << t3.size() << " distinct values, "
		<< bad << " invalid states\n";

}


int main()
{
	experiment01(); //test insert protocol

	cout << "All done!\n";
}

