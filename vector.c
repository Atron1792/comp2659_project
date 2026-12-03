/*
File Name: vector.c
Authors: Muhammad Abdullah, Nicholas Christie, Rohan Pernitsky

Implements 
*/

#include "vector.h"


Vector installVector(int vectNum, Vector vector) {
	Vector orig;
	Vector *vectp = (Vector*)((long) vectNum << 2);
	long old_ssp = Super(0);
	
	orig = *vectp;
	*vectp = vector;
	Super(old_ssp);
	
	return orig;
}

