CFLAGS = -Wall -ansi -pedantic -c


test:test_ififo
	./test_ififo > test.txt
	diff test.txt sortie.txt -l
	rm test.txt
	

test_ififo:ififo.o test_ififo.o
	gcc -o $@ $^

ififo.o:ififo.c ififo.h
	gcc $(CFLAGS) $<

test_ififo.o:test_ififo.c
	gcc $(CFLAGS) $<

clean:
	-rm *.o
	-rm test_ififo
