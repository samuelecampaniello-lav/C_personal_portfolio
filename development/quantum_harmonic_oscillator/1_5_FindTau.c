/*******************************************************************************
*
* File 1_5_FindTau.c
*
* Calculate the autocorrelation of the naive correlator in order to find Tau
*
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
    int N_thermalize = 2000, N_sweep = 100000, distance = 4;
    double y[N_sweep];
    double gamma_0=0;
    char *filename = "1_5_Output.txt";

    // Initialize random
    rlxd_init(1,3271);

    // Initialize the vector (cold)
    for (int i=0; i<HO_N; i++) { xx[i]=0; }

    // Thermalize the vector
    for (int i=0; i<N_thermalize; i++) { ho_xx_sweep(); }

    // Fill the observable vector (correlator with fixed distance)
    for (int i=0; i<N_sweep; i++) 
    {
        y[i] = correlator(distance); 
        ho_xx_sweep();
    }
    
    // Open the file for writing, stop if problems arise
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("Error opening the file %s", filename);
        return -1;
    }

    // Write the autocorrelation
    gamma_0 = autocorrelation(y,N_sweep,0);
    for (int i=0; i<100; i++)
    {
        fprintf(fp, "%f\n", autocorrelation(y,N_sweep,i)/gamma_0 );
    }

    // close the file
    fclose(fp);

    exit(0);

}
