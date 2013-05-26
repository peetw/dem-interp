# Main directories
SRCDIR = src
OBJDIR = obj
BINDIR = bin
OUTDIR = out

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
LIBPATHS = -L/usr/local/lib
LIBS = -lshp -lalglib


# DEFAULT TARGET
all: $(MKDIR) $(BIN)

# DEBUG TARGET
debug: CXXFLAGS += -g -DEBUG
debug: $(MKDIR) $(BIN)

# CREATE DIRS
$(MKDIR):
	mkdir -p $@

# CREATE BINARY
$(BIN): $(CPP_OBJ)
	@$(RM) $(BIN)
	$(CXX) $^ $(LIBPATHS) $(LIBS) -o $@
	@echo "\n**** Compiled on: "`date`" ****"

# DETERMINE DEPENDICES
$(DEP): $(CPP_SRC)
	@$(RM) $(DEP)
	@$(CXX) -xc++ $(CXXFLAGS) -MM $^ >> $(DEP)
	@sed -i 's|.*:|$(OBJDIR)/&|' $(DEP)

-include $(DEP)

# COMPILE C++
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) $< -o $@


# CLEAN PROJECT
clean:
	$(RM) $(OBJDIR)/*
	$(RM) $(BINDIR)/*
	$(RM) $(DEP)
