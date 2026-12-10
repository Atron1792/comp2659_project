			xdef	_IKBD_isr
			xdef	_keyPressed

			xref	_addToShiftBuffer
			xref	_addToKeyBuffer
			xref	_handleSpecialAction
			xref	_hasSpecial
			xref	_isKeyMod
			xref	_maskLevelToggle
			xref	_setRelMousePos

IKBD_STATUS_REG		equ	$FFFFFC00
IKBD_RDR_REG		equ	$FFFFFC02
MIDI_STATUS_REG		equ	$FFFFFC04
MIDI_RDR_REG		equ	$FFFFFC06

IRQ_BIT			equ	7
IKBD_BREAK_BIT		equ	7
IKBD_MAX_SCANCODE	equ	$72
IKBD_MIN_SCANCODE	equ	$01
IKBD_PRIORITY_LEV	equ	6

MFP_IN_SERVICE_B_REG	equ	$FFFFFA11
IKBD_MFP_SERVICE_BIT	equ	6

; Mouse constants
MSE_X			equ	0
MSE_Y			equ	2
MSE_LEFT_CLICK	equ	4
MSE_RIGHT_CLICK	equ	6
MSE_POS_CHANGE	equ	8

MSE_RCLICK_BIT	equ	0
MSE_LCLICK_BIT	equ	1

MIN_MSE_PKT		equ	$F8
MAX_MSE_PKT		equ	$FB


; void IKBD_isr(void)
;
; PURPOSE: Handles keyboard and mouse input.
;
; Register Table:
; ---------------
; d0	-	Holds the returned result indicating whether a scancode corresponds
;			to a key modifier.
;		-	Holds a boolean value indicating whether a special action has
;			occurred.
; d4	-	Holds a boolean value indicating whether a scancode corresponds to
;			a key modifier.
; d5	-	Holds the value recieved by the keyboard.
; d6	-	Holds a boolean value that indicates  (1) when a make code is being
;			handled and FALSE (0) when a break code is being handled.
_IKBD_isr:
	movem.l	d0-d7/a0-a6,-(sp)

	; If keyboard has nothing in buffer,
	; get out of dodge
	btst.b	#IRQ_BIT,IKBD_STATUS_REG
	bne	ikbd_get_val

	; Check if MIDI is causing an interrupt
	btst.b	#IRQ_BIT,MIDI_STATUS_REG
	bne	ikbd_read_midi

	; A spurious interrupt is not good;
	; fail gracefully
	bra	ikbd_return
ikbd_read_midi:
	tst.b	MIDI_RDR_REG
	bra	ikbd_return
ikbd_get_val:
	clr.l	d5
	move.b	IKBD_RDR_REG,d5

	; Check if mouse packet has previously been received
	; If no mouse packets have been processed before, check
	; for a mouse header packet
	tst.b	mouse_packets_received
	bhi	ikbd_manage_mouse
	cmpi.b	#MIN_MSE_PKT,d5
	blo	ikbd_handle_keys
ikbd_manage_mouse:
	move.b	d5,-(sp)
	jsr	handleMouse
	addq.l	#2,sp
	bra	ikbd_return
ikbd_handle_keys:
	; Determine wheather dealing with a make or break code
	bclr.l	#IKBD_BREAK_BIT,d5
	bne	ikbd_break_code
	move.l	#1,d6
	addq.b	#1,keys_pressed
	bra	ikbd_chk_scancode
ikbd_break_code:
	; If no keys have been pressed, then the break code is
	; from before the current keyboard ISR was activated. In
	; that case, the value will be ignored.
	move.l	#0,d6
	tst.b	keys_pressed
	beq	ikbd_return
	subq.b	#1,keys_pressed
ikbd_chk_scancode:
	; Check if scancode is valid
	cmpi.b	#IKBD_MAX_SCANCODE,d5
	bhi	ikbd_return
	cmpi.b	#IKBD_MIN_SCANCODE,d5
	blo	ikbd_return

	; Handle key modifiers
	move.w	d5,-(sp)
	jsr	_isKeyMod
	addq.l	#2,sp
	move.b	d0,d4
	beq	ikbd_handle_key

	move.w	d5,-(sp)
	jsr	_addToShiftBuffer
	addq.l	#2,sp
ikbd_handle_key:
	; Handle any special actions associated with
	; the current key and modifiers.
	move.w	d5,-(sp)
	jsr	_hasSpecial
	addq.l	#2,sp

	cmpi.b	#1,d0
	bne	ikbd_key_buff

	move.w	d6,-(sp)
	move.w	d5,-(sp)
	jsr	_handleSpecialAction
	addq.l	#4,sp
	bra	ikbd_return
ikbd_key_buff:
	; Do not handle any break codes; otherwise, everything
	; would be handled twice.
	cmpi.b	#1,d6
	bne	ikbd_return

	; Do not handle any key modifiers
	cmpi.b	#1,d4
	beq	ikbd_return

	move.w	d5,-(sp)
	jsr	_addToKeyBuffer
	addq.l	#2,sp
ikbd_return:
	; Ensure MIDI or keyboard aren't still interrupting
	; Otherwise, the ISR won't run anymore
	btst.b	#IRQ_BIT,IKBD_STATUS_REG
	bne	ikbd_get_val
	btst.b	#IRQ_BIT,MIDI_STATUS_REG
	bne	ikbd_read_midi

	movem.l	(sp)+,d0-d7/a0-a6
	bclr.b	#IKBD_MFP_SERVICE_BIT,MFP_IN_SERVICE_B_REG
	rte


; void handleMouse(UINT8 packet)
;
; PURPOSE: Handles mouse packets.
;
; Details: Every time the function is run, mouse_packets_received is incremented
;		   until all three mouse packets are handled. 
;
; Register Table:
; ---------------
; d0	-	Holds the value from a mouse packet
; a3	-	Holds the address of the mouse struct
; a6	-	Holds the address to the start of the stack frame

MSE_PACKET_PARAM	equ	8

handleMouse:
	link	a6,#0
	movem.l	d0-d7,-(sp)
	move.b	MSE_PACKET_PARAM(a6),d0

	addq.b	#1,mouse_packets_received
	beq	mseFstPkt
	cmpi.b	#2,mouse_packets_received
	beq	mseSndPkt
	cmpi.b	#3,mouse_packets_received
	beq	mseTrdPkt
	
	; Return safe guard
	bra	mseReturn

mseFstPkt:
	; A mouse header packet contains data on what buttons
	; (if any) have been pressed.
	lea	_mouse,a3
	btst.l	#MSE_LCLICK_BIT,d0
	beq	MSE_N_LCLICK
	move.w	#1,MSE_LEFT_CLICK(a3)

MSE_N_LCLICK:
	btst.l	#MSE_RCLICK_BIT,d0
	beq	mseReturn
	move.w	#1,MSE_RIGHT_CLICK(a3)
	bra	mseReturn

mseSndPkt:
	; Handle the second mouse packet (which specifies the
	; signed change in x).
	ext.w	d0
	move.w	d0,mouse_dx
	bra	mseReturn

mseTrdPkt:
	; Handle the third mouse packet (which specifies the
	; signed change in y).
	ext.w	d0
	move.w	d0,-(sp)
	move.w	mouse_dy,-(sp)
	jsr	_setRelMousePos
	addq.l	#4,sp
	clr.b	mouse_packets_received

mseReturn:
	movem.l	(sp)+,d0-d7/a0-a6
	unlk	a6
	rts



; UINT8 keyPressed(void)
;
; PURPOSE: Returns if a key is being pressed or not.
;
; Register Table:
; ---------------
; d0	-	Holds the BOOLEAN value to be returned.
_keyPressed:
	move.w	#IKBD_PRIORITY_LEV,-(sp)
	jsr	_maskLevelToggle
	addq.l	#2,sp

	tst.b	keys_pressed
	beq	keyP_not_press
	move.b	#1,d0
	bra	keyP_return

keyP_not_press:
	move.b	#0,d0

keyP_return:
	move.w	#IKBD_PRIORITY_LEV,-(sp)
	jsr	_maskLevelToggle
	addq.l	#2,sp
	rts


mouse_dx:		dc.w	0
mouse_dy:		dc.w	0
keys_pressed:		dc.b	0
mouse_packets_received:	dc.b	0
