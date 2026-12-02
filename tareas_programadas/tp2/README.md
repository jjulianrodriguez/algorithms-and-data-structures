# Estructuras de datos, implementaciones y operaciones.

**Estudiante**: José Julián Rodríguez Méndez

**Carné**: C5J003

## Introducción

Este proyecto se basa en crear diferentes estructuras de datos   
(Listas simplemente y doblemente enlazadas, árboles de búsqueda binarios y rojinegros,   
y las tablas de dispersión por encadenamiento y por direccionamiento abierto) y luego   
implementar sus operaciones más basicas.   
En común, todas las estructuras permiten **insertar**, **buscar**   
y **remover** elementos.

A la hora de evaluar el rendimiento para cada operación, se creó un **main.cpp**   
junto con un **Controller.hpp** y **Statistics.hpp** para crear un sistema autónomo   
de pruebas que genera llaves pseudoaleatorias para evaluar los tiempos de duración   
de las operaciones de **insertar**, **buscar** y **remover**.

El sistema inserta 1 000 000 llaves, busca 100 000 llaves y realiza 100 000    
intentos de eliminación de llaves
Esto lo hace de forma aleatoria y de forma ordenada   
ascendentemente por tres rondas para la operación de inserción.

## Resultados esperados
Los resultados mostraron que el orden de inserción influyó considerablemente en los   
tiempos del árbol de búsqueda binaria, mientras que el árbol rojinegro mantuvo tiempos   
similares en ambos escenarios. La tabla de dispersión por encadenamiento obtuvo los menores   
tiempos de búsqueda y eliminación, seguida por el árbol rojinegro. Por otro lado, las   
listas simplemente y doblemente enlazadas registraron los mayores tiempos. Además,   
se observó que las colisiones aumentaron conforme se incrementó el factor de carga   
de las tablas de dispersión, especialmente en la tabla por direccionamiento abierto.

## Cosas a tomar en cuenta

1. Las pruebas se realizaron en un equipo con procesador Intel Core
   i5-12450HX y 16 GB de RAM. La ejecución del programa puede tardar
   varias horas.

2. Se realizaron cinco tandas de pruebas. Se esperaron
   aproximadamente cuatro horas antes de iniciar la siguiente tanda.
   En total, se realizaron 15 ejecuciones completas. Cada ejecución
   incluía las tres rondas internas del programa.

3. Para la inserción en la lista doblemente enlazada se realizó una
   medición adicional de cuatro rondas. En las primeras tres, la
   relación entre el tiempo mayor y el menor fue aproximadamente
   1,773 para la inserción pseudoaleatoria, superando el límite de
   1,5. Se descartó la primera ronda y se utilizaron las rondas
   2, 3 y 4 para ambos órdenes de inserción.

4. Las salidas guardadas se encuentran en `test/outputs/`.
   Para el análisis final de tiempos se utilizaron 102 mediciones
   de `output03.txt` y seis de `dll_insert_output.txt`. Estas últimas
   corresponden a las inserciones de la lista doblemente enlazada.
   Todas las series seleccionadas cumplen que el tiempo mayor
   no supera 1,5 veces el menor.

5. Se tuvo que cambiar el formato de los graficos de `.png` a   
   `.pdf`. Este cambio fue debido al compilador de latex, daba
   error de compilación por tiempo excedido.

6. Algunas estructuras de datos como la lista simplemente enlazada   
   y las tablas de dispersión de encadenamiento y direccionamiento abierto   
   no cuentan por si solas con un mecanismo para evitar duplicados   
   en la inserción de llaves. Al agregar algún mecanismo se modificaba dicha
   operación y podria dar tiempos o resultados fuera de los esperados.
   La opción fue desde el **Controller.hpp** evitar duplicados manualmente   
   para cada estructura a la hora de insertar las llaves.

## Utilización del programa
1. g++ test/*.cpp -o main
2. ./main
