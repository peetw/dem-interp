#!/bin/sh

# -----------------------------------------------------------------------------------------
# SHELL SCRIPT
# -----------------------------------------------------------------------------------------

# Put: gdb --args in front of ./bin/DEM_Interp to run debugger

make && time -f "\nreal\t%E\nuser\t%U\nsys\t%S\ncpu\t%P\nmem\t%M KB" \
./bin/DEM_Interp -i "/home/peet/Documents/Data/Wigborough/Data/WB_DTM.asc" -o "WB_DTM_Interp" \
-x 344890 -y 114320 -l 1100 -w 300 -a 35.0 -r 1 -n 10
