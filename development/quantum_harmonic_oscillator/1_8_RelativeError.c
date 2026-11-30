/*******************************************************************************
*
* File 1_8_RelativeError.c
*
* Calculates the relative error of the correlator and its exponential growth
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
    int N_thermalize = 2000, N_bins=1000000; 
    double* correlator = malloc(HO_N/2*N_bins * sizeof(double)); 
    double correlator_avg[HO_N/2], correlator_var[HO_N/2];
    char *filename = "1_8_Output.txt";

    // Initialize random
    rlxd_init(1,3271);

    // Initialize the vector (cold)
    for (int i=0; i<HO_N; i++) { xx[i]=0; }

    // Thermalize the vector
    for (int i=0; i<N_thermalize; i++) { ho_xx_sweep(); }

    // Fill the correlator vector (binned correlator, all distances & all bins)
    ho_xx_binnedcorrelator(correlator, N_bins);

    // Initialize the averages and variance vectors
    for (int i=0; i<HO_N/2; i++) { correlator_avg[i]=0; correlator_var[i]=0; }

    // Fill the the averages vector
    for (int i=0; i<HO_N/2; i++) 
    {
        for (int j=0; j<N_bins; j++) 
        { 
            correlator_avg[i]+=correlator[i + HO_N/2*j]; 
        }
    }
    for (int i=0; i<HO_N/2; i++) { correlator_avg[i]/=N_bins; }
    
    // Apply jackknife procedure to the whole correlator
    JK_correlator(correlator, N_bins);    

    // Derive the variance of the correlators
    for (int t=0; t<HO_N/2; t++)
    {
        for (int i=0; i<N_bins; i++)
        {
            correlator_var[t] += (correlator[t+i*HO_N/2]-correlator_avg[t])*(correlator[t+i*HO_N/2]-correlator_avg[t]);
        }
        correlator_var[t]/=N_bins;
    }

    // Open the file for writing, stop if problems arise
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("Error opening the file %s", filename);
        return -1;
    }

    // Write the relative errors
    for (int i=0; i<15; i++)
    {
        fprintf(fp, "%f\n", pow(correlator_var[i],0.5)/correlator_avg[i] );
    }

    // close the file, free the allocated memory
    fclose(fp);
    free(correlator);

    exit(0);

}

