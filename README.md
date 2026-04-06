<div align="center">
  <h1>Simulador de Datos Sísmicos</h1>
  <p>Proyecto en C++23 para la lectura, procesamiento, indexado y visualización de archivos SEG-Y.</p>

  <p>
    <img alt="C++23" src="https://img.shields.io/badge/C%2B%2B-23-blue?logo=c%2B%2B"/>
    <img alt="Makefile" src="https://img.shields.io/badge/Build-Makefile-orange?logo=gnu"/>
    <img alt="SEG-Y" src="https://img.shields.io/badge/Format-SEG--Y-lightgrey"/>
    <img alt="Multihilo" src="https://img.shields.io/badge/Procesamiento-Multihilo-purple"/>
  </p>
</div>

---

## 📜 Tabla de Contenidos
- [📌 Descripción](#-descripción)
- [✨ Características](#-características)
- [🛠️ Stack Tecnológico](#️-stack-tecnológico)
- [⚙️ Instalación](#️-instalación)
  - [Prerrequisitos](#prerrequisitos)
  - [Compilación](#compilación)
- [▶️ Ejecución](#️-ejecución)
- [📂 Estructura del Proyecto](#-estructura-del-proyecto)
- [🧭 Convenciones de Código](#-convenciones-de-código)
- [🧩 Componentes Principales](#-componentes-principales)
- [📄 Formato de Salida](#-formato-de-salida)
- [✏️ Autores](#️-autores)

---

## 📌 Descripción
**Simulador de Datos Sísmicos** es una aplicación desarrollada en **C++23** que permite trabajar con archivos **SEG-Y**, un formato ampliamente utilizado en el procesamiento de datos sísmicos.

El proyecto incluye funciones para:
- Abrir y leer archivos SEG-Y.
- Ver la versión del archivo.
- Buscar trazas por coordenadas mediante índices basados en `flat_map`.
- Obtener valores de amplitud (muestras) por tiempo.
- Generar una visualización de los datos en una imagen **PPM**.
- Aplicar procesamiento multihilo para mejorar el rendimiento en tareas intensivas.

---

## ✨ Características
- ✅ **Lectura de archivos SEG-Y**: soporte para abrir y analizar archivos sísmicos en formato SEG-Y.
- ✅ **Header y Binary File Header**: extracción e interpretación de metadatos del archivo.
- ✅ **Consulta por coordenadas**: búsqueda eficiente de trazas indexadas con estructuras basadas en `flat_map`.
- ✅ **Búsqueda por tiempo**: acceso a muestras de amplitud según el instante de interés.
- ✅ **Generación de imágenes PPM**: visualización de los datos sísmicos en formato de imagen.
- ✅ **Procesamiento multihilo**: paralelización de tareas para mejorar el rendimiento.
- ✅ **Conversión de formatos numéricos**: soporte para transformaciones entre IBM Floating-Point, IEEE 754, Big-Endian y Little-Endian.
- ✅ **Uso de mapeo de memoria**: lectura eficiente de archivos con la librería `mio`.

---

## 🛠️ Stack Tecnológico
- **Lenguaje**: C++23
- **Compilación**: `make` + compilador compatible con C++23
- **Librería de mapeo de memoria**: [mio](https://github.com/vimpunk/mio)
- **Librerías estándar de C++**: Siendo algunas de las utilizadas `flat_map`, `bit`, `directories`, `thread`
- **Formato principal de entrada**: SEG-Y
- **Formato de salida para visualización**: PPM

> Este proyecto **no requiere CMake**. Solo necesitas el `Makefile` y un compilador compatible con **C++23**.

---

## ⚙️ Instalación

### Prerrequisitos
Antes de compilar el proyecto, asegúrate de tener instalado:

- Un compilador compatible con **C++23**.
  - Ejemplos: `g++`, `clang++`
- `make`
- Un sistema compatible con el uso de archivos y mapeo de memoria

### Compilación
1. Clona el repositorio:
   ```sh
   git clone https://github.com/anDev0506/SimuladorDatosSismicos/tree/main
   ```

2. Entra al directorio del proyecto:

   ```sh
   cd SimuladorDatosSismicos
   ```

3. Compila usando el `Makefile`:

   ```sh
   make
   ```

---

## ▶️ Ejecución

Una vez compilado el proyecto, ejecuta el binario generado por el `Makefile`.

```sh
./programa
```

---

## 📂 Estructura del Proyecto

```txt
SimuladorDatosSismicos:
└───│
    ├───.clang-format       // Archivo donde se define el formato de estilo
    ├───main.cpp            // Archivo main donde se define la interfaz de usuario
    ├───makefile            // Makefile necesario para compilar el proyecto
    ├───README.md
    │
    ├───img
    ├───informe             // Carpeta con el informe del proyecto
    │   ├───informe.typ
    │   ├───informe.pdf
    │   └───img
    │
    ├───include
    │   ├───Decodificar.hpp         // Libreria para convertir los datos del archivo SEG-Y
    │   ├───mio.hpp                 // Libreria externa para manejar todo lo referente al mapeo de memoria
    │   └───Segy.hpp                // Libreria para manejar todo lo relacionado a los archivos SEG-Y
    │
    └───Archivos de prueba  // Carpeta con archivos de prueba para probar el proyecto
```

La carpeta `img` no es obligatoria, ya que se crea automáticamente si no existe. Sin embargo, se menciona porque forma parte de la estructura esperada del proyecto.

---

## 🧭 Convenciones de Código

Este proyecto sigue las siguientes convenciones de estilo para mantener un código claro, consistente y fácil de mantener:

- **camelCase** para funciones y variables.
- **PascalCase** para clases.
- **ALL_CAPS** para constantes.

Además, el formato general del código se rige por las reglas definidas en el archivo **`.clang-format`**, el cual establece la convención de estilo utilizada en todo el proyecto.

---

## 🧩 Componentes Principales

### `main.cpp`

Archivo principal del proyecto. Se encarga de iniciar la ejecución y coordinar el uso de las clases y funciones del sistema. Contiene la interfaz con la que interactua el usuario.

### `include/Decodificar.hpp`

Contiene métodos y funciones relacionados con la conversión de valores entre:

* IBM Floating-Point
* IEEE 754
* Big-Endian
* Little-Endian

### `include/Segy.hpp`

Contiene las clases y métodos principales para el procesamiento de archivos SEG-Y, incluyendo:

* Parser para lectura de archivos
* Lectura de cabeceras
* Indexado de trazas por coordenadas
* Búsqueda de valores por tiempo
* Generación de imágenes en formato PPM mediante el método `generatedImg`
* Procesamiento multihilo para paralelización

### `include/mio.hpp`

Librería utilizada para el mapeo de memoria y lectura eficiente de archivos.

---

## 📄 Formato de Salida

El proyecto puede generar imágenes en formato **PPM**, las cuales representan visualmente los datos sísmicos contenidos en el archivo SEG-Y.

Estas imágenes pueden abrirse con visores compatibles con PPM o convertirse posteriormente a otros formatos según sea necesario.

---

## ✏️ Autores

<p>
  • <strong><a href="https://github.com/JRandom29">JRandom29</a></strong><br>
  • <strong><a href="https://github.com/anDev0506/">anDev0506</a></strong>
</p>

---

<div align="center">
  <p>Hecho para la materia de Arquitectura del Computador.</p>
</div>
