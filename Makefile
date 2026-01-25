all : mini_projet4

mini_projet4 : main.o pic.o vector.o
	gcc main.o pic.o vector.o -o mini_projet4 -Wall

main.o : main.c
	gcc -c main.c -o main.o -Wall
pic.o : pic.c 
	gcc -c pic.c -o pic.o -Wall
vector.o : vector.c
	gcc -c vector.c -o vector.o -Wall