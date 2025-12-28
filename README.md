Custom Vector

This is the implementation of a generic dyanmic array (vector)

The vector uses an opaque struct that enforces encapsulation: the public header file
exposes mainly the API, while the internal data structures and implementation live 
privately a .c file. This design prevents user-access to internal states and is similar 
to how C++ manages abstraction.

The main objective of this project is to understand heap allocation, pointer arithmetic, 
and memory ownership while practicing safe and secure strategies for resizing and reallocation.

The program includes numerous test cases to ensure correct program output. Core cases test 
basic operations of the data structure while edge cases push the program to its limit to ensure
program safety.

Issues:
Vector does not handle incorrect type push. Void pointers can not be dereferenced therefore 
a user can push the wrong type. Check "Manual Polymorphism".

Vector does not shrink. 




