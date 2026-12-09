/*
File Name: input.c
Authors: Muhammad Abdullah, Nicholas Christie, Rohan Pernitsky

Encapsulates TOS keyboard polling and keyboard-character retrieval.
*/

#include <osbind.h>

#include "input.h"

#define KYBD_CH_LVL	6
#define KYBD_VECT	70

volatile UINT8 * const IKBD_control = 0xFFFC00;
volatile const UINT8 * const IKBD_status = 0xFFFC00;
volatile const SCANCODE * const IKBD_RDR = 0xFFFC02;


int hasInput() {
	return Cconis();
}

char getInput() {
	return (char)Cnecin();
}


void IKBD_isr(void);

Vector initKybd() {
	Vector sysKybdVec;
	
	maskLevelToggle(KYBD_CH_LVL);
	sysKybdVec = installVector(KYBD_VECT, IKBD_isr);
	maskLevelToggle(KYBD_CHANNEL_LEV);

	return sysKybdVec;
}

void restoreKybd(Vector sysKybdVec) {
	/*
	Functions needed:
	 - keyPressed
	*/
	maskLevelToggle(KYBD_CH_LVL);
	installVector(KYBD_VECT, sysKybdVec);
	maskLevelToggle(KYBD_CH_LVL);
}



SCANCODE readScancode() {
	while (!(*IKBD_status & RDR_FULL));
	return *IKBD_RDR;
}

void handleMouse(SCANCODE header) {
	long old_ssp;
	int dx, dy;
	
	/* Read movement */
	old_ssp = Super(0);
	dx = (signed char)readScancode(); /* Read x-axis movement */
	Super(old_ssp);
	
	old_ssp = Super(0);
	dy = (signed char)readScancode(); /* Read y-axis movement */
	Super(old_ssp);
	
	/* Update mouse position */
	mouseX += dx;
	mouseY += dy;
	
	if (mouseX < 0) {
		mouseX = 0;
	}
	if (mouseX > 639) {
		mouseX = 639;
	}
	
	if (mouseY < 0) {
		mouseY = 0;
	}
	if (mouseY > 399) {
		mouseY = 399;
	}
}


int isMouse(SCANCODE code) {
	return code >= MIN_MSE_PKT && code <= MAX_MSE_PKT;
}

int isLetter(SCANCODE code) {
	return (code >= 'a' && code <= 'z') || (code >= 'A' && code <= 'Z');
}


