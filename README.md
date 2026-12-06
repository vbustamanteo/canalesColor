# Informe de Práctica: Separación de Canales de Color con OpenCV (C++)

- **Universidad:** Universidad Nacional Mayor de San Marcos
- **Programa:** Doctorado en Ingeniería de Sistemas
- **Curso:** Tópicos Avanzados en Computación
- **Estudiante:** Víctor Hugo Bustamante Olivera

---

## Introducción

Siguiendo lo que trabajamos en clase con OpenCV —primero leyendo y guardando imágenes con `cv::imread` y `cv::imwrite`, y luego separando canales en vivo con `cv::split`—, en esta práctica apliqué el mismo principio sobre las dos imágenes propuestas: **`Formas.bmp`** y **`Formas_2.bmp`**.

La idea fue dividir cada imagen en sus tres canales de color (**Rojo, Verde y Azul**) y observar con calma qué aparece en cada uno, entendiendo bien por qué ciertas zonas se ven blancas (claras) y otras se ven negras (oscuras). A continuación presento primero los hallazgos obtenidos y, al final, los detalles técnicos de la implementación en C++ para poder compilar y reproducir los resultados.

---

## 1. Hallazgos: ¿qué se ve en cada canal y qué significan las áreas claras y oscuras?

Antes de mirar cada imagen por separado, conviene tener presente dos detalles clave de cómo trabaja OpenCV:

1. **Orden BGR:** aunque solemos hablar de RGB (Rojo, Verde, Azul), OpenCV lee los tres canales en el orden inverso: **Azul (`0`), Verde (`1`) y Rojo (`2`)**.
2. **Cada canal se ve en escala de grises (`0` a `255`):** al separar un canal, ya no vemos "color", sino **cuánta intensidad de ese canal** tiene cada píxel:
   - **Áreas claras / blancas (`255`):** nos dicen que ese canal está **encendido al máximo** en esa zona. Por eso el fondo blanco —que en el modelo aditivo es la suma máxima de los tres canales `(255, 255, 255)`— aparece siempre blanco en los tres resultados. Cuando una figura también tiene `255` en ese canal, literalmente se mimetiza con el fondo y "desaparece" a la vista.
   - **Áreas oscuras / negras (`0`):** nos indican que ese canal está **apagado** (no aporta nada en esa región). Mientras menos contribución tenga un color en ese canal, más oscuro se verá; cuando el aporte es cero, la figura aparece completamente negra y resalta con total claridad sobre el fondo blanco.

Esto replica exactamente lo que vimos en clase con los plumones frente a la cámara, pero aquí se aprecia todavía más limpio porque las imágenes de prueba tienen colores puros (`0` y `255`) sin ruido ni variaciones de iluminación.

---

### 1.1. Hallazgos en `Formas.bmp` (colores primarios RGB)

La imagen `Formas.bmp` (`1920 × 1080`) tiene un fondo blanco y tres figuras pintadas con los colores primarios puros del modelo RGB: un **círculo rojo**, un **triángulo verde** y un **rectángulo azul**.

| Elemento | Color original | RGB `(R, G, B)` | Canal Rojo (`R`) | Canal Verde (`G`) | Canal Azul (`B`) |
| :--- | :--- | :---: | :---: | :---: | :---: |
| Fondo | Blanco | `(255, 255, 255)` | Blanco (`255`) | Blanco (`255`) | Blanco (`255`) |
| Círculo (izquierda) | Rojo puro | `(255, 0, 0)` | **Blanco (`255`)** | Negro (`0`) | Negro (`0`) |
| Triángulo (abajo) | Verde puro | `(0, 255, 0)` | Negro (`0`) | **Blanco (`255`)** | Negro (`0`) |
| Rectángulo (derecha) | Azul puro | `(0, 0, 255)` | Negro (`0`) | Negro (`0`) | **Blanco (`255`)** |

| Canal Rojo (`R`) — media: `214.83` | Canal Verde (`G`) — media: `204.73` | Canal Azul (`B`) — media: `221.34` |
| :---: | :---: | :---: |
| ![Formas - Canal Rojo](resultados/Formas_canal_rojo.png) | ![Formas - Canal Verde](resultados/Formas_canal_verde.png) | ![Formas - Canal Azul](resultados/Formas_canal_azul.png) |

Lo que salta a la vista al dividir esta imagen es muy revelador: **en cada canal desaparece la figura de su propio color y quedan en negro las otras dos**.

- **En el Canal Rojo (`Formas_canal_rojo.png`):**
  - Solo distinguimos el **rectángulo** y el **triángulo**, ambos completamente negros.
  - **Áreas claras:** el fondo blanco y el **círculo rojo**. Como el círculo es rojo puro `(255, 0, 0)`, en este canal vale `255`, exactamente igual que el fondo, así que se funde con él.
  - **Áreas oscuras:** el rectángulo azul y el triángulo verde, porque ninguno de los dos tiene una pizca de rojo (`R = 0`).

- **En el Canal Verde (`Formas_canal_verde.png`):**
  - Ahora los que se ven en negro son el **círculo** y el **rectángulo**, mientras que el triángulo se pierde en el fondo.
  - **Áreas claras:** el fondo blanco y el **triángulo verde** (`G = 255`).
  - **Áreas oscuras:** el círculo rojo y el rectángulo azul (`G = 0`). Además, como el círculo y el rectángulo son las dos figuras más grandes, este canal termina teniendo el promedio de brillo más bajo de los tres (`204.73`).

- **En el Canal Azul (`Formas_canal_azul.png`):**
  - Se ven en negro el **círculo** y el **triángulo**, y el rectángulo desaparece en el fondo.
  - **Áreas claras:** el fondo blanco y el **rectángulo azul** (`B = 255`). Como el rectángulo es la figura de mayor área, este canal tiene la intensidad media más alta (`221.34`).
  - **Áreas oscuras:** el círculo rojo y el triángulo verde (`B = 0`).

---

### 1.2. Hallazgos en `Formas_2.bmp` (colores secundarios CMY)

En `Formas_2.bmp` (`1920 × 1080`) tenemos las mismas formas sobre el mismo fondo blanco, pero pintadas con **colores secundarios** (CMY). Aquí está el punto más interesante del ejercicio: a diferencia de los colores primarios, cada color secundario enciende **dos canales a la vez** y deja apagado solo **uno**:

- **Amarillo** = Rojo + Verde *(le falta Azul)*
- **Cian** = Verde + Azul *(le falta Rojo)*
- **Magenta** = Rojo + Azul *(le falta Verde)*

| Elemento | Color original | RGB `(R, G, B)` | Canal Rojo (`R`) | Canal Verde (`G`) | Canal Azul (`B`) |
| :--- | :--- | :---: | :---: | :---: | :---: |
| Fondo | Blanco | `(255, 255, 255)` | Blanco (`255`) | Blanco (`255`) | Blanco (`255`) |
| Círculo (izquierda) | Amarillo | `(255, 255, 0)` | **Blanco (`255`)** | **Blanco (`255`)** | Negro (`0`) |
| Triángulo (abajo) | Magenta | `(255, 0, 255)` | **Blanco (`255`)** | Negro (`0`) | **Blanco (`255`)** |
| Rectángulo (derecha) | Cian | `(0, 255, 255)` | Negro (`0`) | **Blanco (`255`)** | **Blanco (`255`)** |

| Canal Rojo (`R`) — media: `226.61` | Canal Verde (`G`) — media: `243.22` | Canal Azul (`B`) — media: `233.12` |
| :---: | :---: | :---: |
| ![Formas_2 - Canal Rojo](resultados/Formas_2_canal_rojo.png) | ![Formas_2 - Canal Verde](resultados/Formas_2_canal_verde.png) | ![Formas_2 - Canal Azul](resultados/Formas_2_canal_azul.png) |

Al pasar de colores primarios a secundarios, el comportamiento visual se invierte en cantidad: **ahora en cada canal desaparecen dos figuras y solo una queda visible en negro** (precisamente la del color complementario a ese canal).

- **En el Canal Rojo (`Formas_2_canal_rojo.png`):**
  - Únicamente vemos el **rectángulo** en negro.
  - **Áreas claras:** el fondo blanco junto con el **círculo amarillo** (`R + G`) y el **triángulo magenta** (`R + B`). Ambos contienen rojo al máximo (`R = 255`), por eso se vuelven blancos y se confunden con el fondo.
  - **Áreas oscuras:** solo el **rectángulo cian**, ya que el cian está hecho de verde y azul pero tiene cero rojo (`R = 0`).

- **En el Canal Verde (`Formas_2_canal_verde.png`):**
  - Únicamente vemos el **triángulo** en negro.
  - **Áreas claras:** el fondo blanco, el **círculo amarillo** (`R + G`) y el **rectángulo cian** (`G + B`), todos con `G = 255`. Al quedar solo el triángulo (la figura más pequeña) en negro, este canal alcanza el brillo promedio más alto de todo el experimento (`243.22`).
  - **Áreas oscuras:** solo el **triángulo magenta** (`R + B`), porque no tiene contribución de verde (`G = 0`).

- **En el Canal Azul (`Formas_2_canal_azul.png`):**
  - Únicamente vemos el **círculo** en negro.
  - **Áreas claras:** el fondo blanco, el **rectángulo cian** (`G + B`) y el **triángulo magenta** (`R + B`), todos con `B = 255`.
  - **Áreas oscuras:** solo el **círculo amarillo** (`R + G`), que carece totalmente de azul (`B = 0`).

---

### 1.3. Reflexión final sobre lo observado

Comparando ambas imágenes queda muy claro por qué separar canales es tan útil en visión por computador:
- En **`Formas.bmp`** (colores primarios), cada figura activa **1 solo canal** → en cada canal se ve **1 figura fundida en blanco** y **2 figuras en negro**.
- En **`Formas_2.bmp`** (colores secundarios), cada figura activa **2 canales** → en cada canal se ven **2 figuras fundidas en blanco** y solo **1 figura en negro** (su color complementario).

En resumen, mirar una imagen por canales individuales permite aislar objetos según su composición de color real: lo **claro** delata dónde ese canal sí está presente, y lo **oscuro** señala exactamente dónde falta.

---

## 2. Detalle de la implementación en C++

El programa está escrito en **C++17 con OpenCV 4**, siguiendo la misma lógica de los proyectos vistos en clase (`cv::imread`, `cv::split`, `cv::imshow`, `cv::waitKey`, `cv::destroyAllWindows` y `cv::imwrite`), y cuidando que todas las variables estén en **español con notación húngara** y comentadas paso a paso.

### 2.1. Organización de la carpeta `canalesC/`

```text
canalesC/
├── CMakeLists.txt           # Archivo de compilación con CMake
├── Makefile                 # Atajo alternativo con g++ y pkg-config
├── README.md                # Este informe
├── datos/
│   ├── Formas.bmp           # Imagen de entrada (colores primarios RGB)
│   └── Formas_2.bmp         # Imagen de entrada (colores secundarios CMY)
├── src/
│   └── main.cpp             # Código fuente principal comentado
└── resultados/
    ├── Formas_canal_rojo.png
    ├── Formas_canal_verde.png
    ├── Formas_canal_azul.png
    ├── Formas_2_canal_rojo.png
    ├── Formas_2_canal_verde.png
    └── Formas_2_canal_azul.png
```

### 2.2. Qué hace `src/main.cpp` paso a paso
1. **Lectura verificada:** abre cada `.bmp` con `cv::imread(..., cv::IMREAD_COLOR)` y comprueba con `.empty()` que el archivo se haya cargado bien antes de continuar.
2. **Separación de canales:** aplica `cv::split(matImagenOriginal, vecCanalesColor)` y asigna explícitamente `vecCanalesColor[0]` al canal Azul, `[1]` al Verde y `[2]` al Rojo.
3. **Métrica de apoyo y guardado:** calcula la intensidad media de cada canal con `cv::mean()` y guarda los tres canales sin pérdida en `resultados/` mediante `cv::imwrite()`.
4. **Visualización cómoda:** como las imágenes son Full HD (`1920 × 1080`), usa `cv::WINDOW_NORMAL`, `cv::resizeWindow` y `cv::moveWindow` para mostrar las 4 ventanas (Original, Rojo, Verde y Azul) ordenadas en una cuadrícula `2 × 2` sin que se tapen entre sí. También admite el parámetro `--sin-ventana` si solo se desea procesar desde terminal.

### 2.3. Convención de notación húngara usada
Para mantener el código ordenado y fácil de leer, cada identificador lleva un prefijo que indica su tipo:
- `mat`: matriz de imagen `cv::Mat` (`matImagenOriginal`, `matCanalRojo`, `matCanalVerde`, `matCanalAzul`)
- `vec`: vector `std::vector` (`vecCanalesColor`, `vecListaImagenes`)
- `str`: cadena `std::string` (`strNombreBase`, `strRutaArchivo`, `strCarpetaSalida`)
- `st`: estructura `struct` (`stConfiguracionImagen`)
- `obj`: objeto (`objRutaSalida`)
- `i`: entero `int` (`iAnchoImagen`, `iAltoImagen`, `iTotalCanales`)
- `d`: decimal `double` (`dPromedioRojo`, `dPromedioVerde`, `dPromedioAzul`)
- `b`: booleano `bool` (`bMostrarVentanas`, `bGuardadoRojo`)
- `p`: puntero (`pArgumentos`)
- `v`: función `void` (`vMostrarVentanasCanales`)

---

## 3. Versiones utilizadas

| Componente | Versión |
| :--- | :--- |
| Sistema Operativo | Zorin OS 18.2 (Linux `7.0.0-44-generic`, base Ubuntu 24.04) |
| Compilador C++ | `g++` 13.3.0 (estándar `C++17`) |
| CMake | 3.28.3 |
| GNU Make | 4.3 |
| OpenCV (C++) | **4.6.0** (`libopencv-dev` / `opencv4`) |

---

## 4. Cómo instalar, compilar y correr el proyecto

### 4.1. Instalar requisitos (Ubuntu / Zorin OS / Debian)
```bash
sudo apt update
sudo apt install -y build-essential cmake pkg-config libopencv-dev
```

Para comprobar que OpenCV quedó listo:
```bash
pkg-config --modversion opencv4
```

### 4.2. Compilar
Ubicado dentro de la carpeta `canalesC/`:

**Opción A — con CMake (recomendada):**
```bash
cmake -S . -B build
cmake --build build
```

**Opción B — con `make` / `g++`:**
```bash
make
```

### 4.3. Ejecutar
Desde la carpeta `canalesC/`:

- **Con ventanas interactivas (muestra Original, R, G y B en cuadrícula 2×2):**
  ```bash
  ./build/canales_color
  ```
  Al presionar cualquier tecla en una de las ventanas de `Formas.bmp`, se cierran y pasan automáticamente a las de `Formas_2.bmp`.

- **Solo por consola (sin abrir ventanas, guardando directamente en `resultados/`):**
  ```bash
  ./build/canales_color --sin-ventana
  ```
