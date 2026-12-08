# ==================================================================
#  Makefile do jogo Faroleiro
#  Uso:  make          (compila)
#        make run      (compila e executa)
#        make clean    (apaga o executável)
#
#  No Windows, ajuste RAYLIB_PATH se a Raylib não estiver em C:/raylib
# ==================================================================

CXX      ?= g++
CXXFLAGS  = -std=c++17 -O2 -Wall -Wextra
SRC       = $(wildcard src/*.cpp)

ifeq ($(OS),Windows_NT)
    RAYLIB_PATH ?= C:/raylib/raylib/src
    TARGET   = Faroleiro.exe
    INCLUDES = -I$(RAYLIB_PATH)
    LIBS     = -L$(RAYLIB_PATH) -lraylib -lopengl32 -lgdi32 -lwinmm
else
    TARGET   = faroleiro
    INCLUDES =
    LIBS     = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

$(TARGET): $(SRC) $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(INCLUDES) $(LIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: run clean
