CC := gcc

SRC := ./src/
INCLUDE := ./include/
BIN := ./bin/

SRCS := $(notdir $(wildcard $(SRC)*.c))
OBJS := $(patsubst %.c, %.o, $(SRCS))

INCLUDE_FLAG = -I $(INCLUDE)
CC_FLAGS = -Wall -Werror -Wextra

TARGET = main

VPATH := $(SRC)

all: clean build

echo:
	@echo $(OBJS)

build: $(OBJS)
	$(CC) $(addprefix $(BIN), $^) -o $(TARGET)

%.o: %.c
	mkdir -p $(BIN)
	$(CC) $(INCLUDE_FLAG) $(CC_FLAGS) -c $< -o $(BIN)$@

clean:
	rm -rf $(BIN)
	rm -f $(TARGET)