# Main directories
TOP = $(CURDIR)
SRCDIR = $(TOP)/src
OBJDIR = $(TOP)/obj
BINDIR = $(TOP)/bin
OUTDIR = $(TOP)/out

# Directories to create if not already existant
MKDIR = $(OBJDIR) $(BINDIR) $(OUTDIR)

# Binary file
BIN = $(BINDIR)/DEM_Interp

# CPP object files
CPP_SRC = $(wildcard $(SRCDIR)/*.cpp)
CPP_OBJ = $(patsubst %.cpp,%.o,$(subst $(SRCDIR),$(OBJDIR),$(CPP_SRC)))

# Dependency file
DEP = .depend

# Compiler options
CXXFLAGS = -c -std=c++11 -O3 -D_USE_MATH_DEFINES -Wall

# Libraries
CXXLIBPATHS = -L/usr/local/lib
CXXLIBS = -lshp -lalglib


# DEFAULT TARGET
all: $(MKDIR) $(BIN)

# CREATE DIRS
$(MKDIR):
	mkdir -p $@

# CREATE BINARY
$(BIN): $(CPP_OBJ)
	@$(RM) $(BIN)
	$(CXX) $(OBJDIR)/*.o $(CXXLIBPATHS) $(CXXLIBS) -o $@
	@echo "\n**** Compiled on: "`date`" ****"

# DETERMINE DEPENDICES
$(DEP): $(CPP_SRC)
	@$(RM) $(DEP)
	@$(CXX) -xc++ $(CXXFLAGS) -MM $^ >> $(DEP)
	@sed -i 's|.*:|$(OBJDIR)/&|' $(DEP)

-include $(DEP)

# COMPILE - C++
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) $< -o $@


# CLEAN PROJECT
clean:
	$(RM) $(OBJDIR)/*
	$(RM) $(BINDIR)/*
	$(RM) $(DEP)
