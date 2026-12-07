/*****************************************************/
/******** DECLARACIO DE PROCEDIMENTS NUCLI/CUES ******/
/*****************************************************/
#include <stdio.h>
#include "basiques.h"
#include "salres21.h"
#include "pantalla.h"
#include "cua.h"
#include "pcb.h"
#include "so_rr.h"

/***********************************************************/
/********* RUTINA D'INTERRUPCIO DE RELLOTGE ****************/
/***********************************************************/
int f1;
char buff1[80];
	
void int_rellotge()
{	
	int far* sp;
	sp = salvar();

	quantum_restant = quantum_restant - 1;
	if (quantum_restant == 0)
	{
		pcbs[run].activacions = pcbs[run].activacions + 1;
		pcbs[run].estat = READY;
		top[run] = sp;
		insertar_prioritat_cua(&ready, run, prioritats[run]);

		run = extreure_primer_cua(&ready);
		pcbs[run].estat = RUN;
		quantum_restant = pcbs[run].quantum;
		sp = top[run];
	}

	f1 = sprintf(buff1, "run=%d, quantum=%d, prioritat=%d, restant=%d, activacions=%d", run, pcbs[run].quantum, prioritats[run], quantum_restant, pcbs[run].activacions); 
	escriure_pantalla_string(0, 1, f1, buff1, BLINK);

    eoi();
    restaurar(sp);
}

/*********************************************************/
/**************** PROCEDIMENTS DE SUPORT *****************/
/*********************************************************/

void crear_proces(id, estat, quantum, prioritat, codi, pila)
int id, estat, quantum, prioritat;
void (*codi)();
int *pila;
{
    union bps bp;
    int far *sp;
	
    prioritats[id] = prioritat;

    pcbs[id].id = id;
    pcbs[id].estat = estat;
    pcbs[id].quantum = quantum;
	pcbs[id].activacions = 0;
	
	sp = &(pila[MAXPILA - 1]);

    *(--sp) = 0x200;                        /* PSW */

    (--sp);                                 /* guardar CS:IP */
    (--sp);
    *((long far *)sp) = (long)codi;

    *(--sp) = 0;                            /* BP */
    bp.punter = sp;
    *(--sp) = 0;                            /* CX */
    *(--sp) = 0;                            /* DX */
    *(--sp) = 0;                            /* AX */
    *(--sp) = 0;                            /* BX */
    *(--sp) = 0;                            /* DI */
    *(--sp) = 0;                            /* SI */
    *(--sp) = donar_ds();                   /* DS */
    *(--sp) = donar_es();                   /* ES */
    *(--sp) = bp.separat.desplacament;      /* BP */

    top[id] = sp;
}

/***********************************************************/
/********* PROGRAMA PRINCIPAL ******************************/
/***********************************************************/

main()
{
	int f, i;
        
    /* inicialitzacio del proces 0 */
	crear_proces(0, READY, 10, 0, main0, piles[0]);

	/* inicialitzacio del proces 1 */
	crear_proces(1, READY, 20, 0, main1, piles[1]);

	/* inicialitzacio del proces 2 */
	crear_proces(2, READY, 30, 0, main2, piles[2]);

	/* inicialitzacio del proces 3 (bottom) */
	crear_proces(3, READY, 40, 0, main1, piles[3]);
        
	/* netegem la pantalla */
    for (i = 0; i < 24; i++) scroll(0, 24);  
	
    /* inicialitzem les cues del sistema i l'schedulier */
	ini_cua(&ready);
	for (i = 0; i < NUMPROC; i++) insertar_prioritat_cua(&ready, i, prioritats[i]); /* la resta de processos */
	
	run = extreure_primer_cua(&ready);
	pcbs[run].estat = RUN;	
	quantum_restant = pcbs[run].quantum;

    /* preparem les interrupcions */
    f = inhibir();
	vector_int(8, int_rellotge);
	
    /* excutem el primer procés */
    restaurar(top[run]);
}


