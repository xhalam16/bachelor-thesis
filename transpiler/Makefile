CXX=g++
CXXFLAGS=-std=c++17 -Wall -Wextra  -pedantic # -Werror
LDLIBS=-lm
OBJDIR=obj
SRCDIR=src
DIRMODULES=$(SRCDIR)/modules
DIRINCLUDES=$(SRCDIR)/includes
INC=-I$(SRCDIR)/includes

MODULES=$(wildcard $(DIRMODULES)/*/*.cpp)
INCLUDES=$(wildcard $(DIRINCLUDES)/*/*.hpp)
MAIN=$(SRCDIR)/main.cpp


OBJECTS=$(patsubst %.cpp,$(OBJDIR)/%.o,$(notdir $(MAIN))) $(patsubst %.cpp,$(OBJDIR)/%.o,$(notdir $(MODULES)))

PROJECT=php2python




.PHONY: all clean

$(shell mkdir -p $(OBJDIR))

all: $(PROJECT)


$(PROJECT): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(INC) $^ -o $@ $(LDLIBS)


# implicit rule for main
$(OBJDIR)/main.o: $(MAIN)
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

# implicit rule for modules
$(OBJDIR)/%.o: $(DIRMODULES)/*/%.cpp $(DIRINCLUDES)/*/%.hpp
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@ 



clean:
	rm -f *.o $(PROJECT) $(OBJDIR)/*.o
