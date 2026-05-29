# Práctica IV – Paradigma Lógico  
## Sesión 1 – Hechos, Reglas y Consultas  
**Alumno:** Ian Wilson  
**Materia:** Paradigmas de Programación  
**Profesor:** M.I. José Carlos Gallegos Mariscal  

---

# 1. Hechos  

En esta parte se cargaron las bases de conocimiento kb1, kb2 y kb3.  
Prolog mostró una advertencia porque `can_cook/1` aparece tanto en kb1 como en kb3.

### Archivos cargados:
```prolog
?- [kb1, kb2, kb3].
Warning: Redefined static procedure can_cook/1
true.



**Consultas realizdas**
?- girl(X).
X = priya.

?- can_cook(X).
X = priya.

?- sing_a_song(X).
X = ana.
