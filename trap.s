              	xref _doVBL
		xdef _trap0,_trap0_isr,_vblIsr
_trap0:		trap #0 ; this subroutine is a wrapper
		rts ; which invokes the ISR

_trap0_isr:     rte ; this routine is the ISR itself

_vblIsr:       movem.l d0-2/a0-2,-(sp)
                jsr     _doVBL
                movem.l (sp)+,d0-2/a0-2
                rte ;