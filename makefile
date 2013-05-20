# Main directories
TOP = $(CURDIR)
SRCDIR = $(TOP)/src
OBJDIR = $(TOP)/obj
BINDIR = $(TOP)/bin

# Directories to create if not already existant
MKDIR = $(OBJDIR) $(BINDIR)

# Binary file
BIN = $(BINDIR)/DEM_Interp

# CPP object files
CPP_SRC = $(wildcard $(SRCDIR)/*.cpp)
CPP_OBJ = $(patsubst %.cpp,%.o,$(subst $(SRCDIR),$(OBJDIR),$(CPP_SRC)))

# Dependency file
DEP = .depend

# Compiler options
CXXFLAGS = -c -O3

# Libraries
CXXLIBPATHS =
CXXLIBS =


# DEFAULT TARGET
all: $(MKDIR) $(BIN)

# CREATE DIRS
$(MKDIR):
	mkdir -p $@

# CREATE BINARY
$(BIN): $(CPP_OBJ)
	@$(RM) $(BIN)
	$(CXX) $(CXXLIBPATHS) $(CXXLIBS) $(OBJDIR)/*.o -o $@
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
	$(RM) .depend
