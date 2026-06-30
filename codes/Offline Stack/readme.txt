File 1 : stack.h 
    This file contains the Abstract class Stack 
    and derived abstract classes : ArrayStack and ListStack, 
    which contain the declarations of the methods and variables that
    are necessary for implementing stack abstract data type. 

    Necessary methods for implemening stack abstract data type : 
        push : inserts an element in the stack 
        pop : deletes the top element from the stack 
        clear : clears the whole stack 
        top : return the value of the top element (top element is the latest element in the stack)
        empty : checks if the stack is empty or not 
        size : returns the current number of elements present in the stack 
        print : prints all the elements from top to bottom of the list 

File 2 : arrayStack.cpp
    This file contains the definition of the member functions of
    ArrayStack class. 
    The member variables are : 
        int *data : this is a pointer to the array stack
        int capacity : this is the maximum number of elements the stack can store at this moment
        int current_size : this counts the number of elements present in the array stack at this moment

    The initial capacity is set to 10.
    The capacity is doubled when the current size reaches 50% of the capacity. 
    The capacity is halfed when the current size becomes 25% of the capacity. 

File 3 : ListStack.cpp 
    This file contains the definition of the member functions of the ListStack class
    The memeber variables are : 
        struct Node : this is a single element of the list stack.
            it holds the data of the element and the address of the next element
        Node* head : a pointer to the first/top element of the Stack
        int current_size : this is a counter for the number of elements present in the stack right now

File 4 : test.cpp 
    This file is made for testing the Stack methods. 
    Test functions are made for almost all the methods of the stack. 
    Almost all methods have been tested carefully in this file. Specially the edge cases 


