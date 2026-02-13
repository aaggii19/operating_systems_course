all: clist clist.o
CFLAGS   = -g -Wall -Wextra  -Werror\
		   -fsanitize=address -fsanitize=undefined	

clist: clist.o
	gcc $(CFLAGS) clist_tests.c clist.o

clist.o: clist.c
	gcc -c $(CFLAGS) clist.c


