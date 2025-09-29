#include <opencv2/opencv.hpp>
#include <iostream>

int main()
{
    cv::Mat imgLeft = cv::imread("images/tsukuba-l.png", cv::IMREAD_GRAYSCALE); // Usamos 'l' como izquierda
    cv::Mat imgRight = cv::imread("images/tsukuba-r.png", cv::IMREAD_GRAYSCALE); // Usamos 'r' como derecha

    if (imgLeft.empty() || imgRight.empty())
    {
        std::cerr << "Error: No se pudieron cargar las imágenes. Verifique los archivos." << std::endl;
        return -1;
    }
    
    // Convertir las imágenes de entrada a 8 bits (CV_8U) si no lo son, para la concatenación
    // Aunque ya son escala de grises, es buena práctica para asegurar compatibilidad con la disparidad 8U.
    cv::Mat imgLeft8U, imgRight8U;
    imgLeft.convertTo(imgLeft8U, CV_8U);
    imgRight.convertTo(imgRight8U, CV_8U);
    
    // 2. Crear objeto StereoBM y parámetros
    int numDisparities = 64; 
    int blockSize = 13;      
    cv::Ptr<cv::StereoBM> stereo = cv::StereoBM::create(numDisparities, blockSize);

 
    stereo->setTextureThreshold(10); // Ajuste para mejorar resultados en áreas con poca textura
    stereo->setUniquenessRatio(20); // Ajuste para mejorar la calidad de la disparidad
    stereo->setSpeckleWindowSize(200); // Ajuste para eliminar ruido
    stereo->setSpeckleRange(32); // Ajuste para eliminar ruido

    // 3. Calcular mapa de disparidad
    cv::Mat disparity16S; 
    stereo->compute(imgLeft, imgRight, disparity16S);

    // 4. Normalizar para visualización (Escalado correcto)
    cv::Mat disparity8U;
    cv::Mat disparityFloat;
    disparity16S.convertTo(disparityFloat, CV_32F, 1.0 / 16.0); 
    cv::normalize(disparityFloat, disparity8U, 0, 255, cv::NORM_MINMAX, CV_8U);


    // 5. Concatenación de imágenes (Equivalente a subplots)
    
    // Matriz para almacenar las dos imágenes originales
    cv::Mat originalPair;
    cv::hconcat(imgLeft8U, imgRight8U, originalPair); // Concatenar Izquierda y Derecha

    
    // Matriz final para las tres imágenes
    cv::Mat finalDisplay;
    // Concatenar el par original con el mapa de disparidad
    cv::hconcat(originalPair, disparity8U, finalDisplay);

    
    // 6. Mostrar la imagen combinada
    cv::imshow("Imagen Izquierda | Imagen Derecha | Mapa de Disparidad", finalDisplay);
    cv::waitKey(0);

    return 0;
}