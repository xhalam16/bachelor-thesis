CXX=g++
CXXFLAGS=-std=c++17
SRC=../../src
INCLUDES=-I$(SRC)/includes
OBJ=../../obj


all: test_preprocessor

test_preprocessor: $(OBJ)/preprocessor.o
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o test_preprocessor test_preprocessor.cpp $(OBJ)/preprocessor.o
