#ifndef SEGY_HPP
#define SEGY_HPP

#include <algorithm>
#include <bitset>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <flat_map>
#include <fstream>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>
#include "Decodificar.hpp"
#include "mio.hpp"

// Alineación de 1 byte para que coincida exactamente con el formato
#pragma pack( \
    push, 1)  // Evita que el compilador añada espacios extra entre variables
struct SegyTraceHeader {
  int32_t traceSequenceLine;  // Numero de secuencia de traza dentro de la línea
  int32_t traceSequenceFile;  // Numero de secuencia de traza dentro del archivo
  int32_t fieldRecordNumber;  // Numero de registro de campo original (FFID)
  int32_t traceNumberField;   // Número de traza dentro del registro de campo
  int32_t energySourcePoint;  // Número de punto de fuente de energía (SP)
  int32_t cdpEnsembleNumber;  // Número de conjunto CDP (Common Depth Point)
  int32_t traceNumberCdp;     // Número de traza dentro del conjunto CDP

  int16_t traceIdCode;  // Codigo de ID (1=Sísmica, 2=Muerta, 3=Dummy, etc.)
  int16_t verticalSumCount;      // Numero de trazas sumadas verticalmente
  int16_t horizontalStackCount;  // Numero de trazas sumadas horizontalmente
  int16_t dataUse;               // Uso de datos (1=Producción, 2=Test)

  // --- Geometría y Elevaciones ---
  int32_t offset;              // Distancia de la fuente al receptor
  int32_t receiverElevation;   // Elevación del grupo receptor
  int32_t sourceElevation;     // Elevación de la superficie en la fuente
  int32_t sourceDepth;         // Profundidad de la fuente bajo la superficie
  int32_t receiverDatumElev;   // Elevación del datum en el receptor
  int32_t sourceDatumElev;     // Elevación del datum en la fuente
  int32_t sourceWaterDepth;    // Profundidad del agua en la fuente
  int32_t receiverWaterDepth;  // Profundidad del agua en el receptor

  // --- Escalares ---
  int16_t elevationScalar;   // Escalar para elevaciones y profundidades
  int16_t coordinateScalar;  // Escalar para coordenadas

  // --- Coordenadas ---
  int32_t sourceX;  // Coordenada X de la fuente
  int32_t sourceY;  // Coordenada Y de la fuente
  int32_t groupX;   // Coordenada X del grupo receptor
  int32_t groupY;   // Coordenada Y del grupo receptor
  int16_t
      coordinateUnits;  // Unidades de coord. (1=Longitud,  2=Segundos de arco)

  // --- Velocidades y Tiempos ---
  int16_t weatheringVelocity;     // Velocidad de la capa meteorizada
  int16_t subWeatheringVelocity;  // Velocidad bajo la capa meteorizada
  int16_t sourceUpholeTime;       // Tiempo de pozo (uphole) en la fuente
  int16_t groupUpholeTime;        // Tiempo de pozo en el grupo
  int16_t sourceStaticCorr;       // Corrección estática de la fuente
  int16_t groupStaticCorr;        // Corrección estática del grupo
  int16_t totalStaticApplied;     // Estática total aplicada
  int16_t lagTimeA;               // Tiempo de retardo A
  int16_t lagTimeB;               // Tiempo de retardo B
  int16_t delayRecordingTime;     // Tiempo de retraso del registro (ms)
  int16_t muteTimeStart;          // Tiempo de inicio de mute
  int16_t muteTimeEnd;            // Tiempo de fin de mute

  // --- Información Crucial de Muestreo ---
  int16_t numberOfSamples;  // Número de muestras en esta traza
  int16_t sampleInterval;   // Intervalo de muestreo en microsegundos

  // --- Ganancia e Instrumentos ---
  int16_t fieldGainType;          // Tipo de ganancia de los instrumentos
  int16_t instrumentGainConst;    // Constante de ganancia
  int16_t instrumentInitialGain;  // Ganancia inicial (db)
  int16_t correlated;             // ¿Correlacionado? (1=No, 2=Sí)

  // --- Sweep (Barrido) ---
  int16_t sweepFrequencyStart;  // Frecuencia inicial de sweep
  int16_t sweepFrequencyEnd;    // Frecuencia final de sweep
  int16_t sweepLength;          // Longitud del sweep en ms
  int16_t sweepType;            // Tipo de sweep
  int16_t sweepTaperStart;      // Taper inicial del sweep en ms
  int16_t sweepTaperEnd;        // Taper final del sweep en ms
  int16_t taperType;            // Tipo de taper

  // --- Filtros ---
  int16_t aliasFilterFreq;   // Frecuencia del filtro Alias
  int16_t aliasFilterSlope;  // Pendiente del filtro Alias
  int16_t notchFilterFreq;   // Frecuencia del filtro Notch
  int16_t notchFilterSlope;  // Pendiente del filtro Notch
  int16_t lowCutFreq;        // Frecuencia de corte bajo
  int16_t highCutFreq;       // Frecuencia de corte alto
  int16_t lowCutSlope;       // Pendiente de corte bajo
  int16_t highCutSlope;      // Pendiente de corte alto

  // --- Fecha y Hora ---
  int16_t year;           // Año en que se grabó el dato
  int16_t day;            // Día del año (1-366)
  int16_t hour;           // Hora del día (reloj 24h)
  int16_t minute;         // Minuto de la hora
  int16_t second;         // Segundo del minuto
  int16_t timeBasisCode;  // Código de base de tiempo (1=Local, 2=GMT,...)

  // --- Otros ---
  int16_t traceWeightingFactor;  // Factor de peso de la traza
  int16_t geophoneGroupRoll1;    // Posición del switch de roll grupo 1
  int16_t geophoneGroupFirst;    //  Número de grupo geófono de la traza 1
  int16_t geophoneGroupLast;     // Número de grupo geófono de la última traza
  int16_t gapSize;               // Tamaño del gap (espacio entre grupos)
  int16_t overTravel;            // Rebasamiento (over travel) al final

  int16_t unassigned[30];  // Espacio para uso libre o extensiones

  /// @brief Corrige el endianness de todos los campos del header de traza.
  void fixEndianness() {
    // Usando la función swapEndian que ya tienes o std::byteswap
    traceSequenceLine = swapEndian(traceSequenceLine);
    traceSequenceFile = swapEndian(traceSequenceFile);
    fieldRecordNumber = swapEndian(fieldRecordNumber);
    traceNumberField = swapEndian(traceNumberField);
    energySourcePoint = swapEndian(energySourcePoint);
    cdpEnsembleNumber = swapEndian(cdpEnsembleNumber);
    traceNumberCdp = swapEndian(traceNumberCdp);

    traceIdCode = swapEndian(traceIdCode);
    verticalSumCount = swapEndian(verticalSumCount);
    horizontalStackCount = swapEndian(horizontalStackCount);
    dataUse = swapEndian(dataUse);

    offset = swapEndian(offset);
    receiverElevation = swapEndian(receiverElevation);
    sourceElevation = swapEndian(sourceElevation);
    sourceDepth = swapEndian(sourceDepth);
    receiverDatumElev = swapEndian(receiverDatumElev);
    sourceDatumElev = swapEndian(sourceDatumElev);
    sourceWaterDepth = swapEndian(sourceWaterDepth);
    receiverWaterDepth = swapEndian(receiverWaterDepth);

    elevationScalar = swapEndian(elevationScalar);
    coordinateScalar = swapEndian(coordinateScalar);

    sourceX = swapEndian(sourceX);
    sourceY = swapEndian(sourceY);
    groupX = swapEndian(groupX);
    groupY = swapEndian(groupY);
    coordinateUnits = swapEndian(coordinateUnits);

    weatheringVelocity = swapEndian(weatheringVelocity);
    subWeatheringVelocity = swapEndian(subWeatheringVelocity);
    sourceUpholeTime = swapEndian(sourceUpholeTime);
    groupUpholeTime = swapEndian(groupUpholeTime);
    sourceStaticCorr = swapEndian(sourceStaticCorr);
    groupStaticCorr = swapEndian(groupStaticCorr);
    totalStaticApplied = swapEndian(totalStaticApplied);
    lagTimeA = swapEndian(lagTimeA);
    lagTimeB = swapEndian(lagTimeB);
    delayRecordingTime = swapEndian(delayRecordingTime);
    muteTimeStart = swapEndian(muteTimeStart);
    muteTimeEnd = swapEndian(muteTimeEnd);

    numberOfSamples = swapEndian(numberOfSamples);
    sampleInterval = swapEndian(sampleInterval);

    fieldGainType = swapEndian(fieldGainType);
    instrumentGainConst = swapEndian(instrumentGainConst);
    instrumentInitialGain = swapEndian(instrumentInitialGain);
    correlated = swapEndian(correlated);

    sweepFrequencyStart = swapEndian(sweepFrequencyStart);
    sweepFrequencyEnd = swapEndian(sweepFrequencyEnd);
    sweepLength = swapEndian(sweepLength);
    sweepType = swapEndian(sweepType);
    sweepTaperStart = swapEndian(sweepTaperStart);
    sweepTaperEnd = swapEndian(sweepTaperEnd);
    taperType = swapEndian(taperType);

    aliasFilterFreq = swapEndian(aliasFilterFreq);
    aliasFilterSlope = swapEndian(aliasFilterSlope);
    notchFilterFreq = swapEndian(notchFilterFreq);
    notchFilterSlope = swapEndian(notchFilterSlope);
    lowCutFreq = swapEndian(lowCutFreq);
    highCutFreq = swapEndian(highCutFreq);
    lowCutSlope = swapEndian(lowCutSlope);
    highCutSlope = swapEndian(highCutSlope);

    year = swapEndian(year);
    day = swapEndian(day);
    hour = swapEndian(hour);
    minute = swapEndian(minute);
    second = swapEndian(second);
    timeBasisCode = swapEndian(timeBasisCode);

    traceWeightingFactor = swapEndian(traceWeightingFactor);
    geophoneGroupRoll1 = swapEndian(geophoneGroupRoll1);
    geophoneGroupFirst = swapEndian(geophoneGroupFirst);
    geophoneGroupLast = swapEndian(geophoneGroupLast);
    gapSize = swapEndian(gapSize);
    overTravel = swapEndian(overTravel);

    // Para el arreglo unassigned (opcional, si planeas usarlo)
    for (int i = 0; i < 30; ++i) {
      unassigned[i] = swapEndian(unassigned[i]);
    }
  }
};
#pragma pack(pop)

#pragma pack(push, 1)
struct SegyBinaryHeader {
  int32_t jobId;                 // Número de identificacion del trabajo
  int32_t lineNumber;            // Numero de linea
  int32_t reelNumber;            // Numero de carrete o cinta original
  int16_t numTracesPerEnsemble;  // Numero de trazas por conjunto
  int16_t numAuxTraces;          // Numero de trazas auxiliares por conjunto
  int16_t sampleInterval;       // Intervalo de muestreo en ms para este archivo
  int16_t fieldSampleInterval;  // Intervalo de muestreo original registrado
  int16_t samplesPerTrace;      // Numero de muestras por traza en este archivo
  int16_t fieldSamplesPerTrace;  // Numero de muestras por traza original
  int16_t dataFormat;    // Codigo de formato de datos (1=IBM Float, 3=Int16,
                         // 5=IEEE Float)
  char unassigned[374];  // // Espacio para uso libre o extensiones
};
#pragma pack(pop)

//---------------------Paleta de Colores------------------------------------
// colores morados - rosa
const std::vector<std::tuple<int, int, int>> gradientMap = {
    {27, 20, 100},  {30, 20, 101},  {32, 20, 102},  {35, 20, 103},
    {37, 20, 103},  {40, 20, 104},  {42, 20, 105},  {45, 21, 106},
    {47, 21, 107},  {50, 21, 108},  {53, 21, 108},  {55, 21, 109},
    {58, 21, 110},  {60, 21, 111},  {63, 21, 112},  {65, 22, 112},
    {68, 22, 113},  {70, 22, 114},  {73, 22, 115},  {76, 22, 116},
    {78, 22, 116},  {81, 22, 117},  {83, 23, 118},  {86, 23, 119},
    {88, 23, 120},  {91, 23, 120},  {94, 23, 121},  {96, 23, 122},
    {99, 23, 123},  {101, 23, 124}, {104, 24, 124}, {106, 24, 125},
    {109, 24, 126}, {112, 24, 127}, {114, 24, 128}, {117, 24, 128},
    {119, 24, 129}, {122, 25, 130}, {124, 25, 131}, {127, 25, 132},
    {129, 25, 132}, {132, 25, 133}, {135, 25, 134}, {137, 25, 135},
    {140, 26, 136}, {142, 26, 136}, {145, 26, 137}, {147, 26, 138},
    {150, 26, 139}, {153, 28, 141}, {155, 29, 140}, {157, 30, 138},
    {159, 31, 137}, {161, 32, 136}, {163, 33, 135}, {165, 34, 133},
    {167, 35, 132}, {169, 36, 131}, {171, 37, 130}, {173, 38, 128},
    {175, 39, 127}, {177, 40, 126}, {179, 41, 125}, {181, 42, 123},
    {183, 43, 122}, {185, 44, 121}, {188, 45, 120}, {190, 46, 118},
    {192, 47, 117}, {194, 48, 116}, {196, 49, 115}, {198, 50, 113},
    {200, 51, 112}, {202, 52, 111}, {204, 53, 110}, {206, 54, 108},
    {208, 55, 107}, {210, 56, 106}, {212, 57, 105}, {214, 58, 103},
    {216, 59, 102}, {218, 60, 101}, {220, 61, 100}, {222, 62, 98},
    {224, 63, 97},  {227, 64, 96},  {229, 65, 95},  {231, 66, 93},
    {233, 67, 92},  {235, 68, 91},  {237, 69, 90},  {239, 70, 88},
    {241, 71, 87},  {243, 72, 86},  {245, 73, 85},  {247, 74, 83},
    {249, 75, 82},  {251, 76, 81},  {253, 77, 80},  {255, 77, 77}};
// colores amarillo - verde
const std::vector<std::tuple<int, int, int>> gradientMap1 = {
    {42, 123, 155},  {43, 125, 153},  {44, 127, 151},  {45, 129, 150},
    {46, 131, 148},  {47, 133, 147},  {48, 135, 145},  {49, 136, 143},
    {50, 138, 142},  {51, 140, 140},  {52, 142, 139},  {53, 144, 137},
    {54, 146, 135},  {55, 148, 134},  {56, 150, 132},  {57, 152, 130},
    {58, 154, 129},  {59, 155, 127},  {60, 157, 126},  {61, 159, 124},
    {62, 161, 122},  {63, 163, 121},  {64, 165, 119},  {65, 167, 118},
    {66, 169, 116},  {67, 171, 114},  {68, 173, 113},  {69, 175, 111},
    {70, 176, 109},  {71, 178, 108},  {72, 180, 106},  {73, 182, 105},
    {74, 184, 103},  {75, 186, 101},  {76, 188, 100},  {77, 190, 98},
    {78, 192, 97},   {79, 194, 95},   {80, 195, 93},   {81, 197, 92},
    {82, 199, 90},   {83, 201, 89},   {84, 203, 87},   {85, 205, 85},
    {86, 207, 84},   {87, 209, 82},   {88, 211, 80},   {89, 213, 79},
    {90, 215, 77},   {87, 199, 133},  {91, 200, 131},  {94, 201, 129},
    {97, 202, 128},  {100, 203, 126}, {103, 203, 124}, {106, 204, 123},
    {109, 205, 121}, {112, 206, 119}, {115, 207, 117}, {118, 207, 116},
    {121, 208, 114}, {124, 209, 112}, {127, 210, 111}, {130, 211, 109},
    {133, 212, 107}, {136, 212, 106}, {139, 213, 104}, {142, 214, 102},
    {145, 215, 100}, {148, 216, 99},  {151, 216, 97},  {154, 217, 95},
    {157, 218, 94},  {160, 219, 92},  {163, 220, 90},  {166, 221, 89},
    {169, 221, 87},  {172, 222, 85},  {175, 223, 84},  {178, 224, 82},
    {181, 225, 80},  {184, 225, 79},  {187, 226, 77},  {190, 227, 75},
    {193, 228, 74},  {196, 229, 72},  {199, 230, 70},  {202, 230, 69},
    {205, 231, 67},  {208, 232, 65},  {211, 233, 64},  {214, 234, 62},
    {217, 234, 60},  {220, 235, 59},  {223, 236, 57},  {226, 237, 55},
    {229, 238, 54},  {232, 238, 52},  {235, 239, 50},  {237, 221, 83}};
// colores volcanicos
const std::vector<std::tuple<int, int, int>> gradientMap2 = {
    {43, 15, 14},   {48, 16, 14},   {52, 18, 13},   {57, 19, 13},
    {61, 21, 13},   {66, 22, 12},   {71, 24, 12},   {75, 25, 12},
    {80, 26, 11},   {84, 28, 11},   {89, 29, 11},   {93, 31, 10},
    {98, 32, 10},   {103, 34, 10},  {107, 35, 9},   {112, 37, 9},
    {116, 38, 9},   {121, 40, 8},   {125, 41, 8},   {130, 43, 8},
    {135, 44, 7},   {139, 45, 7},   {144, 47, 7},   {148, 48, 6},
    {153, 50, 6},   {157, 51, 6},   {162, 53, 5},   {167, 54, 5},
    {171, 56, 5},   {176, 57, 4},   {180, 59, 4},   {185, 60, 4},
    {189, 62, 3},   {194, 63, 3},   {199, 65, 3},   {203, 66, 2},
    {208, 68, 2},   {212, 69, 2},   {217, 71, 1},   {217, 64, 2},
    {218, 67, 4},   {218, 71, 5},   {219, 75, 7},   {219, 79, 9},
    {220, 83, 10},  {220, 86, 12},  {221, 90, 13},  {221, 94, 15},
    {222, 98, 17},  {222, 101, 18}, {223, 105, 20}, {223, 109, 22},
    {224, 113, 23}, {224, 117, 25}, {225, 121, 27}, {225, 124, 28},
    {226, 128, 30}, {226, 132, 32}, {227, 136, 33}, {227, 139, 35},
    {228, 143, 37}, {228, 147, 38}, {229, 151, 40}, {229, 155, 42},
    {230, 158, 43}, {230, 162, 45}, {231, 166, 47}, {231, 170, 48},
    {232, 173, 50}, {232, 177, 52}, {233, 181, 53}, {233, 185, 55},
    {234, 189, 57}, {234, 192, 58}, {235, 196, 60}, {235, 200, 62},
    {236, 204, 63}, {236, 207, 65}, {237, 211, 67}, {237, 215, 68},
    {238, 219, 70}, {238, 222, 72}, {239, 226, 73}, {239, 230, 75},
    {240, 234, 77}, {240, 238, 78}, {241, 241, 80}, {241, 245, 82},
    {242, 249, 83}, {242, 253, 85}, {243, 255, 87}, {244, 251, 74},
    {245, 247, 61}, {246, 243, 48}, {247, 239, 35}, {248, 235, 22},
    {249, 231, 10}, {245, 209, 17}, {1, 254, 255},  {0, 255, 255}};

const std::vector<std::tuple<int, int, int>>* gradientMaps[] = {
    &gradientMap, &gradientMap1, &gradientMap2};

//--------------------------------------------------------------------

/// @brief Clase que representa un archivo SEGY
class Segy {
 private:
  // Ruta del archivo SEGY
  std::string filePath;
  // formato de la rev del SEGY (offset 3500)
  int16_t rev;
  // Cabecera de 3200 bytes (Reel Header)
  std::vector<std::string> reelHeader;
  // Cabecera binaria de 400 bytes (Binary Header)
  SegyBinaryHeader binaryHeader;
  // Cabecera de traza y datos de la traza actualmente cargada
  SegyTraceHeader traceHeader;
  // Datos de la traza actualmente cargada (después de decodificar)
  std::vector<double> traceData;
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
  std::flat_map<std::pair<int32_t, int32_t>, size_t> sparseCoordIndex;
  // Posicion con valores X,Y mas bajos
  std::pair<int32_t, int32_t> lowerBound;
  // Posicion con valores X,Y mas altos
  std::pair<int32_t, int32_t> upperBound;

  /// @brief Encuentra los limites de normalizacion para los datos de la traza
  /// @param samplesPerTrace Numero de muestras por traza
  /// @param dataOffset Offset de los datos de la traza
  /// @param traceHeaderSize Tamaño de la cabecera de la traza
  /// @param dataMin Referencia al valor mínimo de los datos
  /// @param dataMax Referencia al valor máximo de los datos
  void findLimitsNormalization(int samplesPerTrace,
                               uint64_t dataOffset,
                               int traceHeaderSize,
                               double& dataMin,
                               double& dataMax);

  void colorNormalize(double sampleValue,
                      unsigned char& r,
                      unsigned char& g,
                      unsigned char& b,
                      double minValue,
                      double maxValue,
                      int gm);

 public:
  ///@brief Constructor por defecto.
  Segy();

  /// @brief Destructor
  ~Segy();

  /// @brief Construye e inicializa un objeto Segy mapeando filename.
  /// @param filename Ruta al archivo SEGY a abrir y mapear.
  Segy(const std::string& filename);

  Segy(const Segy&) = delete;

  Segy& operator=(const Segy&) = delete;

  Segy(Segy&&) noexcept = default;

  Segy& operator=(Segy&&) noexcept = default;

  /// @brief Muestra por stdout el contenido del reel header
  void showHeader();

  /// @brief regresa la revisión (rev) del archivo SEGY
  int getRev();

  /// @brief Imprime los campos relevantes del Binary Header
  void showBinaryHeader();

  /// @brief Lee la traza en la posición pos
  /// @param pos Índice de la traza a leer (comenzando en 0)
  void readTrace(long int pos);

  /// @brief Muestra por stdout algunos campos del header de la traza
  void showTrace();

  /// @brief Genera una imagen PPM a partir de todas las trazas del archivo.
  /// @param outputName Nombre/ruta del archivo PPM de salida.
  /// @param gm paleta de colores a usar
  void generatedImg(const std::string& outputName, int gm);

  /// @brief Construye el índice espaciado para escaneo rápido
  void buildSparseIndex();

  /// @brief Regresa el limite superior en X de las trazas
  int32_t getUpperLimitX();

  /// @brief Regresa el limite superior en Y de las trazas
  int32_t getUpperLimitY();

  /// @brief Regresa el limite inferior en X de las trazas
  int32_t getLowerLimitX();

  /// @brief Regresa el limite inferior en Y de las trazas
  int32_t getLowerLimitY();

  /// @brief Valida si una coordenada en X se encuentra entre los limites de las
  /// trazas
  bool isValidCoordinateX(int32_t targetX);

  /// @brief Valida si una coordenada en Y se encuentra entre los limites de las
  /// trazas
  bool isValidCoordinateY(int32_t targetY);

  /// @brief Busca el índice de una traza dadas sus coordenadas (X, Y)
  long int findTraceByCoords(int32_t targetX, int32_t targetY);

  /// @brief Devuelve la amplitud de una traza en un tiempo en milisegundos sin
  /// cargarla
  double getSampleAtTime(long int traceIndex, double timeMs);

  /// @brief Reemplaza el archivo mapeado por newFile.
  /// @param newFile Ruta del nuevo archivo SEGY.
  void file(const std::string& newFile);
};

//-------Implementación de los métodos de la clase Segy-------------

/// @brief Constructor por defecto. Inicializa los miembros con valores
/// predeterminados.
Segy::Segy() : filePath(""), rev(-1), binaryHeader({0}), traceHeader({0}) {}

/// @brief Construye e inicializa un objeto Segy mapeando filename.
/// @param filename Ruta al archivo SEGY a abrir y mapear.
Segy::Segy(const std::string& filename) {
  filePath = filename;
  std::error_code error;
  char byte;
  // Mapear el archivo a memoria
  mmapFile = mio::make_mmap_source(filePath, error);

  if (error) {
    std::cerr << "\n\nNo se pudo mapear el archivo: " << error.message()
              << std::endl;
    rev = -1;  // Indicar que no se pudo leer la revisión
  } else {
    // Leer el formato rev
    std::memcpy(&rev, &mmapFile[3500], sizeof(rev));
    rev = swapEndian(rev);

    // Leer el Reel Header (0 a 3200 bytes) y convertir de EBCDIC a ASCII
    std::string strAux;
    for (int i = 0; i < 3200; ++i) {
      byte = mmapFile[i];
      strAux += ebcdicToAscii(byte);
      if ((i + 1) % 80 == 0) {
        reelHeader.push_back(strAux);
        strAux.clear();
      }
    }

    // Leer el Binary Header
    std::memcpy(&binaryHeader, &mmapFile[3200], sizeof(SegyBinaryHeader));

    // cambiar el formato endian
    binaryHeader.jobId = swapEndian(binaryHeader.jobId);
    binaryHeader.lineNumber = swapEndian(binaryHeader.lineNumber);
    binaryHeader.reelNumber = swapEndian(binaryHeader.reelNumber);
    binaryHeader.numTracesPerEnsemble =
        swapEndian(binaryHeader.numTracesPerEnsemble);
    binaryHeader.numAuxTraces = swapEndian(binaryHeader.numAuxTraces);
    binaryHeader.sampleInterval = swapEndian(binaryHeader.sampleInterval);
    binaryHeader.fieldSampleInterval =
        swapEndian(binaryHeader.fieldSampleInterval);
    binaryHeader.samplesPerTrace = swapEndian(binaryHeader.samplesPerTrace);
    binaryHeader.fieldSamplesPerTrace =
        swapEndian(binaryHeader.fieldSamplesPerTrace);
    binaryHeader.dataFormat = swapEndian(binaryHeader.dataFormat);

    // Leemos el numero de trazas para construir los indices
    int traceHeaderSize = sizeof(SegyTraceHeader);  // 240
    int traceDataSize = binaryHeader.samplesPerTrace * 4;
    fullTraceSize = traceHeaderSize + traceDataSize;
    totalTraces = (mmapFile.size() - 3600) / fullTraceSize;

    // Inicializamos los pares limite
    upperBound = std::make_pair(std::numeric_limits<int32_t>::lowest(),
                                std::numeric_limits<int32_t>::lowest());
    lowerBound = std::make_pair(std::numeric_limits<int32_t>::max(),
                                std::numeric_limits<int32_t>::max());

    // Construimos el indice
    buildSparseIndex();
  }
}

/// @brief Destructor
Segy::~Segy() {
  // No se necesita liberar memoria manualmente, ya que se utilizan
  // contenedores de STL
}

/// @brief Lee la traza en la posición
/// @param pos Índice de la traza a leer (comenzando en 0)
void Segy::readTrace(long int pos) {
  if (mmapFile.is_open()) {
    int samples = binaryHeader.samplesPerTrace;
    int traceHeaderSize = sizeof(SegyTraceHeader);
    int traceDataSize = samples * 4;
    const uint32_t* rawDataPtr;
    size_t offset;
    uint32_t rawSample;
    traceData.clear();
    offset = 3600 + (pos - 1) * (traceHeaderSize + traceDataSize);

    // Copiar el header de la traza desde memoria
    std::memcpy(&traceHeader, &mmapFile[offset], traceHeaderSize);
    traceHeader.fixEndianness();

    traceData.resize(samples);

    // Puntero  al inicio de los datos
    rawDataPtr =
        reinterpret_cast<const uint32_t*>(&mmapFile[offset + traceHeaderSize]);

    for (int i = 0; i < samples; ++i) {
      rawSample = reverseBits(rawDataPtr[i]);
      traceData[i] = (binaryHeader.dataFormat == 1)
                         ? ibmToIeee(rawSample)
                         : static_cast<double>(rawSample);
    }
  }
}

/// @brief Muestra por stdout el contenido del reel header
void Segy::showHeader() {
  for (const auto& line : reelHeader) {
    std::cout << line << std::endl;
  }
}
/// @brief Muestra la revisión (rev) del archivo SEGY
int Segy::getRev() {
  return (int)rev;
}

/// @brief Muestra por stdout los campos principales del Binary Header.
void Segy::showBinaryHeader() {
  std::cout << "Job ID: " << binaryHeader.jobId << std::endl;
  std::cout << "Line Number: " << binaryHeader.lineNumber << std::endl;
  std::cout << "Reel Number: " << binaryHeader.reelNumber << std::endl;
  std::cout << "Number of Traces per Ensemble: "
            << binaryHeader.numTracesPerEnsemble << std::endl;
  std::cout << "Number of Auxiliary Traces: " << binaryHeader.numAuxTraces
            << std::endl;
  std::cout << "Sample Interval (microseconds): " << binaryHeader.sampleInterval
            << std::endl;
  std::cout << "Field Sample Interval (microseconds): "
            << binaryHeader.fieldSampleInterval << std::endl;
  std::cout << "Samples per Trace: " << binaryHeader.samplesPerTrace
            << std::endl;
  std::cout << "Field Samples per Trace: " << binaryHeader.fieldSamplesPerTrace
            << std::endl;
  std::cout << "Data Format Code: " << binaryHeader.dataFormat << std::endl;
}

/// @brief Muestra por stdout algunos campos del header de la traza
void Segy::showTrace() {
  // Mostrar algunos campos del header de la traza
  std::cout << "Trace Sequence Line: " << traceHeader.traceSequenceLine
            << std::endl;
  std::cout << "Trace Sequence File: " << traceHeader.traceSequenceFile
            << std::endl;
  std::cout << "Field Record Number: " << traceHeader.fieldRecordNumber
            << std::endl;
  std::cout << "Number of Samples: " << traceHeader.numberOfSamples
            << std::endl;
  std::cout << "Sample Interval: " << traceHeader.sampleInterval << std::endl;
  std::cout << "Offset: " << traceHeader.offset << std::endl;
  std::cout << "Source X: " << traceHeader.sourceX << std::endl;
  std::cout << "Source Y: " << traceHeader.sourceY << std::endl;
  std::cout << "Group X: " << traceHeader.groupX << std::endl;
  std::cout << "Group Y: " << traceHeader.groupY << std::endl;

  // Mostrar los primeros valores de la traza
  int n = std::min(1000, (int)traceData.size());
  for (int i = 0; i < n; ++i) {
    std::cout << traceData[i] << " ";
  }
  std::cout << std::endl;
}

/// @brief Encuentra los limites de normalizacion para los datos de la traza
/// @param samplesPerTrace Numero de muestras por traza
/// @param dataOffset Offset de los datos de la traza
/// @param traceHeaderSize Tamaño de la cabecera de la traza
/// @param dataMin Referencia al valor mínimo de los datos
/// @param dataMax Referencia al valor máximo de los datos
void Segy::findLimitsNormalization(int samplesPerTrace,
                                   uint64_t dataOffset,
                                   int traceHeaderSize,
                                   double& globalMin,
                                   double& globalMax) {
  int traceDataSize = samplesPerTrace * 4;
  int fullTraceSize = traceHeaderSize + traceDataSize;
  int totalTraces = (mmapFile.size() - dataOffset) / fullTraceSize;

  unsigned int numThreads = std::thread::hardware_concurrency();
  std::vector<std::thread> threads;

  // Estructuras para guardar los resultados locales de cada hilo
  std::vector<double> localMins(numThreads, std::numeric_limits<double>::max());
  std::vector<double> localMaxs(numThreads,
                                std::numeric_limits<double>::lowest());

  auto worker = [&](int threadId, int startT, int endT) {
    double currentMin = std::numeric_limits<double>::max();
    double currentMax = std::numeric_limits<double>::lowest();

    for (int t = startT; t < endT; t++) {
      size_t traceOffset = dataOffset +
                           (static_cast<uint64_t>(t) * fullTraceSize) +
                           traceHeaderSize;
      const uint32_t* rawDataPtr =
          reinterpret_cast<const uint32_t*>(&mmapFile[traceOffset]);

      for (int s = 0; s < samplesPerTrace; s++) {
        uint32_t rawSample = reverseBits(rawDataPtr[s]);
        double val = (binaryHeader.dataFormat == 1) ? ibmToIeee(rawSample)
                                                    : (double)rawSample;

        if (val < currentMin)
          currentMin = val;
        if (val > currentMax)
          currentMax = val;
      }
    }
    localMins[threadId] = currentMin;
    localMaxs[threadId] = currentMax;
  };

  // Lanzar hilos
  int block = totalTraces / numThreads;
  for (unsigned int i = 0; i < numThreads; i++) {
    int start = i * block;
    int end = (i == numThreads - 1) ? totalTraces : (i + 1) * block;
    threads.emplace_back(worker, i, start, end);
  }

  // Esperamos que terminen todos los hilos
  for (auto& th : threads)
    th.join();

  // Reducción Final: Encontrar el min/max entre los resultados de los hilos
  globalMin = *std::min_element(localMins.begin(), localMins.end());
  globalMax = *std::max_element(localMaxs.begin(), localMaxs.end());

  // std::cout << "Límites encontrados en paralelo -> Min: " << globalMin
  //         << " Max: " << globalMax << std::endl;
}

/// @brief Normalizar un double y regresar un color rgb de gradientMap
/// @param sampleValue valor a normalizar y convertir a color
/// @param r referencia al componente rojo del color resultante
/// @param g referencia al componente verde del color resultante
/// @param b referencia al componente azul del color resultante
/// @param minValue valor mínimo de la escala
/// @param maxValue valor máximo de la escala
/// @param gm gradientMap a usar
void Segy::colorNormalize(double sampleValue,
                          unsigned char& r,
                          unsigned char& g,
                          unsigned char& b,
                          double minValue,
                          double maxValue,
                          int gm) {
  int i = 0;
  double norm;

  // Evitar división por cero
  if (maxValue != minValue) {
    norm = (sampleValue - minValue) / (maxValue - minValue);
    if (norm < 0.0)
      norm = 0.0;
    if (norm > 1.0)
      norm = 1.0;
    i = norm * (gradientMap.size() - 1);
  }

  r = std::get<0>((*(gradientMaps[gm]))[i]);
  g = std::get<1>((*(gradientMaps[gm]))[i]);
  b = std::get<2>((*(gradientMaps[gm]))[i]);
}

/// @brief Genera una imagen PPM a partir de todas las trazas del archivo.
/// @param outputName Nombre/ruta del archivo PPM de salida.
/// @param gm paleta de colores a usar
void Segy::generatedImg(const std::string& outputPPM, int gm) {
  if (!mmapFile.is_open())
    return;

  // Configuración de Geometría SEGY
  int samplesPerTrace = binaryHeader.samplesPerTrace;
  int traceHeaderSize = 240;
  int fullTraceSize = traceHeaderSize + (samplesPerTrace * 4);
  uint64_t dataOffset = 3600;
  int maxTracesPerImg = 5000;

  int totalTraces =
      static_cast<int>((mmapFile.size() - dataOffset) / fullTraceSize);
  double globalMin, globalMax;

  // Normalización global para mantener consistencia visual entre archivos
  findLimitsNormalization(samplesPerTrace, dataOffset, traceHeaderSize,
                          globalMin, globalMax);

  // Preparar nombres de archivo
  std::filesystem::path p(outputPPM);
  std::string baseName = p.stem().string();
  std::string extension = ".ppm";
  std::filesystem::path parentPath = p.parent_path();

  if (!parentPath.empty() || !std::filesystem::exists(parentPath) ||
      !std::filesystem::exists(parentPath / "img")) {
    std::filesystem::create_directories(parentPath / "img");
  }

  // Procesamiento por Lotes
  for (int startTrace = 0; startTrace < totalTraces;
       startTrace += maxTracesPerImg) {
    int currentBatchTraces =
        std::min(maxTracesPerImg, totalTraces - startTrace);
    int imgIndex = startTrace / maxTracesPerImg;

    // Construir nombre: ruta/nombre_0.ppm
    std::string currentFileName = (parentPath / "img" / baseName).string();
    if (totalTraces > maxTracesPerImg) {
      currentFileName += "_" + std::to_string(imgIndex);
    }
    currentFileName += extension;

    // Preparar archivo PPM actual
    std::string header = "P6\n" + std::to_string(currentBatchTraces) + " " +
                         std::to_string(samplesPerTrace) + "\n255\n";

    size_t pixelDataSize =
        static_cast<size_t>(currentBatchTraces) * samplesPerTrace * 3;
    size_t totalFileSize = header.size() + pixelDataSize;

    {
      // Crear archivo físico vacío del tamaño necesario
      std::ofstream ofs(currentFileName, std::ios::binary);
      if (!ofs)
        continue;
      ofs.seekp(totalFileSize - 1);
      ofs.write("", 1);
      ofs.close();
    }

    // Mapear archivo de salida actual
    std::error_code error;
    auto mmapOut =
        mio::make_mmap_sink(currentFileName, 0, mio::map_entire_file, error);
    if (error) {
      std::cerr << "Error en lote " << imgIndex << ": " << error.message()
                << std::endl;
      continue;
    }

    // Escribir cabecera
    std::copy(header.begin(), header.end(), mmapOut.begin());

    // Puntero donde empiezan los píxeles (justo después de la cabecera)
    unsigned char* pixelStartPtr =
        reinterpret_cast<unsigned char*>(mmapOut.data() + header.size());

    // Procesamiento Paralelo del Lote Actual
    unsigned int numThreads = std::thread::hardware_concurrency();
    std::vector<std::thread> threads;

    auto worker = [&](int tStartLocal, int tEndLocal) {
      for (int t = tStartLocal; t < tEndLocal; t++) {
        // El índice global de la traza en el archivo SEGY
        int globalT = startTrace + t;

        size_t inOffset = dataOffset +
                          (static_cast<uint64_t>(globalT) * fullTraceSize) +
                          traceHeaderSize;
        const uint32_t* rawIn =
            reinterpret_cast<const uint32_t*>(&mmapFile[inOffset]);

        for (int sample = 0; sample < samplesPerTrace; sample++) {
          uint32_t rawSample = reverseBits(rawIn[sample]);
          double val = (binaryHeader.dataFormat == 1) ? ibmToIeee(rawSample)
                                                      : (double)rawSample;

          unsigned char r, g, b;
          colorNormalize(val, r, g, b, globalMin, globalMax, gm);

          // Índice de salida relativo al ancho de la imagen actual
          size_t outIdx =
              (static_cast<size_t>(sample) * currentBatchTraces + t) * 3;
          pixelStartPtr[outIdx] = r;
          pixelStartPtr[outIdx + 1] = g;
          pixelStartPtr[outIdx + 2] = b;
        }
      }
    };

    // Lanzar hilos para el segmento actual
    int tracesPerThread = currentBatchTraces / numThreads;
    for (unsigned int i = 0; i < numThreads; i++) {
      int localStart = i * tracesPerThread;
      int localEnd = (i == numThreads - 1) ? currentBatchTraces
                                           : (i + 1) * tracesPerThread;

      if (localStart < localEnd)
        threads.emplace_back(worker, localStart, localEnd);
    }

    // Esperamos que terminen todos los hilos
    for (auto& th : threads)
      th.join();

    // Finalización del Lote
    mmapOut.unmap();  // Libera memoria y asegura escritura a disco antes de
                      // empezar la siguiente
  }
}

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

/// @brief Regresa el limite superior en X de las trazas
/// @return El valor máximo de la coordenada X entre todas las trazas indexadas.
int32_t Segy::getUpperLimitX() {
  return upperBound.first;
}

/// @brief Regresa el limite superior en Y de las trazas
/// @return El valor máximo de la coordenada Y entre todas las trazas indexadas.
int32_t Segy::getUpperLimitY() {
  return upperBound.second;
}

/// @brief Regresa el limite inferior en X de las trazas
/// @return El valor mínimo de la coordenada X entre todas las trazas indexadas.
int32_t Segy::getLowerLimitX() {
  return lowerBound.first;
}

/// @brief Regresa el limite inferior en Y de las trazas
/// @return El valor mínimo de la coordenada Y entre todas las trazas indexadas.
int32_t Segy::getLowerLimitY() {
  return lowerBound.second;
}

/// @brief Valida si una coordenada en X se encuentra entre los limites
/// @param targetX Coordenada X a validar
/// @return true si targetX está dentro de los límites definidos
bool Segy::isValidCoordinateX(int32_t targetX) {
  return (lowerBound.first <= targetX && targetX <= upperBound.first);
}

/// @brief Valida si una coordenada en Y se encuentra entre los limites
/// @param targetY Coordenada Y a validar
/// @return true si targetY está dentro de los límites definidos
bool Segy::isValidCoordinateY(int32_t targetY) {
  return (lowerBound.second <= targetY && targetY <= upperBound.second);
}

/// @brief Busca el índice de una traza dadas sus coordenadas (X,Y)
/// @param targetX Coordenada X de la traza
/// @param targetY coordenada Y de la traza
/// @return El índice de la traza o -1 si no se encuentra ninguna traza
long int Segy::findTraceByCoords(int32_t targetX, int32_t targetY) {
  if (!sparseCoordIndex.empty()) {
    // upper_bound encuentra el primer bloque estrictamente mayor
    auto it = sparseCoordIndex.upper_bound({targetX, targetY});
    int32_t x, y;
    size_t offset;
    // Retrocedemos uno para estar en el bloque donde deberia estar el dato
    if (it != sparseCoordIndex.begin())
      --it;

    size_t startTrace = it->second;
    size_t endTrace = std::min(startTrace + INDEX_STRIDE, totalTraces);

    // Escaneo lineal solo de los headers dentro del bloque de tamaño
    // INDEX_STRIDE
    for (size_t i = startTrace; i < endTrace; ++i) {
      offset = 3600 + (i * fullTraceSize);

      std::memcpy(&x, &mmapFile[offset + 72], sizeof(int32_t));
      std::memcpy(&y, &mmapFile[offset + 76], sizeof(int32_t));

      if (swapEndian(x) == targetX && swapEndian(y) == targetY) {
        return 1 + static_cast<long int>(i);
      }
    }
  }
  return -1;  // No encontrada
}

/// @brief Devuelve la amplitud de una traza en un tiempo en milisegundos
/// @param traceIndex Índice de la traza
/// @param timeMs Tiempo en milisegundos
/// @return La amplitud de la traza en el tiempo especificado.
double Segy::getSampleAtTime(long int traceIndex, double timeMs) {
  if (traceIndex < 0 || traceIndex >= totalTraces || !mmapFile.is_open())
    return 0.0;

  size_t traceOffset = 3600 + (traceIndex * fullTraceSize);

  // Leer desplazamiento (retraso) del tiempo de grabacion
  int16_t delay;
  std::memcpy(&delay, &mmapFile[traceOffset + 108], sizeof(int16_t));
  delay = swapEndian(delay);

  // Convertir intervalo de muestreo (microsegundos a milisegundos)
  double dtMs = binaryHeader.sampleInterval / 1000.0;

  // Calcular índice matemático de la muestra
  size_t sampleIdx = std::round((timeMs - delay) / dtMs);

  // Si el tiempo solicitado ocurre antes de empezar la grabación
  // o la lectura se va del arreglo de la traza, salimos
  if (timeMs < delay ||
      sampleIdx >= static_cast<size_t>(binaryHeader.samplesPerTrace))
    return 0.0;

  // Calcular el byte exacto donde vive esta muestra
  size_t traceHeaderSize = sizeof(SegyTraceHeader);
  size_t sampleOffset = traceOffset + traceHeaderSize + (sampleIdx * 4);

  uint32_t rawSample;
  std::memcpy(&rawSample, &mmapFile[sampleOffset], sizeof(uint32_t));
  rawSample = reverseBits(rawSample);

  // Decodificar y retornar
  return (binaryHeader.dataFormat == 1) ? ibmToIeee(rawSample)
                                        : static_cast<double>(rawSample);
}

/// @brief Reemplaza el archivo mapeado por newFile.
/// @param newFile Ruta del nuevo archivo SEGY.
void Segy::file(const std::string& newFile) {
  Segy temp(newFile);
  *this = std::move(temp);  // usa el operador de asignación por movimiento
}

#endif