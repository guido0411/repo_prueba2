<img width="762" height="292" alt="image"  src="img\logo_fiuba_mejor.png"/>

# TDSE_TF_3-06: Jarra Eléctrica Inteligente

**FIUBA - Facultad de Ingeniería UBA** **86.65 Sistemas Embebidos** - Trabajo Práctico Final  
**2do Cuatrimestre 2025**

**Autores:**
- Pauletich Matías (110892)
- Pedranti Guido (111795)
- Rivera Salvador (111091)

## *Resumen*
El presente trabajo consiste en el desarrollo de una jarra eléctrica inteligente con control de temperatura, conectividad Bluetooth y capacidad de programación horaria.

 El sistema permite al usuario seleccionar modos predeterminados (Mate a 80°C, Té a 90°C o Personalizado) o definir una temperatura personalizada entre 60°C y 95°C. 

El control de calentamiento se gestiona en tiempo real considerando la temperatura medida, la presencia de agua y la seguridad del sistema.
# Índice

0. [Registro de versiones](#registro-de-versiones)

1. [Introducción general](#introducción-general)
   - [1.1 Objetivos](#11-objetivos)
   - [1.2 Análisis de mercado](#12-análisis-de-mercado)

2. [Introducción específica](#introducción-específica)
   - [2.1 Requisitos del proyecto](#21-requisitos-del-proyecto)
   - [2.2 Caso de uso](#22-caso-de-uso)
 
   - [2.3 Elementos de hardware](#23-elementos-de-hardware)
      - [2.3.1 Unidad de control](#231-unidad-de-control)
      - [2.3.2 Sensor de temperatura](#232-sensor-de-temperatura)
      - [2.3.3 Comunicación Bluetooth](#233-comunicación-bluetooth)
      - [2.3.4 Alimentación](#234-alimentación)
      - [2.3.5 Construcción y montaje](#235-construcción-y-montaje)

3. [Diseño e implementación](#diseño-e-implementación)
   - [3.1 Esquema eléctrico y conexión de placas](#31-esquema-eléctrico-y-conexión-de-placas)
   - [3.2 Descripción del esquema eléctrico](#32-descripción-del-esquema-eléctrico)
   - [3.3 Descripción del comportamiento](#33-descripción-del-comportamiento)
   - [3.4 Firmware](#34-firmware)
      - [3.4.1 Task Sensor](#341-task-sensor)
      - [3.4.2 Task System](#342-task-system)
      - [3.4.3 Task Actuator](#343-task-actuator)
      - [3.4.4 Task Button](#344-task-button)
      - [3.4.5 Task Memory](#345-task-memory)
      - [3.4.6 Task UART](#346-task-uart)

4. [Ensayos y resultados](#4-ensayos-y-resultados)
   - [4.1 Medición y análisis de consumo](#41-medición-y-análisis-de-consumo)
   - [4.2 Medición y análisis de tiempos de ejecución (WCET)](#42-medición-y-análisis-de-tiempos-de-ejecución-wcet)
   - [4.3 Cálculo del factor de uso (U) de la CPU](#43-cálculo-del-factor-de-uso-u-de-la-cpu)
   - [4.4 Cumplimiento de requisitos](#44-cumplimiento-de-requisitos)
   - [4.5 Console y Build Analyzer](#46-console-y-build-analyzer)

5. [Conclusiones](#conclusiones)
   - [5.1 Resultados obtenidos](#51-resultados-obtenidos)
   - [5.2 Próximos pasos](#52-próximos-pasos)

6. [Uso de la IA](#6-uso-de-la-ia)

# **Registro de versiones**

| Revisión | Cambios realizados | fecha
| :---- | :---- | :---- |
| 2.0   | Creación del documento | 18/07/2026



# **Introducción general** 
## 1.1 Objetivos


El objetivo de este trabajo práctico es desarrollar una jarra eléctrica inteligente para el calentamiento de agua. Esta debe ser confiable y práctica para el usuario, que logre satisfacer las necesidades mínimas de una herramienta del estilo.

## 1.2 Análisis de mercado

Se comprende que este es un mercado saturado, ya que existen numerosas alternativas comerciales que poseen las mismas prestaciones, tanto versiones simples, como la [AtmaPE0821N](Atma.com.ar), así como versiones más complejas, [Stagg EKG](https://fellowproducts.com/products/stagg-ekg-electric-pour-over-kettle).

Estas jarras cumplen con la función básica de llevar el agua que se les es depositada a una temperatura elevada. Sin embargo presentan limitaciones al momento de configurar una temperatura específica y requieren de un estado de atención constante.

Otras opciones un poco más avanzadas tecnológicamente son las [Xiaomi Mi Smart Kettle](https://www.mi.com/es/product/mi-smart-kettle-pro/) y la [Fellow Stagg EKG Pro (Studio Edition)](https://fellowproducts.com/products/stagg-ekg-electric-pour-over-kettle?variant=45391756918884). Estas alternativas exceden en capacidad a las anteriormente mencionadas pero siguen sin contar con la posibilidad de acceso remoto a ellas, requeriendo atención y cercanía para su uso.

Es por ello que se propone desarrollar un producto que solucione los problemas mencionados, implementando un sistema bluetooth para el manejo por dispositivo móvil de la misma.

# Introducción específica
## 2.1 Requisitos del proyecto

En la Tabla 2.1 se detallan los principales requisitos funcionales del sistema:

| Grupo | ID | Descripción |
| :---- | :---- | :---- |
| Indicadores | 1.1 | El sistema contará con LEDs para indicar el modo |
| Sensores | 2.1 | El sistema contará con un thermosensor para verificar la temperatura del agua |
|  | 1.2 | El sistema contará con un buzzer para indicar que terminó de calentar |
||2.2| El sistema contará con un indicador para evitar que el usuario ingrese comandos inválidos
| Comunicación Bluetooth | 3.1 | El sistema se comunicará mediante Bluetooth con la aplicación |
| | 3.2 | El sistema deberá comunicarle las distintas opciones al usuario |
| Aplicación | 4.1| La aplicación le permite al usuario elegir entre tres modos: MATE - TE - PERSONALIZADO
|| 4.2 | La aplicación le permitirá al usuario elegir una temperatura personalizada (60-95°C) |
| Memoria | 5.1 | El sistema almacenará en memoria el último estado de la jarra (última temperatura utilizada) |
||5.2| El sistema es capaz de guardar configuraciones preestablecidas por el usuario
<p align="center"><em>Tabla 2.1: Requisitos del trabajo</em></p> 

## 2.2 Caso de uso

A continuación en la tabla 2.2 se especifica un caso de uso.



| Elemento | Definición |
| :---- | :---- |
| Disparador | Se quiere calentar agua para TE |
| Precondiciones | El sistema está encendido. La jarra se encuentra en la base y está llena con agua. El sistema se encuentra en modo té |
| Flujo principal | El usuario elige el modo té. El sistema se encuentra encendido y la jarra se encuentra en la base y con la cantidad necesaria de agua. Un led verifica que el sistema se encuentra en modo té. Se acciona el dispositivo. Una vez finalizado, la aplicación envía una notificación de que la jarra termino de calentar. El usuario desconecta la jarra una vez finalizado el uso|
| Flujos alternativos | a. El usuario quiere iniciar el sistema pero no cargó la jarra con agua, el buzzer inidicará que la acción no es posible.  b.El usuario deja encendido y por ende enchufado el sistema, la aplicación le envía una notificación indicando que se apagará el sistema y se cortará el suministro de energía |

<p align="center"><em>Tabla 2.2: El usuario quiere calentar agua para un té</em></p>

## 2.3 Elementos de hardware:

### 2.3.1 Unidad de Control

Se utiliza la placa STM32NUCLEO-F103RB (ARM Cortex-M3 @ 72 MHz). Su elección se basa en la disponibilidad de periféricos de alta precisión (ADC de 12 bits) y timers avanzados para la gestión del scheduler cooperativo.

<p align="center">
<img width="400" alt="Placa STM32" src="img\image-3.png" />
</p>
<p align="center"><em>Figura 2.1: Placa STM32NUCLEO-F103RB</em></p>

### 2.3.2 Sensor de Temperatura

Se utiliza un termistor NTC de 10k$\Omega$ (8k$\Omega$ medidos a temperatura ambiente). Para la adquisición, se implementó un divisor de tensión con dos resistencias de 4k7$\Omega$ en paralelo, lo que estabiliza la impedancia de entrada al ADC y optimiza la resolución en el rango de trabajo (60°C - 95°C).

<p align="center">
<img width="400" alt="Sensor NTC" src="img\image-4.png" />
</p>
<p align="center"><em>Figura 2.2: Sensor Temperatura NTC 10k</em></p>


## 2.3.3 Comunicación Bluetooth

Se implementa la conectividad inalámbrica mediante un módulo HM-10 configurado a 9600 bps. Este módulo se vincula a la USART1 (PA9/PA10) del microcontrolador para la transmisión de telemetría en tiempo real.

<p align="center">
<img width="400" alt="Modulo HC-05" src="img\image-7.png" />
</p>
<p align="center"><em>Figura 2.3: Módulo Bluetooth HM-10</em></p>

## 2.3.4 Alimentación

El sistema cuenta con alimentación independiente para mitigar ruidos de conmutación:

- **Lógica:** 3.3V regulados internamente por la placa Nucleo (alimentada vía USB).


## 2.3.5 Construcción y Montaje

Siguiendo las pautas de la cátedra para sistemas de misión crítica, se eliminó el uso de protoboards. El circuito se montó sobre una placa experimental perforada utilizando alambre telefónico soldado, garantizando conexiones permanentes y resistentes a las vibraciones.

<p align="center">
<img width="400" alt="Placa Experimental" src="img\image-8.jpg" />
</p>
<p align="center"><em>Figura 2.4: Montaje final sobre placa experimental perforada</em></p>


# Diseño e implementación 
## 3.1 Esquema eléctrico y conexión de placas

<p align="center">
<img width="400" alt="Esq electrico" src="img\esquema_electrico.png" />
</p>
<p align="center"><em>Figura 3.1: Esquema eléctrico </em></p>

## 3.2 Descripción del esquema eléctrico

Para la relización de este esquema se utilizó Kicad así como también un template de la placa NUCLEO que provee la misma aplicación. A continuación se presenta una tabla con las conexiones realizadas:
|Módulo| Pin NUCLEO |  |Descripción|
|---|--------|--------|---|
|Sensor| PA0 |ADC IN| Sensor NTC |
|Actuador| PB8|GPIO Output | Led Rojo|
|| PB9|GPIO Output | Led Verde|
||PB6 |GPIO Output|Led Amarillo|
||PA8 |PWM| Buzzer|
|| PA9 |GPIO Output| Botón|
|HM10| PA2 |USART TX|Rx del módulo |
|| PA3 | USART RX| Tx del módulo|


<p align="center"><em>Tabla 3.1: Conexiones de la placa NUCLEO</em></p>

Cabe recalcar que todos los módulos se encuentran referenciados bajo la misma GND provista por la placa NUCLEO. En el caso del módulo HM10 así como también el divisor resistivo del sensor, se encuentran alimentados con los 3.3V, también provistos por las placa.


## 3.3 Descripción del comportamiento

Como se puede ver en la figura 3.2 el circuito está compuesto por 3 módulos principales. El módulo de entradas de datos, el de procesamiento de los datos y finalmente el módulo de salida de los datos.

El primer módulo es el encargado de la adquisición de los datos y se divide en dos partes, la adquisicion de datos térmicos por parte del termoresistor que mide la temperatura del agua, y la adquisicion de datos de puntos de interés por parte del usuario enviado a través de bluetooth.

El segundo módulo es el computacional,el cual esta compuesto unicamente por el microcontrotrolador que es quien lleva a cabo los controles de temperatura y da instrucciones de actuación.


El tercer módulo corresponde a los actuadores, quienes realizan acciones según lo ocurrido. Estos últimos son vitales para ensamblar la totalidad del proyecto y cumplir con el esquema previsto de sensor, sistema y actuador.
<p align="center">
<img alt="image" src="img\image-2.png">
</p>
<p align ="center"><em>Figura 3.2: Diagrama de bloques.</em></p>


## 3.4 Firmware

El firmware del sistema fue desarrollado en lenguaje C utilizando la biblioteca HAL provista por STM32CubeMX para la configuración de periféricos. Se adoptó una arquitectura de **superloop cooperativo**, en la cual las tareas del sistema se ejecutan de forma periódica sin bloquear la ejecución del programa principal.

Este enfoque permite mantener un comportamiento determinista del sistema, asegurando que las tareas críticas como la medición de temperatura y el control del calentador se ejecuten con una periodicidad conocida.

La lógica general del firmware se estructura en múltiples módulos independientes, cada uno encargado de una funcionalidad específica del sistema. Esta modularización facilita el mantenimiento del código y permite escalar el sistema agregando nuevas funcionalidades sin modificar significativamente la arquitectura existente.

---

### 3.4.1 Task sensor

Este módulo gestiona la adquisición de señales provenientes de los sensores del sistema. El flujo de los estados se presenta en la figura 3.3.

Más precisamente, esta tarea se focaliza en la recolección del dato de la temperatura del agua. Se tiene un divisor resistivo al cual se le mide la tensión en uno de los terminales del sensor NTC. Mediante software, se realiza la conversión de la lectura del ADC (bits) a temperatura (°C). Para evitar mediciones erróneas, ya sea ocasionadas por ruido o factores externos, se realiza un promedio de 10 mediciones para luego obtener un valor. Este valor se compara con el configurado y se determina si se debe continuar calentando o finalizar el programa. 

Por otro lado, en una próxima implementación, se verificaría las condiciones de seguridad del dispositivo, como la presencia de la jarra en su base o la existencia de agua en el recipiente. Ulteriormente, se agregarán sensores que permitan llevar registro de estas situaciones.

La tarea procesa las señales provenientes de estos sensores y genera eventos internos que son utilizados por el resto del sistema para tomar decisiones de control.

<p align="center">
<img alt="adc" src="img\statechart_adc.png">
</p>
<p align ="center"><em>Figura 3.3: Máquina de estados - Sensor.</em></p>

---

### 3.4.2 Task system

La tarea de control implementa la lógica principal del sistema de calentamiento. Este módulo sirve como el enlace entre todas las tareas. Organiza y asegura el correcto funcionamiento de todos los módulos en conjunto. 


En la figura 3.4, se observa la máquina de estados correspondiente al sistema. Para facilitar el manejo del mismo, se elige una cantidad mínima de estados. Se utilizan los estados *ST_SYS_01* y *ST_SYS_02* para cuando la jarra se encuentra en funcionamiento y para cuando el proceso finalizo, respectivamente. Además se incorpora un estado adicional *ST_SYS_03* en caso de fallos o errores en el conjunto general.


En un principio, se había considerado óptimo la implementación del sistema dentro de la tarea de comunicación (*task_uart*). Sin embargo, esta práctica se tornó inviable ya que esto ocasionaba que un solo módulo se encargará, no solo de ejecutar tareas sino tambien de comandar acciones a otros. 

<p align="center">
<img alt="adc" src="img\statechart_system.png">
</p>
<p align ="center"><em>Figura 3.4: Máquina de estados - System.</em></p>


---

### 3.4.3 Task actuator

Este módulo se encarga de los diferentes indicadores con los que se cuentan, ya sea en un caso de error o de éxito. 

Se cuenta con los siguientes actuadores: 
    
 - LED ROJO: Para indicar que la jarra se encuentra en funcionamiento.

 - LED VERDE: Para indicar que la jarra terminó de calentar


 - BUZZER: De la misma manera que el led verde, indica que el agua esta lista. Este indicador se complementa de manera perfecta con el led verde, ya que si el usuario no se encuentra en la cercanía de la jarra puede saber rápidamente que la jarra terminó de calentar.

 - LED AMARILLO: Se implementó un led adicional para indicar, momentáneamente, un estado de error. Esto se debe a que el usuario debe poseer un indicador, más allá de un simple mensaje, que lo alerte ante cualquier fallo o error.


A continuación, se presenta la figura 3.4, donde se observa el funcionamiento de la máquina de estados del actuador.

<p align="center">
<img alt="adc" src="img\statechart_actuator.png">
</p>
<p align ="center"><em>Figura 3.5: Máquina de estados - Actuator.</em></p>

---
### 3.4.4 Task Button


Se utiliza el software que fue previamente desarrollado a lo largo de la materia para filtrar el rebote mecánico del botón. La máquina de estados correspondiente se presenta en la figura 3.5.


La inclusión de esta tarea es únicamente para simular la acción que el usuario realiza al tomar la jarra, apartándola de la base. Análogamente, cuando se presiona el botón, se apaga el sistema asi como tambien el led verde que simboliza el fin de la tarea.

<p align="center">
<img alt="adc" src="img\statechart_button.png">
</p>

<p align ="center"><em>Figura 3.6: Máquina de estados - Botón.</em></p>


---
### 3.4.5 Task Memory

Este módulo se encarga de la gestión de la memoria del sistema.

Su función principal es almacenar el último estado del dispositivo, incluyendo la temperatura objetivo seleccionada por el usuario. De esta manera, cuando el sistema se reinicia, puede recuperar la configuración previamente utilizada.

Este almacenamiento permite mejorar la experiencia de uso evitando que el usuario tenga que reconfigurar el sistema cada vez que lo enciende.

Asimismo, se cuenta con un sistema que almacena un registro de usuarios. La inclusión de este aspecto facilita que uno o más usuarios configuren previamente el modo de su preferencia, para acelerar la tarea en un futuro.

---

### 3.4.6 Task UART

Este módulo gestiona la comunicación Bluetooth con el dispositivo móvil del usuario.

El sistema utiliza un módulo HM-10 conectado a la interfaz UART del microcontrolador para enviar información sobre el estado del sistema y recibir comandos remotos.

A través de esta interfaz el usuario puede:

- Seleccionar una temperatura objetivo.
- Recibir notificaciones cuando el agua esté lista.
- Gestionar manejo de usuarios


La comunicación se implementa mediante un protocolo simple de intercambio de mensajes, permitiendo la integración con aplicaciones. La aplicación utilizada como interfaz para la comunicación fue *Tera Term*.


Del mismo modo que para el sensor, sistema y actuador, se desarrolló una máquina de estados para esta tarea, la cual se observa en la figura 3.7

<p align="center">
<img alt="adc" src="img\statechart_uart.png">
</p>

<p align ="center"><em>Figura 3.7: Máquina de estados - Botón.</em></p>



---

# 4 Ensayos y resultados


Para la correcta realización del trabajo se tuvieron numerosos inconvenientes. En primer lugar, la modularización del código fue un desafío ya que dada la escala reducida del proyecto presentó dificultades a la hora de asignar correctamente las funciones mínimas del sensor, sistema y actuador. 

Por otro lado, una vez modularizado el proyecto, se realizaron pruebas del correcto funcionamiento de los módulos por separado. La comunicación bluetooth se complejizó de sobremanera ya que por errores del planteamiento en la máquina de estados, bloqueaba la ejecución de las demás tareas. Una vez superada esa dificultad y verificado el correcto funcionamiento de cada módulo, se realizó la implementación en placa experimental. Nuevamente, se fue soldando cada módulo por separado para evitar disperfectos. Esta etapa no presentó dificultad ya que para esta punto, se contaba con una visión mas clara del proyecto en conjunto y era sencillo realizar ajustes o corregir errores en este contexto.


A medida que se realizaban los ensayos, se fueron descartando aspectos de la propuesta inicial. Primordialmente, esto se debía a la dificultad de implementación. Se concluyó este proyecto con una escala mucho menor de lo que se planificó en un primer momento pero sin perder la idea principal.

El siguiente enlace corresponde al video demostrativo: https://drive.google.com/file/d/1j-XIoYjvWfRUsszIJ60Q8fMfMqbrGg2t/view?usp=sharing



## 4.1 Medición y análisis de consumo

Se realizaron mediciones de consumo del sistema para evaluar su comportamiento energético en diferentes condiciones de operación. Para ello, se quitó el jumper JP6 (IDD) de la placa NUCLEO y se conectó un amperímetro en serie para medir la corriente consumida por el microcontrolador.


| Situación | I pico [mA] |
| :---- | :---- |
| Inicio del programa - Inicialización de tareas |  16 |
| Envío del mensaje de bienvenida - tareas inicializadas correctamente | 32 |
|Sistema calentando - Led Rojo encendido| 36|
|Temperatura objetivo alcanzada - Buzzer y Led Verde activos| 40|
|Led Verde apagado - Luego de presionar le botón | 32|

<p align="center"><em>Tabla 4.1: Medición del consumo de corriente</em></p>

Es evidente que el mayor consumo se obtiene en el momento en el que la mayor parte de los componentes se encuentran activos.

---

## 4.2 Medición y análisis de tiempos de ejecución (WCET)

Para asegurar el correcto funcionamiento del sistema se analizaron los tiempos de ejecución de las tareas críticas del firmware. El tiempo a medir fue el de peor caso de ejecución, denominado WCET(Worst Case Execution Time)


La medición fue realizada utilizando el contador de ciclos del procesador (DWT – Data Watchpoint and Trace) disponible en los microcontroladores ARM Cortex-M. Este contador permite registrar con alta precisión el número de ciclos de reloj transcurridos durante la ejecución de una sección de código.

Este análisis permitió verificar que todas las tareas del sistema se ejecutan dentro del período asignado en el scheduler cooperativo, garantizando que las mediciones de temperatura y las decisiones de control se realicen con la periodicidad prevista.

Se midió el WCET de las siguientes tareas:

|Tarea | WCET [us] |
| :---- | :---- |
| task_sensor |  97 |
| task_system | 28 |
|task_actuator | 12|
|task_uart| 65|
|button | 39|
<p align="center"><em>Tabla 4.2: Medición del WCET en microsegundos</em></p>



Inicialmente se obtuvo un WCET de 22,6 ms para la tarea UART. Sin embargo, como la tarea es realizada mediante el uso de métodos no bloqueantes, no es un resultado coherente. El tiempo medido anteriormente contenía la duración física de la transmisión a 9600 baudios y no solo el tiempo de utilización del procesador. Para el cálculo del factor de utilización se debe considerar únicamente el tiempo de CPU empleado en iniciar la transmisión. Una vez corregida la medición se obtuvo el valor presentado.

---

## 4.3 Cálculo del factor de uso (U) de la CPU

El factor de utilización del procesador se calculó considerando el tiempo de ejecución de cada tarea y su período de activación, que en este caso es 1ms para todas las tareas.

Se utiliza la siguiente fórmula para el cálculo:

$$U = \frac{WCET_{\text{Total}}}{T_{\text{base}}}$$

Reemplazando con los valores medidos:

$$U = \frac{241\,\mu\text{s}}{1000\,\mu\text{s}} = 0{,}241$$

$$U_{\%} = 24{,}1\%$$

Este resultado demuestra que la carga computacional requerida para el desarrollo de las tareas es baja. Es posible, si fuera necesario, agregar funcionalidades al proyecto ya que el microcontrolador cuenta con la capacidad requerida

---

## 4.4 Cumplimiento de requisitos

En la tabla correspondiente se verifica el cumplimiento de los requisitos funcionales definidos al inicio del proyecto.

Se utilizará la siguiente convención:
| Estado | Descripción      |
|-----|---------------------|
| 🟢 | Ya implementado |
| 🔴 | No se implementó|


|Grupo| Req ID | Descripción | Estado | 
|---|--------|-------------|--------| 
|Indicadores| 1.1 | El sistema contará con LED's para indicar el modo | 🟢 |
|Indicadores| 1.2 | El sistema contará con un buzzer para indicar que termino de calentar | 🟢 |
|Sensores| 2.1 | El sistema contará con un sensor laser para detectar presencia de agua | 🔴  |
|Sensores| 2.2 | El sistema contará con un thermosensor para verificar la temperatura del agua | 🟢 |
|Comunicación Bluetooth|3.1 | El sistema se comunicará mediante Bluetooth con con la aplicación | 🟢 |
|Comunicación Bluetooth| 3.2 | El sistema deberá comunicarle la temperatura a la aplicación | 🟢 |
|Aplicación| 4.1 |La aplicación podrá programar el encendido del sistema en un horario programado |  🔴 |
|Aplicación| 4.2 | La aplicación enviará una notificación al usuario cuando el agua esté lista | 🟢 |
|Aplicación| 4.3 | La aplicación enviará una notificación al usuario cuando este finalice su uso (para apagarla y evitar desperdicio de energía) | 🔴 |
|Aplicación| 4.4 | La aplicación le permitirá al usuario elegir una temperatura personalizada (60-95°C) |  🟢 |
|Memoria| 5.1 | El sistema almacenará en memoria el último estado de la jarra (última temperatura utilzada) |  🟢 |
|Memoria|5.2| El sistema cuenta con un almacenamiento donde se guardan hasta 5 usuarios|🟢|

<p align="center"><em>Tabla 4.3: Cumplimiento de objetivos</em></p>


Los resultados obtenidos indican que la mayoría de las funcionalidades del sistema fueron implementadas correctamente, incluyendo el control de temperatura, la comunicación Bluetooth y las notificaciones al usuario. Sin embargo, no se lograron implementar todos los sensores que en un principio se esperaba.


---

## 4.6 Console y Build Analyzer
A continuación se presentan las figuras 4.1 y 4.2, en las cuales puede observarse tanto la vista de Console como la del Build Analyzer. Estas capturas fueron tomadas una vez ejecutada la versión final del código.

<p align="center">
<img alt="adc" src="img\Console_analyzer.png">
</p>

<p align ="center"><em>Figura 4.1: Captura del compilador</em></p>

<p align="center">
<img alt="adc" src="img\Memory_regions.png">
</p>

<p align ="center"><em>Figura 4.2: Captura de memoria</em></p>

Como se puede observar, se verifica una correcta compilación del programa así como también el uso previsto de memoria Flash interna.

---

# Conclusiones

### 5.1 Resultados obtenidos

A lo largo de este trabajo se logró diseñar e implementar un sistema embebido capaz de controlar el calentamiento de agua de forma automática y programable.

El sistema integra sensores, actuadores y comunicación inalámbrica para ofrecer una solución práctica que mejora la experiencia del usuario en comparación con las jarras eléctricas tradicionales.

Además, el uso de una arquitectura modular y basada en máquinas de estados permitió desarrollar un firmware robusto y fácilmente mantenible.

---

### 5.2 Próximos pasos

Como posibles mejoras futuras se considera:

- Implementar algoritmos de control más avanzados, como control PID, para mejorar la estabilidad térmica.
- Desarrollar una aplicación móvil dedicada para la configuración del sistema.
- Incorporar sensores adicionales para aumentar la seguridad del dispositivo.
- Diseñar una carcasa integrada que permita convertir el prototipo en un producto más cercano a una solución comercial.

# 6 Uso de la IA
Para la realización de este trabajo, se utilizó inteligencia artificial. Nos apoyamos fuertemente en esta herramienta para la programación en STM32. Si bien contábamos con una estructura bien definida, esta herramienta nos proporcionó maneras de optimizar nuestras tareas. En cuanto al presente documento, nos fue de utilidad para mejorar y organizar de una forma mas clara todos los elementos(tablas, titulos, ecuaciones, símbolos, etc). Por último, se utilizó esta herramienta como asistencia en el uso de Github.