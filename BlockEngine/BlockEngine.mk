CXX = g++
WINCXX = x86_64-w64-mingw32-g++

# Change this to your real FreeType folder name.
FT_DIR = external/freetype-2.x.x
FT_WIN_LIB = $(FT_DIR)/build-win/libfreetype.a

# NEW: Assimp
ASSIMP_DIR = external/assimp
ASSIMP_WIN_LIB = $(ASSIMP_DIR)/build-win/lib/libassimp.a

CXXFLAGS = -Isrc -Iexternal/glad/include -I$(FT_DIR)/include -I$(ASSIMP_DIR)/include
LDFLAGS =

DEBUGFLAGS = -g -O0 -Wall -Wextra -Wshadow -Wsign-compare -D_GLIBCXX_ASSERTIONS
SANFLAGS = -fsanitize=address,undefined -fno-omit-frame-pointer

SRC = $(shell find src -name "*.cpp")
OBJ = $(SRC:.cpp=.o)

# NEW: -lassimp (Linux: sudo apt install libassimp-dev)
LINUXLIBS = -lGL -lglfw -ldl -lm -lcrypto -lfreetype -lassimp

# NEW: assimp include (generated config.h), lib paths, and libs
WINLIBS = -Iexternal/glfw-3.5.1/include \
	-I$(ASSIMP_DIR)/build-win/include \
	-Lexternal/glfw-3.5.1/build-win/src \
	-L$(FT_DIR)/build-win \
	-L$(ASSIMP_DIR)/build-win/lib \
	-L$(ASSIMP_DIR)/build-win/contrib/zlib \
	-lglfw3 -lfreetype -lassimp -lzlibstatic \
	-lopengl32 -lgdi32 -luser32 -lshell32 -lwinmm -lshlwapi \
	-static-libgcc -static-libstdc++

all: BlockEngine

# ---------- FreeType for Windows (built once) ----------

$(FT_WIN_LIB):
	cmake -S $(FT_DIR) -B $(FT_DIR)/build-win \
		-DCMAKE_SYSTEM_NAME=Windows \
		-DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc \
		-DCMAKE_BUILD_TYPE=Release \
		-DBUILD_SHARED_LIBS=OFF \
		-DFT_DISABLE_ZLIB=ON -DFT_DISABLE_BZIP2=ON -DFT_DISABLE_PNG=ON \
		-DFT_DISABLE_HARFBUZZ=ON -DFT_DISABLE_BROTLI=ON
	cmake --build $(FT_DIR)/build-win

# ---------- NEW: Assimp for Windows (built once) ----------

$(ASSIMP_WIN_LIB):
	cmake -S $(ASSIMP_DIR) -B $(ASSIMP_DIR)/build-win \
		-DCMAKE_SYSTEM_NAME=Windows \
		-DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc \
		-DCMAKE_CXX_COMPILER=x86_64-w64-mingw32-g++ \
		-DCMAKE_BUILD_TYPE=Release \
		-DBUILD_SHARED_LIBS=OFF \
		-DASSIMP_BUILD_TESTS=OFF \
		-DASSIMP_BUILD_ASSIMP_TOOLS=OFF \
		-DASSIMP_INSTALL=OFF
	cmake --build $(ASSIMP_DIR)/build-win -j$$(nproc)

# ---------- Linux ----------

BlockEngine: $(OBJ) external/glad/src/glad.o
	$(CXX) $^ -o $@ $(LDFLAGS) $(LINUXLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

external/glad/src/glad.o: external/glad/src/glad.c
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: BlockEngine
	./BlockEngine

# ---------- Linux gdb (no sanitizers) ----------

gdb: BlockEngineGDB
	gdb ./BlockEngineGDB

BlockEngineGDB: $(SRC) external/glad/src/glad.c
	$(CXX) $(DEBUGFLAGS) $(CXXFLAGS) $(SRC) external/glad/src/glad.c -o $@ $(LINUXLIBS)

# ---------- Linux sanitizers (no gdb) ----------

san: BlockEngineSAN
	./BlockEngineSAN

BlockEngineSAN: $(SRC) external/glad/src/glad.c
	$(CXX) $(DEBUGFLAGS) $(SANFLAGS) $(CXXFLAGS) $(SRC) external/glad/src/glad.c -o $@ $(LINUXLIBS)

# ---------- Windows ----------

windows: BlockEngine.exe

BlockEngine.exe: $(SRC) external/glad/src/glad.c external/glfw-3.5.1/build-win/src/libglfw3.a $(FT_WIN_LIB) $(ASSIMP_WIN_LIB)
	$(WINCXX) $(CXXFLAGS) $(SRC) external/glad/src/glad.c $(WINLIBS) -o $@

run-windows: BlockEngine.exe
	wine ./BlockEngine.exe

# ---------- Windows gdb (no sanitizers on MinGW) ----------

windows-debug: BlockEngineDEBUG.exe

BlockEngineDEBUG.exe: $(SRC) external/glad/src/glad.c external/glfw-3.5.1/build-win/src/libglfw3.a $(FT_WIN_LIB) $(ASSIMP_WIN_LIB)
	$(WINCXX) $(DEBUGFLAGS) $(CXXFLAGS) $(SRC) external/glad/src/glad.c $(WINLIBS) -o $@

gdb-windows: BlockEngineDEBUG.exe
	winedbg --gdb ./BlockEngineDEBUG.exe

# ---------- Clean ----------

clean:
	rm -f BlockEngineGDB BlockEngineSAN BlockEngineDEBUG.exe $(OBJ) external/glad/src/glad.o
