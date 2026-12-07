/* VARIABLES DE CONTROL DEL NUCLI */
#define NUMPROC 4

struct pcb pcbs [NUMPROC]; 	/* PCBs DEL SO */
int run;			/* PUNTER AL PROCES RUN */
struct cua ready; 		/* CUA DE PROCESSOS A READY */
int quantum_restant; 		/* QUANTUM TRANSCURREGUT */

/* ESTATS DELS PROCESSOS */
#define RUN	0
#define READY	1 /* PILES DELS PROCESSOS D'USUARI */

/* PILES DELS PROCESSOS D'USUARI */
#define MAXPILA 1024  /* GRANDARIA DE LA PILA */

int pila_0[MAXPILA];	/* PILA DEL PROCES O */
int pila_1[MAXPILA];	/* PILA DEL PROCES 1 */
int pila_2[MAXPILA];	/* PILA DEL PROCES 2 */
int pila_3[MAXPILA];	/* PILA DEL PROCES 3 */

int prioritats[NUMPROC]; /* PRIORITAT DE CADA PROCES */

/* PROCESSOS D'USUARI */
extern void main0();
extern void main1();
extern void main2();
