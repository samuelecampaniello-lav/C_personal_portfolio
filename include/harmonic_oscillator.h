#ifndef HARMONIC_OSCILLATOR_H
#define HARMONIC_OSCILLATOR_H

#ifndef HARMONIC_OSCILLATOR_C

extern double correlator (int distance);
extern double autocorrelation (double observable[], int N_s, int t_markov);
extern void   JK(double data[], int length);
extern void   JK_correlator(double corr[], int bins);

extern double ho_action (double vector[], int length);
extern double ho_deltaaction (double diff, int index);
extern double ho_deltaenergy (double c_1, double c_2, double c_3);
extern double ho_matrixelement (double c, double E, int t);

extern void   ho_xx_updatepoint (int index);
extern void   ho_xx_sweep();
extern void   ho_xx_binnedcorrelator (double corr[], int bins);

#endif

#endif
