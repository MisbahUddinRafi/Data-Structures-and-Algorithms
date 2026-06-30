#include <stdio.h>
// #include "arrayList.h"
#include "linkedList.h"

int main()
{
    FILE* file = fopen("in_prob.txt", "r");
    if(file == NULL){
        return 1;
    }

    // arrayList dal, fl;
    linkedList dal, fl;
    
    // initialize the lists
    init (&dal); 
    init (&fl); 

    int func, param;
    while(fscanf(file, "%d", &func) == 1 && func != 0)
    {
        if(func == 1 && fscanf(file, "%d", &param) == 1){
            printf("Recruit %d\n", param);
            
            // implement logic here
            int ret = is_present (param, &fl); 
            if (!ret) {
                printf ("DA list:\n"); 
                insert (param, &dal); 
            } else {
                printf ("In the Foe list, cannot recruit\n"); 
            }
        }
        else if(func == 2 && fscanf(file, "%d", &param) == 1){
            printf("Fire %d\n", param);
            
            // implement logic here
            printf ("DA list:\n"); 
            delete_item (param, &dal); 
            
            printf ("Foe list:\n"); 
            insert (param, &fl); 
        }
        else if(func == 3 && fscanf(file, "%d", &param) == 1){
            printf("Check %d\n", param);
            
            //implement logic here
            int ret = is_present (param, &dal); 
            if (ret) printf ("Friend\n"); 
            else {
                ret = is_present (param, &fl); 
                if (ret) printf ("Foe\n");
                else printf ("Unknown\n");  
            }
        }
        else{
            break;
        }
        printf("\n");
    }
   
    // free memory
    free_list (&dal); 
    free_list (&fl); 
    
    return 0;
}