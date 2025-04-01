# Practica 5.1

Compilacion
```bash
mkdir -p build
cd build
cmake ..
make
cd ..
```

Ejecucion
```bash
./build/VRPT-SWTS 
./build/VRPT-SWTS -h | --help
```

```
Usage:
  Single file processing: ./program <input_file> [-o <output_file>]
  Batch processing:       ./program --batch <directory> [-o <output_file>]
  Help:                   ./program --help

Options:
  -o | --output FILE   Specify output file for results
  -b | --batch             Process all files in directory
  -h | --help              Show this help message
```

Adicionalemnte se ha creado un script `generate_maps.sh` que extrae los datos de data/ y los pasa a una forma visual en formato jpg con el uso de gnuplot

> [!WARNING]
> Debes tener gnuplot instalado 

