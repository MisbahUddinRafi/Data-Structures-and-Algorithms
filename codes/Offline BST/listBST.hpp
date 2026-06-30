#ifndef LISTBST_H
#define LISTBST_H

#include "BST.hpp"
#include <iostream>
#include <stdexcept>

/**
 * Binary Search Tree implementation using linked list structure
 * 
 * @tparam Key - The type of keys stored in the BST
 * @tparam Value - The type of values associated with keys
 */
template <typename Key, typename Value>
class ListBST : public BST<Key, Value> {
private:
    /**
     * Node class for the binary search tree
     */
    class Node {
    public:
        Key key;
        Value value;
        Node* left;
        Node* right;
        
        Node(Key k, Value v) : key(k), value(v), left(nullptr), right(nullptr) {}
    };
    
    Node* root;
    size_t node_count;
    
    // TODO: Implement private helper functions as needed
    // Start your private helper functions here


    // **********************************************************************************
    // *************************** private helper functions *****************************
    // **********************************************************************************
    
    // search a node by key and return the node if found :
    Node* find_node (Key key) const {
        Node *temp = root; 
        while (temp) {
            if (key == temp->key) return temp; 
            else if (key < temp->key) temp = temp->left; 
            else temp = temp->right; 
        }
        return NULL; 
    }



    // Inorder traversal and printing : 
    void inorder_traversal (Node *x) const {
        if (x == NULL) return; 
        inorder_traversal (x->left);        // visit left
        std::cout << " (" << x->key << ":" << x->value << ")";       // visit root
        inorder_traversal (x->right);       // visit right
    }


    // Preorder traversal and printing :
    void preorder_traversal (Node *x) const {
        if (x == NULL) return; 
        std::cout << " (" << x->key << ":" << x->value << ")";       // visit root
        preorder_traversal (x->left);        // visit left
        preorder_traversal (x->right);       // visit righ   
    }
    

    // Postorder traversal and printing : 
    void postorder_traversal (Node *x) const{
        if (x == NULL) return; 
        postorder_traversal (x->left);        // visit left
        postorder_traversal (x->right);       // visit right
        std::cout << " (" << x->key << ":" << x->value << ")";       // visit root
    }


    // Default Traversal and printing : 
    void default_traversal (Node *x) const {
        if (!x) return; 

        std::cout << " (" << x->key << ":" << x->value;
        if (x->left) default_traversal (x->left); 
        if (x->right) {
            if (!(x->left)) std::cout << " ()";         // only one right child
            default_traversal (x->right); 
        }
        std::cout << ")"; 

    }



    // clear the tree by traversing in postorder: 
    void clear_tree (Node *x) {
        if (!x) return; 
        clear_tree (x->left); 
        clear_tree (x->right); 
        delete x; 
    }



    // search the parent of a node and return the parent node : 
    Node* find_parent (Node *x) const {
        Node *child = root; 
        Node *parent = NULL; 

        while (child) {
            if (child == x) return parent; 
            parent = child; 
            if (child->key < x->key) child = child->right; 
            else child = child->left; 
        }

        return NULL; 
    }


    // replace the older node with the newer one : 
    void transplant (Node *older, Node *newer) {
        if (older == root) {
            root = newer;       // update the root pointer if we are replacing the current root
            return; 
        } 
        
        Node *parent = find_parent(older); 
        if (!parent) return;
        else if (parent->left == older) parent->left = newer; 
        else parent->right = newer; 
    }


    // search for the successor of a node and return the successor node : 
    Node* find_successor (Node *x) const {
        if (!x) return NULL; 

        if (x->right) {             // if right subtree exists, then the successor must be in that tree
            Node *successor = x->right; 
            while (successor->left) {   
                successor = successor->left;        // search the minimum node in the right subtree
            }
            return successor; 
        } else {
            // find the node whose left subtree descendent is x, that node is the successor of x
            Node *child = x; 
            Node *parent = find_parent(x); 

            while (parent && parent->right == child) {      // search until child becomes parent->left
                child = parent;
                parent = find_parent (child); 
            }
            return parent;      // parent may be null
        }
    }
    // End your private helper functions here



public:
    /**
     * Constructor
     */
    ListBST() : root(nullptr), node_count(0) {}
    




    /**
     * Destructor
     */
    ~ListBST() {
        // TODO: Implement destructor to free memory
        clear (); 
    }
    




    /**
     * Insert a key-value pair into the BST
     */
    bool insert(Key key, Value value) override {
        // TODO: Implement insertion logic

        // check if the key already exists in the BST or not :
        if (find (key)) {
            return false; 
        }

        // create a new node : 
        Node *newNode = new Node (key, value); 
        
        // no root, tree is empty : 
        if (!root) {
            root = newNode; 
            node_count += 1; 
            return true; 
        }
        
        
        // there is a root, so now apply BST property : 
        Node *temp = root; 
        while (true) {
            if (newNode->key < temp->key) {
                if (temp->left) temp = temp->left;
                else {
                    temp->left = newNode;
                    node_count++; 
                    return true; 
                }
            } 
            else {
                if (temp->right) temp = temp->right;
                else {
                    temp->right = newNode; 
                    node_count++; 
                    return true; 
                } 
            }
        }
    }
    




    /**
     * Remove a key-value pair from the BST
     */
    bool remove(Key key) override {
        // TODO: Implement removal logic

        Node *target = find_node (key); 
        if (!target) return false; 

        // case 1 : no left child 
        if (!(target->left)) {
            transplant (target, target->right); 
        } 
        // case 2 : no right child 
        else if (!(target->right)) {
            transplant (target, target->left); 
        }
        // case 3 : have both left and right child 
        else {
            /**
             * 1. find the successor of the target node in the right subtree
             * 2. case A : successor == target->right 
             *          ** transplant (target, successor)
             *          ** successor->left = target->left
             * 3. case B : successor != target->right 
             *          ** transplant (successor, successor->right)
             *          ** successor->right = target->right
             *          ** successor->left = target->left
             *          ** transplant (target, successor)
             *   */   

            // find the successor of target node : 
            Node *successor = find_successor (target); 

            // case B : 
            if (successor != target->right) {
                transplant (successor, successor->right); 
                successor->right = target->right; 
            }

            // case A : 
            transplant (target, successor);
            successor->left = target->left; 
        }

        // delete the node : 
        node_count -= 1; 
        delete target; 
        return true; 
    }
    




    /**
     * Find if a key exists in the BST
     */
    bool find(Key key) const override {
        // TODO: Implement find logic

        if (find_node (key)) return true;
        else return false;  

    }





    /**
     * Find a value associated with a given key
     */
    Value get(Key key) const override {
        // TODO: Implement get logic

        // search the key :
        Node *target = find_node (key); 
        if (target) {
            return target->value; 
        } else {
            throw std::runtime_error ("key not found in the BST");   
        }
    }




    /**
     * Update the value associated with a given key
     */
    void update(Key key, Value value) override {
        // TODO: Implement update logic

        Node *temp = find_node (key); 
        if (temp) temp->value = value; 
        else throw std::runtime_error ("key not found in the BST"); 
    }






    /**
     * Clear all elements from the BST
     */
    void clear() override {
        // TODO: Implement clear logic

        // traverse in post-order and delete each node : 
        clear_tree (root); 
        root = NULL; 
        node_count = 0; 
    }
    




    /**
     * Get the number of keys in the BST
     */
    size_t size() const override {
        // TODO: Implement size logic

        return node_count; 

    }
    




    /**
     * Check if the BST is empty
     */
    bool empty() const override {
        // TODO: Implement empty check logic

        return root == NULL; 

    }
    



    /**
     * Find the minimum key in the BST
     */
    Key find_min() const override {
        // TODO: Implement find_min logic
        
        // no root, BST is empty : 
        if (!root) {
            throw std::runtime_error ("the BST is empty"); 
        }

        Node *temp = root; 
        while (temp->left) {
            temp = temp->left;      // search in the left subtree
        }
        return temp->key;         
    }
    



    /**
     * Find the maximum key in the BST
     */
    Key find_max() const override {
        // TODO: Implement find_max logic

        // no root, BST is empty : 
        if (!root) {
            throw std::runtime_error ("the BST is empty"); 
        }

        Node *temp = root; 
        while (temp->right) {
            temp = temp->right;         // search in the right subtree
        }
        return temp->key;        
    }




    /**
     * Print the BST using specified traversal method
     */
    void print(char traversal_type = 'D') const override {
        // TODO: Implement print logic

        // D = default traversal with correct parenthesizaion
        // I = inorder traversal
        // P = preorder traversal
        // O = postorder traversal

        if (!root) {
            std::cout << "tree is empty" << std::endl; 
            return; 
        }

        if (traversal_type == 'D') {
            std::cout << "BST (Default):"; 
            default_traversal (root); 
            std::cout << std::endl; 
        } else if (traversal_type == 'I') {
            std::cout << "BST (In-order):"; 
            inorder_traversal (root);  
            std::cout << std::endl; 
        } else if (traversal_type == 'P') {
            std::cout << "BST (Pre-order):"; 
            preorder_traversal (root); 
            std::cout << std::endl; 
        } else if (traversal_type == 'O') {
            std::cout << "BST (Post-order):"; 
            postorder_traversal (root);
            std::cout << std::endl;  
        } else {
            throw std::invalid_argument ("unknown traversal type"); 
        }
        
    }
    
};

#endif // LISTBST_H