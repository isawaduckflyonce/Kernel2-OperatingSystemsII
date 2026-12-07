#include <stdio.h>
#include "pantalla.h"

extern int run;

void main1()
{
    int i, j, f, offset;
    char buff[80];
    int fila, columna;

    columna = 28;

    if (run == 1) // top
    {
        offset = 0;
        f = sprintf(buff, "ja hi som= 01 (top)");
    }
    
    if (run == 3) // bottom
    {
        offset = 10;
        f = sprintf(buff, "ja hi som= 03 (bottom)");
    }

    fila = 2 + offset;
    escriure_pantalla_string(fila, columna, f, buff, INVERSE);

    j = 0;
    for(;;)
    {
        for(i = 3 + offset; i < 11 + offset; i++)
        {   
            f = sprintf(buff, "-+>1=%d", (++j) % 1000);
            escriure_pantalla_string(i, columna, f, buff, NORMAL);
        }

        for(i = 3 + offset; i < 11 + offset; i++)
        {   
            f = sprintf(buff, "         ");
            escriure_pantalla_string(i, columna, f, buff, NORMAL);
        }
    }
}

