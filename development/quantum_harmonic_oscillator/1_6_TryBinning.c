/*******************************************************************************
*
* File 1_6_TryBinning.c
*
* Calculate the autocorrelation of the binned correlator as a check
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
    int N_thermalize = 2000, N_bins = 100000, distance = 4;
    double* correlator = malloc(HO_N/2*N_bins * sizeof(double));
    double y[N_bins];
    double gamma_0=0;
    char *filename = "1_6_Output.txt";

    // Initialize random
    rlxd_init(1,3271);

    // Initialize the vector (cold)
    for (int i=0; i<HO_N; i++) { xx[i]=0; }

    // Thermalize the vector
    for (int i=0; i<N_thermalize; i++) { ho_xx_sweep(); }

    // Fill the correlator vector (binned correlator, all distances & all bins)
    ho_xx_binnedcorrelator(correlator, N_bins);
        
    // Pick the distance of interest
    for (int i=0; i<N_bins; i++) { y[i]=correlator[distance + HO_N/2*i]; }
    
    // Open the file for writing, stop if problems arise
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("Error opening the file %s", filename);
        return -1;
    }

    // Write the autocorrelation
    gamma_0 = autocorrelation(y,N_bins,0);
    for (int i=0; i<100; i++)
    {
        fprintf(fp, "%f\n", autocorrelation(y,N_bins,i)/gamma_0 );
    }

    // close the file, free the allocated memory
    fclose(fp);
    free(correlator);

    exit(0);

}
