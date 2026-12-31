/* Diagnostic arm64 "kernel": paint the continuous-splash framebuffer white, then idle. */
	.text
	.globl _start
_start:
	b	real
	.long	0
	.quad	0		/* text_offset */
	.quad	0x10000		/* image_size */
	.quad	0xa		/* LE, 4K pages, place anywhere */
	.quad	0, 0, 0
	.ascii	"ARMd"
	.long	0
real:
	ldr	x1, =0x90001000
	ldr	x2, =(720*1560*3)
	add	x2, x1, x2
	mov	x3, #-1
1:	str	x3, [x1], #8
	cmp	x1, x2
	b.lo	1b
	dsb	sy
2:	wfe
	b	2b
	.ltorg
