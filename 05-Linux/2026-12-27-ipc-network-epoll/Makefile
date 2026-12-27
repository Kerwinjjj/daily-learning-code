CC := gcc
CFLAGS := -Wall -Wextra -std=c11 -O2

TARGETS := pipe_demo fifo_demo shared_memory_demo \
           tcp_echo_server tcp_echo_client \
           udp_echo_server udp_echo_client epoll_server

.PHONY: all clean

all: $(TARGETS)

pipe_demo: pipe_demo.c
	$(CC) $(CFLAGS) $< -o $@

fifo_demo: fifo_demo.c
	$(CC) $(CFLAGS) $< -o $@

shared_memory_demo: shared_memory_demo.c
	$(CC) $(CFLAGS) $< -o $@

tcp_echo_server: tcp_echo_server.c
	$(CC) $(CFLAGS) $< -o $@

tcp_echo_client: tcp_echo_client.c
	$(CC) $(CFLAGS) $< -o $@

udp_echo_server: udp_echo_server.c
	$(CC) $(CFLAGS) $< -o $@

udp_echo_client: udp_echo_client.c
	$(CC) $(CFLAGS) $< -o $@

epoll_server: epoll_server.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(TARGETS)
