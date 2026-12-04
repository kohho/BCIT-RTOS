	public _start
_start	
	lds	#_stack_top	; set initial stack pointer
	movw	#0,2,-s		; terminate return chain (what's this?)t
	movw	#0,2,-s		; terminate frame chain (what's this?)
	tfr	s,x		; set initial frame pointer
	jsr 	_crt1__Fv	; run crt1 - check name in proj.map
