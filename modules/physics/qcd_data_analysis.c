/*******************************************************************************
*
* File qcd_data_analysis.c
*
* Physical functions for Computational Physics Lab part 2.
* The externally accessible functions are:
*
*   susceptibility
*
* Further explanations of the functions are available above them
*
* Author: Samuele Campaniello
*
*******************************************************************************/

#define QCD_DATA_ANALYSIS_C

#include <limits.h>
#include <float.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "start.h"
#include "random.h"
#include "global.h"
#include "types.h"
#include "harmonic_oscillator.h"

/* TO CORRECTLY ACCESS THE DATA, YOU NEED TO BE IN THE MAIN FOLDER 
AND CORRECTLY SET THE PATH TO THE DATA FOLDER */

// Given a number, calculates the susceptibility at ratio*t_0
void susceptibility (char name[], double ratio, double results[])
{
    // Declare variables
    double t_0, L, t, Q;
    int size=0, i=0;
    char fin[25];
    FILE* F1;
    results[0]=0.0; results[1]=0.0;
    
    // Open to count the datas in the .txt format
    snprintf(fin, sizeof(fin), "../data/qcd/%s.txt", name);
    F1=fopen(fin, "r");
    if (F1 == NULL) { printf("Error opening the file %s", fin); return; }
    
    // Pick t_0 and L based on the run
    if      (strcmp(name,"12" )==0) { t_0=2.79; L=12.0; }
    else if (strcmp(name,"16b")==0) { t_0=3.78; L=16.0; }
    else if (strcmp(name,"16" )==0) { t_0=4.87; L=16.0; }
    else if (strcmp(name,"20" )==0) { t_0=6.20; L=20.0; }
    else { printf("Unknown run \n"); return; }

    // Read each line and count how many data we need to save
    while( fscanf(F1, "%lf\t%lf", &t, &Q)==2 )
    { 
        if( fabs(t-(ratio*t_0))<0.1 ) { size++; }
    }
    
    // Close and re-open to read again
    fclose(F1); F1=fopen(fin, "r");
    if (F1 == NULL) { printf("Error opening the file %s", fin); return; }

    // Allocate the vector for Q, fill it
    double* Q_vec = malloc(size*sizeof(double));
    while( fscanf(F1, "%lf\t%lf", &t, &Q)==2 )
    { 
        if( fabs(t-(ratio*t_0))<0.1 ) { Q_vec[i]=Q; i++; }
    }
    
    // Get the best estimate for chi
    for (int j=0; j<size; j++) 
    { 
        results[0]+=(Q_vec[j]*Q_vec[j])/(L*L*L*L*size); 
    }

    // Allocate the vector for chi, fill it
    double* chi_jk = malloc(size*sizeof(double));
    for (int j=0; j<size; j++) 
    { 
        chi_jk[j]=(Q_vec[j]*Q_vec[j])/(L*L*L*L); 
    }

    // Apply jackknife, then get the stdev
    JK(chi_jk, size);
    for (int j=0; j<size; j++) 
    { 
        results[1]+=(chi_jk[j]-results[0])*(chi_jk[j]-results[0])*(size-1.0)/size; 
    }
    results[1]=pow(results[1], 0.5);

    // Close the file, free allocated memory
    fclose(F1);
    free(Q_vec);
    free(chi_jk);
    
    return;

}
