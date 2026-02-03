CC = gcc
CFLAGS = -O2 -Wall -fopenmp
SRCDIR = src
BINDIR = bin

# Create bin directory if it doesn't exist
$(shell mkdir -p $(BINDIR))

TARGETS = $(BINDIR)/matrix_mul \
          $(BINDIR)/matrix_mul_blocked \
          $(BINDIR)/dijkstra \
          $(BINDIR)/tsp_solver \
          $(BINDIR)/hetero_approach1_with_timing \
          $(BINDIR)/hetero_approach2_with_timing \
          $(BINDIR)/hetero_approach_balanced

all: $(TARGETS)

$(BINDIR)/matrix_mul: $(SRCDIR)/matrix_mul.c
	$(CC) $(CFLAGS) -o $@ $<

$(BINDIR)/matrix_mul_blocked: $(SRCDIR)/matrix_mul_blocked.c
	$(CC) $(CFLAGS) -o $@ $<

$(BINDIR)/dijkstra: $(SRCDIR)/dijkstra.c
	$(CC) $(CFLAGS) -o $@ $<

$(BINDIR)/tsp_solver: $(SRCDIR)/tsp.c
	$(CC) $(CFLAGS) -o $@ $<

$(BINDIR)/hetero_approach1_with_timing: $(SRCDIR)/hetero_approach1_with_timing.c
	$(CC) $(CFLAGS) -o $@ $<

$(BINDIR)/hetero_approach2_with_timing: $(SRCDIR)/hetero_approach2_with_timing.c
	$(CC) $(CFLAGS) -o $@ $<

$(BINDIR)/hetero_approach_balanced: $(SRCDIR)/hetero_approach_balanced.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -rf $(BINDIR)

.PHONY: all clean
