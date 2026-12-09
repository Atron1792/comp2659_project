/*
File Name: input.h
Authors: Muhammad Abdullah, Nicholas Christie, Rohan Pernitsky

Declares the keyboard polling interface used by the game.
*/

#ifndef INPUT_H
#define INPUT_H

#include "ikbdcode.h"
#include "ints.h"
#include "types.h"

typedef UINT8 SCANCODE;

#define DISABLE_KBD 0x16
#define ENABLE_KBD  0x96

#define RDR_FULL     0x01

#define ESC_MAKE     0x01
#define LSHIFT_MAKE  0x2A
#define RSHIFT_MAKE  0x36

#define ESC_BREAK    0x81
#define LSHIFT_BREAK 0xAA
#define RSHIFT_BREAK 0xB6

/* Mouse constants */
#define MIN_MSE_PKT  0xF8
#define MAX_MSE_PKT  0xFB

#define LF 10
#define CR 13


/*----- Function: hasInput -----

 PURPOSE: Checks whether a keyboard character is available without blocking.

 INPUT: None

 OUTPUT: int - Nonzero when input is available; zero otherwise.
*/
int hasInput();

/*----- Function: getInput -----

 PURPOSE: Reads one pending keyboard character without echoing it.

 INPUT: None

 OUTPUT: char - Character read from the keyboard.

 ASSUMPTIONS: The caller has already confirmed input is available.
*/
char getInput();


/*----- Function:  -----

 PURPOSE: 

 INPUT: 

 OUTPUT: 

 ASSUMPTIONS: 
*/
Vector initKybd();

/*----- Function: restoreKybd -----

 PURPOSE: Restores keyboard

 INPUT: 

 OUTPUT: None

 ASSUMPTIONS: 
*/
void restoreKybd(Vector sysKybdVec);


/*----- Function: readScancode -----

 PURPOSE: 

 INPUT: None

 OUTPUT: 

 ASSUMPTIONS: Assumes already in supervisor mode
*/
SCANCODE readScancode();

/*----- Function: isShift -----

 PURPOSE: 

 INPUT: 

 OUTPUT: 

 ASSUMPTIONS: 
*/
int isShift(SCANCODE code);

/*----- Function: isMouse -----

 PURPOSE: 

 INPUT: 

 OUTPUT: 

 ASSUMPTIONS: 
*/
int isMouse(SCANCODE code);

/*----- Function: isLetter -----

 PURPOSE: 

 INPUT: 

 OUTPUT: 

 ASSUMPTIONS: 
*/
int isLetter(SCANCODE code);

/*----- Function: handleMouse -----

 PURPOSE: 

 INPUT: 

 OUTPUT: 

 ASSUMPTIONS: 
*/
void handleMouse(SCANCODE header);

#endif