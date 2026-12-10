/*
File Name: input.c
Authors: Muhammad Abdullah, Nicholas Christie, Rohan Pernitsky

Encapsulates TOS keyboard polling and keyboard-character retrieval.
*/
#include <stddef.h>
#include <osbind.h>

#include "input.h"

#define KYBD_CH_LVL	6
#define KYBD_VECT	70

#define SCANCODE_BUFFER_SHIFT_VAL 24

enum {
	CAPS_IDLE     = 0,
	CAPS_PRESSED  = 1,
	CAPS_RELEASED = 2,
	CAPS_RESET    = 3
} capsState = CAPS_IDLE;

const UINT8 UNSHIFT_SCANCODE_TO_ASCII[SCANCODE_TO_ASCII_LEN] = {
	0			/* Unutilized.*/,
	ESC_CHAR	/* 0x01 */,
	'1'			/* 0x02*/,
	'2'			/* 0x03 */,
	'3'			/* 0x04 */,
	'4'			/* 0x05 */,
	'5'			/* 0x06	*/,
	'6'			/* 0x07 */,
	'7'			/* 0x08 */,
	'8'			/* 0x09 */,
	'9'			/* 0x0A */,
	'0'			/* 0x0B */,
	'-'			/* 0x0C */,
	'='			/* 0x0D */,
	'\b'		/* 0x0E */,
	'	'		/* 0x0F */,
	'q'			/* 0x10 */,
	'w'			/* 0x11 */,
	'e'			/* 0x12 */,
	'r'			/* 0x13 */,
	't'			/* 0x14 */,
	'y'			/* 0x15 */,
	'u'			/* 0x16 */,
	'i'			/* 0x17 */,
	'o'			/* 0x18 */,
	'p'			/* 0x19 */,
	'['			/* 0x1A */,
	']'			/* 0x1B */,
	'\r'		/* 0x1C */,
	0			/* 0x1D */,
	'a'			/* 0x1E */,
	's'			/* 0x1F */,
	'd'			/* 0x20 */,
	'f'			/* 0x21 */,
	'g'			/* 0x22 */,
	'h'			/* 0x23 */,
	'j'			/* 0x24 */,
	'k'			/* 0x25 */,
	'l'			/* 0x26 */,
	';'			/* 0x27 */,
	'\''		/* 0x28 */,
	'`'			/* 0x29 */,
	0			/* 0x2A */,
	'\\'		/* 0x2B */,
	'z'			/* 0x2C */,
	'x'			/* 0x2D */,
	'c'			/* 0x2E */,
	'v'			/* 0x2F */,
	'b'			/* 0x30 */,
	'n'			/* 0x31 */,
	'm'			/* 0x32 */,
	','			/* 0x33 */,
	'.'			/* 0x34 */,
	'/'			/* 0x35 */,
	0			/* 0x36 */,
	0			/* Unutilized */,
	0			/* 0x38 */,
	' '			/* 0x39 */,
	0			/* 0x3A */,
	0			/* 0x3B */,
	0			/* 0x3C */,
	0			/* 0x3D */,
	0			/* 0x3E */,
	0			/* 0x3F */,
	0			/* 0x40 */,
	0			/* 0x41 */,
	0			/* 0x42 */,
	0			/* 0x43 */,
	0			/* 0x44 */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* 0x47 */,
	0			/* 0x48 */,
	0			/* Unutilized */,
	'-'			/* 0x4A */,
	0			/* 0x4B */,
	0			/* Unutilized */,
	0			/* 0x4D */,
	'+'			/* 0x4E */,
	0			/* Unutilized */,
	0			/* 0x50 */,
	0			/* Unutilized */,
	0			/* 0x52 */,
	DEL_CHAR	/* 0x53 */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Not present on US keyboard */,
	0			/* 0x61 */,
	0			/* 0x62 */,
	'('			/* 0x63 */,
	')'			/* 0x64 */,
	'/'			/* 0x65 */,
	'*'			/* 0x66 */,
	'7'			/* 0x67 */,
	'8'			/* 0x68 */,
	'9'			/* 0x69 */,
	'4'			/* 0x6A */,
	'5'			/* 0x6B */,
	'6'			/* 0x6C */,
	'1'			/* 0x6D */,
	'2'			/* 0x6E */,
	'3'			/* 0x6F */,
	'0'			/* 0x70 */,
	'.'			/* 0x71 */,
	'\r'		/* 0x72 */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */
};

const UINT8 SHIFT_SCANCODE_TO_ASCII[SCANCODE_TO_ASCII_LEN] = {
	0			/* Non-existant*/,
	ESC_CHAR	/* 0x01 */,
	'!'			/* 0x02 */,
	'@'			/* 0x03 */,
	'#'			/* 0x04 */,
	'$'			/* 0x05 */,
	'%'			/* 0x06 */,
	'^'			/* 0x07 */,
	'&'			/* 0x08 */,
	'*'			/* 0x09 */,
	'('			/* 0x0A */,
	')'			/* 0x0B */,
	'_'			/* 0x0C */,
	'+'			/* 0x0D */,
	'\b'		/* 0x0E */,
	'	'		/* 0x0F */,
	'Q'			/* 0x10 */,
	'W'			/* 0x11 */,
	'E'			/* 0x12 */,
	'R'			/* 0x13 */,
	'T'			/* 0x14 */,
	'Y'			/* 0x15 */,
	'U'			/* 0x16 */,
	'I'			/* 0x17 */,
	'O'			/* 0x18 */,
	'P'			/* 0x19 */,
	'{'			/* 0x1A */,
	'}'			/* 0x1B */,
	'\r'		/* 0x1C */,
	0			/* 0x1D */,
	'A'			/* 0x1E */,
	'S'			/* 0x1F */,
	'D'			/* 0x20 */,
	'F'			/* 0x21 */,
	'G'			/* 0x22 */,
	'H'			/* 0x23 */,
	'J'			/* 0x24 */,
	'K'			/* 0x25 */,
	'L'			/* 0x26 */,
	':'			/* 0x27 */,
	'"'			/* 0x28 */,
	'`'			/* 0x29 */,
	0			/* 0x2A */,
	'|'			/* 0x2B */,
	'Z'			/* 0x2C */,
	'X'			/* 0x2D */,
	'C'			/* 0x2E */,
	'V'			/* 0x2F */,
	'B'			/* 0x30 */,
	'N'			/* 0x31 */,
	'M'			/* 0x32 */,
	'<'			/* 0x33 */,
	'>'			/* 0x34 */,
	'?'			/* 0x35 */,
	0			/* 0x36 */,
	0			/* Unutilized */,
	0			/* 0x38 */,
	' '			/* 0x39 */,
	0			/* 0x3A */,
	0			/* 0x3B */,
	0			/* 0x3C */,
	0			/* 0x3D */,
	0			/* 0x3E */,
	0			/* 0x3F */,
	0			/* 0x40 */,
	0			/* 0x41 */,
	0			/* 0x42 */,
	0			/* 0x43 */,
	0			/* 0x44 */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	'7'			/* 0x47 */,
	'8'			/* 0x48 */,
	0			/* Unutilized */,
	'-'			/* 0x4A */,
	'4'			/* 0x4B */,
	0			/* Unutilized */,
	'6'			/* 0x4D */,
	'+'			/* 0x4E */,
	0			/* Unutilized */,
	'2'			/* 0x50 */,
	0			/* Unutilized */,
	'0'			/* 0x52 */,
	DEL_CHAR	/* 0x53 */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Not present on US keyboard */,
	0			/* 0x61 */,
	0			/* 0x62 */,
	'('			/* 0x63 */,
	')'			/* 0x64 */,
	'/'			/* 0x65 */,
	'*'			/* 0x66 */,
	'7'			/* 0x67 */,
	'8'			/* 0x68 */,
	'9'			/* 0x69 */,
	'4'			/* 0x6A */,
	'5'			/* 0x6B */,
	'6'			/* 0x6C */,
	'1'			/* 0x6D */,
	'2'			/* 0x6E */,
	'3'			/* 0x6F */,
	'0'			/* 0x70 */,
	'.'			/* 0x71 */,
	'\r'		/* 0x72 */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */
};

const UINT8 CAPSLOCK_SCANCODE_TO_ASCII[SCANCODE_TO_ASCII_LEN] = {
	0			/* Non-existant */,
	ESC_CHAR	/* 0x01 */,
	'1'			/* 0x02*/,
	'2'			/* 0x03 */,
	'3'			/* 0x04 */,
	'4'			/* 0x05 */,
	'5'			/* 0x06	*/,
	'6'			/* 0x07 */,
	'7'			/* 0x08 */,
	'8'			/* 0x09 */,
	'9'			/* 0x0A */,
	'0'			/* 0x0B */,
	'-'			/* 0x0C */,
	'='			/* 0x0D */,
	'\b'		/* 0x0E */,
	'	'		/* 0x0F */,
	'Q'			/* 0x10 */,
	'W'			/* 0x11 */,
	'E'			/* 0x12 */,
	'R'			/* 0x13 */,
	'T'			/* 0x14 */,
	'Y'			/* 0x15 */,
	'U'			/* 0x16 */,
	'I'			/* 0x17 */,
	'O'			/* 0x18 */,
	'P'			/* 0x19 */,
	'['			/* 0x1A */,
	']'			/* 0x1B */,
	'\r'		/* 0x1C */,
	0			/* 0x1D */,
	'A'			/* 0x1E */,
	'S'			/* 0x1F */,
	'D'			/* 0x20 */,
	'F'			/* 0x21 */,
	'G'			/* 0x22 */,
	'H'			/* 0x23 */,
	'J'			/* 0x24 */,
	'K'			/* 0x25 */,
	'L'			/* 0x26 */,
	';'			/* 0x27 */,
	'\''		/* 0x28 */,
	'`'			/* 0x29 */,
	0			/* 0x2A */,
	'\\'		/* 0x2B */,
	'Z'			/* 0x2C */,
	'X'			/* 0x2D */,
	'C'			/* 0x2E */,
	'V'			/* 0x2F */,
	'B'			/* 0x30 */,
	'N'			/* 0x31 */,
	'M'			/* 0x32 */,
	','			/* 0x33 */,
	'.'			/* 0x34 */,
	'/'			/* 0x35 */,
	0			/* 0x36 */,
	0			/* Unutilized */,
	0			/* 0x38 */,
	' '			/* 0x39 */,
	0			/* 0x3A */,
	0			/* 0x3B */,
	0			/* 0x3C */,
	0			/* 0x3D */,
	0			/* 0x3E */,
	0			/* 0x3F */,
	0			/* 0x40 */,
	0			/* 0x41 */,
	0			/* 0x42 */,
	0			/* 0x43 */,
	0			/* 0x44 */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* 0x47 */,
	0			/* 0x48 */,
	0			/* Unutilized */,
	'-'			/* 0x4A */,
	0			/* 0x4B */,
	0			/* Unutilized */,
	0			/* 0x4D */,
	'+'			/* 0x4E */,
	0			/* Unutilized */,
	0			/* 0x50 */,
	0			/* Unutilized */,
	0			/* 0x52 */,
	DEL_CHAR	/* 0x53 */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Not present on US keyboard */,
	0			/* 0x61 */,
	0			/* 0x62 */,
	'('			/* 0x63 */,
	')'			/* 0x64 */,
	'/'			/* 0x65 */,
	'*'			/* 0x66 */,
	'7'			/* 0x67 */,
	'8'			/* 0x68 */,
	'9'			/* 0x69 */,
	'4'			/* 0x6A */,
	'5'			/* 0x6B */,
	'6'			/* 0x6C */,
	'1'			/* 0x6D */,
	'2'			/* 0x6E */,
	'3'			/* 0x6F */,
	'0'			/* 0x70 */,
	'.'			/* 0x71 */,
	'\r'		/* 0x72 */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */
};

const UINT8 CTRL_SCANCODE_TO_ASCII[SCANCODE_TO_ASCII_LEN] = {
	0			/* Non-existant */,
	ESC_CHAR	/* 0x01 */,
	DC1_CHAR	/* 0x02 */,
	0			/* 0x03 */,
	DC3_CHAR	/* 0x04 */,
	DC4_CHAR	/* 0x05 */,
	NAK_CHAR	/* 0x06 */,
	RS_CHAR		/* 0x07 */,
	ETB_CHAR	/* 0x08 */,
	CAN_CHAR	/* 0x09 */,
	EM_CHAR		/* 0x0A */,
	DLE_CHAR	/* 0x0B */,
	US_CHAR		/* 0x0C */,
	GS_CHAR		/* 0x0D */,
	'\b'		/* 0x0E */,
	'\t'		/* 0x0F */,
	DC1_CHAR	/* 0x10 */,
	ETB_CHAR	/* 0x11 */,
	ENQ_CHAR	/* 0x12 */,
	DC2_CHAR	/* 0x13 */,
	DC4_CHAR	/* 0x14 */,
	EM_CHAR		/* 0x15 */,
	NAK_CHAR	/* 0x16 */,
	'\t'		/* 0x17 */,
	SI_CHAR		/* 0x18 */,
	DLE_CHAR	/* 0x19 */,
	ESC_CHAR	/* 0x1A */,
	GS_CHAR		/* 0x1B */,
	'\n'		/* 0x1C */,
	0			/* 0x1D */,
	SOH_CHAR	/* 0x1E */,
	DC3_CHAR	/* 0x1F */,
	EOT_CHAR	/* 0x20 */,
	ACK_CHAR	/* 0x21 */,
	'\a'		/* 0x22 */,
	'\b'		/* 0x23 */,
	'\n'		/* 0x24 */,
	'\v'		/* 0x25 */,
	'\f'		/* 0x26 */,
	ESC_CHAR	/* 0x27 */,
	'\a'		/* 0x28 */,
	0			/* 0x29 */,
	0			/* 0x2A */,
	FS_CHAR		/* 0x2B */,
	SUB_CHAR	/* 0x2C */,
	CAN_CHAR	/* 0x2D */,
	ETX_CHAR	/* 0x2E */,
	SYN_CHAR	/* 0x2F */,
	STX_CHAR	/* 0x30 */,
	SO_CHAR		/* 0x31 */,
	'\r'		/* 0x32 */,
	'\f'		/* 0x33 */,
	SO_CHAR		/* 0x34 */,
	SI_CHAR		/* 0x35 */,
	0			/* 0x36 */,
	0			/* Unutilized */,
	0			/* 0x38 */,
	0			/* 0x39 */,
	0			/* 0x3A */,
	0			/* 0x3B */,
	0			/* 0x3C */,
	0			/* 0x3D */,
	0			/* 0x3E */,
	0			/* 0x3F */,
	0			/* 0x40 */,
	0			/* 0x41 */,
	0			/* 0x42 */,
	0			/* 0x43 */,
	0			/* 0x44 */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* 0x47 */,
	0			/* 0x48 */,
	0			/* Unutilized */,
	US_CHAR		/* 0x4A */,
	0			/* 0x4B */,
	0			/* Unutilized */,
	0			/* 0x4D */,
	'\v'		/* 0x4E */,
	0			/* Unutilized */,
	0			/* 0x50 */,
	0			/* Unutilized */,
	0			/* 0x52 */,
	US_CHAR		/* 0x53 */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Not present on US keyboard */,
	0			/* 0x61 */,
	0			/* 0x62 */,
	'\b'		/* 0x63 */,
	'\t'		/* 0x64 */,
	SI_CHAR		/* 0x65 */,
	'\n'		/* 0x66 */,
	ETB_CHAR	/* 0x67 */,
	CAN_CHAR	/* 0x68 */,
	EM_CHAR		/* 0x69 */,
	DC4_CHAR	/* 0x6A */,
	NAK_CHAR	/* 0x6B */,
	RS_CHAR		/* 0x6C */,
	DC1_CHAR	/* 0x6D */,
	0			/* 0x6E */,
	DC3_CHAR	/* 0x6F */,
	DLE_CHAR	/* 0x70 */,
	SO_CHAR		/* 0x71 */,
	'\n'		/* 0x72 */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */
};

const UINT8 ALT_SCANCODE_TO_ASCII[SCANCODE_TO_ASCII_LEN] = {
	0			/* Non-existant */,
	ESC_CHAR	/* 0x01 */,
	0			/* 0x02 */,
	0			/* 0x03 */,
	0			/* 0x04 */,
	0			/* 0x05 */,
	0			/* 0x06 */,
	0			/* 0x07 */,
	0			/* 0x08 */,
	0			/* 0x09 */,
	0			/* 0x0A */,
	0			/* 0x0B */,
	0			/* 0x0C */,
	0			/* 0x0D */,
	'\b'		/* 0x0E */,
	'\t'		/* 0x0F */,
	0			/* 0x10 */,
	0			/* 0x11 */,
	0			/* 0x12 */,
	0			/* 0x13 */,
	0			/* 0x14 */,
	0			/* 0x15 */,
	0			/* 0x16 */,
	0			/* 0x17 */,
	0			/* 0x18 */,
	0			/* 0x19 */,
	'['			/* 0x1A */,
	']'			/* 0x1B */,
	'\r'		/* 0x1C */,
	0			/* 0x1D */,
	0			/* 0x1E */,
	0			/* 0x1F */,
	0			/* 0x20 */,
	0			/* 0x21 */,
	0			/* 0x22 */,
	0			/* 0x23 */,
	0			/* 0x24 */,
	0			/* 0x25 */,
	0			/* 0x26 */,
	';'			/* 0x27 */,
	'\''		/* 0x28 */,
	'`'			/* 0x29 */,
	0			/* 0x2A */,
	'\\'		/* 0x2B */,
	0			/* 0x2C */,
	0			/* 0x2D */,
	0			/* 0x2E */,
	0			/* 0x2F */,
	0			/* 0x30 */,
	0			/* 0x31 */,
	0			/* 0x32 */,
	','			/* 0x33 */,
	'.'			/* 0x34 */,
	'/'			/* 0x35 */,
	0			/* 0x36 */,
	0			/* Unutilized */,
	0			/* 0x38 */,
	' '			/* 0x39 */,
	0			/* 0x3A */,
	0			/* 0x3B */,
	0			/* 0x3C */,
	0			/* 0x3D */,
	0			/* 0x3E */,
	0			/* 0x3F */,
	0			/* 0x40 */,
	0			/* 0x41 */,
	0			/* 0x42 */,
	0			/* 0x43 */,
	0			/* 0x44 */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* 0x47 - Used to activate right mouse button */,
	0			/* 0x48 - Used to move the mouse cursor up */,
	0			/* Unutilized */,
	'-'			/* 0x4A */,
	0			/* 0x4B - Used to move the mouse cursor left */,
	0			/* Unutilized */,
	0			/* 0x4D - Used to move the mouse cursor right */,
	'+'			/* 0x4E */,
	0			/* Unutilized */,
	0			/* 0x50 - Used to move the mouse cursor down */,
	0			/* Unutilized */,
	0			/* 0x52 - Used to activate left mouse button */,
	DEL_CHAR	/* 0x53 */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Unutilized */,
	0			/* Not present on US keyboard */,
	0			/* 0x61 */,
	0			/* 0x62 - Used to do a screen print (not implemented) */,
	'('			/* 0x63 */,
	')'			/* 0x64 */,
	'/'			/* 0x65 */,
	'*'			/* 0x66 */,
	'7'			/* 0x67 */,
	'8'			/* 0x68 */,
	'9'			/* 0x69 */,
	'4'			/* 0x6A */,
	'5'			/* 0x6B */,
	'6'			/* 0x6C */,
	'1'			/* 0x6D */,
	'2'			/* 0x6E */,
	'3'			/* 0x6F */,
	'0'			/* 0x70 */,
	'.'			/* 0x71 */,
	'\r'		/* 0x72 */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */,
	0			/* Non-existant */
};

UINT32 kybdKeyBuffer[SIZE_KEY_BUFF] = {0};
UINT8 keyFindPos = 0;
UINT8 keyPlacePos = 0;
UINT8 kybdShiftBuffer = 0;

const KybdTransTables DEFAULT_KYBD_TRANS_TABLES = {
	UNSHIFT_SCANCODE_TO_ASCII, SHIFT_SCANCODE_TO_ASCII,
	CAPSLOCK_SCANCODE_TO_ASCII, CTRL_SCANCODE_TO_ASCII, ALT_SCANCODE_TO_ASCII
};
const KybdTransTables *currTransTables = &DEFAULT_KYBD_TRANS_TABLES;

Mouse mouse = {SCRN_X_MID, SCRN_y_MID, 0, 0, 0};
Direction kybdMouseMov = M_NONE;



void IKBD_isr(void);


int hasInput() {
	return Cconis();
}

char getInput() {
	return (char)Cnecin();
}



Vector initKybd() {
	Vector sysKybdVec;
	
	maskLevelToggle(KYBD_CH_LVL);
	sysKybdVec = installVector(KYBD_VECT, IKBD_isr);
	maskLevelToggle(KYBD_CH_LVL);

	return sysKybdVec;
}

void flushKybd() {
	int idx;

	maskLevelToggle(KYBD_CH_LVL);
	for (idx = 0; idx < SIZE_KEY_BUFF; idx++) {
		kybdKeyBuffer[idx] = 0;
	}

	kybdShiftBuffer = 0;
	keyFindPos = 0;
	keyPlacePos = 0;

	maskLevelToggle(KYBD_CH_LVL);
}

void restoreKybd(Vector sysKybdVec) {
	while (keyPressed());
	
	maskLevelToggle(KYBD_CH_LVL);
	installVector(KYBD_VECT, sysKybdVec);
	maskLevelToggle(KYBD_CH_LVL);
}

/**
 * @brief Adds a value to the shift buffer based on the given scancode.
 * @details If the scancode does not correspond to a key modifier, nothing will
 * happen.
 * 
 * @param scancode The scancode corresponding to a key modifier.
 */
void addToShiftBuffer(UINT16 scancode) {
	switch(scancode) {
		case IKBD_CTRL_SCANCODE:
			kybdShiftBuffer ^= CTRL_CODE;
			break;
		case IKBD_ALT_SCANCODE:
			kybdShiftBuffer ^= ALT_CODE;
			break;
		case IKBD_LSHIFT_SCANCODE:
			kybdShiftBuffer ^= ALT_CODE;
			break;
		case IKBD_RSHIFT_SCANCODE:
			kybdShiftBuffer ^= RSHIFT_CODE;
			break;
		case IKBD_CAPS_SCANCODE:
			switch(capsState) {
				case CAPS_IDLE:
					capsState = CAPS_PRESSED;
					kybdShiftBuffer |= CAPS_CODE;
					break;
				case CAPS_PRESSED:
					capsState = CAPS_RELEASED;
					break;
				case CAPS_RELEASED:
					capsState = CAPS_RESET;
					kybdShiftBuffer ^= CAPS_CODE;
					break;
				case CAPS_RESET:
					capsState = CAPS_IDLE;
					break;
			}
			break;
	}
}

/**
 * @brief Adds the given scancode (with the corresponding ascii value) to the
 * key buffer.
 * @details If it is detected that placing a key will overwrite a key still
 * waiting to be read, the keyFindPos will be set to the next oldest key so that
 * newer inputs don't accidentally get used first.
 * 
 * @param scancode The code representing a key on a keyboard.
 */
void addToKeyBuffer(UINT16 scancode) {
	if (kybdKeyBuffer[keyPlacePos] != 0) 	{
		keyFindPos++;
	}

	if (kybdShiftBuffer == CTRL_CODE) {
		kybdKeyBuffer[keyPlacePos] = currTransTables->ctrl[scancode];
	} else if (kybdShiftBuffer == ALT_CODE) {
		kybdKeyBuffer[keyPlacePos] = currTransTables->alt[scancode];
	} else if (kybdShiftBuffer == LSHIFT_CODE || kybdShiftBuffer == RSHIFT_CODE) {
		kybdKeyBuffer[keyPlacePos] = currTransTables->shift[scancode];
	} else if (kybdShiftBuffer == CAPS_CODE) {
		kybdKeyBuffer[keyPlacePos] = currTransTables->capslock[scancode];
	} else {
		kybdKeyBuffer[keyPlacePos] = currTransTables->unshift[scancode];
	}

	kybdKeyBuffer[keyPlacePos++] |= (UINT32)(scancode) << SCANCODE_BUFFER_SHIFT_VAL;
}

/**
 * @brief Handles any special actions associated with the current combination
 * of scancode and key modifiers.
 * 
 * @param scancode The scancode to check for a special action.
 * @param isMakeCode Indicates whether the scancode corresponds to a make code
 * (TRUE (1)) or break code (FALSE).
 */
void handleSpecialAction(UINT16 scancode, UINT16 isMakeCode) {
	if (isMakeCode) {
		if (kybdShiftBuffer == ALT_CODE) {
			switch(scancode) {
				case IKBD_INSERT_SCANCODE:
					mouse.leftClick = 1;
					break;
				case IKBD_CLHM_SCANCODE:
					mouse.rightClick = 1;
					break;
				case IKBD_UP_SCANCODE:
					kybdMouseMov = M_UP;
					setRelMousePos(0, -MSE_MOVE_DIST);
					break;
				case IKBD_DOWN_SCANCODE:
					kybdMouseMov = M_DOWN;
					setRelMousePos(0, +MSE_MOVE_DIST);
					break;
				case IKBD_LEFT_SCANCODE:
					kybdMouseMov = M_LEFT;
					setRelMousePos(-MSE_MOVE_DIST, 0);
					break;
				case IKBD_RIGHT_SCANCODE:
					kybdMouseMov = M_RIGHT;
					setRelMousePos(+MSE_MOVE_DIST, 0);
					break;
			}
		}
	} else {
		kybdMouseMov = M_NONE;
	}
}

/**
 * @brief Indicates whether any special actions are associated with the current
 * combination of scancode and key modifiers.
 * 
 * @param scancode The scancode to check for a special action.
 * @return TRUE (1) if a special action is associated with the given scancode and
 * current key modifiers; FALSE (0) otherwise.
 */
UINT8 hasSpecial(UINT16 scancode) {
	UINT8 specialAction = 0;

	if (kybdShiftBuffer == ALT_CODE) {
		specialAction = (scancode == IKBD_INSERT_SCANCODE ||
						 scancode == IKBD_CLHM_SCANCODE   ||
						 scancode == IKBD_UP_SCANCODE     ||
						 scancode == IKBD_DOWN_SCANCODE   ||
						 scancode == IKBD_LEFT_SCANCODE   ||
						 scancode == IKBD_RIGHT_SCANCODE  ||
						 kybdMouseMov != M_NONE);
	}
	return specialAction;
}

/**
 * @brief Returns whether the given scancode corresponds to a key modifier.
 * 
 * @param scancode The scancode to check.
 * @return TRUE (1) if it is a key modifier; FALSE (0) otherwise.
 */
UINT8 isKeyMod(UINT16 scancode) {
	return (scancode == IKBD_LSHIFT_SCANCODE ||
			scancode == IKBD_RSHIFT_SCANCODE ||
			scancode == IKBD_ALT_SCANCODE    ||
			scancode == IKBD_CAPS_SCANCODE   ||
			scancode == IKBD_CTRL_SCANCODE);
}



/*SCANCODE readScancode() {
	while (!(*IKBD_status & RDR_FULL));
	return *IKBD_RDR;
}

void handleMouse(SCANCODE header) {
	long old_ssp;
	int dx, dy;
	
	/* Read movement *
	old_ssp = Super(0);
	dx = (signed char)readScancode(); /* Read x-axis movement *
	Super(old_ssp);
	
	old_ssp = Super(0);
	dy = (signed char)readScancode(); /* Read y-axis movement *
	Super(old_ssp);
	
	/* Update mouse position *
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
}*/


int mouseLclick(void) {
	int mouseLclickStatus;

	maskLevelToggle(KYBD_CH_LVL);

	mouseLclickStatus = mouse.leftClick;
	mouse.leftClick = 0;

	maskLevelToggle(KYBD_CH_LVL);

	return mouseLclickStatus;
}

int mouseRclick(void) {
	int mouseRclickStatus;

	maskLevelToggle(KYBD_CH_LVL);

	mouseRclickStatus = mouse.rightClick;
	mouse.rightClick = 0;

	maskLevelToggle(KYBD_CH_LVL);

	return mouseRclickStatus;
}

int mouseMoved(void) {
	int mouseMovedStatus;

	maskLevelToggle(KYBD_CH_LVL);
	mouseMovedStatus = mouse.posChange;
	maskLevelToggle(KYBD_CH_LVL);

	return mouseMovedStatus;
}

void getMousePos(int *x, int *y) {
	maskLevelToggle(KYBD_CH_LVL);

	if (x != NULL) {*x = mouse.x;}
	if (y != NULL) {*y = mouse.y;}

	mouse.posChange = 0;
	maskLevelToggle(KYBD_CH_LVL);
}

int setMousePos(int x, int y) {
	int oldIpl   = setIpl(MASK_ALL_INTERRUPTS);
	int mouseSet = 0;

	if (x >= 0 && x <= SCREEN_WIDTH-1 && y >= 0 && y <= SCREEN_HEIGHT-1) {
		if (!(x == mouse.x && y == mouse.y)) {
			mouse.x = x;
			mouse.y = y;
			mouse.posChange = 1;
		}

		mouseSet = 1;
	}

	setIpl(oldIpl);

	return mouseSet;
}

void setRelMousePos(int deltaX, int deltaY) {
	int oldIpl;
	
	if (!(deltaX == 0 && deltaY == 0)) {
		oldIpl = setIpl(MASK_ALL_INTERRUPTS);

		mouse.x += deltaX;
		mouse.y += deltaY;

		if (mouse.x > SCREEN_WIDTH-1) {
			mouse.x = SCREEN_WIDTH-1;
		}

		if (mouse.x < 0) {
			mouse.x = 0;
		}

		if (mouse.y > SCREEN_HEIGHT-1) {
			mouse.y = SCREEN_HEIGHT-1;
		}

		if (mouse.y < 0) {
			mouse.y = 0;
		}

		mouse.posChange = 1;

		setIpl(oldIpl);
	}
}


int isMouse(SCANCODE code) {
	return code >= MIN_MSE_PKT && code <= MAX_MSE_PKT;
}

int isLetter(SCANCODE code) {
	return (code >= 'a' && code <= 'z') || (code >= 'A' && code <= 'Z');
}


