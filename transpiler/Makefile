MAKEFLAGS += -j4

CXX=g++
CXXFLAGS=-std=c++17 -Wall -Wextra -pedantic -O3 # -Werror

CXXFLAGS += $(if $(PARSER_DEBUG),-DPARSER_DEBUG)
CXXFLAGS += $(if $(TOKENS_DEBUG),-DTOKENS_DEBUG)

LDLIBS=-lm
OBJDIR=obj
SRCDIR=src
DIRMODULES=$(SRCDIR)/modules
DIRINCLUDES=$(SRCDIR)/includes
INC=-I$(DIRINCLUDES)

MODULES=$(shell find $(DIRMODULES) -name '*.cpp')
HEADERS=$(shell find $(DIRINCLUDES) -name '*.hpp')
TPP=$(shell find $(DIRMODULES) -name '*.tpp')
MAIN=$(SRCDIR)/main.cpp

OBJECTS=$(patsubst %.cpp,$(OBJDIR)/%.o,$(notdir $(MAIN))) \
        $(patsubst $(DIRMODULES)/%.cpp, $(OBJDIR)/%.o, $(MODULES))

DEP=$(OBJECTS:.o=.d) # Dependency files

PROJECT=phpy_transpiler

.PHONY: all clean tests tests_php tests_python tree pack doc test prep

# Ensure obj directory exists before compilation

all: $(PROJECT)

# Link final binary
$(PROJECT): $(OBJECTS)
	$(shell mkdir -p $(OBJDIR))
	$(CXX) $(CXXFLAGS) $(INC) $^ -o $@ $(LDLIBS)

# Implicit rule for main
$(OBJDIR)/main.o: $(MAIN) $(HEADERS) $(TPP)
	$(CXX) $(CXXFLAGS) $(INC) -MMD -MP -c $< -o $@

# Implicit rule for modules
$(OBJDIR)/%.o: $(DIRMODULES)/%.cpp $(HEADERS) $(TPP)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INC) -MMD -MP -c $< -o $@

# Include generated dependency files
-include $(DEP)

tree:
	dot -Tpdf ast.dot -o ast.pdf


tests_php: all
	./tests/runtest.sh php

tests_python: all
	./tests/runtest.sh python

tests: all
	./tests/runtest.sh all

test: all
	./tests/runtest.sh $(LANG) $(NUM)


doc:
	$(shell mkdir -p doc)
	doxygen ./doc/Doxyfile


pack:
	zip -r $(P).zip $(PROJECT) Makefile ./doc/Doxyfile ./src ./tests ./grammars README.md ./examples -x "*/.DS_Store" "*/.gitignore"

clean:
	rm -rf $(OBJDIR) $(PROJECT) ast.pdf doc/html doc/latex
	make -C tests clean
