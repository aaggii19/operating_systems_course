#include <stdlib.h>

typedef struct CyclicListNode{
    struct CyclicListNode * next;
    int data;
} clist_node_t;

//inserts new node after clist; returns 0 if successful
int clist_insert_after(clist_node_t ** clist, int data){
    if(*clist == NULL){     //if list empty
        clist_node_t *newList = (clist_node_t *) malloc(sizeof(clist_node_t));
        newList->next = newList;
        newList->data = data;
        *clist = newList;
        
        return 0;
    }   
    else
    {    
        clist_node_t * newNode = (clist_node_t *) malloc(sizeof(clist_node_t));
        clist_node_t * oldNext;
        if((*clist)->next == *clist){     //clist had only 1 element
            oldNext = *clist;
            newNode->next = oldNext;
            newNode->data = data;
            (*clist)->next = newNode;
            return 0;
        }
        else{   //clist had more than 1 element
            oldNext = (*clist)->next;       //save old next node
            newNode->next = oldNext;        //set new node next to old node
            newNode->data = data;       
            (*clist)->next = newNode;
            return 0;
        }
    }
    return 1;
}

//remove the node after clist; returns 0 if successful
//if the list becomes empty, sets clist to NULL
int clist_remove_after(clist_node_t ** clist){
    if(*clist != NULL){     //if clist is not empty
        clist_node_t *current, *after;
        current = *clist;
        if(current->next != current){ 
            after = current->next->next;
            free(current->next);
            current->next = after;
            return 0;
        }
        else
        {
            free(current);
            *clist = NULL;
            return 0;
        }
        
    }
    return 1;
}


//frees all nodes in clist , and sets clist to NULL
int clist_destroy(clist_node_t ** clist){

    if(*clist == NULL){     //clist was empty
        clist = NULL;
        return 0;
    }
    else if((*clist)->next == NULL){    //clist only had one element
        free(*clist);
        clist = NULL;
        return 0;
    }
    else{                           //clist had multiple elements
        clist_node_t *current;
        clist_node_t *future;
        current = *clist;
        future = (*clist)->next;
        while(future != *clist){ //as long as there are at least 2 different elements in the list
            free(current);
            current = future;
            future = current->next;
        }
        free(current);
        *clist = NULL;
        return 0;
    }
    return 1;
}