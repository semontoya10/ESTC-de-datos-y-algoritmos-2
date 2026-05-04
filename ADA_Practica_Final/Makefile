# ==============================================================================
# Makefile - Practica Final Integradora ADA
# Compilacion con C++17
# ==============================================================================

CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

SRC_DIR  = src
SRC      = $(SRC_DIR)/main.cpp \
           $(SRC_DIR)/CSVParser.cpp \
           $(SRC_DIR)/ModuloA.cpp \
           $(SRC_DIR)/ModuloB.cpp \
           $(SRC_DIR)/ModuloC.cpp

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
