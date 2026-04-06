#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include "./include/Decodificar.hpp"
#include "./include/Segy.hpp"

const char uiColor[16][30] = {
    "\033[0m",                  // Resetear color
    "\033[38;2;117;117;117m",   // 1 texto secundario rgba(117, 117, 117, 1)
    "\033[1;38;2;61;139;228m",  // 2 titulos rgba(61, 139, 228, 1)
    "\033[1;38;2;139;195;74m",  // 3 color de acento rgba(139, 195, 74, 1)
    "\033[38;2;255;235;59m",    // 4 advertencia rgb(211, 224, 31)
    "\033[38;2;244;54;117m",    // 5 error rgba(244, 54, 117, 1)
    "\033[38;2;255;99;71m",     // 6 advertencia o error rgba(255, 99, 71, 1)
    "\033[38;2;173;216;230m",   // 7 etiquetas rgba(173, 216, 230, 1)
    "\033[38;2;119;124;124m",   // 8 bordes o separadores rgba(119, 124, 124, 1)
    "\033[38;2;76;175;80m",     // 9 exito rgba(76, 175, 80, 1)
    "\033[1;38;2;61;196;90m",   // 10 hora rgba(61, 196, 90, 1)
    "\033[38;2;60;60;60m",      // 11 fondo de campo activo rgba(60, 60, 60, 1)
    "\033[1;38;2;56;144;173m",  // 12 numeros rgba(56, 144, 173, 1)
    "\033[1;38;2;70;173;56m",   // 13 chat rgba(70, 173, 56, 1)
    "\033[1;38;2;56;83;173m"    // 14 chat usuario rgba(56, 83, 173, 1)
};

void uiClear() {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
  printf("\033[H");
}

void waitForUser() {
  std::cout << "\n"
            << uiColor[7] << "Presione una tecla para continuar." << uiColor[0]
            << "\n";
  std::getchar();
}

// void openImage(const std::string& rutaImagen) {
//   std::string comando;
//
// #ifdef _WIN32
//  Comando para Windows
// comando = "start \"\" \"" + rutaImagen;
// #elif __linux__
//  Comando para Linux
//  comando = "xdg-open ./" + rutaImagen;
// #else
// #error "Sistema operativo no soportado"
// #endif

// Ejecuta el comando en la terminal
// int resultado = std::system(comando.c_str());

// if (resultado != 0)
// std::cerr << "Error al intentar abrir la imagen." << std::endl;
//}

int main() {
  int options;
  std::string filePath, imageName;
  Segy segyFile;
  long int traceNum;
  double timeMs, sample;
  int32_t targetX, targetY;
  int colorMapOption;

  do {
    uiClear();
    std::cout << uiColor[8]
              << "╭────────────────────────────────────────────────────────────"
                 "─────────────────────────╮\n";
    std::cout << "│                                   " << uiColor[2]
              << "SEG-Y Console" << uiColor[8]
              << "                                     │\n";
    std::cout << "├────┬───────────────────────────────────────────────────────"
                 "─────────────────────────┤\n";
    std::cout
        << "│ " << uiColor[12] << "00" << uiColor[8] << " │ " << uiColor[0]
        << "Salir del Programa" << uiColor[8]
        << "                                                             │\n";
    std::cout << "├────┼───────────────────────────────────────────────────────"
                 "─────────────────────────┤\n";
    std::cout << "│ " << uiColor[12] << "01" << uiColor[8] << " │ "
              << uiColor[0] << "Cargar SEG-Y" << uiColor[8]
              << "                                                             "
                 "      │\n";
    std::cout << "├────┼───────────────────────────────────────────────────────"
                 "─────────────────────────┤\n";
    std::cout
        << "│ " << uiColor[12] << "02" << uiColor[8] << " │ " << uiColor[0]
        << "Mostrar Cabecera" << uiColor[8]
        << "                                                               │\n";
    std::cout << "├────┼───────────────────────────────────────────────────────"
                 "─────────────────────────┤\n";
    std::cout
        << "│ " << uiColor[12] << "03" << uiColor[8] << " │ " << uiColor[0]
        << "Mostrar Binary Header" << uiColor[8]
        << "                                                          │\n";
    std::cout << "├────┼───────────────────────────────────────────────────────"
                 "─────────────────────────┤\n";
    std::cout << "│ " << uiColor[12] << "04" << uiColor[8] << " │ "
              << uiColor[0] << "Mostrar Version" << uiColor[8]
              << "                                                             "
                 "   │\n";
    std::cout << "├────┼───────────────────────────────────────────────────────"
                 "─────────────────────────┤\n";
    std::cout << "│ " << uiColor[12] << "05" << uiColor[8] << " │ "
              << uiColor[0] << "Acceder a traza por indice" << uiColor[8]
              << "                                                     │\n";
    std::cout << "├────┼───────────────────────────────────────────────────────"
                 "─────────────────────────┤\n";
    std::cout << "│ " << uiColor[12] << "06" << uiColor[8] << " │ "
              << uiColor[0] << "Generar Imagen" << uiColor[8]
              << "                                                             "
                 "    │\n";
    std::cout << "├────┼───────────────────────────────────────────────────────"
                 "─────────────────────────┤\n";
    std::cout << "│ " << uiColor[12] << "07" << uiColor[8] << " │ "
              << uiColor[0] << "Buscar trazas por coordenadas" << uiColor[8]
              << "                                                  │\n";
    std::cout << "├────┼───────────────────────────────────────────────────────"
                 "─────────────────────────┤\n";
    std::cout << "│ " << uiColor[12] << "08" << uiColor[8] << " │ "
              << uiColor[0] << "Buscar muestra (en una traza) por tiempo"
              << uiColor[8] << "                                       │\n";
    std::cout << "╰────┴───────────────────────────────────────────────────────"
                 "─────────────────────────╯\n";
    std::cout << "╭────────┬───────────────────────────────────────────────────"
                 "─────────────────────────╮\n";
    std::cout << "│" << uiColor[12] << " Opcion" << uiColor[8] << " │ "
              << uiColor[0] << "\033[s"
              << "                                                             "
                 "              "
              << uiColor[8] << "│\n";
    std::cout << "╰────────┴───────────────────────────────────────────────────"
                 "─────────────────────────╯\n";
    std::cout << "\033[u";  // cargar puntero anterior

    if (!(std::cin >> options))
      options = -1;

    switch (options) {
      case 0:  // cerrar progrma
        std::cout << uiColor[7] << "\nCerrando programa...\n\n";
        break;
      case 1:  // cargar archivo
        std::cout << "\n\n" << uiColor[8];
        std::cout << "╭───────────────┬────────────────────────────────────────"
                     "─────────────────────────────╮\n";
        std::cout << "│" << uiColor[12] << " Ingresar Ruta" << uiColor[8]
                  << " │ " << uiColor[0] << "\033[s"
                  << "                                                         "
                     "           "
                  << uiColor[8] << "│\n";
        std::cout << "╰───────────────┴────────────────────────────────────────"
                     "─────────────────────────────╯\n"
                  << uiColor[0];
        std::cout << "\033[u";
        // leer toda la linea de la ruta
        std::cin.ignore();
        std::getline(std::cin, filePath);
        std::cout << "╰───────────────┴────────────────────────────────────────"
                     "─────────────────────────────╯\n\n";
        std::cout << uiColor[5];
        segyFile.file(filePath);
        break;

      case 2:  // mostrar cabecera
        uiClear();
        segyFile.showHeader();
        std::getchar();

        break;

      case 3:  // mostrar binary header
        uiClear();
        segyFile.showBinaryHeader();
        std::getchar();
        break;

      case 4:  // mostrar version
        std::cout << "\n\nVersion: " << segyFile.getRev() << "\n";
        std::getchar();
        break;

      case 5:  // mostrar cabecera de traza
        std::cout << "\n\n" << uiColor[8];
        std::cout << "╭───────────────────────────┬────────────────────────────"
                     "────────────────────────────────╮\n";
        std::cout << "│" << uiColor[12] << " Ingresar Numero de Traza "
                  << uiColor[8] << " │ " << uiColor[0] << "\033[s"
                  << "                                                    "
                     "       "
                  << uiColor[8] << "│\n";
        std::cout << "╰───────────────────────────┴────────────────────────────"
                     "────────────────────────────────╯\n"
                  << uiColor[0];
        std::cout << "\033[u";

        if (!(std::cin >> traceNum)) {
          std::cout << "Entrada inválida.\n";
          std::cin.clear();
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        } else {
          segyFile.readTrace(traceNum);
          std::cout << "\n\n";
          uiClear();
          segyFile.showTrace();
          std::getchar();
        }
        break;

      case 6:  // generar imagen
        std::cout << "\n\n" << uiColor[8];
        std::cout << "╭────────────────────────────────────────────────┬───────"
                     "────────────────────────────────────╮\n";
        std::cout << "│" << uiColor[12]
                  << " Ingresar Nombre de Imagen (con extension .ppm)"
                  << uiColor[8] << " │ " << uiColor[0] << "\033[s"
                  << "                                          " << uiColor[8]
                  << "│\n";
        std::cout << "╰────────────────────────────────────────────────┴───────"
                     "────────────────────────────────────╯\n"
                  << uiColor[0];
        std::cout << "\033[u";
        std::cin.ignore();
        std::getline(std::cin, imageName);

        std::cout << "\n\n" << uiColor[8];
        std::cout << "╭───────────────────────────────────────────────────────"
                     "───────┬─────────────────────────────╮\n";
        std::cout
            << "│" << uiColor[12]
            << " Ingresar Paleta de Colores(0= morado , 1= verde , 2=naranja)"
            << uiColor[8] << uiColor[8] << " │ " << uiColor[0] << "\033[s"
            << "                            " << uiColor[8] << "│\n";
        std::cout << "╰───────────────────────────────────────────────────────"
                     "───────┴─────────────────────────────╯\n"
                  << uiColor[0];
        std::cout << "\033[u";
        if (!((std::cin >> colorMapOption) && (colorMapOption <= 2) &&
              (colorMapOption >= 0))) {
          std::cout << uiColor[5]
                    << "\n\nEntrada inválida (color por defecto escogido).\n"
                    << uiColor[0];
          std::cin.clear();
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
          colorMapOption = 0;
        }
        if (segyFile.getRev() == -1) {
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
          std::cout << uiColor[5]
                    << "\n\nNo se ha cargado un archivo SEGY válido.\n"
                    << uiColor[0];
        } else
          segyFile.generatedImg(imageName, colorMapOption);
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        // openImage(imageName);
        break;

      case 7:  // Buscar trazas por coordenadas
        std::cout << uiColor[7] << "\n\nEl par minimo permitido es: ("
                  << segyFile.getLowerLimitX() << ", "
                  << segyFile.getLowerLimitY() << ")\n"
                  << uiColor[0];
        std::cout << uiColor[7] << "El par maximo permitido es: ("
                  << segyFile.getUpperLimitX() << ", "
                  << segyFile.getUpperLimitY() << ")\n"
                  << uiColor[0];
        std::cout << "\n\n" << uiColor[8];
        std::cout << "╭───────────────────────────┬────────────────────────────"
                     "────────────────────────────────╮\n";
        std::cout << "│" << uiColor[12]
                  << " Ingresar coordenada en X:" << uiColor[8] << " │ "
                  << uiColor[0] << "\033[s"
                  << "                                                    "
                     "       "
                  << uiColor[8] << "│\n";
        std::cout << "╰───────────────────────────┴────────────────────────────"
                     "────────────────────────────────╯\n"
                  << uiColor[0];
        std::cout << "\033[u";
        if (!(std::cin >> targetX) || (!segyFile.isValidCoordinateX(targetX))) {
          std::cout << uiColor[5] << "\n\nEntrada inválida.\n" << uiColor[0];
          std::cin.clear();
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        } else {
          std::cout << "\n\n" << uiColor[8];
          std::cout
              << "╭───────────────────────────┬────────────────────────────"
                 "────────────────────────────────╮\n";
          std::cout << "│" << uiColor[12]
                    << " Ingresar coordenada en Y:" << uiColor[8] << " │ "
                    << uiColor[0] << "\033[s"
                    << "                                                    "
                       "       "
                    << uiColor[8] << "│\n";
          std::cout
              << "╰───────────────────────────┴────────────────────────────"
                 "────────────────────────────────╯\n"
              << uiColor[0];
          std::cout << "\033[u";
          std::cin >> targetY;
          traceNum = segyFile.findTraceByCoords(targetX, targetY);
          std::cout << "\n\n";
          if (traceNum == -1) {
            std::cout
                << "No se pudo encontrar una traza con esas coordenadas\n";
          } else {
            std::cout << "Indice: " << traceNum << '\n';
          }
          std::getchar();
        }
        break;

      case 8:  // Buscar muestra por tiempo
        std::cout << "\n\n" << uiColor[8];
        std::cout << "╭───────────────────────────┬────────────────────────────"
                     "────────────────────────────────╮\n";
        std::cout << "│" << uiColor[12] << " Ingresar Numero de Traza "
                  << uiColor[8] << " │ " << uiColor[0] << "\033[s"
                  << "                                                    "
                     "       "
                  << uiColor[8] << "│\n";
        std::cout << "╰───────────────────────────┴────────────────────────────"
                     "────────────────────────────────╯\n"
                  << uiColor[0];
        std::cout << "\033[u";

        if (!(std::cin >> traceNum)) {
          std::cout << "Entrada inválida.\n";
          std::cin.clear();
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        } else {
          std::cout << "\n\n" << uiColor[8];
          std::cout
              << "╭────────────────────────────┬────────────────────────────"
                 "────────────────────────────────╮\n";
          std::cout << "│" << uiColor[12]
                    << " Ingrese el tiempo (en ms):" << uiColor[8] << " │ "
                    << uiColor[0] << "\033[s"
                    << "                                                    "
                       "       "
                    << uiColor[8] << "│\n";
          std::cout
              << "╰────────────────────────────┴────────────────────────────"
                 "────────────────────────────────╯\n"
              << uiColor[0];
          std::cout << "\033[u";
          std::cin >> timeMs;
          sample = segyFile.getSampleAtTime(traceNum, timeMs);
          std::cout << "\n\n";
          std::cout << "Muestra: " << sample << '\n';
          std::getchar();
        }
        break;
      default:
        std::cout << "\n\nOpcion invalida.\n";
        // Limpiar buffer
        std::cin.clear();  // Limpia los indicadores de error
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                        '\n');  // Limpia el buffer
    }
    if (options != 0)
      waitForUser();
  } while (options != 0);

  return 0;
}
