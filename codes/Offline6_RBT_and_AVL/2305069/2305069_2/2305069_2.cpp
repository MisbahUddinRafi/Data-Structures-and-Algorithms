/*

Problem 2: You have to implement an AVL tree, which is a self-balancing binary search tree. 
This implementation provides the following features: 
● Insertion: You can insert a new node with a given key and value into the AVL tree. The 
tree will automatically balance itself after the insertion. 
● Deletion: You can delete an existing node with a given key from the AVL tree. The tree 
will automatically balance itself after the deletion. 
● Traversal: You can traverse the AVL tree in different orders, such as pre-order, in-order, 
post-order, or level-order. The tree will print the keys and values of each node during the 
traversal. 
Input 
The first line of input shows the total number of commands (N). 
Each of the following N commands has two integers ei and xi. 
ei 
Meaning 
0 
1 
2 
Delete an existing node with a given key xi from the AVL Tree. 
Insert a new node with a given key xi into the AVL Tree.  
Traverse the AVL Tree in different orders, such as pre-order (when xi = 1), 
in-order(when xi = 2), post-order(when xi = 3), or level-order(when xi = 4). 
Output 
The first line of input shows the number of output lines. 
For each command, you have to print three integers: ei, xi and ri, except for the traversal 
command.  
ri signifies the result of the corresponding command. 
ei 
0 
1 
ri 
1 if successful removal.  
0 if there is a node with key xi. 
1 if successful insertion. 
0 if there is already a program with priority xi. 
For ei = 2, Traverse and Print the tree  
Sample I/O 
Sample Input   
16 
1 9 
1 5 
1 10 
1 0 
1 6 
1 11 
1 -1 
1 2 
1 1 
1 1 
2 1 
2 2 
0 10 
0 10  
2 1  
2 2 

Sample Output 
16 
1 9 1 
1 5 1 
1 10 1 
1 0 1 
1 6 1 
1 11 1 
1 -1 1 
1 2 1 
1 1 1 
1 1 0 
9 1 0 -1 5 2 6 10 11 
9 1 10 0 5 11 -1 2 6 
0 10 1 
0 10 0 
1 0 -1 9 5 2 6 11 
1 0 9 -1 5 11 2 6 

Explanation
Line count 
Successful insertion 9 
Successful insertion 5 
Successful insertion 10 
Successful insertion 0 
Successful insertion 6 
Successful insertion 11 
Successful insertion -1 
Successful insertion 2 
Successful insertion 1 
Same value exists 
Pre-order traversal 
Level-order traversal 
Successful removal 10 
Value not exist 
Pre-order traversal 
Level-order traversal  
 
Constraints 
1 ≤ N ≤ 10e5 
1 ≤ xi ≤ 10e6 
0 ≤ ei ≤ 2 
 
More instructions 
● The program must accept input from a file and output to a file. 
● Write the AVL tree code so that it can be reused for other purposes, regardless of the data 
type

*/

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;


template <typename K, typename V>
class AVLTree {
private: 
    struct Node {
        K key;
        V value;  
        Node* left; 
        Node* right; 
        int height; 

        // constructor for Node
        Node(K k, V v) {
            key = k; 
            value = v; 
            left = right = nullptr; 
            height = 1; 
        }
    }; 

    // root node of the AVL tree, kept private
    Node* root;
    

    // ------------ HELPER FUNCTIONS --------------
    int getHeight(Node* x) {
        if (!x) return 0; 
        return x->height; 
    }
    
    int balanceFactor(Node* x) {
        if (!x) return 0; 
        return (getHeight(x->left) - getHeight(x->right)); 
    }
    
    
    Node* leftRotate(Node* x) {
        Node* y = x->right; 
        x->right = y->left; 
        y->left = x; 

        // update heights of x and y
        x->height = 1 + max(getHeight(x->left), getHeight(x->right)); 
        y->height = 1 + max(getHeight(y->left), getHeight(y->right)); 
        return y; 
    }


    Node* rightRotate(Node* x) {
        Node* y = x->left;
        x->left = y->right; 
        y->right = x; 

        // update heights of x and y
        x->height = 1 + max(getHeight(x->left), getHeight(x->right)); 
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        return y; 
    } 
    
    
    // ---------- INSERTION HELPERS -----------
    Node* insertHelper(K key, V value, Node* r, bool& inserted) {
        if (!r) {
            inserted = true; 
            r = new Node(key, value); 
            return r; 
        }

        // normal BST insertion cases (3 possibilities)
        // case 1 - key is already present
        if (key == r->key) {
            return r;         
        }
        if (key < r->key) {
            r->left = insertHelper(key, value, r->left, inserted);        // case 2 - search in left subtree
        } else {
            r->right = insertHelper(key, value, r->right, inserted);      // case 3 - search in right subtree
        }
        
        // update height
        r->height = 1 + max(getHeight(r->left), getHeight(r->right)); 


        // check Balance Factor and perform rotation
        int BF = balanceFactor(r); 
        
        // left - left: perform right rotation once
        if (BF > 1 && key < r->left->key) {
            return rightRotate(r); 
        }

        // right - right: perfrom left rotation once
        if (BF < -1 && r->right->key < key) {
            return leftRotate(r); 
        }
        
        // left - right: perfrom double rotation
        if (BF > 1 && r->left->key < key) {
            r->left = leftRotate(r->left); 
            return rightRotate(r); 
        }

        // right - left: perform double rotation
        if (BF < -1 && key < r->right->key) {
            r->right = rightRotate(r->right); 
            return leftRotate(r); 
        }
        

        // if BF is in {-1, 0, 1}
        return r; 
    }



    // --------------- DELETION HELPER -------------
    Node* findSuccessor(Node* r) {
        Node* temp = r; 
        while (temp && temp->left) {
            temp = temp->left; 
        }
        return temp; 
    }

    Node* deleteHelper(K key, Node* r, bool& deleted) {
        if (!r) return nullptr; 

        // ------------ BST NODE DELETION ------------
        if (key < r->key) {
            r->left = deleteHelper(key, r->left, deleted); 
        } else if (key > r->key) {
            r->right = deleteHelper(key, r->right, deleted); 
        } else {
            // found
            deleted = true; 
            if (!r->left || !r->right) {    // no child or one child
                Node* temp = nullptr; 
                if (r->left) temp = r->left; 
                else if (r->right) temp = r->right; 

                if (!temp) {    // no children
                    temp = r; 
                    r = nullptr; 
                    delete temp;
                } else {        // one child
                    Node* old = r; 
                    r = temp;       // replace r with its only child
                    delete old; 
                }

                 
            } else {        // two children present
                Node* temp = findSuccessor(r->right); 
                r->key = temp->key; 
                r->value = temp->value; 
                r->right = deleteHelper(temp->key, r->right, deleted); 
            }
        }

        // if tree had only one node
        if (!r) return nullptr;
        
        
        // update height
        r->height = 1 + max(getHeight(r->left), getHeight(r->right)); 

        
        // check BF and perform rotation: 
        int BF = balanceFactor(r); 
        
        // left - left: perform right rotation once
        if (BF > 1 && balanceFactor(r->left) >= 0) {
            return rightRotate(r); 
        }

        // right - right: perfrom left rotation once
        if (BF < -1 && balanceFactor(r->right) <= 0) {
            return leftRotate(r); 
        }
        
        // left - right: perfrom double rotation
        if (BF > 1 && balanceFactor(r->left) < 0) {
            r->left = leftRotate(r->left); 
            return rightRotate(r); 
        }

        // right - left: perform double rotation
        if (BF < -1 && balanceFactor(r->right) > 0) {
            r->right = rightRotate(r->right); 
            return leftRotate(r); 
        }
        

        // if BF is in {-1, 0, 1}
        return r; 
    }


    // ------------ TRAVERSAL HELPERS -----------
    void preorderHelper(Node* r) {
        if (!r) return; 
        cout << r->key << " "; 
        preorderHelper(r->left); 
        preorderHelper(r->right); 
    }

    void inorderHelper(Node* r) {
        if (!r) return; 
        inorderHelper(r->left); 
        cout << r->key << " "; 
        inorderHelper(r->right); 
    }

    void postorderHelper(Node* r) {
        if (!r) return; 
        postorderHelper(r->left); 
        postorderHelper(r->right); 
        cout << r->key << " "; 
    }

    

    // --------------- DESTRUCTOR HELPER ---------------
    void destroyTree(Node* temp) {
        if (!temp) return;
        destroyTree(temp->left); 
        destroyTree(temp->right); 
        delete temp; 
    }

public: 
    // ------------- CONSTRUCTOR & DESTRUCTOR -------------------
    AVLTree() {
        root = nullptr; 
    }

    ~AVLTree() {
        destroyTree(root); 
    }


    // ----------- INSERT ---------------
    bool insert(K key, V value) {
        bool inserted = false; 
        root = insertHelper(key, value, root, inserted); 
        return inserted; 
    }   


    // ----------- SEARCH ---------------
    bool search(K key) {
        Node* temp = root; 
        while (temp) {
            if (temp->key == key) return true; 
            else if (key < temp->key) temp = temp->left; 
            else temp = temp->right; 
        }
        return false;   // not found
    }


    // ----------- DELETE ---------------
    bool deleteNode(K key) {
        bool deleted = false; 
        root = deleteHelper(key, root, deleted); 
        return deleted; 
    }


    // ----------- TRAVERSAL ------------
    void preorder() {
        preorderHelper(root); 
    }

    void inorder() {
        inorderHelper(root); 
    }

    void postorder() {
        postorderHelper(root); 
    }

    void levelOrder() {
        if (!root) return; 
        queue<Node*> bfsQueue;  
        bfsQueue.push(root); 
        
        while (!bfsQueue.empty()) {
            Node* temp = bfsQueue.front(); 
            bfsQueue.pop(); 
            
            cout << temp->key << " "; 
            if (temp->left) bfsQueue.push(temp->left); 
            if (temp->right) bfsQueue.push(temp->right); 
        }
    }
    
}; 



int main() {
    int n;      // number of commands
    cin >> n; 

    AVLTree<int, int> tree; 

    cout << n << endl;      // output line count (will be written in output file)
    for (int i = 0; i < n; i++) {
        int e;
        int x;  
        cin >> e >> x; 

        // e = 0: delete, e = 1: insert, e = 2: traverse
        if (e == 2) {   // traversal
            if (x == 1) {
                tree.preorder(); 
                cout << endl; 
            } else if (x == 2) {
                tree.inorder(); 
                cout << endl; 
            } else if (x == 3) {
                tree.postorder(); 
                cout << endl; 
            } else if (x == 4) {
                tree.levelOrder(); 
                cout << endl; 
            }
        } else if (e == 1) {        // insertion
            cout << e << " " << x << " "; 
            if (tree.insert(x, x)) {      // same key and value for offline
                cout << 1 << endl; 
            } else {
                cout << 0 << endl; 
            }
        } else if (e == 0) {        // deletion
            cout << e << " " << x << " "; 
            if(tree.deleteNode(x)) cout << 1 << endl; 
            else cout << 0 << endl; 
        }

    }


    return 0;
}