#ifndef DECODIFICAR_HPP
#define DECODIFICAR_HPP

#include <cstdint>
#include <cstring>
#include <iostream>

// Tabla de conversión EBCDIC a ASCII (ISO 8859-1)
const unsigned char e2a[256] = {
    0,   1,   2,   3,   156, 9,   134, 127, 151, 141, 142, 11,  12,  13,  14,
    15,  16,  17,  18,  19,  157, 133, 8,   135, 24,  25,  146, 143, 28,  29,
    30,  31,  32, 129, 130, 131, 132, 10,  23,  27,  136, 137, 138, 139, 140,
    5,   6,   7,   144, 145, 22,  147, 148, 149, 150, 4,   152, 153, 154, 155,
    20,  21,  158, 26,  32,  160, 161, 162, 163, 164, 165, 166, 167, 168, 91,
    46,  60,  40,  43,  33,  38,  169, 170, 171, 172, 173, 174, 175, 176, 177,
    93,  36,  42,  41,  59,  94,  45,  47,  178, 179, 180, 181, 182, 183, 184,
    185, 124, 44,  37,  95,  62,  63,  186, 187, 188, 189, 190, 191, 192, 193,
    194, 96,  58,  35,  64,  39,  61,  34,  195, 97,  98,  99,  100, 101, 102,
    103, 104, 105, 196, 197, 198, 199, 200, 201, 202, 106, 107, 108, 109, 110,
    111, 112, 113, 114, 203, 204, 205, 206, 207, 208, 209, 126, 115, 116, 117,
    118, 119, 120, 121, 122, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219,
    220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 123, 65,  66,
    67,  68,  69,  70,  71,  72,  73,  232, 233, 234, 235, 236, 237, 125, 74,
    75,  76,  77,  78,  79,  80,  81,  82,  238, 239, 240, 241, 242, 243, 92,
    159, 83,  84,  85,  86,  87,  88,  89,  90,  244, 245, 246, 247, 248, 249,
    48,  49,  50,  51,  52,  53,  54,  55,  56,  57,  250, 251, 252, 253, 254,
    255};

/// @brief Descodifica el texto EBCDIC a ASCII.
/// @param texto El texto en formato EBCDIC
/// @return El texto descodificado en formato ASCII
char ebcdicToAscii(unsigned char byte) {
  return e2a[(int)(byte)];  // Convertir a ASCII usando la tabla de conversión
}

template <typename data>
/// @brief Transformar de big Endian a little endian y viceversa
/// @param value valor a cambiar
/// @return valor transformado en Little Endian/Big Endian
data swapEndian(data value) {
  return std::byteswap(value);  // Convertir de big-endian a little-endian
}

/// @brief Transformar de big Endian a little endian y viceversa
/// @param value valor a cambiar
/// @return valor transformado en Little Endian/Big Endian
uint32_t reverseBits(uint32_t value) {
  uint32_t result = 0;
  for (int i = 0; i < 32; i++) {
    result |= (((value >> i) & 1) << (31 - i));
  }
  return result;
}

/// @brief Convierte un número flotante de formato IBM a IEEE 754.
/// @param ibm Número flotante en formato IBM (32 bits)
/// @return Número flotante en formato IEEE 754 (64 bits)
double ibmToIeee(uint32_t ibm) {
  if (ibm == 0)
    return 0.0;

  double result;
  uint32_t sgn;
  int32_t exp;
  uint32_t frc;
  int32_t ieeeExp;
  uint64_t frc64;
  uint64_t resSgn;
  uint64_t resExp;
  uint64_t resFrc;
  uint64_t ieee64;

  // Extraer componentes del IBM (32 bits)
  sgn = ibm & 0x80000000;
  exp = (ibm & 0x7f000000) >> 24;
  frc = ibm & 0x00ffffff;

  // Convertir exponente base 16 a base 2
  ieeeExp = (exp - 64) * 4;

  // Normalización
  frc64 = static_cast<uint64_t>(frc);
  if (frc64 != 0) {
    while (!(frc64 & 0x00800000)) {  // Mientras el bit 24 sea 0
      frc64 <<= 1;
      ieeeExp--;
    }
  }

  // Ajuste al Bias de Double
  ieeeExp += 1022;

  // Reensamblar en 64 bits
  resSgn = static_cast<uint64_t>(sgn) << 32;
  resExp = static_cast<uint64_t>(ieeeExp) << 52;
  resFrc = (frc64 & 0x007fffff) << 29;
  ieee64 = resSgn | resExp | resFrc;

  std::memcpy(&result, &ieee64, sizeof(double));
  return result;
}
#endif