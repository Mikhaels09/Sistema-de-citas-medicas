# Sistema-de-citas-medicas
Sistema de Gestión de Citas Médicas

1. Descripción del proyecto

El Sistema de Gestión de Citas Médicas es una aplicación de consola desarrollada en C++ que permite administrar de manera organizada la información de pacientes, médicos y citas médicas.

El sistema utiliza programación orientada a objetos (POO) y archivos de texto para almacenar la información de manera permanente, facilitando el registro, búsqueda, modificación, eliminación y ordenamiento de citas médicas.

2. Integrantes del equipo

Pacovilca Choque Mikhael Marcos Ernesto – GitHub: [@Mikhaels09](https://github.com/Mikhaels09)

Gomez Chachaque Joel Joshet – GitHub: [@joel-gomez-chjoel-gomez-ch](https://github.com/joel-gomez-chjoel-gomez-ch)

Felix Camacho Mauricio Alex – GitHub: [@mfelixc](https://github.com/mfelixc)

3. Informe colaborativo

El informe final del proyecto fue elaborado colaborativamente mediante Google Docs.

Enlace al informe: [Informe final en Google Docs](https://docs.google.com/document/d/1wu-ShFmuI3wn0QcDJMr1WfPusQNgOIb1ehPdI5ym05w/edit?usp=sharing)

4. Problema abordado y solución implementada

Problema

La gestión manual de citas médicas puede ocasionar desorganización en los registros de pacientes, médicos y horarios de atención. También puede dificultar la consulta de información, provocar registros duplicados y generar conflictos en la programación de citas.

Solución

Se desarrolló un sistema informático en C++ que centraliza la información y permite administrar pacientes, médicos y citas mediante un menú interactivo.

La aplicación incorpora validaciones para evitar datos incorrectos, registros duplicados y conflictos de horario. Además, utiliza archivos de texto para conservar la información entre ejecuciones y generar reportes de actividad.

5. Requisitos de compilación y ejecución

Para utilizar el programa se necesita:

Sistema operativo Windows o Linux.

Compilador GCC (g++).

Compatibilidad con el estándar C++17.

Terminal o consola de comandos.

6. Instrucciones para compilar y ejecutar

Paso 1. Clonar el repositorio

git clone https://github.com/Mikhaels09/Sistema-de-citas-medicas.git

Paso 2. Ingresar a la carpeta del proyecto

cd Sistema-de-citas-medicas

Paso 3. Compilar el programa

g++ -std=c++17 src/*.cpp -o agenda

Paso 4. Ejecutar el programa

En Windows:

agenda.exe

En Linux:

./agenda

7. Principales funcionalidades

El sistema cuenta con las siguientes funcionalidades:

Registrar personas: permite registrar pacientes y médicos con sus respectivos datos.

Registrar citas: permite programar citas relacionando un paciente con un médico.

Buscar personas: permite localizar personas mediante su DNI.

Listar personas y citas: muestra los registros almacenados.

Modificar citas: permite actualizar la fecha, hora, motivo o estado de una cita.

Eliminar citas: permite eliminar citas mediante su código.

Eliminar personas: elimina personas que no tengan citas asociadas.

Ordenar citas: organiza las citas cronológicamente.

Generar reportes: crea un archivo de texto con estadísticas de las citas por estado y por médico.

Guardar datos: conserva automáticamente la información al salir del programa.

8. Casos de prueba

Se realizaron pruebas para comprobar el correcto funcionamiento del sistema.

N.º

Caso de prueba

Resultado

1

Iniciar con archivos de datos existentes.

Correcto

2

Ordenar citas por fecha.

Correcto

3

Buscar una persona mediante su DNI.

Correcto

4

Registrar una cita con código duplicado.

Correcto

5

Registrar una persona con DNI inválido.

Correcto

6

Registrar un paciente nuevo válido.

Correcto

7

Ingresar una opción fuera del rango del menú.

Correcto

8

Generar un reporte de citas.

Correcto

9

Cerrar y volver a ejecutar el programa.

Correcto

Las pruebas permitieron verificar la validación de datos, la prevención de duplicados, el almacenamiento de información y la generación de reportes.

9. Tecnologías utilizadas

C++17: lenguaje de programación.

GCC (g++): compilador.

Git y GitHub: control de versiones y trabajo colaborativo.

Archivos de texto (.txt): almacenamiento de información.

UML: diseño y representación de las clases.

Google Docs: elaboración del informe colaborativo.

10. Estructura del proyecto

Sistema-de-citas-medicas/
│
├── README.md
│
├── docs/
│   ├── informe.pdf
│   └── diagrama_clases.png
│
├── src/
│   ├── main.cpp
│   ├── Persona.h
│   ├── Persona.cpp
│   ├── Paciente.h
│   ├── Paciente.cpp
│   ├── Medico.h
│   ├── Medico.cpp
│   ├── Fecha.h
│   ├── Fecha.cpp
│   ├── Cita.h
│   ├── Cita.cpp
│   ├── Agenda.h
│   └── Agenda.cpp
│
├── data/
│   ├── personas.txt
│   └── citas.txt
│
└── reportes/
    └── reporte_ejemplo.txt

Proyecto académico – Ingeniería en Informática y Sistemas

Universidad Nacional Jorge Basadre Grohmann

Tacna – Perú, 2026
