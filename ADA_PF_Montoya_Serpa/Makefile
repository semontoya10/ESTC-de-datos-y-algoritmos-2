# ==============================================================================
# Makefile - Practica Final Integradora ADA
# Compilacion con C++17
# ==============================================================================

CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

SRC_DIR  = src
SRC      = $(SRC_DIR)/main.cpp \
           $(SRC_DIR)/parser.cpp \
           $(SRC_DIR)/mergesort.cpp \
           $(SRC_DIR)/binary_search.cpp \
           $(SRC_DIR)/graph.cpp \
           $(SRC_DIR)/kruskal.cpp \
           $(SRC_DIR)/knapsack.cpp

TARGET   = practica_final

# Detectar sistema operativo
ifeq ($(OS),Windows_NT)
    TARGET_EXT = .exe
    RM = del /Q
else
    TARGET_EXT =
    RM = rm -f
endif

all: $(TARGET)$(TARGET_EXT)

$(TARGET)$(TARGET_EXT): $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $^

run: $(TARGET)$(TARGET_EXT)
	./$(TARGET)$(TARGET_EXT)

clean:
	$(RM) $(TARGET)$(TARGET_EXT)

.PHONY: all run clean
