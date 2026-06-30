#include <iostream>
using namespace std;

class ListQueue {
private:
    struct Node {
        int data;
        Node *next;

        // node constructor:
        Node(int d, struct Node *n) {
            data = d;
            next = n;
        }
    };

    Node *front_node;
    Node *rear_node;
    int current_size;


    public:
    // Constructor implementation
    ListQueue() {
        front_node = nullptr;
        rear_node = nullptr;
        current_size = 0;
    }

    // Destructor implementation
    ~ListQueue() {
        clear();
    }

    // Enqueue implementation (add an item at the rear of the queue)
    void enqueue(int item) {
        // create a new Node :
        Node *newNode = new Node(item, nullptr);

        // case 1: List is empty :
        if (!front_node || current_size == 0) {
            front_node = newNode;
        }
        
        // case 2: List is not empty :
        else if (rear_node) {
            rear_node->next = newNode;
        }

        // update the rear node :
        rear_node = newNode;
        current_size++;
    }


    // Dequeue implementation (remove an item from the front of the queue)
    int dequeue() {
        // case 1: list is empty :
        if (!front_node || current_size == 0) {
            return -1; 
        }

        // case 2: Only one node is in the list :
        else if (current_size == 1) {
            rear_node = nullptr;
        }

        // delete the first node :
        int ret = front_node->data;
        Node *temp = front_node;
        front_node = front_node->next; // update the front node
        delete temp;
        current_size--;

        return ret;
    }

    // Clear implementation (delete all elements)
    void clear() {
        while (front_node) {
            Node *temp = front_node;
            front_node = front_node->next;
            delete temp;
        }

        front_node = rear_node = nullptr;
        current_size = 0;
    }

    // Size implementation (return the current number of elements)
    int size() const {
        return current_size;
    }

    // Front implementation (get the element at the front of the queue)
    int front() const {
        if (current_size == 0 || !front_node) {
            return -1; 
        }
        
        return front_node->data;
    }

    // Back implementation (get the element at the back of the queue)
    int back() const {
        if (current_size == 0 || !front_node || !rear_node) {
            return -1; 
        }
        
        return rear_node->data;
    }

    // Empty implementation (check if the queue is empty)
    bool empty() const {
        return current_size == 0;
    }

    // Print implementation (print elements from front to rear)
    string toString() const {
        string queueString = "<";
        Node *temp = front_node;

        while (temp) {
            string s = to_string(temp->data);
            queueString.append(s);
            if (temp->next) {
                queueString.append(", ");
            }
            temp = temp->next;
        }

        queueString.append("|");
        return queueString;
    }
};