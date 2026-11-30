/*******************************************************************************
*
* File 1_2_TryDeltaAction.c
*
* Calculates the difference of the action before and after a sweep in 2 ways,
* then prints the results to confront them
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
    double S1=0, S2=0, dS=0, x_old=0;

    // Initialize random
    rlxd_init(1,32719);

    // Initialize the vectors (hot)
    ranlxd(xx, HO_N);

    // Calculate the action in the first way
    S1= ho_action(xx, HO_N);  

    // Calculate the difference of the actions in the second way
    for(int i=0; i<HO_N; i++) 
    { 
        x_old=xx[i];
        ho_xx_updatepoint(i);
        dS-=ho_deltaaction(-xx[i]+x_old, i); 
    }

    // Calculate the action in the first way again
    S2= ho_action(xx, HO_N);

    // Print to check if there's a difference
    printf("deltaS using the old way=%f \n", S2-S1);
    printf("deltaS using the new way=%f \n", dS);
    
    exit(0);
}

