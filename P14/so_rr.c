/*****************************************************/
/******** DECLARACIO DE PROCEDIMENTS NUCLI/CUES ******/
/*****************************************************/
#include <stdio.h>
#include "basiques.h"
#include "salres2.h"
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
	int aux;
	int activacions;

	salvar();

	quantum_restant = quantum_restant - 1;
	if (quantum_restant == 0)
	{
		pcbs[run].activacions = pcbs[run].activacions + 1;
		pcbs[run].estat = READY;
		insertar_prioritat_cua(&ready, run, prioritats[run]);
		run = extreure_primer_cua(&ready);
		pcbs[run].estat = RUN;
		quantum_restant = pcbs[run].quantum;
		activacions = pcbs[run].activacions;
		f1 = sprintf(buff1, "run=%d, quantum=%d, prioritat=%d, restant=%d, activacions=%d", run, pcbs[run].quantum, prioritats[run], quantum_restant, activacions); 
		escriure_pantalla_string(0, 1, f1, buff1, BLINK);
	}

	eoi();
	restaurar();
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

    	prioritats[id] = prioritat;

    	pcbs[id].id = id;
    	pcbs[id].estat = estat;
	pcbs[id].quantum = quantum;
	pcbs[id].activacions = 0;

    	pcbs[id].top_pila = &(pila[MAXPILA - 1]);

    	*(--pcbs[id].top_pila) = 0x200;              /* PSW */

    	(--pcbs[id].top_pila);			     /* guardar CS:IP */
    	(--pcbs[id].top_pila);
    	*((long far *)pcbs[id].top_pila) = (long)codi;

    	*(--pcbs[id].top_pila) = 0;                  /* BP */
    	bp.punter = pcbs[id].top_pila;
    	*(--pcbs[id].top_pila) = 0;                  /* CX */
    	*(--pcbs[id].top_pila) = 0;                  /* DX */
	*(--pcbs[id].top_pila) = 0;                  /* AX */
	*(--pcbs[id].top_pila) = 0;                  /* BX */
    	*(--pcbs[id].top_pila) = 0;                  /* DI */
    	*(--pcbs[id].top_pila) = 0;                  /* SI */
	*(--pcbs[id].top_pila) = donar_ds();         /* DS */
    	*(--pcbs[id].top_pila) = donar_es();         /* ES */
    	*(--pcbs[id].top_pila) = bp.separat.desplacament; /* BP */
}

/***********************************************************/
/********* PROGRAMA PRINCIPAL ******************************/
/***********************************************************/

main()
{
	int f, i;

	/* inicialitzacio del proces 0 */
	crear_proces(0, READY, 15, 2, main0, pila_0);

	/* inicialitzacio del proces 1 */
	crear_proces(1, READY, 30, 1, main1, pila_1);

	/* inicialitzacio del proces 2 */
	crear_proces(2, READY, 60, 2, main2, pila_2);

	/* inicialitzacio del proces 3 (bottom) */
	crear_proces(3, READY, 30, 0, main1, pila_3);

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
    	restaurar();
}
