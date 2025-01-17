CC = g++
CFLAGS = -std=c++23 -Wall

SRC1 = main.cpp
SRC2 = FuzzyMatcher.cpp
SRC3 = timer.cpp
HDR1 = FuzzyMatcher.h
HDR2 = timer.h
EXEC = fuzzy

.PHONY: all clean

all: $(EXEC)

$(EXEC): $(SRC1) $(SRC2) $(SRC3) $(HDR1) $(HDR2)
	$(CC) $(CFLAGS) -o $(EXEC) $(SRC1) $(SRC2) $(SRC3)

clean:
	rm -f $(EXEC)