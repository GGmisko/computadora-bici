# 🚴‍♂️ Computadora para Bicicleta con Display LED

## 🧠 Descripción

Este proyecto consiste en el diseño e implementación de una **computadora para bicicleta** utilizando un microcontrolador tipo Arduino, un registro de desplazamiento **74HC595** y un **display LED matricial**.

El sistema permite medir y visualizar información en tiempo real mediante el uso de un botón (pulsador), mostrando valores numéricos y texto dinámico en el display.

Este proyecto fue desarrollado en el marco de la asignatura **Diseño de Sistemas con Procesadores**, integrando conceptos de electrónica digital, programación embebida y manejo de hardware.

---

## ⚙️ Características

* 📟 Visualización en display LED matricial 8x8
* 🔄 Uso de máquina de estados para control de visualización
* ⏱️ Medición de tiempo usando `millis()`
* 🔢 Representación de números (0–9)
* 🔤 Representación de letras (M, I, S, K, O)
* 🔘 Interacción mediante pulsador
* ⚡ Control de display usando registro de desplazamiento 74HC595

---

## 🔌 Conexiones

| Componente    | Pin Arduino |
| ------------- | ----------- |
| SER (Data)    | 7           |
| RCLK (Latch)  | 8           |
| SRCLK (Clock) | 9           |
| Pulsador      | 10          |

---

## 🧮 Funcionamiento

El sistema funciona mediante una **máquina de estados**, la cual controla qué se muestra en el display en cada momento.

### Estados principales:

* `state_mil`, `state_cen`, `state_dec`, `state_uni`
  👉 Muestran los dígitos del tiempo

* `state_m`, `state_i`, `state_s`, `state_k`, `state_o`
  👉 Muestran texto en el display

---

### 🔄 Flujo general

1. Se presiona el pulsador
2. Se mide el tiempo usando `millis()`
3. Se descompone el número en dígitos
4. Cada dígito se muestra en el display
5. Se alterna con la visualización de texto ("MISKO")
6. El ciclo se repite

---

## 🧱 Estructura del código

* **Configuración de pines**
* **Definición de matriz de caracteres (`letras`)**
* **Máquina de estados (`enum State`)**
* **Función `setup()`**
* **Función `loop()`**
* **Uso de `shiftOut()` para enviar datos al display**

---

## 🔢 Representación gráfica

Los números y letras se almacenan como matrices binarias:

```c id="9u6v8c"
int letras[15][8] = {
  // Cada elemento representa una fila del display 8x8
};
```

Cada byte representa una fila del display LED.

---

## 🚀 Cómo usar

1. Conecta los componentes según la tabla
2. Carga el código en el Arduino
3. Presiona el pulsador
4. Observa la visualización en el display

---

## 📚 Conceptos aplicados

* Registros de desplazamiento
* Multiplexación de displays
* Máquinas de estado
* Programación en sistemas embebidos
* Manipulación de bits
* Temporización con `millis()`

---

## 🧪 Posibles mejoras

* 📏 Medición de velocidad de la bicicleta
* 📍 Sensor de distancia (rueda)
* 🔋 Optimización de consumo energético
* 📱 Interfaz con Bluetooth
* 🖥️ Display más grande o más resolución

---

## 👨‍💻 Autor

Jose Esteban Robayo - Ingenieria Mecatronica
Proyecto académico – Pontificia Universidad Javeriana

---

## 💡 Notas

* El sistema depende del correcto manejo de tiempos para la visualización
* La persistencia de visión permite ver imágenes estables en el display
* Es importante respetar las conexiones del 74HC595

---

## ✨ Agradecimientos

Proyecto realizado como parte del aprendizaje en sistemas embebidos y diseño digital 🚀
