/*

Problem 1: A super-computer named TEUB has many running processes. Each process has a 
priority x. Two active processes in TEUB cannot have equal priorities. When a process finishes 
its task, it gets terminated. Sometimes, the programmers of TEUB want to know how many 
running processes have priorities less than y. The programmers hired you to help them using the 
Red-Black tree. 
The input has four types of commands.  
● Initiation of a program 
● Termination of a program 
● Searching for a program 
● Find the programs with lower priority 
Input 
The first line of input shows the total number of commands (N). 
Each of the following N commands has two integers ei and xi. 
ei 
Meaning 
0 
1 
2 
Terminate the program with priority xi. 
Initiate a program with priority xi.  
Search the program with priority xi. 
3 
Output 
Find the number of programs with priority less than xi. 
The first line of input shows the number of output lines. 
For each command, you have to print three integers ei, xi and ri.  
ri signifies the result of the corresponding command. 
ei 
0 
ri 
1 if successful termination.  
0 if there is no program with priority xi 
1 1 if successful initiation 
0 if there is already a program with priority xi 
2 1 if found 
0 if not found 
3 The number of programs with priority < xi. 
 
 
Sample I/O 
Sample Input   
11 
1 1 
1 2 
1 3 
1 1 
0 1 
0 4 
2 3 
2 5 
1 1 
3 3 
3 6 

Sample Output
11 
1 1 1 
1 2 1 
1 3 1 
1 1 0 
0 1 1 
0 4 0 
2 3 1 
2 5 0 
1 1 1 
3 3 2 
3 6 3 

Explanation
Line count 
Successful initiation 1 
Successful initiation 2 
Successful initiation 3 
Same priority (1) exists 
Successful termination 1 
No priority (4) exists 
Priority 3 found 
Priority 5 not found 
Successful initiation 1 
2 programs having priority < 3 
3 programs having priority < 6 
 
Constraints 
1 ≤ N ≤ 10e5 
1 ≤ xi ≤ 10e6 
0 ≤ ei ≤ 3 
Each command must be executed in logarithmic time. 
 
More instructions 
● The program must accept input from a file and output to a file. 
● Write the Red-Black Tree code so that it can be reused for other purposes, regardless of 
the data type

*/

#include <iostream>
#include <vector>
using namespace std;



template <typename T>
class RedBlackTree {
private: 
    enum Color {
        RED, 
        BLACK
    }; 

    struct Node {
        T key; 
        Color color; 
        Node *left, *right, *parent; 
        int subtreeSize;    

        Node (T k) {
            key = k; 
            color = RED; 
            left = right = parent = nullptr; 
            subtreeSize = 1; 
        }
    }; 

    // root is kept private
    Node* root; 


    // ------------- HELPER FUNCTIONS ----------------

    int getSubtreeSize(Node* x) {
        if(!x) return 0; 
        return x->subtreeSize; 
    }

    void updateSubtreeSize(Node* x) {
        if (x) {
            x->subtreeSize = 1 + getSubtreeSize(x->left) + getSubtreeSize(x->right); 
        }
    }

    void updateUpwards(Node* x) {
        while (x) {
            updateSubtreeSize(x);
            x = x->parent;
        }
    }

    // ------------- ROTATION HELPERS ------------------
    void leftRotate(Node* x) {
        Node* y = x->right; 
        x->right = y->left; 
        if(y->left) y->left->parent = x; 

        y->parent = x->parent; 
        
        if(!x->parent) {
            root = y; 
        } else if (x == x->parent->left) {
            x->parent->left = y; 
        } else {
            x->parent->right = y; 
        }

        y->left = x; 
        x->parent = y; 

        updateSubtreeSize(x); 
        updateSubtreeSize(y); 
    }

    void rightRotate(Node* x) {
        Node* y = x->left;
        x->left = y->right;
        if (y->right) y->right->parent = x;

        y->parent = x->parent;
        if (!x->parent) {
            root = y;
        } else if (x == x->parent->right) {
            x->parent->right = y;
        } else {
            x->parent->left = y;
        }

        y->right = x;
        x->parent = y;

        updateSubtreeSize(x);
        updateSubtreeSize(y);
    }



    // ------------ SEARCH HELPER --------------
    Node* searchNode(T key) {
        Node* current = root; 
        while (current) {
            if (key == current->key) return current; 
            else if (key < current->key) current = current->left; 
            else current = current->right; 
        }
        return nullptr; 
    }



    // --------------- RB TREE PROPERTY MAINTAINING HELPER ---------------
    void fixTreeProperty(Node* z) {
        // if parent is RED then property is violated
        while(z->parent && z->parent->color == RED) {
            Node* grandParent = z->parent->parent;      // grand parent will always exist if parent is RED
            
            // check uncle's color
            if (z->parent == grandParent->left) {       // uncle is right child of grand parent
                Node* uncle = grandParent->right; 

                if(uncle && uncle->color == RED) {      // uncle is RED
                    // change colors of grand parent, uncle and parent
                    z->parent->color = BLACK;       // parent was RED before
                    uncle->color = BLACK;           // uncle was RED before
                    grandParent->color = RED;       // grand parent was obviously BLACK before (cause it was having RED children)
                    z = grandParent;         // go upwards
                } else {    // uncle DNE or is BLACK
                    // rotation case
                    if (z == z->parent->right) {    // left right case
                        z = z->parent; 
                        leftRotate (z); 
                    } 

                    // left left case
                    z->parent->color = BLACK;       // parent was RED before
                    grandParent->color = RED;       // grand parent was obviously BLACK before (cause it's child was RED)
                    rightRotate(grandParent); 
                }

            } else {        // uncle is left child of grand parent
                Node* uncle = grandParent->left; 

                if(uncle && uncle->color == RED) {      // uncle is RED
                    // change colors of grand parent, uncle and parent
                    z->parent->color = BLACK;       // parent was RED before
                    uncle->color = BLACK;           // uncle was RED before
                    grandParent->color = RED;       // grand parent was obviously BLACK before (cause it was having RED children)
                    z = grandParent;         // go upwards
                } else {    // uncle DNE or is BLACK
                    // rotation case
                    if (z == z->parent->left) {    // right left case
                        z = z->parent; 
                        rightRotate (z); 
                    } 

                    // right right case
                    z->parent->color = BLACK;       // parent was RED before
                    grandParent->color = RED;       // grand parent was obviously BLACK before (cause it's child was RED)
                    leftRotate(grandParent); 
                }
            }
        }

        root->color = BLACK; 
    }




    // ------------- DELETION HELPERS -----------------
    void transplant(Node* u, Node* v) {
        if (!u->parent) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;

        if (v) v->parent = u->parent;
    }

    Node* minimum(Node* node) {
        while (node->left)
            node = node->left;
        return node;
    }

    void fixDelete(Node* x, Node* parent) {
        while ((x != root) && (x == nullptr || x->color == BLACK)) {

            if (x == parent->left) {
                Node* w = parent->right;

                if (w && w->color == RED) {
                    w->color = BLACK;
                    parent->color = RED;
                    leftRotate(parent);
                    w = parent->right;
                }

                if ((!w->left || w->left->color == BLACK) &&
                    (!w->right || w->right->color == BLACK)) {

                    if (w) w->color = RED;
                    x = parent;
                    parent = x->parent;
                } else {

                    if (!w->right || w->right->color == BLACK) {
                        if (w->left) w->left->color = BLACK;
                        w->color = RED;
                        rightRotate(w);
                        w = parent->right;
                    }

                    w->color = parent->color;
                    parent->color = BLACK;
                    if (w->right) w->right->color = BLACK;
                    leftRotate(parent);
                    x = root;
                    break;
                }
            } else {
                Node* w = parent->left;

                if (w && w->color == RED) {
                    w->color = BLACK;
                    parent->color = RED;
                    rightRotate(parent);
                    w = parent->left;
                }

                if ((!w->right || w->right->color == BLACK) &&
                    (!w->left || w->left->color == BLACK)) {

                    if (w) w->color = RED;
                    x = parent;
                    parent = x->parent;
                } else {

                    if (!w->left || w->left->color == BLACK) {
                        if (w->right) w->right->color = BLACK;
                        w->color = RED;
                        leftRotate(w);
                        w = parent->left;
                    }

                    w->color = parent->color;
                    parent->color = BLACK;
                    if (w->left) w->left->color = BLACK;
                    rightRotate(parent);
                    x = root;
                    break;
                }
            }
        }

        if (x) x->color = BLACK;
    }


public: 
    // constructor
    RedBlackTree() {
        root = nullptr; 
    }

    // ----------- INSERTION --------------
    bool insert(T key) {
        if (searchNode(key)) return false; 

        Node* z = new Node(key); 
        Node* y = nullptr; 
        Node* x = root; 

        // go to the leaf node
        while (x) {
            y = x; 
            x->subtreeSize += 1; 
            if (key < x->key) x = x->left; 
            else x = x->right; 
        }

        // parent child relation pointer update
        z->parent = y; 
        if (!y) root = z; 
        else if (key < y->key) y->left = z; 
        else y->right = z; 

        fixTreeProperty(z); 
        return true;    // successful insertion
    }



    // ---------- SEARCHING -------------
    bool search(T key) {
        if (searchNode(key)) return true; 
        return false; 
    }



    // ------------- COUNTING SMALLER ELEMENTS ---------------
    int countLessThan(T key) {
        Node* current = root;
        int count = 0;

        while (current) {
            if (key <= current->key) {
                current = current->left;
            } else {
                count += 1 + getSubtreeSize(current->left);     // current node and all other nodes in the left subtree are smaller than key
                current = current->right;
            }
        }
        return count;
    }


    // -------------- DELETION ------------------------
    bool deleteNode(T key) {

        Node* z = searchNode(key);
        if (!z) return false;

        Node* y = z;
        Node* x = nullptr;
        Node* parent = nullptr;
        Color originalColor = y->color;

        if (!z->left) {
            x = z->right;
            parent = z->parent;
            transplant(z, z->right);
        }
        else if (!z->right) {
            x = z->left;
            parent = z->parent;
            transplant(z, z->left);
        }
        else {
            y = minimum(z->right);
            originalColor = y->color;
            x = y->right;

            if (y->parent == z) {
                parent = y;
                if (x) x->parent = y;
            }
            else {
                parent = y->parent;
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }

            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
            updateSubtreeSize(y);
        }

        updateUpwards(parent);

        delete z;

        if (originalColor == BLACK)
            fixDelete(x, parent);

        return true;
    }

};



int main() {
    int n;      // n = number of commands
    cin >> n;       // read from a file

    RedBlackTree<int> tree; 

    cout << n << endl;      // total number of output lines
    for (int i = 0; i < n; i++) {
        int e, x; 
        cin >> e >> x; 

        // e = 0: terminate/delete x
        // e = 1: initiate/insert x
        // e = 2: search x
        // e = 3: find elements less than x
        cout << e << " " << x << " "; 
        if (e == 1) {
            if (tree.insert(x)) cout << 1 << endl; 
            else cout << 0 << endl; 
        } else if (e == 0) {
            if (tree.deleteNode(x)) cout << 1 << endl; 
            else cout << 0 << endl; 
        } else if (e == 2) {
            if (tree.search(x)) cout << 1 << endl; 
            else cout << 0 << endl; 
        } else if (e == 3) {
            cout << tree.countLessThan(x) << endl; 
        }
    }

    return 0;
}