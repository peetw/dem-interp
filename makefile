# Main directories
BINDIR = bin
DOCDIR = doc
OBJDIR = obj
OUTDIR = out
SRCDIR = src

# Directories to create if not already existant
MKDIR := $(OBJDIR) $(BINDIR) $(OUTDIR)

# Binary file
BIN := $(BINDIR)/DEM_Interp

# CPP object files
CPP_SRC := $(wildcard $(SRCDIR)/*.cpp)
CPP_OBJ := $(patsubst %.cpp, %.o, $(subst $(SRCDIR), $(OBJDIR), $(CPP_SRC)))

# Dependency file
DEP = .depend

# Doxygen config file
DOXY_SRC = .doxyfile

# Compiler options
CXXFLAGS = -c -std=c++11 -O3 -flto -D_USE_MATH_DEFINES -Wall

# Libraries
LDFLAGS = -flto -O3
LDLIBS = -lshp -lalglib


# DEFAULT TARGET
all: $(MKDIR) $(BIN)

# DEBUG TARGET
debug: CXXFLAGS = -c -std=c++11 -g -Og -D_USE_MATH_DEFINES -Wall -DEBUG
debug: LDFLAGS =
debug: $(MKDIR) $(BIN)

# DOXYGEN TARGET
doc: $(CPP_SRC) $(DOXY_SRC)
	mkdir -p $(DOCDIR)
	doxygen $(DOXY_SRC)


# CREATE DIRS
$(MKDIR):
	mkdir -p $@

# CREATE BINARY
$(BIN): $(CPP_OBJ)
	@$(RM) $(BIN)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@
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
	$(RM) $(CPP_OBJ)
	$(RM) $(BIN)
	$(RM) $(DEP)
