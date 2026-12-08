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

build/teste_verificador: testes/teste_verificador.cpp build/Grafo.o build/Verificador.o
	$(CXX) $(CXXFLAGS) -Isrc -o $@ $^

build/teste_reativo: testes/teste_reativo.cpp build/Reativo.o build/Randomizado.o build/Construtivo.o build/Grafo.o build/Verificador.o
	$(CXX) $(CXXFLAGS) -Isrc -o $@ $^

test: build/teste_verificador build/teste_reativo
	./build/teste_verificador
	./build/teste_reativo

clean:
	rm -rf build $(PROGRAMA)

.PHONY: clean test
