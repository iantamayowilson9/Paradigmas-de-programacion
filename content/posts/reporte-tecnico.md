---
title: "Práctica 0: Reporte Técnico Integrador"
date: 2026-05-29
draft: false
---

# UNIVERSIDAD AUTÓNOMA DE BAJA CALIFORNIA
## Campus Sauzal
### Facultad de Ingeniería, Arquitectura y Diseño

**Curso:** Paradigmas de la Programación  
**Práctica:** 0  
**Grupo:** 941  
**Presenta:** Ian Daniel Tamayo Wilson, 376857  
**Docente:** Jose Carlos Gallegos Mariscal  
**Fecha:** Ensenada, B.C. a 23 de Mayo de 2026  

---

## Datos de Acceso al Portafolio Profesional
* **Repositorio / Portafolio en GitHub:** [https://github.com/iantamayowilson9/Paradigmas-de-programacion](https://github.com/iantamayowilson9/Paradigmas-de-programacion)
* **Sitio Web en GitHub Pages:** [https://iantamayowilson9.github.io/Paradigmas-de-programacion/](https://iantamayowilson9.github.io/Paradigmas-de-programacion/)

---

## Primera sesión: Sintaxis y uso de Markdown

### ¿Qué es Markdown?
Markdown es un lenguaje de marcado ligero creado por John Gruber y Aaron Swartz en 2004. Su objetivo principal es conseguir la máxima legibilidad y facilidad de publicación tanto en su forma de entrada como de salida. A diferencia de los documentos creados con procesadores de texto tradicionales (como Microsoft Word), donde se aplica formato haciendo clic en botones, en Markdown el formato se aplica mediante texto plano utilizando caracteres especiales (como asteriscos, almohadillas o guiones).

### ¿Cómo se utiliza?
Consta de tres pasos básicos:
1. **Escritura:** Creas un archivo de texto con la extensión .md o markdown y escribes tu contenido aplicando la sintaxis básica.
2. **Procesamiento:** Un motor o aplicación de Markdown (como el que usan plataformas como GitHub, Notion, Discord o este mismo chat) lee el archivo.
3. **Renderizado:** El motor convierte los caracteres especiales en HTML visualmente formateado para el usuario final.

### Sintaxis básica:
* `# Título Principal (H1)`
* `## Subtítulo (H2)`
* `### Sección (H3)`
* Este es un párrafo de texto normal se puede escribir en **negrita** usando dos asteriscos o en *cursiva* con un solo asterisco. Si se quiere ~~tachar texto~~, se usan dos virgulillas.

Para hacer listas desordenadas, se usan guiones o asteriscos:
- Elemento A
- Elemento B
  - Subelemento con cuatro espacios de sangría

Para listas ordenadas, se usan números:
1. Primer paso
2. Segundo paso

Si se necesita añadir un enlace, se hace así: [Texto del enlace](https://url.com). Y para una imagen, se añade un signo de exclamación al inicio: `![Texto alternativo](url-imagen.jpg)`.

> Esto es una cita en bloque (blockquote), ideal para destacar frases o textos de otros autores.

Para código en línea, como el comando `git status`, se puede usar un acento grave. Para bloques de código completos, se usan tres acentos graves:

```python
def hola_mundo():
    print("¡Hola, Markdown!")


## Segunda sesión.
Uso de Git y GitHub. Añadir al reporte que es Git y Github, como se utiliza, comandos escenciales para usar Git y subir la información a Github, como crear un repositorio y suben su información a la nube.

### ¿Qué es Git y GitHub? 
Git: Es un sistema de control de versiones distribuido. Funciona de forma local en tu computadora y se encarga de registrar los cambios en los archivos de un proyecto a lo largo del tiempo. Te permite regresar para ver versiones anteriores, crear ramas para experimentar sin dañar el código principal y fusionar cambios.
GitHub: Es una plataforma de alojamiento en la nube para proyectos que utilizan Git. Permite guardar tus repositorios locales en internet, facilitando el respaldo de la información y el trabajo colaborativo con otros desarrolladores.

### ¿Cómo se utiliza? 
Para usar Git y GitHub, primero se trabaja de forma local en la computadora y luego se sube la información a la nube.
El proceso comienza en la terminal de la computadora dentro de la carpeta del proyecto. Primero, se usa el comando git init para inicializar el repositorio local. Después, se pueden revisar los archivos con git status y, si se quiere preparar los archivos para el guardado, se usan los comandos git add . (para añadir todo) y git commit -m "Mensaje descriptivo" para realizar el guardado en el historial de la computadora.
Para llevar esta información a la nube, se necesita ir a la página de GitHub, iniciar sesión y hacer clic en el botón "+" para seleccionar "New repository". Se le asigna un nombre al repositorio y se hace clic en "Create repository" sin marcar ninguna casilla de inicialización, lo que generará una URL única.
Finalmente, se regresa a la terminal para conectar ambos lados y subir los archivos. Se usa el comando git branch -M main para asegurar que la rama principal se llame main, luego se usa git remote add origin <URL_de_GitHub> para vincular la computadora con la nube, y se concluye el proceso con el comando git push -u origin main para transferir toda la información a GitHub. Para las siguientes actualizaciones del proyecto, solo se necesitará usar git add ., git commit y git push.

### Comandos escenciales:
git init: Inicializa un repositorio local de Git en la carpeta del proyecto.

git status: Muestra el estado de los archivos (modificados, guardados o sin rastrear).

git add .:Añade todos los archivos modificados al área de preparación.

git commit -m "Mensaje": Guarda los cambios en el historial local con un comentario descriptivo.

git branch -M main: Define el nombre de la rama principal como "main".

git remote add origin: Vincula el repositorio local de la computadora con el de GitHub en la nube.

git push -u origin main: Sube los archivos y el historial local a GitHub por primera vez.


### Como se crea un repositorio y se sube la información a la nube: 
Paso 1: Crear el repositorio en la nube
Se ingresa a la página de GitHub, se hace clic en el botón "+" y se selecciona "New repository". Se escribe el nombre del proyecto y se hace clic en "Create repository" para obtener la URL de vinculación.

Paso 2: Inicializar y guardar en la computadora
Se abre la terminal en la carpeta del proyecto y se ejecutan los comandos para preparar los archivos localmente:

git init (Inicializa el repositorio).

git add . (Añade todos los archivos).

git commit -m "Primer guardado" (Registra el historial local).

Paso 3: Conectar y subir a GitHub
Se ejecutan los comandos finales en la terminal para transferir la información a la nube:

git branch -M main (Nombra la rama principal).

git remote add origin <URL_de_GitHub> (Vincula la computadora con la nube).

git push -u origin main (Sube toda la información a GitHub).



## Tercera sesión.
Combinar los conocimientos de Markdown y Git para generar páginas estáticas con Hugo y GitHub Actions. Añadir al reporte que es Hugo y Github Actions, como crear un sitio estático en hugo, como suben esta información a Github, como configurar Github Actions para publicar el sitio en Github Pages.

### Que es Hugo?  
Es uno de los generadores de sitios web estáticos más populares y rápidos del mundo. Es de código abierto, está escrito en Go y permite crear sitios web de forma ágil gohugo.io.

### Que es GitHub Action? 
Es una herramienta integrada directamente en GitHub que permite automatizar flujos de trabajo de desarrollo de software (conocidos como CI/CD). Con ella, puedes compilar, probar y desplegar tu código automáticamente cada vez que realizas cambios en tu repositorio.

### Como crear un sitio estático en Hugo?
Abre tu consola y navega hasta tu carpeta de trabajo: cd "C:\Cuarto semestre\Paradigmas\Practica 0"
Genera la estructura base de Hugo usando un punto: hugo new site .
Descarga el tema visual Ananke ejecutando directamente en la consola:
Bash
git clone [https://github.com/gohugo-ananke/ananke.git](https://github.com/gohugo-ananke/ananke.git) themes/ananke
Abre tu archivo hugo.toml y añade al final la línea para activar el tema: theme = "ananke"

Crea la publicación de este reporte con el comando: hugo new content posts/reporte-tecnico.md

Enciende tu servidor local para verificar la página en http://localhost:1313/ corriendo: hugo server -D

          
### Cómo configurar GitHub Actions para publicar en GitHub Pages:
Se crea un archivo de texto en tu proyecto siguiendo la ruta exacta .github/workflows/hugo.yml e ingresa el siguiente código de automatización:

name: Desplegar sitio de Hugo en GitHub Pages

on:
  push:
    branches:
      - main

permissions:
  contents: read
  pages: write
  id-token: write

concurrency:
  group: "pages"
  cancel-in-progress: false

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - name: Descargar el código fuente del repositorio
        uses: actions/checkout@v4
        with:
          submodules: recursive
          fetch-depth: 0

      - name: Configurar entorno de GitHub Pages
        id: pages
        uses: actions/configure-pages@v4

      - name: Instalar el motor de Hugo Extended
        uses: peaceiris/actions-hugo@v3
        with:
          hugo-version: 'latest'
          extended: true

      - name: Compilar el sitio optimizado
        run: hugo --gc --minify --baseURL "${{ steps:pages.outputs.base_url }}/"

      - name: Subir empaquetado para el despliegue
        uses: actions/upload-pages-artifact@v3
        with:
          path: ./public

  deploy:
    environment:
      name: github-pages
      url: ${{ steps:deployment.outputs.page_url }}
    runs-on: ubuntu-latest
    needs: build
    steps:
      - name: Publicar de forma definitiva en GitHub Pages
        id: deployment
        uses: actions/deploy-pages@v4
