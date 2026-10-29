CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I.

LIB_NAME = libasn1c_runtime_lib
STATIC_TARGET = lib$(LIB_NAME).a
SHARED_TARGET = lib$(LIB_NAME).so

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)


all: static shared

# 1. Tạo Thư viện tĩnh (.a)
static: $(STATIC_TARGET)

$(STATIC_TARGET): $(OBJS)
	ar rcs $@ $^

# 2. Tạo Thư viện động/chia sẻ (.so)
shared: CFLAGS += -fPIC
shared: $(SHARED_TARGET)

$(SHARED_TARGET): $(OBJS)
	$(CC) -shared -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(STATIC_TARGET) $(SHARED_TARGET)
	@echo "Đã dọn dẹp sạch sẽ!"

.PHONY: all static shared clean