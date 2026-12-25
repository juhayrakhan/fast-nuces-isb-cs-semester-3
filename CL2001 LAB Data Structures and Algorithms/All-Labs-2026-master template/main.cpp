#include <iostream>
#include "tests/1_TemplateTest.h"
#include "tests/2_ArrayTest.h"
#include "tests/3_MultiDimArrayTest.h"
#include "tests/4_LinkedListTest.h"
#include "tests/5_LinkedListDeletionTest.h"
#include "tests/6_DoublyCircularListTest.h"
#include "tests/7_QueueTest.h"
#include "tests/8_StackTest.h"
#include "tests/9_BinaryTreeTest.h"
#include "tests/10_BSTTest.h"
#include "tests/11_BSTRecursionTest.h"
#include "tests/12_AVLTest.h"
#include "tests/13_HeapTest.h"
#include "tests/15_GraphTest.h"

using namespace std;

int main() {
	Test1_Template();
	Test2_Array();
	Test3_MultiDimArray();
	Test4_LinkedList();
	Test5_LinkedListDeletion();
	Test6_DoublyCircularList();
	Test7_Queue();
	Test8_Stack();
	Test9_BinaryTree();
	Test10_BST();
	Test11_BSTRecursion();
	Test12_AVL();
	Test13_Heap();
	Test15_Graph();
	return 0;
}
