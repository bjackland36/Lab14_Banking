CC=gcc
CFLAGS=-c -Wall -g
SOURCES= Client.c
OBJECTS=$(SOURCES:.c=.o)
EXECUTABLE=client
SERVER_SOURCES= Server.c
SERVER_OBJECTS=$(SERVER_SOURCES:.c=.o)
SERVER_EXECUTABLE=server

all: $(SOURCES) $(SERVER_SOURCES) $(EXECUTABLE) $(SERVER_EXECUTABLE)

# pull in dependency info for *existing* .o files
-include $(OBJECTS:.o=.d) $(SERVER_OBJECTS:.o=.d)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@

$(SERVER_EXECUTABLE): $(SERVER_OBJECTS)
	$(CC) $(SERVER_OBJECTS) -o $@ -lm

.c.o: 
	$(CC) $(CFLAGS) $< -o $@
	$(CC) -MM $< > $*.d

clean:
	rm -rf $(OBJECTS) $(SERVER_OBJECTS) $(EXECUTABLE) $(SERVER_EXECUTABLE) *.d