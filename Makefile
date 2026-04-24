include sources.mk

# Replace the .cpp with .o (for compiling all object files)
OBJS = $(SOURCES:.cpp=.o)

# C++ compile flags
CPPFLAGS = -Wall

# Linker flags
LDFLAGS = -lGL -lGLU -lglut -lm

# Target executable name
TARGET = gravity_sim

# Generate object files (not linking)
%.o : %.cpp
	g++ -c $(CPPFLAGS) $(HEADERS) $< -o $@ $(LDFLAGS) 
	
# Compile all (not linking)
.PHONY: compile-all
compile-all: $(OBJS)

# Link everything and show sizes of memory segments
$(TARGET).out: $(OBJS)
	g++ $(CPPFLAGS) $(OBJS) -o $@ $(LDFLAGS)

# Build into a final executable
.PHONY: build
build: $(TARGET).out

# Cleaning all generated files
.PHONY: clean
clean:
	rm -f src/*.o
