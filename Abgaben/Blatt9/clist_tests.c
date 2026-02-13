
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "clist.h"

// debugging helper, prints list
int clist_printf(clist_node_t ** clist)
{
    if ( !*clist ) return 0;

    for(clist_node_t * p = (*clist)->next; p != *clist ; p = p->next)
    {
        printf("%p: %d ", (void*)p, p->data);
    }
    printf("%p: %d\n", (void*)*clist, (*clist)->data);

    return 0;
}

// 0x: Special cases

// * tests whether clist_destroy() works with empty lists
void test_01()
{
    printf("Test 01... ");

    clist_node_t * clist = NULL;
    clist_destroy(&clist);

    printf("Done.\n");
}

// * tests whether clist_remove_after() fails for empty lists
void test_02()
{
    printf("Test 02... ");

    clist_node_t * clist = NULL;
    assert( clist_remove_after(&clist) );

    printf("Done.\n");
}

// * tests whether clist_insert_after() can be called on empty list
void test_03()
{
    printf("Test 03... ");

    clist_node_t * clist = NULL;
    assert( clist_insert_after(&clist, 1) == 0 );
    assert( clist != NULL );
    clist_destroy(&clist);

    printf("Done.\n");
}

// * tests whether clist_remove_after() works for a single element
void test_04()
{
    printf("Test 04... ");

    clist_node_t * clist = NULL;
    clist_insert_after(&clist, 1);
    assert( clist != NULL );
    clist_remove_after(&clist);

    printf("Done.\n");
}

// 1x: short lists

// inserts two elements, then removes them
// * tests clist_insert_after up to two elements
// * tests clist_remove_after for up to two elements

void test_10()
{
    printf("Test 10... ");

    clist_node_t * clist = NULL;

    clist_insert_after(&clist, 1);
    clist_insert_after(&clist, 2);
    assert(clist->data == 1 && clist->next->data == 2);
    assert(clist->next->next == clist);

    clist_remove_after(&clist);
    assert(clist != NULL);
    assert(clist->data == 1);
    assert(clist->next == clist);
    
    clist_remove_after(&clist);
    assert(clist == NULL);

    printf("Done.\n");
}

// inserts three elements, then destroys the list
// * tests clist_insert_after up to three elements
// * tests clist_destroy() up to three elements

void test_11()
{
    printf("Test 11... ");

    clist_node_t * clist = NULL;

    clist_insert_after(&clist, 1);
    clist_insert_after(&clist, 2);
    clist_insert_after(&clist, 3);
    
    assert(clist->data == 1 && clist->next->data == 3 && clist->next->next->data == 2);
    assert(clist->next->next->next == clist);

    clist_destroy(&clist);
    assert(clist == NULL);

    printf("Done.\n");
}

// inserts three elements, removes last one
// * tests clist_insert_after up to three elements
// * tests clist_destroy() at non-start element

void test_12()
{
    printf("Test 12... ");

    clist_node_t * clist = NULL;

    clist_insert_after(&clist, 1);
    clist_insert_after(&clist, 2);
    clist_insert_after(&clist, 3);
    
    assert(clist->data == 1 && clist->next->data == 3 && clist->next->next->data == 2);
    assert(clist->next->next->next == clist);

    clist_remove_after(&(clist->next));
    assert(clist->data == 1 && clist->next->data == 3);
    assert(clist->next->next == clist);

    clist_destroy(&clist);
    assert(clist == NULL);

    printf("Done.\n");
}

// 2x: longer random lists

// randomly inserts and removes list elements

void test_20()
{
    printf("Test 20... ");

    clist_node_t * clist = NULL;

    // start element
    clist_insert_after(&clist, 0);

    for(int i = 0; i < 100; ++i)
    {
        // insert one element
        for(int j = 0; j < rand() % 10; clist = clist->next);
        clist_insert_after(&clist, i);
        
        // insert another element
        for(int j = 0; j < rand() % 10; clist = clist->next);
        clist_insert_after(&clist, i);

        // delete an element
        for(int j = 0; j < rand() % 10; clist = clist->next);
        clist_remove_after(&clist);
    }
    clist_destroy(&clist);

    printf("Done.\n");
}

// 3x: other tests

void test_30()
{
    printf("Test 30... ");

    clist_node_t * clist = NULL;
	clist_insert_after(&clist, 1);
	clist_remove_after(&clist);
    assert(clist == NULL);

	clist_insert_after(&clist, 1);
	//clist_remove_after(&(clist->next));
    clist_remove_after(&clist);
    assert(clist == NULL);

    printf("Done.\n");
}

int main(void)
{
    test_01();    
    test_02();
    test_03();
    test_04();

    test_10();
    test_11();
    test_12();

    test_20();

    test_30();

    return 0;
}
