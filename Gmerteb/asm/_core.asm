;============================================
; core.asm file
;============================================

.code

    FnButtonHandlerCommon PROC
	jmp rdx
    FnButtonHandlerCommon ENDP

	FnCallwith1Param	PROC
	jmp rdx
    FnCallwith1Param	ENDP

	FnCallwith1ParamCall	PROC
	call rdx
    FnCallwith1ParamCall	ENDP

	FnCallwithoutParam	PROC
	jmp rcx
    FnCallwithoutParam	ENDP

	FnGetValuewith1Param	PROC
	sub rsp, 90h
	call rdx
	add rsp, 90h
	ret
    FnGetValuewith1Param	ENDP

	FnCallwith2Param	PROC
	sub rsp, 30h
	call r8
	add rsp, 30h
	ret
	FnCallwith2Param	ENDP

	FnCallwith2ParamLongFunc	PROC
	sub rsp, 0B0h
	call r8
	add rsp, 0B0h
	ret
	FnCallwith2ParamLongFunc	ENDP

	FnCallWith2ParamQF PROC
	sub rsp, 30h
	movd xmm0, rdx
	call r8
	add rsp, 30h
	ret
	FnCallWith2ParamQF	ENDP

	FnCallwith3Param	PROC
	sub rsp, 30h
	call r9
	add rsp, 30h
	ret
	FnCallwith3Param	ENDP

	FnCallwith3ParamJmp		PROC
	jmp r9
	FnCallwith3ParamJmp		ENDP

	FnCallwith2ParamJmp PROC
	jmp r8
	FnCallwith2ParamJmp ENDP

	FnCallMoveXYZ		PROC
	push rbx
	sub rsp, 60h
	mov rbx,rcx
	mov rcx, [rbx+8]
	mov rax, qword ptr [rdx]
	mov [rsp+40h], rax
	mov eax,[rdx+8]
	mov [rsp+48h],eax
	jmp r8
	FnCallMoveXYZ		ENDP

	FnCallwith4Param	PROC
	mov rax, [rsp+28h]
	jmp rax
	FnCallwith4Param	ENDP

	FnCallwith5Param	PROC
	mov rax, [rsp+30h]
	jmp rax
	FnCallwith5Param	ENDP

	FnCallwith6Param	PROC
	mov rax, [rsp+38h]
	jmp rax
	FnCallwith6Param	ENDP

	FnCallwith7Param	PROC
	mov rax, [rsp+40h]
	jmp rax
	FnCallwith7Param	ENDP

	FnCallwith8Param	PROC
	mov rax, [rsp+48h]
	jmp rax
	FnCallwith8Param	ENDP

	FnCallwith9Param	PROC
	mov rax, [rsp+50h]
	jmp rax
	FnCallwith9Param	ENDP

	FnCallwith10Param	PROC
	mov rax, [rsp+58h]
	jmp rax
	FnCallwith10Param	ENDP

	FnCallwith11Param	PROC
	mov rax, [rsp+60h]
	jmp rax
	FnCallwith11Param	ENDP

	FnCallwith12Param	PROC
	mov rax, [rsp+68h]
	jmp rax
	FnCallwith12Param	ENDP

	FnCallwith13Param	PROC
	mov rax, [rsp+70h]
	jmp rax
	FnCallwith13Param	ENDP

	FnCallwith19Param	PROC
	mov rax, [rsp+0A0h]
	jmp rax
	FnCallwith19Param	ENDP

	FnCallSetPercent	PROC
	sub rsp, 30h
	movd xmm1, rdx
	call r8
	add rsp, 30h
	ret
	FnCallSetPercent	ENDP

	FnMatrixCommandFly	PROC
	movq xmm2, r8
	movq xmm3, r9
	mov rax, [rsp+38h]
	jmp rax
	ret
	FnMatrixCommandFly	ENDP



END

; To compile this file use:
; ml64.exe /c DivInt64.asm