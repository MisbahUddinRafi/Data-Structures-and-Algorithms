/**
 * full check : (rear + 1) % size == front
 * size check : (capacity + rear_idx - front_idx + 1)%capacity
 */

#include "queue.h"
#include <iostream>
using namespace std;
// Constructor implementation
ArrayQueue::ArrayQueue(int initial_capacity)
{
    // TODO: Initialize data members (data, capacity, front_idx, rear_idx)
    // TODO: Allocate memory for the array with the specified initial capacity
    if (initial_capacity < 2) {
        initial_capacity = 2; 
    }

    capacity = initial_capacity; 
    data = new int [capacity]; 
    front_idx = -1; 
    rear_idx = -1; 
}

// Destructor implementation
ArrayQueue::~ArrayQueue()
{
    // TODO: Free the dynamically allocated memory for the array
    delete[] data; 
}

// Enqueue implementation (add an item to the rear of the queue)
void ArrayQueue::enqueue(int item)
{
    // TODO: Check if the array is full
    // TODO: If full, resize the array to double its current capacity
    // TODO: Add the new element to the rear of the queue


    // check if list is full or not : 
    if (size() == capacity) {
        resize (capacity * 2); 
    }
    
    // if queue is empty : 
    if (front_idx == -1) {
        front_idx++;  
    }

    // update the rear index and insert the new element : 
    rear_idx = (rear_idx + 1) % capacity; 
    data[rear_idx] = item; 

}

// Dequeue implementation (remove an item from the front of the queue)
int ArrayQueue::dequeue()
{
    // TODO: Check if the queue is empty, display error message if it is
    // TODO: Decrement current_size and return the element at the front of the queue
    // TODO: Update front index
    // TODO: Return the dequeued element

    if (front_idx == -1) {
        throw runtime_error ("queue is empty"); 
    } else if (size() == 1) {
        // only one element in the queue
        rear_idx = -1; 
    }

    int ret = data[front_idx]; 

    // update the front index : 
    if (rear_idx == -1) front_idx = -1; 
    else front_idx = (front_idx + 1)%capacity; 
    

    // resize if current size is less than 25% of the capacity : 
    if (size() < capacity/4) {
        resize (capacity/2);
    }
    
    return ret; 
}

// Clear implementation
void ArrayQueue::clear()
{
    // TODO: Reset the queue to be empty (reset capacity, front_idx, rear_idx, data)
    front_idx = -1; 
    rear_idx = -1; 
    capacity = 2;
    delete[] data; 
    data = new int [capacity]; 
}

// Size implementation
int ArrayQueue::size() const
{
    // TODO: Return the number of elements currently in the queue

    if (front_idx == -1 && rear_idx == -1) return 0; 
    else if (((capacity + rear_idx - front_idx + 1)%capacity) == 0) return capacity; 
    else return ((capacity + rear_idx - front_idx + 1)%capacity); 
}

// Front implementation
int ArrayQueue::front() const
{
    // TODO: Check if the queue is empty, display error message if it is
    // TODO: Return the element at the front of the queue without removing it
    
    if (front_idx == -1 || rear_idx == -1) {
        throw runtime_error ("queue is empty");
    } else {
        return data[front_idx]; 
    }
}


// Back implementation (get the element at the back of the queue)
int ArrayQueue::back() const
{
    // TODO: Check if the queue is empty, display error message if it is
    // TODO: Return the element at the back of the queue without removing it

    if (front_idx == -1 || rear_idx == -1) {
        throw runtime_error ("queue is empty");
    } else {
        return data[rear_idx]; 
    }
}

// Empty implementation
bool ArrayQueue::empty() const
{
    // TODO: Return whether the queue is empty (current_size == 0)

    return front_idx == -1 && rear_idx == -1;  
}

// Print implementation
string ArrayQueue::toString() const
{
    // TODO: Convert queue to a string representation in the format: <elem1, elem2, ..., elemN|
    string queueString = "<"; 
    int current_size = size(); 
    for (int i = 0; i < current_size; i++) {
        int index = (front_idx + i)%capacity; 
        string s = to_string (data[index]);
        queueString.append (s); 
        if (i < current_size - 1) queueString.append (", ");  
    }

    queueString.append("|");
    return queueString;
}

// Resize implementation
void ArrayQueue::resize(int new_capacity)
{
    // TODO: Create a new array with the new capacity
    // TODO: Copy elements from the old array to the new array
    // TODO: Delete the old array
    // TODO: Update the data pointer and capacity
    // TODO: Update front and rear indices


    // check the new capacity : 
    if (new_capacity < 2) {
        new_capacity = 2;
    } else if (new_capacity == capacity) {
        return; 
    }


    // copy the data to the new array : 
    int *newArray = new int [new_capacity]; 
    int current_size = size();
    for (int i = 0; i < current_size; i++) {
        newArray[i] = data[(front_idx+i)%capacity]; 
    }

    // update the front and rear index and capacity : 
    front_idx = 0; 
    rear_idx = current_size - 1; 
    capacity = new_capacity; 

    // delete the previous array : 
    delete[] data; 
    data = newArray; 
    

}

int ArrayQueue::getCapacity() const
{
    // TODO: Return the current capacity of the queue
    return capacity; 
}