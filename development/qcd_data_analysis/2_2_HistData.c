/*******************************************************************************
*
* File 2_2_HistData.c
*
* Once compiled in the main directory, gives the data for 4 histograms at 
* different ratios of t_0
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

int main()
{
    // Declare variables
    double t,Q, t_0; 
    char run_name[4];
    char fin[25], fout1[25], fout2[25], fout3[25], fout4[25];

    // Choose the run you're interested in, name the file to read from
    printf("Which run do you want the histograms of?  ");
    if( scanf("%3s", run_name)!=1 ) { return -1; }
    snprintf(fin, sizeof(fin), "../QCD/analysis/%s.txt", run_name);
    
    // Pick t_0 based on the run
    if (strcmp(run_name,"12")==0)       { t_0=2.79; }
    else if (strcmp(run_name,"16b")==0) { t_0=3.78; }
    else if (strcmp(run_name,"16")==0)  { t_0=4.87; }
    else if (strcmp(run_name,"20")==0)  { t_0=6.20; }
    else { printf("Unknown run \n"); return 0; }

    // Read each line and print the 0 ones (first histogram data)
    snprintf(fout1, sizeof(fout1), "hist1_%s.txt", run_name);
    FILE* F1=fopen(fin, "r");
    if (F1 == NULL) { printf("Error opening the file %s", fin); return -1; }
    FILE* F2=fopen(fout1, "w");
    if (F2 == NULL) { printf("Error opening the file %s", fout1); return -1; }
    
    while( fscanf(F1, "%lf\t%lf", &t, &Q)==2 )
    { 
        if( fabs(t)<0.1 ) { fprintf(F2, "%f\n", Q); }
    }

    fclose(F1); fclose(F2);

    // Read each line and print the 0.25*t_0 ones (second histogram data)
    snprintf(fout2, sizeof(fout2), "hist2_%s.txt", run_name);
    F1=fopen(fin, "r");
    if (F1 == NULL) { printf("Error opening the file %s", fin); return -1; }
    F2=fopen(fout2, "w");
    if (F2 == NULL) { printf("Error opening the file %s", fout2); return -1; }
    
    while( fscanf(F1, "%lf\t%lf", &t, &Q)==2 )
    { 
        if( fabs(t-t_0/4)<0.1 ) { fprintf(F2, "%f\n", Q); }
    }

    fclose(F1); fclose(F2);

    // Read each line and print the 0.5*t_0 ones (third histogram data)
    snprintf(fout3, sizeof(fout3), "hist3_%s.txt", run_name);
    F1=fopen(fin, "r");
    if (F1 == NULL) { printf("Error opening the file %s", fin); return -1; }
    F2=fopen(fout3, "w");
    if (F2 == NULL) { printf("Error opening the file %s", fout3); return -1; }
    
    while( fscanf(F1, "%lf\t%lf", &t, &Q)==2 )
    { 
        if( fabs(t-t_0/2)<0.1 ) { fprintf(F2, "%f\n", Q); }
    }

    fclose(F1); fclose(F2);

    // Read each line and print the t_0 ones (fourth histogram data)
    snprintf(fout4, sizeof(fout4), "hist4_%s.txt", run_name);
    F1=fopen(fin, "r");
    if (F1 == NULL) { printf("Error opening the file %s", fin); return -1; }
    F2=fopen(fout4, "w");
    if (F2 == NULL) { printf("Error opening the file %s", fout4); return -1; }
    
    while( fscanf(F1, "%lf\t%lf", &t, &Q)==2 )
    { 
        if( fabs(t-t_0)<0.1 ) { fprintf(F2, "%f\n", Q); }
    }

    fclose(F1); fclose(F2);

    exit(0);
}
