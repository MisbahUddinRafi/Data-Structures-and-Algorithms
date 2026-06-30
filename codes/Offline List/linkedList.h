#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int element;
    struct Node* next;
    struct Node* prev;
} node;


typedef struct 
{
    // declare head, tail, cur and other variables you need
    node* head; 
    node* tail; 
    node* cur; 
} linkedList;



void init(linkedList* list)
{
    // implement initialization
    list->head = NULL; 
    list->cur = NULL; 
    list->tail = NULL; 
}

void free_list(linkedList* list)
{
    // implement destruction of list
    list->cur = list->head; 
    while (list->cur) {
        node* temp = list->cur; 
        list->cur = list->cur->next; 
        free (temp);  
    } 
}



void print(linkedList* list)
{
    // implement list printing
    node* temp = list->head; 
    printf ("["); 
    if (temp) {
        while (temp) {
            printf ("%d", temp->element); 
            if (temp == list->cur) {
                printf ("|"); 
            }
            if (temp->next) {
                printf (" "); 
            }
            temp = temp->next;  
        }
    } else {
        printf (".");       // if temp == NULL, then the list is empty, so print [.]
    }
    printf ("]\n");
    return;  
}



void insert(int item, linkedList* list)
{   
    /* 4 cases : 
        1. list is empty ---> head = newnode 
        2. new head inserted ---> head = newnode 
            == but this is not possible here, because we have to insert after the current node 
        3. new tail inserted ---> tail = newnode
        4. new node at random position ---> cur->next = newnode
    */

    // create a new node : 
    node* newNode = (node *) malloc (sizeof (node)); 
    newNode->element = item; 
    newNode->next = newNode->prev = NULL; 
    

    // implement insert function
    if (list->head == NULL) { 
        // no elements in the list, so this is the first element of the list : 
        list->head = list->cur = list->tail = newNode;  
    } else if (list->cur->next == NULL) {
        // we are inserting a new tail in the list :  
        newNode->prev = list->cur; 
        list->cur->next = newNode; 
        list->tail = newNode; 
        list->cur = newNode;
    } else {
        // random position : 
        newNode->next = list->cur->next; 
        newNode->prev = list->cur; 
        list->cur->next->prev = newNode; 
        list->cur->next = newNode; 
        list->cur = newNode; 
    }

    print (list); 
}

int delete_cur(linkedList* list)
{
    // implement deletion of current index function
    if (list->cur) {
        // update head if necessary :
        if (list->cur == list->head) {
            list->head = list->head->next;
            if (list->head) list->head->prev = NULL; 
        }
        // update tail if necessary : 
        if (list->cur == list->tail) {
            list->tail = list->tail->prev; 
            if (list->tail) list->tail->next = NULL;  
        } 

        // link the prev and next nodes : 
        node* temp = list->cur; 
        if (temp->prev) temp->prev->next = temp->next;
        if (temp->next) temp->next->prev = temp->prev;  
        

        // update the current node pointer : 
        int ret = list->cur->element;           // collect the return value before updating the cur pointer
        if (list->cur->next) {
            list->cur = list->cur->next;        
        } else if (list->cur->prev) {
            list->cur = list->cur->prev;    
        } else {
            list->cur = NULL;       // cur was only one remaining node
        }
        
        free (temp);            // free the memory of the node
        print (list); 
        return ret; 
    } else {
        printf ("list is empty\n"); 
        return -1; 
    }
    
}

void append(int item, linkedList* list)
{
    // implement append function
    node* newNode = (node *) malloc (sizeof (node)); 
    newNode->element = item; 
    newNode->next = newNode->prev = NULL; 
    
    // if the list is empty : 
    if (list->head == NULL) {
        list->head = newNode; 
        list->tail = newNode; 
        list->cur = newNode; 
    } else {
        list->tail->next = newNode; 
        newNode->prev = list->tail; 
        list->tail = newNode;
    } 
    print (list); 
    return; 
}


int size(linkedList* list)
{
    // implement size function
    int n = 0;      // n = size 
    node* temp = list->head; 
    while (temp) {
        n++; 
        temp = temp->next; 
    }
    return n; 
}

void prev(int n, linkedList* list)
{
    // implement prev function
    while (list->cur->prev && n>0) {
        list->cur = list->cur->prev; 
        n--; 
    }
    print (list); 
}

void next(int n, linkedList* list)
{
    // implement next function
    while (list->cur->next && n>0) {
        list->cur = list->cur->next; 
        n--; 
    }
    print (list); 
}

int is_present(int n, linkedList* list)
{
    // implement presence checking function
    node* temp = list->head; 
    while (temp) {
        if (temp->element == n) return 1;       // found
        else temp = temp->next; 
    }
    return 0;       // not found 
}

void clear(linkedList* list)
{
    // implement list clearing function
    free_list (list); 
    init (list); 
    print(list); 
}

void delete_item(int item, linkedList* list)
{
    // implement item deletion function
    node* temp = list->head; 
    while (temp) {
        if (temp->element == item) {
            // if we are deleting the head : 
            if (list->head == temp) {
                list->head = list->head->next;          // update head node
                if (list->head) list->head->prev = NULL;  
            }
            // if we are deleting the tail : 
            if (list->tail == temp) {
                list->tail = list->tail->prev;          // update tail node 
                if (list->tail) list->tail->next = NULL;  
            } 

            // link the prev and next nodes : 
            if (temp->next) temp->next->prev = temp->prev; 
            if (temp->prev) temp->prev->next = temp->next; 
            
            // if we have to update the cur pointer : 
            if (list->cur == temp) {
                if (list->cur->next) list->cur = list->cur->next; 
                else if (list->cur->prev) list->cur = list->cur->prev;
                else list->cur = NULL; 
            }

            free (temp); 
            print (list);
            return;  
        } else {
            temp = temp->next; 
        }
    }

    if (temp == NULL) {
        printf ("%d not found\n", item); 
    }
    return; 
}

void swap_ind(int ind1, int ind2, linkedList* list)
{
    // implement swap function
    node* first = list->head; 
    node* second = list->head; 

    // count the number of nodes : 
    int list_size = size (list); 
    

    if (ind1 < 0 || list_size <= ind1 || ind2 < 0 || list_size <= ind2) {
        printf ("wrong index\n"); 
        return; 
    }

    while (ind1) {
        first = first->next; 
        ind1--; 
    }

    while (ind2) {
        second = second->next; 
        ind2--;
    }

    // exchange the values : 
    int temp = first->element; 
    first->element = second->element; 
    second->element = temp; 

    print (list); 
}


// from online section C : 
void combine (linkedList *list) {
    if (list->head == NULL || list->cur->next == NULL || list->cur->next->next == NULL) {
        printf ("Invalid\n"); 
        return; 
    } else {
        int sum = list->cur->element + list->cur->next->element + list->cur->next->next->element; 
        delete_cur (list);
        delete_cur(list); 
        insert (sum, list);  
        prev(1, list); 
        int deleted_item = delete_cur(list); 

        print (list); 
    }
}

// you can define helper functions you need