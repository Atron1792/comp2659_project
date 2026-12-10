/*
File Name: tst_mvnt.c
Authors: Muhammad Abdullah, Nicholas Christie, Rohan Pernitsky

Demonstrates dinosaur jumping, cactus movement, rendering, and collision.
*/

#include <osbind.h>
#include <stdio.h>

#include "asynch.h"
#include "cond.h"
#include "model.h"
#include "raster.h"
#include "renderer.h"

/*----- Function: initMovementModel -----

 PURPOSE: Initializes the model for movement testing.

 INPUT: model(GameMdl *) - Game model.
		dino(Dino *) - Dinosaur object.
		cactus(Cactus *) - Cactus object.

 OUTPUT: None

 ASSUMPTIONS: All pointers are valid.
*/
static void initMovementModel(GameMdl *model, Dino *dino, Cactus *cactus)
{
	model->dino = dino;
	model->cactus = cactus;

	initGameMdl(model);
	model->base = get_video_base();

	initCactus(cactus, 640 - CACTUS_WIDTH, FLOOR_Y - CACTUS_HEIGHT, -4);
}

/*----- Function: main -----

 PURPOSE: Demonstrates movement, rendering, and collision handling.

 INPUT: None

 OUTPUT: int - Zero after the demonstration completes.

 ASSUMPTIONS: The physical framebuffer is valid.
*/
int main()
{
	int counter;
	GameMdl model;
	Dino dino;
	Cactus cactus;

	initMovementModel(&model, &dino, &cactus);

	/* movement demonstration */
	for (counter = 0; counter < 160; counter++) {
		onJumpRequest(&model);
		moveDino(model.dino);
		moveCactus(model.cactus);

		renderGame(&model);
		Vsync();
	}

	/* collision demonstration */
	cactus.x = dino.x;
	cactus.y = dino.y;

	printf("Collision detected: %d\n", checkCollision(&model));
	onCollision(&model);
	printf("Game status after collision: 0x%X\n", model.gameStatus);

	return 0;
}