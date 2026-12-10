/*
File Name: vector.c
Authors: Muhammad Abdullah, Nicholas Christie, Rohan Pernitsky

Implements 
*/

#include "vector.h"


Vector installVector(int vectNum, Vector vector) {
	Vector orig;
	Vector *vectp = (Vector*)((long) vectNum << 2);
	UINT32 old_ssp = Su(0);
	
	orig = *vectp;
	*vectp = vector;
	Su(old_ssp);
	
	return orig;
}

