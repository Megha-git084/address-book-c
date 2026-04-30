addressbook.exe : contact.o main.o populate.o file.o
	gcc -o addressbook.exe contact.o main.o populate.o file.o

contact.o : contact.c
	gcc -c contact.c
main.o : main.c
	gcc -c main.c 
populate.o : populate.c
	gcc -c populate.c
file.o : file.c
	gcc -c file.c
clean:
	rm *.exe *.o
 