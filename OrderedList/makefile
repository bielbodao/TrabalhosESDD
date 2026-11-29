all: ordered_list

ordered_list: main.c ordered_list.c ordered_list.h
	gcc -Wall -o ordered_list main.c ordered_list.c

run: ordered_list
	./ordered_list

clean:
	rm -f ordered_list
