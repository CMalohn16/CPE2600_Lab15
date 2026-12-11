CC=gcc
CFLAGS=-c -Wall -g
LDFLAGS=-lm -lpthread -lrt
SOURCES=waveletTransform.c filter.c
OBJECTS=$(SOURCES:.c=.o)
EXECUTABLE=wavelet

all: $(SOURCES) $(EXECUTABLE)

# pull in dependency info for *existing* .o files
-include $(OBJECTS:.o=.d)

wavelet: waveletTransform.o filter.o
	$(CC) waveletTransform.o filter.o $(LDFLAGS) -o $@

.c.o: 
	$(CC) $(CFLAGS) $< -o $@
	$(CC) -MM $< > $*.d

clean:
	rm -rf $(OBJECTS) $(EXECUTABLE) *.d


