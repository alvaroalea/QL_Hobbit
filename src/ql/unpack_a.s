! void unpack(const unsigned char *src, unsigned char *dst, unsigned char *dst_end);
! LZ4 block decompression; the C it follows is unpack_c in unpack.c.
! Byte accesses only (no alignment to care about). d0-d1/a0-a1 are free,
! d2/a2-a3 are saved.
!
! a0 = src, a1 = dst, a2 = dst_end, a3 = from
! d0 = token, then the match length; d1 = a length or the offset
	.sect	.text
	.align	2
	.extern	_unpack
_unpack:
	movem.l	d2/a2/a3,-(a7)
	move.l	16(a7),a0
	move.l	20(a7),a1
	move.l	24(a7),a2

token:				! token = *src++
	moveq	#0,d0
	move.b	(a0)+,d0
	moveq	#0,d1		! n = token >> 4
	move.b	d0,d1
	lsr.w	#4,d1
	beq	nolit
	cmp.w	#15,d1
	bne	lit
	moveq	#0,d2		! while the byte is 255, add the next
litmore:
	move.b	(a0)+,d2
	add.w	d2,d1
	cmp.b	#255,d2
	beq	litmore
lit:				! while (n--) *dst++ = *src++
	cmp.w	#16,d1
	bls	l_tail
l_long:
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	sub.w	#16,d1
	cmp.w	#16,d1
	bhi	l_long
l_tail:
	add.w	d1,d1
	neg.w	d1
	jmp	l_end(pc,d1.w)
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
	move.b	(a0)+,(a1)+
l_end:
nolit:
	cmpa.l	a2,a1		! if (dst >= dst_end) return
	bcc	done

	moveq	#0,d1		! from = dst - (src[0] | src[1] << 8)
	move.b	1(a0),d1
	lsl.w	#8,d1
	move.b	(a0),d1
	addq.l	#2,a0
	move.l	a1,a3
	suba.l	d1,a3

	and.w	#15,d0		! n = token & 15, more bytes, + 4
	cmp.w	#15,d0
	bne	match
	moveq	#0,d2
matmore:
	move.b	(a0)+,d2
	add.w	d2,d0
	cmp.b	#255,d2
	beq	matmore
match:				! while (n--) *dst++ = *from++
	addq.w	#4,d0
	cmp.w	#16,d0
	bls	m_tail
m_long:
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	sub.w	#16,d0
	cmp.w	#16,d0
	bhi	m_long
m_tail:
	add.w	d0,d0
	neg.w	d0
	jmp	m_end(pc,d0.w)
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
	move.b	(a3)+,(a1)+
m_end:
	bra	token

done:
	movem.l	(a7)+,d2/a2/a3
	rts
