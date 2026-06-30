#include <iostream>
#include <fstream>
#include "listBST.hpp"

using namespace std;

int main(int argc, char **argv) {
    if (argc != 2) {
        cerr << "Usage: filename" << "\n";
        return 1;
    }
    ifstream in_file(argv[1]);
    if (!in_file) {
        cerr << "Unable to open file\n";
        return 2;
    }
    char c, str[5];
    int val;
    BST<int, int> *bst = new ListBST<int, int>();
    if (!bst) {
        cerr << "Memory allocation failed\n";
        return 3;
    }
    while (in_file >> c) {
        // TODO: Implement the logic to read commands from the file and output accordingly
        // After every insertion and removal, print the BST in nested parentheses format
        // Handle exceptions where necessary and print appropriate error messages

        // Start your code here
        switch (c) {

            case 'I': {        // insert key
                in_file >> val;
            
                bool success = bst->insert (val, val);  
                if (success) {
                    cout << "Key " << val << " inserted into BST, "; 
                } else { 
                    cout << "Insertion failed! Key " << val <<  " already exists in BST, "; 
                }

                bst->print();           // print the current BST in default order
                break; 
            }


            case 'D': {       // delete key
                in_file >> val; 

                bool success = bst->remove (val); 
                if (success) {
                    cout << "Key " << val << " removed from BST, "; 
                } else { 
                    cout << "Removal failed! Key " << val << " not found in BST, "; 
                }

                bst->print();           // print the current BST in default order
                break; 
            }


            case 'E': {        // empty check
                if (bst->empty()) {
                    cout << "Empty" << endl; 
                } else {
                    cout << "Not Empty" << endl; 
                }

                break; 
            }


            case 'F': {        // find a key
                in_file >> val; 

                if (bst->find (val)) {
                    cout << "Key " << val << " found in BST." << endl; 
                } else {
                    cout << "Key " << val << " not found in BST." << endl;
                }

                break; 
            }


            case 'S': {        // size of BST
                cout << "Size: " << bst->size() << endl; 
                break; 
            }


            case 'M': {        // find Max or Min in BST
                in_file >> str; 

                // check the input string : 
                int len = 0; 
                while (str[len]) len++; 
            
                if (len == 3 && str[0] == 'M' && str[1] == 'a' && str[2] == 'x') {
                    cout << "Maximum value: " << bst->find_max() << endl; 
                } 
                else if (len == 3 && str[0] == 'M' && str[1] == 'i' && str[2] == 'n') {
                    cout << "Minimum value: " << bst->find_min() << endl; 
                } 
                else {
                    cout << ("invalid argument") << endl; 
                }

                break; 
            }


            case 'T': {            // traverse (inorder, preorder or postorder)
                in_file >> str; 

                // calculate length of the string : 
                int len = 0; 
                while (str[len]) len++; 

                if (len == 2 && str[0] == 'I' && str[1] == 'n') bst->print ('I');           // print BST (in-order)
                else if (len == 3 && str[0] == 'P' && str[1] == 'r' && str[2] == 'e') bst->print ('P');     // print BST (pre-order)  
                else if (len == 4 && str[0] == 'P' && str[1] == 'o' && str[2] == 's' && str[3] == 't') bst->print ('O');    // print BST (post-order)
                else cout << ("unknown traversal type") << endl;
                
                break;  
            }


            default: {
                cout << ("invalid BST operation") << endl; 
            }
        }
        // End your code here
    }
    in_file.close();
    delete bst;
    return 0;
}
