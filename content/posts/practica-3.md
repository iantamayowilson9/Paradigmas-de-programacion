---
title: "Práctica 03: Entorno de Desarrollo Haskell y Aplicación TODO"
date: 2026-05-01
draft: false
---

# Práctica 03: Entorno de Desarrollo Haskell y Aplicación TODO

**Presenta:** Ian Daniel Tamayo Wilson, 376857  
**Docente:** Jose Carlos Gallegos Mariscal  
**Grupo:** 941  
**Fecha:** Ensenada, B.C. a 1 de Mayo de 2026  

---

## 1. Introducción
En esta práctica se instaló y configuró el entorno de desarrollo para el lenguaje de programación funcional **Haskell** utilizando la herramienta **GHCup**. A través de esta configuración, se habilitaron componentes esenciales como el compilador GHC y el gestor de proyectos Stack. Posteriormente, se analizó la estructura y el comportamiento de una aplicación de lista de tareas (TODO) para comprender cómo se combinan los tipos de datos algebraicos, las funciones puras y las operaciones de Entrada/Salida (I/O) en el paradigma funcional.

---

## 2. Primera Sesión: Instalación del Entorno de Desarrollo

La instalación del entorno se realizó utilizando **GHCup** mediante una ventana de PowerShell (sin permisos de administrador), lo que permitió instalar de manera integrada los siguientes elementos clave:

* **GHCup:** Herramienta base para la instalación y administración de las versiones del entorno de desarrollo de Haskell.
* **GHC (Glasgow Haskell Compiler):** El compilador principal de Haskell que traduce el código fuente a ejecutables nativos optimizados.
* **Hugs:** Intérprete interactivo clásico de Haskell (utilizado como referencia de entorno ligero).
* **Stack:** Gestor de proyectos avanzado que controla las dependencias, compila paquetes de forma aislada y automatiza la creación de entornos reproducibles.
* **HLS (Haskell Language Server):** Servidor de lenguaje que provee características de desarrollo modernas al editor (autocompletado, detección de errores en tiempo real y refactorización).

---

## 3. Segunda Sesión: Análisis de la Aplicación TODO

Se analizó un ejemplo práctico de una aplicación en Haskell diseñada para administrar una lista de tareas pendientes. La aplicación permite al usuario agregar tareas nuevas, listar las existentes y marcar elementos como completados.

### 3.1 Estructura del Proyecto con Stack
El proyecto está organizado utilizando la herramienta Stack, lo que define una arquitectura de archivos estandarizada:
* **`stack.yaml`:** Archivo de configuración global que especifica el *snapshot* del compilador (LTS) y los paquetes externos requeridos.
* **`package.yaml`:** Define los metadatos del proyecto, dependencias de bibliotecas, componentes ejecutables y banderas del compilador.
* **`Main.hs`:** Módulo principal de la aplicación encargado de inicializar el sistema, invocar el ciclo de Entrada/Salida y desplegar el menú interactivo en la terminal.
* **`Todo.hs`:** Módulo de lógica del dominio donde se encapsula la estructura de datos de las tareas y las funciones puras de manipulación.

### 3.2 Tipos Algebraicos de Datos (ADT)
La lógica de las tareas se encuentra separada en el módulo `Todo.hs`, donde se define el tipo de dato que representa cada tarea. Generalmente se implementa un tipo de dato algebraico compuesto llamado **`TodoItem`**:

```haskell
data TodoItem = TodoItem 
  { description :: String
  , isCompleted :: Bool
  } deriving (Show, Read)

Este enfoque sirve como un ejemplo práctico de cómo Haskell maneja los tipos algebraicos para modelar el estado del negocio de forma estricta y segura en tiempo de compilación.

3.3 Operaciones de Entrada/Salida (I/O) y Persistencia
Para almacenar la información de forma persistente, la aplicación utiliza un archivo de texto plano (por ejemplo, todo.txt). El flujo operativo se describe a continuación:

Lectura Inicial: Al arrancar, el programa lee el archivo de texto utilizando operaciones de IO en Haskell para cargar la cadena y deserializarla en una lista de tipo [TodoItem].

Ciclo de Menú (REPL): Se despliega un menú interactivo en la consola para capturar la entrada del usuario.

Actualización: Cada vez que el usuario realiza una acción (como agregar o completar una tarea), se genera una nueva lista de tareas modificada.

Escritura Completa: La lista actualizada se serializa y se vuelve a escribir en el archivo de texto.

Para compilar y ejecutar la aplicación desde la terminal se utilizan las herramientas integradas de Stack:

Bash
stack build
stack run

4. Conclusiones
La realización de esta práctica permitió establecer correctamente el ecosistema de desarrollo de Haskell en el sistema operativo mediante herramientas modernas como GHCup y Stack. El análisis de la aplicación TODO facilitó la comprensión práctica de conceptos fundamentales del paradigma funcional, tales como la clara separación entre funciones puras y acciones con efectos secundarios (I/O), la inmutabilidad de los datos y la expresividad de los tipos algebraicos para resolver problemas de software del mundo real.

5. Referencias
Lipovača, M. (2011). Learn You a Haskell for Great Good!: A Beginner's Guide. No Starch Press.

Marlow, S. (2013). Parallel and Concurrent Programming in Haskell. O'Reilly Media.

Thompson, S. (2011). Haskell: The Craft of Functional Programming (3rd ed.). Addison-Wesley.