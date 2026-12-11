**VALIDACIÓN TECNOLÓGICA EN ENTORNO CERCANO AL USO DOMÉSTICO  – PRUEBAS DE ALTA FIDELIDAD — TRL 5**

COMPOSTEC: monitor de compostaje doméstico inteligente

| Campo | Información |
| :---- | :---- |
| Curso | Proyecto Integrador 2026-II |
| Integrantes | Junior Moisés Aliaga Cueva; Leonela Ángela Aldana Porras; Juan Carlos Ancco Quispe; Álex Jhosep Ccoyllo Sotelo; Ruth Carina Turpo Cayo |
| Ingenieros | Umbert Lewis De La Cruz, María Rejas, Harry Rivera y Renzo Chan |
| Fecha de actualización | 10/12/2026 |
| Institución | Universidad Peruana Cayetano Heredia |
| Tema | TRL 5 de Monitor de Compostaje Doméstico Inteligente (COMPOSTEC) |

Validación del conjunto integrado en un entorno simulado cercano al real, de acuerdo con la presentación TRL-5 6 7 Ingeniería del curso.

**1\. Objetivo y alcance**

Evaluar el prototipo integrado de COMPOSTEC en un entorno simulado cercano al uso doméstico y organizar el paquete tecnológico necesario para reproducir su fabricación, operación y mantenimiento. La validación considera el monitoreo, la ventilación, el mezclado manual, la recolección de lixiviados y las interfaces de consulta.

Este informe sigue la definición y los indicadores de TRL 5 de la presentación del curso “TRL-5 6 7 Ingeniería”, diapositivas 6 a 13\. Se utiliza el enfoque académico de validación en laboratorio con pruebas de alta fidelidad. No se requiere afirmar que el equipo ya fue validado en operación real, condición que la presentación reserva al TRL 7\.

**1.1. Correspondencia con los indicadores del curso**

| Indicador solicitado | Desarrollo en este informe |
| :---- | :---- |
| Resultados de ensayos en condiciones cercanas a las reales | Secciones 4 y 5: resultados documentados y alcance de las evidencias. |
| Prototipo estandarizado con componentes integrados | Sección 2: configuración de referencia e identificación de componentes. |
| Pruebas de las características esperadas | Secciones 3 y 4: condiciones, método y criterios de aceptación. |
| Paquete tecnológico | Secciones 6 a 9: especificaciones, fabricación, uso, mantenimiento, propiedad intelectual y aspectos regulatorios. |
| Entorno simulado cercano al real | Sección 3: condiciones que representa el montaje y variables que deben registrarse. |

La documentación distingue los resultados visibles, los antecedentes reportados por el equipo y los ensayos que requieren completar su registro. Los espacios sin datos se identifican como no documentados; no se asignan resultados ficticios.

**2\. Prototipo estandarizado e integrado**

Se establece la configuración de referencia documental “COMPOSTEC V5-D1” para esta entrega. El código identifica esta descripción del prototipo y no implica que el equipo haya completado una homologación o certificación.

| Componente | Cantidad | Función y especificación de referencia |
| :---- | :---- | :---- |
| Controlador ESP32 | 1 | Adquisición de datos, control de ventilación y comunicación Wi-Fi. |
| DS18B20 | 1 | Sonda de temperatura interna; ubicación central según diseño. |
| Humedad capacitiva v1.2 | 2 | Lectura en zonas media e inferior; conservar ADC y porcentaje cuando exista calibración. |
| MQ-135 | 1 | Respuesta indicativa a gases. Registrar señal cruda y método de conversión. |
| Flotador P45 | 1 | Detección de nivel de líquido en bandeja. |
| Ventiladores | 2 | Ventilación forzada. Registrar tensión y corriente de las unidades instaladas antes de fijar la ficha eléctrica. |
| Pantalla OLED | 1 | Consulta local de lecturas, mensajes y estados. |
| Cámara, tapa y estructura | 1 conjunto | Cuerpo ensamblado, soportes y perforaciones inferiores de drenaje. |
| Eje, paletas y manivela | 1 conjunto | Mezclado manual; comprobar holgura respecto de las sondas. |
| Bandeja extraíble | 1 | Recolección de lixiviados. No se plantea uso fertilizante. |
| Powerbank y conexiones | 1 conjunto | Alimentación del montaje. Capacidad y salidas por registrar. |
| Software | 1 conjunto | Firmware ESP32, Firebase y aplicación Flutter; versiones por archivar. |

**2.1. Límites y control de cambios**

El riego es manual y no se incorpora sensor de pH ni removedor automático. Los documentos previos contienen alternativas de sensores y alimentación; para reproducir esta versión deben fijarse los modelos instalados, pines, tensiones, dimensiones finales y archivos de fabricación. La capacidad de 42 L se mantiene como antecedente del proyecto, sin considerarla volumen útil medido de la unidad fotografiada.

**3\. Entorno simulado cercano al real**

El escenario de uso que se busca reproducir es el de una vivienda que separa residuos vegetales, consulta el estado del compost, agrega agua manualmente, gira la manivela y vacía la bandeja cuando corresponde. La prueba de alta fidelidad debe utilizar el conjunto ensamblado y sus interfaces, conservando las condiciones de carga y conexión previstas para el usuario.

| Condición | Representación y registro requerido |
| :---- | :---- |
| Ubicación | Las fotos muestran el montaje en un espacio interior, con superficie de apoyo, computadora y powerbank. Registrar lugar y condiciones de ventilación. |
| Materia prima | Frutas, verduras, cáscaras y material vegetal seco permitido. Registrar composición y masa. Las fotos del interior corresponden a cámara vacía. |
| Condiciones ambientales | Registrar temperatura ambiente y condiciones del espacio; no se aportaron valores en la sesión fotografiada. |
| Humedad y temperatura | Ensayar variaciones con referencias adecuadas y registrar cómo se produjeron; diferenciar señal simulada de medición sobre material. |
| Conectividad | Usar la conexión prevista del ESP32 a Firebase y la aplicación. Registrar pérdidas de conexión y recuperación. |
| Energía | Usar la fuente prevista y registrar salida eléctrica, consumo y duración; no asumir autonomía a partir de una foto. |
| Intervención del usuario | Evaluar consulta de datos, riego manual, giro de manivela y extracción de bandeja. Registrar observaciones de cada tarea. |

**3.1. Secuencia de validación**

Identificar unidades, versiones de software, sensores y alimentación; revisar fijaciones y conexiones con el equipo desenergizado.

Preparar y registrar el material de ensayo; comprobar que las sondas quedan protegidas durante el giro manual.

Encender el sistema y registrar el mismo dato en ESP32, OLED, Firebase y aplicación.

Aplicar cada condición de prueba de la sección 4 y registrar respuesta, incidencias y resultado.

Repetir las condiciones definidas en el protocolo y cerrar la sesión con revisión del estado físico y respaldo de archivos.

**4\. Pruebas de las características esperadas**

Los criterios siguientes describen qué se debe demostrar. Deben fijarse las tolerancias y repeticiones antes de ejecutar los ensayos. No se consideran resultados aprobados cuando la evidencia disponible solo muestra un estado o un montaje.

| Característica | Método y criterio de aceptación | Resultado disponible |
| :---- | :---- | :---- |
| Temperatura | Comparar DS18B20 con un termómetro de referencia en las condiciones previstas. Registrar diferencias y tolerancia acordada. | OLED: 27,6 °C. Recepción visible; exactitud no cuantificada. |
| Humedad dual | Contrastar ambas sondas con humedad de referencia del sustrato, conservando ADC. Deben distinguir cambios y cumplir la tolerancia fijada. | OLED: 58,2 % y 56,1 %. Falta curva experimental y error de ambas sondas. |
| Respuesta a gases | Registrar señal MQ-135 y referencia utilizada. Verificar respuesta y recuperación; exigir calibración si se reportan ppm. | La pantalla muestra NH3: 15 ppm. No se adjuntó el respaldo de esa conversión. |
| Ventilación automática | Registrar orden, giro y apagado de ambos ventiladores ante cada condición programada. | Montaje visible; pantalla con ventilación apagada. El TRL 4 reporta ciclos eléctricos de 5 s. |
| Nivel y recolección | Añadir un volumen medido, comprobar drenaje y cambios del P45 sin rebalse ni fugas. | Bandeja y perforaciones visibles; estado vacío. Nivel alto y volumen de activación no documentados. |
| Mezclado manual | Girar la manivela con carga definida y comprobar ausencia de bloqueo y colisión con sondas. | Eje y paletas visibles con cámara vacía; falta ensayo registrado con carga. |
| Interfaz y comunicación | Comparar registro con misma marca temporal en OLED, nube y app; medir actualización y recuperación de conexión. | OLED y app abiertas. No se adjunta secuencia sincronizada de esta sesión. |
| Estabilidad y energía | Mantener operación integrada durante un periodo definido y registrar fallos, consumo y estado del montaje. | Powerbank conectado y pantalla encendida. No se documentan duración ni consumo. |

**5\. Resultados de los ensayos y evidencias**

**5.1. Integración del prototipo y visualización**

<img width="1242" height="927" alt="Montaje integrado y aplicativo abierto" src="https://github.com/user-attachments/assets/1ec2da53-0795-4dc3-8a59-1d083ef0834b" />

Se observa la cámara cerrada, el ventilador frontal, la caja de control con OLED, la manivela lateral, la bandeja inferior y la alimentación mediante powerbank. En la computadora aparece el aplicativo en un emulador Android. La imagen permite reconocer la integración física y las interfaces disponibles; no permite medir por sí sola la autonomía ni comprobar el giro de los ventiladores.

**5.2. Comparación de las imágenes del aplicativo**

<img width="1186" height="897" alt="Primera vista adicional del aplicativo junto al prototipo" src="https://github.com/user-attachments/assets/b2f90605-7b14-4a68-b540-c05569a62d8d" />

Se observa el panel del aplicativo con los campos de temperatura y humedad, junto al mismo equipo ensamblado. Esta vista aporta un registro adicional de la consulta de resultados. La resolución de los números y la ausencia de una marca de adquisición impiden utilizarla como una lectura de referencia para calcular el error del sensor.

<img width="1056" height="796" alt="Segunda vista adicional del aplicativo y del montaje" src="https://github.com/user-attachments/assets/16e694ee-267f-449e-8e39-3610a3641fa8" />

Se aprecia nuevamente el panel de datos y el estado del sistema. Al compararla con la figura 2, se mantiene la organización de los indicadores y el montaje. Para afirmar cuánto cambió cada variable se necesitan capturas legibles con fecha y hora y el registro exportado; estas fotografías no demuestran por sí solas una tendencia del compostaje ni una mejora de precisión.

**5.3. Lecturas locales y comparación de canales**

<img width="1145" height="847" alt="Lecturas y estados de la OLED" src="https://github.com/user-attachments/assets/431abb95-16b7-4401-8f65-1e2a8ba28810" />

La pantalla muestra temperatura de 27,6 °C, humedad I1 de 58,2 % y humedad I2 de 56,1 %, junto con NH3: 15 ppm, P45: VACIO y V: APAGADO. También presenta la etiqueta MESOFILICA. Se confirma que el sistema muestra valores y estados en una misma interfaz. La etiqueta de fase es una clasificación del programa y el valor de gases requiere respaldo de calibración para interpretarse como concentración.

| Comparación | Resultado observado | Qué permite concluir |
| :---- | :---- | :---- |
| Humedad I1 frente a I2 | 58,2 − 56,1 \= 2,1 puntos porcentuales. | Los canales muestran valores distintos. La diferencia no es el error del sensor: falta una referencia independiente y comprobar ubicación y calibración. |
| OLED frente a aplicativo | Ambas interfaces aparecen activas en las fotografías. | Se documenta la consulta local y en emulador; no se acredita igualdad de registros porque no hay capturas sincronizadas con la misma marca temporal. |
| Estado de ventilación | La OLED indica APAGADO. | Se documenta ese estado del programa. Falta comparar orden y giro efectivo durante una secuencia de encendido y apagado. |
| Nivel de lixiviados | La OLED indica VACIO. | Se documenta un estado. Falta contrastarlo con el estado lleno y un volumen medido. |

**5.4. Configuración interior y drenaje**

<img width="1062" height="793" alt="Cámara abierta eje, paletas y perforaciones inferiores" src="https://github.com/user-attachments/assets/0ded7c92-ddb5-4b91-85ff-8f5a702d2e59" />


Se observa el eje horizontal con paletas y las perforaciones del fondo de la cámara, sin residuos en su interior. El eje está asociado a la manivela para mezclado manual y las perforaciones permiten conducir el líquido hacia la bandeja inferior. Esta vista complementa las imágenes exteriores al mostrar la disposición interna. No acredita todavía el mezclado con carga ni el caudal o la ausencia de fugas del drenaje.

Balance de las imágenes: las figuras 1 a 3 muestran el montaje y la consulta en el aplicativo; la figura 4 permite transcribir lecturas locales; la figura 5 muestra la configuración mecánica interna. La comparación diferencia construcción, visualización y respuesta medida. Para completar la validación de alta fidelidad se requieren registros con carga, condiciones de ensayo y resultados repetidos.

**5.5.Video del funcionamineto de la compostera conjunto con el aplicativo**: Se muestra el funcionamineto de los sensores (temperatura, humedad, gases y líquidos) como tambien los ventiladore, y los datos se muestran en la pantalla OLED y el estado del compos.

[[Ver el video del funcionamiento del prototipo](https://github.com/RuthTC/PI_Equipo_07/blob/main/Proyecto_integrador/Entregables/compostech/video%20del%20funcionamiento%20del%20prototitpo.mp4)](https://github.com/RuthTC/PI_Equipo_07/tree/main/Proyecto_integrador/Entregables/compostech)

**6\. Paquete tecnológico: contenido y organización**

De acuerdo con las diapositivas 9 a 13 del curso, el paquete tecnológico reúne los conocimientos y documentos necesarios para producir, operar y mantener la tecnología. Para COMPOSTEC se organiza el siguiente conjunto documental; las secciones 7 a 9 desarrollan sus contenidos básicos.

| Documento del paquete | Contenido y estado |
| :---- | :---- |
| PT-01. Caracterización | Objeto, uso, componentes, límites e interfaces: desarrollados en secciones 1 y 2\. |
| PT-02. Diseño y planos | Antecedentes en el TRL 2 y fotos del conjunto. Consolidar planos finales, dimensiones y archivos imprimibles de la versión construida. |
| PT-03. Lista de materiales | Lista funcional en sección 2\. Completar modelos eléctricos, proveedores, cantidades de fijaciones y materiales finales. |
| PT-04. Manual de producción | Secuencia básica de fabricación y ensamble en sección 7\. Agregar parámetros de impresión, tolerancias y control de calidad de cada pieza. |
| PT-05. Especificaciones de prueba | Métodos y criterios en secciones 3 y 4\. Adjuntar bitácoras, calibración, repeticiones y resultados numéricos. |
| PT-06. Manual de usuario | Instrucciones de instalación, consulta, intervención y retiro de lixiviados en sección 8\. |
| PT-07. Mantenimiento | Limpieza, inspección y respaldo de datos en sección 8\. Completar frecuencias con la experiencia de uso. |
| PT-08. Software e información | Archivar firmware correcto, configuración de pines, versiones de app y esquema de datos. Los modelos externos no acreditan IA validada en el prototipo. |
| PT-09. Memorias de cálculo | Actualizar cálculos de carga, capacidad, energía y bandeja al montaje final. La simulación estructural previa no sustituye la prueba de la unidad construida. |
| PT-10. Propiedad intelectual | Inventario de desarrollos y registro de autoría en sección 9\. No se aportan patentes o expedientes propios. |
| PT-11. Normas y regulación | Matriz de identificación de requisitos en sección 9\. No se acreditan certificaciones o autorizaciones. |
| PT-12. Costos y entrega | Presupuesto de fabricación, costos de operación y protección para transporte por completar; no se inventan precios ni rendimientos. |

Este informe constituye la base del paquete, acompañado por los archivos y fotografías recibidos. El expediente reproducible debe incorporar los anexos técnicos finales; una lista de documentos no reemplaza los planos, programas y registros que identifica.

**7\. Manual básico de producción y ensamble**

La secuencia se basa en el diseño descrito y en la construcción fotografiada. Antes de fabricar otra unidad se deben consolidar las cotas, materiales y tolerancias de las piezas finales.

| Etapa | Instrucción y control de calidad |
| :---- | :---- |
| Preparación | Revisar planos, lista de componentes y versiones. Separar piezas estructurales, elementos de fijación, sensores y conexiones. |
| Fabricación de piezas | Fabricar cámara, tapa, soportes, paletas y bandeja conforme a archivos aprobados. Revisar grietas, deformaciones, bordes y ajuste de uniones. |
| Ensamble estructural | Unir cámara y soportes; comprobar apoyo estable, alineación y acceso a la bandeja. |
| Ensamble mecánico | Instalar eje, apoyos, paletas y manivela. Girar inicialmente sin carga y verificar holguras; repetir con carga de prueba registrada. |
| Montaje de sensores | Ubicar sonda térmica, sensores de humedad y carcasa del MQ-135. Fijar cables fuera del recorrido de paletas; colocar P45 en bandeja. |
| Montaje eléctrico | Instalar ESP32, pantalla y ventiladores según esquema definitivo. Verificar polaridad, continuidad y niveles eléctricos antes de energizar. |
| Carga de software | Instalar firmware de COMPOSTEC y versiones documentadas de app y base de datos. Mantener las credenciales fuera del manual público. |
| Control final | Ejecutar pruebas de sección 4; identificar unidad y guardar incidencias, resultados y archivos de respaldo. |

**7.1. Documentos de fabricación y cálculos**

Los antecedentes describen fabricación por impresión 3D y uniones con pernos; no se acredita todavía un material final apto para todas las temperaturas del proceso. Las pruebas deben caracterizar el comportamiento de las piezas ante la temperatura, humedad y carga previstas, tal como exige el ejemplo de ingeniería de la diapositiva 8\.

Para la bandeja, si la capacidad medida fuera 1,4 L y se eligiera activar la alerta al 75 %, el volumen de referencia sería 1,4 × 0,75 \= 1,05 L. Es un cálculo de diseño, no un volumen de activación ya medido. La autonomía se debe determinar mediante un ensayo con consumo real; no basta la capacidad nominal del powerbank.

**8\. Uso y mantenimiento**

**8.1. Instalación y operación**

Colocar el equipo sobre una superficie firme, con acceso a la tapa y bandeja. Mantener libres las entradas y salidas de aire y proteger las conexiones del agua.

Revisar que la bandeja esté colocada, que la manivela pueda girar y que no existan cables dentro del recorrido de las paletas.

Conectar la alimentación especificada para la unidad y comprobar que la pantalla encienda. Abrir la aplicación y verificar que el registro mostrado sea reciente.

Incorporar únicamente los residuos vegetales y el material seco admitidos por el protocolo, registrando la masa. No establecer una carga máxima hasta verificarla experimentalmente.

Consultar temperatura, humedad y estados. Agregar agua manualmente según la recomendación sustentada en la calibración; la pantalla actual no justifica una dosis fija universal.

Realizar el mezclado manual con tapa cerrada y sin forzar la manivela. Registrar la intervención. La cantidad de vueltas y la frecuencia deben definirse con ensayos con carga.

Retirar la bandeja cuando corresponda, recolectar el líquido en un recipiente adecuado y limpiar la bandeja. Este proyecto solo contempla recolección, sin recomendar su uso directo como fertilizante.

**8.2. Mantenimiento y atención de fallas**

| Situación | Acción básica |
| :---- | :---- |
| Limpieza | Desenergizar antes de limpiar. Retirar residuos y limpiar bandeja sin mojar electrónica. Inspeccionar drenajes, carcasa y fijaciones. |
| Lecturas incoherentes | Revisar conexión y estado de sonda, conservar la señal cruda y contrastar con referencia. No tomar decisiones con datos inválidos. |
| Ventilación o giro bloqueados | Interrumpir el uso, desenergizar y revisar obstrucciones. No introducir las manos con ventiladores energizados ni forzar el eje. |
| Pérdida de conexión | Verificar alimentación y red; revisar la antigüedad del dato de la app antes de interpretar el estado. |
| Seguimiento | Registrar limpieza, cambios de piezas, calibraciones e incidencias. Definir periodicidades tras pruebas de durabilidad. |

**9\. Propiedad intelectual y aspectos regulatorios**

**9.1. Identificación de desarrollos**

El paquete debe identificar responsables y versiones del diseño de cámara y paletas, soportes, firmware, aplicación, documentación y nombre del producto. La nómina y titularidad deben confirmarse con el equipo y la universidad; no se atribuye una patente, marca registrada o expediente que no se haya aportado.

| Campo solicitado por el curso | Situación documental |
| :---- | :---- |
| Tipo de propiedad intelectual | Por evaluar según el desarrollo: diseño técnico, software y denominación del producto. No se afirma patentabilidad. |
| Número de expediente | No proporcionado. |
| Autoría y titularidad | Consolidar integrantes, contribuciones y acuerdos institucionales. |
| Tecnología de terceros | Identificar licencias de bibliotecas, diseños y bases de datos utilizadas; conservar atribuciones y condiciones de uso. |

**9.2. Normatividad, certificaciones y autorizaciones**

La presentación solicita identificar normas y autorizaciones aplicables. No se aportaron certificados ni una evaluación regulatoria del producto. Para esta fase se define una matriz de revisión; no constituye una declaración de cumplimiento ni determina por sí sola obligaciones legales.

| Aspecto por revisar | Documento o verificación a incorporar |
| :---- | :---- |
| Seguridad eléctrica y mecánica | Evaluación de fuente, aislamiento, conexiones, partes móviles, protección de ventiladores y acceso del usuario. |
| Materiales y condiciones de uso | Ficha del material final y resultados frente a humedad, temperatura y carga previstas. |
| Residuos y lixiviados | Procedimiento de recolección, limpieza y manejo del líquido conforme al contexto de implementación. |
| Datos y aplicación | Documentación del acceso a Firebase, tratamiento de información de usuarios y licencias de software. |
| Comercialización | Identificar con la instancia competente los requisitos de producto, etiquetado, permisos y certificaciones aplicables antes de comercializar. |

Estado del expediente: no se acreditan certificaciones, autorizaciones comerciales ni registros de propiedad intelectual propios con la evidencia recibida. Estos campos se mantienen identificados para completar el paquete tecnológico.

**10\. Evaluación de los indicadores y conclusiones**

| Indicador del TRL 5 | Balance de la entrega |
| :---- | :---- |
| Ensayos cercanos a condiciones reales | Se documentan lecturas e integración visual; faltan series completas con condiciones y carga de prueba registradas. |
| Prototipo estandarizado | Se fija una configuración documental. Falta cerrar especificaciones finales, planos y versiones para reproducirla. |
| Características esperadas | Se establece una matriz de pruebas y resultados disponibles. La visualización está respaldada; varias funciones dinámicas requieren completar evidencia. |
| Paquete tecnológico | Se desarrolla la base con caracterización, lista funcional, ensamble, uso, mantenimiento, propiedad intelectual y revisión regulatoria. Faltan anexos finales de fabricación y software. |
| Entorno simulado cercano al real | Se define el escenario doméstico y las condiciones representativas a controlar. La cámara vacía fotografiada no acredita un ensayo completo con biomasa. |

**10.1. Conclusiones**

1\. COMPOSTEC dispone de un prototipo integrado que permite presentar lecturas y estados en una OLED y cuenta con una interfaz móvil en desarrollo. Las fotografías aportan evidencia de su construcción y de la visualización local.

2\. El desarrollo del TRL 5 se organiza según los cinco indicadores del curso, incorporando las pruebas de características esperadas y el paquete tecnológico que permite orientar su reproducción y uso.

3\. La validación de alta fidelidad debe completarse con ensayos registrados del conjunto con residuos y condiciones representativas. Los datos simulados, las etiquetas de fase y los modelos entrenados con fuentes externas no se consideran resultados de esa validación.


