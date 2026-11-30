/*******************************************************************************
*
* File 1_4_CorrelatorAvgNaive.c
*
* Calculates the value of <xx> with different values of the distance
* (not binned)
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
    int N_thermalize = 2000, N_sweep = 100000;
    double correlation[HO_N];
    char *filename = "1_4_Output.txt";

    // Initialize random
    rlxd_init(1,3271);

    // Initialize the xx vector (cold)
    for (int i=0; i<HO_N; i++) { xx[i]=0; }

    // Thermalize the xx vector
    for (int i=0; i<N_thermalize; i++) { ho_xx_sweep(); }

    // Open the file for writing, stop if problems arise
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("Error opening the file %s", filename);
        return -1;
    }

    // Initialize data vector 
    for (int distance=0; distance<HO_N; distance++) { correlation[distance]=0; }

    // Start measures for each markovian time
    for (int i=0; i<N_sweep; i++)
    {
        // Measure at all physical time distances
        for (int distance=0; distance<HO_N; distance++)
        {
            correlation[distance]+=correlator(distance);
        }
        
        // Sweep for the next data set
        ho_xx_sweep();
    }

    // Print the averaged result
    for (int distance=0; distance<HO_N; distance++) 
    {
        fprintf(fp, "%f\n", correlation[distance]/N_sweep);
    }
    fprintf(fp, "%f\n", correlation[0]/N_sweep);

    // close the file
    fclose(fp);

    exit(0);

}
