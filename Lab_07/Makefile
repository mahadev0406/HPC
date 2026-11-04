CC = mpicc
CFLAGS = -O2 -Wall
LDFLAGS = -lm

TARGET = block_cyclic_mpi

all: $(TARGET)

$(TARGET): block_cyclic_mpi.c
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)

clean:
	rm -f $(TARGET)

