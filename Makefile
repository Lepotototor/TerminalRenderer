CXX = g++
CPPFLAGS = -Iinclude
CXXFLAGS = -Wall -Werror -std=c++23 -Wold-style-cast

SRC = $(wildcard src/*.cc)
OBJ := $(SRC:.cc=.o)
BIN = renderer

all: $(BIN)

$(BIN): $(OBJ)
	$(CXX) $^ $(LDFLAGS) -o $@

debug: CXXFLAGS += -g -O0 -fsanitize=address
debug: LDFLAGS += -g -O0 -fsanitize=address
debug: ${BIN}

clean:
	${RM} ${BIN} ${OBJ} out.log

.PHONY: all debug clean
