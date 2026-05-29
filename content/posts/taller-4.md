---
title: "Taller 4"
date: 2026-05-29
draft: false
---

# Ejercicios de Iteración y Recursión

Resuelve los siguientes ejercicios implementando una solución iterativa y una recursiva ambas en pseudocódigo. Añade una explicación para cada caso.

---

## Ejercicio 1: Factorial de un número

**Descripción:** Calcular el factorial de un número n usando recursión e iteración. El factorial de $n$ ($n!$) se define como $n \times (n-1) \times (n-2) \times \dots \times 1$

### Solución Iterativa

```text
Función FactorialIterativo(n):
    resultado = 1
    Para i desde 1 hasta n hacer:
        resultado = resultado * i
    Fin Para
    Devolver resultado
Fin Función

Utilizamos un bucle que multiplica cada número desde 1 hasta n. El resultado acumula el producto.

Solución Recursiva

Función FactorialRecursivo(n):
    Si n == 0 o n == 1 entonces:
        Devolver 1
    Si no:
        Devolver n * FactorialRecursivo(n - 1)
    Fin Función
Explicación: Para el factorial, la lógica es multiplicar el número actual por el factorial del anterior (n×(n−1)). Funciona con dos reglas: el caso base, que es el freno de mano para que no se cicle (si n es 0 o 1, da 1), y el caso recursivo, que hace la magia (n×Factorial(n−1)). El programa va guardando las multiplicaciones en fila y, cuando topa con el 1, se regresa resolviendo toda la cuenta de golpe.

Ejercicio 2: Serie de Fibonacci
Descripción: Generar el n-ésimo número de la serie de Fibonacci usando iteración y recursión. La serie comienza con 0 y 1, y cada número subsiguiente es la suma de los dos anteriores (0,1,1,2,3,5,8,13,…).

Solución Iterativa
Función FibonacciIterativo(n):
    Si n == 0 entonces Devolver 0
    Si n == 1 entonces Devolver 1
    
    a = 0
    b = 1
    Para i desde 2 hasta n hacer:
        siguiente = a + b
        a = b
        b = siguiente
    Fin Para
    Devolver b
Fin Función

Explicación: Usamos un bucle para calcular la serie paso a paso desde abajo. Empezamos con los dos primeros números (0 y 1) guardados en variables. En cada vuelta del bucle, sumamos esos dos para sacar el que sigue, luego recorremos los valores (el segundo se vuelve el primero, y el nuevo resultado se vuelve el segundo) para estar listos para la siguiente suma. Así nos la llevamos hasta llegar a la posición n.

Solución Recursiva
Función FibonacciRecursivo(n):
    Si n == 0 entonces:
        Devolver 0
    Si n == 1 entonces:
        Devolver 1
    Si no:
        Devolver FibonacciRecursivo(n - 1) + FibonacciRecursivo(n - 2)
    Fin Si
Fin Función

Explicación: La versión recursiva simplemente se apoya en la regla matemática: cualquier número de Fibonacci es la suma de los dos anteriores. Ponemos como freno de mano (caso base) que si nos piden la posición 0 o 1, regrese esos mismos valores. Si nos piden uno más alto, la función se llama a sí misma dos veces para averiguar cuáles son los dos números anteriores y luego los suma.

Ejercicio 3: Inversión de una cadena
Descripción: Invertir una cadena de texto usando recursión e iteración.

Solución Iterativa
Función InvertirCadenaIterativa(cadena):
    resultado = ""
    Para i desde longitud(cadena) - 1 abajo hasta 0 hacer:
        resultado = resultado + cadena[i]
    Fin Para
    Devolver resultado
Fin Función

Explicación: Aquí lo que hacemos es leer la palabra al revés, como si estuviéramos escaneando de derecha a izquierda. Empezamos un bucle en la última letra de la cadena y nos vamos moviendo hacia atrás hasta llegar a la primera. En cada paso, agarramos la letra en la que vamos y la pegamos al final de una nueva variable de texto vacía. Al terminar el ciclo, esa variable ya tiene la palabra volteada.

Solución Recursiva
Función InvertirCadenaRecursiva(cadena):
    Si longitud(cadena) <= 1 entonces:
        Devolver cadena
    Si no:
        Devolver InvertirCadenaRecursiva(subcadena(cadena, 1, longitud(cadena) - 1)) + cadena[0]
    Fin Si
Fin Función

Explicación: Para voltear la palabra con recursión, la estrategia es quitar la primera letra, voltear el resto de la palabra y luego pegar esa primera letra al final de todo. El caso base se activa cuando nos queda una sola letra (o ninguna), pues una sola letra al derecho y al revés se escribe igual. Si la palabra es larga, la función se sigue llamando a sí misma mandando la palabra cada vez más chiquita hasta desarmarla, y al regresar la va armando al revés.

Ejercicio 4: Búsqueda Binaria
Descripción: Buscar un elemento en un arreglo ordenado usando iteración y recursión.

Solución Recursiva
Función BusquedaBinariaRecursiva(arr, izquierda, derecha, x):
    // Caso base: elemento no encontrado
    Si izquierda > derecha entonces:
        Devolver -1
    
    medio = izquierda + (derecha - izquierda) div 2
    
    // Si el elemento está en el medio
    Si arr[medio] = x entonces:
        Devolver medio
    
    // Si el elemento es mayor, buscar en la mitad derecha
    Si arr[medio] < x entonces:
        Devolver BusquedaBinariaRecursiva(arr, medio + 1, derecha, x)
    
    // Si el elemento es menor, buscar en la mitad izquierda
    Devolver BusquedaBinariaRecursiva(arr, izquierda, medio - 1, x)
Fin Función

Solución Iterativa
Función BusquedaBinariaIterativa(arr, x):
    izquierda = 0
    derecha = longitud(arr) - 1
    
    Mientras izquierda <= derecha hacer:
        medio = izquierda + (derecha - izquierda) div 2
        
        Si arr[medio] = x entonces:
            Devolver medio
        
        Si arr[medio] < x entonces:
            izquierda = medio + 1
        Sino:
            derecha = medio - 1
        Fin Si
    Fin Mientras
    
    Devolver -1
Fin Función

Explicación: El truco está en un bucle Mientras que va encerrando el número que buscas. En cada vuelta, calcula el punto medio del arreglo; si le atina al número, termina y te da la posición. Si no, descarta la mitad que no sirve: si el número del medio es más chico que tu objetivo, se olvida de la izquierda moviendo el límite a medio + 1; si es más grande, descarta la derecha moviendo el límite a medio - 1. Si los límites se cruzan y no encontró nada, regresa un -1.