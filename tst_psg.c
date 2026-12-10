/*
File Name: tst_psg.c
Authors: Muhammad Abdullah, Nicholas Christie, Rohan Pernitsky

Tests the functionality and input validation of the low-level PSG module.
*/

#include <osbind.h>
#include <stdio.h>

#include "psg.h"
#include "TYPES.H"

/*----- Function: tstReadPsg -----

 PURPOSE: Tests reading valid and invalid PSG registers.

 INPUT: None

 OUTPUT: None

 ASSUMPTIONS: The PSG test hardware is available.
*/
static void tstReadPsg()
{
	UINT8 value;

	printf("read valid register: %d\n", readPsg(MIXER_IO, &value));
	printf("read invalid register: %d\n", readPsg(16, &value));
	printf("read null destination: %d\n", readPsg(MIXER_IO, (UINT8 *)0));
}

/*----- Function: tstWritePsg -----

 PURPOSE: Tests writing valid and invalid PSG registers.

 INPUT: None

 OUTPUT: None

 ASSUMPTIONS: Valid writes are readable through readPsg().
*/
static void tstWritePsg()
{
	UINT8 value;

	writePsg(A_vol, 9);
	readPsg(A_vol, &value);
	printf("write valid register: volume = %u\n", value);

	writePsg(16, 15);
	printf("invalid register write ignored\n");
}

/*----- Function: tstSetTone -----

 PURPOSE: Tests tone configuration and input validation.

 INPUT: None

 OUTPUT: None

 ASSUMPTIONS: Tone tuning uses a 12-bit value.
*/
static void tstSetTone()
{
	UINT8 fine;
	UINT8 coarse;

	setTone(CHANNEL_A, 0x0ABC);
	readPsg(A_fine, &fine);
	readPsg(A_coarse, &coarse);
	printf("Tone valid: fine = %u, coarse = %u\n", fine, coarse);

	setTone(CHANNEL_C, 4095);
	readPsg(C_fine, &fine);
	readPsg(C_coarse, &coarse);
	printf("Tone C maximum: fine = %u, coarse = %u\n", fine, coarse);

	setTone(CHANNEL_C, 4096);
	readPsg(C_fine, &fine);
	readPsg(C_coarse, &coarse);
	printf("Invalid tone ignored: fine = %u, coarse = %u\n", fine, coarse);

	setTone(3, 100);
	readPsg(C_fine, &fine);
	readPsg(C_coarse, &coarse);
	printf("Invalid tone channel ignored: fine = %u, coarse = %u\n", fine, coarse);
}

/*----- Function: tstSetVolume -----

 PURPOSE: Tests volume configuration and input validation.

 INPUT: None

 OUTPUT: None

 ASSUMPTIONS: Fixed volume values range from 0 to 15.
*/
static void tstSetVolume()
{
	UINT8 value;

	setVolume(CHANNEL_B, 12);
	readPsg(B_vol, &value);
	printf("Valid volume: channel B = %u\n", value);

	setVolume(CHANNEL_B, 16);
	readPsg(B_vol, &value);
	printf("Invalid volume ignored: channel B = %u\n", value);

	setVolume(3, 10);
	readPsg(C_vol, &value);
	printf("Invalid volume channel ignored: channel C = %u\n", value);
}

/*----- Function: tstEnableChannel -----

 PURPOSE: Tests enabling and disabling channel tone and noise.

 INPUT: None

 OUTPUT: None

 ASSUMPTIONS: Mixer tone and noise enable bits are active-low.
*/
static void tstEnableChannel()
{
	UINT8 mixer;

	enableChannel(CHANNEL_A, TONE_ON, NOISE_OFF);
	readPsg(MIXER_IO, &mixer);
	printf("channel A tone on: mixer = %u\n", mixer);

	enableChannel(CHANNEL_C, TONE_OFF, NOISE_ON);
	readPsg(MIXER_IO, &mixer);
	printf("channel C noise on: mixer = %u\n", mixer);

	enableChannel(3, TONE_ON, NOISE_ON);
	readPsg(MIXER_IO, &mixer);
	printf("Invalid mixer channel ignored: mixer = %u\n", mixer);

	enableChannel(CHANNEL_A, 2, NOISE_OFF);
	readPsg(MIXER_IO, &mixer);
	printf("Invalid tone flag ignored: mixer = %u\n", mixer);

	enableChannel(CHANNEL_A, TONE_ON, 2);
	readPsg(MIXER_IO, &mixer);
	printf("Invalid noise flag ignored: mixer = %u\n", mixer);
}

/*----- Function: tstSetNoise -----

 PURPOSE: Tests noise generator tuning and input validation.

 INPUT: None

 OUTPUT: None

 ASSUMPTIONS: Noise tuning values range from 0 to 31.
*/
static void tstSetNoise()
{
	UINT8 value;

	setNoise(0);
	readPsg(NOISE, &value);
	printf("Minimum noise tuning: %u\n", value);

	setNoise(15);
	readPsg(NOISE, &value);
	printf("Valid noise tuning: %u\n", value);

	setNoise(31);
	readPsg(NOISE, &value);
	printf("Maximum noise tuning: %u\n", value);

	setNoise(32);
	readPsg(NOISE, &value);
	printf("Invalid noise tuning ignored: %u\n", value);
}

/*----- Function: tstSetEnvelope -----

 PURPOSE: Tests configuring the PSG envelope generator.

 INPUT: None

 OUTPUT: None

 ASSUMPTIONS: Valid envelope shape constants are supported by the PSG.
*/
static void tstSetEnvelope()
{
	UINT8 fine;
	UINT8 coarse;
	UINT8 shape;

	setEnvelope(HOLD, 0x1234);
	readPsg(ENVELOPE_FINE, &fine);
	readPsg(ENVELOPE_COARSE, &coarse);
	readPsg(ENVELOPE_SHAPE, &shape);
	printf("envelope hold: fine = %u, coarse = %u, shape = %u\n", fine, coarse, shape);

	setEnvelope(99, 0xFFFF);
}

/*----- Function: tstStopSound -----

 PURPOSE: Tests silencing all PSG sound production.

 INPUT: None

 OUTPUT: None

 ASSUMPTIONS: Mixer and volume registers are readable.
*/
static void tstStopSound()
{
	UINT8 mixer;
	UINT8 volume;

	stopSound();
	readPsg(MIXER_IO, &mixer);
	readPsg(A_vol, &volume);
	printf("stop sound: mixer = %u, volume A = %u\n", mixer, volume);
}

/*----- Function: main -----

 PURPOSE: Runs the PSG-module test cases.

 INPUT: None

 OUTPUT: int - Zero after the test cases complete.
*/
int main()
{
	tstReadPsg();
	Cconin();
	tstWritePsg();
	Cconin();
	tstSetTone();
	Cconin();
	tstSetVolume();
	Cconin();
	tstEnableChannel();
	Cconin();
	tstSetNoise();
	Cconin();
	tstSetEnvelope();
	Cconin();
	tstStopSound();
	printf("PSG TESTS COMPLETE.\n");
	return 0;
}