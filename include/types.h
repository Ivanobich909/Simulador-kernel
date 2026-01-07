#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>

// Estados básicos de un proceso
typedef enum {
    PROC_NEW,       // recién creado
    PROC_READY,     // listo para ejecutarse
    PROC_RUNNING,   // en ejecución
    PROC_TERMINATED // finalizado
} ProcessState;

typedef enum{
    ARQUERO,
    ESCUDERO,
    ESPADACHIN
} ProcessClass;
// Bloque de control de proceso (PCB)
typedef struct {
    unsigned int pid;           // identificador del proceso
    ProcessState state;         // estado actual
    unsigned int needed_cycles; // ciclos totales que requiere
    unsigned int remaining_cycles; // ciclos que le quedan
    ProcessClass clase;  // clase del proceso
    float hp_base;
    float hp_actual;
    float atk;
    float antiguedad; // ciclos que lleva en el sistema
    float priority;  // prioridad del proceso
} PCB;

void assign_stats(PCB *p);


#endif
