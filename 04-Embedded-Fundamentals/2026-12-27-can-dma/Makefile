CC := gcc
CFLAGS := -Wall -Wextra -std=c11 -O2

TARGETS := can_frame_demo dma_transfer_demo

.PHONY: all clean

all: $(TARGETS)

can_frame_demo: can_frame_demo.c
	$(CC) $(CFLAGS) $< -o $@

dma_transfer_demo: dma_transfer_demo.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(TARGETS)
