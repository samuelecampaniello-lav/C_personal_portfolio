#*******************************************************************************
#
# File 2_5_SusceptFit.gnu
#
# Once called from GNUPLOT, fits all the data (prepared in .txt files) of 
# chi/chi_0 to parabolas, prints the results together
# TO RUN: load '2_5_SusceptFit.gnu'
# Author: Samuele Campaniello
#
#********************************************************************************

# set the terminal and output
set terminal png enhanced truecolor
set output 'SusceptAll.png'

# define the fit functions
f(x)= a1*x**2 + b1*x + c1
g(x)= a2*x**2 + b2*x + c2
h(x)= a3*x**2 + b3*x + c3
i(x)= a4*x**2 + b4*x + c4

# fit the functions to the data
fit f(x) 'Suscept_025.txt' using 1:2:3 yerrors via a1,b1,c1
fit g(x) 'Suscept_05.txt'  using 1:2:3 yerrors via a2,b2,c2
fit h(x) 'Suscept_075.txt' using 1:2:3 yerrors via a3,b3,c3
fit i(x) 'Suscept_125.txt' using 1:2:3 yerrors via a4,b4,c4

# define aesthetic of the fit
set grid x y
set xlabel 'a^2/ t_0'
set ylabel 'chi(t) / chi (t_0)'
set xrange [0:0.4]
unset key

# plot the points and the functions
plot 'Suscept_025.txt' using 1:2:3 with yerrorbars lt rgb 'blue' pointtype 7,  \
     'Suscept_05.txt'  using 1:2:3 with yerrorbars lt rgb 'red'pointtype 7,   \
     'Suscept_075.txt' using 1:2:3 with yerrorbars lt rgb 'green'pointtype 7, \
     'Suscept_125.txt' using 1:2:3 with yerrorbars lt rgb 'purple'pointtype 7,\
     f(x) lt rgb 'blue',  \
     g(x) lt rgb 'red',   \
     h(x) lt rgb 'green', \
     i(x) lt rgb 'purple'




