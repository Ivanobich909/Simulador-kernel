#include "types.h"

#define UMBRAL_BAJO 5
#define UMBRAL_ALTO 15

void assign_stats(PCB *p){
    if (p->needed_cycles <= UMBRAL_BAJO){
        p->clase = ARQUERO;
    }
    else if (p->needed_cycles >= UMBRAL_ALTO){
        p->clase = ESCUDERO;
    }
    else{
        p->clase = ESPADACHIN;
    }

    switch (p->clase){
        case ARQUERO:
            p->hp_base = 50;
            p->hp_actual = p->hp_base;
            p->atk = 15;
            break;
        case ESCUDERO:
            p->hp_base = 80;
            p->hp_actual = p->hp_base;
            p->atk = 10;
            break;
        case ESPADACHIN:
            p->hp_base = 65;
            p->hp_actual = p->hp_base;
            p->atk = 12;
            break;
    }
}
