#include <iostream>
using namespace std;

class LinkedList {
private : 
    struct Node {
        int data; 
        struct Node* next; 
        Node (int item, struct Node *nextNode) {
            data = item; 
            next = nextNode; 
        }
    }; 

    struct Node *head, *tail, *current; 
    int current_size; 
    
public : 

    // constructor: 
    LinkedList () {
        head = tail = current = NULL; 
        current_size = 0; 
    }


    // destructor: 
    ~LinkedList () {
        clear(); 
    }


    // copy constructor: 
    LinkedList (const LinkedList& other) {
        head = current = tail = NULL;
        current_size = 0; 

        Node *temp = other.head; 
        while (temp) {
            this->append (temp->data); 
            temp = temp->next; 
        }
        
    }


    // overload = operator: 
    LinkedList& operator = (const LinkedList& other) {
        if (this == &other) return *this; 

        this->clear(); 
        
        Node* temp = other.head; 
        while (temp) {
            this->append (temp->data); 
            temp = temp->next; 
        }

        return *this; 
    }



    void insert (int item) {
        struct Node *newNode = new Node (item, NULL); 
        
        // check if list is empty :
        if (head == NULL) {
            head = tail = current = newNode; 
            current_size = 1; 
            return; 
        }

        // link the new node : 
        newNode->next = current->next;
        current->next = newNode; 
        
        // update the pointers : 
        if (current == tail) tail = newNode; 
        current = newNode; 
        current_size++; 

    }


    void insertAtHead (int item) {
        struct Node *newNode = new Node (item, NULL); 
        
        // check if list is empty :
        if (head == NULL) {
            head = tail = current = newNode; 
            current_size = 1; 
            return; 
        }

        // link the new node : 
        newNode->next = head; 
        head = newNode; 
        current_size++; 

    }


    int remove () {
        // check if the list is empty : 
        if (head == NULL) {
            return -1; 
        }

        // find out the previos node of the current node: 
        struct Node *temp = head, *prev = NULL; 
        while (temp != current) {
            prev = temp; 
            temp = temp->next; 
        }

        // connect the prev and next nodes : 
        if (prev == NULL) head = head->next;     // head is being deleted, so update head pointer 
        else prev->next = current->next; 


        // update the pointers: 
        if (current->next) current = current->next; 
        else current = tail = prev;         // no next means tail is deleted


        int ret = temp->data; 
        delete temp; 
        current_size--; 
        return ret;  
    }


    int removeHead () {
        if (!head) return -1;       // list is empty

        // update current and tail pointers if necessary: 
        if (head == current) current = current->next; 
        if (head == tail) tail = NULL;   
        
        Node *temp = head;
        int ret = head->data;  
        head = head->next; 
        delete temp; 
        current_size--;
        
        return ret; 

    }



    bool remove (int item) {
        if (head == NULL) {
            return false; 
        }

        // search the item and find out it's previous node: 
        struct Node *temp = head, *prev = NULL; 
        while (temp && temp->data != item) {
            prev = temp; 
            temp = temp->next; 
        }
        if (!temp) return false;       // not found


        // connect the prev and next nodes: 
        if (prev == NULL) head = head->next;     // head is being deleted, so update head pointer 
        else prev->next = temp->next; 


        // update the current pointer if necessary: 
        if (current && current->data == item) {
            if (current->next) {
                current = current->next; 
            } else {
                current = tail = prev;         // no next means tail is deleted
            }
        }


        delete temp; 
        current_size--; 
        return true; 
    }


    void append (int item) {
        struct Node *newNode = new Node (item, NULL); 

        if (head == NULL) head = current = newNode;      // the list was empty
        else tail->next = newNode;        // connect
        
        tail = newNode;         // update tail
        current_size++; 
    
    }





    void clear () {
        current = head; 
        while (current) {
            Node *temp = current; 
            current = current->next; 
            delete temp; 
        }

        head = tail = current = NULL; 
        current_size = 0; 
    }

    bool replace (int oldData, int newData) {
        struct Node *temp = head; 
        while (temp) {
            if (temp->data == oldData) {
                temp->data = newData; 
                return true; 
            } 
            temp = temp->next;   
        }
        return false; 
    }




    // reverse the linked list: 
    void reverse () {
        struct Node *pred = NULL; 
        struct Node *succ = NULL; 
        struct Node *temp = head; 

        while (temp) {
            succ = temp->next;      // store the next node
            temp->next = pred;      // change the next pointer to the previous node (point to opposite direction)
            pred = temp;            // update the pred 
            temp = succ;            // temp = temp->next
        }

        // update head and tail pointers: 
        tail = head; 
        head = pred; 
        
    }

    // check if a node is present in the linked list: 
    bool isPresent (int item) const {
        Node *temp = head; 
        while (temp) {
            if (temp->data == item) return true; 
            temp = temp->next; 
        }
        return false; 
    }


    // return the current size of the linked list: 
    int size() const {
        return current_size; 
    }


    // get the data of the current node: 
    int getData() {
        if (!current) return -1; 
        return current->data; 
    }

    // set the current pointer to the head: 
    void gotoHead() {
        current = head; 
    }


    // set the current pointer to the next node: 
    void gotoNext() {
        if (current) {
            current = current->next; 
        }
    }
    

    // print the linked list from head to tail: 
    void print () const {
        struct Node *temp = head; 
        while (temp) {
            cout << temp->data << " "; 
            temp = temp->next; 
        }
    }


};







// #include <iostream>
// using namespace std;

// // Assume LinkedList class is defined exactly as you've done

// int main() {
//     LinkedList* list1 = new LinkedList();
//     list1->append(10);
//     list1->append(20);
//     list1->append(30);

//     LinkedList* list2 = new LinkedList(*list1); // ✅ deep copy using copy constructor
//     list2->replace(20, 200);

//     cout << "list1: ";
//     list1->print(); // 10 20 30
//     cout << "\nlist2: ";
//     list2->print(); // 10 200 30

//     LinkedList* list3 = new LinkedList();
//     *list3 = *list2; // ✅ deep copy using assignment operator
//     list2->replace(200, 999);

//     cout << "\n\nAfter assignment and change:\n";
//     cout << "list2: ";
//     list2->print(); // 10 999 30
//     cout << "\nlist3: ";
//     list3->print(); // 10 200 30

//     // Cleanup
//     delete list1;
//     delete list2;
//     delete list3;

//     return 0;
// }
