#!/bin/bash

# Directorio de entrada
INPUT_DIR=$1

# Verificar que se ha pasado un argumento
if [ -z "$INPUT_DIR" ]; then
    echo "Uso: $0 <directorio_de_entrada>"
    exit 1
fi

# Verificar que el directorio existe
if [ ! -d "$INPUT_DIR" ]; then
    echo "Error: El directorio $INPUT_DIR no existe."
    exit 1
fi

# Crear una lista de archivos asegurando que no haya problemas con espacios
mapfile -t FILES < <(find "$INPUT_DIR" -type f -name "*.txt")

# Verificar que haya archivos
if [ ${#FILES[@]} -eq 0 ]; then
    echo "Error: No hay archivos .txt en $INPUT_DIR"
    exit 1
fi

# Ejecutar Gnuplot con cada archivo individualmente
for file in "${FILES[@]}"; do
    gnuplot -c plot_map.gp "$file"
done

# Mover los archivos generados a un directorio de salida
OUTPUT_DIR="map/"
mkdir -p "$OUTPUT_DIR"
mv "$INPUT_DIR"*.png "$OUTPUT_DIR"
