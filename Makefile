include config.mk

SOURCES_DIR := .
SOURCES := $(shell find $(SOURCES_DIR) -name '*.c')
OBJECTS := $(SOURCES:%.c=%.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) -o $@ $(LDFLAGS) $(OBJECTS)

%.o: %.c
	$(CC) -o $@ -c $(CFLAGS) $<

clean:
	@rm -rf *.o *.bmp $(TARGET)

.PHONY: all clean