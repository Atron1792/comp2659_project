/*
File Name: vector.h
Authors: Muhammad Abdullah, Nicholas Christie, Rohan Pernitsky

Declares 
*/

#ifndef VECTOR_H
#define VECTOR_H

#include "super.h"
#include "TYPES.H"

#define VBL_ISR 28

typedef void (*Vector)();


/*----- Function: installVector -----
 PURPOSE: Installs a specified vector

 INPUT: 

 OUTPUT: 

 ASSUMPTIONS: 
*/
Vector installVector(int vectNum, Vector vector);

#endif