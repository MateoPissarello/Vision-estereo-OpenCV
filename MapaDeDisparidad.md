# Mapa de Disparidad con OpenCV (C++)

## Introducción

En OpenCV con C++ la clase que es utilizada para calcular la correspondencia usando el algoritmo de _block matching_ es llamada `cv::StereoBM` y recibe dos parámetros principales: un `int numDisparities` y un `int blockSize`.

Esta clase implementa un algoritmo de coincidencia de bloques (_block matching_) para la correspondencia estéreo, el cual se utiliza para calcular mapas de disparidad a partir de pares de imágenes estéreo. Proporciona métodos para ajustar con precisión parámetros como el pre-filtrado, los umbrales de textura, las proporciones de singularidad (_uniqueness ratios_) y las regiones de interés (ROIs) para optimizar el rendimiento y la precisión.

---

## Parámetros Principales

- **`numDisparities`**: El rango de búsqueda de disparidad. Para cada píxel, el algoritmo encontrará la mejor disparidad desde 0 (la disparidad mínima por defecto) hasta `numDisparities`. El rango de búsqueda puede ser desplazado cambiando la disparidad mínima.
- **`blockSize`**: El tamaño lineal de los bloques comparados por el algoritmo. El tamaño debe ser impar (ya que el bloque está centrado en el píxel actual). Un tamaño de bloque mayor implica un mapa de disparidad más suave, aunque menos preciso. Un tamaño de bloque menor da un mapa de disparidad más detallado, pero existe una mayor probabilidad de que el algoritmo encuentre una correspondencia errónea.

### Impacto de estos parámetros en el mapa de disparidad

| Parámetro            | Valor Bajo (Ej. 16 o 5)                                                                                                               | Valor Alto (Ej. 128 o 21)                                                                                                                              | Regla Clave                                                              |
| :------------------- | :------------------------------------------------------------------------------------------------------------------------------------ | :----------------------------------------------------------------------------------------------------------------------------------------------------- | :----------------------------------------------------------------------- |
| **`numDisparities`** | **Rango de Búsqueda Estrecho**                                                                                                        | **Rango de Búsqueda Amplio**                                                                                                                           | Debe ser **múltiplo de 16**.                                             |
| Afecta a:            | **Objetos Cercanos:** Los objetos muy próximos a la cámara (que tienen mucha disparidad) aparecen como **agujeros negros/inválidos**. | **Objetos Cercanos:** Captura objetos **muy cercanos** con mayor precisión, ya que el algoritmo tiene un rango más amplio para buscar la coincidencia. | Debe ser **mayor que la disparidad real máxima** del objeto más cercano. |
| Rendimiento:         | **Rápido.** Menos comparaciones por píxel.                                                                                            | **Lento.** Más comparaciones por píxel (el tiempo aumenta linealmente).                                                                                | Para empezar, usa **64** o **128**.                                      |
| **`blockSize`**      | **Ventana de Coincidencia Pequeña**                                                                                                   | **Ventana de Coincidencia Grande**                                                                                                                     | Debe ser un **número impar**.                                            |
| Afecta a:            | **Detalle:** Captura **detalles finos** y mantiene bordes más nítidos.                                                                | **Detalle:** Produce un mapa **más suave** (menos ruido), pero los bordes son **borrosos**.                                                            | El rango típico es de **5 a 25**.                                        |
| Robustez:            | **Baja.** Es sensible al ruido. Falla en áreas con **poca textura**.                                                                  | **Alta.** Es robusto al ruido y funciona mejor en áreas con **textura pobre** (como paredes lisas).                                                    | Para empezar, usa **9**, **11**, o **15**.                               |

---

## Resumen de la Relación Clave

- **Disparidad (Profundidad):** Controlada por `numDisparities`. Aumenta para ver objetos más cercanos.
- **Detalle vs. Ruido (Calidad):** Controlado por `blockSize`. Redúcelo para más detalle; auméntalo para menos ruido.

---
