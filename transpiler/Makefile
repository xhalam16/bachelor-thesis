CXX=g++
CXXFLAGS=-std=c++17 -Wall -Wextra  -pedantic # -Werror

CXXFLAGS += $(if $(PARSER_DEBUG),-DPARSER_DEBUG)
CXXFLAGS += $(if $(TOKENS_DEBUG),-DTOKENS_DEBUG)

LDLIBS=-lm
OBJDIR=obj
SRCDIR=src
DIRMODULES=$(SRCDIR)/modules
DIRINCLUDES=$(SRCDIR)/includes
INC=-I$(SRCDIR)/includes

MODULES=$(shell find $(DIRMODULES) -name '*.cpp')
INCLUDES=$(shell find $(DIRINCLUDES) -name '*.hpp')
TPP=$(shell find $(DIRMODULES) -name '*.tpp')
MAIN=$(SRCDIR)/main.cpp

OBJECTS=$(patsubst %.cpp,$(OBJDIR)/%.o,$(notdir $(MAIN))) $(patsubst src/modules/%.cpp, obj/%.o, $(MODULES))


PROJECT=php2python

.PHONY: all clean

$(shell mkdir -p $(OBJDIR))

all: $(PROJECT)


$(PROJECT): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(INC) $^ -o $@ $(LDLIBS)


# implicit rule for main
$(OBJDIR)/main.o: $(MAIN)
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

# implicit rule for modules
$(OBJDIR)/%.o: $(DIRMODULES)/%.cpp $(DIRINCLUDES)/%.hpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

clean:
	rm -rf *.o $(PROJECT) $(OBJDIR)/*
