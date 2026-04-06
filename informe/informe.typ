#import "@preview/charged-ieee:0.1.4": ieee
#set text(lang: "es")
#show raw: it => align(center)[#block(
  fill: luma(230),
  radius: 3pt,
  inset: 4pt,
  stroke: black,
)[#text(it, font: "TeX Gyre Cursor")]]

#show: ieee.with(
  title: [Proyecto 2. \ Simulador de datos sismicos],
  abstract: [
    Se plantea el diseño de un programa que permite analizar los datos de archivos en formato SEGY,
    utilizando tecnicas como estructuras de datos mapeadas a memoria, procesamiento multihilo, e indexado de trazas por coordenadas usando _"flat_map"_, para conseguir el mejor rendimiento utilizando la menor memoria posible.
  ],
  authors: (
    (
      name: "Angel Navas y Jose Natera",
      department: [Departamento de Computación],
      organization: [Universidad de Carabobo],
      location: [Barbula, Carabobo],
    ),
  ),
  index-terms: (
    "Seismic Traces",
    "C++ Language",
    "I/O Operations",
    "Memory Mapping",
    "Multithreading",
    "Data Indexing",
  ),
)

= Introducción

En el contexto de la recoleccion de datos sismicos,
el estandar mundial para el almacenamiento, distribucion y
analisis de los mismos es el formato _"SEG-Y"_.

Concebido originalmente para cintas magneticas, es
un formato desarrollado por la _"Society of Exploration
Geophysicists"_ (SEG), es un formato abierto de archivo
binario que organiza la información recolectada por sensores
tras disparar una fuente de energia.

La principal idea detras de este proyecto es la creación de
un programa capaz de manejar y procesar la información que
se pueda encontrar contenida en estos archivos.

== El estandar SEG-Y

Un archivo SEG-Y se compone de una secuencia lógica de bloques de datos que deben leerse de manera secuencial o mediante desplazamientos calculados. La organización comienza con secciones de metadatos generales que definen los parámetros de adquisición de todo el levantamiento sísmico, seguidas por una serie de trazas individuales. Cada una de estas trazas contiene su propia cabecera de metadatos técnicos y la serie de muestras digitales que representan la amplitud de la onda sísmica en el tiempo o la profundidad.

=== Cabecera de Texto y Cabecera Binaria del Archivo

La estructura inicia obligatoriamente con la _Cabecera de Texto_ (Textual File Header), un bloque de 3200 bytes que históricamente se codificaba en formato EBCDIC, aunque las versiones modernas también permiten ASCII. Este bloque está destinado a ser leído por humanos y contiene información sobre el cliente, el área de estudio, la fecha de adquisición y los parámetros generales del procesamiento. Al ser un bloque de tamaño fijo, permite al parser saltar directamente a la siguiente sección si solo se busca procesar datos numéricos. Inmediatamente después se localiza la _Cabecera Binaria_ (Binary File Header) de 400 bytes. Este segmento es crítico para la configuración del simulador, ya que contiene valores numéricos esenciales como el intervalo de muestreo, el número de muestras por traza y el formato de representación de los datos (punto flotante IBM de 4 bytes o IEEE). La lectura precisa de estos 400 bytes permite definir cómo se interpretarán los millones de valores que siguen en el archivo, estableciendo las reglas para la gestión de memoria en el sistema.

=== Organización de las Trazas Sísmicas y sus Metadatos

El cuerpo principal del archivo está constituido por las trazas, donde cada una representa la señal registrada por un sensor específico. Cada traza comienza con una _Cabecera de Traza_ (Trace Header) de 240 bytes. En esta sección se almacenan coordenadas geográficas, números de línea,
distancias de desfase y tiempos de retardo. Posterior a la cabecera de la traza se encuentran los _Datos de la Traza_ (Trace Data). El tamaño de este bloque es variable y depende directamente del número de muestras y del formato de datos especificado en la cabecera binaria del archivo.

= Problemas encontrados

Los desafios comienzan a la hora de procesar estos archivos,
siendo el principal, el formato, hoy en dia para almacenar
numeros reales, se utiliza la implementación estandar por
punto flotante _IEEE 754_, ya sea de 32 o 64 bits, sin
embargo, como este formato se basa en sistemas anteriores a
la aparición este estandar, generalmente utilizan la
implementación de punto flotante de IBM, o el orden de
bytes _Big-Endian_. Por lo que intentar procesar estos archivos sin
una capa de traducción adecuada resulta en valores de
amplitud (Muestras) corruptos y/o metadatos ilegibles.

#figure(
  image("img/ibmVsIEEE.png", width: 70%),
  caption: ["Comparativa de las implementaciones de punto flotante de _IBM_ e _IEEE 754_"],
)

Otro problema es el acceso a su información, generalmente
los archivos SEG-Y rondan un tamaño del orden de cientos
de gigas o incluso terabytes, intentar cargar todos sus
valores de amplitud en una estructura de datos tradicional
como un vector seria desastroso en memoria.

= Soluciones propuestas

== Arquitectura de la Clase Segy: Encapsulamiento y Control

Para resolver estas deficiencias, se implemento la clase
Segy que actúa como una interfaz de alto nivel que abstrae
la complejidad del archivo binario. Esta clase maneja el
flujo de lectura del archivo y define estructuras internas
precisas para mapear los 3200 bytes del reelHeader , los
400 bytes del BinaryHeader y los 240 bytes de cada
TraceHeader. Al cargar el archivo, la clase detecta
automáticamente la versión del formato a través del campo
rev, ajustando su lógica de lectura para cumplir con los
estándares SEGY-0, SEGY-1 o SEGY-2. La clase Segy entraliza
la gestión del ciclo de vida de los datos. En lugar de
cargar todo el archivo en memoria _RAM_, la clase utiliza
la interfaz ofrecida por la libreria mio, para a traves
de la tecnica de _"Memory Mapping"_ (Mapeo de memoria),
acceder a los datos directamente desde el archivo, es
valioso mencionar tambien el uso inicial de una tecnica
mas artesanal de utilizar un apuntador al archivo y moverlo
utilizando la función _seekg_, que si bien, tambien
resultaba en un uso minimo de memoria, pecaba de generar
cuello de botella al estar constantemente haciendole
peticiones al disco duro, ademas de que, en otro nivel
podria terminar resultando en una experiencia mucho mas
lenta a la hora de, por ejemplo, realizar calculos masivos
en toda la información del volumen sismico.

#figure(
  image("img/mio_github.png", width: 70%),
  caption: ["Github de la libreria mio, utilizada para el mapeo de memoria"],
)

#figure(
  ```cpp
  class Segy {
   private:
    // Ruta del archivo SEGY
    string filePath;
    // formato de la rev del SEGY (offset 3500)
    int16_t rev;
    // Cabecera de 3200 bytes (Reel Header)
    vector<string> reelHeader;
    // Cabecera binaria de 400 bytes (Binary Header)
    SegyBinaryHeader binaryHeader;
    // Cabecera de traza y datos de la traza actualmente cargada
    SegyTraceHeader traceHeader;
    // Datos de la traza actualmente cargada (después de decodificar)
    vector<double> traceData;
    // Mapeo de archivo usando mio
    mio::mmap_source mmapFile;
    // Constante para el tamaño del bloque (stride)
    static constexpr size_t INDEX_STRIDE = 64;
    // Total de trazas en el archivo
    size_t totalTraces = 0;
    // Tamaño total de una traza (Header + Datos) en bytes
    size_t fullTraceSize = 0;
    // Índice espaciado de coordenadas:
    // Clave: (posicionX, posicionY)
    // Valor: Índice posicional de la traza donde empieza el bloque
    flat_map<pair<int32_t, int32_t>, size_t> sparseCoordIndex;
    // Posicion con valores X,Y mas bajos
    pair<int32_t, int32_t> lowerBound;
    // Posicion con valores X,Y mas altos
    pair<int32_t, int32_t> upperBound;

    // -- Aca siguen los metodos publicos y privados de la clase Segy --
  };
  ```,
  caption: ["Atributos de la clase _Segy_"],
)

== La Librería de Decodificar : Transformación de Datos

La solución integral requiere una caja de herramientas de
manipulación de bits optimizada para el rendimiento. La
función ebcdicToAscii se encargada de traducir el bloque de
texto inicial para que el usuario pueda leer la información
del proyecto en sistemas modernos. Sin esta conversión, la
cabecera textual aparecería como una cadena de caracteres
ininteligible. El núcleo del procesamiento numérico reside
en las funciones swapEndian y ibmToIeee. Dado que el
estándar SEGY suele ser Big-Endian, swapEndian reordena los
bytes para que coincidan con la arquitectura del procesador
local, permitiendo que los valores enteros de las
coordenadas y tiempos sean correctos. Por su parte,
ibmToIeee realiza la  transposición de bits necesaria para
convertir los números de punto flotante de IBM al formato
de la IEEE que las CPUs actuales pueden procesar.
Complementariamente, funciones como reverseBits asisten en
casos específicos de donde se debe invertir bit a bit.

#figure(
  caption: ["Algunos de los metodos de conversión de datos"],
)[
  #table(
    columns: auto,
    stroke: none,
    [```cpp
    /// @brief Descodifica el texto EBCDIC a ASCII.
    /// @param texto El texto en formato EBCDIC
    /// @return El texto descodificado en formato ASCII
    char ebcdicToAscii(unsigned char byte) {
      return e2a[(int)(byte)];  // Convertir a ASCII usando la tabla de conversión
    }
    ```],
    [
      ```cpp
      template <typename data>
      /// @brief Transformar de big Endian a little endian y viceversa
      /// @param value valor a cambiar
      /// @return valor transformado en Little Endian/Big Endian
      data swapEndian(data value) {
        return std::byteswap(value);  // Convertir de big-endian a little-endian
      }
      ```],
  )
]


== Integración de Estructuras para la Eficiencia Operativa

Una vez que los datos pasan por la capa de traducción de la
librería de utilidades, la clase Segy organiza los
resultados en estructuras de datos optimizadas. Los
metadatos de las trazas se inyectan en un TraceHeader. Esta
separación entre la lógica de conversión y la lógica de
almacenamiento permite que el sistema sea modular; si se
detecta un nuevo formato de punto flotante en el futuro,
solo es necesario actualizar la librería de utilidades sin
modificar la arquitectura principal del simulador. De este
modo, el simulador puede presentar al usuario una vista
coherente y estandarizada de la información sísmica,
independientemente de cuán antiguo o inusual sea el origen
del archivo SEGY procesado.

== Indexado por coordenadas y muestras por tiempo

Para poder acceder a los datos de forma alternativa, se
implemento un sistema de indices basados en el uso de la
estructura STL _"flat_map"_ agregada en C++23. Durante la
construcción de la clase _Segy_, despues de recibir la
información del _Binary Header_, determinamos el tamaño
de las trazas y el numero total de ellas, para luego, ir
guardando en un vector temporal los pares $((X, Y), i)$,
donde $X$ e $Y$ son las coordenadas de la $i$-ésima traza,
para luego convertirlo en un _"flat_map"_ donde los valores
llave son los pares de coordenadas, estos valores tienen una
separación de 64 trazas entre par y par, para evitar mapear
innecesariamente todos los datos, cuando se busca una traza
desde la interfaz, lo que se hace es determinar al cual bloque
de 64 pertenece, para luego intentar buscarla allí. Al mismo
tiempo que se procesan los pares, tambien se guarda los valores
limite que pueden tener las coordenadas en función del archivo.

#figure(
  ```cpp
    /// @brief Construye el índice espaciado para escaneo rápido
  void Segy::buildSparseIndex() {
    if (mmapFile.is_open() && (totalTraces > 0)) {
      int32_t x, y;
      size_t offset;
      // Creamos un vector temporal para almacenar las trazas a indexar
      std::vector<std::pair<std::pair<int32_t, int32_t>, size_t>> tempIndex;
      tempIndex.reserve((totalTraces / INDEX_STRIDE) + 1);

      for (size_t i = 0; i < totalTraces; i += INDEX_STRIDE) {
        offset = 3600 + (i * fullTraceSize);

        // Buscamos posicion en X (byte 73 -> offset 72)
        std::memcpy(&x, &mmapFile[offset + 72], sizeof(int32_t));

        // Buscamos posicion en Y (byte 77 -> offset 76)
        std::memcpy(&y, &mmapFile[offset + 76], sizeof(int32_t));

        // Convertimos las coordenadas
        x = swapEndian(x);
        y = swapEndian(y);

        if (x < lowerBound.first)
          lowerBound.first = x;
        if (x > upperBound.first)
          upperBound.first = x;
        if (y < lowerBound.second)
          lowerBound.second = y;
        if (y > upperBound.second)
          upperBound.second = y;

        tempIndex.emplace_back(std::make_pair(x, y), i);
        std::cout << "Se indexo la traza N°" << i << " con coordenadas (" << x
                  << ", " << y << ")\n";
      }

      // Construimos el flat_map a partir del vector temporal
      sparseCoordIndex = std::flat_map<std::pair<int32_t, int32_t>, size_t>(
          tempIndex.begin(), tempIndex.end());
    }
  }
  ```,
  caption: ["Indexado de trazas por coordenadas"],
)

Ademas, como gracias al _Binary Header_, conocemos (en microsegundos)
el intervalo de muestreo, se implemento un metodo para acceder a una
muestra (o amplitud de onda) en $O(1)$ a partir del desplazamiento
y el intervalo de muestreo, lo que permite acceder mas rapido a la
información de las trazas sin necesidad de leerlas de forma completa
manualmente, pudiendose extrapolar a un analisis numerico, o herramientas
de graficación en tiempo real.

== Visualización de datos

Una vez se tienen procesados los datos, surge la pregunta de como
visualizarlos, para ello, nos decantamos por la opción de exportar
los datos en una imagen visible. Para ello, se implemento el metodo
_generatedImg_, que consta de las siguientes partes:

1. Normalización de muestras y limites de normalización

  Para poder visualizar los datos, necesitamos convertir las muestras
  en pixeles, para ello usamos un proceso de normalización, el cual,
  primero, busca paralelamente entre las trazas, los valores limites de
  las muestras, es decir, el maximo y el minimo, para luego, mediante la
  siguiente formula: $ N(x) = (x-#text("min"))/(#text("max") - #text("min")) $ determinamos
  para cada muestra, un valor que nos permite asignarle un pixel utilizando
  una de las tres paletas de colores definidas previamente (morado, verde y
  naranja).

2. Preparación de entorno y creación de carpetas

  Como es posible que se creen varios archivos, el programa va a intentar
  crear una carpeta _"img"_ donde se va a encontrar la salida generada por
  el metodo mediante el uso del metodo _create_directories_ de la libreria
  estandar _directories_.

3. El formato de salida y la elección de archivos PPM

  Una vez se tienen los pixeles correspondientes a las muestras surge
  la duda de que formato utilizar para exportar la imagen, durante el
  desarrollo del proyecto se planteo utilizar formatos como _PNG_, gracias
  a su compresión sin perdida de calidad, sin embargo, utilizar un formato
  como este accareaba su propia complejidad de implementación, como lo son
  el algoritmo de compresión _DEFLATE_ o el tener que guardar en memoria
  los pixeles correspondientes a la imagen, lo que seria ir en contra
  de la optimización de recursos obtenida por el mapeo de memoria. Es por esto
  que se optó por utilizar el formato de imagen PPM, un formato de imagen
  sencillo sin compresión que consiste de una cabecera donde se especifica
  el formato y las dimensiones de la imagen, para luego consistir de ternas
  de valores RGB que forman los pixeles del archivo, el gran problema de este
  formato es su peso, al guardar sin ningun tipo de compresión los datos de
  la imagen, el peso de la misma va a ser, por lo menos, similar al del archivo
  original, el problema del formato es una decisión de diseño, y en este caso
  se decidio sacrificar el peso a favor del tiempo de
  ejecución y el uso de memoria RAM.

4. La separación por lotes y el procesamiento multihilo

  Como procesar un archivo PPM conlleva escribir en un archivo de gran tamañom,
  se separa el mismo por lotes, cada lote corresponde a un bloque de 5000 trazas, Por ejemplo,
  si el archivo de entrada tenia 5000 trazas o menos, el archivo de salida seria
  uno solo, sin embargo, si supera esa barrera, se van a generar varios archivos que
  corresponden a lotes de 5000 trazas, cada uno de estos lotes, se procesa de
  forma paralela utilizando algoritmos multihilo, donde cada hilo del procesador
  esta asignado a un segmento de trazas dentro del lote, todo esto gracias al uso
  de librerias como _thread_, agregadas en C++11, de forma que al final de cada lote
  esperamos que los hilos terminen usando el metodo _join_, antes de pasar al siguiente
  lote. Es importante destacar tambien que para maximizar la velocidad, los datos en
  cada archivo se escriben tambien utilizando la interfaz provista por la libreria mio,
  es decir, se escriben utilizando _"Memory Mapping"_.

= Conclusiones sobre el Estado del Desarrollo

Para poder medir los resultados, utilizamos el metodo
_generatedImg_ como _benchmark_, pues es el que mas
provecho le saca a las capacidades de ordenador.

Al inicio del desarrollo, cuando no se habian implementado
tecnicas como el mapeo de memoria o la paralización, la
generación de una imagen correspondiente a un archivo, podia
durar, por ejemplo, alrededor de 20s en uno de nuestros ordenadores.
En constraste, despues de la implementación de las tecnicas de
_"Memory Mapping"_ y la paralización de lotes, el procesamiento
del mismo archivo pasaba de 20s a 6s, lo que representa una mejoria del
30% con respecto a la idea inicial, mejoria que se empieza a
notar significativamente con archivos de mayor tamaño.

La comparación de estos resultados con las capacidades de
plataformas comerciales de procesamiento sísmico de gran
escala nos sitúa en una posición modesta pero de firme
avance. Si bien nuestro simulador puede no poseer la suite
completa de algoritmos de post-procesamiento o la capacidad
de gestionar petabytes en clústeres masivos que definen a
las grandes empresas de servicios geofísicos, el núcleo
tecnológico que hemos construido es robusto y escalable. La
implementación exitosa de la clase Segy en C++ que maneja
formatos binarios complejos como SEGY, la integración de la
librería mio para los datos a traves del mapeo de memoria o
el uso de algoritmos de procesamiento multihilo constituyen
una base sólida. Las visualizaciones generadas, demuestran
una fidelidad de datos que no tiene nada que
envidiar a las etapas iniciales de software profesional. No
estamos en el nivel de las grandes empresas, pero vamos
encaminados. Hemos superado los obstáculos críticos de la
interpretación de formatos y la gestión de grandes
volúmenes de datos. La hoja de ruta clara ahora implica la
mejora continua del proyecto, a traves de, por ejemplo
la implementación de más funciones de la librería de
utilidades para cubrir formatos SEGY-2 avanzados. Este
proyecto ha demostrado que, con una arquitectura bien
diseñada y el uso inteligente de librerías modernas de
C++,es posible construir herramientas de análisis sísmico de
alto rendimiento que no están limitadas a nivel de
_Software_, si no a nivel del _Hardware_ en donde se
ejecuta.
