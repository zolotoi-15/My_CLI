CC = gcc
CFLAGS = -Wall -Wextra -O2 -g -Wno-unused-parameter
LDFLAGS = -lreadline
TARGET = my_cli
SOURCES = my_cli.c
OBJS = $(SOURCES:.c=.o)

.PHONY: all clean install uninstall run debug

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) *.gch

install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

uninstall:
	rm -f /usr/local/bin/$(TARGET)

run: $(TARGET)
	./$(TARGET)

debug: clean
	$(CC) -g -O0 my_cli.c -o $(TARGET)_debug -lreadline
	gdb ./$(TARGET)_debug

test: $(TARGET)
	@echo "Тестирование автодополнения..."
	@echo -e "list\nbackup\nexit" | ./$(TARGET) 2>&1 | grep -E "(прекрасная|ужасная|Выход)" || true
