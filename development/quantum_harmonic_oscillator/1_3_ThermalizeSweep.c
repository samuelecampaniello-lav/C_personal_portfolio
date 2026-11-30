/*******************************************************************************
*
* File 1_3_ThermalizeSweep.c
*
* Updates the xx vector with the sweep function and prints the values of S 
* inside a .txt file
*
* Author: Samuele Campaniello
*
*******************************************************************************/

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>
#include "random.h"
#include "global.h"
#include "harmonic_oscillator.h"
#include "qcd_data_analysis.h"
#include "types.h"

int main () 
{
    // Declare variables
    char *filename = "1_3_Output.txt";

    // Initialize random
    rlxd_init(1,3271);

    // Initialize the vector (cold)
    for (int i=0; i<HO_N; i++) { xx[i]=0; }
    // Initialize the vectors (hot)
    // ranlxd(xx, HO_N);

    // Open the file for writing, stop if problems arise
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("Error opening the file %s", filename);
        return -1;
    }

    // Calculate the action
    fprintf(fp, "%f\n", ho_action(xx,HO_N) );

    // Markovian time evolution:
    for (int i=0; i<100; i++)
    {    
        // Sweep the vector
        ho_xx_sweep();
    
        // Calculate and print the action again
        fprintf(fp, "%f\n", ho_action(xx,HO_N) );
    }
    
    // Close the file
    fclose(fp);

    exit(0);
    
}
