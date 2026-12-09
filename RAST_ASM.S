;---------------------------------------------------------------
; Constants
;---------------------------------------------------------------
FB_WORD_COUNT           equ     8000
SCREEN_WIDTH            equ     640
SCREEN_HEIGHT           equ     400

BITS_PER_BYTE           equ     8
WORD_BIT_COUNT          equ     16
LONG_BIT_COUNT          equ     32

BYTES_PER_SCANLINE      equ     80
WORDS_PER_SCANLINE      equ     40
LONGS_PER_SCANLINE      equ     20

VIDEO_BASE_HIGH         equ     $FF8201
VIDEO_BASE_MID          equ     $FF8203

BYTE_SHIFT              equ     3
WORD_SHIFT              equ     4
LONG_SHIFT              equ     5

BYTE_MASK               equ     $FF
WORD_MASK               equ     $FFFF
PIXEL_MASK              equ     $80
SIGNED_PIXEL_MASK       equ     -128

FONT_HEIGHT             equ     8
FONT_WIDTH              equ     8

ASCII_FIRST             equ     32
ASCII_LAST              equ     126
ASCII_LF                equ     10
ASCII_CR                equ     13

LAST_BYTE_COL           equ     SCREEN_WIDTH-BITS_PER_BYTE
LAST_WORD_COL           equ     SCREEN_WIDTH-WORD_BIT_COUNT
LAST_LONG_COL           equ     SCREEN_WIDTH-LONG_BIT_COUNT

;---------------------------------------------------------------
; Subroutines
;---------------------------------------------------------------
	text
	even

;---------------------------------------------------------------
; get_video_base
; Input: None
; Output: d0.l = active framebuffer address
;---------------------------------------------------------------
_get_video_base:
	link    a6,#-8                            ; reserve space for old_ssp and video_address
	moveq   #-1,d0                            ; already in supervisor mode marker
	move.l  d0,-8(a6)                         ; old_ssp
	jsr     _isSu
	tst.b   d0
	bne     gVB_L1
	pea     0                                 ; Su(0): enter supervisor mode
	jsr     _Su
	addq.l  #4,a7
	move.l  d0,-8(a6)                         ; old_ssp

gVB_L1:
	clr.l   d0
	move.b  VIDEO_BASE_HIGH,d0
	moveq   #WORD_BIT_COUNT,d1
	asl.l   d1,d0
	clr.l   d1
	move.b  VIDEO_BASE_MID,d1
	asl.l   #BITS_PER_BYTE,d1
	or.l    d1,d0                             ; combine video address bytes
	move.l  d0,-4(a6)                         ; video_address
	cmpi.l  #-1,-8(a6)                        ; old_ssp unchanged if already supervisor
	beq     gVB_EXIT_L
	move.l  -8(a6),-(a7)                      ; old_ssp
	jsr     _Su
	addq.l  #4,a7

gVB_EXIT_L:
	move.l  -4(a6),d0                         ; video_address
	unlk    a6
	rts

;---------------------------------------------------------------
; set_video_base
; Input: base
; Output: None
;---------------------------------------------------------------
_set_video_base:
	link    a6,#-8
	move.l  d3,-(a7)
	move.l  8(a6),d3                          ; base
	pea     0
	move.w  #32,-(a7)
	jsr     __trap_1_wl
	addq.l  #6,a7
	move.l  d0,-8(a6)                         ; old_ssp
	move.l  d3,d0
	moveq   #WORD_BIT_COUNT,d1
	lsr.l   d1,d0
	move.b  d0,VIDEO_BASE_HIGH
	move.l  d3,d0
	lsr.l   #BITS_PER_BYTE,d0
	move.b  d0,VIDEO_BASE_MID
	move.l  -8(a6),-(a7)                      ; old_ssp
	move.w  #32,-(a7)
	jsr     __trap_1_wl
	move.l  -12(a6),d3
	unlk    a6
	rts

;---------------------------------------------------------------
; clearScreen
; Input: base = 4(a7)
; Output: None
;---------------------------------------------------------------
_clearScreen:
	move.l  4(a7),a0           				  ; base
	movem.l d3-d7,-(a7)

	moveq   #0,d0
	moveq   #0,d1
	moveq   #0,d2
	moveq   #0,d3
	moveq   #0,d4
	moveq   #0,d5
	moveq   #0,d6
	moveq   #0,d7

	move.w  #999,a1            				  ; 1000 blocks of 8 longwords

; Clear eight longwords per iteration.
cS_L1:
	movem.l d0-d7,(a0)
	lea     32(a0),a0
	subq.w  #1,a1
	cmpa.w  #-1,a1
	bne     cS_L1

	movem.l (a7)+,d3-d7
	rts

;---------------------------------------------------------------
; clearRegion
; Input: base, row, col, length, width
; Output: None
;---------------------------------------------------------------
_clearRegion:
	link    a6,#-14
	movem.l d3/d4/d5/d6/d7/a3/a4/a5,-(a7)
	move.w  14(a6),d3                         ; col
	move.w  12(a6),d4                         ; row
	move.w  18(a6),d5                         ; width
	move.w  16(a6),d6                         ; length
	beq.w   CMN_RST_ALL
	tst.w   d5
	beq.w   CMN_RST_ALL
	cmp.w   #SCREEN_HEIGHT,d4
	bge.w   CMN_RST_ALL
	cmp.w   #SCREEN_WIDTH,d3
	blt     cR_L2

	bra.w   CMN_RST_ALL

cR_L2:
	tst.w   d4
	bge     cR_L3
	move.w  d4,d0
	neg.w   d0
	cmp.w   d0,d6
	bls.w   CMN_RST_ALL
	add.w   d4,d6
	moveq   #0,d4

cR_L3:
	tst.w   d3
	bge     cR_L4
	move.w  d3,d0
	neg.w   d0
	cmp.w   d0,d5
	bls.w   CMN_RST_ALL
	add.w   d3,d5
	moveq   #0,d3

cR_L4:
	move.w  #SCREEN_HEIGHT,d0
	sub.w   d4,d0
	cmp.w   d0,d6
	bls     cR_L5
	move.w  d0,d6

cR_L5:
	move.w  #SCREEN_WIDTH,d0
	sub.w   d3,d0
	cmp.w   d0,d5
	bls     cR_L6
	move.w  d0,d5

cR_L6:
	move.w  d3,d0
	asr.w   #BYTE_SHIFT,d0
	move.w  d0,d7
	move.w  d3,d0
	add.w   d5,d0
	subq.w  #1,d0
	lsr.w   #BYTE_SHIFT,d0
	move.w  d0,a5
	move.w  #BYTE_MASK,d0
	moveq   #7,d1
	and.w   d3,d1                             ; isolate pixel bit position
	asr.w   d1,d0
	move.b  d0,-5(a6)
	move.w  #BYTE_MASK,d0
	moveq   #7,d1
	move.w  d3,d2
	add.w   d5,d2
	subq.w  #1,d2
	and.w   #7,d2                             ; isolate pixel bit position
	sub.w   d2,d1
	asl.w   d1,d0
	move.b  d0,-6(a6)
	move.l  8(a6),d0                          ; base
	move.w  d4,d1
	move.w  d1,d2                             ; copy row
	lsl.w   #4,d1                             ; row * 2^4(16)
	lsl.w   #6,d2                             ; row * 2^6(64)
	add.w   d2,d1                             ; equals *80
	ext.l   d1
	add.l   d1,d0
	ext.l   d7
	add.l   d7,d0
	move.l  d0,a3
	moveq   #0,d2
	move.w  a5,d2
	sub.w   d7,d2                             ; last_byte - first_byte
	clr.w   -12(a6)                           ; r
	bra     cR_L12

; Clear one row of the region while preserving pixels outside its edges.
cR_L7:
	tst.w   d2
	bne     cR_L8
	move.b  -5(a6),d0
	and.b   -6(a6),d0                         ; combine edge masks
	not.b   d0
	and.b   d0,(a3)                           ; clear masked framebuffer bits
	bra     cR_L11

cR_L8:
	move.b  -5(a6),d0                         ; first_mask
	not.b   d0
	and.b   d0,(a3)                           ; clear masked framebuffer bits
	move.w  #1,a4
	bra     cR_L10

; Clear each complete byte between the two edge bytes.
cR_L9:
	clr.b   0(a3,a4.l)
	addq.w  #1,a4

; Check whether more interior bytes need clearing.
cR_L10:
	cmp.w   d2,a4
	blt     cR_L9
	move.b  -6(a6),d1                         ; last_mask
	not.b   d1
	and.b   d1,0(a3,d2.l)                     ; clear masked framebuffer bits

cR_L11:
	lea     BYTES_PER_SCANLINE(a3),a3
	addq.w  #1,-12(a6)

; Check whether more region rows need clearing.
cR_L12:
	cmp.w   -12(a6),d6
	bhi     cR_L7

	bra.w   CMN_RST_ALL

;---------------------------------------------------------------
; plotPixel
; Input: base = 4(a7), row = 8(a7), col = 10(a7)
; Output: None
;---------------------------------------------------------------
_plotPixel:
	move.w  8(a7),d0                           ; row
	cmp.w   #SCREEN_HEIGHT,d0
	bcc     pP_EXIT_L
	move.w  10(a7),d1                          ; col
	cmp.w   #SCREEN_WIDTH,d1
	bcc     pP_EXIT_L
	move.w  d0,d2                             ; copy row
	lsl.w   #4,d0                             ; row * 2^4(16)
	lsl.w   #6,d2                             ; row * 2^6(64)
	add.w   d2,d0                             ; equals *80
	ext.l   d0
	move.l  4(a7),a0                           ; base
	move.w  d1,d2
	lsr.w   #BYTE_SHIFT,d2
	add.w   d2,d0
	not.w   d1
	bset    d1,0(a0,d0.w)                     ; set the selected pixel bit

pP_EXIT_L:
	rts

;---------------------------------------------------------------
; plotHorizontalLine
; Input: base, row, col, length
; Output: None
;---------------------------------------------------------------
_plotHorizontalLine:
	link    a6,#-12
	movem.l d3/d4/d5/d6/d7/a3/a4/a5,-(a7)
	move.w  14(a6),d3                         ; col
	move.w  16(a6),d4                         ; length
	move.w  12(a6),a5                         ; row
	move.l  a5,d0
	blt.w   CMN_RST_ALL
	cmp.w   #SCREEN_HEIGHT,a5
	bge.w   CMN_RST_ALL
	cmp.w   #SCREEN_WIDTH,d3
	bge.w   CMN_RST_ALL
	tst.w   d4
	bne     pHL_L2

	bra.w   CMN_RST_ALL

pHL_L2:
	tst.w   d3
	bge     pHL_L3
	move.w  d3,d0
	neg.w   d0
	cmp.w   d0,d4
	bls.w   CMN_RST_ALL
	add.w   d3,d4
	moveq   #0,d3

pHL_L3:
	move.w  #SCREEN_WIDTH,d0
	sub.w   d3,d0
	cmp.w   d0,d4
	bls     pHL_L4
	move.w  d0,d4

pHL_L4:
	move.w  d3,d0
	asr.w   #BYTE_SHIFT,d0
	move.w  d0,d5
	move.w  d3,d0
	add.w   d4,d0
	subq.w  #1,d0
	lsr.w   #BYTE_SHIFT,d0
	move.w  d0,a4
	move.w  #BYTE_MASK,d0
	moveq   #7,d1
	and.w   d3,d1                             ; isolate pixel bit position
	asr.w   d1,d0
	move.b  d0,-5(a6)
	move.w  #BYTE_MASK,d0
	moveq   #7,d1
	move.w  d3,d2
	add.w   d4,d2
	subq.w  #1,d2
	and.w   #7,d2                             ; isolate pixel bit position
	sub.w   d2,d1
	asl.w   d1,d0
	move.b  d0,d7
	move.l  8(a6),d0                          ; base
	move.w  a5,d1
	move.w  d1,d2                             ; copy row
	lsl.w   #4,d1                             ; row * 2^4(16)
	lsl.w   #6,d2                             ; row * 2^6(64)
	add.w   d2,d1                             ; equals *80
	ext.l   d1
	add.l   d1,d0
	ext.l   d5
	add.l   d5,d0
	move.l  d0,a3
	cmp.w   d5,a4
	bne     pHL_L5
	move.b  -5(a6),d0
	and.b   d7,d0                             ; combine edge masks
	or.b    d0,(a3)                           ; set framebuffer bits
	bra.w   CMN_RST_ALL

pHL_L5:
	move.b  -5(a6),d0
	or.b    d0,(a3)+                          ; set framebuffer bits
	moveq   #1,d0
	add.w   d5,d0
	move.w  d0,d6
	bra     pHL_L7

; Fill each complete byte between the horizontal line edges.
pHL_L6:
	move.b  #BYTE_MASK,(a3)+
	addq.w  #1,d6

; Check whether more full bytes remain in the line.
pHL_L7:
	cmp.w   d6,a4
	bgt     pHL_L6
	or.b    d7,(a3)                           ; set framebuffer bits

	bra.w   CMN_RST_ALL

;---------------------------------------------------------------
; plotVerticalLine
; Input: base, row, col, length
; Output: None
;---------------------------------------------------------------
_plotVerticalLine:
	link    a6,#-8
	movem.l d3/d4/d5/d6/a3,-(a7)
	move.w  12(a6),d3                         ; row
	move.w  16(a6),d4                         ; length
	move.w  14(a6),d5                         ; col
	blt     pVL_EXIT_L
	cmp.w   #SCREEN_WIDTH,d5
	bge     pVL_EXIT_L
	cmp.w   #SCREEN_HEIGHT,d3
	bge     pVL_EXIT_L
	tst.w   d4
	bne     pVL_L2

	bra     pVL_EXIT_L

pVL_L2:
	tst.w   d3
	bge     pVL_L3
	move.w  d3,d0
	neg.w   d0
	cmp.w   d0,d4
	bls     pVL_EXIT_L
	add.w   d3,d4
	moveq   #0,d3

pVL_L3:
	move.w  #SCREEN_HEIGHT,d0
	sub.w   d3,d0
	cmp.w   d0,d4
	bls     pVL_L4
	move.w  d0,d4

pVL_L4:
	move.w  #PIXEL_MASK,d0
	moveq   #7,d1
	and.w   d5,d1                             ; isolate pixel bit position
	asr.w   d1,d0
	move.b  d0,-5(a6)
	move.l  8(a6),d0                          ; base
	move.w  d3,d1
	move.w  d1,d2                             ; copy row
	lsl.w   #4,d1                             ; row * 2^4(16)
	lsl.w   #6,d2                             ; row * 2^6(64)
	add.w   d2,d1                             ; equals *80
	ext.l   d1
	add.l   d1,d0
	move.w  d5,d1
	asr.w   #BYTE_SHIFT,d1
	ext.l   d1
	add.l   d1,d0
	move.l  d0,a3
	move.b  -5(a6),d0                         ; mask
	subq.w  #1,d4                             ; length - 1 for DBRA

; Set the same pixel bit on each successive scanline.
pVL_L5:
	or.b    d0,(a3)                           ; set framebuffer bits
	lea     BYTES_PER_SCANLINE(a3),a3
	dbra    d4,pVL_L5

pVL_EXIT_L:
	movem.l (a7)+,d3/d4/d5/d6/a3
	unlk    a6
	rts

;---------------------------------------------------------------
; plotLine
; Input: base, start_row, start_col, end_row, end_col
; Output: None
;---------------------------------------------------------------
_plotLine:
	link    a6,#-20
	movem.l d3/d4/d5/d6/d7/a3/a4/a5,-(a7)
	move.l  8(a6),-4(a6)                      ; base
	move.w  16(a6),d0                         ; end_row
	sub.w   12(a6),d0                         ; start_row
	move.w  d0,d5
	move.w  18(a6),d0                         ; end_col
	sub.w   14(a6),d0                         ; start_col
	move.w  d0,d4
	tst.w   d5
	bge     pL_L1
	move.w  d5,d0
	neg.w   d0
	move.w  d0,d5
	move.w  #-1,a5
	bra     pL_L2

pL_L1:
	move.w  #1,a5

pL_L2:
	tst.w   d4
	bge     pL_L3
	move.w  d4,d0
	neg.w   d0
	move.w  d0,d4
	move.w  #-1,a4
	bra     pL_L4

pL_L3:
	move.w  #1,a4

pL_L4:
	move.w  d4,d0
	sub.w   d5,d0
	move.w  d0,d7
	move.w  12(a6),d6                         ; start_row
	move.w  14(a6),d3                         ; start_col

; Plot the next visible pixel and advance along the line using Bresenham error.
pL_L5:
	tst.w   d6
	blt     pL_L6
	cmp.w   #SCREEN_HEIGHT,d6
	bge     pL_L6
	tst.w   d3
	blt     pL_L6
	cmp.w   #SCREEN_WIDTH,d3
	bge     pL_L6
	move.w  d6,d0
	move.w  d0,d2                             ; copy row
	lsl.w   #4,d0                             ; row * 2^4(16)
	lsl.w   #6,d2                             ; row * 2^6(64)
	add.w   d2,d0                             ; equals *80
	ext.l   d0
	move.w  d3,d1
	asr.w   #BYTE_SHIFT,d1
	add.w   d1,d0
	move.l  -4(a6),a0                         ; byte_base
	move.w  d3,d1                             ; curr_col
	not.w   d1
	bset    d1,0(a0,d0.w)                     ; set pixel bit

pL_L6:
	cmp.w   16(a6),d6                         ; end_row
	bne     pL_L7
	cmp.w   18(a6),d3                         ; end_col
	beq.w   CMN_RST_ALL

pL_L7:
	move.w  d7,d0
	add.w   d7,d0
	move.w  d0,a3
	move.w  d5,d0
	neg.w   d0
	cmp.w   d0,a3
	ble     pL_L8
	sub.w   d5,d7
	move.w  a4,d0
	add.w   d0,d3

pL_L8:
	cmp.w   a3,d4
	ble     pL_L5
	add.w   d4,d7
	move.w  a5,d0
	add.w   d0,d6

	bra     pL_L5

;---------------------------------------------------------------
; plotRectangle
; Input: base, row, col, length, width
; Output: None
;---------------------------------------------------------------
_plotRectangle:
	link    a6,#-14
	movem.l d3/d4/d5/d6/d7/a3/a4/a5,-(a7)
	move.w  14(a6),d3                         ; col
	move.w  12(a6),d4                         ; row
	move.w  18(a6),d5                         ; width
	move.w  16(a6),d6                         ; length
	beq.w   CMN_RST_ALL
	tst.w   d5
	beq.w   CMN_RST_ALL
	cmp.w   #SCREEN_HEIGHT,d4
	bge.w   CMN_RST_ALL
	cmp.w   #SCREEN_WIDTH,d3
	blt     pR_L2

	bra.w   CMN_RST_ALL

pR_L2:
	tst.w   d4
	bge     pR_L3
	move.w  d4,d0
	neg.w   d0
	cmp.w   d0,d6
	bls.w   CMN_RST_ALL
	add.w   d4,d6
	moveq   #0,d4

pR_L3:
	tst.w   d3
	bge     pR_L4
	move.w  d3,d0
	neg.w   d0
	cmp.w   d0,d5
	bls.w   CMN_RST_ALL
	add.w   d3,d5
	moveq   #0,d3

pR_L4:
	move.w  #SCREEN_HEIGHT,d0
	sub.w   d4,d0
	cmp.w   d0,d6
	bls     pR_L5
	move.w  d0,d6

pR_L5:
	move.w  #SCREEN_WIDTH,d0
	sub.w   d3,d0
	cmp.w   d0,d5
	bls     pR_L6
	move.w  d0,d5

pR_L6:
	move.w  d3,d0
	asr.w   #BYTE_SHIFT,d0
	move.w  d0,d7
	move.w  d3,d0
	add.w   d5,d0
	subq.w  #1,d0
	lsr.w   #BYTE_SHIFT,d0
	move.w  d0,a5
	move.w  #BYTE_MASK,d0
	moveq   #7,d1
	and.w   d3,d1                             ; isolate pixel bit position
	asr.w   d1,d0
	move.b  d0,-5(a6)
	move.w  #BYTE_MASK,d0
	moveq   #7,d1
	move.w  d3,d2
	add.w   d5,d2
	subq.w  #1,d2
	and.w   #7,d2                             ; isolate pixel bit position
	sub.w   d2,d1
	asl.w   d1,d0
	move.b  d0,-6(a6)
	move.l  8(a6),d0                          ; base
	move.w  d4,d1
	move.w  d1,d2                             ; copy row
	lsl.w   #4,d1                             ; row * 2^4(16)
	lsl.w   #6,d2                             ; row * 2^6(64)
	add.w   d2,d1                             ; equals *80
	ext.l   d1
	add.l   d1,d0
	ext.l   d7
	add.l   d7,d0
	move.l  d0,a3
	moveq   #0,d2
	move.w  a5,d2
	sub.w   d7,d2                             ; last_byte - first_byte
	clr.w   -12(a6)                           ; r
	bra     pR_L12

; Fill one row of the rectangle while preserving pixels outside its edges.
pR_L7:
	tst.w   d2
	bne     pR_L8
	move.b  -5(a6),d0
	and.b   -6(a6),d0                         ; combine edge masks
	or.b    d0,(a3)                           ; set framebuffer bits
	bra     pR_L11

pR_L8:
	move.b  -5(a6),d0
	or.b    d0,(a3)                           ; set framebuffer bits
	move.w  #1,a4
	bra     pR_L10

; Fill each complete byte between the two edge bytes.
pR_L9:
	move.b  #BYTE_MASK,0(a3,a4.l)
	addq.w  #1,a4

; Check whether more interior bytes need filling.
pR_L10:
	cmp.w   d2,a4
	blt     pR_L9
	move.b  -6(a6),d1
	or.b    d1,0(a3,d2.l)                     ; set framebuffer bits

pR_L11:
	lea     BYTES_PER_SCANLINE(a3),a3
	addq.w  #1,-12(a6)

; Check whether more rectangle rows need filling.
pR_L12:
	cmp.w   -12(a6),d6
	bhi     pR_L7

	bra.w   CMN_RST_ALL

;---------------------------------------------------------------
; plotSquare
; Input: base, row, col, side
; Output: None
;---------------------------------------------------------------
_plotSquare:
	link    a6,#-10
	movem.l d3/d4,-(a7)
	move.l  8(a6),-4(a6)                      ; base
	move.w  12(a6),d4                         ; row
	bra     pSq_L5

; Start the next row of the square.
pSq_L1:
	move.w  14(a6),d3                         ; col
	bra     pSq_L4

; Plot each visible pixel in the current square row.
pSq_L2:
	tst.w   d4
	blt     pSq_L3
	cmp.w   #SCREEN_HEIGHT,d4
	bge     pSq_L3
	tst.w   d3
	blt     pSq_L3
	cmp.w   #SCREEN_WIDTH,d3
	bge     pSq_L3
	moveq   #1,d0
	moveq   #7,d1
	moveq   #7,d2
	and.w   d3,d2                             ; isolate pixel bit position
	sub.w   d2,d1
	asl.w   d1,d0
	move.b  d0,-5(a6)
	move.w  d4,d0
	move.w  d0,d2                             ; copy row
	lsl.w   #4,d0                             ; row * 2^4(16)
	lsl.w   #6,d2                             ; row * 2^6(64)
	add.w   d2,d0                             ; equals *80
	ext.l   d0
	move.w  d3,d1
	asr.w   #BYTE_SHIFT,d1
	add.w   d1,d0
	move.w  d0,a0
	move.l  -4(a6),d0
	add.l   d0,a0
	move.b  -5(a6),d0
	or.b    d0,(a0)                           ; set framebuffer bits

pSq_L3:
	addq.w  #1,d3

; Check whether more columns remain in the square row.
pSq_L4:
	move.w  14(a6),d0                         ; col
	add.w   16(a6),d0                         ; side
	cmp.w   d0,d3
	blt     pSq_L2
	addq.w  #1,d4

; Check whether more rows remain in the square.
pSq_L5:
	move.w  12(a6),d0                         ; row
	add.w   16(a6),d0                         ; side
	cmp.w   d0,d4
	blt     pSq_L1
	bra.w   CMN_RST_D34

;---------------------------------------------------------------
; plotTriangle
; Input: base, row, col, triangle_base, height, direction
; Output: None
;---------------------------------------------------------------
_plotTriangle:
	link    a6,#-18
	movem.l d3/d4/d5/d6/d7/a3/a4/a5,-(a7)
	move.w  18(a6),d4                         ; height
	move.b  21(a6),d5                         ; direction
	move.l  8(a6),-4(a6)                      ; base
	tst.w   d4
	beq.w   CMN_RST_ALL
	tst.w   16(a6)                            ; triangle_base
	bne     pT_L2

	bra.w   CMN_RST_ALL

pT_L2:
	moveq   #0,d3
	bra     pT_L16

; Calculate the span and position of the next triangle row.
pT_L3:
	tst.b   d5
	beq     pT_L4
	cmp.b   #1,d5
	bne     pT_L5

pT_L4:
	moveq   #1,d0
	add.w   d3,d0
	mulu    16(a6),d0
	add.w   d4,d0
	subq.w  #1,d0
	and.l   #WORD_MASK,d0                     ; retain low word of span calculation
	divu    d4,d0
	move.w  d0,a4
	bra     pT_L6

pT_L5:
	move.w  16(a6),d0                         ; triangle_base
	move.w  d4,d1
	sub.w   d3,d1
	mulu    d1,d0
	add.w   d4,d0
	subq.w  #1,d0
	and.l   #WORD_MASK,d0                     ; retain low word of span calculation
	divu    d4,d0
	move.w  d0,a4

pT_L6:
	tst.b   d5
	beq     pT_L7
	cmp.b   #2,d5
	bne     pT_L8

pT_L7:
	move.w  14(a6),a5                         ; col
	bra     pT_L9

pT_L8:
	move.w  14(a6),d0                         ; col
	sub.w   a4,d0
	addq.w  #1,d0
	move.w  d0,a5

pT_L9:
	tst.b   d5
	beq     pT_L10
	cmp.b   #1,d5
	bne     pT_L11

pT_L10:
	move.w  12(a6),d0                         ; row
	add.w   d3,d0
	move.w  d0,d7
	bra     pT_L12

pT_L11:
	move.w  12(a6),d0                         ; row
	sub.w   d3,d0
	move.w  d0,d7

pT_L12:
	sub.l   a3,a3
	bra     pT_L15

; Plot each visible pixel in the current triangle span.
pT_L13:
	move.w  a5,d0
	add.w   a3,d0
	move.w  d0,d6
	tst.w   d7
	blt     pT_L14
	cmp.w   #SCREEN_HEIGHT,d7
	bge     pT_L14
	tst.w   d6
	blt     pT_L14
	cmp.w   #SCREEN_WIDTH,d6
	bge     pT_L14
	moveq   #1,d0
	moveq   #7,d1
	moveq   #7,d2
	and.w   d6,d2                             ; isolate pixel bit position
	sub.w   d2,d1
	asl.w   d1,d0
	move.b  d0,-5(a6)
	move.w  d7,d0
	move.w  d0,d2                             ; copy row
	lsl.w   #4,d0                             ; row * 2^4(16)
	lsl.w   #6,d2                             ; row * 2^6(64)
	add.w   d2,d0                             ; equals *80
	ext.l   d0
	move.w  d6,d1
	asr.w   #BYTE_SHIFT,d1
	add.w   d1,d0
	move.w  d0,a0
	move.l  -4(a6),d0
	add.l   d0,a0
	move.b  -5(a6),d0
	or.b    d0,(a0)                           ; set framebuffer bits

pT_L14:
	addq.w  #1,a3

; Check whether more pixels remain in the triangle span.
pT_L15:
	cmp.w   a3,a4
	bgt     pT_L13
	addq.w  #1,d3

; Check whether more triangle rows remain.
pT_L16:
	cmp.w   d3,d4
	bhi     pT_L3

	bra.w   CMN_RST_ALL

;---------------------------------------------------------------
; plot8bitBitmap
; Input: base, row, col, bitmap, height
; Output: None
;---------------------------------------------------------------
_plot8bitBitmap:
	link    a6,#-8
	movem.l d3/d4/d5/d6/a3/a4/a5,-(a7)
	move.w  12(a6),d3                         ; row
	move.w  20(a6),d4                         ; height
	move.w  14(a6),d5                         ; col
	move.l  16(a6),a5                         ; bitmap
	moveq   #7,d0
	and.w   d5,d0                             ; isolate pixel bit position
	move.w  d0,d6
	tst.w   d5
	blt     p8B_EXIT_L
	cmp.w   #SCREEN_WIDTH,d5
	bge     p8B_EXIT_L
	cmp.w   #SCREEN_HEIGHT,d3
	bge     p8B_EXIT_L
	tst.w   d4
	bne     p8B_L2

	bra     p8B_EXIT_L

p8B_L2:
	tst.w   d3
	bge     p8B_L3
	move.w  d3,d0
	neg.w   d0
	cmp.w   d0,d4
	bls     p8B_EXIT_L
	ext.l   d3
	sub.l   d3,a5
	add.w   d3,d4
	moveq   #0,d3

p8B_L3:
	move.w  #SCREEN_HEIGHT,d0
	sub.w   d3,d0
	cmp.w   d0,d4
	bls     p8B_L4
	move.w  d0,d4

p8B_L4:
	move.l  8(a6),d0                          ; base
	move.w  d3,d1
	move.w  d1,d2                             ; copy row
	lsl.w   #4,d1                             ; row * 2^4(16)
	lsl.w   #6,d2                             ; row * 2^6(64)
	add.w   d2,d1                             ; equals *80
	ext.l   d1
	add.l   d1,d0
	move.w  d5,d1
	asr.w   #BYTE_SHIFT,d1
	ext.l   d1
	add.l   d1,d0
	move.l  d0,a4
	sub.l   a3,a3
	bra     p8B_L7

; Plot one 8-bit bitmap row and any visible spill into the next byte.
p8B_L5:
	moveq   #0,d2
	move.b  (a5)+,d2                          ; bitmap[r]
	move.w  d2,d0
	asr.w   d6,d0
	or.b    d0,(a4)                           ; set framebuffer bits
	tst.w   d6
	beq     p8B_L6
	move.w  d5,d0
	asr.w   #BYTE_SHIFT,d0
	addq.w  #1,d0
	cmp.w   #BYTES_PER_SCANLINE,d0
	bge     p8B_L6
	move.w  d2,d0                             ; bitmap[r]
	moveq   #BITS_PER_BYTE,d1
	sub.w   d6,d1
	asl.w   d1,d0
	or.b    d0,1(a4)                          ; set framebuffer bits

p8B_L6:
	lea     BYTES_PER_SCANLINE(a4),a4
	addq.w  #1,a3

; Check whether more 8-bit bitmap rows remain.
p8B_L7:
	cmp.w   a3,d4
	bhi     p8B_L5

p8B_EXIT_L:
	movem.l (a7)+,d3/d4/d5/d6/a3/a4/a5
	unlk    a6
	rts

;---------------------------------------------------------------
; plot16bitBitmap
; Input: base, row, col, bitmap, height
; Output: None
;---------------------------------------------------------------
_plot16bitBitmap:
	link    a6,#-8
	movem.l d3/d4/d5/d6/d7/a3/a4,-(a7)
	move.w  12(a6),d3                         ; row
	move.w  20(a6),d4                         ; height
	move.w  14(a6),d6                         ; col
	move.l  16(a6),a4                         ; bitmap
	moveq   #15,d0
	and.w   d6,d0                             ; isolate pixel bit position
	move.w  d0,d7
	tst.w   d6
	blt.w   CMN_RST_BMP
	cmp.w   #SCREEN_WIDTH,d6
	bge.w   CMN_RST_BMP
	cmp.w   #SCREEN_HEIGHT,d3
	bge.w   CMN_RST_BMP
	tst.w   d4
	bne     p16B_L2

	bra.w   CMN_RST_BMP

p16B_L2:
	tst.w   d3
	bge     p16B_L3
	move.w  d3,d0
	neg.w   d0
	cmp.w   d0,d4
	bls.w   CMN_RST_BMP
	ext.l   d3
	move.l  d3,d0
	add.l   d0,d0
	sub.l   d0,a4
	add.w   d3,d4
	moveq   #0,d3

p16B_L3:
	move.w  #SCREEN_HEIGHT,d0
	sub.w   d3,d0
	cmp.w   d0,d4
	bls     p16B_L4
	move.w  d0,d4

p16B_L4:
	move.w  d3,d0
	move.w  d0,d2                             ; copy row
	lsl.w   #3,d0                             ; row * 2^3(8)
	lsl.w   #5,d2                             ; row * 2^5(32)
	add.w   d2,d0                             ; equals *40
	ext.l   d0
	add.l   d0,d0
	add.l   8(a6),d0                          ; base
	move.w  d6,d1
	asr.w   #WORD_SHIFT,d1
	ext.l   d1
	add.l   d1,d1
	add.l   d1,d0
	move.l  d0,a3
	moveq   #0,d5
	bra     p16B_L7

; Plot one 16-bit bitmap row and any visible spill into the next word.
p16B_L5:
	move.w  (a4)+,d2                          ; bitmap[r]
	move.w  d2,d0
	lsr.w   d7,d0
	or.w    d0,(a3)                           ; set framebuffer bits
	tst.w   d7
	beq     p16B_L6
	move.w  d6,d0
	asr.w   #WORD_SHIFT,d0
	addq.w  #1,d0
	cmp.w   #WORDS_PER_SCANLINE,d0
	bge     p16B_L6
	move.w  d2,d0                             ; bitmap[r]
	moveq   #WORD_BIT_COUNT,d1
	sub.w   d7,d1
	asl.w   d1,d0
	or.w    d0,2(a3)                          ; set framebuffer bits

p16B_L6:
	lea     BYTES_PER_SCANLINE(a3),a3
	addq.w  #1,d5

; Check whether more 16-bit bitmap rows remain.
p16B_L7:
	cmp.w   d5,d4
	bhi     p16B_L5

	bra.w   CMN_RST_BMP

;---------------------------------------------------------------
; plot32bitBitmap
; Input: base, row, col, bitmap, height
; Output: None
;---------------------------------------------------------------
_plot32bitBitmap:
	link    a6,#-8
	movem.l d3/d4/d5/d6/d7/a3/a4,-(a7)
	move.w  12(a6),d3                         ; row
	move.w  20(a6),d4                         ; height
	move.w  14(a6),d6                         ; col
	move.l  16(a6),a4                         ; bitmap
	moveq   #31,d0
	and.w   d6,d0                             ; isolate pixel bit position
	move.w  d0,d7
	tst.w   d6
	blt.w   CMN_RST_BMP
	cmp.w   #SCREEN_WIDTH,d6
	bge.w   CMN_RST_BMP
	cmp.w   #SCREEN_HEIGHT,d3
	bge.w   CMN_RST_BMP
	tst.w   d4
	bne     p32B_L2

	bra.w   CMN_RST_BMP

p32B_L2:
	tst.w   d3
	bge     p32B_L3
	move.w  d3,d0
	neg.w   d0
	cmp.w   d0,d4
	bls.w   CMN_RST_BMP
	ext.l   d3
	move.l  d3,d0
	asl.l   #2,d0
	sub.l   d0,a4
	add.w   d3,d4
	moveq   #0,d3

p32B_L3:
	move.w  #SCREEN_HEIGHT,d0
	sub.w   d3,d0
	cmp.w   d0,d4
	bls     p32B_L4
	move.w  d0,d4

p32B_L4:
	move.w  d3,d0
	move.w  d0,d2                             ; copy row
	lsl.w   #2,d0                             ; row * 2^2(4)
	lsl.w   #4,d2                             ; row * 2^4(16)
	add.w   d2,d0                             ; equals *20
	ext.l   d0
	asl.l   #2,d0
	add.l   8(a6),d0                          ; base
	move.w  d6,d1
	asr.w   #LONG_SHIFT,d1
	ext.l   d1
	asl.l   #2,d1
	add.l   d1,d0
	move.l  d0,a3
	moveq   #0,d5
	bra     p32B_L7

; Plot one 32-bit bitmap row and any visible spill into the next longword.
p32B_L5:
	move.l  (a4)+,d2                          ; bitmap[r]
	move.l  d2,d0
	lsr.l   d7,d0
	or.l    d0,(a3)                           ; set framebuffer bits
	tst.w   d7
	beq     p32B_L6
	move.w  d6,d0
	asr.w   #LONG_SHIFT,d0
	addq.w  #1,d0
	cmp.w   #LONGS_PER_SCANLINE,d0
	bge     p32B_L6
	move.l  d2,d0                             ; bitmap[r]
	moveq   #LONG_BIT_COUNT,d1
	sub.w   d7,d1
	asl.l   d1,d0
	or.l    d0,4(a3)                          ; set framebuffer bits

p32B_L6:
	lea     BYTES_PER_SCANLINE(a3),a3
	addq.w  #1,d5

; Check whether more 32-bit bitmap rows remain.
p32B_L7:
	cmp.w   d5,d4
	bhi     p32B_L5

	bra.w   CMN_RST_BMP

;---------------------------------------------------------------
; plotCharacter
; Input: base, row, col, ch
; Output: None
;---------------------------------------------------------------
_plotCharacter:
	link    a6,#-20
	movem.l d3/d4/d5/d6/d7/a3/a4/a5,-(a7)
	move.w  14(a6),d3                         ; col
	cmp.b   #ASCII_FIRST,17(a6)               ; ch
	blt.w   CMN_RST_ALL
	cmp.b   #ASCII_LAST,17(a6)                ; ch
	bgt.w   CMN_RST_ALL
	cmp.w   #SCREEN_HEIGHT,12(a6)             ; row
	bge.w   CMN_RST_ALL
	move.w  12(a6),d0                         ; row
	addq.w  #FONT_HEIGHT,d0
	tst.w   d0
	ble.w   CMN_RST_ALL
	cmp.w   #SCREEN_WIDTH,d3
	bge.w   CMN_RST_ALL
	moveq   #FONT_WIDTH,d0
	add.w   d3,d0
	tst.w   d0
	bgt     pC_L2

	bra.w   CMN_RST_ALL

pC_L2:
	move.b  17(a6),d0                         ; ch
	ext.w   d0
	sub.w   #ASCII_FIRST,d0
	asl.w   #BYTE_SHIFT,d0
	ext.l   d0
	add.l   #_font,d0
	move.l  d0,a5
	moveq   #7,d0
	and.w   d3,d0                             ; isolate pixel bit position
	move.w  d0,d7
	sub.l   a3,a3
	bra     pC_L13

; Process the next visible row of the character glyph.
pC_L3:
	move.w  12(a6),d0                         ; row
	add.w   a3,d0
	move.w  d0,d6
	blt     pC_L12
	cmp.w   #SCREEN_HEIGHT,d6
	bge     pC_L12
	tst.b   0(a5,a3.l)
	bne     pC_L5

	bra     pC_L12

pC_L5:
	tst.w   d3
	blt     pC_L7
	moveq   #FONT_WIDTH,d0
	add.w   d3,d0
	cmp.w   #SCREEN_WIDTH,d0
	bgt     pC_L7
	move.l  8(a6),d0                          ; base
	move.w  d6,d1
	move.w  d1,d2                             ; copy row
	lsl.w   #4,d1                             ; row * 2^4(16)
	lsl.w   #6,d2                             ; row * 2^6(64)
	add.w   d2,d1                             ; equals *80
	ext.l   d1
	add.l   d1,d0
	move.w  d3,d1
	asr.w   #BYTE_SHIFT,d1
	ext.l   d1
	add.l   d1,d0
	move.l  d0,a4
	moveq   #0,d2
	move.b  0(a5,a3.l),d2                     ; bits = glyph[i]
	move.w  d2,d0
	asr.w   d7,d0
	or.b    d0,(a4)                           ; set framebuffer bits
	tst.w   d7
	beq     pC_L12
	moveq   #FONT_WIDTH,d0
	add.w   d3,d0
	cmp.w   #SCREEN_WIDTH,d0
	bge     pC_L12
	move.w  d2,d0                             ; bits
	moveq   #BITS_PER_BYTE,d1
	sub.w   d7,d1
	asl.w   d1,d0
	or.b    d0,1(a4)                          ; set framebuffer bits

	bra     pC_L12

pC_L7:
	moveq   #0,d5
	bra     pC_L10

; Plot visible glyph pixels individually when the character crosses a screen edge.
pC_L8:
	move.w  d3,d0
	add.w   d5,d0
	move.w  d0,d4
	blt     pC_L9
	cmp.w   #SCREEN_WIDTH,d4
	bge     pC_L9
	move.w  #PIXEL_MASK,d0
	asr.w   d5,d0
	clr.w   d1
	move.b  0(a5,a3.l),d1
	and.w   d1,d0                             ; test glyph bit
	beq     pC_L9
	move.l  8(a6),d0                          ; base
	move.w  d6,d1
	move.w  d1,d2                             ; copy row
	lsl.w   #4,d1                             ; row * 2^4(16)
	lsl.w   #6,d2                             ; row * 2^6(64)
	add.w   d2,d1                             ; equals *80
	ext.l   d1
	add.l   d1,d0
	move.w  d4,d1
	asr.w   #BYTE_SHIFT,d1
	ext.l   d1
	add.l   d1,d0
	move.l  d0,a4
	move.w  #PIXEL_MASK,d0
	moveq   #7,d1
	and.w   d4,d1                             ; isolate pixel bit position
	asr.w   d1,d0
	or.b    d0,(a4)                           ; set framebuffer bits

pC_L9:
	addq.w  #1,d5

; Check whether more pixels remain in the glyph row.
pC_L10:
	cmp.w   #FONT_WIDTH,d5
	blt     pC_L8

pC_L12:
	addq.w  #1,a3

; Check whether more glyph rows remain.
pC_L13:
	cmp.w   #FONT_HEIGHT,a3
	blt     pC_L3

	bra.w   CMN_RST_ALL

;---------------------------------------------------------------
; plotString
; Input: base = 8(a6), row = 12(a6), col = 14(a6), ch = 16(a6)
; Output: None
;---------------------------------------------------------------
_plotString:
	link    a6,#-2                             ; reserve working space
	movem.l d3/d4/a3,-(a7)
	move.l  16(a6),a3                          ; ch
	move.w  14(a6),d4                          ; col
	move.w  d4,d3
	bra     pStr_L5

; Process the next character and handle line breaks or printable text.
pStr_L1:
	cmp.b   #ASCII_LF,d0
	bne     pStr_L2
	addq.w  #FONT_HEIGHT,12(a6)                ; advance row by FONT_HEIGHT
	move.w  d4,d3
	bra     pStr_L4

pStr_L2:
	cmp.b   #ASCII_CR,d0
	bne     pStr_L3
	move.w  d4,d3
	bra     pStr_L4

pStr_L3:
	cmp.b   #ASCII_FIRST,d0
	blt     pStr_L4
	cmp.b   #ASCII_LAST,d0
	bgt     pStr_L4
	ext.w   d0                                 ; ch
	move.w  d0,-(a7)
	move.w  d3,-(a7)
	move.w  12(a6),-(a7)                       ; row
	move.l  8(a6),-(a7)                        ; base
	jsr     _plotCharacter
	lea     10(a7),a7                          ; discard 10 bytes of plotCharacter arguments
	addq.w  #FONT_WIDTH,d3

pStr_L4:
	addq.l  #1,a3                              ; increment ch

; Read the next character and stop at the null terminator.
pStr_L5:
	move.b  (a3),d0                            ; ch
	bne     pStr_L1
	movem.l -14(a6),d3/d4/a3                   ; restore d3/d4/a3
	unlk    a6
	rts

;---------------------------------------------------------------
; Shared Subroutines
;---------------------------------------------------------------
CMN_RST_ALL:
	movem.l (a7)+,d3/d4/d5/d6/d7/a3/a4/a5
	unlk    a6
	rts

CMN_RST_D34:
	movem.l (a7)+,d3/d4
	unlk    a6
	rts

CMN_RST_BMP:
	movem.l (a7)+,d3/d4/d5/d6/d7/a3/a4
	unlk    a6
	rts

	globl   _get_video_base
	globl   _set_video_base
	globl   _clearScreen
	globl   _clearRegion
	globl   _plotPixel
	globl   _plotHorizontalLine
	globl   _plotVerticalLine
	globl   _plotLine
	globl   _plotRectangle
	globl   _plotSquare
	globl   _plotTriangle
	globl   _plot8bitBitmap
	globl   _plot16bitBitmap
	globl   _plot32bitBitmap
	globl   _plotCharacter
	globl   _plotString
