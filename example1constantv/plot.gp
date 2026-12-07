#!/usr/bin/env gnuplot
## 
set terminal postscript eps enhanced color 'Times-Roman,24'
set output 'plot.eps'
set encoding iso_8859_1
set format x '%.1f'
set xtics 0.5
set xrange [0:4]
set key left top
set grid
set xlabel '{/Times-Italic t}'
set ylabel '{/Times-Italic x}'
plot '< ./v10.constantv 10.0 25.0' using 2:3 t 'mrubybind: {/Times-Italic v}=10.0' with lp lw 3,\
     '< ./constantvcxx   9.0 25.0' using 2:3 t       'c++: {/Times-Italic v}= 9.0' with lp lw 3 dt(4,2)

set output
#Local variables:
#  compile-command: "./plot.gp"
#End:
