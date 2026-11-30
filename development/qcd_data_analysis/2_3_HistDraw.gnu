#*******************************************************************************
#
# File 2_3_HistDraw.gnu
#
# Once called from GNUPLOT, draws the 4 histograms given by 2_2_HistData.c 
# Remember to modify manually the run identifier
# TO RUN: load '2_3_HistDraw.gnu'
# Author: Samuele Campaniello
#
#********************************************************************************

# set the terminal to png
set terminal png enhanced truecolor

# define the bin width and binning function
bin_width = 0.1
Bin(x) = bin_width * floor( x/bin_width ) + bin_width/2.0

# define aesthetic of the histogram
set style fill solid 0.5 border -1
set boxwidth bin_width
set grid x y
set xlabel 'Q'
set xrange [-5:5]
unset key

# first output
set output 'hist1.png'
set title 't = 0'
plot "hist1_20.txt" using (Bin($1)):(1.0) smooth frequency with boxes

# second output
set output 'hist2.png'
set title 't = 0.25 t_0'
plot "hist2_20.txt" using (Bin($1)):(1.0) smooth frequency with boxes

# third output
set output 'hist3.png'
set title 't = 0.5 t_0'
plot "hist3_20.txt" using (Bin($1)):(1.0) smooth frequency with boxes

# fourth output
set output 'hist4.png'
set title 't = t_0'
plot "hist4_20.txt" using (Bin($1)):(1.0) smooth frequency with boxes


