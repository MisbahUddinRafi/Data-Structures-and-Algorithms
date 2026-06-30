#include <iostream>
#include <fstream>
#include <string>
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
        return 1;
    }

    BST<string, int> *bst1 = new ListBST<string, int>();
    if (!bst1) {
        cerr << "Memory allocation failed\n";
        return 2;
    }
    BST<string, int> *bst2 = new ListBST<string, int>();
    if (!bst2) {
        cerr << "Memory allocation failed\n";
        delete bst1; // Clean up previously allocated memory
        return 3;
    }

    int n;
    in_file >> n;
    for (int i = 0; i < n; ++i) {
        // TODO: Implement the logic to read Phil's words
        // Start your code here

        // insert the words from file to bst1 : 
        string word; 
        in_file >> word; 
        
        if (bst1) {
            bool search_word = bst1->find (word); 
            if (search_word) {
                // the word is present in the BST, just update the value : 
                int val = bst1->get (word); 
                bst1->update (word, val+1);
            } else {
                // the word is not present in the BST, so insert the new word : 
                bool success = bst1->insert (word, 1); 
                if (!success) cerr << "key " << word << " insertion failed" << endl; 
            }  
        } else {
            // BST is empty, so this is the first key of the BST : 
            bool success = bst1->insert (word, 1); 
            if (!success) cerr << "key " << word << " insertion failed" << endl;
        }

        // End your code here
    }
    for (int i = 0; i < n; ++i) {
        // TODO: Implement the logic to read Claire's words
        // Start your code here
        string word; 
        in_file >> word; 
        
        if (bst2) {
            bool search_word = bst2->find (word); 
            if (search_word) {
                // the word is present in the BST, just update the value : 
                int val = bst2->get (word); 
                bst2->update (word, val+1);
            } else {
                // the word is not present in the BST, so insert the new word : 
                bool success = bst2->insert (word, 1); 
                if (!success) cerr << "key " << word << " insertion failed" << endl; 
            }  
        } else {
            // BST is empty, so this is the first key of the BST : 
            bool success = bst2->insert (word, 1); 
            if (!success) cerr << "key " << word << " insertion failed" << endl;
        }
        // End your code here
    }





    // TODO: Implement the logic to print the initial state of both hands
    // Start your code here

    cout << "Phil's words:" << endl;
    bst1->print ('I');
    cout << endl; 

    cout << "Claire's words: " << endl; 
    bst2->print ('I'); 

    // End your code here




    cout << "\nGame starts!\n\n";
    cout << "==============================\n";

    while (true) {
        string word;
        in_file >> word;
        
        // TODO: Implement the logic to process the game turn and print both hands after each turn
        // Start your code here

        // search and print the search result : 
        bool found1 = bst1->find (word);
        bool found2 = bst2->find (word);
        
        if (found1) cout << "Phil has " << word << "!" << endl; 
        if (found2) cout << "Claire has " << word << "!" << endl; 


        // if found, update the value : 
        if (found1) {
            int val = bst1->get (word); 
            if (val == 1) {
                bool success = bst1->remove (word); 
                if (!success) cout << "key removal failed" << endl; 
            } 
            else {
                bst1->update (word, val-1);
            } 
        }
        if (found2) {
            int val = bst2->get (word); 
            if (val == 1) {
                bool success = bst2->remove (word);
                if (!success) cout << "key removal failed" << endl; 
            } 
            else {
                bst2->update (word, val-1); 
            }
        }


        // check if someone won or not : 
        if (bst1->empty() && bst2->empty()) {
            cout << "It's a tie!" << endl; 
            break; 
        } 
        if (bst1->empty()) {
            cout << "Phil wins!" << endl; 
            break; 
        } 
        if (bst2->empty()) {
            cout << "Claire wins!" << endl; 
            break; 
        }
        

        // print the current condition of the players : 
        cout << endl; 
        cout << "Phil's remaining words: " << endl; 
        bst1->print ('I'); 
        cout << endl; 

        cout << "Claire's remaining words: " << endl; 
        bst2->print ('I'); 
        cout << endl; 

        
        // End your code here
        cout << "==============================\n";
    }

    in_file.close();
    delete bst1;
    delete bst2;
    return 0;
}