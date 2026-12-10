/*
File Name: ints.h
Authors: Muhammad Abdullah, Nicholas Christie, Rohan Pernitsky

Declares interrupt routines, and interrupt types.
*/

#ifndef INTS_H
#define INTS_H


#include "TYPES.H"

#define MASK_ALL_INTERRUPTS 07

/*----- Function: setIpl -----
 PURPOSE: Sets the CPU's interrupt mask to a specified level

 INPUT: mask <int>
		- Interrupt Priority Level to set

 OUTPUT: Old Interrupt Priority Level

 ASSUMPTIONS: 
*/
char setIpl(char mask);

/*----- Function: maskLevelToggle -----
 PURPOSE: Toggles masking for a specific device with the given priority level in the MC68901.

 INPUT: channel <UINT8>
		 - A four bit value that specifies the device to be masked.

 OUTPUT: no

 ASSUMPTIONS: You're mom
*/
void maskLevelToggle(UINT8 channel);

#endif