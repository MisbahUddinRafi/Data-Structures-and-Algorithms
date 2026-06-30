#include <iostream> 
using namespace std; 


class Heap {
private: 
    int max_size; 
    int current_size; 
    int *arrayHeap;          // implement max heap      


    int left(int index) {
        if (index < 1) return 1; 
        return index*2; 
    }

    int right(int index) {
        if (index < 1) return 1;
        return index*2 + 1; 
    }

    
    // used while inserting a node: 
    void upHeapify(int index) {
        if ((index/2) < 1 || index > current_size) return;

        if (arrayHeap[index/2] < arrayHeap[index]) {
            // swap: 
            int temp = arrayHeap[index]; 
            arrayHeap[index] = arrayHeap[index/2]; 
            arrayHeap[index/2] = temp; 

            // recursive call: 
            upHeapify(index/2); 
        }        

    }


    // used while deleting the root: 
    void downHeapify (int root) {
        if (root < 1 || root > current_size) {
            return; 
        }

        // find the index of left and right child: 
        int l = left(root);  
        int r = right(root); 
        
        // find the largest among the root, left and right child: 
        int largest = root; 
        if (l <= current_size && arrayHeap[largest] < arrayHeap[l]) {
            largest = l; 
        }    

        if (r <= current_size && arrayHeap[largest] < arrayHeap[r]) {
            largest = r; 
        }

        // swap the largest with the root: 
        if (largest != root) {
            // swap: 
            int temp = arrayHeap[root]; 
            arrayHeap[root] = arrayHeap[largest]; 
            arrayHeap[largest] = temp; 

            // recursive call: 
            downHeapify(largest); 
        }

    }

    void resize (int new_capacity) {
        if (new_capacity <= current_size) {
            return; 
        }

        int *newArray = new int[new_capacity]; 
        for (int i = 0; i <= current_size; i++) {
            newArray[i] = arrayHeap[i]; 
        }

        delete[] arrayHeap; 
        arrayHeap = newArray; 
        max_size = new_capacity; 
    }


public: 
    // constructors: 
    Heap (int max_capacity = 1000000) {
        max_size = max_capacity + 1;      //  +1 due to 1 based indexing
        current_size = 0; 
        arrayHeap = new int [max_size]; 

    }

    Heap (vector<int>numbers) {
        max_size = numbers.size() + 1;      //  +1 due to 1 based indexing
        current_size = 0; 
        arrayHeap = new int[max_size]; 

        for (int i = 0; i < numbers.size(); i++) {
            insert(numbers[i]);             // automatically build max heap
        }

    }


    // destructor: 
    ~Heap() {
        delete[] arrayHeap; 
    }


    // insert method: 
    // There can be multiple locations in the tree where this number can be inserted.
    // But you have to choose among those in a way such that the resulting tree remains complete binary tree.
    void insert (int item) {
        // resize if necessary: 
        if (current_size >= max_size) {
            resize(max_size*2); 
        }
       
        // insert at the last index:
        arrayHeap[++current_size] = item; 

        // maintain the max heap property: 
        upHeapify(current_size); 

    }


    // size of the Heap: 
    int size() {
        return current_size; 
    }


    // return the maximum element in the Heap: 
    int getMax() {
        if (current_size == 0) {
            return -1; 
        }

        return arrayHeap[1]; 
    }


    // delete method: 
    // deleting the root of the heap.
    // You need to implement this in such a way that
    // the remaining tree remains complete binary tree.
    void deleteKey() {
        if (current_size == 0) {
            return; 
        }
        
        
        // replace the current root with the last element: 
        arrayHeap[1] = arrayHeap[current_size]; 
        current_size--; 
        
        // now apply down Heapify to maintain the max heap property:
        downHeapify(1);  

    }



    // extra method for printing the heap: 
    void print() {
        cout << "Heap: "; 
        for (int i = 1; i <= current_size; i++) {
            cout << arrayHeap[i] << " "; 
        }
        cout << endl; 
    }


}; 




// sort the vector: (in descending order) 
void heapsort(vector<int>&v) {
    Heap tempHeap (v);
    v.clear();      // clear the vector
    
    while (tempHeap.size()) {
        v.push_back(tempHeap.getMax());     // root = max
        tempHeap.deleteKey();               // delete the current root               
    }
}