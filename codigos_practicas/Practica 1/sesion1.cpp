#include <stdio.h>
#include <string.h>

#define MAX_USER 32
#define MAX_DOC 48
#define MAX_JOBS 10

typedef enum
{
    NORMAL = 0,
    URGENTE = 1
} Prioridad_t;
typedef enum
{
    EN_COLA = 0,
    IMPRIMIENDO = 1,
    COMPLETADO = 2,
    CANCELADO = 3
} Estado_t;

typedef struct
{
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

typedef struct
{
    PrintJob_t data[MAX_JOBS];
    int size;
} QueueStatic_t;

/* Inicializa la cola */
void qs_init(QueueStatic_t *q)
{
    q->size = 0;
}

/* Verifica si esta vacia */
int qs_is_empty(const QueueStatic_t *q)
{
    return q->size == 0;
}

/* Verifica si esta llena */
int qs_is_full(const QueueStatic_t *q)
{
    return q->size == MAX_JOBS;
}

/* Agrega un trabajo al final */
int qs_enqueue(QueueStatic_t *q, PrintJob_t job)
{
    if (qs_is_full(q))
        return 0;

    q->data[q->size] = job;
    q->size++;
    return 1;
}

/* Consulta el frente sin modificar */
int qs_peek(const QueueStatic_t *q, PrintJob_t *out)
{
    if (qs_is_empty(q))
        return 0;

    *out = q->data[0];
    return 1;
}

/* Elimina el frente y desplaza */
int qs_dequeue(QueueStatic_t *q, PrintJob_t *out)
{
    if (qs_is_empty(q))
        return 0;

    *out = q->data[0];

    for (int i = 1; i < q->size; i++)
        q->data[i - 1] = q->data[i];

    q->size--;
    return 1;
}

/* Imprime la cola */
void qs_print(const QueueStatic_t *q)
{
    if (qs_is_empty(q))
    {
        printf("[Cola vacia]\n");
        return;
    }

    for (int i = 0; i < q->size; i++)
    {
        PrintJob_t j = q->data[i];
        printf("[id=%d usuario=%s doc=%s pags=%d]\n",
               j.id, j.usuario, j.documento, j.paginas_total);
    }
}

/* Menu principal */
int main()
{
    QueueStatic_t cola;
    qs_init(&cola);

    int opcion;
    int siguiente_id = 1;

    while (1)
    {
        printf("\n1) Agregar trabajo\n");
        printf("2) Ver siguiente\n");
        printf("3) Procesar\n");
        printf("4) Listar cola\n");
        printf("5) Salir\n> ");

        scanf("%d", &opcion);
        getchar();

        if (opcion == 1)
        {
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

            if (strlen(job.usuario) == 0 || strlen(job.documento) == 0 || job.paginas_total <= 0)
            {
                printf("Entrada invalida\n");
                continue;
            }

            job.paginas_restantes = job.paginas_total;
            job.copias = 1;
            job.prioridad = NORMAL;
            job.estado = EN_COLA;
            job.ms_por_pagina = 300;

            if (qs_enqueue(&cola, job))
                printf("Agregado id=%d\n", job.id);
            else
                printf("Cola llena\n");
        }

        else if (opcion == 2)
        {
            PrintJob_t j;
            if (qs_peek(&cola, &j))
                printf("Siguiente id=%d usuario=%s doc=%s pags=%d\n",
                       j.id, j.usuario, j.documento, j.paginas_total);
            else
                printf("Cola vacia\n");
        }

        else if (opcion == 3)
        {
            PrintJob_t j;
            if (qs_dequeue(&cola, &j))
                printf("Procesado id=%d usuario=%s doc=%s pags=%d\n",
                       j.id, j.usuario, j.documento, j.paginas_total);
            else
                printf("Cola vacia\n");
        }

        else if (opcion == 4)
        {
            qs_print(&cola);
        }

        else if (opcion == 5)
        {
            printf("Saliendo\n");
            break;
        }

        else
        {
            printf("Opcion invalida\n");
        }
    }

    return 0;
}
