# Data-Structures-Programs

Program Documentation

Program 1: 


Big-O Justification:

insertSorted() is O(n) because it may scan the existing products to find the
correct position and shift up to n products to make room. A resize also takes
O(n) time because every existing product must be copied, but it doubles the
capacity so resizing does not happen on every insertion.

binarySearchById() is O(log n) because each comparison cuts the sorted search
range approximately in half. linearSearchByName() is O(n) because it may need
to compare the requested name with every product.

The dynamic array stores products in contiguous memory, so an index can be
accessed in O(1) time. This random access allows binary search to jump directly
to the middle of the range. A linked list does not provide O(1) indexed access;
reaching its middle requires walking through nodes, so binary search cannot be
used efficiently with a linked list.



Program 2:


Big-O Justification:

This program uses a PatientNode struct with only a next pointer to maintain a memory-efficient singly linked list, while the PatientList class tracks head and tail pointers for fast O(1) insertion. This allows admitPatient() to immediately place Triage 1 (Critical) patients at the front and Triage 2 or 3 patients at the back, even when the list starts empty.
For list management, dischargePatient() uses prev and curr pointers to safely unlink and delete nodes across all edge cases—including empty lists, head/middle/tail deletions, and missing IDs—preventing memory leaks and dangling pointers. Meanwhile, countByTriage() and displayByTriage() traverse the list safely with a curr pointer, supported by checkID() to block duplicate IDs and gotoxy with system("cls") to format the console display.
Finally, splitting the code into .h, .cpp, and main.cpp files enforces clean object-oriented modularity and encapsulation. When the program closes, the ~PatientList() destructor traverses any remaining nodes to free all dynamically allocated heap memory.






Program 3: 


Big-O Justification:
Both push() and pop() have a time complexity of O(1)O(1)O(1) (constant time). Because the stack tracks the top item using an index variable, adding or removing an element updates that single position directly without shifting any other items.
The isBalanced(string code) function has a time complexity of O(n)O(n)O(n), where nnn is the length of the input string. It scans the string once from start to finish, performing constant-time O(1)O(1)O(1) stack operations for each character.
A Stack (LIFO) is ideal for delimiter matching because nested symbols must close in the exact reverse order they were opened. The top of the stack always holds the most recent unclosed opening delimiter, giving immediate O(1)O(1)O(1) access to verify a match.
An unsorted array does not keep track of insertion order, forcing you to search through the array to find the latest unclosed delimiter. This turns a fast O(1)O(1)O(1) check into a slower O(n)O(n)O(n) search for every closing bracket.




