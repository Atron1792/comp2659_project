/*
File Name: tst_rend.c
Authors: Muhammad Abdullah, Nicholas Christie, Rohan Pernitsky

Exercises complete scene rendering using initialized game-model objects.
*/

#include <osbind.h>

#include "TYPES.H"
#include "model.h"
#include "renderer.h"

/*----- Function: main -----

 PURPOSE: Tests rendering of multiple game scenes: initial, jumping and death states.


 INPUT: None

 OUTPUT: int - Zero after the scene is rendered.

 ASSUMPTIONS: The physical framebuffer is valid and both sprites are initialized.
*/
int main()
{
	/* initialize */
	GameMdl mdl;
	Dino dino;
	Cactus cactus;
	mdl.dino = &dino;
	mdl.cactus = &cactus;

	/* scene 1: base */
	initGameMdl(&mdl);
	mdl.base = get_video_base();
	renderGame(&mdl);
	Cconin();

	/* scene 2: jumping */
	dino.y -= 40;
	dino.yVel = -2;
	cactus.x = 320;
	mdl.score = 42;
	renderGame(&mdl);
	Cconin();

	/* scene 3: death */
	cactus.x = -8;
	dino.isDead = 1;
	renderGame(&mdl);
	Cconin();

	clearScreen(mdl.base);
	return 0;
}