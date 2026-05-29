#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#define MAX_USER 32
#define MAX_DOC 48

typedef enum { NORMAL = 0, URGENTE = 1 } Prioridad_t;
typedef enum { EN_COLA = 0, IMPRIMIENDO = 1, COMPLETADO = 2, CANCELADO = 3 } Estado_t;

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

/* Nodo de la lista enlazada */
typedef struct Node_t {
    PrintJob_t job;
    struct Node_t* next;
} Node_t;

/* Cola dinamica */
typedef struct {
    Node_t* head;
    Node_t* tail;
    int size;
} QueueDynamic_t;

/* Inicializa la cola */
void qd_init(QueueDynamic_t* q) {
    q->head = NULL;
    q->tail = NULL;
    q->size = 0;
}

/* Verifica si esta vacia */
int qd_is_empty(const QueueDynamic_t* q) {
    return q->size == 0;
}

/* Agrega un trabajo al final */
int qd_enqueue(QueueDynamic_t* q, PrintJob_t job) {
    Node_t* nodo = (Node_t*) malloc(sizeof(Node_t));
    if (nodo == NULL)
        return 0;

    nodo->job = job;
    nodo->next = NULL;

    if (q->tail == NULL) {
        q->head = nodo;
        q->tail = nodo;
    } else {
        q->tail->next = nodo;
        q->tail = nodo;
    }

    q->size++;
    return 1;
}

/* Consulta el frente sin modificar */
int qd_peek(const QueueDynamic_t* q, PrintJob_t* out) {
    if (qd_is_empty(q))
        return 0;

    *out = q->head->job;
    return 1;
}

/* Elimina el frente */
int qd_dequeue(QueueDynamic_t* q, PrintJob_t* out) {
    if (qd_is_empty(q))
        return 0;

    Node_t* nodo = q->head;
    *out = nodo->job;

    q->head = nodo->next;
    if (q->head == NULL)
        q->tail = NULL;

    free(nodo);
    q->size--;
    return 1;
}

/* Imprime la cola */
void qd_print(const QueueDynamic_t* q) {
    if (qd_is_empty(q)) {
        printf("[Cola vacia]\n");
        return;
    }

    Node_t* actual = q->head;
    while (actual != NULL) {
        PrintJob_t j = actual->job;
        printf("[id=%d usuario=%s doc=%s pags=%d estado=%d]\n",
               j.id, j.usuario, j.documento, j.paginas_total, j.estado);
        actual = actual->next;
    }
}

/* Libera toda la memoria */
void qd_destroy(QueueDynamic_t* q) {
    Node_t* actual = q->head;
    while (actual != NULL) {
        Node_t* siguiente = actual->next;
        free(actual);
        actual = siguiente;
    }
    q->head = NULL;
    q->tail = NULL;
    q->size = 0;
}

/* Simula la impresion de toda la cola */
void simular_impresion(QueueDynamic_t* q) {
    if (qd_is_empty(q)) {
        printf("No hay trabajos para simular\n");
        return;
    }

    while (!qd_is_empty(q)) {
        PrintJob_t job;
        qd_dequeue(q, &job);

        job.estado = IMPRIMIENDO;
        printf("\nImprimiendo id=%d usuario=%s doc=%s\n",
               job.id, job.usuario, job.documento);

        while (job.paginas_restantes > 0) {
            printf("Pagina %d de %d\n",
                   job.paginas_total - job.paginas_restantes + 1,
                   job.paginas_total);

#ifdef _WIN32
            Sleep(job.ms_por_pagina);
#else
            usleep(job.ms_por_pagina * 1000);
#endif

            job.paginas_restantes--;
        }

        job.estado = COMPLETADO;
        printf("Trabajo completado id=%d\n", job.id);
    }

    printf("\nSimulacion terminada\n");
}

/* Menu principal */
int main() {
    QueueDynamic_t cola;
    qd_init(&cola);

    int opcion;
    int siguiente_id = 1;

    while (1) {
        printf("\n1) Agregar trabajo\n");
        printf("2) Ver siguiente\n");
        printf("3) Procesar\n");
        printf("4) Listar cola\n");
        printf("5) Simular impresion\n");
        printf("6) Salir\n> ");

        scanf("%d", &opcion);
        getchar();

        if (opcion == 1) {
            PrintJob_t job;
            job.id = siguiente_id++;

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

            if (qd_enqueue(&cola, job))
                printf("Agregado id=%d\n", job.id);
            else
                printf("Error: no hay memoria\n");
        }

        else if (opcion == 2) {
            PrintJob_t j;
            if (qd_peek(&cola, &j))
                printf("Siguiente id=%d usuario=%s doc=%s pags=%d\n",
                       j.id, j.usuario, j.documento, j.paginas_total);
            else
                printf("Cola vacia\n");
        }

        else if (opcion == 3) {
            PrintJob_t j;
            if (qd_dequeue(&cola, &j))
                printf("Procesado id=%d usuario=%s doc=%s pags=%d\n",
                       j.id, j.usuario, j.documento, j.paginas_total);
            else
                printf("Cola vacia\n");
        }

        else if (opcion == 4) {
            qd_print(&cola);
        }

        else if (opcion == 5) {
            simular_impresion(&cola);
        }

        else if (opcion == 6) {
            printf("Liberando memoria y saliendo\n");
            qd_destroy(&cola);
            break;
        }

        else {
            printf("Opcion invalida\n");
        }
    }

    return 0;
}
