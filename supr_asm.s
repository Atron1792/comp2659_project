	xdef	_Su
	xdef	_isSu

; UINT32 Su(UINT32 ssp);
;
; Brief: Executes the Super GEMDOS call
;
; Register Table:
; ---------------
; d0	-	Holds the old system stack pointer so it can be returned.
; a6	-	Holds the address of the start of the stack frame.
SU_SSP		equ	8

_Su:
	link	a6,#0
	movem.l	d1-d2/a0-a2,-(sp)

	move.l	SU_SSP(a6),-(sp)
	move.w	#$20,-(sp)
	trap	#1
	lea		-20(a6),sp

	movem.l	(sp)+,d1-d2/a0-a2
	unlk	a6
	rts


; UINT8 isSu(void);
;
; Purpose: Checks if code is in Super mode or not.
;
; Register Table:
; ---------------
; d0	-	Holds the returned value of isSu() indicating whether we are in
;			Super Mode or not.
;		-	The return value indicating if we are in Super mode or not.

_isSu:
	move.l	#1,-(sp)
	bsr		_Su
	addq.l	#4,sp
	tst.l	d0
	bne		ISU_IS_SUPER
	clr.b	d0
	bra	ISU_RETURN
ISU_IS_SUPER:
	moveq	#1,d0
ISU_RETURN:
	rts

	globl	_Su
	globl	_isSu
