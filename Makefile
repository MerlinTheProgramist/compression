# ------------------------------------------------
# Generic Makefile
#
# Author: yanick.rochon@gmail.com
# Date  : 2011-08-10
#
# Changelog :
#   2010-11-05 - first version
#   2011-08-10 - added structure : sources, objects, binaries
#                thanks to http://stackoverflow.com/users/128940/beta
#   2017-04-24 - changed order of linker params
# ------------------------------------------------

# $< is first prerequisite
# $@ is the current target

# project name (generate executable with this name)
TARGET   = uwu

CC       = g++ 
# compiling flags here
CFLAGS   = -std=c++17 -Wall -Wextra -Wfloat-equal -Wundef -Wshadow=compatible-local -Wpointer-arith -Winit-self 

DEBUG_CFLAGS = -ggdb -fsanitize=address -fsanitize=undefined
RELEASE_CFLAGS = -O3
# -fsanitize=thread

LINKER   = g++ 
# linking flags here

# change these to proper directories where each file should be
SRCDIR   = src
OBJDIR   = obj
BINDIR   = target
DBGDIR   = debug

SOURCES  := $(filter-out $(SRCDIR)/test.cpp, $(wildcard $(SRCDIR)/*.cpp))
INCLUDES := $(wildcard $(SRCDIR)/*.h)
OBJECTS  := $(SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)
rm       = rm -f


.PHONY: debug
debug: CFLAGS += $(DEBUG_CFLAGS)
# debug: OBJECTS := $(SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/dbg_%.o)
debug: build


.PHONY: release
release: CFLAGS += $(RELEASE_CFLAGS)
release: build

.PHONY: build
build: $(BINDIR)/$(TARGET)

$(BINDIR)/$(TARGET): $(OBJECTS)
	@$(LINKER) $(OBJECTS) $(CFLAGS) -o$@
	@echo "Linking complete!"

$(OBJECTS): $(OBJDIR)/%.o : $(SRCDIR)/%.cpp
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "Compiled "$<" successfully!"

.PHONY: test
test: $(SRCDIR)/test.cpp

.PHONY: clean
clean:
	@$(rm) $(OBJECTS)
	@echo "Cleanup complete!"

.PHONY: remove
remove: clean
	@$(rm) $(BINDIR)/$(TARGET)
	@echo "Executable removed!"
