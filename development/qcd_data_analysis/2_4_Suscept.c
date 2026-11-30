/*******************************************************************************
*
* File 2_4_Suscept.c
*
* Given a ratio, calculates the susceptibility of all lattices at ratio*t_0
* and their stdev with jackknife method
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
    double ratio;
    double R12[2], R16b[2], R16[2], R20[2];

    // Choose the ratio you're interested in
    printf("Which ratio of t_0 do you want the susceptibility of?  ");
    if ( scanf("%lf", &ratio)!=1 ) { return -1; }
    
    // Calculate for all lattices
    susceptibility ("12" , ratio, R12 );
    susceptibility ("16b", ratio, R16b);
    susceptibility ("16" , ratio, R16 );
    susceptibility ("20" , ratio, R20 );

    // Print the results
    printf("L=12  -  chi= %.10f +- %.10f \n", R12[0] ,R12[1] );
    printf("L=16b -  chi= %.10f +- %.10f \n", R16b[0],R16b[1]);
    printf("L=16  -  chi= %.10f +- %.10f \n", R16[0] ,R16[1] );
    printf("L=20  -  chi= %.10f +- %.10f \n", R20[0] ,R20[1] );

    exit(0);
}
