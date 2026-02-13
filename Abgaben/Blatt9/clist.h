typedef struct CyclicListNode{
    struct CyclicListNode * next;
    int data;
} clist_node_t;

//inserts new node after clist; returns 0 if successful
int clist_insert_after(clist_node_t ** clist, int data);

//remove the node after clist; returns 0 if successful
//if the list becomes empty, sets clist to NULL
int clist_remove_after(clist_node_t ** clist);

//frees all nodes in clist , and sets clist to NULL
int clist_destroy(clist_node_t ** clist);