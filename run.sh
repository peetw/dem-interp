#!/bin/sh

# -----------------------------------------------------------------------------------------
# Wrapper for DEM_Interp
# -----------------------------------------------------------------------------------------

# Program args
IN="/home/peet/workspace/DEM_Interp/inp/WB_DTM.asc"
XS="/home/peet/workspace/DEM_Interp/inp/WB_XS.csv"
OUT="WB_DTM_Interp"
XLL=344938
YLL=114353
ANGLE=35.0
LENGTH=1005
WIDTH=275

# Timing results format
TIME_FMT="\nreal\t%E\nuser\t%U\nsys\t%S\ncpu\t%P\nmem\t%M KB"

if [ "$1" = "debug" ]; then
	# Debugging version
	GDB="gdb -ex run -ex quit --args"
	make clean && make debug && \
	time -f "$TIME_FMT" \
	$GDB ./bin/DEM_Interp -i "$IN" -s "$XS" -o "$OUT" -x $XLL -y $YLL -a $ANGLE -l $LENGTH -w $WIDTH
else
	# Release version
	make && \
	time -f "$TIME_FMT" \
	./bin/DEM_Interp -i "$IN" -s "$XS" -o "$OUT" -x $XLL -y $YLL -a $ANGLE -l $LENGTH -w $WIDTH
fi
