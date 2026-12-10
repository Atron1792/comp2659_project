/*
File Name: input.h
Authors: Muhammad Abdullah, Nicholas Christie, Rohan Pernitsky

Declares the keyboard polling interface used by the game.
*/

#ifndef INPUT_H
#define INPUT_H

/*#include "game.h"*/
#include "raster.h"
#include "ikbdcode.h"
#include "vector.h"
#include "ints.h"
#include "types.h"

typedef UINT8 SCANCODE;

/* Mouse stuff */
#define MSE_MOVE_DIST 4

/**
 * PURPOSE: Provides both compass and body relative directions that can be used
 * interchangeably.
 */
typedef enum {
	M_UP    =  2,
	M_DOWN  = -2,
	M_NONE  =  0,
	M_RIGHT =  1,
	M_LEFT  = -1
} Direction;

typedef struct {
	const UINT8 *unshift;
	const UINT8 *shift;
	const UINT8 *capslock;
	const UINT8 *ctrl;
	const UINT8 *alt;
} KybdTransTables;

typedef struct {
	UINT16 x, y;
	int leftClick;  /* Used as a boolean flag */
	int rightClick; /* Used as a boolean flag */
	int posChange;  /* Used as a boolean flag */
} Mouse;

extern Mouse mouse;

/**
 * @brief Checks if a left or right mouse click has happened with the given
 * mouse.
 * @details The mouse's click status will be reset after being checked.
 * 
 * @param mouse The mouse object to check for clicking.
 * @return TRUE if the mouse has been clicked; FALSE otherwise.
 */
#define mouseClick() (mouseLclick() || mouseRclick())


/* Character contants */
#define NO_KEY        -1 /* Represents lack of key press */

#define SIZE_KEY_BUFF 256

#define ESC_CHAR      0x1B
#define DEL_CHAR      0x7F
#define DC1_CHAR      0x11
#define DC2_CHAR      0x12
#define DC3_CHAR      0x13
#define DC4_CHAR      0x14
#define NAK_CHAR      0x15
#define RS_CHAR       0x1E
#define ETB_CHAR      0x17
#define CAN_CHAR      0x18
#define EM_CHAR       0x19
#define DLE_CHAR      0x10
#define US_CHAR	      0x1F
#define GS_CHAR       0x1D
#define ENQ_CHAR      0x05
#define SI_CHAR       0x0F
#define SOH_CHAR      0x01
#define EOT_CHAR      0x04
#define ACK_CHAR      0x06
#define FS_CHAR       0x1C
#define SUB_CHAR      0x1A
#define ETX_CHAR      0x03
#define SYN_CHAR      0x16
#define STX_CHAR      0x02
#define SO_CHAR       0x0E

#define SCANCODE_TO_ASCII_LEN 128


#define ALT_CODE      0x08
#define CAPS_CODE     0x10
#define CTRL_CODE     0x04
#define LSHIFT_CODE   0x02
#define RSHIFT_CODE   0x01

#define DISABLE_KBD   0x16
#define ENABLE_KBD    0x96

#define RDR_FULL      0x01

#define ESC_MAKE      0x01
#define LSHIFT_MAKE   0x2A
#define RSHIFT_MAKE   0x36

#define ESC_BREAK     0x81
#define LSHIFT_BREAK  0xAA
#define RSHIFT_BREAK  0xB6

/* Mouse constants */
#define MIN_MSE_PKT   0xF8
#define MAX_MSE_PKT   0xFB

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

/**
 * @brief Returns a value from the keyboard.
 * @details It does not block for input.
 * 
 * @return A 32-bit number where the bottom 8-bits is the ASCII code
 * corresponding to a key that was pressed and the bits 16-23 correspond to the
 * physical location of the key on the keyboard (the scancode). All other bits
 * are guaranteed to be zero.
 */
UINT32 getKybdRaw(void);


/*----- Function: initKybd -----

 PURPOSE: 

 INPUT: 

 OUTPUT: 

 ASSUMPTIONS: 
*/
Vector initKybd();

/*----- Function: restoreKybd -----

 PURPOSE: Restores keyboard

 INPUT: sysKybdVec <Vector> 

 ASSUMPTIONS: 
*/
void restoreKybd(Vector sysKybdVec);

/*----- Function: initKybd -----

 PURPOSE: Empties all the keyboard buffers

*/
void flushKybd();


/**
 * @brief Returns if a key is being pressed or not.
 * 
 * @return TRUE if a key is being pressed; FALSE otherwise.
 */
UINT8 keyPressed(void);

/**
 * @brief Checks if a left mouse click has happened.
 * @details The mouse's left click status will be reset after being checked.
 * 
 * @param mouse The mouse object to check for clicking.
 * @return TRUE if the mouse has been clicked; FALSE otherwise.
 */
int mouseLclick(void);

/**
 * @brief Checks if a right mouse click has happened.
 * @details The mouse's right click status will be reset after being checked.
 * 
 * @return TRUE if the mouse has been clicked; FALSE otherwise.
 */
int mouseRclick(void);

/**
 * @brief Checks if the mouse has moved since last getting the position of it.
 * @details Once the mouse has been moved, the subroutine will always indicate
 * the mouse has moved until the actual values have been read.
 * 
 * @return TRUE if the mouse has been moved; FALSE otherwise.
 */
int mouseMoved(void);

/**
 * @brief Returns the mouse's current position by reference.
 * @details The intean specifying if movement has occurred will be reset.
 * 
 * @param x Returns the current x position of the mouse.
 * @param y Returns the current y position of the mouse.
 */
void getMousePos(int *x, int *y);

/**
 * @brief Sets the mouse position to the provided coordinates.
 * 
 * @param x The desired x position of the mouse.
 * @param y The desired y position of the mouse.
 * @return TRUE if the coordinates are valid; FALSE otherwise.
 */
int setMousePos(int x, int y);

/**
 * @brief Adjusts the mouse position by the provided x and y deltas.
 * @details If the resultant coordinates are out of range, they will be modified
 * to their closest valid values.
 * 
 * @param deltaX The desired adjustment of the x position of the mouse.
 * @param deltaY The desired adjustment of the y position of the mouse.
 */
void setRelMousePos(int deltaX, int deltaY);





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