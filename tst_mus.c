/*
File Name: tst_mus.c
Authors: Muhammad Abdullah, Nicholas Christie, Rohan Pernitsky

Tests the functionality of the music playback module.
*/

#include <osbind.h>
#include <stdio.h>

#include "music.h"
#include "psg.h"
#include "TYPES.H"

static const MusicNote backgroundBeat[MUSIC_NOTE_COUNT] = {
	{268, 9}, {358, 3}, {268, 6}, {358, 6},
	{179, 3}, {536, 9}, {358, 6}, {451, 6},
	{358, 6}, {402, 6}, {451, 6}, {268, 6},
	{179, 3}, {358, 9}, {402, 6}, {451, 6}
};

static volatile UINT32 *timer = (UINT32 *)0x462;

/*----- Function: getTime -----

 PURPOSE: Pulled from game.c, reads the TOS system timer without leaving supervisor mode active.
  
 INPUT: None

 OUTPUT: UINT32 - Current value of the TOS 70 Hz vertical blank counter.

 ASSUMPTIONS: Supervisor mode is briefly enabled while the timer is read.
*/
static UINT32 getTime()
{
	UINT32 old_ssp, time;

	old_ssp = Super(0);
	time = *timer;
	Super(old_ssp);

	return time;
}

/*----- Function: tstStartMusic -----

 PURPOSE: Tests initialization of background music.

 INPUT: None

 OUTPUT: None

 ASSUMPTIONS: startMusic() has initialized Channel A.
*/
static void tstStartMusic()
{
	UINT8 fine;
	UINT8 coarse;
	UINT8 volume;
	UINT8 mixer;
	UINT16 actualTuning;

	startMusic();
	readPsg(A_fine, &fine);
	readPsg(A_coarse, &coarse);
	readPsg(A_vol, &volume);
	readPsg(MIXER_IO, &mixer);
	actualTuning = ((UINT16)coarse << 8) | fine;

	printf("start music: expected = %u, actual = %u, volume = %u, mixer = %u\n", backgroundBeat[0].tuning, actualTuning, volume, mixer);
}

/*----- Function: tstUpdateMusic -----

 PURPOSE: Demonstrates music playback using elapsed time.

 INPUT: None

 OUTPUT: None

 ASSUMPTIONS: A key press ends the playback demonstration.
*/
static void tstUpdateMusic()
{
	UINT32 timeThen, timeNow, elapsed;

	timeThen = getTime();

	while (!Cconis()) {
		timeNow = getTime();
		elapsed = timeNow - timeThen;

		if (elapsed > 0) {
			updateMusic(elapsed);
			timeThen = timeNow;
		}
	}
	Cconin();
}

/*----- Function: tstStopMusic -----

 PURPOSE: Tests stopping background music.

 INPUT: None

 OUTPUT: None

 ASSUMPTIONS: The PSG volume register is readable.
*/
static void tstStopMusic()
{
	UINT8 volume;

	stopMusic();
	readPsg(A_vol, &volume);
	printf("stop music: channel A volume = %u\n", volume);
}

/*----- Function: main -----

 PURPOSE: Runs the music-module test cases.

 INPUT: None

 OUTPUT: int - Zero after the test cases complete.
*/
int main()
{
	tstStartMusic();
	tstUpdateMusic();
	tstStopMusic();
	printf("MUSIC TESTS COMPLETE.\n");
	return 0;
}