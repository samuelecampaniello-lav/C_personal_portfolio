/*******************************************************************************
*
* File harmonic_oscillator.c
*
* Physical functions for Computational Physics Lab part 1. 
* The externally accessible functions are:
*
*   correlator
*   autocorrelation
*   JK
*   JK_correlator
*   ho_action
*   ho_deltaaction
*   ho_deltaenergy
*   ho_matrixelement 
*   ho_xx_updatepoint
*   ho_xx_sweep
*   ho_xx_binnedcorrelator
*
* ho_ means the functions was thought for the harmonic oscillator, 
*     therefore it may need adjustments to adapt to other physical phenomena
* xx_ means the functions modifies the values of the global xx vector
* 
* Further explanations of the functions are available above them
*
* Author: Samuele Campaniello
*
*******************************************************************************/

#define HARMONIC_OSCILLATOR_C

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


// Calculates the correlator of xx at a given distance
double correlator (int distance) 
{
    double avg=0;    
    for (int i=0; i<HO_N; i++) { avg += xx[(i+distance)%HO_N]*xx[i]; }
    return avg/HO_N;
}

// Calculates the autocorrelation in a series of data given the markov distance
double autocorrelation (double observable[], int N_s, int t_markov)
{
    double gamma=0;
    double obs_avg=0;

    // Calculate the avg
    for (int j=0; j<N_s; j++) { obs_avg += observable[j]; }
    obs_avg /= N_s;

    // Calculate the autocorrelation at a given distance t_markov
    for (int i=0; i<N_s-t_markov; i++)
    {
        gamma += (observable[i]*observable[i+t_markov]) - (obs_avg*obs_avg);
    }

    return gamma/(N_s-t_markov);
}

// Derives the jackknife set given the variable vector and its length
void JK(double data[], int length) 
{
    // Calculate the average
    double avg=0;
    for (int i=0; i<length; i++) { avg+=data[i]; }
    avg/=length;

    // Overwrite the JK cluster
    for (int i=0; i<length; i++) 
    { 
        data[i] = avg - ( (data[i]-avg)/(length-1) );
    }
    return;
}

// Applies the jackknife procedure to the correlator (or similarly constructed matrices), given the number of bins
void JK_correlator(double corr[], int bins)
{
    double C[bins];
    
    for (int t=0; t<HO_N/2; t++)
    {    
        for (int i=0; i<bins; i++) { C[i]=corr[t+(HO_N/2)*i]; }
        JK(C,bins);
        for (int i=0; i<bins; i++) { corr[t+(HO_N/2)*i]=C[i]; }
    }
    return;
}


// Calculates the discretized action of a harmonic oscillator with given parameters 
double ho_action (double vector[], int length)
{
    double S=0;
    for (int i=0; i<length; i++)
    {
        S += 0.5*HO_M *(vector[(i+1)%length]-vector[i])*(vector[(i+1)%length]-vector[i]);
        S += 0.5*HO_M*HO_W*HO_W *vector[i]*vector[i];
    }
    
    return S;
}

// Calculates the difference in action after a changed pt in the h.o.
double ho_deltaaction (double diff, int i)
{
    double dS=0;
    dS = HO_M/2*diff*( (HO_W*HO_W +2)*(2*xx[i]+diff) -2*xx[(i+HO_N-1)%HO_N] -2*xx[(i+1)%HO_N] );
    
    return dS;
}

// Calculate the delta E for a harmonic oscillator, given the correlator
double ho_deltaenergy (double c_1, double c_2, double c_3)
{ 
    return acosh( (c_1+c_3)/(2*c_2) ); 
}

// Calculate the matrix element given the correlator, the energy and t
double ho_matrixelement (double c, double E, int t)
{ 
    return sqrt( (c*exp(HO_N/2*E))/(2*cosh((HO_N/2-t)*E)) ); 
}


// Updates a single point of xx with metropolis method
void ho_xx_updatepoint (int index)
{
    // Declare variables
    double deltax=0;
    double r[2];
    
    // Pick 2 random numbers
    ranlxd(r, 2);

    // Choose acceptance threshold
    deltax=2*HO_DELTA*(r[0]-0.5);

    // Update the point (or don't)
    if (exp( -ho_deltaaction(deltax, index) )>r[1]) { xx[index]+= deltax; }
    return;
}

// Updates all the points of xx
void ho_xx_sweep ()
{
    for (int i=0; i<HO_N; i++) { ho_xx_updatepoint (i); }
    return;
}

// Calculates the binned correlator of xx at all distances, prints it on a vector
void ho_xx_binnedcorrelator (double corr[], int bins) 
{
    // Each bin corresponds to a row of a matrix, contains all distances
    for (int row=0; row<bins; row++) 
    {
        
        // Average over a single bin, all distances
        for (int i=0; i<HO_TAU; i++) 
        {
            for (int dist=0; dist<HO_N/2; dist++) 
            { 
                corr[(HO_N/2)*row + dist]+=correlator(dist); 
            }
            ho_xx_sweep();
        }
        for (int dist=0; dist<HO_N/2; dist++) { corr[(HO_N/2)*row + dist]/=HO_TAU; }

    }
    return;
}
