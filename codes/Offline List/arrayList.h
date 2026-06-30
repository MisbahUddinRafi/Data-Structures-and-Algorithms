#include <stdio.h>
#include <stdlib.h>

typedef struct ArrayList {
    int *array;

    // declare variables you need
    int cur;        // to keep track of the current index
    int maxSize;    // max size of the array  
    int size;       // array's current size
    int mid;        // to check if the array is more than 50% full
    int quarter;    // to check if the array is less than 25% full
} arrayList;



void init(arrayList* list)
{
    // implement initialization 
    list->cur = 0; 
    list->size = 0; 
    list->maxSize = 2;          // initial capacity = 2
    list->mid = list->maxSize/2;  
    list->quarter = list->maxSize/4; 

    // allocate memory : 
    list->array = (int *) malloc (list->maxSize * sizeof (int)); 
}

void free_list(arrayList* list)
{
    // implement destruction of list
    free (list->array);  
}



void increase_capacity(arrayList* list)
{
    // implement capacity increase
    if (list->size > list->mid) {
        int *temp = (int *) malloc (2*list->maxSize * sizeof (int)); 
        for (int i = 0; i < list->size; i++) {
            temp[i] = list->array [i];      // copy all the elements to the new large array
        } 

        // free the previous array : 
        free (list->array); 
        list->array = temp;         // point to the new larger array  

        printf ("Capacity increased from %d to %d\n", list->maxSize, 2*list->maxSize);
        
        // update the variables : 
        list->maxSize *= 2; 
        list->mid = list->maxSize/2; 
        list->quarter = list->maxSize/4;
    }
}

void decrease_capacity(arrayList* list)
{
    // implement capacity decrease
    if (list->size < list->quarter) {
        int newSize = list->maxSize/2; 
        int *temp = (int *) malloc (newSize * sizeof (int)); 
        for (int i = 0; i < list->size; i++) {
            temp[i] = list->array [i];          // copy all the elements to the new smaller array
        } 

        // free the previous array : 
        free (list->array); 
        list->array = temp;         // point to the new smaller array

        printf ("Capacity decreased from %d to %d\n", list->maxSize, newSize);
        
        // update the variables : 
        list->maxSize /= 2; 
        list->mid = list->maxSize/2; 
        list->quarter = list->maxSize/4; 
    }
}



void print(arrayList* list)
{
    // implement list printing
    printf ("["); 
    if (list->size > 0) {               
        for (int i = 0; i < list->size; i++) {
            printf ("%d", list->array[i]); 

            if (i == list->cur) printf ("|"); 
            if (i < list->size - 1) printf (" "); 
        }
    } else {
        printf (".");           // if the array list is empty, print [.]
    }
    printf ("]\n"); 
}




void insert(int item, arrayList* list)
{
    // implement insert function
    // if the list is empty : 
    if (list->size == 0) {          
        list->array[0] = item; 
    } else {
        // shift the elements to right by 1 index :
        for (int i = list->size - 1; i > list->cur; i--) {
            list->array[i + 1] = list->array[i]; 
        }

        // insert the new element : 
        list->array[list->cur + 1] = item; 
        list->cur += 1; 
    }

    // update the variables : 
    list->size += 1; 
    increase_capacity (list); 
    
    print (list); 
}


int delete_cur(arrayList* list)
{   
    // implement deletion of current index function
    if (list->size > 0) {
        int ret = list->array[list->cur]; 
        
        // shift all the elements to left side by 1 index : 
        for (int i = list->cur; i < list->size - 1; i++) {
            list->array[i] = list->array[i+1]; 
        }

        if (list->cur == list->size - 1) {
            list->cur -= 1;        // update current index if the last element is deleted 
            if (list->cur < 0) list->cur = 0;   // if the list has become empty
        }

        //  update variables : 
        list->size -= 1; 
        decrease_capacity (list); 

        print (list); 
        return ret; 
    } else {
        printf ("the list is empty\n"); 
        return -1; 
    }
    
}

void append(int item, arrayList* list)
{
    // implement append function
    if (list->size >= list->maxSize) increase_capacity (list); 
    
    list->array[list->size] = item;
    if (list->size == 0) list->cur = 0; 
    
    list->size += 1; 
    increase_capacity (list); 
    
    print (list); 
}

int size(arrayList* list)
{
    // implement size function
    return list->size; 
}

void prev(int n, arrayList* list)
{
    // implement prev function
    while (list->cur > 0 && n>0) {
        list->cur --; 
        n--; 
    }

    print (list); 
}

void next(int n, arrayList* list)
{
    // implement next function
    while (list->cur < list->size-1 && n>0) {
        list->cur ++; 
        n--; 
    }

    print (list); 
}

int is_present(int n, arrayList* list)
{
    // implement presence checking function
    for (int i = 0; i < list->size; i++) {
        if (list->array[i] == n) return 1; 
    }
    return 0; 
}

void clear(arrayList* list)
{
    // implement list clearing function
    free_list (list); 
    init (list); 
    print (list); 
}

void delete_item(int item, arrayList* list)
{
    // implement item deletion function
    for (int i = 0; i < list->size; i++) {
        if (list->array[i] == item) {
            // shift all the elements to the left side by 1 index : 
            for (int j = i; j < list->size - 1; j++) {
                list->array[j] = list->array[j+1]; 
            }


            list->size -= 1; 
            if (i < list->cur) list->cur -= 1;          // update current index if necessary 
            decrease_capacity (list); 
            
            print (list); 
            return; 
        }
    }

    printf ("%d not found\n", item); 
    return; 
}

void swap_ind(int ind1, int ind2, arrayList* list)
{
    // implement swap function
    if (ind1 < 0 || list->size <= ind1 || ind2 < 0 || list->size <= ind2) {
        printf ("invalid index\n"); 
    } else {
        int temp = list->array[ind1]; 
        list->array[ind1] = list->array[ind2]; 
        list->array[ind2] = temp; 
        print (list); 
    }
}




// from online section C : 
void combine (arrayList *list) {
    if (list->cur + 2 >= list->size) {
        printf ("Invalid\n"); 
        return; 
    }

    int sum = 0; 
    for (int i = 0; i < 3; i++) {
        sum += list->array[i+list->cur]; 
    }

    delete_cur (list); 
    delete_cur (list); 
    insert (sum, list); 
    prev (1, list);
    delete_cur (list); 
    
    print (list); 
}

// you can define helper functions you need