/*******************************************************************************
*
* File 1_1_TryAction.c
*
* Fills a xx tipe vector with numbers and calculates the action, then prints both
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
    double S=0;

    // Initialize random
    rlxd_init(1,3270);

    // Fill vector (hot)
    ranlxd(xx, HO_N);
    // Else fill vector (cold)
    // for (int i=0; i<HO_N; i++) { xx[i]=0; }

    // Print xx to check
    printf("Given the xx vector:\n");
    for (int i=0; i<HO_N; i++) { printf("%f\n", xx[i]); }
    
    // Calculate the action
    S=ho_action(xx, HO_N);
    printf("\nThe action of a harmonic oscillator is:\n");
    printf("S = %f \n", S);

    exit(0);
}



