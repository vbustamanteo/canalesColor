/**
 * @file main.cpp
 * @brief Separación de imágenes en sus tres canales de color (BGR) usando C++ y OpenCV.
 *
 * Basado en los ejemplos desarrollados en clase (lectura con cv::imread,
 * separación de canales con cv::split, visualización con cv::imshow y guardado
 * con cv::imwrite).
 *
 * Convención de nomenclatura: Notación húngara con identificadores en español.
 *   - mat : cv::Mat (matriz de imagen)
 *   - vec : std::vector (arreglo dinámico)
 *   - str : std::string (cadena de texto)
 *   - obj : objeto (por ejemplo std::filesystem::path)
 *   - st  : struct (estructura de datos)
 *   - i   : int (número entero)
 *   - d   : double (número decimal)
 *   - b   : bool (valor lógico verdadero/falso)
 *   - p   : puntero
 */

#include <filesystem>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/opencv.hpp>

namespace fs = std::filesystem;

/**
 * @brief Estructura que agrupa los metadatos de cada imagen a procesar.
 */
struct stConfiguracionImagen {
    std::string strNombreBase;   // Nombre identificador sin extensión (ej. "Formas")
    std::string strRutaArchivo;  // Ruta relativa al archivo .bmp
};

/**
 * @brief Muestra las ventanas de la imagen original y sus 3 canales en una cuadrícula 2x2.
 *
 * Cada canal separado por cv::split() es una matriz de 1 solo canal en escala de grises
 * (valores de 0 a 255):
 *   - Áreas claras / blancas (cercanas a 255): alta presencia o contribución de ese canal.
 *   - Áreas oscuras / negras (cercanas a 0): baja o nula presencia de ese canal.
 *
 * @param strNombreBase   Prefijo para el título de las ventanas.
 * @param matOriginal     Imagen original a color en formato BGR.
 * @param matCanalRojo    Matriz de 1 canal correspondiente al componente Rojo (R).
 * @param matCanalVerde   Matriz de 1 canal correspondiente al componente Verde (G).
 * @param matCanalAzul    Matriz de 1 canal correspondiente al componente Azul (B).
 */
void vMostrarVentanasCanales(
    const std::string& strNombreBase,
    const cv::Mat& matOriginal,
    const cv::Mat& matCanalRojo,
    const cv::Mat& matCanalVerde,
    const cv::Mat& matCanalAzul
) {
    // Títulos de las ventanas (en el mismo orden visual explicado en clase: Original, R, G, B)
    const std::string strTituloOriginal = strNombreBase + " - Imagen Original (BGR)";
    const std::string strTituloRojo     = strNombreBase + " - Canal Rojo (R)";
    const std::string strTituloVerde    = strNombreBase + " - Canal Verde (G)";
    const std::string strTituloAzul     = strNombreBase + " - Canal Azul (B)";

    // Dimensiones cómodas para visualizar 4 ventanas simultáneamente sin superposición
    const int iAnchoVentana = 640;
    const int iAltoVentana  = 360;

    // WINDOW_NORMAL permite redimensionar las ventanas aunque la imagen sea 1920x1080
    cv::namedWindow(strTituloOriginal, cv::WINDOW_NORMAL);
    cv::namedWindow(strTituloRojo, cv::WINDOW_NORMAL);
    cv::namedWindow(strTituloVerde, cv::WINDOW_NORMAL);
    cv::namedWindow(strTituloAzul, cv::WINDOW_NORMAL);

    cv::resizeWindow(strTituloOriginal, iAnchoVentana, iAltoVentana);
    cv::resizeWindow(strTituloRojo, iAnchoVentana, iAltoVentana);
    cv::resizeWindow(strTituloVerde, iAnchoVentana, iAltoVentana);
    cv::resizeWindow(strTituloAzul, iAnchoVentana, iAltoVentana);

    // Ubicar en cuadrícula 2x2 en el escritorio
    cv::moveWindow(strTituloOriginal, 40, 40);
    cv::moveWindow(strTituloRojo,     700, 40);
    cv::moveWindow(strTituloVerde,    40, 440);
    cv::moveWindow(strTituloAzul,     700, 440);

    // Mostrar la imagen original y cada canal en escala de grises
    cv::imshow(strTituloOriginal, matOriginal);
    cv::imshow(strTituloRojo, matCanalRojo);
    cv::imshow(strTituloVerde, matCanalVerde);
    cv::imshow(strTituloAzul, matCanalAzul);

    std::cout << "  -> Mostrando ventanas para '" << strNombreBase
              << "'. Presiona cualquier tecla en una ventana para continuar..." << std::endl;

    // Esperar indefinidamente hasta que el usuario presione una tecla (igual que en clase)
    cv::waitKey(0);

    // Cerrar las ventanas abiertas antes de pasar a la siguiente imagen
    cv::destroyAllWindows();
}

/**
 * @brief Lee una imagen, la divide en sus tres canales BGR, guarda los resultados y opcionalmente los muestra.
 *
 * @param stImagen          Estructura con nombre base y ruta de entrada.
 * @param strCarpetaSalida  Carpeta donde se guardarán las imágenes de cada canal.
 * @param bMostrarVentanas  Si es true, abre ventanas gráficas con cv::imshow().
 * @return true si el procesamiento y guardado fueron exitosos; false en caso de error.
 */
bool bProcesarImagenPorCanales(
    const stConfiguracionImagen& stImagen,
    const std::string& strCarpetaSalida,
    bool bMostrarVentanas
) {
    // 1. Lectura de la imagen a color usando cv::IMREAD_COLOR (3 canales, 8 bits, orden BGR)
    cv::Mat matImagenOriginal = cv::imread(stImagen.strRutaArchivo, cv::IMREAD_COLOR);

    // Verificar siempre que la imagen se haya cargado correctamente (buena práctica indicada en clase)
    if (matImagenOriginal.empty()) {
        std::cerr << "[ERROR] No se pudo abrir la imagen: " << stImagen.strRutaArchivo << std::endl;
        return false;
    }

    const int iAnchoImagen   = matImagenOriginal.cols;
    const int iAltoImagen    = matImagenOriginal.rows;
    const int iTotalCanales  = matImagenOriginal.channels();

    std::cout << "\n============================================================" << std::endl;
    std::cout << "Procesando imagen : " << stImagen.strRutaArchivo << std::endl;
    std::cout << "Resolución        : " << iAnchoImagen << " x " << iAltoImagen << " píxeles" << std::endl;
    std::cout << "Canales detectados: " << iTotalCanales << " (orden BGR de OpenCV)" << std::endl;

    if (iTotalCanales != 3) {
        std::cerr << "[ERROR] Se esperaban 3 canales de color, pero la imagen tiene "
                  << iTotalCanales << "." << std::endl;
        return false;
    }

    // 2. Separación de canales con cv::split()
    // OpenCV almacena las imágenes a color en orden BGR (NO RGB):
    //   vecCanalesColor[0] -> Canal Azul  (Blue)
    //   vecCanalesColor[1] -> Canal Verde (Green)
    //   vecCanalesColor[2] -> Canal Rojo  (Red)
    std::vector<cv::Mat> vecCanalesColor;
    cv::split(matImagenOriginal, vecCanalesColor);

    cv::Mat matCanalAzul  = vecCanalesColor[0];
    cv::Mat matCanalVerde = vecCanalesColor[1];
    cv::Mat matCanalRojo  = vecCanalesColor[2];

    // Calcular intensidad promedio de cada canal (0 = completamente negro, 255 = completamente blanco)
    const double dPromedioRojo  = cv::mean(matCanalRojo)[0];
    const double dPromedioVerde = cv::mean(matCanalVerde)[0];
    const double dPromedioAzul  = cv::mean(matCanalAzul)[0];

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Intensidad media  : Rojo=" << dPromedioRojo
              << " | Verde=" << dPromedioVerde
              << " | Azul=" << dPromedioAzul << " (rango 0-255)" << std::endl;

    // 3. Guardado de cada canal en disco (PNG sin pérdida para análisis e informe)
    const std::string strRutaSalidaRojo  = strCarpetaSalida + "/" + stImagen.strNombreBase + "_canal_rojo.png";
    const std::string strRutaSalidaVerde = strCarpetaSalida + "/" + stImagen.strNombreBase + "_canal_verde.png";
    const std::string strRutaSalidaAzul  = strCarpetaSalida + "/" + stImagen.strNombreBase + "_canal_azul.png";

    const bool bGuardadoRojo  = cv::imwrite(strRutaSalidaRojo, matCanalRojo);
    const bool bGuardadoVerde = cv::imwrite(strRutaSalidaVerde, matCanalVerde);
    const bool bGuardadoAzul  = cv::imwrite(strRutaSalidaAzul, matCanalAzul);

    if (!bGuardadoRojo || !bGuardadoVerde || !bGuardadoAzul) {
        std::cerr << "[ERROR] Falló el guardado de uno o más canales en " << strCarpetaSalida << std::endl;
        return false;
    }

    std::cout << "Archivos guardados:" << std::endl;
    std::cout << "  - " << strRutaSalidaRojo  << std::endl;
    std::cout << "  - " << strRutaSalidaVerde << std::endl;
    std::cout << "  - " << strRutaSalidaAzul  << std::endl;

    // 4. Visualización interactiva (si no se pasó el argumento --sin-ventana)
    if (bMostrarVentanas) {
        vMostrarVentanasCanales(
            stImagen.strNombreBase,
            matImagenOriginal,
            matCanalRojo,
            matCanalVerde,
            matCanalAzul
        );
    }

    return true;
}

int main(int iCantidadArgumentos, char** pArgumentos) {
    // Por defecto se abren ventanas gráficas igual que en los ejemplos de clase.
    // Se permite pasar "--sin-ventana" para ejecutar en modo consola/servidor sin GUI.
    bool bMostrarVentanas = true;

    for (int iIndiceArg = 1; iIndiceArg < iCantidadArgumentos; ++iIndiceArg) {
        const std::string strArgumento(pArgumentos[iIndiceArg]);
        if (strArgumento == "--sin-ventana") {
            bMostrarVentanas = false;
        }
    }

    std::cout << "OpenCV versión: " << CV_VERSION << std::endl;

    // Carpeta donde se almacenarán las imágenes resultantes de cada canal
    const std::string strCarpetaSalida = "resultados";
    const fs::path objRutaSalida(strCarpetaSalida);

    if (!fs::exists(objRutaSalida)) {
        fs::create_directories(objRutaSalida);
    }

    // Lista de imágenes solicitadas en la tarea
    const std::vector<stConfiguracionImagen> vecListaImagenes = {
        {"Formas",   "datos/Formas.bmp"},
        {"Formas_2", "datos/Formas_2.bmp"}
    };

    bool bTodoExitoso = true;

    // Recorrer y dividir cada imagen en sus tres canales de color
    for (const stConfiguracionImagen& stImagenActual : vecListaImagenes) {
        const bool bExitoActual = bProcesarImagenPorCanales(
            stImagenActual,
            strCarpetaSalida,
            bMostrarVentanas
        );
        if (!bExitoActual) {
            bTodoExitoso = false;
        }
    }

    if (!bTodoExitoso) {
        std::cerr << "\nEl proceso finalizó con errores." << std::endl;
        return 1;
    }

    std::cout << "\nProceso completado correctamente. Todos los canales fueron generados en '"
              << strCarpetaSalida << "/'." << std::endl;
    return 0;
}
