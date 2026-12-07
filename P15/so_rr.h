/* VARIABLES DE CONTROL DEL NUCLI */
#define NUMPROC 4

struct pcb pcbs [NUMPROC]; 	/* PCBs DEL SO */	
int run;					/* PUNTER AL PROCES RUN */
struct cua ready; 			/* CUA DE PROCESSOS A READY */
int quantum_restant; 		/* QUANTUM TRANSCURREGUT */

/* ESTATS DELS PROCESSOS */
#define RUN		0
#define READY	1 /* PILES DELS PROCESSOS D'USUARI */

/* PILES DELS PROCESSOS D'USUARI */
#define MAXPILA 1024  /* GRANDARIA DE LA PILA */

int piles[NUMPROC][MAXPILA]; /* PILES DE CADA PROCES */
int prioritats[NUMPROC]; /* PRIORITAT DE CADA PROCES */
int far *top[NUMPROC]; /* VALOR DEL SP DE CADA PROCES */

/* PROCESSOS D'USUARI */
extern void main0();
extern void main1();
extern void main2();
