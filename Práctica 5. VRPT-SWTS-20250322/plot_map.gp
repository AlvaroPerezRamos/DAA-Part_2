# Configuración de terminal e iteración sobre archivos
set terminal pngcairo size 800,600 enhanced font 'Verdana,10'

# Bucle para procesar múltiples archivos de entrada
do for [i=1:ARGC] {
    # Obtener nombre del archivo de entrada
    input_file = ARGV[i]
    
    # Generar el nombre del archivo de salida (reemplaza extensión .txt con .png)
    output_file = input_file . ".png"
    set output output_file

    print "Procesando archivo: ".input_file." -> ".output_file

    set title "Mapa de Zonas de Recolección y Puntos Clave"
    set xlabel "Coordenada X"
    set ylabel "Coordenada Y"
    set grid
    set key outside

    # Definir estilos para los puntos
    set style line 1 lc rgb 'red' pt 12 ps 3  # Depot
    set style line 2 lc rgb 'blue' pt 7 ps 1.5 # IF
    set style line 3 lc rgb 'yellow' pt 15 ps 3 # Dumpsite
    set style line 4 lc rgb 'purple' pt 20 ps 1.5 # Zones

    # Configurar el rango de los ejes
    set xrange [0:20]  # Ajusta según tus datos
    set yrange [0:60]  # Ajusta según tus datos

    # Corregir formato de los IF para que se puedan leer dando eqeu son UF IF0 IF1 ... IFn n = 0,1,2,...,INF


    # Dibujar el mapa con el estilo correspondiente
    plot input_file using (strcol(3) eq "Depot" ? $1 : NaN):(strcol(3) eq "Depot" ? $2 : NaN) with points ls 1 title "Depot", \
         '' using (strcol(3) eq "IF" ? $1 : NaN):(strcol(3) eq "IF" ? $2 : NaN) with points ls 2 title "IF", \
         '' using (strcol(3) eq "IF" ? $1 : NaN):(strcol(3) eq "IF" ? $2 : NaN):4 with labels offset 0.5,0.5 notitle, \
         '' using (strcol(3) eq "Dumpsite" ? $1 : NaN):(strcol(3) eq "Dumpsite" ? $2 : NaN) with points ls 3 title "Dumpsite", \
         '' using (strstrt(strcol(3), "Zone") ? $1 : NaN):(strstrt(strcol(3), "Zone") ? $2 : NaN) with points ls 4 title "Zones", \
         '' using (strstrt(strcol(3), "Zone") ? $1 : NaN):(strstrt(strcol(3), "Zone") ? $2 : NaN):4 with labels offset 0.5,0.5 notitle
}
