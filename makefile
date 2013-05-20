# Main directories
TOP = $(CURDIR)
SRCDIR = $(TOP)/src
OBJDIR = $(TOP)/obj
BINDIR = $(TOP)/bin

# Directories to create if not already existant
MKDIR = $(OBJDIR) $(BINDIR)

# Binary file
BIN = $(BINDIR)/DEM_Interp

# Object files
ELEV_OBJ := $(OBJDIR)/minMaxElev.o
INTERP_OBJ := $(OBJDIR)/interpMissing.o
RIVER_OBJ := $(OBJDIR)/river*.o
OUTPUT_OBJ := $(OBJDIR)/output*.o
TREE_OBJ := $(OBJDIR)/addTrees.o
MAIN_OBJ := $(OBJDIR)/DEM_Interp.o

# Header files
HEADER := $(SRCDIR)/header.h

# LINK
all: $(MKDIR) $(ELEV_OBJ) $(INTERP_OBJ) $(RIVER_OBJ) $(OUTPUT_OBJ) $(TREE_OBJ) $(MAIN_OBJ)
	@rm -f $(BIN)
	g++ $(OBJDIR)/*.o -o $(BIN)
	@echo "\n**** Compiled on: "`date`" ****"

# CREATE DIRS
$(MKDIR):
	mkdir -p $@

# COMPILE
$(ELEV_OBJ): $(SRCDIR)/minMaxElev.cpp $(HEADER)
	g++ -c -O3 $(SRCDIR)/minMaxElev.cpp -o $(OBJDIR)/minMaxElev.o
	
$(INTERP_OBJ): $(SRCDIR)/interpMissing.cpp $(HEADER)
	g++ -c -O3 $(SRCDIR)/interpMissing.cpp -o $(OBJDIR)/interpMissing.o
	
$(RIVER_OBJ): $(SRCDIR)/river*.cpp $(HEADER)
	g++ -c -O3 $(SRCDIR)/river*.cpp; \
	mv *.o $(OBJDIR)
	
$(OUTPUT_OBJ): $(SRCDIR)/output*.cpp $(HEADER)
	g++ -c -O3 $(SRCDIR)/output*.cpp; \
	mv *.o $(OBJDIR)
	
$(TREE_OBJ): $(SRCDIR)/addTrees.cpp $(HEADER)
	g++ -c -O3 $(SRCDIR)/addTrees.cpp -o $(OBJDIR)/addTrees.o
	
$(MAIN_OBJ): $(SRCDIR)/DEM_Interp.cpp $(HEADER)
	g++ -c -O3 $(SRCDIR)/DEM_Interp.cpp -o $(OBJDIR)/DEM_Interp.o
	
clean:
	rm -f $(OBJDIR)/*
	rm -f $(BINDIR)/*