---
title: "Práctica 04: Introducción a la Programación Lógica con SWI-Prolog"
date: 2026-05-23
draft: false
---

# Práctica 04: Introducción a la Programación Lógica con SWI-Prolog

**Presenta:** Ian Daniel Tamayo Wilson, 376857  
**Docente:** Jose Carlos Gallegos Mariscal  
**Grupo:** 941  
**Fecha:** Ensenada, B.C. a 23 de Mayo de 2026  

---

## 1. Introducción
En esta práctica se configuró el entorno de desarrollo para **SWI-Prolog**, un lenguaje emblemático del paradigma lógico fundamentado en el cálculo de predicados de primer orden. A diferencia de los paradigmas imperativos o funcionales, la programación lógica no se basa en instrucciones secuenciales ni en la evaluación de funciones matemáticas, sino en la definición de una base de conocimientos constituida por **hechos** y **reglas**. A partir de esta base, el motor de inferencia de Prolog utiliza mecanismos de unificación y resolución para responder de forma automática a consultas lógicas (*queries*).

---

## 2. Primera Sesión: Instalación e Introducción a Prolog

La inicialización del intérprete interactivo se ejecutó de manera correcta desde la terminal del sistema invocando el comando `swipl`:

```text
Welcome to SWI-Prolog (threaded, 64 bits, version 10.0.2)
SWI-Prolog comes with ABSOLUTELY NO WARRANTY. This is free software.

1. Hechos
Prolog
1?- [kb1, kb2, kb3].
Warning: c:/users/ianta/downloads/practica4_kb/practica4_kb/kb3.pl: :
Warning: Redefined static procedure can_cook/L
Warning: Previously defined at c:/users/lanta/downloads/practica4_kb/practical_kb/kbi.pl:4
true.

2?-girl(X).
X = priya ;
X = tiya.

?- listens2Music(X).
X = yash.

?- happy(yash).
true.

?- parent(X, Y).
X = pam, Y = bob ;
X = tom, Y = bob ;
X = tom, Y = liz.

?- grandparent(X, Y).
X = pam, Y = ann ;
X = pam, Y = pat ;
X = tom, Y = ann ;
X = tom, Y = pat.


Segunda sesión.
Las torres de Hanoi
hanoi.pl
1 hanoi (1, A, B, _) :-
2     write('Mover disco de '), write(A), write(' a '), write(B), nl.
3 hanoi(N, A, B, C) :-
4     N > 1,
5     N1 is N - 1,
6     hanoi (N1, A, C, B),
7     hanoi (1, A, B, _),
8     hanoi (N1, C, B, A).

57? [hanoi].
true.

58? hanoi(3, izquierda, derecha, centro).
Mover disco de izquierda a derecha
Mover disco de izquierda a centro
Mover disco de derecha a centro
Mover disco de izquierda a derecha
Mover disco de centro a izquierda
Mover disco de centro a derecha
Mover disco de izquierda a derecha
true

La banana y el mono
mono.pl

1 estado(mono_en_suelo, caja_en_suelo, mono_sin_platano).
2 estado(mono_sobre_caja, caja_en_suelo, mono_con_platano).
60? [mono].
true.

61 ? estado (X,Y,Z).
X = mono_en_suelo,
Y = caja_en_suelo,
Z = mono_sin_platano

Referencias
Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). Introduction to algorithms (3rd ed.). MIT Press.

(Referencia clásica para estructuras de datos como colas y listas enlazadas)

Kernighan, B. W., & Ritchie, D. M. (1988). The C programming language (2nd ed.). Prentice Hall.

(Fuente principal para sintaxis, manejo de memoria y funciones en C)

King, K. N. (2008). C programming: A modern approach (2nd ed.). W. W. Norton & Company.