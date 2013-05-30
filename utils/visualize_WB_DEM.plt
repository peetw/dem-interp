######################################################################################################################################
# SETTINGS
######################################################################################################################################

# Set terminal
set terminal pngcairo truecolor enhanced size 1000,1000

# Set filenames and variables
DIR = "/home/peet/workspace/DEM_Interp/out/"
DATA_ORIG = "/home/peet/Documents/Data/Wigborough/Data/WB_DTM.csv"
DATA_NEW = DIR."WB_DTM_Interp.csv"
DATA_XS = DIR."WB_XS.csv"
DATA_X = DIR."WB_DTM_Interp_X.dat"
DATA_Y = DIR."WB_DTM_Interp_Y.dat"

# CSV input
set datafile separator ","
set datafile missing "-9999"

# Graph settings
set xrange [344:346]
set yrange [114:116]
set zrange [0:*]
set cbrange [15:40]

set mxtics
set mytics

set xlabel "OS Eastings, km"
set ylabel "OS Northings, km"
set cblabel "OS Elevation, m"

set format x "%3.1f"
set format y "%3.1f"

set view map
set ticslevel 0
set palette gray
set pointsize 0.01

######################################################################################################################################
# PLOT ORIGINAL DTM
######################################################################################################################################

set output DIR."WB_DTM.png"
splot DATA_ORIG u ($1/1000.):($2/1000.):3 w points palette notitle


#######################################################################################################################################
## PLOT INTERP DATA
#######################################################################################################################################

set output DIR."WB_DTM_Interp.png"
splot DATA_NEW u ($1/1000.):($2/1000.):3 w points palette notitle


#######################################################################################################################################
## PLOT XS DATA
#######################################################################################################################################

set output DIR."WB_XS.png"
splot DATA_XS u ($1/1000.):($2/1000.):3 w points palette notitle


#######################################################################################################################################
## PLOT DIVAST DATA
#######################################################################################################################################

#set output DIR."WB_DTM_Interp_X.png"
#splot DATA_X u ($1/1000.):($2/1000.):3 w points palette notitle

#set output DIR."WB_DTM_Interp_Y.png"
#splot DATA_Y u ($1/1000.):($2/1000.):3 w points palette notitle
