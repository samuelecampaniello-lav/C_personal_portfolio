/*******************************************************************************
*
* File 1_7_GiveResults.c
*
* Calculates delta E(1-0) and the matrix element (0|x|1) of a harmonic oscillator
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
    
    //      ****** SET UP ******      //
    // Declare variables
    int N_thermalize = 2000, N_bins=100000; 
    double* correlator = malloc(HO_N/2*N_bins * sizeof(double)); 
    double* dE         = malloc(HO_N/2*N_bins * sizeof(double));
    double correlator_avg[HO_N/2]; 
    double dE_avg[HO_N/2], dE_var[HO_N/2];
    double matrix_avg[HO_N/2], matrix_var[HO_N/2];
    double* matrix_jk = malloc(N_bins * sizeof(double));
    char *filename1 = "deltaE.txt";
    char *filename2 = "matrixelement.txt";

    // Initialize random
    rlxd_init(1,3271);

    // Initialize the vector (cold)
    for (int i=0; i<HO_N; i++) { xx[i]=0; }

    // Thermalize the vector
    for (int i=0; i<N_thermalize; i++) { ho_xx_sweep(); }

    // Initialize the averages and variance vectors
    for (int i=0; i<HO_N/2; i++) 
    { 
        correlator_avg[i]=0; 
        dE_avg[i]=0; dE_var[i]=0; 
        matrix_avg[i]=0; matrix_var[i]=0; 
    }

    

    //      ****** CORRELATOR ******      //
    
    // Fill the correlator vector (binned correlator, all distances & all bins)
    ho_xx_binnedcorrelator(correlator, N_bins);

    // Fill the correlator averages vector
    for (int t=0; t<HO_N/2; t++) 
    {
        for (int j=0; j<N_bins; j++) { correlator_avg[t]+=correlator[t + HO_N/2*j]; }
    }
    for (int t=0; t<HO_N/2; t++) { correlator_avg[t]/=N_bins; }
    


    //      ****** DELTA E ******      //
    
    // Fill the deltaE averages vector
    for (int t=2; t<HO_N/2-1; t++) 
    { 
        dE_avg[t]=ho_deltaenergy(correlator_avg[t-1],correlator_avg[t], correlator_avg[t+1]); 
    }
    
    // Apply jackknife procedure to the whole correlator
    JK_correlator(correlator, N_bins);    

    // Fill the whole deltaE and calculate the variance
    for (int t=2; t<HO_N/2-1; t++)
    {
        for (int i=0; i<N_bins; i++) 
        {
            dE[t+HO_N/2*i]=ho_deltaenergy(correlator[t-1+HO_N/2*i],correlator[t+HO_N/2*i],correlator[t+1+HO_N/2*i]);
            dE_var[t]+=(dE[t+HO_N/2*i]-dE_avg[t])*(dE[t+HO_N/2*i]-dE_avg[t])*(N_bins-1)/N_bins;
        }
    }

    // Open the file for writing, stop if problems arise
    FILE *fp1 = fopen(filename1, "w");
    if (fp1 == NULL)
    {
        printf("Error opening the file %s", filename1);
        return -1;
    }

    // Print the results
    for (int t=2; t<HO_N/2-1; t++)
    { 
        fprintf(fp1,"%f      %F\n", dE_avg[t], sqrt(dE_var[t])); 
    }

    // Close the file
    fclose(fp1);


    
    //      ****** MATRIX ELEMENT ******      //

    // Fill the matrix element averages vector
    for (int t=2; t<HO_N/2-1; t++) 
    { 
        matrix_avg[t]=ho_matrixelement(correlator_avg[t],dE_avg[t],t); 
    }

    // Apply jackknife procedure to the whole dE
    // JK_correlator(dE, N_bins);

    // Calculate the variance of the matrix element
    for (int t=2; t<HO_N/2-1; t++)
    {
        for (int i=0; i<N_bins; i++) 
        {
            matrix_jk[i]=ho_matrixelement(correlator[t+HO_N/2*i],dE[t+HO_N/2*i],t);
            matrix_var[t]+=(matrix_jk[i]-matrix_avg[t])*(matrix_jk[i]-matrix_avg[t])*(N_bins-1)/N_bins;
        }
    }

    // Open the file for writing, stop if problems arise
    FILE *fp2 = fopen(filename2, "w");
    if (fp2 == NULL)
    {
        printf("Error opening the file %s", filename2);
        return -1;
    }

    // Print the results
    for (int t=2; t<HO_N/2-1; t++)
    { 
        fprintf(fp2,"%f      %F\n", matrix_avg[t], sqrt(matrix_var[t])); 
    }

    // Close the file, free the allocated memory
    fclose(fp2);
    free(correlator);
    free(dE);
    free(matrix_jk);
    
    exit(0);

}
