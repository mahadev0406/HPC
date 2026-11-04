CC      = mpicc
CFLAGS  = -O2 -Wall
LDFLAGS = -lm

TARGETS = problem1_hello problem2_blocking problem3_nonblocking problem4_ring problem5_grid

all: $(TARGETS)

problem1_hello: problem1_hello.c
	$(CC) $(CFLAGS) $< -o $@

problem2_blocking: problem2_blocking.c
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)

problem3_nonblocking: problem3_nonblocking.c
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)

problem4_ring: problem4_ring.c
	$(CC) $(CFLAGS) $< -o $@

problem5_grid: problem5_grid.c
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)

clean:
	rm -f $(TARGETS)
