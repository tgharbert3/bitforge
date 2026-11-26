objects	=	sll.o	sll_client.o
Cflags 	=	-Wall -Wextra

sll : $(objects)
	gcc $(Cflags) -o sll $(objects)

sll.o	:	../include/sll.h
	gcc $(Cflags) -c ../src/sll.c

sll_client.o	:	../include/sll.h
	gcc  $(Cflags) -c sll_client.c


.PHONY	:	clean
clean	:
	rm sll $(objects)
