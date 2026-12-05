CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
FONTES   = $(wildcard src/*.cpp)
OBJETOS  = $(FONTES:src/%.cpp=build/%.o)
PROGRAMA = mlst

$(PROGRAMA): $(OBJETOS)
	$(CXX) $(CXXFLAGS) -o $@ $^

build/%.o: src/%.cpp $(wildcard src/*.h) | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build:
	mkdir -p build

clean:
	rm -rf build $(PROGRAMA)

.PHONY: clean
