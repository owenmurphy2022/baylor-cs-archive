GG=g++
CFLAGS=-I.
DEPS = Huffman.hpp

%.o: %.c $(DEPS)
	$(GG) -c -o $@ $< $(CFLAGS)

exe: main.o Huffman.o
	$(GG) main.o Huffman.o -o exe

main.o: main.cpp
	$(GG) -c main.cpp

Huffman.o: Huffman.cpp Huffman.hpp
	$(GG) -c Huffman.cpp

clean:
	rm *.o exe
