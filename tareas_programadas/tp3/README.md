# Grafo: ALgoritmos A*, Dijkstra y Floyd-Warshall.

**Estudiante**: José Julián Rodríguez Méndez

**Carné**: C5J003

## Introducción

Este proyecto se basa en crear la estructura desde cero de un grafo y ejecutar sobre esta, los algoritmos A*, Dijkstra y Floyd-Warshall mostrando las rutas mediante una interfaz y las estadisticas en la linea de comando.

La simulacion inicia cargando los datos a utilizar, luego cada calle recibe una perturbacion, se escoge al 10% de las aristas escogidas al azar y se baja su velocidad real segun la perturbacion en la que se encuentre. 

Se elige al 10% de los usuarios al azar y tambien son perturbados, se cambia su prioridad.

Luego se calcula la ruta mas rapida de cada solicitud, respetando el orden de prioridad de cada usuario.

## Estructura de proyecto

Para este proyecto, se utilizo la siguiente estructura:   

### Carpetas:

- assets/: guarda la fuente tipográfica para la interfaz gráfica.

- data/: guarda la información sobre los vértices, usuarios y solicitudes de cada ciudad.

- doc/: guarda toda la documentación incluyendo el reporte escrito.

- graphics/: guarda el script de python `main.py` que genera los gráficos y en figures/ estan los gráficos generados con las estadísticas y tiempos de la ejecución del programa.

- resultados/: guarda los resultados de cada ciclo en archivos .csv que genera el programa y contiene imágenes que muestran la ejecución del programa.

- source/: contiene todos los archivos del código fuente del programa, con la siguiente estructuración:   
source   
├── Algorithm.cpp   
├── Algorithm.hpp   
├── AStar.cpp   
├── AStar.hpp   
├── Controller.cpp   
├── Controller.hpp   
├── Dijkstra.cpp   
├── Dijkstra.hpp   
├── Edge.hpp   
├── FloydWarshall.cpp   
├── FloydWarshall.hpp   
├── Graph.cpp   
├── Graph.hpp   
├── main.cpp   
├── MapView.cpp   
├── MapView.hpp   
├── MinHeap.cpp   
├── MinHeap.hpp   
├── Parser.cpp   
├── Parser.hpp  
├── Request.hpp  
├── Simulation.cpp  
├── Simulation.hpp  
├── User.hpp  
├── Utils.hpp  
└── Vertice.hpp  


## Resultados esperados

Se ejecutaron cinco ciclos sobre el mapa de San José con las 82 719 solicitudes de los 400 usuarios. Los tres algoritmos encontraron rutas con exactamente los mismos valores en todos los ciclos (TEV mínimo, máximo y promedio, TTV, distancia y cantidad de tramos), así que lo que los diferencia es el tiempo de ejecución. Dijkstra fue el más rápido, con 17,52 s en promedio por ciclo, porque pudo reutilizar la búsqueda cuando varias solicitudes salían del mismo origen. A* tardó 25,01 s, cerca de 1,4 veces más que Dijkstra, porque tuvo menos reutilizaciones. Floyd-Warshall tardó 123,46 s: respondió cada solicitud en solo 5,28 microsegundos, pero calcular la matriz de distancias tomó más del 99 % de su tiempo y debe repetirse en cada ciclo porque las velocidades cambian. El TEV promedio (entre 488,69 y 500,61 s) fue siempre mayor que el TTV promedio (entre 468,59 y 480,07 s), porque las aristas perturbadas obligan a las rutas a pasar por tramos más lentos o a dar vueltas.


### Requisitos

- `g++` con soporte para C++17.
- SFML 2.6 (Biblioteca para interfaces gráficas). El programa no funciona con SFML 3.

### Instalación de SFML

**Ubuntu / Debian**

```
sudo apt install g++ libsfml-dev
```

Para revisar la versión instalada (debe ser 2.6):

```
grep "SFML_VERSION_M" /usr/include/SFML/Config.hpp
```

Si el gestor de paquetes no ofrece SFML 2.6, se puede compilar desde el código fuente. Primero se instalan `git`, `cmake` y las dependencias de SFML:

```
sudo apt install git cmake libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev libgl1-mesa-dev libfreetype-dev libflac-dev libvorbis-dev libopenal-dev
```

Luego se compila e instala SFML (queda en `/usr/local`):

```
git clone --branch 2.6.2 https://github.com/SFML/SFML.git
cd SFML
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON
cmake --build build -j
sudo cmake --install build
sudo ldconfig
```

**Windows**

1. Instalar el compilador MinGW-w64 de WinLibs, GCC 13.1.0 (MSVCRT, 64 bits), y agregar su carpeta `bin` a la variable de entorno `PATH`.
2. Descargar de [sfml-dev.org](https://www.sfml-dev.org/download/sfml/2.6.2/) la versión **GCC 13.1.0 MinGW (SEH) - 64-bit** de SFML 2.6.2 y descomprimirla, por ejemplo, en `C:\SFML-2.6.2`. La versión de SFML debe corresponder exactamente al compilador instalado.
3. Copiar los archivos `.dll` de `C:\SFML-2.6.2\bin` a la carpeta `tareas_programadas\tp3`, para que el programa los encuentre al ejecutarse.

### Compilación

Desde la carpeta `tareas_programadas/tp3`.

Ubuntu / Debian:

```
g++ -std=c++17 source/*.cpp -o tp3 -lsfml-graphics -lsfml-window -lsfml-system
```

Windows:

```
g++ -std=c++17 source/*.cpp -o tp3.exe -I C:\SFML-2.6.2\include -L C:\SFML-2.6.2\lib -lsfml-graphics -lsfml-window -lsfml-system
```

### Ejecución

El programa debe ejecutarse desde `tareas_programadas/tp3`, porque lee los datos de `data/`, la fuente de `assets/` y guarda los resultados en `resultados/`.

Ubuntu / Debian:

```
./tp3 [--consola] [ciudad]
```

Windows:

```
.\tp3.exe [--consola] [ciudad]
```

- `ciudad`: `Sj` (San José, por defecto), `Al` (Alajuela), `Gr` (Grecia), `He` (Heredia) o `Pz` (Pérez Zeledón).
- `--consola`: usa el menú de texto en lugar de la ventana con el mapa.

Ejemplos:

```
./tp3
./tp3 Gr
./tp3 --consola Sj
```

### Interacción

**Modo gráfico (por defecto):**

- **Nuevo ciclo:** perturba las calles y los usuarios y calcula todas las rutas con los tres algoritmos. Mientras calcula, el panel muestra "Calculando...". En San José tarda unos minutos.
- **Dijkstra / A\* / Floyd-Warshall:** cambia el algoritmo cuyos resultados se ven en el mapa.
- **Salir:** cierra la aplicación.
- **Rueda del mouse:** acerca o aleja el mapa.
- **Clic izquierdo y arrastrar:** desplaza el mapa.

**Modo consola (`--consola`):**

1. Iniciar un ciclo de simulación.
2. Ver los resultados del último ciclo: de cada algoritmo o de los tres juntos.
3. Salir.

En ambos modos, al terminar cada ciclo se imprime la tabla de estadísticas en la terminal y se guarda en `resultados/<ciudad>_ciclo<N>.csv`.