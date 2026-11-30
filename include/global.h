/*******************************************************************************
*
* File global.h
*
* Global parameters and arrays
*
*******************************************************************************/
#include "types.h"
#ifndef GLOBAL_H
#define GLOBAL_H

#define PI 3.141592653589793

#define HO_N 64
#define HO_M 1.0
#define HO_W 1.0
#define HO_DELTA 1
#define HO_TAU 100

#define GARCH_A 0.08
#define GARCH_B 0.88
#define T_STUDENT_DOF 5

#if defined MAIN_PROGRAM
  #define EXTERN
#else
  #define EXTERN extern
#endif

EXTERN double xx[HO_N];

#undef EXTERN

#endif

