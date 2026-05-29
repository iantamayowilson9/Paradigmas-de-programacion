---
title: "Práctica 01: Cola de impresión en lenguaje C"
date: 2026-05-01
draft: false
---

# Práctica 01: Cola de impresión en lenguaje C

**Presenta:** Ian Daniel Tamayo Wilson, 376857  
**Docente:** Jose Carlos Gallegos Mariscal  
**Grupo:** 941  
**Fecha:** Ensenada, B.C. a 1 de Mayo de 2026  

---

## 1. Introducción
En esta práctica se resolvió el problema de administrar trabajos de impresión mediante una estructura de datos tipo cola. Una cola es adecuada porque el proceso de impresión sigue un orden **FIFO (First In, First Out)**, donde el primer trabajo en entrar es el primero en ser atendido. Este comportamiento coincide con la forma en que funcionan las impresoras reales, por lo que la cola es el modelo más natural y correcto para este sistema.

---

## 2. Diseño

### 2.1 Definición de `PrintJob_t`
Se agrupó toda la información de un trabajo de impresión en una sola entidad estructurada:

```c
typedef struct {
    int id;
    char usuario[MAX_USER];
    char documento[MAX_DOC];
    int paginas_total;
    int paginas_restantes;
    int copias;
    Prioridad_t prioridad;
    Estado_t estado;
    int ms_por_pagina;
} PrintJob_t;

Explicación de campos:
id: Identificador único autoincremental para cada trabajo.
usuario: Nombre del usuario que envió el archivo.
documento: Nombre del archivo a imprimir.
paginas_total: Cantidad total de páginas del documento.
paginas_restantes: Páginas que faltan por imprimir; se usa dinámicamente en la simulación.
copias: Número de copias solicitadas.
prioridad: Indica si el trabajo es NORMAL o URGENTE.
estado: Puede ser EN_COLA, IMPRIMIENDO, COMPLETADO o CANCELADO.
ms_por_pagina: Tiempo de simulación de impresión por página en milisegundos.

2.2 Diagrama de Cola Estática
data[0] | data[1] | ... | data[size-1]
front = posición 0
rear = posición size - 1
size = cantidad de elementos activos en la cola.

![Diagrama de Cola Estática](/images/cola_estatica.png)


2.3 Diagrama de Cola Dinámica
head ──> [Nodo1] ──> [Nodo2] ──> [Nodo3] ──> NULL
head: Apunta al primer nodo.
tail: Apunta al último nodo (tail->next siempre es NULL).
Cada nodo contiene una estructura PrintJob_t y un puntero next hacia el siguiente nodo.

![Diagrama de Cola Dinamica](/images/cola_dinamica.png)

3.2 Decisiones de Diseño Relevantes
Validaciones: Se verifica de forma estricta que las cadenas de usuario y documento no estén vacías, y que el número de páginas sea mayor a 0 antes de realizar cualquier inserción.
Manejo de NULL: En la cola dinámica se valida siempre que la función malloc no retorne NULL para evitar desbordamientos y fallos de segmentación.
Cola Circular: Se decidió no usar una cola circular debido a que las especificaciones de la práctica requerían explícitamente aplicar el desplazamiento de elementos en la versión estática.
Estados: Se actualizan dinámicamente los estados (EN_COLA, IMPRIMIENDO, etc.) en la simulación para reflejar de forma fidedigna el progreso.

4. Demostración de Conceptos
4.1 Alcance y Duración de Variables
Variable Local: int siguiente_id = 1; dentro de main. Su alcance es local porque únicamente el flujo principal debe controlar de manera centralizada la asignación de identificadores.
Variable Static: static int contador_interno = 0; Se utilizó para demostrar la duración extendida de memoria en secciones que retienen su valor entre llamadas de funciones.
Variable Heap: Node_t* nodo = (Node_t*) malloc(sizeof(Node_t)); Los nodos viven en el segmento heap debido a que deben persistir en memoria más allá del alcance de la función que los instanció.

4.2 Memoria: Stack y Heap
Stack: Almacena variables locales de tamaño fijo y control automático como siguiente_id, opcion, y las estructuras temporales job.
Heap: Almacena de manera dinámica los nodos creados explícitamente mediante malloc dentro de qd_enqueue.
Liberación: Se realiza mediante free(nodo) en qd_dequeue para el nodo procesado, y mediante qd_destroy() para limpiar la estructura completa del sistema al salir.

4.3 Subprogramas y Contratos (Punteros y const)
Modificación de Estructura: int qd_enqueue(QueueDynamic_t* q, PrintJob_t job)
Recibe un puntero directo (*q) porque la función alterará internamente los enlaces head, tail y el tamaño de la cola original.
Garantía de Consulta: int qd_peek(const QueueDynamic_t* q, PrintJob_t* out)
Utiliza la palabra clave const para definir contractualmente que la función solo consultará los datos del frente y tiene estrictamente prohibido alterar el estado interno de la cola.

4.4 Tipos de Datos (struct y enum)
struct: Permite agrupar atributos heterogéneos (enteros, cadenas, enums) correspondientes a un mismo objeto de negocio (PrintJob_t) bajo un solo identificador.
enum: Facilita la legibilidad y mantenimiento del código al sustituir números mágicos por nombres con significado claro para las prioridades (NORMAL, URGENTE) y estados (EN_COLA, CANCELADO).

5. Mejoras Implementadas
Prioridad de Trabajos: Se añadió soporte para que los trabajos marcados como URGENTE se posicionen automáticamente al inicio de la cola de espera, adelantándose a los normales sin romper el comportamiento FIFO del resto.

Cancelación de Trabajos: Implementación de un sistema para retirar un trabajo antes de imprimirse mediante la búsqueda de su id, la reestructuración de los punteros adyacentes y la correspondiente liberación de su memoria en heap.

6. Código Fuente (Sesión 1: Memoria Estática)

#include <stdio.h>
#include <string.h>

#define MAX_USER 32
#define MAX_DOC 48
#define MAX_JOBS 10

typedef enum {
    NORMAL = 0,
    URGENTE = 1
} Prioridad_t;

typedef enum {
    EN_COLA = 0,
    IMPRIMIENDO = 1,
    COMPLETADO = 2,
    CANCELADO = 3
} Estado_t;

typedef struct {
    int id;
    char usuario[MAX_USER];
    char documento[MAX_DOC];
    int paginas_total;
    int paginas_restantes;
    int copias;
    Prioridad_t prioridad;
    Estado_t estado;
    int ms_por_pagina;
} PrintJob_t;

typedef struct {
    PrintJob_t data[MAX_JOBS];
    int size;
} QueueStatic_t;

/* Inicializa la cola */
void qs_init(QueueStatic_t *q) {
    q->size = 0;
}

/* Verifica si está vacía */
int qs_is_empty(const QueueStatic_t *q) {
    return q->size == 0;
}

/* Verifica si está llena */
int qs_is_full(const QueueStatic_t *q) {
    return q->size == MAX_JOBS;
}

/* Agrega un trabajo al final */
int qs_enqueue(QueueStatic_t *q, PrintJob_t job) {
    if (qs_is_full(q))
        return 0;
    
    q->data[q->size] = job;
    q->size++;
    return 1;
}

/* Consulta el frente sin modificar */
int qs_peek(const QueueStatic_t *q, PrintJob_t *out) {
    if (qs_is_empty(q))
        return 0;
    
    *out = q->data[0];
    return 1;
}

/* Elimina el frente y desplaza los demás elementos */
int qs_dequeue(QueueStatic_t *q, PrintJob_t *out) {
    if (qs_is_empty(q))
        return 0;
    
    *out = q->data[0];
    for (int i = 1; i < q->size; i++) {
        q->data[i - 1] = q->data[i];
    }
    q->size--;
    return 1;
}

/* Imprime la cola */
void qs_print(const QueueStatic_t *q) {
    if (qs_is_empty(q)) {
        printf("[Cola vacia]\n");
        return;
    }
    for (int i = 0; i < q->size; i++) {
        PrintJob_t j = q->data[i];
        printf("[id-%d usuario-%s doc-%s pags-%d]\n", j.id, j.usuario, j.documento, j.paginas_total);
    }
}

/* Menú principal */
int main() {
    QueueStatic_t cola;
    qs_init(&cola);
    
    int opcion;
    int siguiente_id = 1;
    
    while (1) {
        printf("\n1) Agregar trabajo\n");
        printf("2) Ver siguiente\n");
        printf("3) Procesar\n");
        printf("4) Listar cola\n");
        printf("5) Salir\n>");
        
        scanf("%d", &opcion);
        getchar();
        
        if (opcion == 1) {
            PrintJob_t job;
            job.id = siguiente_id;
            
            printf("Usuario: ");
            fgets(job.usuario, MAX_USER, stdin);
            job.usuario[strcspn(job.usuario, "\n")] = 0;
            
            printf("Documento: ");
            fgets(job.documento, MAX_DOC, stdin);
            job.documento[strcspn(job.documento, "\n")] = 0;
            
            printf("Paginas: ");
            scanf("%d", &job.paginas_total);
            getchar();
            
            if (strlen(job.usuario) == 0 || strlen(job.documento) == 0 || job.paginas_total <= 0) {
                printf("Entrada invalida\n");
                continue;
            }
            
            job.paginas_restantes = job.paginas_total;
            job.copias = 1;
            job.prioridad = NORMAL;
            job.estado = EN_COLA;
            job.ms_por_pagina = 300;
            
            if (qs_enqueue(&cola, job)) {
                printf("Agregado id %d\n", job.id);
                siguiente_id++;
            } else {
                printf("Cola llena\n");
            }
        } 
        else if (opcion == 2) {
            PrintJob_t j;
            if (qs_peek(&cola, &j)) {
                printf("Siguiente id-%d usuario-%s doc-%s pags-%d\n", j.id, j.usuario, j.documento, j.paginas_total);
            } else {
                printf("Cola vacia\n");
            }
        } 
        else if (opcion == 3) {
            PrintJob_t j;
            if (qs_dequeue(&cola, &j)) {
                printf("Procesado id-%d usuario-%s doc-%s pags-%d\n", j.id, j.usuario, j.documento, j.paginas_total);
            } else {
                printf("Cola vacia\n");
            }
        } 
        else if (opcion == 4) {
            qs_print(&cola);
        } 
        else if (opcion == 5) {
            printf("Saliendo\n");
            break;
        } 
        else {
            printf("Opcion invalida\n");
        }
    }
    return 0;
}


![3 fragmentos de codigo](/images/3_fragmentos.png)

7. Preguntas Guía y Cuestionario
1. ¿Dónde guardaste el contador de id y por qué?
Lo guardé como una variable local en la función main porque el control de identificadores secuenciales únicos es una responsabilidad del flujo o la lógica de negocio general de la aplicación, y no forma parte de las propiedades ni de la estructura interna intrínseca de una cola.

2. En tu versión dinámica: ¿qué función es responsable de liberar memoria? ¿cómo lo verificas?
La función responsable de liberar por completo la estructura es qd_destroy(). Su correcto funcionamiento se verifica validando algorítmicamente que recorra secuencialmente cada uno de los nodos dinámicos existentes, aplicando de forma estricta la función free() a cada puntero para evitar fugas de memoria (memory leaks).

3. ¿Qué invariantes mantiene tu cola?
En la versión estática: Se garantiza que 0 <= size <= MAX_JOBS. El frente siempre está indexado en data[0] y el rango de elementos válidos se mantiene de forma contigua en data[0..size-1].

En la versión dinámica: Si size == 0, se cumple invariablemente que head == NULL y tail == NULL. Para cualquier otro caso, tail->next siempre apunta a NULL y el orden de salida respeta rigurosamente el esquema FIFO.

4. ¿Por qué peek no debe modificar la cola?
Porque su único propósito operativo y por definición teórica es realizar una consulta pura del estado del elemento al frente de la cola de impresión, garantizando que no se altere la memoria, el tamaño ni el orden de prelación de los trabajos agendados.

5. Si el programa falla al agregar trabajos, ¿cómo distingues entre “cola llena” y “entrada inválida”?
Se distingue analizando el código de retorno de la operación y el flujo lógico de validación previa: la "entrada inválida" es detectada y rechazada en el menú por fallos en los datos capturados (longitud 0 o páginas <= 0) lanzando un mensaje explícito sin llamar a la cola; mientras que la "cola llena" se identifica únicamente cuando los datos pasan el filtro pero la función de inserción (qs_enqueue) retorna 0 debido al límite de capacidad.

8. Conclusiones
La práctica permitió comprender de manera profunda las dos formas principales de implementar una estructura de datos lineal tipo cola, facilitando la observación directa de sus diferencias críticas en el manejo de memoria, eficiencia computacional y portabilidad de datos. La versión estática demostró ser un modelo simple, predictivo y seguro para entornos controlados, mientras que la migración dinámica ofreció una flexibilidad superior de escalabilidad junto con un mejor rendimiento en el uso dinámico de recursos de hardware.

9. Referencias
Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). Introduction to algorithms (3rd ed.). MIT Press.

Kernighan, B. W., & Ritchie, D. M. (1988). The C programming language (2nd ed.). Prentice Hall.

King, K. N. (2008). C programming: A modern approach (2nd ed.). W. W. Norton & Company.

Silberschatz, A., Galvin, P. B., & Gagne, G. (2018). Operating system concepts (10th ed.). Wiley.

Weiss, M. A. (2014). Data structures and algorithm analysis in C (4th ed.). Pearson.