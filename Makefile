CC = gcc
CFLAGS = -Wall -Wextra -Werror -g
LDLIBS = -lcheck -lm -lpthread -lrt -lsubunit -lsqlite3
OBJS = treemap.o input-plain.o input-text.o input-sql.o split-linear.o split-binary.o split-pathbased.o split-balanced.o place.o paint-vector.o paint-raster.o
TEST_OBJS = test-treemap.o split-linear.o split-binary.o split-pathbased.o split-balanced.o place.o paint-vector.o paint-raster.o

# Build the main executable
all: treemap

treemap: $(OBJS)
	$(CC) $(CFLAGS) -o treemap $(OBJS) $(LDLIBS)

# Build and run the test executable
test: $(TEST_OBJS)
	$(CC) $(CFLAGS) -o test-treemap $(TEST_OBJS) $(LDLIBS)
	./test-treemap

# Generate documentation with Doxygen
doc:
	doxygen Doxyfile

# Run Valgrind for memory checking
memcheck: treemap
	valgrind --leak-check=full --track-origins=yes ./treemap plain:example-plain.dat binary place:WNES vector:100:100

# Clean build artifacts
clean:
	rm -f *.o treemap test-treemap *.pgm *.aux *.log *.pdf *.synctex.gz *.vector *.tex

# Generic rule to build object files
%.o: %.c %.h
	$(CC) $(CFLAGS) -c $< -o $@
