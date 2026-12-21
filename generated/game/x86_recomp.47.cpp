#include "x86_recomp_shared.h"

X86_FUNC(__imp__sub_00155970) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155970 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155976 fdiv [0x001F99E0]
	{ uint32_t ea = (uint32_t)(0x1F99E0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015597C fstp [0x0029E8DC]
	{ uint32_t ea = (uint32_t)(0x29E8DCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155982 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155970, __imp__sub_00155970)

X86_FUNC(__imp__sub_00155990) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155990 fld [0x001F99E0]
	{ uint32_t ea = (uint32_t)(0x1F99E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155996 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015599C fstp [0x0029E8E0]
	{ uint32_t ea = (uint32_t)(0x29E8E0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001559A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155990, __imp__sub_00155990)

X86_FUNC(__imp__sub_001559B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001559B0 fld [0x001F99E0]
	{ uint32_t ea = (uint32_t)(0x1F99E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001559B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001559BC fstp [0x0029E8D8]
	{ uint32_t ea = (uint32_t)(0x29E8D8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001559C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001559B0, __imp__sub_001559B0)

X86_FUNC(__imp__sub_001559D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001559D0 mov eax, [0x001F99EC]
	{ uint32_t ea = (uint32_t)(0x1F99ECu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001559D5 mov [0x0029E8E4], eax
	{ uint32_t ea = (uint32_t)(0x29E8E4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001559DA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001559D0, __imp__sub_001559D0)

X86_FUNC(__imp__sub_001559E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001559E0 fld [0x001F99C8]
	{ uint32_t ea = (uint32_t)(0x1F99C8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001559E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001559E8 fstp [0x0029E8D4]
	{ uint32_t ea = (uint32_t)(0x29E8D4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001559EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001559E0, __imp__sub_001559E0)

X86_FUNC(__imp__sub_001559F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001559F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001559F6 fdiv [0x001F99C8]
	{ uint32_t ea = (uint32_t)(0x1F99C8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001559FC fstp [0x0029E8C8]
	{ uint32_t ea = (uint32_t)(0x29E8C8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155A02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001559F0, __imp__sub_001559F0)

X86_FUNC(__imp__sub_00155A10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155A10 fld [0x001F99C8]
	{ uint32_t ea = (uint32_t)(0x1F99C8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155A16 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155A1C fstp [0x0029E8CC]
	{ uint32_t ea = (uint32_t)(0x29E8CCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155A22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155A10, __imp__sub_00155A10)

X86_FUNC(__imp__sub_00155A30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155A30 fld [0x001F99C8]
	{ uint32_t ea = (uint32_t)(0x1F99C8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155A36 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155A3C fstp [0x0029E8C4]
	{ uint32_t ea = (uint32_t)(0x29E8C4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155A42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155A30, __imp__sub_00155A30)

X86_FUNC(__imp__sub_00155A50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155A50 mov eax, [0x001F99D4]
	{ uint32_t ea = (uint32_t)(0x1F99D4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155A55 mov [0x0029E8D0], eax
	{ uint32_t ea = (uint32_t)(0x29E8D0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00155A5A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155A50, __imp__sub_00155A50)

X86_FUNC(__imp__sub_00155A60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155A60 fld [0x001F99B8]
	{ uint32_t ea = (uint32_t)(0x1F99B8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155A66 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155A68 fstp [0x0029E8C0]
	{ uint32_t ea = (uint32_t)(0x29E8C0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155A6E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155A60, __imp__sub_00155A60)

X86_FUNC(__imp__sub_00155A70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155A70 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155A76 fdiv [0x001F99B8]
	{ uint32_t ea = (uint32_t)(0x1F99B8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00155A7C fstp [0x0029E8B4]
	{ uint32_t ea = (uint32_t)(0x29E8B4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155A82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155A70, __imp__sub_00155A70)

X86_FUNC(__imp__sub_00155A90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155A90 fld [0x001F99B8]
	{ uint32_t ea = (uint32_t)(0x1F99B8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155A96 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155A9C fstp [0x0029E8B8]
	{ uint32_t ea = (uint32_t)(0x29E8B8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155AA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155A90, __imp__sub_00155A90)

X86_FUNC(__imp__sub_00155AB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155AB0 fld [0x001F99B8]
	{ uint32_t ea = (uint32_t)(0x1F99B8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155AB6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155ABC fstp [0x0029E8B0]
	{ uint32_t ea = (uint32_t)(0x29E8B0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155AC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155AB0, __imp__sub_00155AB0)

X86_FUNC(__imp__sub_00155AD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155AD0 mov eax, [0x001F99C4]
	{ uint32_t ea = (uint32_t)(0x1F99C4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155AD5 mov [0x0029E8BC], eax
	{ uint32_t ea = (uint32_t)(0x29E8BCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00155ADA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155AD0, __imp__sub_00155AD0)

X86_FUNC(__imp__sub_00155AE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155AE0 fld [0x001F99A8]
	{ uint32_t ea = (uint32_t)(0x1F99A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155AE6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155AE8 fstp [0x0029E8AC]
	{ uint32_t ea = (uint32_t)(0x29E8ACu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155AEE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155AE0, __imp__sub_00155AE0)

X86_FUNC(__imp__sub_00155AF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155AF0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155AF6 fdiv [0x001F99A8]
	{ uint32_t ea = (uint32_t)(0x1F99A8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00155AFC fstp [0x0029E8A0]
	{ uint32_t ea = (uint32_t)(0x29E8A0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155B02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155AF0, __imp__sub_00155AF0)

X86_FUNC(__imp__sub_00155B10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155B10 fld [0x001F99A8]
	{ uint32_t ea = (uint32_t)(0x1F99A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155B16 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155B1C fstp [0x0029E8A4]
	{ uint32_t ea = (uint32_t)(0x29E8A4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155B22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155B10, __imp__sub_00155B10)

X86_FUNC(__imp__sub_00155B30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155B30 fld [0x001F99A8]
	{ uint32_t ea = (uint32_t)(0x1F99A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155B36 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155B3C fstp [0x0029E89C]
	{ uint32_t ea = (uint32_t)(0x29E89Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155B42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155B30, __imp__sub_00155B30)

X86_FUNC(__imp__sub_00155B50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155B50 mov eax, [0x001F99B4]
	{ uint32_t ea = (uint32_t)(0x1F99B4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155B55 mov [0x0029E8A8], eax
	{ uint32_t ea = (uint32_t)(0x29E8A8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00155B5A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155B50, __imp__sub_00155B50)

X86_FUNC(__imp__sub_00155B60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155B60 fld [0x001F9998]
	{ uint32_t ea = (uint32_t)(0x1F9998u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155B66 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155B68 fstp [0x0029E898]
	{ uint32_t ea = (uint32_t)(0x29E898u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155B6E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155B60, __imp__sub_00155B60)

X86_FUNC(__imp__sub_00155B70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155B70 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155B76 fdiv [0x001F9998]
	{ uint32_t ea = (uint32_t)(0x1F9998u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00155B7C fstp [0x0029E88C]
	{ uint32_t ea = (uint32_t)(0x29E88Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155B82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155B70, __imp__sub_00155B70)

X86_FUNC(__imp__sub_00155B90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155B90 fld [0x001F9998]
	{ uint32_t ea = (uint32_t)(0x1F9998u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155B96 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155B9C fstp [0x0029E890]
	{ uint32_t ea = (uint32_t)(0x29E890u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155BA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155B90, __imp__sub_00155B90)

X86_FUNC(__imp__sub_00155BB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155BB0 fld [0x001F9998]
	{ uint32_t ea = (uint32_t)(0x1F9998u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155BB6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155BBC fstp [0x0029E888]
	{ uint32_t ea = (uint32_t)(0x29E888u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155BC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155BB0, __imp__sub_00155BB0)

X86_FUNC(__imp__sub_00155BD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155BD0 mov eax, [0x001F99A4]
	{ uint32_t ea = (uint32_t)(0x1F99A4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155BD5 mov [0x0029E894], eax
	{ uint32_t ea = (uint32_t)(0x29E894u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00155BDA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155BD0, __imp__sub_00155BD0)

X86_FUNC(__imp__sub_00155BE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155BE0 fld [0x001F9988]
	{ uint32_t ea = (uint32_t)(0x1F9988u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155BE6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155BE8 fstp [0x0029E884]
	{ uint32_t ea = (uint32_t)(0x29E884u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155BEE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155BE0, __imp__sub_00155BE0)

X86_FUNC(__imp__sub_00155BF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155BF0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155BF6 fdiv [0x001F9988]
	{ uint32_t ea = (uint32_t)(0x1F9988u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00155BFC fstp [0x0029E878]
	{ uint32_t ea = (uint32_t)(0x29E878u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155C02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155BF0, __imp__sub_00155BF0)

X86_FUNC(__imp__sub_00155C10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155C10 fld [0x001F9988]
	{ uint32_t ea = (uint32_t)(0x1F9988u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155C16 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155C1C fstp [0x0029E87C]
	{ uint32_t ea = (uint32_t)(0x29E87Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155C22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155C10, __imp__sub_00155C10)

X86_FUNC(__imp__sub_00155C30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155C30 fld [0x001F9988]
	{ uint32_t ea = (uint32_t)(0x1F9988u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155C36 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155C3C fstp [0x0029E874]
	{ uint32_t ea = (uint32_t)(0x29E874u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155C42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155C30, __imp__sub_00155C30)

X86_FUNC(__imp__sub_00155C50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155C50 mov eax, [0x001F9994]
	{ uint32_t ea = (uint32_t)(0x1F9994u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155C55 mov [0x0029E880], eax
	{ uint32_t ea = (uint32_t)(0x29E880u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00155C5A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155C50, __imp__sub_00155C50)

X86_FUNC(__imp__sub_00155C60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155C60 fld [0x001F9954]
	{ uint32_t ea = (uint32_t)(0x1F9954u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155C66 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155C68 fstp [0x0029E870]
	{ uint32_t ea = (uint32_t)(0x29E870u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155C6E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155C60, __imp__sub_00155C60)

X86_FUNC(__imp__sub_00155C70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155C70 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155C76 fdiv [0x001F9954]
	{ uint32_t ea = (uint32_t)(0x1F9954u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00155C7C fstp [0x0029E864]
	{ uint32_t ea = (uint32_t)(0x29E864u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155C82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155C70, __imp__sub_00155C70)

X86_FUNC(__imp__sub_00155C90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155C90 fld [0x001F9954]
	{ uint32_t ea = (uint32_t)(0x1F9954u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155C96 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155C9C fstp [0x0029E868]
	{ uint32_t ea = (uint32_t)(0x29E868u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155CA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155C90, __imp__sub_00155C90)

X86_FUNC(__imp__sub_00155CB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155CB0 fld [0x001F9954]
	{ uint32_t ea = (uint32_t)(0x1F9954u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155CB6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155CBC fstp [0x0029E860]
	{ uint32_t ea = (uint32_t)(0x29E860u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155CC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155CB0, __imp__sub_00155CB0)

X86_FUNC(__imp__sub_00155CD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155CD0 mov eax, [0x001F9960]
	{ uint32_t ea = (uint32_t)(0x1F9960u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155CD5 mov [0x0029E86C], eax
	{ uint32_t ea = (uint32_t)(0x29E86Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00155CDA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155CD0, __imp__sub_00155CD0)

X86_FUNC(__imp__sub_00155CE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155CE0 fld [0x001F9944]
	{ uint32_t ea = (uint32_t)(0x1F9944u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155CE6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155CE8 fstp [0x0029E85C]
	{ uint32_t ea = (uint32_t)(0x29E85Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155CEE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155CE0, __imp__sub_00155CE0)

X86_FUNC(__imp__sub_00155CF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155CF0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155CF6 fdiv [0x001F9944]
	{ uint32_t ea = (uint32_t)(0x1F9944u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00155CFC fstp [0x0029E850]
	{ uint32_t ea = (uint32_t)(0x29E850u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155D02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155CF0, __imp__sub_00155CF0)

X86_FUNC(__imp__sub_00155D10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155D10 fld [0x001F9944]
	{ uint32_t ea = (uint32_t)(0x1F9944u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155D16 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155D1C fstp [0x0029E854]
	{ uint32_t ea = (uint32_t)(0x29E854u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155D22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155D10, __imp__sub_00155D10)

X86_FUNC(__imp__sub_00155D30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155D30 fld [0x001F9944]
	{ uint32_t ea = (uint32_t)(0x1F9944u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155D36 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155D3C fstp [0x0029E84C]
	{ uint32_t ea = (uint32_t)(0x29E84Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155D42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155D30, __imp__sub_00155D30)

X86_FUNC(__imp__sub_00155D50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155D50 mov eax, [0x001F9950]
	{ uint32_t ea = (uint32_t)(0x1F9950u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155D55 mov [0x0029E858], eax
	{ uint32_t ea = (uint32_t)(0x29E858u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00155D5A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155D50, __imp__sub_00155D50)

X86_FUNC(__imp__sub_00155D60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155D60 fld [0x001F9934]
	{ uint32_t ea = (uint32_t)(0x1F9934u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155D66 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155D68 fstp [0x0029E848]
	{ uint32_t ea = (uint32_t)(0x29E848u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155D6E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155D60, __imp__sub_00155D60)

X86_FUNC(__imp__sub_00155D70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155D70 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155D76 fdiv [0x001F9934]
	{ uint32_t ea = (uint32_t)(0x1F9934u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00155D7C fstp [0x0029E83C]
	{ uint32_t ea = (uint32_t)(0x29E83Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155D82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155D70, __imp__sub_00155D70)

X86_FUNC(__imp__sub_00155D90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155D90 fld [0x001F9934]
	{ uint32_t ea = (uint32_t)(0x1F9934u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155D96 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155D9C fstp [0x0029E840]
	{ uint32_t ea = (uint32_t)(0x29E840u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155DA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155D90, __imp__sub_00155D90)

X86_FUNC(__imp__sub_00155DB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155DB0 fld [0x001F9934]
	{ uint32_t ea = (uint32_t)(0x1F9934u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155DB6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155DBC fstp [0x0029E838]
	{ uint32_t ea = (uint32_t)(0x29E838u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155DC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155DB0, __imp__sub_00155DB0)

X86_FUNC(__imp__sub_00155DD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155DD0 mov eax, [0x001F9940]
	{ uint32_t ea = (uint32_t)(0x1F9940u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155DD5 mov [0x0029E844], eax
	{ uint32_t ea = (uint32_t)(0x29E844u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00155DDA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155DD0, __imp__sub_00155DD0)

X86_FUNC(__imp__sub_00155DE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155DE0 fld [0x001F97A4]
	{ uint32_t ea = (uint32_t)(0x1F97A4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155DE6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155DE8 fstp [0x0029E834]
	{ uint32_t ea = (uint32_t)(0x29E834u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155DEE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155DE0, __imp__sub_00155DE0)

X86_FUNC(__imp__sub_00155DF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155DF0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155DF6 fdiv [0x001F97A4]
	{ uint32_t ea = (uint32_t)(0x1F97A4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00155DFC fstp [0x0029E824]
	{ uint32_t ea = (uint32_t)(0x29E824u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155E02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155DF0, __imp__sub_00155DF0)

X86_FUNC(__imp__sub_00155E10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155E10 fld [0x001F97A4]
	{ uint32_t ea = (uint32_t)(0x1F97A4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155E16 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155E1C fstp [0x0029E82C]
	{ uint32_t ea = (uint32_t)(0x29E82Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155E22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155E10, __imp__sub_00155E10)

X86_FUNC(__imp__sub_00155E30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155E30 fld [0x001F97A4]
	{ uint32_t ea = (uint32_t)(0x1F97A4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155E36 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155E3C fstp [0x0029E820]
	{ uint32_t ea = (uint32_t)(0x29E820u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155E42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155E30, __imp__sub_00155E30)

X86_FUNC(__imp__sub_00155E50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155E50 mov eax, [0x001F97B0]
	{ uint32_t ea = (uint32_t)(0x1F97B0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155E55 mov [0x0029E830], eax
	{ uint32_t ea = (uint32_t)(0x29E830u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00155E5A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155E50, __imp__sub_00155E50)

X86_FUNC(__imp__sub_00155E60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155E60 fld [0x001F97A4]
	{ uint32_t ea = (uint32_t)(0x1F97A4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155E66 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155E6C fstp [0x0029E828]
	{ uint32_t ea = (uint32_t)(0x29E828u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155E72 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155E60, __imp__sub_00155E60)

X86_FUNC(__imp__sub_00155E80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155E80 fld [0x001F96EC]
	{ uint32_t ea = (uint32_t)(0x1F96ECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155E86 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155E88 fstp [0x0029E81C]
	{ uint32_t ea = (uint32_t)(0x29E81Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155E8E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155E80, __imp__sub_00155E80)

X86_FUNC(__imp__sub_00155E90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155E90 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155E96 fdiv [0x001F96EC]
	{ uint32_t ea = (uint32_t)(0x1F96ECu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00155E9C fstp [0x0029E810]
	{ uint32_t ea = (uint32_t)(0x29E810u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155EA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155E90, __imp__sub_00155E90)

X86_FUNC(__imp__sub_00155EB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155EB0 fld [0x001F96EC]
	{ uint32_t ea = (uint32_t)(0x1F96ECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155EB6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155EBC fstp [0x0029E814]
	{ uint32_t ea = (uint32_t)(0x29E814u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155EC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155EB0, __imp__sub_00155EB0)

X86_FUNC(__imp__sub_00155ED0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155ED0 fld [0x001F96EC]
	{ uint32_t ea = (uint32_t)(0x1F96ECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155ED6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155EDC fstp [0x0029E80C]
	{ uint32_t ea = (uint32_t)(0x29E80Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155EE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155ED0, __imp__sub_00155ED0)

X86_FUNC(__imp__sub_00155EF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155EF0 mov eax, [0x001F96F8]
	{ uint32_t ea = (uint32_t)(0x1F96F8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155EF5 mov [0x0029E818], eax
	{ uint32_t ea = (uint32_t)(0x29E818u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00155EFA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155EF0, __imp__sub_00155EF0)

X86_FUNC(__imp__sub_00155F00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155F00 fld [0x001F96FC]
	{ uint32_t ea = (uint32_t)(0x1F96FCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155F06 fmul [0x001F96FC]
	{ uint32_t ea = (uint32_t)(0x1F96FCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155F0C fld [0x001F9700]
	{ uint32_t ea = (uint32_t)(0x1F9700u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155F12 fmul [0x001F9700]
	{ uint32_t ea = (uint32_t)(0x1F9700u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155F18 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 00155F1A fsqrt
	{ X87_ST(0) = x87_prec(ctx, std::sqrt(X87_ST(0))); }
	// 00155F1C fstp [0x0029E808]
	{ uint32_t ea = (uint32_t)(0x29E808u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155F22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155F00, __imp__sub_00155F00)

X86_FUNC(__imp__sub_00155F30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155F30 push 0x15B270
	{ uint32_t v = (uint32_t)(0x15B270u); X86_PUSH32(v); }
	// 00155F35 call 0x00028443
	X86_PUSH32(0x155F3Au); sub_00028443(ctx, base);
	// 00155F3A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00155F3B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155F30, __imp__sub_00155F30)

X86_FUNC(__imp__sub_00155F40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155F40 fld [0x001F96C4]
	{ uint32_t ea = (uint32_t)(0x1F96C4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155F46 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155F48 fstp [0x0029E804]
	{ uint32_t ea = (uint32_t)(0x29E804u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155F4E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155F40, __imp__sub_00155F40)

X86_FUNC(__imp__sub_00155F50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155F50 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155F56 fdiv [0x001F96C4]
	{ uint32_t ea = (uint32_t)(0x1F96C4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00155F5C fstp [0x0029E7F8]
	{ uint32_t ea = (uint32_t)(0x29E7F8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155F62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155F50, __imp__sub_00155F50)

X86_FUNC(__imp__sub_00155F70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155F70 fld [0x001F96C4]
	{ uint32_t ea = (uint32_t)(0x1F96C4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155F76 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155F7C fstp [0x0029E7FC]
	{ uint32_t ea = (uint32_t)(0x29E7FCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155F82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155F70, __imp__sub_00155F70)

X86_FUNC(__imp__sub_00155F90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155F90 fld [0x001F96C4]
	{ uint32_t ea = (uint32_t)(0x1F96C4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155F96 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155F9C fstp [0x0029E7F4]
	{ uint32_t ea = (uint32_t)(0x29E7F4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155FA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155F90, __imp__sub_00155F90)

X86_FUNC(__imp__sub_00155FB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155FB0 mov eax, [0x001F96D0]
	{ uint32_t ea = (uint32_t)(0x1F96D0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155FB5 mov [0x0029E800], eax
	{ uint32_t ea = (uint32_t)(0x29E800u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00155FBA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155FB0, __imp__sub_00155FB0)

X86_FUNC(__imp__sub_00155FC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155FC0 fld [0x001F9610]
	{ uint32_t ea = (uint32_t)(0x1F9610u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155FC6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155FC8 fstp [0x0029E7EC]
	{ uint32_t ea = (uint32_t)(0x29E7ECu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155FCE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155FC0, __imp__sub_00155FC0)

X86_FUNC(__imp__sub_00155FD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155FD0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155FD6 fdiv [0x001F9610]
	{ uint32_t ea = (uint32_t)(0x1F9610u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00155FDC fstp [0x0029E7E0]
	{ uint32_t ea = (uint32_t)(0x29E7E0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155FE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155FD0, __imp__sub_00155FD0)

X86_FUNC(__imp__sub_00155FF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155FF0 fld [0x001F9610]
	{ uint32_t ea = (uint32_t)(0x1F9610u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155FF6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00155FFC fstp [0x0029E7E4]
	{ uint32_t ea = (uint32_t)(0x29E7E4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156002 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155FF0, __imp__sub_00155FF0)

X86_FUNC(__imp__sub_00156010) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156010 fld [0x001F9610]
	{ uint32_t ea = (uint32_t)(0x1F9610u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156016 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015601C fstp [0x0029E7DC]
	{ uint32_t ea = (uint32_t)(0x29E7DCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156022 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156010, __imp__sub_00156010)

X86_FUNC(__imp__sub_00156030) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156030 mov eax, [0x001F961C]
	{ uint32_t ea = (uint32_t)(0x1F961Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156035 mov [0x0029E7E8], eax
	{ uint32_t ea = (uint32_t)(0x29E7E8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015603A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156030, __imp__sub_00156030)

X86_FUNC(__imp__sub_00156040) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156040 fld [0x001F96B0]
	{ uint32_t ea = (uint32_t)(0x1F96B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156046 fmul [0x001F96B0]
	{ uint32_t ea = (uint32_t)(0x1F96B0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015604C fstp [0x0029E7F0]
	{ uint32_t ea = (uint32_t)(0x29E7F0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156052 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156040, __imp__sub_00156040)

X86_FUNC(__imp__sub_00156060) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156060 fld [0x001F9600]
	{ uint32_t ea = (uint32_t)(0x1F9600u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156066 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156068 fstp [0x0029E7D8]
	{ uint32_t ea = (uint32_t)(0x29E7D8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015606E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156060, __imp__sub_00156060)

X86_FUNC(__imp__sub_00156070) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156070 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156076 fdiv [0x001F9600]
	{ uint32_t ea = (uint32_t)(0x1F9600u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015607C fstp [0x0029E7CC]
	{ uint32_t ea = (uint32_t)(0x29E7CCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156082 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156070, __imp__sub_00156070)

X86_FUNC(__imp__sub_00156090) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156090 fld [0x001F9600]
	{ uint32_t ea = (uint32_t)(0x1F9600u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156096 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015609C fstp [0x0029E7D0]
	{ uint32_t ea = (uint32_t)(0x29E7D0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001560A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156090, __imp__sub_00156090)

X86_FUNC(__imp__sub_001560B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001560B0 fld [0x001F9600]
	{ uint32_t ea = (uint32_t)(0x1F9600u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001560B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001560BC fstp [0x0029E7C8]
	{ uint32_t ea = (uint32_t)(0x29E7C8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001560C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001560B0, __imp__sub_001560B0)

X86_FUNC(__imp__sub_001560D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001560D0 mov eax, [0x001F960C]
	{ uint32_t ea = (uint32_t)(0x1F960Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001560D5 mov [0x0029E7D4], eax
	{ uint32_t ea = (uint32_t)(0x29E7D4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001560DA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001560D0, __imp__sub_001560D0)

X86_FUNC(__imp__sub_001560E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001560E0 fld [0x001F95F0]
	{ uint32_t ea = (uint32_t)(0x1F95F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001560E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001560E8 fstp [0x0029E7C4]
	{ uint32_t ea = (uint32_t)(0x29E7C4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001560EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001560E0, __imp__sub_001560E0)

X86_FUNC(__imp__sub_001560F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001560F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001560F6 fdiv [0x001F95F0]
	{ uint32_t ea = (uint32_t)(0x1F95F0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001560FC fstp [0x0029E7B8]
	{ uint32_t ea = (uint32_t)(0x29E7B8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156102 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001560F0, __imp__sub_001560F0)

X86_FUNC(__imp__sub_00156110) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156110 fld [0x001F95F0]
	{ uint32_t ea = (uint32_t)(0x1F95F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156116 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015611C fstp [0x0029E7BC]
	{ uint32_t ea = (uint32_t)(0x29E7BCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156122 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156110, __imp__sub_00156110)

X86_FUNC(__imp__sub_00156130) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156130 fld [0x001F95F0]
	{ uint32_t ea = (uint32_t)(0x1F95F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156136 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015613C fstp [0x0029E7B4]
	{ uint32_t ea = (uint32_t)(0x29E7B4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156142 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156130, __imp__sub_00156130)

X86_FUNC(__imp__sub_00156150) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156150 mov eax, [0x001F95FC]
	{ uint32_t ea = (uint32_t)(0x1F95FCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156155 mov [0x0029E7C0], eax
	{ uint32_t ea = (uint32_t)(0x29E7C0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015615A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156150, __imp__sub_00156150)

X86_FUNC(__imp__sub_00156160) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156160 fld [0x001F95E0]
	{ uint32_t ea = (uint32_t)(0x1F95E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156166 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156168 fstp [0x0029E7B0]
	{ uint32_t ea = (uint32_t)(0x29E7B0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015616E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156160, __imp__sub_00156160)

X86_FUNC(__imp__sub_00156170) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156170 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156176 fdiv [0x001F95E0]
	{ uint32_t ea = (uint32_t)(0x1F95E0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015617C fstp [0x0029E7A4]
	{ uint32_t ea = (uint32_t)(0x29E7A4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156182 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156170, __imp__sub_00156170)

X86_FUNC(__imp__sub_00156190) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156190 fld [0x001F95E0]
	{ uint32_t ea = (uint32_t)(0x1F95E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156196 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015619C fstp [0x0029E7A8]
	{ uint32_t ea = (uint32_t)(0x29E7A8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001561A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156190, __imp__sub_00156190)

X86_FUNC(__imp__sub_001561B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001561B0 fld [0x001F95E0]
	{ uint32_t ea = (uint32_t)(0x1F95E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001561B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001561BC fstp [0x0029E7A0]
	{ uint32_t ea = (uint32_t)(0x29E7A0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001561C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001561B0, __imp__sub_001561B0)

X86_FUNC(__imp__sub_001561D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001561D0 mov eax, [0x001F95EC]
	{ uint32_t ea = (uint32_t)(0x1F95ECu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001561D5 mov [0x0029E7AC], eax
	{ uint32_t ea = (uint32_t)(0x29E7ACu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001561DA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001561D0, __imp__sub_001561D0)

X86_FUNC(__imp__sub_001561E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001561E0 fld [0x001F95C8]
	{ uint32_t ea = (uint32_t)(0x1F95C8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001561E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001561E8 fstp [0x0029E784]
	{ uint32_t ea = (uint32_t)(0x29E784u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001561EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001561E0, __imp__sub_001561E0)

X86_FUNC(__imp__sub_001561F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001561F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001561F6 fdiv [0x001F95C8]
	{ uint32_t ea = (uint32_t)(0x1F95C8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001561FC fstp [0x0029E778]
	{ uint32_t ea = (uint32_t)(0x29E778u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156202 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001561F0, __imp__sub_001561F0)

X86_FUNC(__imp__sub_00156210) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156210 fld [0x001F95C8]
	{ uint32_t ea = (uint32_t)(0x1F95C8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156216 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015621C fstp [0x0029E77C]
	{ uint32_t ea = (uint32_t)(0x29E77Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156222 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156210, __imp__sub_00156210)

X86_FUNC(__imp__sub_00156230) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156230 fld [0x001F95C8]
	{ uint32_t ea = (uint32_t)(0x1F95C8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156236 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015623C fstp [0x0029E774]
	{ uint32_t ea = (uint32_t)(0x29E774u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156242 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156230, __imp__sub_00156230)

X86_FUNC(__imp__sub_00156250) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156250 mov eax, [0x001F95D4]
	{ uint32_t ea = (uint32_t)(0x1F95D4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156255 mov [0x0029E780], eax
	{ uint32_t ea = (uint32_t)(0x29E780u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015625A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156250, __imp__sub_00156250)

X86_FUNC(__imp__sub_00156260) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156260 fld [0x001F95B8]
	{ uint32_t ea = (uint32_t)(0x1F95B8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156266 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156268 fstp [0x0029E768]
	{ uint32_t ea = (uint32_t)(0x29E768u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015626E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156260, __imp__sub_00156260)

X86_FUNC(__imp__sub_00156270) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156270 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156276 fdiv [0x001F95B8]
	{ uint32_t ea = (uint32_t)(0x1F95B8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015627C fstp [0x0029E75C]
	{ uint32_t ea = (uint32_t)(0x29E75Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156282 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156270, __imp__sub_00156270)

X86_FUNC(__imp__sub_00156290) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156290 fld [0x001F95B8]
	{ uint32_t ea = (uint32_t)(0x1F95B8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156296 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015629C fstp [0x0029E760]
	{ uint32_t ea = (uint32_t)(0x29E760u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001562A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156290, __imp__sub_00156290)

X86_FUNC(__imp__sub_001562B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001562B0 fld [0x001F95B8]
	{ uint32_t ea = (uint32_t)(0x1F95B8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001562B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001562BC fstp [0x0029E758]
	{ uint32_t ea = (uint32_t)(0x29E758u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001562C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001562B0, __imp__sub_001562B0)

X86_FUNC(__imp__sub_001562D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001562D0 mov eax, [0x001F95C4]
	{ uint32_t ea = (uint32_t)(0x1F95C4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001562D5 mov [0x0029E764], eax
	{ uint32_t ea = (uint32_t)(0x29E764u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001562DA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001562D0, __imp__sub_001562D0)

X86_FUNC(__imp__sub_001562E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001562E0 fld [0x001F95A8]
	{ uint32_t ea = (uint32_t)(0x1F95A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001562E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001562E8 fstp [0x0029E754]
	{ uint32_t ea = (uint32_t)(0x29E754u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001562EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001562E0, __imp__sub_001562E0)

X86_FUNC(__imp__sub_001562F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001562F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001562F6 fdiv [0x001F95A8]
	{ uint32_t ea = (uint32_t)(0x1F95A8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001562FC fstp [0x0029E748]
	{ uint32_t ea = (uint32_t)(0x29E748u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156302 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001562F0, __imp__sub_001562F0)

X86_FUNC(__imp__sub_00156310) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156310 fld [0x001F95A8]
	{ uint32_t ea = (uint32_t)(0x1F95A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156316 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015631C fstp [0x0029E74C]
	{ uint32_t ea = (uint32_t)(0x29E74Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156322 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156310, __imp__sub_00156310)

X86_FUNC(__imp__sub_00156330) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156330 fld [0x001F95A8]
	{ uint32_t ea = (uint32_t)(0x1F95A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156336 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015633C fstp [0x0029E744]
	{ uint32_t ea = (uint32_t)(0x29E744u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156342 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156330, __imp__sub_00156330)

X86_FUNC(__imp__sub_00156350) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156350 mov eax, [0x001F95B4]
	{ uint32_t ea = (uint32_t)(0x1F95B4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156355 mov [0x0029E750], eax
	{ uint32_t ea = (uint32_t)(0x29E750u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015635A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156350, __imp__sub_00156350)

X86_FUNC(__imp__sub_00156360) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156360 fld [0x001F944C]
	{ uint32_t ea = (uint32_t)(0x1F944Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156366 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156368 fstp [0x0029E740]
	{ uint32_t ea = (uint32_t)(0x29E740u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015636E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156360, __imp__sub_00156360)

X86_FUNC(__imp__sub_00156370) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156370 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156376 fdiv [0x001F944C]
	{ uint32_t ea = (uint32_t)(0x1F944Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015637C fstp [0x0029E734]
	{ uint32_t ea = (uint32_t)(0x29E734u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156382 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156370, __imp__sub_00156370)

X86_FUNC(__imp__sub_00156390) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156390 fld [0x001F944C]
	{ uint32_t ea = (uint32_t)(0x1F944Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156396 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015639C fstp [0x0029E738]
	{ uint32_t ea = (uint32_t)(0x29E738u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001563A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156390, __imp__sub_00156390)

X86_FUNC(__imp__sub_001563B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001563B0 fld [0x001F944C]
	{ uint32_t ea = (uint32_t)(0x1F944Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001563B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001563BC fstp [0x0029E730]
	{ uint32_t ea = (uint32_t)(0x29E730u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001563C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001563B0, __imp__sub_001563B0)

X86_FUNC(__imp__sub_001563D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001563D0 mov eax, [0x001F9468]
	{ uint32_t ea = (uint32_t)(0x1F9468u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001563D5 mov [0x0029E73C], eax
	{ uint32_t ea = (uint32_t)(0x29E73Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001563DA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001563D0, __imp__sub_001563D0)

X86_FUNC(__imp__sub_001563E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001563E0 fld [0x001F93EC]
	{ uint32_t ea = (uint32_t)(0x1F93ECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001563E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001563E8 fstp [0x0029E72C]
	{ uint32_t ea = (uint32_t)(0x29E72Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001563EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001563E0, __imp__sub_001563E0)

X86_FUNC(__imp__sub_001563F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001563F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001563F6 fdiv [0x001F93EC]
	{ uint32_t ea = (uint32_t)(0x1F93ECu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001563FC fstp [0x0029E720]
	{ uint32_t ea = (uint32_t)(0x29E720u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156402 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001563F0, __imp__sub_001563F0)

X86_FUNC(__imp__sub_00156410) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156410 fld [0x001F93EC]
	{ uint32_t ea = (uint32_t)(0x1F93ECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156416 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015641C fstp [0x0029E724]
	{ uint32_t ea = (uint32_t)(0x29E724u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156422 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156410, __imp__sub_00156410)

X86_FUNC(__imp__sub_00156430) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156430 fld [0x001F93EC]
	{ uint32_t ea = (uint32_t)(0x1F93ECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156436 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015643C fstp [0x0029E71C]
	{ uint32_t ea = (uint32_t)(0x29E71Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156442 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156430, __imp__sub_00156430)

X86_FUNC(__imp__sub_00156450) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156450 mov eax, [0x001F93FC]
	{ uint32_t ea = (uint32_t)(0x1F93FCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156455 mov [0x0029E728], eax
	{ uint32_t ea = (uint32_t)(0x29E728u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015645A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156450, __imp__sub_00156450)

X86_FUNC(__imp__sub_00156460) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156460 fld [0x001F93C0]
	{ uint32_t ea = (uint32_t)(0x1F93C0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156466 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156468 fstp [0x0029E718]
	{ uint32_t ea = (uint32_t)(0x29E718u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015646E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156460, __imp__sub_00156460)

X86_FUNC(__imp__sub_00156470) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156470 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156476 fdiv [0x001F93C0]
	{ uint32_t ea = (uint32_t)(0x1F93C0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015647C fstp [0x0029E70C]
	{ uint32_t ea = (uint32_t)(0x29E70Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156482 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156470, __imp__sub_00156470)

X86_FUNC(__imp__sub_00156490) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156490 fld [0x001F93C0]
	{ uint32_t ea = (uint32_t)(0x1F93C0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156496 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015649C fstp [0x0029E710]
	{ uint32_t ea = (uint32_t)(0x29E710u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001564A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156490, __imp__sub_00156490)

X86_FUNC(__imp__sub_001564B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001564B0 fld [0x001F93C0]
	{ uint32_t ea = (uint32_t)(0x1F93C0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001564B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001564BC fstp [0x0029E708]
	{ uint32_t ea = (uint32_t)(0x29E708u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001564C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001564B0, __imp__sub_001564B0)

X86_FUNC(__imp__sub_001564D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001564D0 mov eax, [0x001F93CC]
	{ uint32_t ea = (uint32_t)(0x1F93CCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001564D5 mov [0x0029E714], eax
	{ uint32_t ea = (uint32_t)(0x29E714u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001564DA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001564D0, __imp__sub_001564D0)

X86_FUNC(__imp__sub_001564E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001564E0 fld [0x001F938C]
	{ uint32_t ea = (uint32_t)(0x1F938Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001564E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001564E8 fstp [0x0029E704]
	{ uint32_t ea = (uint32_t)(0x29E704u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001564EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001564E0, __imp__sub_001564E0)

X86_FUNC(__imp__sub_001564F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001564F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001564F6 fdiv [0x001F938C]
	{ uint32_t ea = (uint32_t)(0x1F938Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001564FC fstp [0x0029E6F8]
	{ uint32_t ea = (uint32_t)(0x29E6F8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156502 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001564F0, __imp__sub_001564F0)

X86_FUNC(__imp__sub_00156510) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156510 fld [0x001F938C]
	{ uint32_t ea = (uint32_t)(0x1F938Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156516 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015651C fstp [0x0029E6FC]
	{ uint32_t ea = (uint32_t)(0x29E6FCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156522 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156510, __imp__sub_00156510)

X86_FUNC(__imp__sub_00156530) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156530 fld [0x001F938C]
	{ uint32_t ea = (uint32_t)(0x1F938Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156536 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015653C fstp [0x0029E6F4]
	{ uint32_t ea = (uint32_t)(0x29E6F4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156542 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156530, __imp__sub_00156530)

X86_FUNC(__imp__sub_00156550) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156550 mov eax, [0x001F9398]
	{ uint32_t ea = (uint32_t)(0x1F9398u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156555 mov [0x0029E700], eax
	{ uint32_t ea = (uint32_t)(0x29E700u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015655A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156550, __imp__sub_00156550)

X86_FUNC(__imp__sub_00156560) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156560 fld [0x001F9360]
	{ uint32_t ea = (uint32_t)(0x1F9360u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156566 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156568 fstp [0x0029E6F0]
	{ uint32_t ea = (uint32_t)(0x29E6F0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015656E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156560, __imp__sub_00156560)

X86_FUNC(__imp__sub_00156570) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156570 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156576 fdiv [0x001F9360]
	{ uint32_t ea = (uint32_t)(0x1F9360u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015657C fstp [0x0029E6B4]
	{ uint32_t ea = (uint32_t)(0x29E6B4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156582 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156570, __imp__sub_00156570)

X86_FUNC(__imp__sub_00156590) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156590 fld [0x001F9360]
	{ uint32_t ea = (uint32_t)(0x1F9360u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156596 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015659C fstp [0x0029E6B8]
	{ uint32_t ea = (uint32_t)(0x29E6B8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001565A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156590, __imp__sub_00156590)

X86_FUNC(__imp__sub_001565B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001565B0 fld [0x001F9360]
	{ uint32_t ea = (uint32_t)(0x1F9360u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001565B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001565BC fstp [0x0029E6B0]
	{ uint32_t ea = (uint32_t)(0x29E6B0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001565C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001565B0, __imp__sub_001565B0)

X86_FUNC(__imp__sub_001565D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001565D0 mov eax, [0x001F936C]
	{ uint32_t ea = (uint32_t)(0x1F936Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001565D5 mov [0x0029E6EC], eax
	{ uint32_t ea = (uint32_t)(0x29E6ECu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001565DA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001565D0, __imp__sub_001565D0)

X86_FUNC(__imp__sub_001565E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001565E0 push 0x15B2C0
	{ uint32_t v = (uint32_t)(0x15B2C0u); X86_PUSH32(v); }
	// 001565E5 call 0x00028443
	X86_PUSH32(0x1565EAu); sub_00028443(ctx, base);
	// 001565EA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001565EB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001565E0, __imp__sub_001565E0)

X86_FUNC(__imp__sub_001565F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001565F0 fld [0x001F9300]
	{ uint32_t ea = (uint32_t)(0x1F9300u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001565F6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001565F8 fstp [0x0029E6A4]
	{ uint32_t ea = (uint32_t)(0x29E6A4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001565FE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001565F0, __imp__sub_001565F0)

X86_FUNC(__imp__sub_00156600) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156600 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156606 fdiv [0x001F9300]
	{ uint32_t ea = (uint32_t)(0x1F9300u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015660C fstp [0x0029E694]
	{ uint32_t ea = (uint32_t)(0x29E694u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156612 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156600, __imp__sub_00156600)

X86_FUNC(__imp__sub_00156620) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156620 fld [0x001F9300]
	{ uint32_t ea = (uint32_t)(0x1F9300u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156626 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015662C fstp [0x0029E69C]
	{ uint32_t ea = (uint32_t)(0x29E69Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156632 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156620, __imp__sub_00156620)

X86_FUNC(__imp__sub_00156640) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156640 fld [0x001F9300]
	{ uint32_t ea = (uint32_t)(0x1F9300u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156646 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015664C fstp [0x0029E690]
	{ uint32_t ea = (uint32_t)(0x29E690u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156652 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156640, __imp__sub_00156640)

X86_FUNC(__imp__sub_00156660) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156660 mov eax, [0x001F930C]
	{ uint32_t ea = (uint32_t)(0x1F930Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156665 mov [0x0029E6A0], eax
	{ uint32_t ea = (uint32_t)(0x29E6A0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015666A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156660, __imp__sub_00156660)

X86_FUNC(__imp__sub_00156670) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156670 mov dword ptr [0x0029E68C], 0xFFFFFFFF
	{ uint32_t ea = (uint32_t)(0x29E68Cu); X86_MEM32(ea) = (uint32_t)(0xFFFFFFFFu); }
	// 0015667A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156670, __imp__sub_00156670)

X86_FUNC(__imp__sub_00156680) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156680 mov dword ptr [0x0029E6AC], 0xFFFFFFFF
	{ uint32_t ea = (uint32_t)(0x29E6ACu); X86_MEM32(ea) = (uint32_t)(0xFFFFFFFFu); }
	// 0015668A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156680, __imp__sub_00156680)

X86_FUNC(__imp__sub_00156690) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156690 mov eax, [0x001F9334]
	{ uint32_t ea = (uint32_t)(0x1F9334u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156695 mov [0x0029E6A8], eax
	{ uint32_t ea = (uint32_t)(0x29E6A8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015669A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156690, __imp__sub_00156690)

X86_FUNC(__imp__sub_001566A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001566A0 mov eax, [0x001F931C]
	{ uint32_t ea = (uint32_t)(0x1F931Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001566A5 mov [0x0029E698], eax
	{ uint32_t ea = (uint32_t)(0x29E698u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001566AA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001566A0, __imp__sub_001566A0)

X86_FUNC(__imp__sub_001566B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001566B0 push 0x15B2D0
	{ uint32_t v = (uint32_t)(0x15B2D0u); X86_PUSH32(v); }
	// 001566B5 call 0x00028443
	X86_PUSH32(0x1566BAu); sub_00028443(ctx, base);
	// 001566BA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001566BB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001566B0, __imp__sub_001566B0)

X86_FUNC(__imp__sub_001566C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001566C0 push 0x15B2E0
	{ uint32_t v = (uint32_t)(0x15B2E0u); X86_PUSH32(v); }
	// 001566C5 call 0x00028443
	X86_PUSH32(0x1566CAu); sub_00028443(ctx, base);
	// 001566CA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001566CB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001566C0, __imp__sub_001566C0)

X86_FUNC(__imp__sub_001566D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001566D0 push 0x15B2F0
	{ uint32_t v = (uint32_t)(0x15B2F0u); X86_PUSH32(v); }
	// 001566D5 call 0x00028443
	X86_PUSH32(0x1566DAu); sub_00028443(ctx, base);
	// 001566DA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001566DB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001566D0, __imp__sub_001566D0)

X86_FUNC(__imp__sub_001566E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001566E0 push 0x15B300
	{ uint32_t v = (uint32_t)(0x15B300u); X86_PUSH32(v); }
	// 001566E5 call 0x00028443
	X86_PUSH32(0x1566EAu); sub_00028443(ctx, base);
	// 001566EA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001566EB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001566E0, __imp__sub_001566E0)

X86_FUNC(__imp__sub_001566F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001566F0 push 0x15B310
	{ uint32_t v = (uint32_t)(0x15B310u); X86_PUSH32(v); }
	// 001566F5 call 0x00028443
	X86_PUSH32(0x1566FAu); sub_00028443(ctx, base);
	// 001566FA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001566FB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001566F0, __imp__sub_001566F0)

X86_FUNC(__imp__sub_00156700) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156700 push 0x15B320
	{ uint32_t v = (uint32_t)(0x15B320u); X86_PUSH32(v); }
	// 00156705 call 0x00028443
	X86_PUSH32(0x15670Au); sub_00028443(ctx, base);
	// 0015670A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015670B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156700, __imp__sub_00156700)

X86_FUNC(__imp__sub_00156710) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156710 push 0x15B330
	{ uint32_t v = (uint32_t)(0x15B330u); X86_PUSH32(v); }
	// 00156715 call 0x00028443
	X86_PUSH32(0x15671Au); sub_00028443(ctx, base);
	// 0015671A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015671B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156710, __imp__sub_00156710)

X86_FUNC(__imp__sub_00156720) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156720 push 0x15B340
	{ uint32_t v = (uint32_t)(0x15B340u); X86_PUSH32(v); }
	// 00156725 call 0x00028443
	X86_PUSH32(0x15672Au); sub_00028443(ctx, base);
	// 0015672A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015672B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156720, __imp__sub_00156720)

X86_FUNC(__imp__sub_00156730) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156730 fld [0x001F92F0]
	{ uint32_t ea = (uint32_t)(0x1F92F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156736 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156738 fstp [0x0029E688]
	{ uint32_t ea = (uint32_t)(0x29E688u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015673E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156730, __imp__sub_00156730)

X86_FUNC(__imp__sub_00156740) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156740 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156746 fdiv [0x001F92F0]
	{ uint32_t ea = (uint32_t)(0x1F92F0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015674C fstp [0x0029E67C]
	{ uint32_t ea = (uint32_t)(0x29E67Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156752 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156740, __imp__sub_00156740)

X86_FUNC(__imp__sub_00156760) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156760 fld [0x001F92F0]
	{ uint32_t ea = (uint32_t)(0x1F92F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156766 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015676C fstp [0x0029E680]
	{ uint32_t ea = (uint32_t)(0x29E680u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156772 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156760, __imp__sub_00156760)

X86_FUNC(__imp__sub_00156780) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156780 fld [0x001F92F0]
	{ uint32_t ea = (uint32_t)(0x1F92F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156786 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015678C fstp [0x0029E678]
	{ uint32_t ea = (uint32_t)(0x29E678u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156792 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156780, __imp__sub_00156780)

X86_FUNC(__imp__sub_001567A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001567A0 mov eax, [0x001F92FC]
	{ uint32_t ea = (uint32_t)(0x1F92FCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001567A5 mov [0x0029E684], eax
	{ uint32_t ea = (uint32_t)(0x29E684u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001567AA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001567A0, __imp__sub_001567A0)

X86_FUNC(__imp__sub_001567B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001567B0 fld [0x001F92B0]
	{ uint32_t ea = (uint32_t)(0x1F92B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001567B6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001567B8 fstp [0x0029E674]
	{ uint32_t ea = (uint32_t)(0x29E674u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001567BE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001567B0, __imp__sub_001567B0)

X86_FUNC(__imp__sub_001567C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001567C0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001567C6 fdiv [0x001F92B0]
	{ uint32_t ea = (uint32_t)(0x1F92B0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001567CC fstp [0x0029E668]
	{ uint32_t ea = (uint32_t)(0x29E668u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001567D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001567C0, __imp__sub_001567C0)

X86_FUNC(__imp__sub_001567E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001567E0 fld [0x001F92B0]
	{ uint32_t ea = (uint32_t)(0x1F92B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001567E6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001567EC fstp [0x0029E66C]
	{ uint32_t ea = (uint32_t)(0x29E66Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001567F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001567E0, __imp__sub_001567E0)

X86_FUNC(__imp__sub_00156800) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156800 fld [0x001F92B0]
	{ uint32_t ea = (uint32_t)(0x1F92B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156806 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015680C fstp [0x0029E664]
	{ uint32_t ea = (uint32_t)(0x29E664u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156812 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156800, __imp__sub_00156800)

X86_FUNC(__imp__sub_00156820) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156820 mov eax, [0x001F92BC]
	{ uint32_t ea = (uint32_t)(0x1F92BCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156825 mov [0x0029E670], eax
	{ uint32_t ea = (uint32_t)(0x29E670u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015682A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156820, __imp__sub_00156820)

X86_FUNC(__imp__sub_00156830) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156830 fld [0x001F92A0]
	{ uint32_t ea = (uint32_t)(0x1F92A0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156836 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156838 fstp [0x0029E660]
	{ uint32_t ea = (uint32_t)(0x29E660u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015683E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156830, __imp__sub_00156830)

X86_FUNC(__imp__sub_00156840) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156840 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156846 fdiv [0x001F92A0]
	{ uint32_t ea = (uint32_t)(0x1F92A0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015684C fstp [0x0029E654]
	{ uint32_t ea = (uint32_t)(0x29E654u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156852 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156840, __imp__sub_00156840)

X86_FUNC(__imp__sub_00156860) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156860 fld [0x001F92A0]
	{ uint32_t ea = (uint32_t)(0x1F92A0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156866 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015686C fstp [0x0029E658]
	{ uint32_t ea = (uint32_t)(0x29E658u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156872 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156860, __imp__sub_00156860)

X86_FUNC(__imp__sub_00156880) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156880 fld [0x001F92A0]
	{ uint32_t ea = (uint32_t)(0x1F92A0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156886 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015688C fstp [0x0029E650]
	{ uint32_t ea = (uint32_t)(0x29E650u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156892 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156880, __imp__sub_00156880)

X86_FUNC(__imp__sub_001568A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001568A0 mov eax, [0x001F92AC]
	{ uint32_t ea = (uint32_t)(0x1F92ACu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001568A5 mov [0x0029E65C], eax
	{ uint32_t ea = (uint32_t)(0x29E65Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001568AA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001568A0, __imp__sub_001568A0)

X86_FUNC(__imp__sub_001568B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001568B0 fld [0x001F9290]
	{ uint32_t ea = (uint32_t)(0x1F9290u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001568B6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001568B8 fstp [0x0029E610]
	{ uint32_t ea = (uint32_t)(0x29E610u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001568BE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001568B0, __imp__sub_001568B0)

X86_FUNC(__imp__sub_001568C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001568C0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001568C6 fdiv [0x001F9290]
	{ uint32_t ea = (uint32_t)(0x1F9290u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001568CC fstp [0x0029E604]
	{ uint32_t ea = (uint32_t)(0x29E604u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001568D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001568C0, __imp__sub_001568C0)

X86_FUNC(__imp__sub_001568E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001568E0 fld [0x001F9290]
	{ uint32_t ea = (uint32_t)(0x1F9290u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001568E6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001568EC fstp [0x0029E608]
	{ uint32_t ea = (uint32_t)(0x29E608u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001568F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001568E0, __imp__sub_001568E0)

X86_FUNC(__imp__sub_00156900) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156900 fld [0x001F9290]
	{ uint32_t ea = (uint32_t)(0x1F9290u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156906 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015690C fstp [0x0029E600]
	{ uint32_t ea = (uint32_t)(0x29E600u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156912 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156900, __imp__sub_00156900)

X86_FUNC(__imp__sub_00156920) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156920 mov eax, [0x001F929C]
	{ uint32_t ea = (uint32_t)(0x1F929Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156925 mov [0x0029E60C], eax
	{ uint32_t ea = (uint32_t)(0x29E60Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015692A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156920, __imp__sub_00156920)

X86_FUNC(__imp__sub_00156930) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156930 mov eax, 0x29E61C
	{ ctx.eax = (uint32_t)(0x29E61Cu); }
	// 00156935 mov edx, 0x03
	{ ctx.edx = (uint32_t)(0x3u); }
	// 0015693A xor ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a ^ b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015693C lea esp, [esp]
	ctx.esp = (uint32_t)((uint32_t)(ctx.esp));
loc_00156940:
	// 00156940 mov [eax-0x08], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156943 mov [eax-0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156946 mov [eax], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156948 mov [eax+0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015694B mov [eax+0x08], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015694E add eax, 0x14
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156951 dec edx
	{ uint32_t a = (uint32_t)(ctx.edx);  uint32_t r = (uint32_t)(a - 1); ctx.edx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156952 jnz 0x00156940
	if (!zf) { X86_BARRIER(); goto loc_00156940; }
	// 00156954 push 0x15B350
	{ uint32_t v = (uint32_t)(0x15B350u); X86_PUSH32(v); }
	// 00156959 call 0x00028443
	X86_PUSH32(0x15695Eu); sub_00028443(ctx, base);
	// 0015695E pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015695F ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156930, __imp__sub_00156930)

X86_FUNC(__imp__sub_00156960) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156960 fld [0x001F9280]
	{ uint32_t ea = (uint32_t)(0x1F9280u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156966 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156968 fstp [0x0029E5FC]
	{ uint32_t ea = (uint32_t)(0x29E5FCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015696E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156960, __imp__sub_00156960)

X86_FUNC(__imp__sub_00156970) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156970 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156976 fdiv [0x001F9280]
	{ uint32_t ea = (uint32_t)(0x1F9280u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015697C fstp [0x0029E5F0]
	{ uint32_t ea = (uint32_t)(0x29E5F0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156982 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156970, __imp__sub_00156970)

X86_FUNC(__imp__sub_00156990) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156990 fld [0x001F9280]
	{ uint32_t ea = (uint32_t)(0x1F9280u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156996 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015699C fstp [0x0029E5F4]
	{ uint32_t ea = (uint32_t)(0x29E5F4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001569A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156990, __imp__sub_00156990)

X86_FUNC(__imp__sub_001569B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001569B0 fld [0x001F9280]
	{ uint32_t ea = (uint32_t)(0x1F9280u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001569B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001569BC fstp [0x0029E5EC]
	{ uint32_t ea = (uint32_t)(0x29E5ECu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001569C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001569B0, __imp__sub_001569B0)

X86_FUNC(__imp__sub_001569D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001569D0 mov eax, [0x001F928C]
	{ uint32_t ea = (uint32_t)(0x1F928Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001569D5 mov [0x0029E5F8], eax
	{ uint32_t ea = (uint32_t)(0x29E5F8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001569DA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001569D0, __imp__sub_001569D0)

X86_FUNC(__imp__sub_001569E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001569E0 fld [0x001F9270]
	{ uint32_t ea = (uint32_t)(0x1F9270u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001569E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001569E8 fstp [0x0029E5E8]
	{ uint32_t ea = (uint32_t)(0x29E5E8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001569EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001569E0, __imp__sub_001569E0)

X86_FUNC(__imp__sub_001569F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001569F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001569F6 fdiv [0x001F9270]
	{ uint32_t ea = (uint32_t)(0x1F9270u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001569FC fstp [0x0029E5DC]
	{ uint32_t ea = (uint32_t)(0x29E5DCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156A02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001569F0, __imp__sub_001569F0)

X86_FUNC(__imp__sub_00156A10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156A10 fld [0x001F9270]
	{ uint32_t ea = (uint32_t)(0x1F9270u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156A16 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00156A1C fstp [0x0029E5E0]
	{ uint32_t ea = (uint32_t)(0x29E5E0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156A22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156A10, __imp__sub_00156A10)

X86_FUNC(__imp__sub_00156A30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156A30 fld [0x001F9270]
	{ uint32_t ea = (uint32_t)(0x1F9270u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156A36 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00156A3C fstp [0x0029E5D8]
	{ uint32_t ea = (uint32_t)(0x29E5D8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156A42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156A30, __imp__sub_00156A30)

X86_FUNC(__imp__sub_00156A50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156A50 mov eax, [0x001F927C]
	{ uint32_t ea = (uint32_t)(0x1F927Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156A55 mov [0x0029E5E4], eax
	{ uint32_t ea = (uint32_t)(0x29E5E4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00156A5A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156A50, __imp__sub_00156A50)

X86_FUNC(__imp__sub_00156A60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156A60 fld [0x001F9260]
	{ uint32_t ea = (uint32_t)(0x1F9260u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156A66 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156A68 fstp [0x0029E3F0]
	{ uint32_t ea = (uint32_t)(0x29E3F0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156A6E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156A60, __imp__sub_00156A60)

X86_FUNC(__imp__sub_00156A70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156A70 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156A76 fdiv [0x001F9260]
	{ uint32_t ea = (uint32_t)(0x1F9260u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00156A7C fstp [0x0029E3E4]
	{ uint32_t ea = (uint32_t)(0x29E3E4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156A82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156A70, __imp__sub_00156A70)

X86_FUNC(__imp__sub_00156A90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156A90 fld [0x001F9260]
	{ uint32_t ea = (uint32_t)(0x1F9260u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156A96 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00156A9C fstp [0x0029E3E8]
	{ uint32_t ea = (uint32_t)(0x29E3E8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156AA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156A90, __imp__sub_00156A90)

X86_FUNC(__imp__sub_00156AB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156AB0 fld [0x001F9260]
	{ uint32_t ea = (uint32_t)(0x1F9260u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156AB6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00156ABC fstp [0x0029E3E0]
	{ uint32_t ea = (uint32_t)(0x29E3E0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156AC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156AB0, __imp__sub_00156AB0)

X86_FUNC(__imp__sub_00156AD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156AD0 mov eax, [0x001F926C]
	{ uint32_t ea = (uint32_t)(0x1F926Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156AD5 mov [0x0029E3EC], eax
	{ uint32_t ea = (uint32_t)(0x29E3ECu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00156ADA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156AD0, __imp__sub_00156AD0)

X86_FUNC(__imp__sub_00156AE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156AE0 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00156AE1 mov eax, 0x29E400
	{ ctx.eax = (uint32_t)(0x29E400u); }
	// 00156AE6 mov esi, 0x08
	{ ctx.esi = (uint32_t)(0x8u); }
	// 00156AEB xor ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a ^ b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156AED mov edx, 0x3F800000
	{ ctx.edx = (uint32_t)(0x3F800000u); }
loc_00156AF2:
	// 00156AF2 mov dword ptr [eax-0x08], 0x204398
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(0x204398u); }
	// 00156AF9 mov [eax+0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156AFC mov [eax], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156AFE mov [eax-0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B01 mov [eax+0x08], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B04 mov [eax+0x0C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B07 mov [eax+0x10], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00156B0A mov [eax+0x14], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00156B0D mov [eax+0x18], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x18u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B10 mov [eax+0x1C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x1Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B13 mov [eax+0x20], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x20u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00156B16 mov [eax+0x24], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x24u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00156B19 mov [eax+0x28], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x28u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00156B1C mov [eax+0x30], cl
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x30u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 00156B1F add eax, 0x3C
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x3Cu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156B22 dec esi
	{ uint32_t a = (uint32_t)(ctx.esi);  uint32_t r = (uint32_t)(a - 1); ctx.esi = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156B23 jnz 0x00156AF2
	if (!zf) { X86_BARRIER(); goto loc_00156AF2; }
	// 00156B25 push 0x15B3C0
	{ uint32_t v = (uint32_t)(0x15B3C0u); X86_PUSH32(v); }
	// 00156B2A call 0x00028443
	X86_PUSH32(0x156B2Fu); sub_00028443(ctx, base);
	// 00156B2F add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156B32 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00156B33 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156AE0, __imp__sub_00156AE0)

X86_FUNC(__imp__sub_00156B40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156B40 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00156B41 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00156B42 mov eax, 0x29D5D8
	{ ctx.eax = (uint32_t)(0x29D5D8u); }
	// 00156B47 mov edi, 0x04
	{ ctx.edi = (uint32_t)(0x4u); }
	// 00156B4C xor ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a ^ b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156B4E mov edi, edi
	{ ctx.edi = (uint32_t)(ctx.edi); }
loc_00156B50:
	// 00156B50 mov dword ptr [eax-0x40C], 0x7FFFFFFF
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFBF4u); X86_MEM32(ea) = (uint32_t)(0x7FFFFFFFu); }
	// 00156B5A mov [eax-0x08], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B5D mov edx, eax
	{ ctx.edx = (uint32_t)(ctx.eax); }
	// 00156B5F mov esi, 0x04
	{ ctx.esi = (uint32_t)(0x4u); }
loc_00156B64:
	// 00156B64 mov [edx], ecx
	{ uint32_t ea = (uint32_t)(ctx.edx); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B66 add edx, 0x0C
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a + b); ctx.edx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156B69 dec esi
	{ uint32_t a = (uint32_t)(ctx.esi);  uint32_t r = (uint32_t)(a - 1); ctx.esi = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156B6A jnz 0x00156B64
	if (!zf) { X86_BARRIER(); goto loc_00156B64; }
	// 00156B6C mov [eax-0x43C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFBC4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B72 mov [eax+0x30], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x30u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B75 mov [eax-0x41C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFBE4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B7B mov [eax-0x418], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFBE8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B81 mov [eax-0x424], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFBDCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B87 mov [eax-0x420], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFBE0u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B8D mov [eax-0x414], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFBECu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B93 mov [eax+0x34], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x34u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156B96 mov dword ptr [eax+0x44], 0xFFFFFFFF
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x44u); X86_MEM32(ea) = (uint32_t)(0xFFFFFFFFu); }
	// 00156B9D add eax, 0x494
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x494u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156BA2 dec edi
	{ uint32_t a = (uint32_t)(ctx.edi);  uint32_t r = (uint32_t)(a - 1); ctx.edi = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156BA3 jnz 0x00156B50
	if (!zf) { X86_BARRIER(); goto loc_00156B50; }
	// 00156BA5 push 0x15B3E0
	{ uint32_t v = (uint32_t)(0x15B3E0u); X86_PUSH32(v); }
	// 00156BAA call 0x00028443
	X86_PUSH32(0x156BAFu); sub_00028443(ctx, base);
	// 00156BAF add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156BB2 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00156BB3 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00156BB4 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156B40, __imp__sub_00156B40)

X86_FUNC(__imp__sub_00156BC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156BC0 fld [0x001F9250]
	{ uint32_t ea = (uint32_t)(0x1F9250u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156BC6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156BC8 fstp [0x0029D188]
	{ uint32_t ea = (uint32_t)(0x29D188u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156BCE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156BC0, __imp__sub_00156BC0)

X86_FUNC(__imp__sub_00156BD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156BD0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156BD6 fdiv [0x001F9250]
	{ uint32_t ea = (uint32_t)(0x1F9250u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00156BDC fstp [0x0029D17C]
	{ uint32_t ea = (uint32_t)(0x29D17Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156BE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156BD0, __imp__sub_00156BD0)

X86_FUNC(__imp__sub_00156BF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156BF0 fld [0x001F9250]
	{ uint32_t ea = (uint32_t)(0x1F9250u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156BF6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00156BFC fstp [0x0029D180]
	{ uint32_t ea = (uint32_t)(0x29D180u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156C02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156BF0, __imp__sub_00156BF0)

X86_FUNC(__imp__sub_00156C10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156C10 fld [0x001F9250]
	{ uint32_t ea = (uint32_t)(0x1F9250u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156C16 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00156C1C fstp [0x0029D178]
	{ uint32_t ea = (uint32_t)(0x29D178u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156C22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156C10, __imp__sub_00156C10)

X86_FUNC(__imp__sub_00156C30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156C30 mov eax, [0x001F925C]
	{ uint32_t ea = (uint32_t)(0x1F925Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156C35 mov [0x0029D184], eax
	{ uint32_t ea = (uint32_t)(0x29D184u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00156C3A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156C30, __imp__sub_00156C30)

X86_FUNC(__imp__sub_00156C40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156C40 fld [0x001F9240]
	{ uint32_t ea = (uint32_t)(0x1F9240u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156C46 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156C48 fstp [0x0029D174]
	{ uint32_t ea = (uint32_t)(0x29D174u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156C4E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156C40, __imp__sub_00156C40)

X86_FUNC(__imp__sub_00156C50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156C50 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156C56 fdiv [0x001F9240]
	{ uint32_t ea = (uint32_t)(0x1F9240u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00156C5C fstp [0x0029D168]
	{ uint32_t ea = (uint32_t)(0x29D168u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156C62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156C50, __imp__sub_00156C50)

X86_FUNC(__imp__sub_00156C70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156C70 fld [0x001F9240]
	{ uint32_t ea = (uint32_t)(0x1F9240u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156C76 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00156C7C fstp [0x0029D16C]
	{ uint32_t ea = (uint32_t)(0x29D16Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156C82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156C70, __imp__sub_00156C70)

X86_FUNC(__imp__sub_00156C90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156C90 fld [0x001F9240]
	{ uint32_t ea = (uint32_t)(0x1F9240u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156C96 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00156C9C fstp [0x0029D164]
	{ uint32_t ea = (uint32_t)(0x29D164u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156CA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156C90, __imp__sub_00156C90)

X86_FUNC(__imp__sub_00156CB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156CB0 mov eax, [0x001F924C]
	{ uint32_t ea = (uint32_t)(0x1F924Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156CB5 mov [0x0029D170], eax
	{ uint32_t ea = (uint32_t)(0x29D170u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00156CBA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156CB0, __imp__sub_00156CB0)

X86_FUNC(__imp__sub_00156CC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156CC0 fld [0x001F9230]
	{ uint32_t ea = (uint32_t)(0x1F9230u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156CC6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156CC8 fstp [0x0029D160]
	{ uint32_t ea = (uint32_t)(0x29D160u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156CCE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156CC0, __imp__sub_00156CC0)

X86_FUNC(__imp__sub_00156CD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156CD0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156CD6 fdiv [0x001F9230]
	{ uint32_t ea = (uint32_t)(0x1F9230u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00156CDC fstp [0x0029CEE4]
	{ uint32_t ea = (uint32_t)(0x29CEE4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156CE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156CD0, __imp__sub_00156CD0)

X86_FUNC(__imp__sub_00156CF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156CF0 fld [0x001F9230]
	{ uint32_t ea = (uint32_t)(0x1F9230u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156CF6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00156CFC fstp [0x0029CEE8]
	{ uint32_t ea = (uint32_t)(0x29CEE8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156D02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156CF0, __imp__sub_00156CF0)

X86_FUNC(__imp__sub_00156D10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156D10 fld [0x001F9230]
	{ uint32_t ea = (uint32_t)(0x1F9230u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156D16 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00156D1C fstp [0x0029CEE0]
	{ uint32_t ea = (uint32_t)(0x29CEE0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156D22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156D10, __imp__sub_00156D10)

X86_FUNC(__imp__sub_00156D30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156D30 mov eax, [0x001F923C]
	{ uint32_t ea = (uint32_t)(0x1F923Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156D35 mov [0x0029D15C], eax
	{ uint32_t ea = (uint32_t)(0x29D15Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00156D3A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156D30, __imp__sub_00156D30)

X86_FUNC(__imp__sub_00156D40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156D40 mov eax, 0x29CEF8
	{ ctx.eax = (uint32_t)(0x29CEF8u); }
	// 00156D45 mov edx, 0x1F
	{ ctx.edx = (uint32_t)(0x1Fu); }
	// 00156D4A xor ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a ^ b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156D4C lea esp, [esp]
	ctx.esp = (uint32_t)((uint32_t)(ctx.esp));
loc_00156D50:
	// 00156D50 mov [eax-0x08], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156D53 mov [eax-0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156D56 mov [eax], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156D58 mov [eax+0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156D5B mov [eax+0x08], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00156D5E add eax, 0x14
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156D61 dec edx
	{ uint32_t a = (uint32_t)(ctx.edx);  uint32_t r = (uint32_t)(a - 1); ctx.edx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156D62 jnz 0x00156D50
	if (!zf) { X86_BARRIER(); goto loc_00156D50; }
	// 00156D64 push 0x15B440
	{ uint32_t v = (uint32_t)(0x15B440u); X86_PUSH32(v); }
	// 00156D69 call 0x00028443
	X86_PUSH32(0x156D6Eu); sub_00028443(ctx, base);
	// 00156D6E pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00156D6F ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156D40, __imp__sub_00156D40)

X86_FUNC(__imp__sub_00156D70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156D70 fld [0x001F921C]
	{ uint32_t ea = (uint32_t)(0x1F921Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156D76 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156D78 fstp [0x0029CEDC]
	{ uint32_t ea = (uint32_t)(0x29CEDCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156D7E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156D70, __imp__sub_00156D70)

X86_FUNC(__imp__sub_00156D80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156D80 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156D86 fdiv [0x001F921C]
	{ uint32_t ea = (uint32_t)(0x1F921Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00156D8C fstp [0x0029CED0]
	{ uint32_t ea = (uint32_t)(0x29CED0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156D92 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156D80, __imp__sub_00156D80)

X86_FUNC(__imp__sub_00156DA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156DA0 fld [0x001F921C]
	{ uint32_t ea = (uint32_t)(0x1F921Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156DA6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00156DAC fstp [0x0029CED4]
	{ uint32_t ea = (uint32_t)(0x29CED4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156DB2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156DA0, __imp__sub_00156DA0)

X86_FUNC(__imp__sub_00156DC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156DC0 fld [0x001F921C]
	{ uint32_t ea = (uint32_t)(0x1F921Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156DC6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00156DCC fstp [0x0029CECC]
	{ uint32_t ea = (uint32_t)(0x29CECCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156DD2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156DC0, __imp__sub_00156DC0)

X86_FUNC(__imp__sub_00156DE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156DE0 mov eax, [0x001F9228]
	{ uint32_t ea = (uint32_t)(0x1F9228u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156DE5 mov [0x0029CED8], eax
	{ uint32_t ea = (uint32_t)(0x29CED8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00156DEA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156DE0, __imp__sub_00156DE0)

X86_FUNC(__imp__sub_00156DF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156DF0 fld [0x001F8EC4]
	{ uint32_t ea = (uint32_t)(0x1F8EC4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156DF6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00156DF8 fstp [0x0029CE0C]
	{ uint32_t ea = (uint32_t)(0x29CE0Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156DFE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156DF0, __imp__sub_00156DF0)

X86_FUNC(__imp__sub_00156E00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156E00 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156E06 fdiv [0x001F8EC4]
	{ uint32_t ea = (uint32_t)(0x1F8EC4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00156E0C fstp [0x0029CDFC]
	{ uint32_t ea = (uint32_t)(0x29CDFCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156E12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156E00, __imp__sub_00156E00)

X86_FUNC(__imp__sub_00156E20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156E20 fld [0x001F8EC4]
	{ uint32_t ea = (uint32_t)(0x1F8EC4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156E26 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00156E2C fstp [0x0029CE04]
	{ uint32_t ea = (uint32_t)(0x29CE04u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156E32 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156E20, __imp__sub_00156E20)

X86_FUNC(__imp__sub_00156E40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156E40 fld [0x001F8EC4]
	{ uint32_t ea = (uint32_t)(0x1F8EC4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00156E46 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00156E4C fstp [0x0029CDF8]
	{ uint32_t ea = (uint32_t)(0x29CDF8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00156E52 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156E40, __imp__sub_00156E40)

X86_FUNC(__imp__sub_00156E60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156E60 mov eax, [0x001F8ED8]
	{ uint32_t ea = (uint32_t)(0x1F8ED8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156E65 mov [0x0029CE08], eax
	{ uint32_t ea = (uint32_t)(0x29CE08u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00156E6A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156E60, __imp__sub_00156E60)

X86_FUNC(__imp__sub_00156E70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156E70 mov eax, [0x001F8EC4]
	{ uint32_t ea = (uint32_t)(0x1F8EC4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00156E75 mov [0x0029CE00], eax
	{ uint32_t ea = (uint32_t)(0x29CE00u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00156E7A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156E70, __imp__sub_00156E70)

X86_FUNC(__imp__sub_00156E80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00156E80 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00156E81 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00156E82 xor ebx, ebx
	{ uint32_t a = (uint32_t)(ctx.ebx); uint32_t b = (uint32_t)(ctx.ebx); uint32_t r = (uint32_t)(a ^ b); ctx.ebx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00156E84 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00156E85 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00156E8A push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00156E8B push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00156E90 mov esi, 0x29CE10
	{ ctx.esi = (uint32_t)(0x29CE10u); }
	// 00156E95 call 0x000118E0
	X86_PUSH32(0x156E9Au); sub_000118E0(ctx, base);
	// 00156E9A mov al, 0xFF
	{ ctx.eax = (ctx.eax & 0xFFFFFF00u) | (uint8_t)(0xFFFFFFFFu); }
	// 00156E9C mov dl, 0x7C
	{ ctx.edx = (ctx.edx & 0xFFFFFF00u) | (uint8_t)(0x7Cu); }
	// 00156E9E mov cl, 0xEA
	{ ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | (uint8_t)(0xFFFFFFEAu); }
	// 00156EA0 mov [0x0029CE22], dl
	{ uint32_t ea = (uint32_t)(0x29CE22u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 00156EA6 mov [0x0029CE21], dl
	{ uint32_t ea = (uint32_t)(0x29CE21u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 00156EAC mov [0x0029CE20], dl
	{ uint32_t ea = (uint32_t)(0x29CE20u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 00156EB2 mov dl, 0x2D
	{ ctx.edx = (ctx.edx & 0xFFFFFF00u) | (uint8_t)(0x2Du); }
	// 00156EB4 mov [0x0029CE16], bl
	{ uint32_t ea = (uint32_t)(0x29CE16u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ebx)); }
	// 00156EBA mov [0x0029CE15], bl
	{ uint32_t ea = (uint32_t)(0x29CE15u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ebx)); }
	// 00156EC0 mov [0x0029CE14], bl
	{ uint32_t ea = (uint32_t)(0x29CE14u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ebx)); }
	// 00156EC6 mov [0x0029CE1A], cl
	{ uint32_t ea = (uint32_t)(0x29CE1Au); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 00156ECC mov [0x0029CE19], cl
	{ uint32_t ea = (uint32_t)(0x29CE19u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 00156ED2 mov [0x0029CE18], cl
	{ uint32_t ea = (uint32_t)(0x29CE18u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 00156ED8 mov cl, 0xD9
	{ ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | (uint8_t)(0xFFFFFFD9u); }
	// 00156EDA mov [0x0029CE26], dl
	{ uint32_t ea = (uint32_t)(0x29CE26u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 00156EE0 mov [0x0029CE25], dl
	{ uint32_t ea = (uint32_t)(0x29CE25u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 00156EE6 mov [0x0029CE24], dl
	{ uint32_t ea = (uint32_t)(0x29CE24u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 00156EEC mov bl, 0x8C
	{ ctx.ebx = (ctx.ebx & 0xFFFFFF00u) | (uint8_t)(0xFFFFFF8Cu); }
	// 00156EEE mov dl, 0xCD
	{ ctx.edx = (ctx.edx & 0xFFFFFF00u) | (uint8_t)(0xFFFFFFCDu); }
	// 00156EF0 mov [0x0029CE17], al
	{ uint32_t ea = (uint32_t)(0x29CE17u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00156EF5 mov [0x0029CE1B], al
	{ uint32_t ea = (uint32_t)(0x29CE1Bu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00156EFA mov [0x0029CE1F], al
	{ uint32_t ea = (uint32_t)(0x29CE1Fu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00156EFF mov [0x0029CE1E], cl
	{ uint32_t ea = (uint32_t)(0x29CE1Eu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 00156F05 mov [0x0029CE1D], cl
	{ uint32_t ea = (uint32_t)(0x29CE1Du); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 00156F0B mov [0x0029CE1C], cl
	{ uint32_t ea = (uint32_t)(0x29CE1Cu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 00156F11 mov [0x0029CE23], al
	{ uint32_t ea = (uint32_t)(0x29CE23u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00156F16 mov [0x0029CE27], al
	{ uint32_t ea = (uint32_t)(0x29CE27u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00156F1B mov [0x0029CE2B], al
	{ uint32_t ea = (uint32_t)(0x29CE2Bu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00156F20 mov byte ptr [0x0029CE2A], 0xC6
	{ uint32_t ea = (uint32_t)(0x29CE2Au); X86_MEM8(ea) = (uint8_t)(0xFFFFFFC6u); }
	// 00156F27 mov byte ptr [0x0029CE29], 0xC2
	{ uint32_t ea = (uint32_t)(0x29CE29u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFC2u); }
	// 00156F2E mov byte ptr [0x0029CE28], 0xB2
	{ uint32_t ea = (uint32_t)(0x29CE28u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFB2u); }
	// 00156F35 mov [0x0029CE2F], al
	{ uint32_t ea = (uint32_t)(0x29CE2Fu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00156F3A mov byte ptr [0x0029CE2E], 0x93
	{ uint32_t ea = (uint32_t)(0x29CE2Eu); X86_MEM8(ea) = (uint8_t)(0xFFFFFF93u); }
	// 00156F41 mov [0x0029CE2D], bl
	{ uint32_t ea = (uint32_t)(0x29CE2Du); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ebx)); }
	// 00156F47 mov byte ptr [0x0029CE2C], 0x70
	{ uint32_t ea = (uint32_t)(0x29CE2Cu); X86_MEM8(ea) = (uint8_t)(0x70u); }
	// 00156F4E mov [0x0029CE33], al
	{ uint32_t ea = (uint32_t)(0x29CE33u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00156F53 mov byte ptr [0x0029CE32], 0x5F
	{ uint32_t ea = (uint32_t)(0x29CE32u); X86_MEM8(ea) = (uint8_t)(0x5Fu); }
	// 00156F5A mov byte ptr [0x0029CE31], 0x4C
	{ uint32_t ea = (uint32_t)(0x29CE31u); X86_MEM8(ea) = (uint8_t)(0x4Cu); }
	// 00156F61 mov byte ptr [0x0029CE30], 0x28
	{ uint32_t ea = (uint32_t)(0x29CE30u); X86_MEM8(ea) = (uint8_t)(0x28u); }
	// 00156F68 mov [0x0029CE37], al
	{ uint32_t ea = (uint32_t)(0x29CE37u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00156F6D mov byte ptr [0x0029CE36], 0xE4
	{ uint32_t ea = (uint32_t)(0x29CE36u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFE4u); }
	// 00156F74 mov byte ptr [0x0029CE35], 0xDE
	{ uint32_t ea = (uint32_t)(0x29CE35u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFDEu); }
	// 00156F7B mov byte ptr [0x0029CE34], 0xB5
	{ uint32_t ea = (uint32_t)(0x29CE34u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFB5u); }
	// 00156F82 mov [0x0029CE3B], al
	{ uint32_t ea = (uint32_t)(0x29CE3Bu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00156F87 mov [0x0029CE3A], cl
	{ uint32_t ea = (uint32_t)(0x29CE3Au); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 00156F8D mov [0x0029CE39], dl
	{ uint32_t ea = (uint32_t)(0x29CE39u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 00156F93 mov byte ptr [0x0029CE38], 0x7B
	{ uint32_t ea = (uint32_t)(0x29CE38u); X86_MEM8(ea) = (uint8_t)(0x7Bu); }
	// 00156F9A mov [0x0029CE3F], al
	{ uint32_t ea = (uint32_t)(0x29CE3Fu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00156F9F mov byte ptr [0x0029CE3E], 0xBC
	{ uint32_t ea = (uint32_t)(0x29CE3Eu); X86_MEM8(ea) = (uint8_t)(0xFFFFFFBCu); }
	// 00156FA6 mov byte ptr [0x0029CE3D], 0xAB
	{ uint32_t ea = (uint32_t)(0x29CE3Du); X86_MEM8(ea) = (uint8_t)(0xFFFFFFABu); }
	// 00156FAD mov byte ptr [0x0029CE3C], 0x67
	{ uint32_t ea = (uint32_t)(0x29CE3Cu); X86_MEM8(ea) = (uint8_t)(0x67u); }
	// 00156FB4 mov [0x0029CE43], al
	{ uint32_t ea = (uint32_t)(0x29CE43u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00156FB9 mov byte ptr [0x0029CE42], 0xC4
	{ uint32_t ea = (uint32_t)(0x29CE42u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFC4u); }
	// 00156FC0 mov byte ptr [0x0029CE41], 0xA5
	{ uint32_t ea = (uint32_t)(0x29CE41u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFA5u); }
	// 00156FC7 mov byte ptr [0x0029CE40], 0x46
	{ uint32_t ea = (uint32_t)(0x29CE40u); X86_MEM8(ea) = (uint8_t)(0x46u); }
	// 00156FCE mov [0x0029CE47], al
	{ uint32_t ea = (uint32_t)(0x29CE47u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00156FD3 mov byte ptr [0x0029CE46], 0xB0
	{ uint32_t ea = (uint32_t)(0x29CE46u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFB0u); }
	// 00156FDA mov byte ptr [0x0029CE45], 0x82
	{ uint32_t ea = (uint32_t)(0x29CE45u); X86_MEM8(ea) = (uint8_t)(0xFFFFFF82u); }
	// 00156FE1 mov byte ptr [0x0029CE44], 0x38
	{ uint32_t ea = (uint32_t)(0x29CE44u); X86_MEM8(ea) = (uint8_t)(0x38u); }
	// 00156FE8 mov [0x0029CE4B], al
	{ uint32_t ea = (uint32_t)(0x29CE4Bu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00156FED mov byte ptr [0x0029CE4A], 0xD8
	{ uint32_t ea = (uint32_t)(0x29CE4Au); X86_MEM8(ea) = (uint8_t)(0xFFFFFFD8u); }
	// 00156FF4 mov [0x0029CE49], bl
	{ uint32_t ea = (uint32_t)(0x29CE49u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ebx)); }
	// 00156FFA mov byte ptr [0x0029CE48], 0x49
	{ uint32_t ea = (uint32_t)(0x29CE48u); X86_MEM8(ea) = (uint8_t)(0x49u); }
	// 00157001 mov [0x0029CE4F], al
	{ uint32_t ea = (uint32_t)(0x29CE4Fu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00157006 mov byte ptr [0x0029CE4E], 0xFC
	{ uint32_t ea = (uint32_t)(0x29CE4Eu); X86_MEM8(ea) = (uint8_t)(0xFFFFFFFCu); }
	// 0015700D mov byte ptr [0x0029CE4D], 0x9B
	{ uint32_t ea = (uint32_t)(0x29CE4Du); X86_MEM8(ea) = (uint8_t)(0xFFFFFF9Bu); }
	// 00157014 mov byte ptr [0x0029CE4C], 0x10
	{ uint32_t ea = (uint32_t)(0x29CE4Cu); X86_MEM8(ea) = (uint8_t)(0x10u); }
	// 0015701B mov [0x0029CE53], al
	{ uint32_t ea = (uint32_t)(0x29CE53u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00157020 mov [0x0029CE52], dl
	{ uint32_t ea = (uint32_t)(0x29CE52u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 00157026 mov byte ptr [0x0029CE51], 0xE8
	{ uint32_t ea = (uint32_t)(0x29CE51u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFE8u); }
	// 0015702D mov byte ptr [0x0029CE50], 0x61
	{ uint32_t ea = (uint32_t)(0x29CE50u); X86_MEM8(ea) = (uint8_t)(0x61u); }
	// 00157034 mov [0x0029CE57], al
	{ uint32_t ea = (uint32_t)(0x29CE57u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00157039 mov bl, 0x0C
	{ ctx.ebx = (ctx.ebx & 0xFFFFFF00u) | (uint8_t)(0xCu); }
	// 0015703B mov dl, 0xFD
	{ ctx.edx = (ctx.edx & 0xFFFFFF00u) | (uint8_t)(0xFFFFFFFDu); }
	// 0015703D mov [0x0029CE56], dl
	{ uint32_t ea = (uint32_t)(0x29CE56u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 00157043 mov [0x0029CE6A], dl
	{ uint32_t ea = (uint32_t)(0x29CE6Au); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 00157049 mov dl, 0x53
	{ ctx.edx = (ctx.edx & 0xFFFFFF00u) | (uint8_t)(0x53u); }
	// 0015704B mov [0x0029CE7E], bl
	{ uint32_t ea = (uint32_t)(0x29CE7Eu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ebx)); }
	// 00157051 mov [0x0029CE7C], bl
	{ uint32_t ea = (uint32_t)(0x29CE7Cu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ebx)); }
	// 00157057 mov [0x0029CE8A], bl
	{ uint32_t ea = (uint32_t)(0x29CE8Au); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ebx)); }
	// 0015705D mov bl, 0xBB
	{ ctx.ebx = (ctx.ebx & 0xFFFFFF00u) | (uint8_t)(0xFFFFFFBBu); }
	// 0015705F mov [0x0029CE7D], dl
	{ uint32_t ea = (uint32_t)(0x29CE7Du); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 00157065 mov [0x0029CE80], dl
	{ uint32_t ea = (uint32_t)(0x29CE80u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 0015706B mov [0x0029CE95], bl
	{ uint32_t ea = (uint32_t)(0x29CE95u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ebx)); }
	// 00157071 mov [0x0029CE9A], dl
	{ uint32_t ea = (uint32_t)(0x29CE9Au); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 00157077 mov [0x0029CE99], bl
	{ uint32_t ea = (uint32_t)(0x29CE99u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ebx)); }
	// 0015707D mov bl, 0x90
	{ ctx.ebx = (ctx.ebx & 0xFFFFFF00u) | (uint8_t)(0xFFFFFF90u); }
	// 0015707F mov dl, 0xC0
	{ ctx.edx = (ctx.edx & 0xFFFFFF00u) | (uint8_t)(0xFFFFFFC0u); }
	// 00157081 mov byte ptr [0x0029CE55], 0xF6
	{ uint32_t ea = (uint32_t)(0x29CE55u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFF6u); }
	// 00157088 mov byte ptr [0x0029CE54], 0x20
	{ uint32_t ea = (uint32_t)(0x29CE54u); X86_MEM8(ea) = (uint8_t)(0x20u); }
	// 0015708F mov [0x0029CE5B], al
	{ uint32_t ea = (uint32_t)(0x29CE5Bu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00157094 mov byte ptr [0x0029CE5A], 0x89
	{ uint32_t ea = (uint32_t)(0x29CE5Au); X86_MEM8(ea) = (uint8_t)(0xFFFFFF89u); }
	// 0015709B mov byte ptr [0x0029CE59], 0x64
	{ uint32_t ea = (uint32_t)(0x29CE59u); X86_MEM8(ea) = (uint8_t)(0x64u); }
	// 001570A2 mov byte ptr [0x0029CE58], 0x56
	{ uint32_t ea = (uint32_t)(0x29CE58u); X86_MEM8(ea) = (uint8_t)(0x56u); }
	// 001570A9 mov [0x0029CE5F], al
	{ uint32_t ea = (uint32_t)(0x29CE5Fu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 001570AE mov byte ptr [0x0029CE5E], 0x6A
	{ uint32_t ea = (uint32_t)(0x29CE5Eu); X86_MEM8(ea) = (uint8_t)(0x6Au); }
	// 001570B5 mov byte ptr [0x0029CE5D], 0x36
	{ uint32_t ea = (uint32_t)(0x29CE5Du); X86_MEM8(ea) = (uint8_t)(0x36u); }
	// 001570BC mov byte ptr [0x0029CE5C], 0x22
	{ uint32_t ea = (uint32_t)(0x29CE5Cu); X86_MEM8(ea) = (uint8_t)(0x22u); }
	// 001570C3 mov [0x0029CE63], al
	{ uint32_t ea = (uint32_t)(0x29CE63u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 001570C8 mov byte ptr [0x0029CE62], 0xBD
	{ uint32_t ea = (uint32_t)(0x29CE62u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFBDu); }
	// 001570CF mov byte ptr [0x0029CE61], 0x3D
	{ uint32_t ea = (uint32_t)(0x29CE61u); X86_MEM8(ea) = (uint8_t)(0x3Du); }
	// 001570D6 mov byte ptr [0x0029CE60], 0x0A
	{ uint32_t ea = (uint32_t)(0x29CE60u); X86_MEM8(ea) = (uint8_t)(0xAu); }
	// 001570DD mov [0x0029CE67], al
	{ uint32_t ea = (uint32_t)(0x29CE67u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 001570E2 mov byte ptr [0x0029CE66], 0xF1
	{ uint32_t ea = (uint32_t)(0x29CE66u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFF1u); }
	// 001570E9 mov byte ptr [0x0029CE65], 0x07
	{ uint32_t ea = (uint32_t)(0x29CE65u); X86_MEM8(ea) = (uint8_t)(0x7u); }
	// 001570F0 mov byte ptr [0x0029CE64], 0x07
	{ uint32_t ea = (uint32_t)(0x29CE64u); X86_MEM8(ea) = (uint8_t)(0x7u); }
	// 001570F7 mov [0x0029CE6B], al
	{ uint32_t ea = (uint32_t)(0x29CE6Bu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 001570FC mov byte ptr [0x0029CE69], 0xC1
	{ uint32_t ea = (uint32_t)(0x29CE69u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFC1u); }
	// 00157103 mov byte ptr [0x0029CE68], 0x85
	{ uint32_t ea = (uint32_t)(0x29CE68u); X86_MEM8(ea) = (uint8_t)(0xFFFFFF85u); }
	// 0015710A mov [0x0029CE6F], al
	{ uint32_t ea = (uint32_t)(0x29CE6Fu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 0015710F mov byte ptr [0x0029CE6E], 0xBF
	{ uint32_t ea = (uint32_t)(0x29CE6Eu); X86_MEM8(ea) = (uint8_t)(0xFFFFFFBFu); }
	// 00157116 mov byte ptr [0x0029CE6D], 0xCF
	{ uint32_t ea = (uint32_t)(0x29CE6Du); X86_MEM8(ea) = (uint8_t)(0xFFFFFFCFu); }
	// 0015711D mov byte ptr [0x0029CE6C], 0xAD
	{ uint32_t ea = (uint32_t)(0x29CE6Cu); X86_MEM8(ea) = (uint8_t)(0xFFFFFFADu); }
	// 00157124 mov [0x0029CE73], al
	{ uint32_t ea = (uint32_t)(0x29CE73u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00157129 mov byte ptr [0x0029CE72], 0xA8
	{ uint32_t ea = (uint32_t)(0x29CE72u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFA8u); }
	// 00157130 mov byte ptr [0x0029CE71], 0xCE
	{ uint32_t ea = (uint32_t)(0x29CE71u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFCEu); }
	// 00157137 mov byte ptr [0x0029CE70], 0x96
	{ uint32_t ea = (uint32_t)(0x29CE70u); X86_MEM8(ea) = (uint8_t)(0xFFFFFF96u); }
	// 0015713E mov [0x0029CE77], al
	{ uint32_t ea = (uint32_t)(0x29CE77u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00157143 mov byte ptr [0x0029CE76], 0x65
	{ uint32_t ea = (uint32_t)(0x29CE76u); X86_MEM8(ea) = (uint8_t)(0x65u); }
	// 0015714A mov byte ptr [0x0029CE75], 0xAA
	{ uint32_t ea = (uint32_t)(0x29CE75u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFAAu); }
	// 00157151 mov byte ptr [0x0029CE74], 0x43
	{ uint32_t ea = (uint32_t)(0x29CE74u); X86_MEM8(ea) = (uint8_t)(0x43u); }
	// 00157158 mov [0x0029CE7B], al
	{ uint32_t ea = (uint32_t)(0x29CE7Bu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 0015715D mov byte ptr [0x0029CE7A], 0x09
	{ uint32_t ea = (uint32_t)(0x29CE7Au); X86_MEM8(ea) = (uint8_t)(0x9u); }
	// 00157164 mov byte ptr [0x0029CE79], 0x68
	{ uint32_t ea = (uint32_t)(0x29CE79u); X86_MEM8(ea) = (uint8_t)(0x68u); }
	// 0015716B mov byte ptr [0x0029CE78], 0x09
	{ uint32_t ea = (uint32_t)(0x29CE78u); X86_MEM8(ea) = (uint8_t)(0x9u); }
	// 00157172 mov [0x0029CE7F], al
	{ uint32_t ea = (uint32_t)(0x29CE7Fu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00157177 mov [0x0029CE83], al
	{ uint32_t ea = (uint32_t)(0x29CE83u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 0015717C mov byte ptr [0x0029CE82], 0x09
	{ uint32_t ea = (uint32_t)(0x29CE82u); X86_MEM8(ea) = (uint8_t)(0x9u); }
	// 00157183 mov byte ptr [0x0029CE81], 0x68
	{ uint32_t ea = (uint32_t)(0x29CE81u); X86_MEM8(ea) = (uint8_t)(0x68u); }
	// 0015718A mov [0x0029CE87], al
	{ uint32_t ea = (uint32_t)(0x29CE87u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 0015718F mov byte ptr [0x0029CE86], 0x28
	{ uint32_t ea = (uint32_t)(0x29CE86u); X86_MEM8(ea) = (uint8_t)(0x28u); }
	// 00157196 mov byte ptr [0x0029CE85], 0x92
	{ uint32_t ea = (uint32_t)(0x29CE85u); X86_MEM8(ea) = (uint8_t)(0xFFFFFF92u); }
	// 0015719D mov byte ptr [0x0029CE84], 0x7B
	{ uint32_t ea = (uint32_t)(0x29CE84u); X86_MEM8(ea) = (uint8_t)(0x7Bu); }
	// 001571A4 mov [0x0029CE8B], al
	{ uint32_t ea = (uint32_t)(0x29CE8Bu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 001571A9 mov byte ptr [0x0029CE89], 0x5D
	{ uint32_t ea = (uint32_t)(0x29CE89u); X86_MEM8(ea) = (uint8_t)(0x5Du); }
	// 001571B0 mov byte ptr [0x0029CE88], 0x9C
	{ uint32_t ea = (uint32_t)(0x29CE88u); X86_MEM8(ea) = (uint8_t)(0xFFFFFF9Cu); }
	// 001571B7 mov [0x0029CE8F], al
	{ uint32_t ea = (uint32_t)(0x29CE8Fu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 001571BC mov byte ptr [0x0029CE8E], 0x07
	{ uint32_t ea = (uint32_t)(0x29CE8Eu); X86_MEM8(ea) = (uint8_t)(0x7u); }
	// 001571C3 mov byte ptr [0x0029CE8D], 0x65
	{ uint32_t ea = (uint32_t)(0x29CE8Du); X86_MEM8(ea) = (uint8_t)(0x65u); }
	// 001571CA mov byte ptr [0x0029CE8C], 0x79
	{ uint32_t ea = (uint32_t)(0x29CE8Cu); X86_MEM8(ea) = (uint8_t)(0x79u); }
	// 001571D1 mov [0x0029CE93], al
	{ uint32_t ea = (uint32_t)(0x29CE93u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 001571D6 mov byte ptr [0x0029CE92], 0x74
	{ uint32_t ea = (uint32_t)(0x29CE92u); X86_MEM8(ea) = (uint8_t)(0x74u); }
	// 001571DD mov byte ptr [0x0029CE91], 0x85
	{ uint32_t ea = (uint32_t)(0x29CE91u); X86_MEM8(ea) = (uint8_t)(0xFFFFFF85u); }
	// 001571E4 mov byte ptr [0x0029CE90], 0x91
	{ uint32_t ea = (uint32_t)(0x29CE90u); X86_MEM8(ea) = (uint8_t)(0xFFFFFF91u); }
	// 001571EB mov [0x0029CE97], al
	{ uint32_t ea = (uint32_t)(0x29CE97u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 001571F0 mov byte ptr [0x0029CE96], 0xA7
	{ uint32_t ea = (uint32_t)(0x29CE96u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFA7u); }
	// 001571F7 mov byte ptr [0x0029CE94], 0xCA
	{ uint32_t ea = (uint32_t)(0x29CE94u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFCAu); }
	// 001571FE mov [0x0029CE9B], al
	{ uint32_t ea = (uint32_t)(0x29CE9Bu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00157203 mov byte ptr [0x0029CE98], 0xBA
	{ uint32_t ea = (uint32_t)(0x29CE98u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFBAu); }
	// 0015720A mov [0x0029CE9F], al
	{ uint32_t ea = (uint32_t)(0x29CE9Fu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 0015720F mov [0x0029CE9E], bl
	{ uint32_t ea = (uint32_t)(0x29CE9Eu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ebx)); }
	// 00157215 mov byte ptr [0x0029CE9D], 0xCC
	{ uint32_t ea = (uint32_t)(0x29CE9Du); X86_MEM8(ea) = (uint8_t)(0xFFFFFFCCu); }
	// 0015721C mov [0x0029CE9C], dl
	{ uint32_t ea = (uint32_t)(0x29CE9Cu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 00157222 mov [0x0029CEAE], cl
	{ uint32_t ea = (uint32_t)(0x29CEAEu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 00157228 mov [0x0029CEAC], cl
	{ uint32_t ea = (uint32_t)(0x29CEACu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 0015722E mov [0x0029CEB0], dl
	{ uint32_t ea = (uint32_t)(0x29CEB0u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 00157234 mov dl, 0x12
	{ ctx.edx = (ctx.edx & 0xFFFFFF00u) | (uint8_t)(0x12u); }
	// 00157236 mov cl, 0x18
	{ ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | (uint8_t)(0x18u); }
	// 00157238 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00157239 mov [0x0029CEB2], bl
	{ uint32_t ea = (uint32_t)(0x29CEB2u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ebx)); }
	// 0015723F mov [0x0029CEA3], al
	{ uint32_t ea = (uint32_t)(0x29CEA3u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00157244 mov byte ptr [0x0029CEA2], 0x16
	{ uint32_t ea = (uint32_t)(0x29CEA2u); X86_MEM8(ea) = (uint8_t)(0x16u); }
	// 0015724B mov byte ptr [0x0029CEA1], 0x8E
	{ uint32_t ea = (uint32_t)(0x29CEA1u); X86_MEM8(ea) = (uint8_t)(0xFFFFFF8Eu); }
	// 00157252 mov byte ptr [0x0029CEA0], 0x8D
	{ uint32_t ea = (uint32_t)(0x29CEA0u); X86_MEM8(ea) = (uint8_t)(0xFFFFFF8Du); }
	// 00157259 mov [0x0029CEA7], al
	{ uint32_t ea = (uint32_t)(0x29CEA7u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 0015725E mov byte ptr [0x0029CEA6], 0x1D
	{ uint32_t ea = (uint32_t)(0x29CEA6u); X86_MEM8(ea) = (uint8_t)(0x1Du); }
	// 00157265 mov byte ptr [0x0029CEA5], 0x35
	{ uint32_t ea = (uint32_t)(0x29CEA5u); X86_MEM8(ea) = (uint8_t)(0x35u); }
	// 0015726C mov byte ptr [0x0029CEA4], 0xE4
	{ uint32_t ea = (uint32_t)(0x29CEA4u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFE4u); }
	// 00157273 mov [0x0029CEAB], al
	{ uint32_t ea = (uint32_t)(0x29CEABu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00157278 mov byte ptr [0x0029CEAA], 0x44
	{ uint32_t ea = (uint32_t)(0x29CEAAu); X86_MEM8(ea) = (uint8_t)(0x44u); }
	// 0015727F mov byte ptr [0x0029CEA9], 0x99
	{ uint32_t ea = (uint32_t)(0x29CEA9u); X86_MEM8(ea) = (uint8_t)(0xFFFFFF99u); }
	// 00157286 mov byte ptr [0x0029CEA8], 0xDB
	{ uint32_t ea = (uint32_t)(0x29CEA8u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFDBu); }
	// 0015728D mov [0x0029CEAF], al
	{ uint32_t ea = (uint32_t)(0x29CEAFu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00157292 mov byte ptr [0x0029CEAD], 0xC5
	{ uint32_t ea = (uint32_t)(0x29CEADu); X86_MEM8(ea) = (uint8_t)(0xFFFFFFC5u); }
	// 00157299 mov [0x0029CEB3], al
	{ uint32_t ea = (uint32_t)(0x29CEB3u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 0015729E mov byte ptr [0x0029CEB1], 0x0D
	{ uint32_t ea = (uint32_t)(0x29CEB1u); X86_MEM8(ea) = (uint8_t)(0xDu); }
	// 001572A5 mov [0x0029CEB7], al
	{ uint32_t ea = (uint32_t)(0x29CEB7u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 001572AA mov byte ptr [0x0029CEB6], 0x56
	{ uint32_t ea = (uint32_t)(0x29CEB6u); X86_MEM8(ea) = (uint8_t)(0x56u); }
	// 001572B1 mov [0x0029CEB5], dl
	{ uint32_t ea = (uint32_t)(0x29CEB5u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 001572B7 mov byte ptr [0x0029CEB4], 0x8B
	{ uint32_t ea = (uint32_t)(0x29CEB4u); X86_MEM8(ea) = (uint8_t)(0xFFFFFF8Bu); }
	// 001572BE mov [0x0029CEBB], al
	{ uint32_t ea = (uint32_t)(0x29CEBBu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 001572C3 mov byte ptr [0x0029CEBA], 0x13
	{ uint32_t ea = (uint32_t)(0x29CEBAu); X86_MEM8(ea) = (uint8_t)(0x13u); }
	// 001572CA mov byte ptr [0x0029CEB9], 0x3B
	{ uint32_t ea = (uint32_t)(0x29CEB9u); X86_MEM8(ea) = (uint8_t)(0x3Bu); }
	// 001572D1 mov byte ptr [0x0029CEB8], 0x59
	{ uint32_t ea = (uint32_t)(0x29CEB8u); X86_MEM8(ea) = (uint8_t)(0x59u); }
	// 001572D8 mov [0x0029CEBF], al
	{ uint32_t ea = (uint32_t)(0x29CEBFu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 001572DD mov byte ptr [0x0029CEBE], 0x4A
	{ uint32_t ea = (uint32_t)(0x29CEBEu); X86_MEM8(ea) = (uint8_t)(0x4Au); }
	// 001572E4 mov byte ptr [0x0029CEBD], 0x50
	{ uint32_t ea = (uint32_t)(0x29CEBDu); X86_MEM8(ea) = (uint8_t)(0x50u); }
	// 001572EB mov byte ptr [0x0029CEBC], 0x5E
	{ uint32_t ea = (uint32_t)(0x29CEBCu); X86_MEM8(ea) = (uint8_t)(0x5Eu); }
	// 001572F2 mov [0x0029CEC3], al
	{ uint32_t ea = (uint32_t)(0x29CEC3u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 001572F7 mov [0x0029CEC2], cl
	{ uint32_t ea = (uint32_t)(0x29CEC2u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 001572FD mov byte ptr [0x0029CEC1], 0x7B
	{ uint32_t ea = (uint32_t)(0x29CEC1u); X86_MEM8(ea) = (uint8_t)(0x7Bu); }
	// 00157304 mov [0x0029CEC0], cl
	{ uint32_t ea = (uint32_t)(0x29CEC0u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 0015730A mov [0x0029CEC7], al
	{ uint32_t ea = (uint32_t)(0x29CEC7u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 0015730F mov byte ptr [0x0029CEC6], 0x05
	{ uint32_t ea = (uint32_t)(0x29CEC6u); X86_MEM8(ea) = (uint8_t)(0x5u); }
	// 00157316 mov [0x0029CEC5], dl
	{ uint32_t ea = (uint32_t)(0x29CEC5u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.edx)); }
	// 0015731C mov byte ptr [0x0029CEC4], 0x54
	{ uint32_t ea = (uint32_t)(0x29CEC4u); X86_MEM8(ea) = (uint8_t)(0x54u); }
	// 00157323 mov [0x0029CECB], al
	{ uint32_t ea = (uint32_t)(0x29CECBu); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
	// 00157328 mov byte ptr [0x0029CECA], 0xE8
	{ uint32_t ea = (uint32_t)(0x29CECAu); X86_MEM8(ea) = (uint8_t)(0xFFFFFFE8u); }
	// 0015732F mov byte ptr [0x0029CEC9], 0xE1
	{ uint32_t ea = (uint32_t)(0x29CEC9u); X86_MEM8(ea) = (uint8_t)(0xFFFFFFE1u); }
	// 00157336 mov byte ptr [0x0029CEC8], 0x10
	{ uint32_t ea = (uint32_t)(0x29CEC8u); X86_MEM8(ea) = (uint8_t)(0x10u); }
	// 0015733D pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 0015733E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00156E80, __imp__sub_00156E80)

X86_FUNC(__imp__sub_00157340) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157340 fld [0x001F8EB4]
	{ uint32_t ea = (uint32_t)(0x1F8EB4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157346 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157348 fstp [0x0029CD90]
	{ uint32_t ea = (uint32_t)(0x29CD90u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015734E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157340, __imp__sub_00157340)

X86_FUNC(__imp__sub_00157350) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157350 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157356 fdiv [0x001F8EB4]
	{ uint32_t ea = (uint32_t)(0x1F8EB4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015735C fstp [0x0029CD84]
	{ uint32_t ea = (uint32_t)(0x29CD84u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157362 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157350, __imp__sub_00157350)

X86_FUNC(__imp__sub_00157370) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157370 fld [0x001F8EB4]
	{ uint32_t ea = (uint32_t)(0x1F8EB4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157376 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015737C fstp [0x0029CD88]
	{ uint32_t ea = (uint32_t)(0x29CD88u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157382 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157370, __imp__sub_00157370)

X86_FUNC(__imp__sub_00157390) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157390 fld [0x001F8EB4]
	{ uint32_t ea = (uint32_t)(0x1F8EB4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157396 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015739C fstp [0x0029CD80]
	{ uint32_t ea = (uint32_t)(0x29CD80u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001573A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157390, __imp__sub_00157390)

X86_FUNC(__imp__sub_001573B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001573B0 mov eax, [0x001F8EC0]
	{ uint32_t ea = (uint32_t)(0x1F8EC0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001573B5 mov [0x0029CD8C], eax
	{ uint32_t ea = (uint32_t)(0x29CD8Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001573BA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001573B0, __imp__sub_001573B0)

X86_FUNC(__imp__sub_001573C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001573C0 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001573C1 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001573C3 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001573C5 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 001573CA push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 001573CF mov esi, 0x29CD98
	{ ctx.esi = (uint32_t)(0x29CD98u); }
	// 001573D4 call 0x000118E0
	X86_PUSH32(0x1573D9u); sub_000118E0(ctx, base);
	// 001573D9 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001573DB push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001573DD push 0x3F4CCCCD
	{ uint32_t v = (uint32_t)(0x3F4CCCCDu); X86_PUSH32(v); }
	// 001573E2 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 001573E7 mov esi, 0x29CD9C
	{ ctx.esi = (uint32_t)(0x29CD9Cu); }
	// 001573EC call 0x000118E0
	X86_PUSH32(0x1573F1u); sub_000118E0(ctx, base);
	// 001573F1 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001573F3 push 0x3DCCCCCD
	{ uint32_t v = (uint32_t)(0x3DCCCCCDu); X86_PUSH32(v); }
	// 001573F8 push 0x3E4CCCCD
	{ uint32_t v = (uint32_t)(0x3E4CCCCDu); X86_PUSH32(v); }
	// 001573FD push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00157402 mov esi, 0x29CDA0
	{ ctx.esi = (uint32_t)(0x29CDA0u); }
	// 00157407 call 0x000118E0
	X86_PUSH32(0x15740Cu); sub_000118E0(ctx, base);
	// 0015740C push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 0015740E push 0x3D75C28F
	{ uint32_t v = (uint32_t)(0x3D75C28Fu); X86_PUSH32(v); }
	// 00157413 push 0x3DCCCCCD
	{ uint32_t v = (uint32_t)(0x3DCCCCCDu); X86_PUSH32(v); }
	// 00157418 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 0015741D mov esi, 0x29CDA4
	{ ctx.esi = (uint32_t)(0x29CDA4u); }
	// 00157422 call 0x000118E0
	X86_PUSH32(0x157427u); sub_000118E0(ctx, base);
	// 00157427 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157429 push 0x3E4CCCCD
	{ uint32_t v = (uint32_t)(0x3E4CCCCDu); X86_PUSH32(v); }
	// 0015742E push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157430 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00157435 mov esi, 0x29CDA8
	{ ctx.esi = (uint32_t)(0x29CDA8u); }
	// 0015743A call 0x000118E0
	X86_PUSH32(0x15743Fu); sub_000118E0(ctx, base);
	// 0015743F push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157441 push 0x3DCCCCCD
	{ uint32_t v = (uint32_t)(0x3DCCCCCDu); X86_PUSH32(v); }
	// 00157446 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157448 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 0015744D mov esi, 0x29CDAC
	{ ctx.esi = (uint32_t)(0x29CDACu); }
	// 00157452 call 0x000118E0
	X86_PUSH32(0x157457u); sub_000118E0(ctx, base);
	// 00157457 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157459 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 0015745B push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00157460 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00157465 mov esi, 0x29CDB0
	{ ctx.esi = (uint32_t)(0x29CDB0u); }
	// 0015746A call 0x000118E0
	X86_PUSH32(0x15746Fu); sub_000118E0(ctx, base);
	// 0015746F push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157471 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157473 push 0x3F4CCCCD
	{ uint32_t v = (uint32_t)(0x3F4CCCCDu); X86_PUSH32(v); }
	// 00157478 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 0015747D mov esi, 0x29CDB4
	{ ctx.esi = (uint32_t)(0x29CDB4u); }
	// 00157482 call 0x000118E0
	X86_PUSH32(0x157487u); sub_000118E0(ctx, base);
	// 00157487 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157489 push 0x3F2147AE
	{ uint32_t v = (uint32_t)(0x3F2147AEu); X86_PUSH32(v); }
	// 0015748E push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00157493 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00157498 mov esi, 0x29CDB8
	{ ctx.esi = (uint32_t)(0x29CDB8u); }
	// 0015749D call 0x000118E0
	X86_PUSH32(0x1574A2u); sub_000118E0(ctx, base);
	// 001574A2 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001574A4 push 0x3F000000
	{ uint32_t v = (uint32_t)(0x3F000000u); X86_PUSH32(v); }
	// 001574A9 push 0x3F4CCCCD
	{ uint32_t v = (uint32_t)(0x3F4CCCCDu); X86_PUSH32(v); }
	// 001574AE push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 001574B3 mov esi, 0x29CDBC
	{ ctx.esi = (uint32_t)(0x29CDBCu); }
	// 001574B8 call 0x000118E0
	X86_PUSH32(0x1574BDu); sub_000118E0(ctx, base);
	// 001574BD push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001574BF push 0x3E4CCCCD
	{ uint32_t v = (uint32_t)(0x3E4CCCCDu); X86_PUSH32(v); }
	// 001574C4 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001574C6 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 001574CB mov esi, 0x29CDC0
	{ ctx.esi = (uint32_t)(0x29CDC0u); }
	// 001574D0 call 0x000118E0
	X86_PUSH32(0x1574D5u); sub_000118E0(ctx, base);
	// 001574D5 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001574D7 push 0x3DCCCCCD
	{ uint32_t v = (uint32_t)(0x3DCCCCCDu); X86_PUSH32(v); }
	// 001574DC push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001574DE push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 001574E3 mov esi, 0x29CDC4
	{ ctx.esi = (uint32_t)(0x29CDC4u); }
	// 001574E8 call 0x000118E0
	X86_PUSH32(0x1574EDu); sub_000118E0(ctx, base);
	// 001574ED push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001574EF push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001574F1 push 0x3E4CCCCD
	{ uint32_t v = (uint32_t)(0x3E4CCCCDu); X86_PUSH32(v); }
	// 001574F6 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 001574FB mov esi, 0x29CDC8
	{ ctx.esi = (uint32_t)(0x29CDC8u); }
	// 00157500 call 0x000118E0
	X86_PUSH32(0x157505u); sub_000118E0(ctx, base);
	// 00157505 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157507 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157509 push 0x3DCCCCCD
	{ uint32_t v = (uint32_t)(0x3DCCCCCDu); X86_PUSH32(v); }
	// 0015750E push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00157513 mov esi, 0x29CDCC
	{ ctx.esi = (uint32_t)(0x29CDCCu); }
	// 00157518 call 0x000118E0
	X86_PUSH32(0x15751Du); sub_000118E0(ctx, base);
	// 0015751D push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 0015751F push 0x3DCCCCCD
	{ uint32_t v = (uint32_t)(0x3DCCCCCDu); X86_PUSH32(v); }
	// 00157524 push 0x3E4CCCCD
	{ uint32_t v = (uint32_t)(0x3E4CCCCDu); X86_PUSH32(v); }
	// 00157529 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 0015752E mov esi, 0x29CDD0
	{ ctx.esi = (uint32_t)(0x29CDD0u); }
	// 00157533 call 0x000118E0
	X86_PUSH32(0x157538u); sub_000118E0(ctx, base);
	// 00157538 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 0015753A push 0x3D75C28F
	{ uint32_t v = (uint32_t)(0x3D75C28Fu); X86_PUSH32(v); }
	// 0015753F push 0x3DCCCCCD
	{ uint32_t v = (uint32_t)(0x3DCCCCCDu); X86_PUSH32(v); }
	// 00157544 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00157549 mov esi, 0x29CDD4
	{ ctx.esi = (uint32_t)(0x29CDD4u); }
	// 0015754E call 0x000118E0
	X86_PUSH32(0x157553u); sub_000118E0(ctx, base);
	// 00157553 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157555 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 0015755A push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 0015755C push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00157561 mov esi, 0x29CDD8
	{ ctx.esi = (uint32_t)(0x29CDD8u); }
	// 00157566 call 0x000118E0
	X86_PUSH32(0x15756Bu); sub_000118E0(ctx, base);
	// 0015756B push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 0015756D push 0x3F4CCCCD
	{ uint32_t v = (uint32_t)(0x3F4CCCCDu); X86_PUSH32(v); }
	// 00157572 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157574 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00157579 mov esi, 0x29CDDC
	{ ctx.esi = (uint32_t)(0x29CDDCu); }
	// 0015757E call 0x000118E0
	X86_PUSH32(0x157583u); sub_000118E0(ctx, base);
	// 00157583 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157585 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157587 push 0x3E4CCCCD
	{ uint32_t v = (uint32_t)(0x3E4CCCCDu); X86_PUSH32(v); }
	// 0015758C push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00157591 mov esi, 0x29CDE0
	{ ctx.esi = (uint32_t)(0x29CDE0u); }
	// 00157596 call 0x000118E0
	X86_PUSH32(0x15759Bu); sub_000118E0(ctx, base);
	// 0015759B push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 0015759D push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 0015759F push 0x3DCCCCCD
	{ uint32_t v = (uint32_t)(0x3DCCCCCDu); X86_PUSH32(v); }
	// 001575A4 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 001575A9 mov esi, 0x29CDE4
	{ ctx.esi = (uint32_t)(0x29CDE4u); }
	// 001575AE call 0x000118E0
	X86_PUSH32(0x1575B3u); sub_000118E0(ctx, base);
	// 001575B3 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001575B5 push 0x3F2147AE
	{ uint32_t v = (uint32_t)(0x3F2147AEu); X86_PUSH32(v); }
	// 001575BA push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 001575BF push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 001575C4 mov esi, 0x29CDE8
	{ ctx.esi = (uint32_t)(0x29CDE8u); }
	// 001575C9 call 0x000118E0
	X86_PUSH32(0x1575CEu); sub_000118E0(ctx, base);
	// 001575CE push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001575D0 push 0x3F000000
	{ uint32_t v = (uint32_t)(0x3F000000u); X86_PUSH32(v); }
	// 001575D5 push 0x3F4CCCCD
	{ uint32_t v = (uint32_t)(0x3F4CCCCDu); X86_PUSH32(v); }
	// 001575DA push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 001575DF mov esi, 0x29CDEC
	{ ctx.esi = (uint32_t)(0x29CDECu); }
	// 001575E4 call 0x000118E0
	X86_PUSH32(0x1575E9u); sub_000118E0(ctx, base);
	// 001575E9 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001575EB push 0x3E4CCCCD
	{ uint32_t v = (uint32_t)(0x3E4CCCCDu); X86_PUSH32(v); }
	// 001575F0 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001575F2 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 001575F7 mov esi, 0x29CDF0
	{ ctx.esi = (uint32_t)(0x29CDF0u); }
	// 001575FC call 0x000118E0
	X86_PUSH32(0x157601u); sub_000118E0(ctx, base);
	// 00157601 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00157603 push 0x3DCCCCCD
	{ uint32_t v = (uint32_t)(0x3DCCCCCDu); X86_PUSH32(v); }
	// 00157608 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 0015760A push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 0015760F mov esi, 0x29CDF4
	{ ctx.esi = (uint32_t)(0x29CDF4u); }
	// 00157614 call 0x000118E0
	X86_PUSH32(0x157619u); sub_000118E0(ctx, base);
	// 00157619 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 0015761A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001573C0, __imp__sub_001573C0)

X86_FUNC(__imp__sub_00157620) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157620 fld [0x001F8E08]
	{ uint32_t ea = (uint32_t)(0x1F8E08u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157626 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157628 fstp [0x0029CD7C]
	{ uint32_t ea = (uint32_t)(0x29CD7Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015762E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157620, __imp__sub_00157620)

X86_FUNC(__imp__sub_00157630) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157630 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157636 fdiv [0x001F8E08]
	{ uint32_t ea = (uint32_t)(0x1F8E08u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015763C fstp [0x0029B058]
	{ uint32_t ea = (uint32_t)(0x29B058u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157642 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157630, __imp__sub_00157630)

X86_FUNC(__imp__sub_00157650) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157650 fld [0x001F8E08]
	{ uint32_t ea = (uint32_t)(0x1F8E08u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157656 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015765C fstp [0x0029CCF8]
	{ uint32_t ea = (uint32_t)(0x29CCF8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157662 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157650, __imp__sub_00157650)

X86_FUNC(__imp__sub_00157670) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157670 fld [0x001F8E08]
	{ uint32_t ea = (uint32_t)(0x1F8E08u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157676 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015767C fstp [0x0029A8A8]
	{ uint32_t ea = (uint32_t)(0x29A8A8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157682 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157670, __imp__sub_00157670)

X86_FUNC(__imp__sub_00157690) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157690 mov eax, [0x001F8E18]
	{ uint32_t ea = (uint32_t)(0x1F8E18u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00157695 mov [0x0029CD78], eax
	{ uint32_t ea = (uint32_t)(0x29CD78u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015769A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157690, __imp__sub_00157690)

X86_FUNC(__imp__sub_001576A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001576A0 push 0x15B490
	{ uint32_t v = (uint32_t)(0x15B490u); X86_PUSH32(v); }
	// 001576A5 call 0x00028443
	X86_PUSH32(0x1576AAu); sub_00028443(ctx, base);
	// 001576AA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001576AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001576A0, __imp__sub_001576A0)

X86_FUNC(__imp__sub_001576B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001576B0 push 0x15B4A0
	{ uint32_t v = (uint32_t)(0x15B4A0u); X86_PUSH32(v); }
	// 001576B5 call 0x00028443
	X86_PUSH32(0x1576BAu); sub_00028443(ctx, base);
	// 001576BA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001576BB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001576B0, __imp__sub_001576B0)

X86_FUNC(__imp__sub_001576C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001576C0 push 0x15B4B0
	{ uint32_t v = (uint32_t)(0x15B4B0u); X86_PUSH32(v); }
	// 001576C5 call 0x00028443
	X86_PUSH32(0x1576CAu); sub_00028443(ctx, base);
	// 001576CA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001576CB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001576C0, __imp__sub_001576C0)

X86_FUNC(__imp__sub_001576D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001576D0 push 0x15B4C0
	{ uint32_t v = (uint32_t)(0x15B4C0u); X86_PUSH32(v); }
	// 001576D5 call 0x00028443
	X86_PUSH32(0x1576DAu); sub_00028443(ctx, base);
	// 001576DA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001576DB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001576D0, __imp__sub_001576D0)

X86_FUNC(__imp__sub_001576E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001576E0 push 0x15B4D0
	{ uint32_t v = (uint32_t)(0x15B4D0u); X86_PUSH32(v); }
	// 001576E5 call 0x00028443
	X86_PUSH32(0x1576EAu); sub_00028443(ctx, base);
	// 001576EA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001576EB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001576E0, __imp__sub_001576E0)

X86_FUNC(__imp__sub_001576F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001576F0 fld [0x001F8DF8]
	{ uint32_t ea = (uint32_t)(0x1F8DF8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001576F6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001576F8 fstp [0x00299C24]
	{ uint32_t ea = (uint32_t)(0x299C24u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001576FE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001576F0, __imp__sub_001576F0)

X86_FUNC(__imp__sub_00157700) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157700 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157706 fdiv [0x001F8DF8]
	{ uint32_t ea = (uint32_t)(0x1F8DF8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015770C fstp [0x00299C18]
	{ uint32_t ea = (uint32_t)(0x299C18u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157712 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157700, __imp__sub_00157700)

X86_FUNC(__imp__sub_00157720) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157720 fld [0x001F8DF8]
	{ uint32_t ea = (uint32_t)(0x1F8DF8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157726 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015772C fstp [0x00299C1C]
	{ uint32_t ea = (uint32_t)(0x299C1Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157732 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157720, __imp__sub_00157720)

X86_FUNC(__imp__sub_00157740) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157740 fld [0x001F8DF8]
	{ uint32_t ea = (uint32_t)(0x1F8DF8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157746 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015774C fstp [0x00299C14]
	{ uint32_t ea = (uint32_t)(0x299C14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157752 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157740, __imp__sub_00157740)

X86_FUNC(__imp__sub_00157760) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157760 mov eax, [0x001F8E04]
	{ uint32_t ea = (uint32_t)(0x1F8E04u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00157765 mov [0x00299C20], eax
	{ uint32_t ea = (uint32_t)(0x299C20u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015776A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157760, __imp__sub_00157760)

X86_FUNC(__imp__sub_00157770) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157770 fld [0x001F8DE8]
	{ uint32_t ea = (uint32_t)(0x1F8DE8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157776 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157778 fstp [0x00299C10]
	{ uint32_t ea = (uint32_t)(0x299C10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015777E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157770, __imp__sub_00157770)

X86_FUNC(__imp__sub_00157780) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157780 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157786 fdiv [0x001F8DE8]
	{ uint32_t ea = (uint32_t)(0x1F8DE8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015778C fstp [0x00299C04]
	{ uint32_t ea = (uint32_t)(0x299C04u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157792 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157780, __imp__sub_00157780)

X86_FUNC(__imp__sub_001577A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001577A0 fld [0x001F8DE8]
	{ uint32_t ea = (uint32_t)(0x1F8DE8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001577A6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001577AC fstp [0x00299C08]
	{ uint32_t ea = (uint32_t)(0x299C08u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001577B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001577A0, __imp__sub_001577A0)

X86_FUNC(__imp__sub_001577C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001577C0 fld [0x001F8DE8]
	{ uint32_t ea = (uint32_t)(0x1F8DE8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001577C6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001577CC fstp [0x00299C00]
	{ uint32_t ea = (uint32_t)(0x299C00u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001577D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001577C0, __imp__sub_001577C0)

X86_FUNC(__imp__sub_001577E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001577E0 mov eax, [0x001F8DF4]
	{ uint32_t ea = (uint32_t)(0x1F8DF4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001577E5 mov [0x00299C0C], eax
	{ uint32_t ea = (uint32_t)(0x299C0Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001577EA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001577E0, __imp__sub_001577E0)

X86_FUNC(__imp__sub_001577F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001577F0 fld [0x001F8DD8]
	{ uint32_t ea = (uint32_t)(0x1F8DD8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001577F6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001577F8 fstp [0x00299BFC]
	{ uint32_t ea = (uint32_t)(0x299BFCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001577FE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001577F0, __imp__sub_001577F0)

X86_FUNC(__imp__sub_00157800) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157800 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157806 fdiv [0x001F8DD8]
	{ uint32_t ea = (uint32_t)(0x1F8DD8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015780C fstp [0x00299BF0]
	{ uint32_t ea = (uint32_t)(0x299BF0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157812 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157800, __imp__sub_00157800)

X86_FUNC(__imp__sub_00157820) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157820 fld [0x001F8DD8]
	{ uint32_t ea = (uint32_t)(0x1F8DD8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157826 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015782C fstp [0x00299BF4]
	{ uint32_t ea = (uint32_t)(0x299BF4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157832 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157820, __imp__sub_00157820)

X86_FUNC(__imp__sub_00157840) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157840 fld [0x001F8DD8]
	{ uint32_t ea = (uint32_t)(0x1F8DD8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157846 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015784C fstp [0x00299BEC]
	{ uint32_t ea = (uint32_t)(0x299BECu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157852 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157840, __imp__sub_00157840)

X86_FUNC(__imp__sub_00157860) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157860 mov eax, [0x001F8DE4]
	{ uint32_t ea = (uint32_t)(0x1F8DE4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00157865 mov [0x00299BF8], eax
	{ uint32_t ea = (uint32_t)(0x299BF8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015786A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157860, __imp__sub_00157860)

X86_FUNC(__imp__sub_00157870) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157870 fld [0x001F8DC8]
	{ uint32_t ea = (uint32_t)(0x1F8DC8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157876 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157878 fstp [0x00299BE8]
	{ uint32_t ea = (uint32_t)(0x299BE8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015787E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157870, __imp__sub_00157870)

X86_FUNC(__imp__sub_00157880) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157880 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157886 fdiv [0x001F8DC8]
	{ uint32_t ea = (uint32_t)(0x1F8DC8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015788C fstp [0x00299BDC]
	{ uint32_t ea = (uint32_t)(0x299BDCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157892 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157880, __imp__sub_00157880)

X86_FUNC(__imp__sub_001578A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001578A0 fld [0x001F8DC8]
	{ uint32_t ea = (uint32_t)(0x1F8DC8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001578A6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001578AC fstp [0x00299BE0]
	{ uint32_t ea = (uint32_t)(0x299BE0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001578B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001578A0, __imp__sub_001578A0)

X86_FUNC(__imp__sub_001578C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001578C0 fld [0x001F8DC8]
	{ uint32_t ea = (uint32_t)(0x1F8DC8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001578C6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001578CC fstp [0x00299BD8]
	{ uint32_t ea = (uint32_t)(0x299BD8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001578D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001578C0, __imp__sub_001578C0)

X86_FUNC(__imp__sub_001578E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001578E0 mov eax, [0x001F8DD4]
	{ uint32_t ea = (uint32_t)(0x1F8DD4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001578E5 mov [0x00299BE4], eax
	{ uint32_t ea = (uint32_t)(0x299BE4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001578EA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001578E0, __imp__sub_001578E0)

X86_FUNC(__imp__sub_001578F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001578F0 fld [0x001F8DB8]
	{ uint32_t ea = (uint32_t)(0x1F8DB8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001578F6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001578F8 fstp [0x00299BD4]
	{ uint32_t ea = (uint32_t)(0x299BD4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001578FE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001578F0, __imp__sub_001578F0)

X86_FUNC(__imp__sub_00157900) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157900 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157906 fdiv [0x001F8DB8]
	{ uint32_t ea = (uint32_t)(0x1F8DB8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015790C fstp [0x00299BC8]
	{ uint32_t ea = (uint32_t)(0x299BC8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157912 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157900, __imp__sub_00157900)

X86_FUNC(__imp__sub_00157920) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157920 fld [0x001F8DB8]
	{ uint32_t ea = (uint32_t)(0x1F8DB8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157926 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015792C fstp [0x00299BCC]
	{ uint32_t ea = (uint32_t)(0x299BCCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157932 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157920, __imp__sub_00157920)

X86_FUNC(__imp__sub_00157940) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157940 fld [0x001F8DB8]
	{ uint32_t ea = (uint32_t)(0x1F8DB8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157946 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015794C fstp [0x00299BC4]
	{ uint32_t ea = (uint32_t)(0x299BC4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157952 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157940, __imp__sub_00157940)

X86_FUNC(__imp__sub_00157960) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157960 mov eax, [0x001F8DC4]
	{ uint32_t ea = (uint32_t)(0x1F8DC4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00157965 mov [0x00299BD0], eax
	{ uint32_t ea = (uint32_t)(0x299BD0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015796A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157960, __imp__sub_00157960)

X86_FUNC(__imp__sub_00157970) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157970 fld [0x001F8AD8]
	{ uint32_t ea = (uint32_t)(0x1F8AD8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157976 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157978 fstp [0x00299BC0]
	{ uint32_t ea = (uint32_t)(0x299BC0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015797E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157970, __imp__sub_00157970)

X86_FUNC(__imp__sub_00157980) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157980 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157986 fdiv [0x001F8AD8]
	{ uint32_t ea = (uint32_t)(0x1F8AD8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015798C fstp [0x00299BB4]
	{ uint32_t ea = (uint32_t)(0x299BB4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157992 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157980, __imp__sub_00157980)

X86_FUNC(__imp__sub_001579A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001579A0 fld [0x001F8AD8]
	{ uint32_t ea = (uint32_t)(0x1F8AD8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001579A6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001579AC fstp [0x00299BB8]
	{ uint32_t ea = (uint32_t)(0x299BB8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001579B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001579A0, __imp__sub_001579A0)

X86_FUNC(__imp__sub_001579C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001579C0 fld [0x001F8AD8]
	{ uint32_t ea = (uint32_t)(0x1F8AD8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001579C6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001579CC fstp [0x00299BB0]
	{ uint32_t ea = (uint32_t)(0x299BB0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001579D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001579C0, __imp__sub_001579C0)

X86_FUNC(__imp__sub_001579E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001579E0 mov eax, [0x001F8AE4]
	{ uint32_t ea = (uint32_t)(0x1F8AE4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001579E5 mov [0x00299BBC], eax
	{ uint32_t ea = (uint32_t)(0x299BBCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001579EA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001579E0, __imp__sub_001579E0)

X86_FUNC(__imp__sub_001579F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001579F0 fld [0x001F87F0]
	{ uint32_t ea = (uint32_t)(0x1F87F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001579F6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001579F8 fstp [0x00299AEC]
	{ uint32_t ea = (uint32_t)(0x299AECu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001579FE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001579F0, __imp__sub_001579F0)

X86_FUNC(__imp__sub_00157A00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157A00 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157A06 fdiv [0x001F87F0]
	{ uint32_t ea = (uint32_t)(0x1F87F0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00157A0C fstp [0x0029926C]
	{ uint32_t ea = (uint32_t)(0x29926Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157A12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157A00, __imp__sub_00157A00)

X86_FUNC(__imp__sub_00157A20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157A20 fld [0x001F87F0]
	{ uint32_t ea = (uint32_t)(0x1F87F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157A26 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157A2C fstp [0x00299270]
	{ uint32_t ea = (uint32_t)(0x299270u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157A32 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157A20, __imp__sub_00157A20)

X86_FUNC(__imp__sub_00157A40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157A40 fld [0x001F87F0]
	{ uint32_t ea = (uint32_t)(0x1F87F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157A46 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157A4C fstp [0x00299268]
	{ uint32_t ea = (uint32_t)(0x299268u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157A52 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157A40, __imp__sub_00157A40)

X86_FUNC(__imp__sub_00157A60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157A60 mov eax, [0x001F87FC]
	{ uint32_t ea = (uint32_t)(0x1F87FCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00157A65 mov [0x00299AE8], eax
	{ uint32_t ea = (uint32_t)(0x299AE8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00157A6A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157A60, __imp__sub_00157A60)

X86_FUNC(__imp__sub_00157A70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157A70 mov eax, 0x29929C
	{ ctx.eax = (uint32_t)(0x29929Cu); }
	// 00157A75 mov ecx, 0x36
	{ ctx.ecx = (uint32_t)(0x36u); }
	// 00157A7A lea ebx, [ebx]
	ctx.ebx = (uint32_t)((uint32_t)(ctx.ebx));
loc_00157A80:
	// 00157A80 mov dword ptr [eax], 0x00
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00157A86 add eax, 0x28
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x28u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00157A89 dec ecx
	{ uint32_t a = (uint32_t)(ctx.ecx);  uint32_t r = (uint32_t)(a - 1); ctx.ecx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00157A8A jnz 0x00157A80
	if (!zf) { X86_BARRIER(); goto loc_00157A80; }
	// 00157A8C ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157A70, __imp__sub_00157A70)

X86_FUNC(__imp__sub_00157A90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157A90 push 0x15B4E0
	{ uint32_t v = (uint32_t)(0x15B4E0u); X86_PUSH32(v); }
	// 00157A95 call 0x00028443
	X86_PUSH32(0x157A9Au); sub_00028443(ctx, base);
	// 00157A9A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00157A9B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157A90, __imp__sub_00157A90)

X86_FUNC(__imp__sub_00157AA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157AA0 fld [0x001F87E0]
	{ uint32_t ea = (uint32_t)(0x1F87E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157AA6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157AA8 fstp [0x00299198]
	{ uint32_t ea = (uint32_t)(0x299198u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157AAE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157AA0, __imp__sub_00157AA0)

X86_FUNC(__imp__sub_00157AB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157AB0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157AB6 fdiv [0x001F87E0]
	{ uint32_t ea = (uint32_t)(0x1F87E0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00157ABC fstp [0x0029918C]
	{ uint32_t ea = (uint32_t)(0x29918Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157AC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157AB0, __imp__sub_00157AB0)

X86_FUNC(__imp__sub_00157AD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157AD0 fld [0x001F87E0]
	{ uint32_t ea = (uint32_t)(0x1F87E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157AD6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157ADC fstp [0x00299190]
	{ uint32_t ea = (uint32_t)(0x299190u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157AE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157AD0, __imp__sub_00157AD0)

X86_FUNC(__imp__sub_00157AF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157AF0 fld [0x001F87E0]
	{ uint32_t ea = (uint32_t)(0x1F87E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157AF6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157AFC fstp [0x00299188]
	{ uint32_t ea = (uint32_t)(0x299188u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157B02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157AF0, __imp__sub_00157AF0)

X86_FUNC(__imp__sub_00157B10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157B10 mov eax, [0x001F87EC]
	{ uint32_t ea = (uint32_t)(0x1F87ECu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00157B15 mov [0x00299194], eax
	{ uint32_t ea = (uint32_t)(0x299194u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00157B1A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157B10, __imp__sub_00157B10)

X86_FUNC(__imp__sub_00157B20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157B20 fld [0x001F87D0]
	{ uint32_t ea = (uint32_t)(0x1F87D0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157B26 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157B28 fstp [0x00299184]
	{ uint32_t ea = (uint32_t)(0x299184u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157B2E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157B20, __imp__sub_00157B20)

X86_FUNC(__imp__sub_00157B30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157B30 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157B36 fdiv [0x001F87D0]
	{ uint32_t ea = (uint32_t)(0x1F87D0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00157B3C fstp [0x00299178]
	{ uint32_t ea = (uint32_t)(0x299178u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157B42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157B30, __imp__sub_00157B30)

X86_FUNC(__imp__sub_00157B50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157B50 fld [0x001F87D0]
	{ uint32_t ea = (uint32_t)(0x1F87D0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157B56 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157B5C fstp [0x0029917C]
	{ uint32_t ea = (uint32_t)(0x29917Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157B62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157B50, __imp__sub_00157B50)

X86_FUNC(__imp__sub_00157B70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157B70 fld [0x001F87D0]
	{ uint32_t ea = (uint32_t)(0x1F87D0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157B76 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157B7C fstp [0x00299174]
	{ uint32_t ea = (uint32_t)(0x299174u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157B82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157B70, __imp__sub_00157B70)

X86_FUNC(__imp__sub_00157B90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157B90 mov eax, [0x001F87DC]
	{ uint32_t ea = (uint32_t)(0x1F87DCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00157B95 mov [0x00299180], eax
	{ uint32_t ea = (uint32_t)(0x299180u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00157B9A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157B90, __imp__sub_00157B90)

X86_FUNC(__imp__sub_00157BA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157BA0 fld [0x001F87C0]
	{ uint32_t ea = (uint32_t)(0x1F87C0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157BA6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157BA8 fstp [0x00299170]
	{ uint32_t ea = (uint32_t)(0x299170u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157BAE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157BA0, __imp__sub_00157BA0)

X86_FUNC(__imp__sub_00157BB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157BB0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157BB6 fdiv [0x001F87C0]
	{ uint32_t ea = (uint32_t)(0x1F87C0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00157BBC fstp [0x00299164]
	{ uint32_t ea = (uint32_t)(0x299164u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157BC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157BB0, __imp__sub_00157BB0)

X86_FUNC(__imp__sub_00157BD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157BD0 fld [0x001F87C0]
	{ uint32_t ea = (uint32_t)(0x1F87C0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157BD6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157BDC fstp [0x00299168]
	{ uint32_t ea = (uint32_t)(0x299168u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157BE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157BD0, __imp__sub_00157BD0)

X86_FUNC(__imp__sub_00157BF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157BF0 fld [0x001F87C0]
	{ uint32_t ea = (uint32_t)(0x1F87C0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157BF6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157BFC fstp [0x00299160]
	{ uint32_t ea = (uint32_t)(0x299160u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157C02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157BF0, __imp__sub_00157BF0)

X86_FUNC(__imp__sub_00157C10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157C10 mov eax, [0x001F87CC]
	{ uint32_t ea = (uint32_t)(0x1F87CCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00157C15 mov [0x0029916C], eax
	{ uint32_t ea = (uint32_t)(0x29916Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00157C1A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157C10, __imp__sub_00157C10)

X86_FUNC(__imp__sub_00157C20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157C20 fld [0x001F87A8]
	{ uint32_t ea = (uint32_t)(0x1F87A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157C26 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157C28 fstp [0x0029915C]
	{ uint32_t ea = (uint32_t)(0x29915Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157C2E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157C20, __imp__sub_00157C20)

X86_FUNC(__imp__sub_00157C30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157C30 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157C36 fdiv [0x001F87A8]
	{ uint32_t ea = (uint32_t)(0x1F87A8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00157C3C fstp [0x00299150]
	{ uint32_t ea = (uint32_t)(0x299150u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157C42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157C30, __imp__sub_00157C30)

X86_FUNC(__imp__sub_00157C50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157C50 fld [0x001F87A8]
	{ uint32_t ea = (uint32_t)(0x1F87A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157C56 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157C5C fstp [0x00299154]
	{ uint32_t ea = (uint32_t)(0x299154u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157C62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157C50, __imp__sub_00157C50)

X86_FUNC(__imp__sub_00157C70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157C70 fld [0x001F87A8]
	{ uint32_t ea = (uint32_t)(0x1F87A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157C76 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157C7C fstp [0x0029914C]
	{ uint32_t ea = (uint32_t)(0x29914Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157C82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157C70, __imp__sub_00157C70)

X86_FUNC(__imp__sub_00157C90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157C90 mov eax, [0x001F87B4]
	{ uint32_t ea = (uint32_t)(0x1F87B4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00157C95 mov [0x00299158], eax
	{ uint32_t ea = (uint32_t)(0x299158u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00157C9A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157C90, __imp__sub_00157C90)

X86_FUNC(__imp__sub_00157CA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157CA0 fld [0x001F8798]
	{ uint32_t ea = (uint32_t)(0x1F8798u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157CA6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157CA8 fstp [0x00299148]
	{ uint32_t ea = (uint32_t)(0x299148u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157CAE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157CA0, __imp__sub_00157CA0)

X86_FUNC(__imp__sub_00157CB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157CB0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157CB6 fdiv [0x001F8798]
	{ uint32_t ea = (uint32_t)(0x1F8798u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00157CBC fstp [0x0029913C]
	{ uint32_t ea = (uint32_t)(0x29913Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157CC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157CB0, __imp__sub_00157CB0)

X86_FUNC(__imp__sub_00157CD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157CD0 fld [0x001F8798]
	{ uint32_t ea = (uint32_t)(0x1F8798u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157CD6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157CDC fstp [0x00299140]
	{ uint32_t ea = (uint32_t)(0x299140u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157CE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157CD0, __imp__sub_00157CD0)

X86_FUNC(__imp__sub_00157CF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157CF0 fld [0x001F8798]
	{ uint32_t ea = (uint32_t)(0x1F8798u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157CF6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157CFC fstp [0x00299138]
	{ uint32_t ea = (uint32_t)(0x299138u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157D02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157CF0, __imp__sub_00157CF0)

X86_FUNC(__imp__sub_00157D10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157D10 mov eax, [0x001F87A4]
	{ uint32_t ea = (uint32_t)(0x1F87A4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00157D15 mov [0x00299144], eax
	{ uint32_t ea = (uint32_t)(0x299144u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00157D1A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157D10, __imp__sub_00157D10)

X86_FUNC(__imp__sub_00157D20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157D20 fld [0x001F878C]
	{ uint32_t ea = (uint32_t)(0x1F878Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157D26 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157D28 fstp [0x00299134]
	{ uint32_t ea = (uint32_t)(0x299134u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157D2E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157D20, __imp__sub_00157D20)

X86_FUNC(__imp__sub_00157D30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157D30 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157D36 fdiv [0x001F878C]
	{ uint32_t ea = (uint32_t)(0x1F878Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00157D3C fstp [0x0029912C]
	{ uint32_t ea = (uint32_t)(0x29912Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157D42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157D30, __imp__sub_00157D30)

X86_FUNC(__imp__sub_00157D50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157D50 fld [0x001F878C]
	{ uint32_t ea = (uint32_t)(0x1F878Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157D56 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157D5C fstp [0x00299130]
	{ uint32_t ea = (uint32_t)(0x299130u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157D62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157D50, __imp__sub_00157D50)

X86_FUNC(__imp__sub_00157D70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157D70 fld [0x001F878C]
	{ uint32_t ea = (uint32_t)(0x1F878Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157D76 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157D7C fstp [0x00299128]
	{ uint32_t ea = (uint32_t)(0x299128u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157D82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157D70, __imp__sub_00157D70)

X86_FUNC(__imp__sub_00157D90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157D90 fld [0x001F8780]
	{ uint32_t ea = (uint32_t)(0x1F8780u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157D96 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157D98 fstp [0x00299124]
	{ uint32_t ea = (uint32_t)(0x299124u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157D9E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157D90, __imp__sub_00157D90)

X86_FUNC(__imp__sub_00157DA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157DA0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157DA6 fdiv [0x001F8780]
	{ uint32_t ea = (uint32_t)(0x1F8780u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00157DAC fstp [0x0029911C]
	{ uint32_t ea = (uint32_t)(0x29911Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157DB2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157DA0, __imp__sub_00157DA0)

X86_FUNC(__imp__sub_00157DC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157DC0 fld [0x001F8780]
	{ uint32_t ea = (uint32_t)(0x1F8780u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157DC6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157DCC fstp [0x00299120]
	{ uint32_t ea = (uint32_t)(0x299120u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157DD2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157DC0, __imp__sub_00157DC0)

X86_FUNC(__imp__sub_00157DE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157DE0 fld [0x001F8780]
	{ uint32_t ea = (uint32_t)(0x1F8780u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157DE6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157DEC fstp [0x00299118]
	{ uint32_t ea = (uint32_t)(0x299118u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157DF2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157DE0, __imp__sub_00157DE0)

X86_FUNC(__imp__sub_00157E00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157E00 fld [0x001F8774]
	{ uint32_t ea = (uint32_t)(0x1F8774u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157E06 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157E08 fstp [0x002990D4]
	{ uint32_t ea = (uint32_t)(0x2990D4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157E0E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157E00, __imp__sub_00157E00)

X86_FUNC(__imp__sub_00157E10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157E10 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157E16 fdiv [0x001F8774]
	{ uint32_t ea = (uint32_t)(0x1F8774u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00157E1C fstp [0x0029908C]
	{ uint32_t ea = (uint32_t)(0x29908Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157E22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157E10, __imp__sub_00157E10)

X86_FUNC(__imp__sub_00157E30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157E30 fld [0x001F8774]
	{ uint32_t ea = (uint32_t)(0x1F8774u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157E36 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157E3C fstp [0x002990D0]
	{ uint32_t ea = (uint32_t)(0x2990D0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157E42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157E30, __imp__sub_00157E30)

X86_FUNC(__imp__sub_00157E50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157E50 fld [0x001F8774]
	{ uint32_t ea = (uint32_t)(0x1F8774u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157E56 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157E5C fstp [0x00299088]
	{ uint32_t ea = (uint32_t)(0x299088u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157E62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157E50, __imp__sub_00157E50)

X86_FUNC(__imp__sub_00157E70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157E70 mov ecx, 0x267EC0
	{ ctx.ecx = (uint32_t)(0x267EC0u); }
	// 00157E75 mov eax, 0x299090
	{ ctx.eax = (uint32_t)(0x299090u); }
	// 00157E7A call 0x00011210
	X86_PUSH32(0x157E7Fu); sub_00011210(ctx, base);
	// 00157E7F push 0x15B4F0
	{ uint32_t v = (uint32_t)(0x15B4F0u); X86_PUSH32(v); }
	// 00157E84 call 0x00028443
	X86_PUSH32(0x157E89u); sub_00028443(ctx, base);
	// 00157E89 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00157E8A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157E70, __imp__sub_00157E70)

X86_FUNC(__imp__sub_00157E90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157E90 mov ecx, 0x267EC0
	{ ctx.ecx = (uint32_t)(0x267EC0u); }
	// 00157E95 mov eax, 0x2990D8
	{ ctx.eax = (uint32_t)(0x2990D8u); }
	// 00157E9A call 0x00011210
	X86_PUSH32(0x157E9Fu); sub_00011210(ctx, base);
	// 00157E9F push 0x15B500
	{ uint32_t v = (uint32_t)(0x15B500u); X86_PUSH32(v); }
	// 00157EA4 call 0x00028443
	X86_PUSH32(0x157EA9u); sub_00028443(ctx, base);
	// 00157EA9 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00157EAA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157E90, __imp__sub_00157E90)

X86_FUNC(__imp__sub_00157EB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157EB0 fld [0x001F8758]
	{ uint32_t ea = (uint32_t)(0x1F8758u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157EB6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157EB8 fstp [0x00299084]
	{ uint32_t ea = (uint32_t)(0x299084u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157EBE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157EB0, __imp__sub_00157EB0)

X86_FUNC(__imp__sub_00157EC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157EC0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157EC6 fdiv [0x001F8758]
	{ uint32_t ea = (uint32_t)(0x1F8758u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00157ECC fstp [0x0029907C]
	{ uint32_t ea = (uint32_t)(0x29907Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157ED2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157EC0, __imp__sub_00157EC0)

X86_FUNC(__imp__sub_00157EE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157EE0 fld [0x001F8758]
	{ uint32_t ea = (uint32_t)(0x1F8758u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157EE6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157EEC fstp [0x00299080]
	{ uint32_t ea = (uint32_t)(0x299080u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157EF2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157EE0, __imp__sub_00157EE0)

X86_FUNC(__imp__sub_00157F00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157F00 fld [0x001F8758]
	{ uint32_t ea = (uint32_t)(0x1F8758u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157F06 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157F0C fstp [0x00299078]
	{ uint32_t ea = (uint32_t)(0x299078u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157F12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157F00, __imp__sub_00157F00)

X86_FUNC(__imp__sub_00157F20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157F20 fld [0x001F874C]
	{ uint32_t ea = (uint32_t)(0x1F874Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157F26 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157F28 fstp [0x00299074]
	{ uint32_t ea = (uint32_t)(0x299074u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157F2E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157F20, __imp__sub_00157F20)

X86_FUNC(__imp__sub_00157F30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157F30 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157F36 fdiv [0x001F874C]
	{ uint32_t ea = (uint32_t)(0x1F874Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00157F3C fstp [0x0029906C]
	{ uint32_t ea = (uint32_t)(0x29906Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157F42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157F30, __imp__sub_00157F30)

X86_FUNC(__imp__sub_00157F50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157F50 fld [0x001F874C]
	{ uint32_t ea = (uint32_t)(0x1F874Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157F56 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157F5C fstp [0x00299070]
	{ uint32_t ea = (uint32_t)(0x299070u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157F62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157F50, __imp__sub_00157F50)

X86_FUNC(__imp__sub_00157F70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157F70 fld [0x001F874C]
	{ uint32_t ea = (uint32_t)(0x1F874Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157F76 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157F7C fstp [0x00299068]
	{ uint32_t ea = (uint32_t)(0x299068u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157F82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157F70, __imp__sub_00157F70)

X86_FUNC(__imp__sub_00157F90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157F90 fld [0x001F8740]
	{ uint32_t ea = (uint32_t)(0x1F8740u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157F96 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00157F98 fstp [0x00299058]
	{ uint32_t ea = (uint32_t)(0x299058u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157F9E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157F90, __imp__sub_00157F90)

X86_FUNC(__imp__sub_00157FA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157FA0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157FA6 fdiv [0x001F8740]
	{ uint32_t ea = (uint32_t)(0x1F8740u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00157FAC fstp [0x00299044]
	{ uint32_t ea = (uint32_t)(0x299044u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157FB2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157FA0, __imp__sub_00157FA0)

X86_FUNC(__imp__sub_00157FC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157FC0 fld [0x001F8740]
	{ uint32_t ea = (uint32_t)(0x1F8740u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157FC6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157FCC fstp [0x00299054]
	{ uint32_t ea = (uint32_t)(0x299054u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157FD2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157FC0, __imp__sub_00157FC0)

X86_FUNC(__imp__sub_00157FE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00157FE0 fld [0x001F8740]
	{ uint32_t ea = (uint32_t)(0x1F8740u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00157FE6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00157FEC fstp [0x00299040]
	{ uint32_t ea = (uint32_t)(0x299040u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00157FF2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00157FE0, __imp__sub_00157FE0)

X86_FUNC(__imp__sub_00158000) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158000 push 0x15B590
	{ uint32_t v = (uint32_t)(0x15B590u); X86_PUSH32(v); }
	// 00158005 call 0x00028443
	X86_PUSH32(0x15800Au); sub_00028443(ctx, base);
	// 0015800A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015800B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158000, __imp__sub_00158000)

X86_FUNC(__imp__sub_00158010) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158010 push 0x15B580
	{ uint32_t v = (uint32_t)(0x15B580u); X86_PUSH32(v); }
	// 00158015 call 0x00028443
	X86_PUSH32(0x15801Au); sub_00028443(ctx, base);
	// 0015801A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015801B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158010, __imp__sub_00158010)

X86_FUNC(__imp__sub_00158020) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158020 fld [0x001F8734]
	{ uint32_t ea = (uint32_t)(0x1F8734u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158026 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158028 fstp [0x0029903C]
	{ uint32_t ea = (uint32_t)(0x29903Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015802E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158020, __imp__sub_00158020)

X86_FUNC(__imp__sub_00158030) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158030 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158036 fdiv [0x001F8734]
	{ uint32_t ea = (uint32_t)(0x1F8734u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015803C fstp [0x00299034]
	{ uint32_t ea = (uint32_t)(0x299034u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158042 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158030, __imp__sub_00158030)

X86_FUNC(__imp__sub_00158050) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158050 fld [0x001F8734]
	{ uint32_t ea = (uint32_t)(0x1F8734u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158056 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015805C fstp [0x00299038]
	{ uint32_t ea = (uint32_t)(0x299038u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158062 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158050, __imp__sub_00158050)

X86_FUNC(__imp__sub_00158070) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158070 fld [0x001F8734]
	{ uint32_t ea = (uint32_t)(0x1F8734u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158076 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015807C fstp [0x00299030]
	{ uint32_t ea = (uint32_t)(0x299030u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158082 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158070, __imp__sub_00158070)

X86_FUNC(__imp__sub_00158090) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158090 fld [0x001F8728]
	{ uint32_t ea = (uint32_t)(0x1F8728u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158096 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158098 fstp [0x00298FBC]
	{ uint32_t ea = (uint32_t)(0x298FBCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015809E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158090, __imp__sub_00158090)

X86_FUNC(__imp__sub_001580A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001580A0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001580A6 fdiv [0x001F8728]
	{ uint32_t ea = (uint32_t)(0x1F8728u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001580AC fstp [0x0029864C]
	{ uint32_t ea = (uint32_t)(0x29864Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001580B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001580A0, __imp__sub_001580A0)

X86_FUNC(__imp__sub_001580C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001580C0 fld [0x001F8728]
	{ uint32_t ea = (uint32_t)(0x1F8728u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001580C6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001580CC fstp [0x00298B10]
	{ uint32_t ea = (uint32_t)(0x298B10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001580D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001580C0, __imp__sub_001580C0)

X86_FUNC(__imp__sub_001580E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001580E0 fld [0x001F8728]
	{ uint32_t ea = (uint32_t)(0x1F8728u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001580E6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001580EC fstp [0x00298180]
	{ uint32_t ea = (uint32_t)(0x298180u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001580F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001580E0, __imp__sub_001580E0)

X86_FUNC(__imp__sub_00158100) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158100 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00158102 mov [0x00298B04], eax
	{ uint32_t ea = (uint32_t)(0x298B04u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00158107 mov [0x00298B08], eax
	{ uint32_t ea = (uint32_t)(0x298B08u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015810C push 0x15B5A0
	{ uint32_t v = (uint32_t)(0x15B5A0u); X86_PUSH32(v); }
	// 00158111 mov [0x00298B0C], eax
	{ uint32_t ea = (uint32_t)(0x298B0Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00158116 call 0x00028443
	X86_PUSH32(0x15811Bu); sub_00028443(ctx, base);
	// 0015811B pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015811C ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158100, __imp__sub_00158100)

X86_FUNC(__imp__sub_00158120) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158120 mov ecx, 0x298B18
	{ ctx.ecx = (uint32_t)(0x298B18u); }
	// 00158125 call 0x0006BE80
	X86_PUSH32(0x15812Au); sub_0006BE80(ctx, base);
	// 0015812A push 0x15B5B0
	{ uint32_t v = (uint32_t)(0x15B5B0u); X86_PUSH32(v); }
	// 0015812F call 0x00028443
	X86_PUSH32(0x158134u); sub_00028443(ctx, base);
	// 00158134 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00158135 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158120, __imp__sub_00158120)

X86_FUNC(__imp__sub_00158140) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158140 mov ecx, 0x297CA8
	{ ctx.ecx = (uint32_t)(0x297CA8u); }
	// 00158145 call 0x0006BE80
	X86_PUSH32(0x15814Au); sub_0006BE80(ctx, base);
	// 0015814A push 0x15B600
	{ uint32_t v = (uint32_t)(0x15B600u); X86_PUSH32(v); }
	// 0015814F call 0x00028443
	X86_PUSH32(0x158154u); sub_00028443(ctx, base);
	// 00158154 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00158155 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158140, __imp__sub_00158140)

X86_FUNC(__imp__sub_00158160) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158160 push 0x15B670
	{ uint32_t v = (uint32_t)(0x15B670u); X86_PUSH32(v); }
	// 00158165 call 0x00028443
	X86_PUSH32(0x15816Au); sub_00028443(ctx, base);
	// 0015816A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015816B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158160, __imp__sub_00158160)

X86_FUNC(__imp__sub_00158170) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158170 push 0x15B660
	{ uint32_t v = (uint32_t)(0x15B660u); X86_PUSH32(v); }
	// 00158175 call 0x00028443
	X86_PUSH32(0x15817Au); sub_00028443(ctx, base);
	// 0015817A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015817B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158170, __imp__sub_00158170)

X86_FUNC(__imp__sub_00158180) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158180 push 0x15B650
	{ uint32_t v = (uint32_t)(0x15B650u); X86_PUSH32(v); }
	// 00158185 call 0x00028443
	X86_PUSH32(0x15818Au); sub_00028443(ctx, base);
	// 0015818A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015818B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158180, __imp__sub_00158180)

X86_FUNC(__imp__sub_00158190) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158190 push 0x15B6A0
	{ uint32_t v = (uint32_t)(0x15B6A0u); X86_PUSH32(v); }
	// 00158195 call 0x00028443
	X86_PUSH32(0x15819Au); sub_00028443(ctx, base);
	// 0015819A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015819B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158190, __imp__sub_00158190)

X86_FUNC(__imp__sub_001581A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001581A0 push 0x15B690
	{ uint32_t v = (uint32_t)(0x15B690u); X86_PUSH32(v); }
	// 001581A5 call 0x00028443
	X86_PUSH32(0x1581AAu); sub_00028443(ctx, base);
	// 001581AA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001581AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001581A0, __imp__sub_001581A0)

X86_FUNC(__imp__sub_001581B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001581B0 push 0x15B680
	{ uint32_t v = (uint32_t)(0x15B680u); X86_PUSH32(v); }
	// 001581B5 call 0x00028443
	X86_PUSH32(0x1581BAu); sub_00028443(ctx, base);
	// 001581BA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001581BB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001581B0, __imp__sub_001581B0)

X86_FUNC(__imp__sub_001581C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001581C0 push 0x15B6B0
	{ uint32_t v = (uint32_t)(0x15B6B0u); X86_PUSH32(v); }
	// 001581C5 call 0x00028443
	X86_PUSH32(0x1581CAu); sub_00028443(ctx, base);
	// 001581CA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001581CB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001581C0, __imp__sub_001581C0)

X86_FUNC(__imp__sub_001581D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001581D0 push 0x15B6F0
	{ uint32_t v = (uint32_t)(0x15B6F0u); X86_PUSH32(v); }
	// 001581D5 call 0x00028443
	X86_PUSH32(0x1581DAu); sub_00028443(ctx, base);
	// 001581DA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001581DB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001581D0, __imp__sub_001581D0)

X86_FUNC(__imp__sub_001581E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001581E0 push 0x15B6E0
	{ uint32_t v = (uint32_t)(0x15B6E0u); X86_PUSH32(v); }
	// 001581E5 call 0x00028443
	X86_PUSH32(0x1581EAu); sub_00028443(ctx, base);
	// 001581EA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001581EB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001581E0, __imp__sub_001581E0)

X86_FUNC(__imp__sub_001581F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001581F0 push 0x15B6D0
	{ uint32_t v = (uint32_t)(0x15B6D0u); X86_PUSH32(v); }
	// 001581F5 call 0x00028443
	X86_PUSH32(0x1581FAu); sub_00028443(ctx, base);
	// 001581FA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001581FB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001581F0, __imp__sub_001581F0)

X86_FUNC(__imp__sub_00158200) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158200 push 0x15B6C0
	{ uint32_t v = (uint32_t)(0x15B6C0u); X86_PUSH32(v); }
	// 00158205 call 0x00028443
	X86_PUSH32(0x15820Au); sub_00028443(ctx, base);
	// 0015820A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015820B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158200, __imp__sub_00158200)

X86_FUNC(__imp__sub_00158210) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158210 mov ecx, 0x2981B8
	{ ctx.ecx = (uint32_t)(0x2981B8u); }
	// 00158215 call 0x0006BE80
	X86_PUSH32(0x15821Au); sub_0006BE80(ctx, base);
	// 0015821A push 0x15B750
	{ uint32_t v = (uint32_t)(0x15B750u); X86_PUSH32(v); }
	// 0015821F call 0x00028443
	X86_PUSH32(0x158224u); sub_00028443(ctx, base);
	// 00158224 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00158225 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158210, __imp__sub_00158210)

X86_FUNC(__imp__sub_00158230) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158230 mov ecx, 0x298650
	{ ctx.ecx = (uint32_t)(0x298650u); }
	// 00158235 call 0x0006BE80
	X86_PUSH32(0x15823Au); sub_0006BE80(ctx, base);
	// 0015823A push 0x15B700
	{ uint32_t v = (uint32_t)(0x15B700u); X86_PUSH32(v); }
	// 0015823F call 0x00028443
	X86_PUSH32(0x158244u); sub_00028443(ctx, base);
	// 00158244 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00158245 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158230, __imp__sub_00158230)

X86_FUNC(__imp__sub_00158250) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158250 push 0x15B7A0
	{ uint32_t v = (uint32_t)(0x15B7A0u); X86_PUSH32(v); }
	// 00158255 call 0x00028443
	X86_PUSH32(0x15825Au); sub_00028443(ctx, base);
	// 0015825A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015825B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158250, __imp__sub_00158250)

X86_FUNC(__imp__sub_00158260) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158260 push 0x15B7B0
	{ uint32_t v = (uint32_t)(0x15B7B0u); X86_PUSH32(v); }
	// 00158265 call 0x00028443
	X86_PUSH32(0x15826Au); sub_00028443(ctx, base);
	// 0015826A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015826B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158260, __imp__sub_00158260)

X86_FUNC(__imp__sub_00158270) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158270 push 0x15B7C0
	{ uint32_t v = (uint32_t)(0x15B7C0u); X86_PUSH32(v); }
	// 00158275 call 0x00028443
	X86_PUSH32(0x15827Au); sub_00028443(ctx, base);
	// 0015827A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015827B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158270, __imp__sub_00158270)

X86_FUNC(__imp__sub_00158280) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158280 push 0x15B7D0
	{ uint32_t v = (uint32_t)(0x15B7D0u); X86_PUSH32(v); }
	// 00158285 call 0x00028443
	X86_PUSH32(0x15828Au); sub_00028443(ctx, base);
	// 0015828A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015828B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158280, __imp__sub_00158280)

X86_FUNC(__imp__sub_00158290) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158290 push 0x15B7E0
	{ uint32_t v = (uint32_t)(0x15B7E0u); X86_PUSH32(v); }
	// 00158295 call 0x00028443
	X86_PUSH32(0x15829Au); sub_00028443(ctx, base);
	// 0015829A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015829B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158290, __imp__sub_00158290)

X86_FUNC(__imp__sub_001582A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001582A0 fld [0x001F871C]
	{ uint32_t ea = (uint32_t)(0x1F871Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001582A6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001582A8 fstp [0x00297CA0]
	{ uint32_t ea = (uint32_t)(0x297CA0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001582AE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001582A0, __imp__sub_001582A0)

X86_FUNC(__imp__sub_001582B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001582B0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001582B6 fdiv [0x001F871C]
	{ uint32_t ea = (uint32_t)(0x1F871Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001582BC fstp [0x00297C98]
	{ uint32_t ea = (uint32_t)(0x297C98u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001582C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001582B0, __imp__sub_001582B0)

X86_FUNC(__imp__sub_001582D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001582D0 fld [0x001F871C]
	{ uint32_t ea = (uint32_t)(0x1F871Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001582D6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001582DC fstp [0x00297C9C]
	{ uint32_t ea = (uint32_t)(0x297C9Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001582E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001582D0, __imp__sub_001582D0)

X86_FUNC(__imp__sub_001582F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001582F0 fld [0x001F871C]
	{ uint32_t ea = (uint32_t)(0x1F871Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001582F6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001582FC fstp [0x00297C94]
	{ uint32_t ea = (uint32_t)(0x297C94u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158302 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001582F0, __imp__sub_001582F0)

X86_FUNC(__imp__sub_00158310) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158310 fld [0x001F8710]
	{ uint32_t ea = (uint32_t)(0x1F8710u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158316 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158318 fstp [0x00297C90]
	{ uint32_t ea = (uint32_t)(0x297C90u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015831E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158310, __imp__sub_00158310)

X86_FUNC(__imp__sub_00158320) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158320 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158326 fdiv [0x001F8710]
	{ uint32_t ea = (uint32_t)(0x1F8710u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015832C fstp [0x00297C88]
	{ uint32_t ea = (uint32_t)(0x297C88u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158332 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158320, __imp__sub_00158320)

X86_FUNC(__imp__sub_00158340) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158340 fld [0x001F8710]
	{ uint32_t ea = (uint32_t)(0x1F8710u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158346 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015834C fstp [0x00297C8C]
	{ uint32_t ea = (uint32_t)(0x297C8Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158352 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158340, __imp__sub_00158340)

X86_FUNC(__imp__sub_00158360) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158360 fld [0x001F8710]
	{ uint32_t ea = (uint32_t)(0x1F8710u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158366 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015836C fstp [0x00297C84]
	{ uint32_t ea = (uint32_t)(0x297C84u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158372 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158360, __imp__sub_00158360)

X86_FUNC(__imp__sub_00158380) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158380 fld [0x001F8704]
	{ uint32_t ea = (uint32_t)(0x1F8704u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158386 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158388 fstp [0x00297C80]
	{ uint32_t ea = (uint32_t)(0x297C80u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015838E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158380, __imp__sub_00158380)

X86_FUNC(__imp__sub_00158390) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158390 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158396 fdiv [0x001F8704]
	{ uint32_t ea = (uint32_t)(0x1F8704u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015839C fstp [0x00297C74]
	{ uint32_t ea = (uint32_t)(0x297C74u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001583A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158390, __imp__sub_00158390)

X86_FUNC(__imp__sub_001583B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001583B0 fld [0x001F8704]
	{ uint32_t ea = (uint32_t)(0x1F8704u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001583B6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001583BC fstp [0x00297C78]
	{ uint32_t ea = (uint32_t)(0x297C78u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001583C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001583B0, __imp__sub_001583B0)

X86_FUNC(__imp__sub_001583D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001583D0 fld [0x001F8704]
	{ uint32_t ea = (uint32_t)(0x1F8704u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001583D6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001583DC fstp [0x00297C70]
	{ uint32_t ea = (uint32_t)(0x297C70u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001583E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001583D0, __imp__sub_001583D0)

X86_FUNC(__imp__sub_001583F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001583F0 push 0x15B7F0
	{ uint32_t v = (uint32_t)(0x15B7F0u); X86_PUSH32(v); }
	// 001583F5 call 0x00028443
	X86_PUSH32(0x1583FAu); sub_00028443(ctx, base);
	// 001583FA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001583FB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001583F0, __imp__sub_001583F0)

X86_FUNC(__imp__sub_00158400) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158400 mov dword ptr [0x00297C7C], 0x4422F983
	{ uint32_t ea = (uint32_t)(0x297C7Cu); X86_MEM32(ea) = (uint32_t)(0x4422F983u); }
	// 0015840A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158400, __imp__sub_00158400)

X86_FUNC(__imp__sub_00158410) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158410 fld [0x001F86F8]
	{ uint32_t ea = (uint32_t)(0x1F86F8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158416 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158418 fstp [0x00297C48]
	{ uint32_t ea = (uint32_t)(0x297C48u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015841E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158410, __imp__sub_00158410)

X86_FUNC(__imp__sub_00158420) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158420 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158426 fdiv [0x001F86F8]
	{ uint32_t ea = (uint32_t)(0x1F86F8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015842C fstp [0x00297C34]
	{ uint32_t ea = (uint32_t)(0x297C34u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158432 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158420, __imp__sub_00158420)

X86_FUNC(__imp__sub_00158440) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158440 fld [0x001F86F8]
	{ uint32_t ea = (uint32_t)(0x1F86F8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158446 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015844C fstp [0x00297C44]
	{ uint32_t ea = (uint32_t)(0x297C44u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158452 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158440, __imp__sub_00158440)

X86_FUNC(__imp__sub_00158460) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158460 fld [0x001F86F8]
	{ uint32_t ea = (uint32_t)(0x1F86F8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158466 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015846C fstp [0x00297C30]
	{ uint32_t ea = (uint32_t)(0x297C30u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158472 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158460, __imp__sub_00158460)

X86_FUNC(__imp__sub_00158480) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158480 fld [0x001F86E8]
	{ uint32_t ea = (uint32_t)(0x1F86E8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158486 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158488 fstp [0x00297C2C]
	{ uint32_t ea = (uint32_t)(0x297C2Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015848E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158480, __imp__sub_00158480)

X86_FUNC(__imp__sub_00158490) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158490 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158496 fdiv [0x001F86E8]
	{ uint32_t ea = (uint32_t)(0x1F86E8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015849C fstp [0x00297C24]
	{ uint32_t ea = (uint32_t)(0x297C24u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001584A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158490, __imp__sub_00158490)

X86_FUNC(__imp__sub_001584B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001584B0 fld [0x001F86E8]
	{ uint32_t ea = (uint32_t)(0x1F86E8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001584B6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001584BC fstp [0x00297C28]
	{ uint32_t ea = (uint32_t)(0x297C28u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001584C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001584B0, __imp__sub_001584B0)

X86_FUNC(__imp__sub_001584D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001584D0 fld [0x001F86E8]
	{ uint32_t ea = (uint32_t)(0x1F86E8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001584D6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001584DC fstp [0x00297C20]
	{ uint32_t ea = (uint32_t)(0x297C20u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001584E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001584D0, __imp__sub_001584D0)

X86_FUNC(__imp__sub_001584F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001584F0 fld [0x001F86DC]
	{ uint32_t ea = (uint32_t)(0x1F86DCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001584F6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001584F8 fstp [0x00297C1C]
	{ uint32_t ea = (uint32_t)(0x297C1Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001584FE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001584F0, __imp__sub_001584F0)

X86_FUNC(__imp__sub_00158500) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158500 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158506 fdiv [0x001F86DC]
	{ uint32_t ea = (uint32_t)(0x1F86DCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015850C fstp [0x00297C14]
	{ uint32_t ea = (uint32_t)(0x297C14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158512 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158500, __imp__sub_00158500)

X86_FUNC(__imp__sub_00158520) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158520 fld [0x001F86DC]
	{ uint32_t ea = (uint32_t)(0x1F86DCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158526 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015852C fstp [0x00297C18]
	{ uint32_t ea = (uint32_t)(0x297C18u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158532 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158520, __imp__sub_00158520)

X86_FUNC(__imp__sub_00158540) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158540 fld [0x001F86DC]
	{ uint32_t ea = (uint32_t)(0x1F86DCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158546 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015854C fstp [0x00297C10]
	{ uint32_t ea = (uint32_t)(0x297C10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158552 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158540, __imp__sub_00158540)

X86_FUNC(__imp__sub_00158560) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158560 fld [0x001F86B0]
	{ uint32_t ea = (uint32_t)(0x1F86B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158566 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158568 fstp [0x00297C0C]
	{ uint32_t ea = (uint32_t)(0x297C0Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015856E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158560, __imp__sub_00158560)

X86_FUNC(__imp__sub_00158570) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158570 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158576 fdiv [0x001F86B0]
	{ uint32_t ea = (uint32_t)(0x1F86B0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015857C fstp [0x00297C04]
	{ uint32_t ea = (uint32_t)(0x297C04u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158582 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158570, __imp__sub_00158570)

X86_FUNC(__imp__sub_00158590) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158590 fld [0x001F86B0]
	{ uint32_t ea = (uint32_t)(0x1F86B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158596 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015859C fstp [0x00297C08]
	{ uint32_t ea = (uint32_t)(0x297C08u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001585A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158590, __imp__sub_00158590)

X86_FUNC(__imp__sub_001585B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001585B0 fld [0x001F86B0]
	{ uint32_t ea = (uint32_t)(0x1F86B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001585B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001585BC fstp [0x00297C00]
	{ uint32_t ea = (uint32_t)(0x297C00u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001585C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001585B0, __imp__sub_001585B0)

X86_FUNC(__imp__sub_001585D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001585D0 fld [0x001F86A0]
	{ uint32_t ea = (uint32_t)(0x1F86A0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001585D6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001585D8 fstp [0x00297BFC]
	{ uint32_t ea = (uint32_t)(0x297BFCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001585DE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001585D0, __imp__sub_001585D0)

X86_FUNC(__imp__sub_001585E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001585E0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001585E6 fdiv [0x001F86A0]
	{ uint32_t ea = (uint32_t)(0x1F86A0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001585EC fstp [0x00297BF0]
	{ uint32_t ea = (uint32_t)(0x297BF0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001585F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001585E0, __imp__sub_001585E0)

X86_FUNC(__imp__sub_00158600) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158600 fld [0x001F86A0]
	{ uint32_t ea = (uint32_t)(0x1F86A0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158606 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015860C fstp [0x00297BF4]
	{ uint32_t ea = (uint32_t)(0x297BF4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158612 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158600, __imp__sub_00158600)

X86_FUNC(__imp__sub_00158620) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158620 fld [0x001F86A0]
	{ uint32_t ea = (uint32_t)(0x1F86A0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158626 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015862C fstp [0x00297BEC]
	{ uint32_t ea = (uint32_t)(0x297BECu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158632 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158620, __imp__sub_00158620)

X86_FUNC(__imp__sub_00158640) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158640 mov eax, [0x001F86AC]
	{ uint32_t ea = (uint32_t)(0x1F86ACu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00158645 mov [0x00297BF8], eax
	{ uint32_t ea = (uint32_t)(0x297BF8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015864A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158640, __imp__sub_00158640)

X86_FUNC(__imp__sub_00158650) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158650 fld [0x001F8694]
	{ uint32_t ea = (uint32_t)(0x1F8694u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158656 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158658 fstp [0x00297BE8]
	{ uint32_t ea = (uint32_t)(0x297BE8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015865E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158650, __imp__sub_00158650)

X86_FUNC(__imp__sub_00158660) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158660 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158666 fdiv [0x001F8694]
	{ uint32_t ea = (uint32_t)(0x1F8694u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015866C fstp [0x00297BE0]
	{ uint32_t ea = (uint32_t)(0x297BE0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158672 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158660, __imp__sub_00158660)

X86_FUNC(__imp__sub_00158680) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158680 fld [0x001F8694]
	{ uint32_t ea = (uint32_t)(0x1F8694u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158686 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015868C fstp [0x00297BE4]
	{ uint32_t ea = (uint32_t)(0x297BE4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158692 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158680, __imp__sub_00158680)

X86_FUNC(__imp__sub_001586A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001586A0 fld [0x001F8694]
	{ uint32_t ea = (uint32_t)(0x1F8694u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001586A6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001586AC fstp [0x00297BDC]
	{ uint32_t ea = (uint32_t)(0x297BDCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001586B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001586A0, __imp__sub_001586A0)

X86_FUNC(__imp__sub_001586C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001586C0 fld [0x001F8688]
	{ uint32_t ea = (uint32_t)(0x1F8688u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001586C6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001586C8 fstp [0x00297BD8]
	{ uint32_t ea = (uint32_t)(0x297BD8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001586CE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001586C0, __imp__sub_001586C0)

X86_FUNC(__imp__sub_001586D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001586D0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001586D6 fdiv [0x001F8688]
	{ uint32_t ea = (uint32_t)(0x1F8688u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001586DC fstp [0x00297BD0]
	{ uint32_t ea = (uint32_t)(0x297BD0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001586E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001586D0, __imp__sub_001586D0)

X86_FUNC(__imp__sub_001586F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001586F0 fld [0x001F8688]
	{ uint32_t ea = (uint32_t)(0x1F8688u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001586F6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001586FC fstp [0x00297BD4]
	{ uint32_t ea = (uint32_t)(0x297BD4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158702 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001586F0, __imp__sub_001586F0)

X86_FUNC(__imp__sub_00158710) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158710 fld [0x001F8688]
	{ uint32_t ea = (uint32_t)(0x1F8688u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158716 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015871C fstp [0x00297BCC]
	{ uint32_t ea = (uint32_t)(0x297BCCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158722 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158710, __imp__sub_00158710)

X86_FUNC(__imp__sub_00158730) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158730 fld [0x001F867C]
	{ uint32_t ea = (uint32_t)(0x1F867Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158736 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158738 fstp [0x00297BB0]
	{ uint32_t ea = (uint32_t)(0x297BB0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015873E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158730, __imp__sub_00158730)

X86_FUNC(__imp__sub_00158740) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158740 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158746 fdiv [0x001F867C]
	{ uint32_t ea = (uint32_t)(0x1F867Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015874C fstp [0x00297BA8]
	{ uint32_t ea = (uint32_t)(0x297BA8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158752 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158740, __imp__sub_00158740)

X86_FUNC(__imp__sub_00158760) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158760 fld [0x001F867C]
	{ uint32_t ea = (uint32_t)(0x1F867Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158766 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015876C fstp [0x00297BAC]
	{ uint32_t ea = (uint32_t)(0x297BACu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158772 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158760, __imp__sub_00158760)

X86_FUNC(__imp__sub_00158780) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158780 fld [0x001F867C]
	{ uint32_t ea = (uint32_t)(0x1F867Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158786 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015878C fstp [0x00297BA4]
	{ uint32_t ea = (uint32_t)(0x297BA4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158792 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158780, __imp__sub_00158780)

X86_FUNC(__imp__sub_001587A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001587A0 fld [0x001F8670]
	{ uint32_t ea = (uint32_t)(0x1F8670u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001587A6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001587A8 fstp [0x00297BA0]
	{ uint32_t ea = (uint32_t)(0x297BA0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001587AE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001587A0, __imp__sub_001587A0)

X86_FUNC(__imp__sub_001587B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001587B0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001587B6 fdiv [0x001F8670]
	{ uint32_t ea = (uint32_t)(0x1F8670u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001587BC fstp [0x00297B98]
	{ uint32_t ea = (uint32_t)(0x297B98u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001587C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001587B0, __imp__sub_001587B0)

X86_FUNC(__imp__sub_001587D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001587D0 fld [0x001F8670]
	{ uint32_t ea = (uint32_t)(0x1F8670u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001587D6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001587DC fstp [0x00297B9C]
	{ uint32_t ea = (uint32_t)(0x297B9Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001587E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001587D0, __imp__sub_001587D0)

X86_FUNC(__imp__sub_001587F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001587F0 fld [0x001F8670]
	{ uint32_t ea = (uint32_t)(0x1F8670u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001587F6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001587FC fstp [0x00297B94]
	{ uint32_t ea = (uint32_t)(0x297B94u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158802 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001587F0, __imp__sub_001587F0)

X86_FUNC(__imp__sub_00158810) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158810 fld [0x001F8664]
	{ uint32_t ea = (uint32_t)(0x1F8664u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158816 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158818 fstp [0x00297B90]
	{ uint32_t ea = (uint32_t)(0x297B90u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015881E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158810, __imp__sub_00158810)

X86_FUNC(__imp__sub_00158820) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158820 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158826 fdiv [0x001F8664]
	{ uint32_t ea = (uint32_t)(0x1F8664u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015882C fstp [0x00297B88]
	{ uint32_t ea = (uint32_t)(0x297B88u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158832 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158820, __imp__sub_00158820)

X86_FUNC(__imp__sub_00158840) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158840 fld [0x001F8664]
	{ uint32_t ea = (uint32_t)(0x1F8664u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158846 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015884C fstp [0x00297B8C]
	{ uint32_t ea = (uint32_t)(0x297B8Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158852 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158840, __imp__sub_00158840)

X86_FUNC(__imp__sub_00158860) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158860 fld [0x001F8664]
	{ uint32_t ea = (uint32_t)(0x1F8664u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158866 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015886C fstp [0x00297B84]
	{ uint32_t ea = (uint32_t)(0x297B84u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158872 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158860, __imp__sub_00158860)

X86_FUNC(__imp__sub_00158880) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158880 fld [0x001F8658]
	{ uint32_t ea = (uint32_t)(0x1F8658u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158886 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158888 fstp [0x00297B80]
	{ uint32_t ea = (uint32_t)(0x297B80u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015888E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158880, __imp__sub_00158880)

X86_FUNC(__imp__sub_00158890) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158890 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158896 fdiv [0x001F8658]
	{ uint32_t ea = (uint32_t)(0x1F8658u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015889C fstp [0x00297B78]
	{ uint32_t ea = (uint32_t)(0x297B78u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001588A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158890, __imp__sub_00158890)

X86_FUNC(__imp__sub_001588B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001588B0 fld [0x001F8658]
	{ uint32_t ea = (uint32_t)(0x1F8658u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001588B6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001588BC fstp [0x00297B7C]
	{ uint32_t ea = (uint32_t)(0x297B7Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001588C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001588B0, __imp__sub_001588B0)

X86_FUNC(__imp__sub_001588D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001588D0 fld [0x001F8658]
	{ uint32_t ea = (uint32_t)(0x1F8658u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001588D6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001588DC fstp [0x00297B74]
	{ uint32_t ea = (uint32_t)(0x297B74u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001588E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001588D0, __imp__sub_001588D0)

X86_FUNC(__imp__sub_001588F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001588F0 fld [0x001F8640]
	{ uint32_t ea = (uint32_t)(0x1F8640u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001588F6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001588F8 fstp [0x00297B70]
	{ uint32_t ea = (uint32_t)(0x297B70u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001588FE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001588F0, __imp__sub_001588F0)

X86_FUNC(__imp__sub_00158900) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158900 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158906 fdiv [0x001F8640]
	{ uint32_t ea = (uint32_t)(0x1F8640u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015890C fstp [0x00297B68]
	{ uint32_t ea = (uint32_t)(0x297B68u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158912 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158900, __imp__sub_00158900)

X86_FUNC(__imp__sub_00158920) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158920 fld [0x001F8640]
	{ uint32_t ea = (uint32_t)(0x1F8640u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158926 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015892C fstp [0x00297B6C]
	{ uint32_t ea = (uint32_t)(0x297B6Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158932 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158920, __imp__sub_00158920)

X86_FUNC(__imp__sub_00158940) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158940 fld [0x001F8640]
	{ uint32_t ea = (uint32_t)(0x1F8640u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158946 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015894C fstp [0x00297B64]
	{ uint32_t ea = (uint32_t)(0x297B64u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158952 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158940, __imp__sub_00158940)

X86_FUNC(__imp__sub_00158960) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158960 fld [0x001F8630]
	{ uint32_t ea = (uint32_t)(0x1F8630u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158966 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158968 fstp [0x00297B60]
	{ uint32_t ea = (uint32_t)(0x297B60u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015896E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158960, __imp__sub_00158960)

X86_FUNC(__imp__sub_00158970) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158970 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158976 fdiv [0x001F8630]
	{ uint32_t ea = (uint32_t)(0x1F8630u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015897C fstp [0x00297B58]
	{ uint32_t ea = (uint32_t)(0x297B58u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158982 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158970, __imp__sub_00158970)

X86_FUNC(__imp__sub_00158990) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158990 fld [0x001F8630]
	{ uint32_t ea = (uint32_t)(0x1F8630u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158996 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015899C fstp [0x00297B5C]
	{ uint32_t ea = (uint32_t)(0x297B5Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001589A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158990, __imp__sub_00158990)

X86_FUNC(__imp__sub_001589B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001589B0 fld [0x001F8630]
	{ uint32_t ea = (uint32_t)(0x1F8630u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001589B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001589BC fstp [0x00297B54]
	{ uint32_t ea = (uint32_t)(0x297B54u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001589C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001589B0, __imp__sub_001589B0)

X86_FUNC(__imp__sub_001589D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001589D0 fld [0x001F8600]
	{ uint32_t ea = (uint32_t)(0x1F8600u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001589D6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001589D8 fstp [0x00297B50]
	{ uint32_t ea = (uint32_t)(0x297B50u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001589DE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001589D0, __imp__sub_001589D0)

X86_FUNC(__imp__sub_001589E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001589E0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001589E6 fdiv [0x001F8600]
	{ uint32_t ea = (uint32_t)(0x1F8600u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001589EC fstp [0x00297B44]
	{ uint32_t ea = (uint32_t)(0x297B44u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001589F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001589E0, __imp__sub_001589E0)

X86_FUNC(__imp__sub_00158A00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158A00 fld [0x001F8600]
	{ uint32_t ea = (uint32_t)(0x1F8600u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158A06 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158A0C fstp [0x00297B48]
	{ uint32_t ea = (uint32_t)(0x297B48u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158A12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158A00, __imp__sub_00158A00)

X86_FUNC(__imp__sub_00158A20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158A20 fld [0x001F8600]
	{ uint32_t ea = (uint32_t)(0x1F8600u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158A26 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158A2C fstp [0x00297B40]
	{ uint32_t ea = (uint32_t)(0x297B40u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158A32 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158A20, __imp__sub_00158A20)

X86_FUNC(__imp__sub_00158A40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158A40 mov eax, [0x001F860C]
	{ uint32_t ea = (uint32_t)(0x1F860Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00158A45 mov [0x00297B4C], eax
	{ uint32_t ea = (uint32_t)(0x297B4Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00158A4A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158A40, __imp__sub_00158A40)

X86_FUNC(__imp__sub_00158A50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158A50 fld [0x001F85F4]
	{ uint32_t ea = (uint32_t)(0x1F85F4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158A56 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158A58 fstp [0x00297B3C]
	{ uint32_t ea = (uint32_t)(0x297B3Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158A5E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158A50, __imp__sub_00158A50)

X86_FUNC(__imp__sub_00158A60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158A60 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158A66 fdiv [0x001F85F4]
	{ uint32_t ea = (uint32_t)(0x1F85F4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00158A6C fstp [0x00297B34]
	{ uint32_t ea = (uint32_t)(0x297B34u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158A72 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158A60, __imp__sub_00158A60)

X86_FUNC(__imp__sub_00158A80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158A80 fld [0x001F85F4]
	{ uint32_t ea = (uint32_t)(0x1F85F4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158A86 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158A8C fstp [0x00297B38]
	{ uint32_t ea = (uint32_t)(0x297B38u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158A92 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158A80, __imp__sub_00158A80)

X86_FUNC(__imp__sub_00158AA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158AA0 fld [0x001F85F4]
	{ uint32_t ea = (uint32_t)(0x1F85F4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158AA6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158AAC fstp [0x00297B30]
	{ uint32_t ea = (uint32_t)(0x297B30u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158AB2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158AA0, __imp__sub_00158AA0)

X86_FUNC(__imp__sub_00158AC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158AC0 fld [0x001F85D4]
	{ uint32_t ea = (uint32_t)(0x1F85D4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158AC6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158AC8 fstp [0x00297B2C]
	{ uint32_t ea = (uint32_t)(0x297B2Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158ACE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158AC0, __imp__sub_00158AC0)

X86_FUNC(__imp__sub_00158AD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158AD0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158AD6 fdiv [0x001F85D4]
	{ uint32_t ea = (uint32_t)(0x1F85D4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00158ADC fstp [0x00297B24]
	{ uint32_t ea = (uint32_t)(0x297B24u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158AE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158AD0, __imp__sub_00158AD0)

X86_FUNC(__imp__sub_00158AF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158AF0 fld [0x001F85D4]
	{ uint32_t ea = (uint32_t)(0x1F85D4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158AF6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158AFC fstp [0x00297B28]
	{ uint32_t ea = (uint32_t)(0x297B28u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158B02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158AF0, __imp__sub_00158AF0)

X86_FUNC(__imp__sub_00158B10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158B10 fld [0x001F85D4]
	{ uint32_t ea = (uint32_t)(0x1F85D4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158B16 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158B1C fstp [0x00297B20]
	{ uint32_t ea = (uint32_t)(0x297B20u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158B22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158B10, __imp__sub_00158B10)

X86_FUNC(__imp__sub_00158B30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158B30 fld [0x001F85C8]
	{ uint32_t ea = (uint32_t)(0x1F85C8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158B36 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158B38 fstp [0x00297B1C]
	{ uint32_t ea = (uint32_t)(0x297B1Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158B3E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158B30, __imp__sub_00158B30)

X86_FUNC(__imp__sub_00158B40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158B40 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158B46 fdiv [0x001F85C8]
	{ uint32_t ea = (uint32_t)(0x1F85C8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00158B4C fstp [0x00297B14]
	{ uint32_t ea = (uint32_t)(0x297B14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158B52 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158B40, __imp__sub_00158B40)

X86_FUNC(__imp__sub_00158B60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158B60 fld [0x001F85C8]
	{ uint32_t ea = (uint32_t)(0x1F85C8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158B66 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158B6C fstp [0x00297B18]
	{ uint32_t ea = (uint32_t)(0x297B18u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158B72 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158B60, __imp__sub_00158B60)

X86_FUNC(__imp__sub_00158B80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158B80 fld [0x001F85C8]
	{ uint32_t ea = (uint32_t)(0x1F85C8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158B86 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158B8C fstp [0x00297B10]
	{ uint32_t ea = (uint32_t)(0x297B10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158B92 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158B80, __imp__sub_00158B80)

X86_FUNC(__imp__sub_00158BA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158BA0 push 0x15B800
	{ uint32_t v = (uint32_t)(0x15B800u); X86_PUSH32(v); }
	// 00158BA5 call 0x00028443
	X86_PUSH32(0x158BAAu); sub_00028443(ctx, base);
	// 00158BAA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00158BAB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158BA0, __imp__sub_00158BA0)

X86_FUNC(__imp__sub_00158BB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158BB0 fld [0x001F85BC]
	{ uint32_t ea = (uint32_t)(0x1F85BCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158BB6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158BB8 fstp [0x00297B00]
	{ uint32_t ea = (uint32_t)(0x297B00u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158BBE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158BB0, __imp__sub_00158BB0)

X86_FUNC(__imp__sub_00158BC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158BC0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158BC6 fdiv [0x001F85BC]
	{ uint32_t ea = (uint32_t)(0x1F85BCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00158BCC fstp [0x00297AD4]
	{ uint32_t ea = (uint32_t)(0x297AD4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158BD2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158BC0, __imp__sub_00158BC0)

X86_FUNC(__imp__sub_00158BE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158BE0 fld [0x001F85BC]
	{ uint32_t ea = (uint32_t)(0x1F85BCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158BE6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158BEC fstp [0x00297AFC]
	{ uint32_t ea = (uint32_t)(0x297AFCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158BF2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158BE0, __imp__sub_00158BE0)

X86_FUNC(__imp__sub_00158C00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158C00 fld [0x001F85BC]
	{ uint32_t ea = (uint32_t)(0x1F85BCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158C06 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158C0C fstp [0x00297AD0]
	{ uint32_t ea = (uint32_t)(0x297AD0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158C12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158C00, __imp__sub_00158C00)

X86_FUNC(__imp__sub_00158C20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158C20 push 0x15B810
	{ uint32_t v = (uint32_t)(0x15B810u); X86_PUSH32(v); }
	// 00158C25 call 0x00028443
	X86_PUSH32(0x158C2Au); sub_00028443(ctx, base);
	// 00158C2A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00158C2B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158C20, __imp__sub_00158C20)

X86_FUNC(__imp__sub_00158C30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158C30 push 0x15B820
	{ uint32_t v = (uint32_t)(0x15B820u); X86_PUSH32(v); }
	// 00158C35 call 0x00028443
	X86_PUSH32(0x158C3Au); sub_00028443(ctx, base);
	// 00158C3A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00158C3B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158C30, __imp__sub_00158C30)

X86_FUNC(__imp__sub_00158C40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158C40 fld [0x001F85B0]
	{ uint32_t ea = (uint32_t)(0x1F85B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158C46 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158C48 fstp [0x00297ACC]
	{ uint32_t ea = (uint32_t)(0x297ACCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158C4E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158C40, __imp__sub_00158C40)

X86_FUNC(__imp__sub_00158C50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158C50 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158C56 fdiv [0x001F85B0]
	{ uint32_t ea = (uint32_t)(0x1F85B0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00158C5C fstp [0x00297AC4]
	{ uint32_t ea = (uint32_t)(0x297AC4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158C62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158C50, __imp__sub_00158C50)

X86_FUNC(__imp__sub_00158C70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158C70 fld [0x001F85B0]
	{ uint32_t ea = (uint32_t)(0x1F85B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158C76 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158C7C fstp [0x00297AC8]
	{ uint32_t ea = (uint32_t)(0x297AC8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158C82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158C70, __imp__sub_00158C70)

X86_FUNC(__imp__sub_00158C90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158C90 fld [0x001F85B0]
	{ uint32_t ea = (uint32_t)(0x1F85B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158C96 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158C9C fstp [0x00297AC0]
	{ uint32_t ea = (uint32_t)(0x297AC0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158CA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158C90, __imp__sub_00158C90)

X86_FUNC(__imp__sub_00158CB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158CB0 fld [0x001F85A4]
	{ uint32_t ea = (uint32_t)(0x1F85A4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158CB6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158CB8 fstp [0x00297AB8]
	{ uint32_t ea = (uint32_t)(0x297AB8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158CBE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158CB0, __imp__sub_00158CB0)

X86_FUNC(__imp__sub_00158CC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158CC0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158CC6 fdiv [0x001F85A4]
	{ uint32_t ea = (uint32_t)(0x1F85A4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00158CCC fstp [0x00297AA8]
	{ uint32_t ea = (uint32_t)(0x297AA8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158CD2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158CC0, __imp__sub_00158CC0)

X86_FUNC(__imp__sub_00158CE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158CE0 fld [0x001F85A4]
	{ uint32_t ea = (uint32_t)(0x1F85A4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158CE6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158CEC fstp [0x00297AB0]
	{ uint32_t ea = (uint32_t)(0x297AB0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158CF2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158CE0, __imp__sub_00158CE0)

X86_FUNC(__imp__sub_00158D00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158D00 fld [0x001F85A4]
	{ uint32_t ea = (uint32_t)(0x1F85A4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158D06 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158D0C fstp [0x00297AA4]
	{ uint32_t ea = (uint32_t)(0x297AA4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158D12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158D00, __imp__sub_00158D00)

X86_FUNC(__imp__sub_00158D20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158D20 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00158D21 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00158D23 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00158D25 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00158D2A push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00158D2F mov esi, 0x297AB4
	{ ctx.esi = (uint32_t)(0x297AB4u); }
	// 00158D34 call 0x000118E0
	X86_PUSH32(0x158D39u); sub_000118E0(ctx, base);
	// 00158D39 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00158D3A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158D20, __imp__sub_00158D20)

X86_FUNC(__imp__sub_00158D40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158D40 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00158D41 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00158D43 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00158D48 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00158D4A push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00158D4F mov esi, 0x297AAC
	{ ctx.esi = (uint32_t)(0x297AACu); }
	// 00158D54 call 0x000118E0
	X86_PUSH32(0x158D59u); sub_000118E0(ctx, base);
	// 00158D59 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00158D5A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158D40, __imp__sub_00158D40)

X86_FUNC(__imp__sub_00158D60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158D60 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00158D61 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00158D66 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00158D68 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00158D6A push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00158D6F mov esi, 0x297ABC
	{ ctx.esi = (uint32_t)(0x297ABCu); }
	// 00158D74 call 0x000118E0
	X86_PUSH32(0x158D79u); sub_000118E0(ctx, base);
	// 00158D79 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00158D7A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158D60, __imp__sub_00158D60)

X86_FUNC(__imp__sub_00158D80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158D80 fld [0x001F8598]
	{ uint32_t ea = (uint32_t)(0x1F8598u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158D86 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158D88 fstp [0x00297AA0]
	{ uint32_t ea = (uint32_t)(0x297AA0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158D8E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158D80, __imp__sub_00158D80)

X86_FUNC(__imp__sub_00158D90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158D90 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158D96 fdiv [0x001F8598]
	{ uint32_t ea = (uint32_t)(0x1F8598u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00158D9C fstp [0x00297A98]
	{ uint32_t ea = (uint32_t)(0x297A98u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158DA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158D90, __imp__sub_00158D90)

X86_FUNC(__imp__sub_00158DB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158DB0 fld [0x001F8598]
	{ uint32_t ea = (uint32_t)(0x1F8598u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158DB6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158DBC fstp [0x00297A9C]
	{ uint32_t ea = (uint32_t)(0x297A9Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158DC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158DB0, __imp__sub_00158DB0)

X86_FUNC(__imp__sub_00158DD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158DD0 fld [0x001F8598]
	{ uint32_t ea = (uint32_t)(0x1F8598u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158DD6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158DDC fstp [0x00297A94]
	{ uint32_t ea = (uint32_t)(0x297A94u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158DE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158DD0, __imp__sub_00158DD0)

X86_FUNC(__imp__sub_00158DF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158DF0 fld [0x001F858C]
	{ uint32_t ea = (uint32_t)(0x1F858Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158DF6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158DF8 fstp [0x00297A90]
	{ uint32_t ea = (uint32_t)(0x297A90u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158DFE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158DF0, __imp__sub_00158DF0)

X86_FUNC(__imp__sub_00158E00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158E00 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158E06 fdiv [0x001F858C]
	{ uint32_t ea = (uint32_t)(0x1F858Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00158E0C fstp [0x00297A88]
	{ uint32_t ea = (uint32_t)(0x297A88u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158E12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158E00, __imp__sub_00158E00)

X86_FUNC(__imp__sub_00158E20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158E20 fld [0x001F858C]
	{ uint32_t ea = (uint32_t)(0x1F858Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158E26 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158E2C fstp [0x00297A8C]
	{ uint32_t ea = (uint32_t)(0x297A8Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158E32 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158E20, __imp__sub_00158E20)

X86_FUNC(__imp__sub_00158E40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158E40 fld [0x001F858C]
	{ uint32_t ea = (uint32_t)(0x1F858Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158E46 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158E4C fstp [0x00297A84]
	{ uint32_t ea = (uint32_t)(0x297A84u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158E52 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158E40, __imp__sub_00158E40)

X86_FUNC(__imp__sub_00158E60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158E60 fld [0x001F8580]
	{ uint32_t ea = (uint32_t)(0x1F8580u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158E66 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158E68 fstp [0x00297A80]
	{ uint32_t ea = (uint32_t)(0x297A80u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158E6E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158E60, __imp__sub_00158E60)

X86_FUNC(__imp__sub_00158E70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158E70 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158E76 fdiv [0x001F8580]
	{ uint32_t ea = (uint32_t)(0x1F8580u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00158E7C fstp [0x00297A78]
	{ uint32_t ea = (uint32_t)(0x297A78u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158E82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158E70, __imp__sub_00158E70)

X86_FUNC(__imp__sub_00158E90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158E90 fld [0x001F8580]
	{ uint32_t ea = (uint32_t)(0x1F8580u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158E96 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158E9C fstp [0x00297A7C]
	{ uint32_t ea = (uint32_t)(0x297A7Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158EA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158E90, __imp__sub_00158E90)

X86_FUNC(__imp__sub_00158EB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158EB0 fld [0x001F8580]
	{ uint32_t ea = (uint32_t)(0x1F8580u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158EB6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158EBC fstp [0x00297A74]
	{ uint32_t ea = (uint32_t)(0x297A74u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158EC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158EB0, __imp__sub_00158EB0)

X86_FUNC(__imp__sub_00158ED0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158ED0 fld [0x001F8574]
	{ uint32_t ea = (uint32_t)(0x1F8574u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158ED6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158ED8 fstp [0x00297A70]
	{ uint32_t ea = (uint32_t)(0x297A70u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158EDE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158ED0, __imp__sub_00158ED0)

X86_FUNC(__imp__sub_00158EE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158EE0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158EE6 fdiv [0x001F8574]
	{ uint32_t ea = (uint32_t)(0x1F8574u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00158EEC fstp [0x00297A68]
	{ uint32_t ea = (uint32_t)(0x297A68u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158EF2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158EE0, __imp__sub_00158EE0)

X86_FUNC(__imp__sub_00158F00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158F00 fld [0x001F8574]
	{ uint32_t ea = (uint32_t)(0x1F8574u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158F06 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158F0C fstp [0x00297A6C]
	{ uint32_t ea = (uint32_t)(0x297A6Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158F12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158F00, __imp__sub_00158F00)

X86_FUNC(__imp__sub_00158F20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158F20 fld [0x001F8574]
	{ uint32_t ea = (uint32_t)(0x1F8574u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158F26 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158F2C fstp [0x00297A64]
	{ uint32_t ea = (uint32_t)(0x297A64u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158F32 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158F20, __imp__sub_00158F20)

X86_FUNC(__imp__sub_00158F40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158F40 push 0x15B830
	{ uint32_t v = (uint32_t)(0x15B830u); X86_PUSH32(v); }
	// 00158F45 call 0x00028443
	X86_PUSH32(0x158F4Au); sub_00028443(ctx, base);
	// 00158F4A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00158F4B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158F40, __imp__sub_00158F40)

X86_FUNC(__imp__sub_00158F50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158F50 fld [0x001F8568]
	{ uint32_t ea = (uint32_t)(0x1F8568u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158F56 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158F58 fstp [0x00297A60]
	{ uint32_t ea = (uint32_t)(0x297A60u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158F5E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158F50, __imp__sub_00158F50)

X86_FUNC(__imp__sub_00158F60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158F60 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158F66 fdiv [0x001F8568]
	{ uint32_t ea = (uint32_t)(0x1F8568u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00158F6C fstp [0x00297A58]
	{ uint32_t ea = (uint32_t)(0x297A58u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158F72 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158F60, __imp__sub_00158F60)

X86_FUNC(__imp__sub_00158F80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158F80 fld [0x001F8568]
	{ uint32_t ea = (uint32_t)(0x1F8568u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158F86 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158F8C fstp [0x00297A5C]
	{ uint32_t ea = (uint32_t)(0x297A5Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158F92 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158F80, __imp__sub_00158F80)

X86_FUNC(__imp__sub_00158FA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158FA0 fld [0x001F8568]
	{ uint32_t ea = (uint32_t)(0x1F8568u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158FA6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158FAC fstp [0x00297A54]
	{ uint32_t ea = (uint32_t)(0x297A54u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158FB2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158FA0, __imp__sub_00158FA0)

X86_FUNC(__imp__sub_00158FC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158FC0 fld [0x001F855C]
	{ uint32_t ea = (uint32_t)(0x1F855Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158FC6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00158FC8 fstp [0x00297A50]
	{ uint32_t ea = (uint32_t)(0x297A50u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158FCE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158FC0, __imp__sub_00158FC0)

X86_FUNC(__imp__sub_00158FD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158FD0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158FD6 fdiv [0x001F855C]
	{ uint32_t ea = (uint32_t)(0x1F855Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00158FDC fstp [0x00297A48]
	{ uint32_t ea = (uint32_t)(0x297A48u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00158FE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158FD0, __imp__sub_00158FD0)

X86_FUNC(__imp__sub_00158FF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00158FF0 fld [0x001F855C]
	{ uint32_t ea = (uint32_t)(0x1F855Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00158FF6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00158FFC fstp [0x00297A4C]
	{ uint32_t ea = (uint32_t)(0x297A4Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159002 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00158FF0, __imp__sub_00158FF0)

X86_FUNC(__imp__sub_00159010) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159010 fld [0x001F855C]
	{ uint32_t ea = (uint32_t)(0x1F855Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159016 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015901C fstp [0x00297A44]
	{ uint32_t ea = (uint32_t)(0x297A44u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159022 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159010, __imp__sub_00159010)

X86_FUNC(__imp__sub_00159030) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159030 fld [0x001F8550]
	{ uint32_t ea = (uint32_t)(0x1F8550u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159036 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159038 fstp [0x00297A40]
	{ uint32_t ea = (uint32_t)(0x297A40u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015903E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159030, __imp__sub_00159030)

X86_FUNC(__imp__sub_00159040) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159040 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159046 fdiv [0x001F8550]
	{ uint32_t ea = (uint32_t)(0x1F8550u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015904C fstp [0x00297A38]
	{ uint32_t ea = (uint32_t)(0x297A38u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159052 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159040, __imp__sub_00159040)

X86_FUNC(__imp__sub_00159060) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159060 fld [0x001F8550]
	{ uint32_t ea = (uint32_t)(0x1F8550u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159066 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015906C fstp [0x00297A3C]
	{ uint32_t ea = (uint32_t)(0x297A3Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159072 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159060, __imp__sub_00159060)

X86_FUNC(__imp__sub_00159080) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159080 fld [0x001F8550]
	{ uint32_t ea = (uint32_t)(0x1F8550u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159086 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015908C fstp [0x00297A34]
	{ uint32_t ea = (uint32_t)(0x297A34u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159092 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159080, __imp__sub_00159080)

X86_FUNC(__imp__sub_001590A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001590A0 fld [0x001F851C]
	{ uint32_t ea = (uint32_t)(0x1F851Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001590A6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001590A8 fstp [0x00297A18]
	{ uint32_t ea = (uint32_t)(0x297A18u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001590AE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001590A0, __imp__sub_001590A0)

X86_FUNC(__imp__sub_001590B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001590B0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001590B6 fdiv [0x001F851C]
	{ uint32_t ea = (uint32_t)(0x1F851Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001590BC fstp [0x00297A0C]
	{ uint32_t ea = (uint32_t)(0x297A0Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001590C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001590B0, __imp__sub_001590B0)

X86_FUNC(__imp__sub_001590D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001590D0 fld [0x001F851C]
	{ uint32_t ea = (uint32_t)(0x1F851Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001590D6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001590DC fstp [0x00297A14]
	{ uint32_t ea = (uint32_t)(0x297A14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001590E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001590D0, __imp__sub_001590D0)

X86_FUNC(__imp__sub_001590F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001590F0 fld [0x001F851C]
	{ uint32_t ea = (uint32_t)(0x1F851Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001590F6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001590FC fstp [0x00297A08]
	{ uint32_t ea = (uint32_t)(0x297A08u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159102 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001590F0, __imp__sub_001590F0)

X86_FUNC(__imp__sub_00159110) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159110 mov eax, [0x001F8528]
	{ uint32_t ea = (uint32_t)(0x1F8528u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00159115 mov [0x00297A2C], eax
	{ uint32_t ea = (uint32_t)(0x297A2Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015911A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159110, __imp__sub_00159110)

X86_FUNC(__imp__sub_00159120) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159120 fld [0x001F8528]
	{ uint32_t ea = (uint32_t)(0x1F8528u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159126 fchs
	{ X87_ST(0) = -X87_ST(0); }
	// 00159128 fstp [0x00297A10]
	{ uint32_t ea = (uint32_t)(0x297A10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015912E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159120, __imp__sub_00159120)

X86_FUNC(__imp__sub_00159130) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159130 push 0x15B850
	{ uint32_t v = (uint32_t)(0x15B850u); X86_PUSH32(v); }
	// 00159135 call 0x00028443
	X86_PUSH32(0x15913Au); sub_00028443(ctx, base);
	// 0015913A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015913B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159130, __imp__sub_00159130)

X86_FUNC(__imp__sub_00159140) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159140 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00159141 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00159143 push 0x3F000000
	{ uint32_t v = (uint32_t)(0x3F000000u); X86_PUSH32(v); }
	// 00159148 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 0015914A push 0x3F000000
	{ uint32_t v = (uint32_t)(0x3F000000u); X86_PUSH32(v); }
	// 0015914F mov esi, 0x297A28
	{ ctx.esi = (uint32_t)(0x297A28u); }
	// 00159154 call 0x000118E0
	X86_PUSH32(0x159159u); sub_000118E0(ctx, base);
	// 00159159 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 0015915A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159140, __imp__sub_00159140)

X86_FUNC(__imp__sub_00159160) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159160 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00159161 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00159163 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00159165 push 0x3F000000
	{ uint32_t v = (uint32_t)(0x3F000000u); X86_PUSH32(v); }
	// 0015916A push 0x3F000000
	{ uint32_t v = (uint32_t)(0x3F000000u); X86_PUSH32(v); }
	// 0015916F mov esi, 0x297A30
	{ ctx.esi = (uint32_t)(0x297A30u); }
	// 00159174 call 0x000118E0
	X86_PUSH32(0x159179u); sub_000118E0(ctx, base);
	// 00159179 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 0015917A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159160, __imp__sub_00159160)

X86_FUNC(__imp__sub_00159180) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159180 fld [0x001F8510]
	{ uint32_t ea = (uint32_t)(0x1F8510u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159186 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159188 fstp [0x00297A04]
	{ uint32_t ea = (uint32_t)(0x297A04u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015918E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159180, __imp__sub_00159180)

X86_FUNC(__imp__sub_00159190) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159190 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159196 fdiv [0x001F8510]
	{ uint32_t ea = (uint32_t)(0x1F8510u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015919C fstp [0x002979FC]
	{ uint32_t ea = (uint32_t)(0x2979FCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001591A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159190, __imp__sub_00159190)

X86_FUNC(__imp__sub_001591B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001591B0 fld [0x001F8510]
	{ uint32_t ea = (uint32_t)(0x1F8510u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001591B6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001591BC fstp [0x00297A00]
	{ uint32_t ea = (uint32_t)(0x297A00u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001591C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001591B0, __imp__sub_001591B0)

X86_FUNC(__imp__sub_001591D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001591D0 fld [0x001F8510]
	{ uint32_t ea = (uint32_t)(0x1F8510u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001591D6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001591DC fstp [0x002979F8]
	{ uint32_t ea = (uint32_t)(0x2979F8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001591E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001591D0, __imp__sub_001591D0)

X86_FUNC(__imp__sub_001591F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001591F0 fld [0x001F8504]
	{ uint32_t ea = (uint32_t)(0x1F8504u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001591F6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001591F8 fstp [0x002979F4]
	{ uint32_t ea = (uint32_t)(0x2979F4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001591FE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001591F0, __imp__sub_001591F0)

X86_FUNC(__imp__sub_00159200) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159200 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159206 fdiv [0x001F8504]
	{ uint32_t ea = (uint32_t)(0x1F8504u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015920C fstp [0x002979EC]
	{ uint32_t ea = (uint32_t)(0x2979ECu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159212 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159200, __imp__sub_00159200)

X86_FUNC(__imp__sub_00159220) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159220 fld [0x001F8504]
	{ uint32_t ea = (uint32_t)(0x1F8504u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159226 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015922C fstp [0x002979F0]
	{ uint32_t ea = (uint32_t)(0x2979F0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159232 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159220, __imp__sub_00159220)

X86_FUNC(__imp__sub_00159240) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159240 fld [0x001F8504]
	{ uint32_t ea = (uint32_t)(0x1F8504u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159246 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015924C fstp [0x002979E8]
	{ uint32_t ea = (uint32_t)(0x2979E8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159252 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159240, __imp__sub_00159240)

X86_FUNC(__imp__sub_00159260) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159260 push 0x15B860
	{ uint32_t v = (uint32_t)(0x15B860u); X86_PUSH32(v); }
	// 00159265 call 0x00028443
	X86_PUSH32(0x15926Au); sub_00028443(ctx, base);
	// 0015926A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015926B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159260, __imp__sub_00159260)

X86_FUNC(__imp__sub_00159270) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159270 fld [0x001F84F8]
	{ uint32_t ea = (uint32_t)(0x1F84F8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159276 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159278 fstp [0x002979E4]
	{ uint32_t ea = (uint32_t)(0x2979E4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015927E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159270, __imp__sub_00159270)

X86_FUNC(__imp__sub_00159280) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159280 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159286 fdiv [0x001F84F8]
	{ uint32_t ea = (uint32_t)(0x1F84F8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015928C fstp [0x002979DC]
	{ uint32_t ea = (uint32_t)(0x2979DCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159292 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159280, __imp__sub_00159280)

X86_FUNC(__imp__sub_001592A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001592A0 fld [0x001F84F8]
	{ uint32_t ea = (uint32_t)(0x1F84F8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001592A6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001592AC fstp [0x002979E0]
	{ uint32_t ea = (uint32_t)(0x2979E0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001592B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001592A0, __imp__sub_001592A0)

X86_FUNC(__imp__sub_001592C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001592C0 fld [0x001F84F8]
	{ uint32_t ea = (uint32_t)(0x1F84F8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001592C6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001592CC fstp [0x002979D8]
	{ uint32_t ea = (uint32_t)(0x2979D8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001592D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001592C0, __imp__sub_001592C0)

X86_FUNC(__imp__sub_001592E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001592E0 fld [0x001F84EC]
	{ uint32_t ea = (uint32_t)(0x1F84ECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001592E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001592E8 fstp [0x002979D4]
	{ uint32_t ea = (uint32_t)(0x2979D4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001592EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001592E0, __imp__sub_001592E0)

X86_FUNC(__imp__sub_001592F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001592F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001592F6 fdiv [0x001F84EC]
	{ uint32_t ea = (uint32_t)(0x1F84ECu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001592FC fstp [0x002979CC]
	{ uint32_t ea = (uint32_t)(0x2979CCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159302 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001592F0, __imp__sub_001592F0)

X86_FUNC(__imp__sub_00159310) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159310 fld [0x001F84EC]
	{ uint32_t ea = (uint32_t)(0x1F84ECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159316 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015931C fstp [0x002979D0]
	{ uint32_t ea = (uint32_t)(0x2979D0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159322 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159310, __imp__sub_00159310)

X86_FUNC(__imp__sub_00159330) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159330 fld [0x001F84EC]
	{ uint32_t ea = (uint32_t)(0x1F84ECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159336 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015933C fstp [0x002979C8]
	{ uint32_t ea = (uint32_t)(0x2979C8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159342 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159330, __imp__sub_00159330)

X86_FUNC(__imp__sub_00159350) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159350 fld [0x001F84DC]
	{ uint32_t ea = (uint32_t)(0x1F84DCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159356 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159358 fstp [0x002979C0]
	{ uint32_t ea = (uint32_t)(0x2979C0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015935E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159350, __imp__sub_00159350)

X86_FUNC(__imp__sub_00159360) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159360 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159366 fdiv [0x001F84DC]
	{ uint32_t ea = (uint32_t)(0x1F84DCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015936C fstp [0x002979B8]
	{ uint32_t ea = (uint32_t)(0x2979B8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159372 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159360, __imp__sub_00159360)

X86_FUNC(__imp__sub_00159380) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159380 fld [0x001F84DC]
	{ uint32_t ea = (uint32_t)(0x1F84DCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159386 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015938C fstp [0x002979BC]
	{ uint32_t ea = (uint32_t)(0x2979BCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159392 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159380, __imp__sub_00159380)

X86_FUNC(__imp__sub_001593A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001593A0 fld [0x001F84DC]
	{ uint32_t ea = (uint32_t)(0x1F84DCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001593A6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001593AC fstp [0x002979B4]
	{ uint32_t ea = (uint32_t)(0x2979B4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001593B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001593A0, __imp__sub_001593A0)

X86_FUNC(__imp__sub_001593C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001593C0 mov eax, [0x001F84E4]
	{ uint32_t ea = (uint32_t)(0x1F84E4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001593C5 mov [0x002979C4], eax
	{ uint32_t ea = (uint32_t)(0x2979C4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001593CA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001593C0, __imp__sub_001593C0)

X86_FUNC(__imp__sub_001593D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001593D0 fld [0x001F84D0]
	{ uint32_t ea = (uint32_t)(0x1F84D0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001593D6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001593D8 fstp [0x002979B0]
	{ uint32_t ea = (uint32_t)(0x2979B0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001593DE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001593D0, __imp__sub_001593D0)

X86_FUNC(__imp__sub_001593E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001593E0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001593E6 fdiv [0x001F84D0]
	{ uint32_t ea = (uint32_t)(0x1F84D0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001593EC fstp [0x002979A8]
	{ uint32_t ea = (uint32_t)(0x2979A8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001593F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001593E0, __imp__sub_001593E0)

X86_FUNC(__imp__sub_00159400) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159400 fld [0x001F84D0]
	{ uint32_t ea = (uint32_t)(0x1F84D0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159406 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015940C fstp [0x002979AC]
	{ uint32_t ea = (uint32_t)(0x2979ACu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159412 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159400, __imp__sub_00159400)

X86_FUNC(__imp__sub_00159420) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159420 fld [0x001F84D0]
	{ uint32_t ea = (uint32_t)(0x1F84D0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159426 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015942C fstp [0x002979A4]
	{ uint32_t ea = (uint32_t)(0x2979A4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159432 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159420, __imp__sub_00159420)

X86_FUNC(__imp__sub_00159440) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159440 fld [0x001F84C4]
	{ uint32_t ea = (uint32_t)(0x1F84C4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159446 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159448 fstp [0x002979A0]
	{ uint32_t ea = (uint32_t)(0x2979A0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015944E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159440, __imp__sub_00159440)

X86_FUNC(__imp__sub_00159450) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159450 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159456 fdiv [0x001F84C4]
	{ uint32_t ea = (uint32_t)(0x1F84C4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015945C fstp [0x00297998]
	{ uint32_t ea = (uint32_t)(0x297998u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159462 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159450, __imp__sub_00159450)

X86_FUNC(__imp__sub_00159470) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159470 fld [0x001F84C4]
	{ uint32_t ea = (uint32_t)(0x1F84C4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159476 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015947C fstp [0x0029799C]
	{ uint32_t ea = (uint32_t)(0x29799Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159482 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159470, __imp__sub_00159470)

X86_FUNC(__imp__sub_00159490) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159490 fld [0x001F84C4]
	{ uint32_t ea = (uint32_t)(0x1F84C4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159496 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015949C fstp [0x00297994]
	{ uint32_t ea = (uint32_t)(0x297994u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001594A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159490, __imp__sub_00159490)

X86_FUNC(__imp__sub_001594B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001594B0 fld [0x001F84B8]
	{ uint32_t ea = (uint32_t)(0x1F84B8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001594B6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001594B8 fstp [0x00297990]
	{ uint32_t ea = (uint32_t)(0x297990u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001594BE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001594B0, __imp__sub_001594B0)

X86_FUNC(__imp__sub_001594C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001594C0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001594C6 fdiv [0x001F84B8]
	{ uint32_t ea = (uint32_t)(0x1F84B8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001594CC fstp [0x00297988]
	{ uint32_t ea = (uint32_t)(0x297988u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001594D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001594C0, __imp__sub_001594C0)

X86_FUNC(__imp__sub_001594E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001594E0 fld [0x001F84B8]
	{ uint32_t ea = (uint32_t)(0x1F84B8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001594E6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001594EC fstp [0x0029798C]
	{ uint32_t ea = (uint32_t)(0x29798Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001594F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001594E0, __imp__sub_001594E0)

X86_FUNC(__imp__sub_00159500) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159500 fld [0x001F84B8]
	{ uint32_t ea = (uint32_t)(0x1F84B8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159506 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015950C fstp [0x00297984]
	{ uint32_t ea = (uint32_t)(0x297984u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159512 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159500, __imp__sub_00159500)

X86_FUNC(__imp__sub_00159520) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159520 fld [0x001F84AC]
	{ uint32_t ea = (uint32_t)(0x1F84ACu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159526 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159528 fstp [0x00297980]
	{ uint32_t ea = (uint32_t)(0x297980u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015952E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159520, __imp__sub_00159520)

X86_FUNC(__imp__sub_00159530) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159530 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159536 fdiv [0x001F84AC]
	{ uint32_t ea = (uint32_t)(0x1F84ACu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015953C fstp [0x00297978]
	{ uint32_t ea = (uint32_t)(0x297978u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159542 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159530, __imp__sub_00159530)

X86_FUNC(__imp__sub_00159550) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159550 fld [0x001F84AC]
	{ uint32_t ea = (uint32_t)(0x1F84ACu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159556 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015955C fstp [0x0029797C]
	{ uint32_t ea = (uint32_t)(0x29797Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159562 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159550, __imp__sub_00159550)

X86_FUNC(__imp__sub_00159570) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159570 fld [0x001F84AC]
	{ uint32_t ea = (uint32_t)(0x1F84ACu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159576 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015957C fstp [0x00297974]
	{ uint32_t ea = (uint32_t)(0x297974u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159582 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159570, __imp__sub_00159570)

X86_FUNC(__imp__sub_00159590) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159590 push 0x15B8A0
	{ uint32_t v = (uint32_t)(0x15B8A0u); X86_PUSH32(v); }
	// 00159595 call 0x00028443
	X86_PUSH32(0x15959Au); sub_00028443(ctx, base);
	// 0015959A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015959B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159590, __imp__sub_00159590)

X86_FUNC(__imp__sub_001595A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001595A0 push 0x15B8B0
	{ uint32_t v = (uint32_t)(0x15B8B0u); X86_PUSH32(v); }
	// 001595A5 call 0x00028443
	X86_PUSH32(0x1595AAu); sub_00028443(ctx, base);
	// 001595AA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001595AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001595A0, __imp__sub_001595A0)

X86_FUNC(__imp__sub_001595B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001595B0 fld [0x001F84A0]
	{ uint32_t ea = (uint32_t)(0x1F84A0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001595B6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001595B8 fstp [0x00297970]
	{ uint32_t ea = (uint32_t)(0x297970u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001595BE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001595B0, __imp__sub_001595B0)

X86_FUNC(__imp__sub_001595C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001595C0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001595C6 fdiv [0x001F84A0]
	{ uint32_t ea = (uint32_t)(0x1F84A0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001595CC fstp [0x00297968]
	{ uint32_t ea = (uint32_t)(0x297968u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001595D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001595C0, __imp__sub_001595C0)

X86_FUNC(__imp__sub_001595E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001595E0 fld [0x001F84A0]
	{ uint32_t ea = (uint32_t)(0x1F84A0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001595E6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001595EC fstp [0x0029796C]
	{ uint32_t ea = (uint32_t)(0x29796Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001595F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001595E0, __imp__sub_001595E0)

X86_FUNC(__imp__sub_00159600) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159600 fld [0x001F84A0]
	{ uint32_t ea = (uint32_t)(0x1F84A0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159606 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015960C fstp [0x00297964]
	{ uint32_t ea = (uint32_t)(0x297964u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159612 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159600, __imp__sub_00159600)

X86_FUNC(__imp__sub_00159620) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159620 fld [0x001F848C]
	{ uint32_t ea = (uint32_t)(0x1F848Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159626 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159628 fstp [0x00297960]
	{ uint32_t ea = (uint32_t)(0x297960u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015962E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159620, __imp__sub_00159620)

X86_FUNC(__imp__sub_00159630) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159630 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159636 fdiv [0x001F848C]
	{ uint32_t ea = (uint32_t)(0x1F848Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015963C fstp [0x00297954]
	{ uint32_t ea = (uint32_t)(0x297954u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159642 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159630, __imp__sub_00159630)

X86_FUNC(__imp__sub_00159650) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159650 fld [0x001F848C]
	{ uint32_t ea = (uint32_t)(0x1F848Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159656 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015965C fstp [0x00297958]
	{ uint32_t ea = (uint32_t)(0x297958u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159662 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159650, __imp__sub_00159650)

X86_FUNC(__imp__sub_00159670) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159670 fld [0x001F848C]
	{ uint32_t ea = (uint32_t)(0x1F848Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159676 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015967C fstp [0x00297950]
	{ uint32_t ea = (uint32_t)(0x297950u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159682 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159670, __imp__sub_00159670)

X86_FUNC(__imp__sub_00159690) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159690 mov eax, [0x001F8498]
	{ uint32_t ea = (uint32_t)(0x1F8498u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00159695 mov [0x0029795C], eax
	{ uint32_t ea = (uint32_t)(0x29795Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015969A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159690, __imp__sub_00159690)

X86_FUNC(__imp__sub_001596A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001596A0 fld [0x001F8474]
	{ uint32_t ea = (uint32_t)(0x1F8474u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001596A6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001596A8 fstp [0x00297948]
	{ uint32_t ea = (uint32_t)(0x297948u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001596AE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001596A0, __imp__sub_001596A0)

X86_FUNC(__imp__sub_001596B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001596B0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001596B6 fdiv [0x001F8474]
	{ uint32_t ea = (uint32_t)(0x1F8474u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001596BC fstp [0x00297940]
	{ uint32_t ea = (uint32_t)(0x297940u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001596C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001596B0, __imp__sub_001596B0)

X86_FUNC(__imp__sub_001596D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001596D0 fld [0x001F8474]
	{ uint32_t ea = (uint32_t)(0x1F8474u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001596D6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001596DC fstp [0x00297944]
	{ uint32_t ea = (uint32_t)(0x297944u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001596E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001596D0, __imp__sub_001596D0)

X86_FUNC(__imp__sub_001596F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001596F0 fld [0x001F8474]
	{ uint32_t ea = (uint32_t)(0x1F8474u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001596F6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001596FC fstp [0x0029793C]
	{ uint32_t ea = (uint32_t)(0x29793Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159702 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001596F0, __imp__sub_001596F0)

X86_FUNC(__imp__sub_00159710) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159710 mov eax, [0x001F8488]
	{ uint32_t ea = (uint32_t)(0x1F8488u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00159715 mov [0x00297938], eax
	{ uint32_t ea = (uint32_t)(0x297938u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015971A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159710, __imp__sub_00159710)

X86_FUNC(__imp__sub_00159720) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159720 mov eax, [0x001F8480]
	{ uint32_t ea = (uint32_t)(0x1F8480u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00159725 mov [0x0029794C], eax
	{ uint32_t ea = (uint32_t)(0x29794Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015972A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159720, __imp__sub_00159720)

X86_FUNC(__imp__sub_00159730) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159730 push 0x15B8C0
	{ uint32_t v = (uint32_t)(0x15B8C0u); X86_PUSH32(v); }
	// 00159735 call 0x00028443
	X86_PUSH32(0x15973Au); sub_00028443(ctx, base);
	// 0015973A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015973B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159730, __imp__sub_00159730)

X86_FUNC(__imp__sub_00159740) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159740 fld [0x0021AE08]
	{ uint32_t ea = (uint32_t)(0x21AE08u); x87_push(ctx, X86_MEMF64(ea)); }
	// 00159746 push 0x15B8D0
	{ uint32_t v = (uint32_t)(0x15B8D0u); X86_PUSH32(v); }
	// 0015974B fcos
	{ X87_ST(0) = std::cos(X87_ST(0)); ctx.fsw &= ~0x400; }
	// 0015974D fstp [0x00297574]
	{ uint32_t ea = (uint32_t)(0x297574u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159753 fld [0x0021AE08]
	{ uint32_t ea = (uint32_t)(0x21AE08u); x87_push(ctx, X86_MEMF64(ea)); }
	// 00159759 fsin
	{ X87_ST(0) = std::sin(X87_ST(0)); ctx.fsw &= ~0x400; }
	// 0015975B fstp [0x00297578]
	{ uint32_t ea = (uint32_t)(0x297578u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159761 fld [0x0021B3D8]
	{ uint32_t ea = (uint32_t)(0x21B3D8u); x87_push(ctx, X86_MEMF64(ea)); }
	// 00159767 fcos
	{ X87_ST(0) = std::cos(X87_ST(0)); ctx.fsw &= ~0x400; }
	// 00159769 fstp [0x00297580]
	{ uint32_t ea = (uint32_t)(0x297580u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015976F fld [0x0021B3D8]
	{ uint32_t ea = (uint32_t)(0x21B3D8u); x87_push(ctx, X86_MEMF64(ea)); }
	// 00159775 fsin
	{ X87_ST(0) = std::sin(X87_ST(0)); ctx.fsw &= ~0x400; }
	// 00159777 fstp [0x00297584]
	{ uint32_t ea = (uint32_t)(0x297584u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015977D fld [0x0021B3D0]
	{ uint32_t ea = (uint32_t)(0x21B3D0u); x87_push(ctx, X86_MEMF64(ea)); }
	// 00159783 fcos
	{ X87_ST(0) = std::cos(X87_ST(0)); ctx.fsw &= ~0x400; }
	// 00159785 fstp [0x0029758C]
	{ uint32_t ea = (uint32_t)(0x29758Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015978B fld [0x0021B3D0]
	{ uint32_t ea = (uint32_t)(0x21B3D0u); x87_push(ctx, X86_MEMF64(ea)); }
	// 00159791 fsin
	{ X87_ST(0) = std::sin(X87_ST(0)); ctx.fsw &= ~0x400; }
	// 00159793 fstp [0x00297590]
	{ uint32_t ea = (uint32_t)(0x297590u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159799 fld [0x0021B2F0]
	{ uint32_t ea = (uint32_t)(0x21B2F0u); x87_push(ctx, X86_MEMF64(ea)); }
	// 0015979F fcos
	{ X87_ST(0) = std::cos(X87_ST(0)); ctx.fsw &= ~0x400; }
	// 001597A1 fstp [0x00297598]
	{ uint32_t ea = (uint32_t)(0x297598u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001597A7 fld [0x0021B2F0]
	{ uint32_t ea = (uint32_t)(0x21B2F0u); x87_push(ctx, X86_MEMF64(ea)); }
	// 001597AD fsin
	{ X87_ST(0) = std::sin(X87_ST(0)); ctx.fsw &= ~0x400; }
	// 001597AF fstp [0x0029759C]
	{ uint32_t ea = (uint32_t)(0x29759Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001597B5 fld [0x0021B3C8]
	{ uint32_t ea = (uint32_t)(0x21B3C8u); x87_push(ctx, X86_MEMF64(ea)); }
	// 001597BB fcos
	{ X87_ST(0) = std::cos(X87_ST(0)); ctx.fsw &= ~0x400; }
	// 001597BD fstp [0x002975A4]
	{ uint32_t ea = (uint32_t)(0x2975A4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001597C3 fld [0x0021B3C8]
	{ uint32_t ea = (uint32_t)(0x21B3C8u); x87_push(ctx, X86_MEMF64(ea)); }
	// 001597C9 fsin
	{ X87_ST(0) = std::sin(X87_ST(0)); ctx.fsw &= ~0x400; }
	// 001597CB fstp [0x002975A8]
	{ uint32_t ea = (uint32_t)(0x2975A8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001597D1 fld [0x0021B3C0]
	{ uint32_t ea = (uint32_t)(0x21B3C0u); x87_push(ctx, X86_MEMF64(ea)); }
	// 001597D7 fcos
	{ X87_ST(0) = std::cos(X87_ST(0)); ctx.fsw &= ~0x400; }
	// 001597D9 fstp [0x002975B0]
	{ uint32_t ea = (uint32_t)(0x2975B0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001597DF fld [0x0021B3C0]
	{ uint32_t ea = (uint32_t)(0x21B3C0u); x87_push(ctx, X86_MEMF64(ea)); }
	// 001597E5 fsin
	{ X87_ST(0) = std::sin(X87_ST(0)); ctx.fsw &= ~0x400; }
	// 001597E7 fstp [0x002975B4]
	{ uint32_t ea = (uint32_t)(0x2975B4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001597ED call 0x00028443
	X86_PUSH32(0x1597F2u); sub_00028443(ctx, base);
	// 001597F2 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001597F3 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159740, __imp__sub_00159740)

X86_FUNC(__imp__sub_00159800) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159800 fld [0x001F8468]
	{ uint32_t ea = (uint32_t)(0x1F8468u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159806 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159808 fstp [0x00297934]
	{ uint32_t ea = (uint32_t)(0x297934u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015980E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159800, __imp__sub_00159800)

X86_FUNC(__imp__sub_00159810) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159810 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159816 fdiv [0x001F8468]
	{ uint32_t ea = (uint32_t)(0x1F8468u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015981C fstp [0x0029792C]
	{ uint32_t ea = (uint32_t)(0x29792Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159822 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159810, __imp__sub_00159810)

X86_FUNC(__imp__sub_00159830) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159830 fld [0x001F8468]
	{ uint32_t ea = (uint32_t)(0x1F8468u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159836 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015983C fstp [0x00297930]
	{ uint32_t ea = (uint32_t)(0x297930u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159842 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159830, __imp__sub_00159830)

X86_FUNC(__imp__sub_00159850) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159850 fld [0x001F8468]
	{ uint32_t ea = (uint32_t)(0x1F8468u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159856 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015985C fstp [0x00297928]
	{ uint32_t ea = (uint32_t)(0x297928u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159862 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159850, __imp__sub_00159850)

X86_FUNC(__imp__sub_00159870) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159870 fld [0x001F844C]
	{ uint32_t ea = (uint32_t)(0x1F844Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159876 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159878 fstp [0x00297924]
	{ uint32_t ea = (uint32_t)(0x297924u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015987E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159870, __imp__sub_00159870)

X86_FUNC(__imp__sub_00159880) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159880 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159886 fdiv [0x001F844C]
	{ uint32_t ea = (uint32_t)(0x1F844Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015988C fstp [0x00297918]
	{ uint32_t ea = (uint32_t)(0x297918u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159892 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159880, __imp__sub_00159880)

X86_FUNC(__imp__sub_001598A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001598A0 fld [0x001F844C]
	{ uint32_t ea = (uint32_t)(0x1F844Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001598A6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001598AC fstp [0x0029791C]
	{ uint32_t ea = (uint32_t)(0x29791Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001598B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001598A0, __imp__sub_001598A0)

X86_FUNC(__imp__sub_001598C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001598C0 fld [0x001F844C]
	{ uint32_t ea = (uint32_t)(0x1F844Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001598C6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001598CC fstp [0x00297914]
	{ uint32_t ea = (uint32_t)(0x297914u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001598D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001598C0, __imp__sub_001598C0)

X86_FUNC(__imp__sub_001598E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001598E0 mov eax, [0x001F8460]
	{ uint32_t ea = (uint32_t)(0x1F8460u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001598E5 mov [0x00297920], eax
	{ uint32_t ea = (uint32_t)(0x297920u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001598EA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001598E0, __imp__sub_001598E0)

X86_FUNC(__imp__sub_001598F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001598F0 fld [0x001F8440]
	{ uint32_t ea = (uint32_t)(0x1F8440u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001598F6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001598F8 fstp [0x00297910]
	{ uint32_t ea = (uint32_t)(0x297910u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001598FE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001598F0, __imp__sub_001598F0)

X86_FUNC(__imp__sub_00159900) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159900 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159906 fdiv [0x001F8440]
	{ uint32_t ea = (uint32_t)(0x1F8440u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015990C fstp [0x00297908]
	{ uint32_t ea = (uint32_t)(0x297908u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159912 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159900, __imp__sub_00159900)

X86_FUNC(__imp__sub_00159920) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159920 fld [0x001F8440]
	{ uint32_t ea = (uint32_t)(0x1F8440u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159926 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015992C fstp [0x0029790C]
	{ uint32_t ea = (uint32_t)(0x29790Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159932 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159920, __imp__sub_00159920)

X86_FUNC(__imp__sub_00159940) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159940 fld [0x001F8440]
	{ uint32_t ea = (uint32_t)(0x1F8440u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159946 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015994C fstp [0x00297904]
	{ uint32_t ea = (uint32_t)(0x297904u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159952 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159940, __imp__sub_00159940)

X86_FUNC(__imp__sub_00159960) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159960 fld [0x001F8434]
	{ uint32_t ea = (uint32_t)(0x1F8434u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159966 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159968 fstp [0x00297900]
	{ uint32_t ea = (uint32_t)(0x297900u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015996E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159960, __imp__sub_00159960)

X86_FUNC(__imp__sub_00159970) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159970 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159976 fdiv [0x001F8434]
	{ uint32_t ea = (uint32_t)(0x1F8434u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015997C fstp [0x002978F8]
	{ uint32_t ea = (uint32_t)(0x2978F8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159982 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159970, __imp__sub_00159970)

X86_FUNC(__imp__sub_00159990) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159990 fld [0x001F8434]
	{ uint32_t ea = (uint32_t)(0x1F8434u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159996 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015999C fstp [0x002978FC]
	{ uint32_t ea = (uint32_t)(0x2978FCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001599A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159990, __imp__sub_00159990)

X86_FUNC(__imp__sub_001599B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001599B0 fld [0x001F8434]
	{ uint32_t ea = (uint32_t)(0x1F8434u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001599B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001599BC fstp [0x002978F4]
	{ uint32_t ea = (uint32_t)(0x2978F4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001599C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001599B0, __imp__sub_001599B0)

X86_FUNC(__imp__sub_001599D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001599D0 fld [0x001F8428]
	{ uint32_t ea = (uint32_t)(0x1F8428u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001599D6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001599D8 fstp [0x002978F0]
	{ uint32_t ea = (uint32_t)(0x2978F0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001599DE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001599D0, __imp__sub_001599D0)

X86_FUNC(__imp__sub_001599E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001599E0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001599E6 fdiv [0x001F8428]
	{ uint32_t ea = (uint32_t)(0x1F8428u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001599EC fstp [0x002978E8]
	{ uint32_t ea = (uint32_t)(0x2978E8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001599F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001599E0, __imp__sub_001599E0)

X86_FUNC(__imp__sub_00159A00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159A00 fld [0x001F8428]
	{ uint32_t ea = (uint32_t)(0x1F8428u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159A06 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159A0C fstp [0x002978EC]
	{ uint32_t ea = (uint32_t)(0x2978ECu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159A12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159A00, __imp__sub_00159A00)

X86_FUNC(__imp__sub_00159A20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159A20 fld [0x001F8428]
	{ uint32_t ea = (uint32_t)(0x1F8428u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159A26 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159A2C fstp [0x002978E4]
	{ uint32_t ea = (uint32_t)(0x2978E4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159A32 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159A20, __imp__sub_00159A20)

X86_FUNC(__imp__sub_00159A40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159A40 fld [0x001F841C]
	{ uint32_t ea = (uint32_t)(0x1F841Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159A46 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159A48 fstp [0x002978E0]
	{ uint32_t ea = (uint32_t)(0x2978E0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159A4E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159A40, __imp__sub_00159A40)

X86_FUNC(__imp__sub_00159A50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159A50 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159A56 fdiv [0x001F841C]
	{ uint32_t ea = (uint32_t)(0x1F841Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00159A5C fstp [0x002978D8]
	{ uint32_t ea = (uint32_t)(0x2978D8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159A62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159A50, __imp__sub_00159A50)

X86_FUNC(__imp__sub_00159A70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159A70 fld [0x001F841C]
	{ uint32_t ea = (uint32_t)(0x1F841Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159A76 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159A7C fstp [0x002978DC]
	{ uint32_t ea = (uint32_t)(0x2978DCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159A82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159A70, __imp__sub_00159A70)

X86_FUNC(__imp__sub_00159A90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159A90 fld [0x001F841C]
	{ uint32_t ea = (uint32_t)(0x1F841Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159A96 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159A9C fstp [0x002978D4]
	{ uint32_t ea = (uint32_t)(0x2978D4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159AA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159A90, __imp__sub_00159A90)

X86_FUNC(__imp__sub_00159AB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159AB0 fld [0x001F8410]
	{ uint32_t ea = (uint32_t)(0x1F8410u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159AB6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159AB8 fstp [0x002978D0]
	{ uint32_t ea = (uint32_t)(0x2978D0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159ABE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159AB0, __imp__sub_00159AB0)

X86_FUNC(__imp__sub_00159AC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159AC0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159AC6 fdiv [0x001F8410]
	{ uint32_t ea = (uint32_t)(0x1F8410u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00159ACC fstp [0x002978C8]
	{ uint32_t ea = (uint32_t)(0x2978C8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159AD2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159AC0, __imp__sub_00159AC0)

X86_FUNC(__imp__sub_00159AE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159AE0 fld [0x001F8410]
	{ uint32_t ea = (uint32_t)(0x1F8410u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159AE6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159AEC fstp [0x002978CC]
	{ uint32_t ea = (uint32_t)(0x2978CCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159AF2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159AE0, __imp__sub_00159AE0)

X86_FUNC(__imp__sub_00159B00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159B00 fld [0x001F8410]
	{ uint32_t ea = (uint32_t)(0x1F8410u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159B06 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159B0C fstp [0x002978C4]
	{ uint32_t ea = (uint32_t)(0x2978C4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159B12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159B00, __imp__sub_00159B00)

X86_FUNC(__imp__sub_00159B20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159B20 fld [0x001F8400]
	{ uint32_t ea = (uint32_t)(0x1F8400u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159B26 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159B28 fstp [0x002978C0]
	{ uint32_t ea = (uint32_t)(0x2978C0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159B2E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159B20, __imp__sub_00159B20)

X86_FUNC(__imp__sub_00159B30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159B30 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159B36 fdiv [0x001F8400]
	{ uint32_t ea = (uint32_t)(0x1F8400u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00159B3C fstp [0x002978B8]
	{ uint32_t ea = (uint32_t)(0x2978B8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159B42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159B30, __imp__sub_00159B30)

X86_FUNC(__imp__sub_00159B50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159B50 fld [0x001F8400]
	{ uint32_t ea = (uint32_t)(0x1F8400u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159B56 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159B5C fstp [0x002978BC]
	{ uint32_t ea = (uint32_t)(0x2978BCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159B62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159B50, __imp__sub_00159B50)

X86_FUNC(__imp__sub_00159B70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159B70 fld [0x001F8400]
	{ uint32_t ea = (uint32_t)(0x1F8400u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159B76 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159B7C fstp [0x002978B4]
	{ uint32_t ea = (uint32_t)(0x2978B4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159B82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159B70, __imp__sub_00159B70)

X86_FUNC(__imp__sub_00159B90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159B90 fld [0x001F83EC]
	{ uint32_t ea = (uint32_t)(0x1F83ECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159B96 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159B98 fstp [0x002978B0]
	{ uint32_t ea = (uint32_t)(0x2978B0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159B9E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159B90, __imp__sub_00159B90)

X86_FUNC(__imp__sub_00159BA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159BA0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159BA6 fdiv [0x001F83EC]
	{ uint32_t ea = (uint32_t)(0x1F83ECu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00159BAC fstp [0x002978A8]
	{ uint32_t ea = (uint32_t)(0x2978A8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159BB2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159BA0, __imp__sub_00159BA0)

X86_FUNC(__imp__sub_00159BC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159BC0 fld [0x001F83EC]
	{ uint32_t ea = (uint32_t)(0x1F83ECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159BC6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159BCC fstp [0x002978AC]
	{ uint32_t ea = (uint32_t)(0x2978ACu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159BD2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159BC0, __imp__sub_00159BC0)

X86_FUNC(__imp__sub_00159BE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159BE0 fld [0x001F83EC]
	{ uint32_t ea = (uint32_t)(0x1F83ECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159BE6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159BEC fstp [0x002978A4]
	{ uint32_t ea = (uint32_t)(0x2978A4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159BF2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159BE0, __imp__sub_00159BE0)

X86_FUNC(__imp__sub_00159C00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159C00 fld [0x001F83E0]
	{ uint32_t ea = (uint32_t)(0x1F83E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159C06 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159C08 fstp [0x002978A0]
	{ uint32_t ea = (uint32_t)(0x2978A0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159C0E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159C00, __imp__sub_00159C00)

X86_FUNC(__imp__sub_00159C10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159C10 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159C16 fdiv [0x001F83E0]
	{ uint32_t ea = (uint32_t)(0x1F83E0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00159C1C fstp [0x00297898]
	{ uint32_t ea = (uint32_t)(0x297898u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159C22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159C10, __imp__sub_00159C10)

X86_FUNC(__imp__sub_00159C30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159C30 fld [0x001F83E0]
	{ uint32_t ea = (uint32_t)(0x1F83E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159C36 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159C3C fstp [0x0029789C]
	{ uint32_t ea = (uint32_t)(0x29789Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159C42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159C30, __imp__sub_00159C30)

X86_FUNC(__imp__sub_00159C50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159C50 fld [0x001F83E0]
	{ uint32_t ea = (uint32_t)(0x1F83E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159C56 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159C5C fstp [0x00297894]
	{ uint32_t ea = (uint32_t)(0x297894u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159C62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159C50, __imp__sub_00159C50)

X86_FUNC(__imp__sub_00159C70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159C70 push 0x15B8E0
	{ uint32_t v = (uint32_t)(0x15B8E0u); X86_PUSH32(v); }
	// 00159C75 call 0x00028443
	X86_PUSH32(0x159C7Au); sub_00028443(ctx, base);
	// 00159C7A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00159C7B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159C70, __imp__sub_00159C70)

X86_FUNC(__imp__sub_00159C80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159C80 push 0x15B8F0
	{ uint32_t v = (uint32_t)(0x15B8F0u); X86_PUSH32(v); }
	// 00159C85 call 0x00028443
	X86_PUSH32(0x159C8Au); sub_00028443(ctx, base);
	// 00159C8A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00159C8B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159C80, __imp__sub_00159C80)

X86_FUNC(__imp__sub_00159C90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159C90 push 0x15B900
	{ uint32_t v = (uint32_t)(0x15B900u); X86_PUSH32(v); }
	// 00159C95 call 0x00028443
	X86_PUSH32(0x159C9Au); sub_00028443(ctx, base);
	// 00159C9A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00159C9B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159C90, __imp__sub_00159C90)

X86_FUNC(__imp__sub_00159CA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159CA0 push 0x15B910
	{ uint32_t v = (uint32_t)(0x15B910u); X86_PUSH32(v); }
	// 00159CA5 call 0x00028443
	X86_PUSH32(0x159CAAu); sub_00028443(ctx, base);
	// 00159CAA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00159CAB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159CA0, __imp__sub_00159CA0)

X86_FUNC(__imp__sub_00159CB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159CB0 push 0x15B920
	{ uint32_t v = (uint32_t)(0x15B920u); X86_PUSH32(v); }
	// 00159CB5 call 0x00028443
	X86_PUSH32(0x159CBAu); sub_00028443(ctx, base);
	// 00159CBA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00159CBB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159CB0, __imp__sub_00159CB0)

X86_FUNC(__imp__sub_00159CC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159CC0 push 0x15B930
	{ uint32_t v = (uint32_t)(0x15B930u); X86_PUSH32(v); }
	// 00159CC5 call 0x00028443
	X86_PUSH32(0x159CCAu); sub_00028443(ctx, base);
	// 00159CCA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00159CCB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159CC0, __imp__sub_00159CC0)

X86_FUNC(__imp__sub_00159CD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159CD0 push 0x15B940
	{ uint32_t v = (uint32_t)(0x15B940u); X86_PUSH32(v); }
	// 00159CD5 call 0x00028443
	X86_PUSH32(0x159CDAu); sub_00028443(ctx, base);
	// 00159CDA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00159CDB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159CD0, __imp__sub_00159CD0)

X86_FUNC(__imp__sub_00159CE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159CE0 fld [0x001F83D4]
	{ uint32_t ea = (uint32_t)(0x1F83D4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159CE6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159CE8 fstp [0x00297890]
	{ uint32_t ea = (uint32_t)(0x297890u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159CEE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159CE0, __imp__sub_00159CE0)

X86_FUNC(__imp__sub_00159CF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159CF0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159CF6 fdiv [0x001F83D4]
	{ uint32_t ea = (uint32_t)(0x1F83D4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00159CFC fstp [0x00297888]
	{ uint32_t ea = (uint32_t)(0x297888u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159D02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159CF0, __imp__sub_00159CF0)

X86_FUNC(__imp__sub_00159D10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159D10 fld [0x001F83D4]
	{ uint32_t ea = (uint32_t)(0x1F83D4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159D16 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159D1C fstp [0x0029788C]
	{ uint32_t ea = (uint32_t)(0x29788Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159D22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159D10, __imp__sub_00159D10)

X86_FUNC(__imp__sub_00159D30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159D30 fld [0x001F83D4]
	{ uint32_t ea = (uint32_t)(0x1F83D4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159D36 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159D3C fstp [0x00297884]
	{ uint32_t ea = (uint32_t)(0x297884u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159D42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159D30, __imp__sub_00159D30)

X86_FUNC(__imp__sub_00159D50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159D50 fld [0x001F83C8]
	{ uint32_t ea = (uint32_t)(0x1F83C8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159D56 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159D58 fstp [0x00297880]
	{ uint32_t ea = (uint32_t)(0x297880u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159D5E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159D50, __imp__sub_00159D50)

X86_FUNC(__imp__sub_00159D60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159D60 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159D66 fdiv [0x001F83C8]
	{ uint32_t ea = (uint32_t)(0x1F83C8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00159D6C fstp [0x00297878]
	{ uint32_t ea = (uint32_t)(0x297878u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159D72 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159D60, __imp__sub_00159D60)

X86_FUNC(__imp__sub_00159D80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159D80 fld [0x001F83C8]
	{ uint32_t ea = (uint32_t)(0x1F83C8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159D86 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159D8C fstp [0x0029787C]
	{ uint32_t ea = (uint32_t)(0x29787Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159D92 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159D80, __imp__sub_00159D80)

X86_FUNC(__imp__sub_00159DA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159DA0 fld [0x001F83C8]
	{ uint32_t ea = (uint32_t)(0x1F83C8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159DA6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159DAC fstp [0x00297874]
	{ uint32_t ea = (uint32_t)(0x297874u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159DB2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159DA0, __imp__sub_00159DA0)

X86_FUNC(__imp__sub_00159DC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159DC0 fld [0x001F83BC]
	{ uint32_t ea = (uint32_t)(0x1F83BCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159DC6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159DC8 fstp [0x00297870]
	{ uint32_t ea = (uint32_t)(0x297870u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159DCE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159DC0, __imp__sub_00159DC0)

X86_FUNC(__imp__sub_00159DD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159DD0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159DD6 fdiv [0x001F83BC]
	{ uint32_t ea = (uint32_t)(0x1F83BCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00159DDC fstp [0x00297868]
	{ uint32_t ea = (uint32_t)(0x297868u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159DE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159DD0, __imp__sub_00159DD0)

X86_FUNC(__imp__sub_00159DF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159DF0 fld [0x001F83BC]
	{ uint32_t ea = (uint32_t)(0x1F83BCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159DF6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159DFC fstp [0x0029786C]
	{ uint32_t ea = (uint32_t)(0x29786Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159E02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159DF0, __imp__sub_00159DF0)

X86_FUNC(__imp__sub_00159E10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159E10 fld [0x001F83BC]
	{ uint32_t ea = (uint32_t)(0x1F83BCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159E16 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159E1C fstp [0x00297864]
	{ uint32_t ea = (uint32_t)(0x297864u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159E22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159E10, __imp__sub_00159E10)

X86_FUNC(__imp__sub_00159E30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159E30 fld [0x001F83B0]
	{ uint32_t ea = (uint32_t)(0x1F83B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159E36 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159E38 fstp [0x00297860]
	{ uint32_t ea = (uint32_t)(0x297860u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159E3E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159E30, __imp__sub_00159E30)

X86_FUNC(__imp__sub_00159E40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159E40 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159E46 fdiv [0x001F83B0]
	{ uint32_t ea = (uint32_t)(0x1F83B0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00159E4C fstp [0x00297858]
	{ uint32_t ea = (uint32_t)(0x297858u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159E52 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159E40, __imp__sub_00159E40)

X86_FUNC(__imp__sub_00159E60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159E60 fld [0x001F83B0]
	{ uint32_t ea = (uint32_t)(0x1F83B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159E66 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159E6C fstp [0x0029785C]
	{ uint32_t ea = (uint32_t)(0x29785Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159E72 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159E60, __imp__sub_00159E60)

X86_FUNC(__imp__sub_00159E80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159E80 fld [0x001F83B0]
	{ uint32_t ea = (uint32_t)(0x1F83B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159E86 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159E8C fstp [0x00297854]
	{ uint32_t ea = (uint32_t)(0x297854u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159E92 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159E80, __imp__sub_00159E80)

X86_FUNC(__imp__sub_00159EA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159EA0 fld [0x001F83A4]
	{ uint32_t ea = (uint32_t)(0x1F83A4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159EA6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159EA8 fstp [0x00297850]
	{ uint32_t ea = (uint32_t)(0x297850u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159EAE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159EA0, __imp__sub_00159EA0)

X86_FUNC(__imp__sub_00159EB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159EB0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159EB6 fdiv [0x001F83A4]
	{ uint32_t ea = (uint32_t)(0x1F83A4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00159EBC fstp [0x00297848]
	{ uint32_t ea = (uint32_t)(0x297848u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159EC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159EB0, __imp__sub_00159EB0)

X86_FUNC(__imp__sub_00159ED0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159ED0 fld [0x001F83A4]
	{ uint32_t ea = (uint32_t)(0x1F83A4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159ED6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159EDC fstp [0x0029784C]
	{ uint32_t ea = (uint32_t)(0x29784Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159EE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159ED0, __imp__sub_00159ED0)

X86_FUNC(__imp__sub_00159EF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159EF0 fld [0x001F83A4]
	{ uint32_t ea = (uint32_t)(0x1F83A4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159EF6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159EFC fstp [0x00297844]
	{ uint32_t ea = (uint32_t)(0x297844u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159F02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159EF0, __imp__sub_00159EF0)

X86_FUNC(__imp__sub_00159F10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159F10 fld [0x001F8398]
	{ uint32_t ea = (uint32_t)(0x1F8398u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159F16 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159F18 fstp [0x00297840]
	{ uint32_t ea = (uint32_t)(0x297840u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159F1E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159F10, __imp__sub_00159F10)

X86_FUNC(__imp__sub_00159F20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159F20 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159F26 fdiv [0x001F8398]
	{ uint32_t ea = (uint32_t)(0x1F8398u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00159F2C fstp [0x00297838]
	{ uint32_t ea = (uint32_t)(0x297838u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159F32 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159F20, __imp__sub_00159F20)

X86_FUNC(__imp__sub_00159F40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159F40 fld [0x001F8398]
	{ uint32_t ea = (uint32_t)(0x1F8398u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159F46 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159F4C fstp [0x0029783C]
	{ uint32_t ea = (uint32_t)(0x29783Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159F52 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159F40, __imp__sub_00159F40)

X86_FUNC(__imp__sub_00159F60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159F60 fld [0x001F8398]
	{ uint32_t ea = (uint32_t)(0x1F8398u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159F66 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159F6C fstp [0x00297834]
	{ uint32_t ea = (uint32_t)(0x297834u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159F72 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159F60, __imp__sub_00159F60)

X86_FUNC(__imp__sub_00159F80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159F80 fld [0x001F838C]
	{ uint32_t ea = (uint32_t)(0x1F838Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159F86 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159F88 fstp [0x00297830]
	{ uint32_t ea = (uint32_t)(0x297830u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159F8E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159F80, __imp__sub_00159F80)

X86_FUNC(__imp__sub_00159F90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159F90 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159F96 fdiv [0x001F838C]
	{ uint32_t ea = (uint32_t)(0x1F838Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00159F9C fstp [0x00297828]
	{ uint32_t ea = (uint32_t)(0x297828u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159FA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159F90, __imp__sub_00159F90)

X86_FUNC(__imp__sub_00159FB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159FB0 fld [0x001F838C]
	{ uint32_t ea = (uint32_t)(0x1F838Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159FB6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159FBC fstp [0x0029782C]
	{ uint32_t ea = (uint32_t)(0x29782Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159FC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159FB0, __imp__sub_00159FB0)

X86_FUNC(__imp__sub_00159FD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159FD0 fld [0x001F838C]
	{ uint32_t ea = (uint32_t)(0x1F838Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159FD6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00159FDC fstp [0x00297824]
	{ uint32_t ea = (uint32_t)(0x297824u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159FE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159FD0, __imp__sub_00159FD0)

X86_FUNC(__imp__sub_00159FF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00159FF0 fld [0x001F8380]
	{ uint32_t ea = (uint32_t)(0x1F8380u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00159FF6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00159FF8 fstp [0x00297820]
	{ uint32_t ea = (uint32_t)(0x297820u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00159FFE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00159FF0, __imp__sub_00159FF0)

X86_FUNC(__imp__sub_0015A000) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A000 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A006 fdiv [0x001F8380]
	{ uint32_t ea = (uint32_t)(0x1F8380u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A00C fstp [0x00297818]
	{ uint32_t ea = (uint32_t)(0x297818u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A012 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A000, __imp__sub_0015A000)

X86_FUNC(__imp__sub_0015A020) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A020 fld [0x001F8380]
	{ uint32_t ea = (uint32_t)(0x1F8380u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A026 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A02C fstp [0x0029781C]
	{ uint32_t ea = (uint32_t)(0x29781Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A032 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A020, __imp__sub_0015A020)

X86_FUNC(__imp__sub_0015A040) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A040 fld [0x001F8380]
	{ uint32_t ea = (uint32_t)(0x1F8380u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A046 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A04C fstp [0x00297814]
	{ uint32_t ea = (uint32_t)(0x297814u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A052 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A040, __imp__sub_0015A040)

X86_FUNC(__imp__sub_0015A060) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A060 fld [0x001F8374]
	{ uint32_t ea = (uint32_t)(0x1F8374u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A066 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A068 fstp [0x00297810]
	{ uint32_t ea = (uint32_t)(0x297810u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A06E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A060, __imp__sub_0015A060)

X86_FUNC(__imp__sub_0015A070) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A070 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A076 fdiv [0x001F8374]
	{ uint32_t ea = (uint32_t)(0x1F8374u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A07C fstp [0x00297808]
	{ uint32_t ea = (uint32_t)(0x297808u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A082 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A070, __imp__sub_0015A070)

X86_FUNC(__imp__sub_0015A090) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A090 fld [0x001F8374]
	{ uint32_t ea = (uint32_t)(0x1F8374u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A096 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A09C fstp [0x0029780C]
	{ uint32_t ea = (uint32_t)(0x29780Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A0A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A090, __imp__sub_0015A090)

X86_FUNC(__imp__sub_0015A0B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A0B0 fld [0x001F8374]
	{ uint32_t ea = (uint32_t)(0x1F8374u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A0B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A0BC fstp [0x00297804]
	{ uint32_t ea = (uint32_t)(0x297804u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A0C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A0B0, __imp__sub_0015A0B0)

X86_FUNC(__imp__sub_0015A0D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A0D0 fld [0x001F8368]
	{ uint32_t ea = (uint32_t)(0x1F8368u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A0D6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A0D8 fstp [0x00297800]
	{ uint32_t ea = (uint32_t)(0x297800u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A0DE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A0D0, __imp__sub_0015A0D0)

X86_FUNC(__imp__sub_0015A0E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A0E0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A0E6 fdiv [0x001F8368]
	{ uint32_t ea = (uint32_t)(0x1F8368u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A0EC fstp [0x002977F8]
	{ uint32_t ea = (uint32_t)(0x2977F8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A0F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A0E0, __imp__sub_0015A0E0)

X86_FUNC(__imp__sub_0015A100) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A100 fld [0x001F8368]
	{ uint32_t ea = (uint32_t)(0x1F8368u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A106 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A10C fstp [0x002977FC]
	{ uint32_t ea = (uint32_t)(0x2977FCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A112 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A100, __imp__sub_0015A100)

X86_FUNC(__imp__sub_0015A120) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A120 fld [0x001F8368]
	{ uint32_t ea = (uint32_t)(0x1F8368u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A126 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A12C fstp [0x002977F4]
	{ uint32_t ea = (uint32_t)(0x2977F4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A132 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A120, __imp__sub_0015A120)

X86_FUNC(__imp__sub_0015A140) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A140 fld [0x001F835C]
	{ uint32_t ea = (uint32_t)(0x1F835Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A146 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A148 fstp [0x002977F0]
	{ uint32_t ea = (uint32_t)(0x2977F0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A14E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A140, __imp__sub_0015A140)

X86_FUNC(__imp__sub_0015A150) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A150 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A156 fdiv [0x001F835C]
	{ uint32_t ea = (uint32_t)(0x1F835Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A15C fstp [0x002977E8]
	{ uint32_t ea = (uint32_t)(0x2977E8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A162 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A150, __imp__sub_0015A150)

X86_FUNC(__imp__sub_0015A170) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A170 fld [0x001F835C]
	{ uint32_t ea = (uint32_t)(0x1F835Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A176 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A17C fstp [0x002977EC]
	{ uint32_t ea = (uint32_t)(0x2977ECu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A182 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A170, __imp__sub_0015A170)

X86_FUNC(__imp__sub_0015A190) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A190 fld [0x001F835C]
	{ uint32_t ea = (uint32_t)(0x1F835Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A196 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A19C fstp [0x002977E4]
	{ uint32_t ea = (uint32_t)(0x2977E4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A1A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A190, __imp__sub_0015A190)

X86_FUNC(__imp__sub_0015A1B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A1B0 fld [0x001F8338]
	{ uint32_t ea = (uint32_t)(0x1F8338u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A1B6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A1B8 fstp [0x002977E0]
	{ uint32_t ea = (uint32_t)(0x2977E0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A1BE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A1B0, __imp__sub_0015A1B0)

X86_FUNC(__imp__sub_0015A1C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A1C0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A1C6 fdiv [0x001F8338]
	{ uint32_t ea = (uint32_t)(0x1F8338u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A1CC fstp [0x002977D8]
	{ uint32_t ea = (uint32_t)(0x2977D8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A1D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A1C0, __imp__sub_0015A1C0)

X86_FUNC(__imp__sub_0015A1E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A1E0 fld [0x001F8338]
	{ uint32_t ea = (uint32_t)(0x1F8338u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A1E6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A1EC fstp [0x002977DC]
	{ uint32_t ea = (uint32_t)(0x2977DCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A1F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A1E0, __imp__sub_0015A1E0)

X86_FUNC(__imp__sub_0015A200) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A200 fld [0x001F8338]
	{ uint32_t ea = (uint32_t)(0x1F8338u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A206 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A20C fstp [0x002977D4]
	{ uint32_t ea = (uint32_t)(0x2977D4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A212 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A200, __imp__sub_0015A200)

X86_FUNC(__imp__sub_0015A220) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A220 fld [0x001F8328]
	{ uint32_t ea = (uint32_t)(0x1F8328u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A226 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A228 fstp [0x002977D0]
	{ uint32_t ea = (uint32_t)(0x2977D0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A22E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A220, __imp__sub_0015A220)

X86_FUNC(__imp__sub_0015A230) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A230 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A236 fdiv [0x001F8328]
	{ uint32_t ea = (uint32_t)(0x1F8328u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A23C fstp [0x002977C8]
	{ uint32_t ea = (uint32_t)(0x2977C8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A242 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A230, __imp__sub_0015A230)

X86_FUNC(__imp__sub_0015A250) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A250 fld [0x001F8328]
	{ uint32_t ea = (uint32_t)(0x1F8328u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A256 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A25C fstp [0x002977CC]
	{ uint32_t ea = (uint32_t)(0x2977CCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A262 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A250, __imp__sub_0015A250)

X86_FUNC(__imp__sub_0015A270) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A270 fld [0x001F8328]
	{ uint32_t ea = (uint32_t)(0x1F8328u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A276 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A27C fstp [0x002977C4]
	{ uint32_t ea = (uint32_t)(0x2977C4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A282 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A270, __imp__sub_0015A270)

X86_FUNC(__imp__sub_0015A290) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A290 fld [0x001F831C]
	{ uint32_t ea = (uint32_t)(0x1F831Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A296 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A298 fstp [0x002977C0]
	{ uint32_t ea = (uint32_t)(0x2977C0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A29E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A290, __imp__sub_0015A290)

X86_FUNC(__imp__sub_0015A2A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A2A0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A2A6 fdiv [0x001F831C]
	{ uint32_t ea = (uint32_t)(0x1F831Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A2AC fstp [0x002977B8]
	{ uint32_t ea = (uint32_t)(0x2977B8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A2B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A2A0, __imp__sub_0015A2A0)

X86_FUNC(__imp__sub_0015A2C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A2C0 fld [0x001F831C]
	{ uint32_t ea = (uint32_t)(0x1F831Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A2C6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A2CC fstp [0x002977BC]
	{ uint32_t ea = (uint32_t)(0x2977BCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A2D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A2C0, __imp__sub_0015A2C0)

X86_FUNC(__imp__sub_0015A2E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A2E0 fld [0x001F831C]
	{ uint32_t ea = (uint32_t)(0x1F831Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A2E6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A2EC fstp [0x002977B4]
	{ uint32_t ea = (uint32_t)(0x2977B4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A2F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A2E0, __imp__sub_0015A2E0)

X86_FUNC(__imp__sub_0015A300) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A300 fld [0x001F830C]
	{ uint32_t ea = (uint32_t)(0x1F830Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A306 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A308 fstp [0x002977B0]
	{ uint32_t ea = (uint32_t)(0x2977B0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A30E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A300, __imp__sub_0015A300)

X86_FUNC(__imp__sub_0015A310) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A310 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A316 fdiv [0x001F830C]
	{ uint32_t ea = (uint32_t)(0x1F830Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A31C fstp [0x002977A8]
	{ uint32_t ea = (uint32_t)(0x2977A8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A322 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A310, __imp__sub_0015A310)

X86_FUNC(__imp__sub_0015A330) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A330 fld [0x001F830C]
	{ uint32_t ea = (uint32_t)(0x1F830Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A336 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A33C fstp [0x002977AC]
	{ uint32_t ea = (uint32_t)(0x2977ACu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A342 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A330, __imp__sub_0015A330)

X86_FUNC(__imp__sub_0015A350) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A350 fld [0x001F830C]
	{ uint32_t ea = (uint32_t)(0x1F830Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A356 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A35C fstp [0x002977A4]
	{ uint32_t ea = (uint32_t)(0x2977A4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A362 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A350, __imp__sub_0015A350)

X86_FUNC(__imp__sub_0015A370) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A370 fld [0x001F8300]
	{ uint32_t ea = (uint32_t)(0x1F8300u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A376 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A378 fstp [0x002977A0]
	{ uint32_t ea = (uint32_t)(0x2977A0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A37E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A370, __imp__sub_0015A370)

X86_FUNC(__imp__sub_0015A380) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A380 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A386 fdiv [0x001F8300]
	{ uint32_t ea = (uint32_t)(0x1F8300u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A38C fstp [0x00297798]
	{ uint32_t ea = (uint32_t)(0x297798u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A392 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A380, __imp__sub_0015A380)

X86_FUNC(__imp__sub_0015A3A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A3A0 fld [0x001F8300]
	{ uint32_t ea = (uint32_t)(0x1F8300u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A3A6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A3AC fstp [0x0029779C]
	{ uint32_t ea = (uint32_t)(0x29779Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A3B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A3A0, __imp__sub_0015A3A0)

X86_FUNC(__imp__sub_0015A3C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A3C0 fld [0x001F8300]
	{ uint32_t ea = (uint32_t)(0x1F8300u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A3C6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A3CC fstp [0x00297794]
	{ uint32_t ea = (uint32_t)(0x297794u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A3D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A3C0, __imp__sub_0015A3C0)

X86_FUNC(__imp__sub_0015A3E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A3E0 fld [0x001F82F4]
	{ uint32_t ea = (uint32_t)(0x1F82F4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A3E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A3E8 fstp [0x00297790]
	{ uint32_t ea = (uint32_t)(0x297790u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A3EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A3E0, __imp__sub_0015A3E0)

X86_FUNC(__imp__sub_0015A3F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A3F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A3F6 fdiv [0x001F82F4]
	{ uint32_t ea = (uint32_t)(0x1F82F4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A3FC fstp [0x00297788]
	{ uint32_t ea = (uint32_t)(0x297788u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A402 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A3F0, __imp__sub_0015A3F0)

X86_FUNC(__imp__sub_0015A410) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A410 fld [0x001F82F4]
	{ uint32_t ea = (uint32_t)(0x1F82F4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A416 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A41C fstp [0x0029778C]
	{ uint32_t ea = (uint32_t)(0x29778Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A422 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A410, __imp__sub_0015A410)

X86_FUNC(__imp__sub_0015A430) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A430 fld [0x001F82F4]
	{ uint32_t ea = (uint32_t)(0x1F82F4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A436 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A43C fstp [0x00297784]
	{ uint32_t ea = (uint32_t)(0x297784u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A442 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A430, __imp__sub_0015A430)

X86_FUNC(__imp__sub_0015A450) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A450 fld [0x001F82E8]
	{ uint32_t ea = (uint32_t)(0x1F82E8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A456 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A458 fstp [0x00297780]
	{ uint32_t ea = (uint32_t)(0x297780u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A45E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A450, __imp__sub_0015A450)

X86_FUNC(__imp__sub_0015A460) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A460 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A466 fdiv [0x001F82E8]
	{ uint32_t ea = (uint32_t)(0x1F82E8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A46C fstp [0x00297778]
	{ uint32_t ea = (uint32_t)(0x297778u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A472 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A460, __imp__sub_0015A460)

X86_FUNC(__imp__sub_0015A480) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A480 fld [0x001F82E8]
	{ uint32_t ea = (uint32_t)(0x1F82E8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A486 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A48C fstp [0x0029777C]
	{ uint32_t ea = (uint32_t)(0x29777Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A492 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A480, __imp__sub_0015A480)

X86_FUNC(__imp__sub_0015A4A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A4A0 fld [0x001F82E8]
	{ uint32_t ea = (uint32_t)(0x1F82E8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A4A6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A4AC fstp [0x00297774]
	{ uint32_t ea = (uint32_t)(0x297774u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A4B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A4A0, __imp__sub_0015A4A0)

X86_FUNC(__imp__sub_0015A4C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A4C0 fld [0x001F82DC]
	{ uint32_t ea = (uint32_t)(0x1F82DCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A4C6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A4C8 fstp [0x00297770]
	{ uint32_t ea = (uint32_t)(0x297770u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A4CE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A4C0, __imp__sub_0015A4C0)

X86_FUNC(__imp__sub_0015A4D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A4D0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A4D6 fdiv [0x001F82DC]
	{ uint32_t ea = (uint32_t)(0x1F82DCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A4DC fstp [0x00297768]
	{ uint32_t ea = (uint32_t)(0x297768u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A4E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A4D0, __imp__sub_0015A4D0)

X86_FUNC(__imp__sub_0015A4F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A4F0 fld [0x001F82DC]
	{ uint32_t ea = (uint32_t)(0x1F82DCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A4F6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A4FC fstp [0x0029776C]
	{ uint32_t ea = (uint32_t)(0x29776Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A502 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A4F0, __imp__sub_0015A4F0)

X86_FUNC(__imp__sub_0015A510) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A510 fld [0x001F82DC]
	{ uint32_t ea = (uint32_t)(0x1F82DCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A516 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A51C fstp [0x00297764]
	{ uint32_t ea = (uint32_t)(0x297764u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A522 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A510, __imp__sub_0015A510)

X86_FUNC(__imp__sub_0015A530) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A530 fld [0x001F82D0]
	{ uint32_t ea = (uint32_t)(0x1F82D0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A536 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A538 fstp [0x00297760]
	{ uint32_t ea = (uint32_t)(0x297760u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A53E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A530, __imp__sub_0015A530)

X86_FUNC(__imp__sub_0015A540) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A540 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A546 fdiv [0x001F82D0]
	{ uint32_t ea = (uint32_t)(0x1F82D0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A54C fstp [0x00297758]
	{ uint32_t ea = (uint32_t)(0x297758u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A552 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A540, __imp__sub_0015A540)

X86_FUNC(__imp__sub_0015A560) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A560 fld [0x001F82D0]
	{ uint32_t ea = (uint32_t)(0x1F82D0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A566 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A56C fstp [0x0029775C]
	{ uint32_t ea = (uint32_t)(0x29775Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A572 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A560, __imp__sub_0015A560)

X86_FUNC(__imp__sub_0015A580) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A580 fld [0x001F82D0]
	{ uint32_t ea = (uint32_t)(0x1F82D0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A586 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A58C fstp [0x00297754]
	{ uint32_t ea = (uint32_t)(0x297754u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A592 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A580, __imp__sub_0015A580)

X86_FUNC(__imp__sub_0015A5A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A5A0 fld [0x001F82B8]
	{ uint32_t ea = (uint32_t)(0x1F82B8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A5A6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A5A8 fstp [0x00297750]
	{ uint32_t ea = (uint32_t)(0x297750u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A5AE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A5A0, __imp__sub_0015A5A0)

X86_FUNC(__imp__sub_0015A5B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A5B0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A5B6 fdiv [0x001F82B8]
	{ uint32_t ea = (uint32_t)(0x1F82B8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A5BC fstp [0x00297748]
	{ uint32_t ea = (uint32_t)(0x297748u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A5C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A5B0, __imp__sub_0015A5B0)

X86_FUNC(__imp__sub_0015A5D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A5D0 fld [0x001F82B8]
	{ uint32_t ea = (uint32_t)(0x1F82B8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A5D6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A5DC fstp [0x0029774C]
	{ uint32_t ea = (uint32_t)(0x29774Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A5E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A5D0, __imp__sub_0015A5D0)

X86_FUNC(__imp__sub_0015A5F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A5F0 fld [0x001F82B8]
	{ uint32_t ea = (uint32_t)(0x1F82B8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A5F6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A5FC fstp [0x00297744]
	{ uint32_t ea = (uint32_t)(0x297744u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A602 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A5F0, __imp__sub_0015A5F0)

X86_FUNC(__imp__sub_0015A610) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A610 fld [0x001F82AC]
	{ uint32_t ea = (uint32_t)(0x1F82ACu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A616 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A618 fstp [0x00297740]
	{ uint32_t ea = (uint32_t)(0x297740u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A61E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A610, __imp__sub_0015A610)

X86_FUNC(__imp__sub_0015A620) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A620 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A626 fdiv [0x001F82AC]
	{ uint32_t ea = (uint32_t)(0x1F82ACu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A62C fstp [0x00297738]
	{ uint32_t ea = (uint32_t)(0x297738u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A632 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A620, __imp__sub_0015A620)

X86_FUNC(__imp__sub_0015A640) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A640 fld [0x001F82AC]
	{ uint32_t ea = (uint32_t)(0x1F82ACu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A646 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A64C fstp [0x0029773C]
	{ uint32_t ea = (uint32_t)(0x29773Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A652 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A640, __imp__sub_0015A640)

X86_FUNC(__imp__sub_0015A660) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A660 fld [0x001F82AC]
	{ uint32_t ea = (uint32_t)(0x1F82ACu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A666 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A66C fstp [0x00297734]
	{ uint32_t ea = (uint32_t)(0x297734u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A672 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A660, __imp__sub_0015A660)

X86_FUNC(__imp__sub_0015A680) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A680 fld [0x001F82A0]
	{ uint32_t ea = (uint32_t)(0x1F82A0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A686 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A688 fstp [0x00297730]
	{ uint32_t ea = (uint32_t)(0x297730u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A68E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A680, __imp__sub_0015A680)

X86_FUNC(__imp__sub_0015A690) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A690 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A696 fdiv [0x001F82A0]
	{ uint32_t ea = (uint32_t)(0x1F82A0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A69C fstp [0x00297728]
	{ uint32_t ea = (uint32_t)(0x297728u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A6A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A690, __imp__sub_0015A690)

X86_FUNC(__imp__sub_0015A6B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A6B0 fld [0x001F82A0]
	{ uint32_t ea = (uint32_t)(0x1F82A0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A6B6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A6BC fstp [0x0029772C]
	{ uint32_t ea = (uint32_t)(0x29772Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A6C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A6B0, __imp__sub_0015A6B0)

X86_FUNC(__imp__sub_0015A6D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A6D0 fld [0x001F82A0]
	{ uint32_t ea = (uint32_t)(0x1F82A0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A6D6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A6DC fstp [0x00297724]
	{ uint32_t ea = (uint32_t)(0x297724u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A6E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A6D0, __imp__sub_0015A6D0)

X86_FUNC(__imp__sub_0015A6F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A6F0 fld [0x001F8294]
	{ uint32_t ea = (uint32_t)(0x1F8294u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A6F6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A6F8 fstp [0x00297720]
	{ uint32_t ea = (uint32_t)(0x297720u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A6FE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A6F0, __imp__sub_0015A6F0)

X86_FUNC(__imp__sub_0015A700) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A700 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A706 fdiv [0x001F8294]
	{ uint32_t ea = (uint32_t)(0x1F8294u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A70C fstp [0x00297718]
	{ uint32_t ea = (uint32_t)(0x297718u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A712 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A700, __imp__sub_0015A700)

X86_FUNC(__imp__sub_0015A720) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A720 fld [0x001F8294]
	{ uint32_t ea = (uint32_t)(0x1F8294u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A726 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A72C fstp [0x0029771C]
	{ uint32_t ea = (uint32_t)(0x29771Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A732 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A720, __imp__sub_0015A720)

X86_FUNC(__imp__sub_0015A740) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A740 fld [0x001F8294]
	{ uint32_t ea = (uint32_t)(0x1F8294u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A746 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A74C fstp [0x00297714]
	{ uint32_t ea = (uint32_t)(0x297714u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A752 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A740, __imp__sub_0015A740)

X86_FUNC(__imp__sub_0015A760) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A760 fld [0x001F8274]
	{ uint32_t ea = (uint32_t)(0x1F8274u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A766 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A768 fstp [0x00297710]
	{ uint32_t ea = (uint32_t)(0x297710u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A76E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A760, __imp__sub_0015A760)

X86_FUNC(__imp__sub_0015A770) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A770 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A776 fdiv [0x001F8274]
	{ uint32_t ea = (uint32_t)(0x1F8274u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A77C fstp [0x00297708]
	{ uint32_t ea = (uint32_t)(0x297708u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A782 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A770, __imp__sub_0015A770)

X86_FUNC(__imp__sub_0015A790) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A790 fld [0x001F8274]
	{ uint32_t ea = (uint32_t)(0x1F8274u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A796 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A79C fstp [0x0029770C]
	{ uint32_t ea = (uint32_t)(0x29770Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A7A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A790, __imp__sub_0015A790)

X86_FUNC(__imp__sub_0015A7B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A7B0 fld [0x001F8274]
	{ uint32_t ea = (uint32_t)(0x1F8274u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A7B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A7BC fstp [0x00297704]
	{ uint32_t ea = (uint32_t)(0x297704u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A7C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A7B0, __imp__sub_0015A7B0)

X86_FUNC(__imp__sub_0015A7D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A7D0 push 0x15B950
	{ uint32_t v = (uint32_t)(0x15B950u); X86_PUSH32(v); }
	// 0015A7D5 call 0x00028443
	X86_PUSH32(0x15A7DAu); sub_00028443(ctx, base);
	// 0015A7DA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015A7DB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A7D0, __imp__sub_0015A7D0)

X86_FUNC(__imp__sub_0015A7E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A7E0 fld [0x001F8268]
	{ uint32_t ea = (uint32_t)(0x1F8268u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A7E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A7E8 fstp [0x00297700]
	{ uint32_t ea = (uint32_t)(0x297700u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A7EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A7E0, __imp__sub_0015A7E0)

X86_FUNC(__imp__sub_0015A7F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A7F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A7F6 fdiv [0x001F8268]
	{ uint32_t ea = (uint32_t)(0x1F8268u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A7FC fstp [0x002976F8]
	{ uint32_t ea = (uint32_t)(0x2976F8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A802 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A7F0, __imp__sub_0015A7F0)

X86_FUNC(__imp__sub_0015A810) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A810 fld [0x001F8268]
	{ uint32_t ea = (uint32_t)(0x1F8268u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A816 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A81C fstp [0x002976FC]
	{ uint32_t ea = (uint32_t)(0x2976FCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A822 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A810, __imp__sub_0015A810)

X86_FUNC(__imp__sub_0015A830) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A830 fld [0x001F8268]
	{ uint32_t ea = (uint32_t)(0x1F8268u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A836 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A83C fstp [0x002976F4]
	{ uint32_t ea = (uint32_t)(0x2976F4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A842 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A830, __imp__sub_0015A830)

X86_FUNC(__imp__sub_0015A850) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A850 fld [0x001F825C]
	{ uint32_t ea = (uint32_t)(0x1F825Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A856 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A858 fstp [0x002976F0]
	{ uint32_t ea = (uint32_t)(0x2976F0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A85E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A850, __imp__sub_0015A850)

X86_FUNC(__imp__sub_0015A860) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A860 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A866 fdiv [0x001F825C]
	{ uint32_t ea = (uint32_t)(0x1F825Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A86C fstp [0x002976E8]
	{ uint32_t ea = (uint32_t)(0x2976E8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A872 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A860, __imp__sub_0015A860)

X86_FUNC(__imp__sub_0015A880) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A880 fld [0x001F825C]
	{ uint32_t ea = (uint32_t)(0x1F825Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A886 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A88C fstp [0x002976EC]
	{ uint32_t ea = (uint32_t)(0x2976ECu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A892 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A880, __imp__sub_0015A880)

X86_FUNC(__imp__sub_0015A8A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A8A0 fld [0x001F825C]
	{ uint32_t ea = (uint32_t)(0x1F825Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A8A6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A8AC fstp [0x002976E4]
	{ uint32_t ea = (uint32_t)(0x2976E4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A8B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A8A0, __imp__sub_0015A8A0)

X86_FUNC(__imp__sub_0015A8C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A8C0 fld [0x001F8250]
	{ uint32_t ea = (uint32_t)(0x1F8250u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A8C6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A8C8 fstp [0x002976E0]
	{ uint32_t ea = (uint32_t)(0x2976E0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A8CE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A8C0, __imp__sub_0015A8C0)

X86_FUNC(__imp__sub_0015A8D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A8D0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A8D6 fdiv [0x001F8250]
	{ uint32_t ea = (uint32_t)(0x1F8250u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A8DC fstp [0x002976D8]
	{ uint32_t ea = (uint32_t)(0x2976D8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A8E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A8D0, __imp__sub_0015A8D0)

X86_FUNC(__imp__sub_0015A8F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A8F0 fld [0x001F8250]
	{ uint32_t ea = (uint32_t)(0x1F8250u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A8F6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A8FC fstp [0x002976DC]
	{ uint32_t ea = (uint32_t)(0x2976DCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A902 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A8F0, __imp__sub_0015A8F0)

X86_FUNC(__imp__sub_0015A910) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A910 fld [0x001F8250]
	{ uint32_t ea = (uint32_t)(0x1F8250u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A916 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A91C fstp [0x002976D4]
	{ uint32_t ea = (uint32_t)(0x2976D4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A922 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A910, __imp__sub_0015A910)

X86_FUNC(__imp__sub_0015A930) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A930 fld [0x001F8244]
	{ uint32_t ea = (uint32_t)(0x1F8244u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A936 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A938 fstp [0x002976D0]
	{ uint32_t ea = (uint32_t)(0x2976D0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A93E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A930, __imp__sub_0015A930)

X86_FUNC(__imp__sub_0015A940) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A940 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A946 fdiv [0x001F8244]
	{ uint32_t ea = (uint32_t)(0x1F8244u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A94C fstp [0x002976C8]
	{ uint32_t ea = (uint32_t)(0x2976C8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A952 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A940, __imp__sub_0015A940)

X86_FUNC(__imp__sub_0015A960) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A960 fld [0x001F8244]
	{ uint32_t ea = (uint32_t)(0x1F8244u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A966 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A96C fstp [0x002976CC]
	{ uint32_t ea = (uint32_t)(0x2976CCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A972 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A960, __imp__sub_0015A960)

X86_FUNC(__imp__sub_0015A980) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A980 fld [0x001F8244]
	{ uint32_t ea = (uint32_t)(0x1F8244u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A986 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A98C fstp [0x002976C4]
	{ uint32_t ea = (uint32_t)(0x2976C4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A992 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A980, __imp__sub_0015A980)

X86_FUNC(__imp__sub_0015A9A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A9A0 fld [0x001F8238]
	{ uint32_t ea = (uint32_t)(0x1F8238u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A9A6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015A9A8 fstp [0x002976C0]
	{ uint32_t ea = (uint32_t)(0x2976C0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A9AE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A9A0, __imp__sub_0015A9A0)

X86_FUNC(__imp__sub_0015A9B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A9B0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A9B6 fdiv [0x001F8238]
	{ uint32_t ea = (uint32_t)(0x1F8238u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015A9BC fstp [0x002976B8]
	{ uint32_t ea = (uint32_t)(0x2976B8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A9C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A9B0, __imp__sub_0015A9B0)

X86_FUNC(__imp__sub_0015A9D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A9D0 fld [0x001F8238]
	{ uint32_t ea = (uint32_t)(0x1F8238u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A9D6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A9DC fstp [0x002976BC]
	{ uint32_t ea = (uint32_t)(0x2976BCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015A9E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A9D0, __imp__sub_0015A9D0)

X86_FUNC(__imp__sub_0015A9F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015A9F0 fld [0x001F8238]
	{ uint32_t ea = (uint32_t)(0x1F8238u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015A9F6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015A9FC fstp [0x002976B4]
	{ uint32_t ea = (uint32_t)(0x2976B4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AA02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015A9F0, __imp__sub_0015A9F0)

X86_FUNC(__imp__sub_0015AA10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AA10 fld [0x001F822C]
	{ uint32_t ea = (uint32_t)(0x1F822Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AA16 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015AA18 fstp [0x002976B0]
	{ uint32_t ea = (uint32_t)(0x2976B0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AA1E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AA10, __imp__sub_0015AA10)

X86_FUNC(__imp__sub_0015AA20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AA20 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AA26 fdiv [0x001F822C]
	{ uint32_t ea = (uint32_t)(0x1F822Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015AA2C fstp [0x002976A8]
	{ uint32_t ea = (uint32_t)(0x2976A8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AA32 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AA20, __imp__sub_0015AA20)

X86_FUNC(__imp__sub_0015AA40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AA40 fld [0x001F822C]
	{ uint32_t ea = (uint32_t)(0x1F822Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AA46 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AA4C fstp [0x002976AC]
	{ uint32_t ea = (uint32_t)(0x2976ACu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AA52 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AA40, __imp__sub_0015AA40)

X86_FUNC(__imp__sub_0015AA60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AA60 fld [0x001F822C]
	{ uint32_t ea = (uint32_t)(0x1F822Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AA66 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AA6C fstp [0x002976A4]
	{ uint32_t ea = (uint32_t)(0x2976A4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AA72 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AA60, __imp__sub_0015AA60)

X86_FUNC(__imp__sub_0015AA80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AA80 fld [0x001F8220]
	{ uint32_t ea = (uint32_t)(0x1F8220u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AA86 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015AA88 fstp [0x002976A0]
	{ uint32_t ea = (uint32_t)(0x2976A0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AA8E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AA80, __imp__sub_0015AA80)

X86_FUNC(__imp__sub_0015AA90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AA90 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AA96 fdiv [0x001F8220]
	{ uint32_t ea = (uint32_t)(0x1F8220u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015AA9C fstp [0x00297698]
	{ uint32_t ea = (uint32_t)(0x297698u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AAA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AA90, __imp__sub_0015AA90)

X86_FUNC(__imp__sub_0015AAB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AAB0 fld [0x001F8220]
	{ uint32_t ea = (uint32_t)(0x1F8220u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AAB6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AABC fstp [0x0029769C]
	{ uint32_t ea = (uint32_t)(0x29769Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AAC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AAB0, __imp__sub_0015AAB0)

X86_FUNC(__imp__sub_0015AAD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AAD0 fld [0x001F8220]
	{ uint32_t ea = (uint32_t)(0x1F8220u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AAD6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AADC fstp [0x00297694]
	{ uint32_t ea = (uint32_t)(0x297694u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AAE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AAD0, __imp__sub_0015AAD0)

X86_FUNC(__imp__sub_0015AAF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AAF0 fld [0x001F8214]
	{ uint32_t ea = (uint32_t)(0x1F8214u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AAF6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015AAF8 fstp [0x00297690]
	{ uint32_t ea = (uint32_t)(0x297690u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AAFE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AAF0, __imp__sub_0015AAF0)

X86_FUNC(__imp__sub_0015AB00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AB00 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AB06 fdiv [0x001F8214]
	{ uint32_t ea = (uint32_t)(0x1F8214u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015AB0C fstp [0x00297688]
	{ uint32_t ea = (uint32_t)(0x297688u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AB12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AB00, __imp__sub_0015AB00)

X86_FUNC(__imp__sub_0015AB20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AB20 fld [0x001F8214]
	{ uint32_t ea = (uint32_t)(0x1F8214u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AB26 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AB2C fstp [0x0029768C]
	{ uint32_t ea = (uint32_t)(0x29768Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AB32 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AB20, __imp__sub_0015AB20)

X86_FUNC(__imp__sub_0015AB40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AB40 fld [0x001F8214]
	{ uint32_t ea = (uint32_t)(0x1F8214u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AB46 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AB4C fstp [0x00297684]
	{ uint32_t ea = (uint32_t)(0x297684u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AB52 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AB40, __imp__sub_0015AB40)

X86_FUNC(__imp__sub_0015AB60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AB60 fld [0x001F8208]
	{ uint32_t ea = (uint32_t)(0x1F8208u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AB66 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015AB68 fstp [0x00297680]
	{ uint32_t ea = (uint32_t)(0x297680u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AB6E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AB60, __imp__sub_0015AB60)

X86_FUNC(__imp__sub_0015AB70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AB70 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AB76 fdiv [0x001F8208]
	{ uint32_t ea = (uint32_t)(0x1F8208u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015AB7C fstp [0x00297678]
	{ uint32_t ea = (uint32_t)(0x297678u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AB82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AB70, __imp__sub_0015AB70)

X86_FUNC(__imp__sub_0015AB90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AB90 fld [0x001F8208]
	{ uint32_t ea = (uint32_t)(0x1F8208u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AB96 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AB9C fstp [0x0029767C]
	{ uint32_t ea = (uint32_t)(0x29767Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015ABA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AB90, __imp__sub_0015AB90)

X86_FUNC(__imp__sub_0015ABB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015ABB0 fld [0x001F8208]
	{ uint32_t ea = (uint32_t)(0x1F8208u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015ABB6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015ABBC fstp [0x00297674]
	{ uint32_t ea = (uint32_t)(0x297674u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015ABC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015ABB0, __imp__sub_0015ABB0)

X86_FUNC(__imp__sub_0015ABD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015ABD0 fld [0x001F81FC]
	{ uint32_t ea = (uint32_t)(0x1F81FCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015ABD6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015ABD8 fstp [0x00297670]
	{ uint32_t ea = (uint32_t)(0x297670u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015ABDE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015ABD0, __imp__sub_0015ABD0)

X86_FUNC(__imp__sub_0015ABE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015ABE0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015ABE6 fdiv [0x001F81FC]
	{ uint32_t ea = (uint32_t)(0x1F81FCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015ABEC fstp [0x00297668]
	{ uint32_t ea = (uint32_t)(0x297668u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015ABF2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015ABE0, __imp__sub_0015ABE0)

X86_FUNC(__imp__sub_0015AC00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AC00 fld [0x001F81FC]
	{ uint32_t ea = (uint32_t)(0x1F81FCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AC06 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AC0C fstp [0x0029766C]
	{ uint32_t ea = (uint32_t)(0x29766Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AC12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AC00, __imp__sub_0015AC00)

X86_FUNC(__imp__sub_0015AC20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AC20 fld [0x001F81FC]
	{ uint32_t ea = (uint32_t)(0x1F81FCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AC26 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AC2C fstp [0x00297664]
	{ uint32_t ea = (uint32_t)(0x297664u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AC32 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AC20, __imp__sub_0015AC20)

X86_FUNC(__imp__sub_0015AC40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AC40 fld [0x001F81F0]
	{ uint32_t ea = (uint32_t)(0x1F81F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AC46 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015AC48 fstp [0x00297660]
	{ uint32_t ea = (uint32_t)(0x297660u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AC4E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AC40, __imp__sub_0015AC40)

X86_FUNC(__imp__sub_0015AC50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AC50 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AC56 fdiv [0x001F81F0]
	{ uint32_t ea = (uint32_t)(0x1F81F0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015AC5C fstp [0x00297640]
	{ uint32_t ea = (uint32_t)(0x297640u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AC62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AC50, __imp__sub_0015AC50)

X86_FUNC(__imp__sub_0015AC70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AC70 fld [0x001F81F0]
	{ uint32_t ea = (uint32_t)(0x1F81F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AC76 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AC7C fstp [0x0029765C]
	{ uint32_t ea = (uint32_t)(0x29765Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AC82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AC70, __imp__sub_0015AC70)

X86_FUNC(__imp__sub_0015AC90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AC90 fld [0x001F81F0]
	{ uint32_t ea = (uint32_t)(0x1F81F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AC96 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AC9C fstp [0x0029763C]
	{ uint32_t ea = (uint32_t)(0x29763Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015ACA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AC90, __imp__sub_0015AC90)

X86_FUNC(__imp__sub_0015ACB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015ACB0 fld [0x001F81D0]
	{ uint32_t ea = (uint32_t)(0x1F81D0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015ACB6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015ACB8 fstp [0x00297638]
	{ uint32_t ea = (uint32_t)(0x297638u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015ACBE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015ACB0, __imp__sub_0015ACB0)

X86_FUNC(__imp__sub_0015ACC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015ACC0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015ACC6 fdiv [0x001F81D0]
	{ uint32_t ea = (uint32_t)(0x1F81D0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015ACCC fstp [0x00297630]
	{ uint32_t ea = (uint32_t)(0x297630u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015ACD2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015ACC0, __imp__sub_0015ACC0)

X86_FUNC(__imp__sub_0015ACE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015ACE0 fld [0x001F81D0]
	{ uint32_t ea = (uint32_t)(0x1F81D0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015ACE6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015ACEC fstp [0x00297634]
	{ uint32_t ea = (uint32_t)(0x297634u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015ACF2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015ACE0, __imp__sub_0015ACE0)

X86_FUNC(__imp__sub_0015AD00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AD00 fld [0x001F81D0]
	{ uint32_t ea = (uint32_t)(0x1F81D0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AD06 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AD0C fstp [0x0029762C]
	{ uint32_t ea = (uint32_t)(0x29762Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AD12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AD00, __imp__sub_0015AD00)

X86_FUNC(__imp__sub_0015AD20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AD20 fld [0x001F81C4]
	{ uint32_t ea = (uint32_t)(0x1F81C4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AD26 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015AD28 fstp [0x00297628]
	{ uint32_t ea = (uint32_t)(0x297628u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AD2E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AD20, __imp__sub_0015AD20)

X86_FUNC(__imp__sub_0015AD30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AD30 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AD36 fdiv [0x001F81C4]
	{ uint32_t ea = (uint32_t)(0x1F81C4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015AD3C fstp [0x00297620]
	{ uint32_t ea = (uint32_t)(0x297620u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AD42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AD30, __imp__sub_0015AD30)

X86_FUNC(__imp__sub_0015AD50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AD50 fld [0x001F81C4]
	{ uint32_t ea = (uint32_t)(0x1F81C4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AD56 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AD5C fstp [0x00297624]
	{ uint32_t ea = (uint32_t)(0x297624u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AD62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AD50, __imp__sub_0015AD50)

X86_FUNC(__imp__sub_0015AD70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AD70 fld [0x001F81C4]
	{ uint32_t ea = (uint32_t)(0x1F81C4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AD76 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AD7C fstp [0x0029761C]
	{ uint32_t ea = (uint32_t)(0x29761Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AD82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AD70, __imp__sub_0015AD70)

X86_FUNC(__imp__sub_0015AD90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AD90 fld [0x001F81A8]
	{ uint32_t ea = (uint32_t)(0x1F81A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AD96 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015AD98 fstp [0x00297618]
	{ uint32_t ea = (uint32_t)(0x297618u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AD9E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AD90, __imp__sub_0015AD90)

X86_FUNC(__imp__sub_0015ADA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015ADA0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015ADA6 fdiv [0x001F81A8]
	{ uint32_t ea = (uint32_t)(0x1F81A8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015ADAC fstp [0x00297610]
	{ uint32_t ea = (uint32_t)(0x297610u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015ADB2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015ADA0, __imp__sub_0015ADA0)

X86_FUNC(__imp__sub_0015ADC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015ADC0 fld [0x001F81A8]
	{ uint32_t ea = (uint32_t)(0x1F81A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015ADC6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015ADCC fstp [0x00297614]
	{ uint32_t ea = (uint32_t)(0x297614u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015ADD2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015ADC0, __imp__sub_0015ADC0)

X86_FUNC(__imp__sub_0015ADE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015ADE0 fld [0x001F81A8]
	{ uint32_t ea = (uint32_t)(0x1F81A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015ADE6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015ADEC fstp [0x0029760C]
	{ uint32_t ea = (uint32_t)(0x29760Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015ADF2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015ADE0, __imp__sub_0015ADE0)

X86_FUNC(__imp__sub_0015AE00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AE00 fld [0x001F8198]
	{ uint32_t ea = (uint32_t)(0x1F8198u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AE06 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015AE08 fstp [0x00297608]
	{ uint32_t ea = (uint32_t)(0x297608u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AE0E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AE00, __imp__sub_0015AE00)

X86_FUNC(__imp__sub_0015AE10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AE10 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AE16 fdiv [0x001F8198]
	{ uint32_t ea = (uint32_t)(0x1F8198u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015AE1C fstp [0x00297600]
	{ uint32_t ea = (uint32_t)(0x297600u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AE22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AE10, __imp__sub_0015AE10)

X86_FUNC(__imp__sub_0015AE30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AE30 fld [0x001F8198]
	{ uint32_t ea = (uint32_t)(0x1F8198u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AE36 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AE3C fstp [0x00297604]
	{ uint32_t ea = (uint32_t)(0x297604u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AE42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AE30, __imp__sub_0015AE30)

X86_FUNC(__imp__sub_0015AE50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AE50 fld [0x001F8198]
	{ uint32_t ea = (uint32_t)(0x1F8198u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AE56 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AE5C fstp [0x002975FC]
	{ uint32_t ea = (uint32_t)(0x2975FCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AE62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AE50, __imp__sub_0015AE50)

X86_FUNC(__imp__sub_0015AE70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AE70 fld [0x001F818C]
	{ uint32_t ea = (uint32_t)(0x1F818Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AE76 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015AE78 fstp [0x002975F8]
	{ uint32_t ea = (uint32_t)(0x2975F8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AE7E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AE70, __imp__sub_0015AE70)

X86_FUNC(__imp__sub_0015AE80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AE80 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AE86 fdiv [0x001F818C]
	{ uint32_t ea = (uint32_t)(0x1F818Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015AE8C fstp [0x002975F0]
	{ uint32_t ea = (uint32_t)(0x2975F0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AE92 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AE80, __imp__sub_0015AE80)

X86_FUNC(__imp__sub_0015AEA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AEA0 fld [0x001F818C]
	{ uint32_t ea = (uint32_t)(0x1F818Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AEA6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AEAC fstp [0x002975F4]
	{ uint32_t ea = (uint32_t)(0x2975F4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AEB2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AEA0, __imp__sub_0015AEA0)

X86_FUNC(__imp__sub_0015AEC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AEC0 fld [0x001F818C]
	{ uint32_t ea = (uint32_t)(0x1F818Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AEC6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AECC fstp [0x002975EC]
	{ uint32_t ea = (uint32_t)(0x2975ECu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AED2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AEC0, __imp__sub_0015AEC0)

X86_FUNC(__imp__sub_0015AEE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AEE0 fld [0x001F8180]
	{ uint32_t ea = (uint32_t)(0x1F8180u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AEE6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015AEE8 fstp [0x002975E8]
	{ uint32_t ea = (uint32_t)(0x2975E8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AEEE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AEE0, __imp__sub_0015AEE0)

X86_FUNC(__imp__sub_0015AEF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AEF0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AEF6 fdiv [0x001F8180]
	{ uint32_t ea = (uint32_t)(0x1F8180u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015AEFC fstp [0x002975E0]
	{ uint32_t ea = (uint32_t)(0x2975E0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AF02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AEF0, __imp__sub_0015AEF0)

X86_FUNC(__imp__sub_0015AF10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AF10 fld [0x001F8180]
	{ uint32_t ea = (uint32_t)(0x1F8180u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AF16 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AF1C fstp [0x002975E4]
	{ uint32_t ea = (uint32_t)(0x2975E4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AF22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AF10, __imp__sub_0015AF10)

X86_FUNC(__imp__sub_0015AF30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AF30 fld [0x001F8180]
	{ uint32_t ea = (uint32_t)(0x1F8180u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015AF36 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015AF3C fstp [0x002975DC]
	{ uint32_t ea = (uint32_t)(0x2975DCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015AF42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AF30, __imp__sub_0015AF30)

X86_FUNC(__imp__sub_0015AF50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AF50 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AF50, __imp__sub_0015AF50)

X86_FUNC(__imp__sub_0015AF60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AF60 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AF60, __imp__sub_0015AF60)

X86_FUNC(__imp__sub_0015AF70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AF70 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AF70, __imp__sub_0015AF70)

X86_FUNC(__imp__sub_0015AF80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AF80 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AF80, __imp__sub_0015AF80)

X86_FUNC(__imp__sub_0015AF90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AF90 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AF90, __imp__sub_0015AF90)

X86_FUNC(__imp__sub_0015AFA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AFA0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AFA0, __imp__sub_0015AFA0)

X86_FUNC(__imp__sub_0015AFB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AFB0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AFB0, __imp__sub_0015AFB0)

X86_FUNC(__imp__sub_0015AFC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AFC0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AFC0, __imp__sub_0015AFC0)

X86_FUNC(__imp__sub_0015AFD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AFD0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AFD0, __imp__sub_0015AFD0)

X86_FUNC(__imp__sub_0015AFE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AFE0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AFE0, __imp__sub_0015AFE0)

X86_FUNC(__imp__sub_0015AFF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015AFF0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015AFF0, __imp__sub_0015AFF0)

X86_FUNC(__imp__sub_0015B000) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B000 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B000, __imp__sub_0015B000)

X86_FUNC(__imp__sub_0015B010) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B010 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B010, __imp__sub_0015B010)

X86_FUNC(__imp__sub_0015B020) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B020 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B020, __imp__sub_0015B020)

X86_FUNC(__imp__sub_0015B030) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B030 mov eax, [0x002A0100]
	{ uint32_t ea = (uint32_t)(0x2A0100u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B035 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B037 jz 0x0015B043
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B043; }
	// 0015B039 push 0x2A0100
	{ uint32_t v = (uint32_t)(0x2A0100u); X86_PUSH32(v); }
	// 0015B03E call 0x0006B740
	X86_PUSH32(0x15B043u); sub_0006B740(ctx, base);
loc_0015B043:
	// 0015B043 mov eax, [0x002A0118]
	{ uint32_t ea = (uint32_t)(0x2A0118u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B048 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B04A jz 0x0015B05F
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B05F; }
	// 0015B04C push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B04D call 0x00028347
	X86_PUSH32(0x15B052u); sub_00028347(ctx, base);
	// 0015B052 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B055 mov dword ptr [0x002A0118], 0x00
	{ uint32_t ea = (uint32_t)(0x2A0118u); X86_MEM32(ea) = (uint32_t)(0x0u); }
loc_0015B05F:
	// 0015B05F cmp dword ptr [0x002A0130], 0x7FFFFFFF
	{ uint32_t ea = (uint32_t)(0x2A0130u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x7FFFFFFFu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B069 jz 0x0015B075
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B075; }
	// 0015B06B push 0x2A0130
	{ uint32_t v = (uint32_t)(0x2A0130u); X86_PUSH32(v); }
	// 0015B070 call 0x0006B160
	X86_PUSH32(0x15B075u); sub_0006B160(ctx, base);
loc_0015B075:
	// 0015B075 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B030, __imp__sub_0015B030)

X86_FUNC(__imp__sub_0015B080) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B080 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B080, __imp__sub_0015B080)

X86_FUNC(__imp__sub_0015B090) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B090 mov eax, [0x0029FEB8]
	{ uint32_t ea = (uint32_t)(0x29FEB8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B095 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015B096 xor esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a ^ b); ctx.esi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B098 cmp eax, esi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B09A jz 0x0015B0AB
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B0AB; }
	// 0015B09C push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B09D call 0x00028347
	X86_PUSH32(0x15B0A2u); sub_00028347(ctx, base);
	// 0015B0A2 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B0A5 mov [0x0029FEB8], esi
	{ uint32_t ea = (uint32_t)(0x29FEB8u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
loc_0015B0AB:
	// 0015B0AB mov eax, [0x0029FEB4]
	{ uint32_t ea = (uint32_t)(0x29FEB4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B0B0 cmp eax, esi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B0B2 jz 0x0015B0C3
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B0C3; }
	// 0015B0B4 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B0B5 call 0x00028347
	X86_PUSH32(0x15B0BAu); sub_00028347(ctx, base);
	// 0015B0BA add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B0BD mov [0x0029FEB4], esi
	{ uint32_t ea = (uint32_t)(0x29FEB4u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
loc_0015B0C3:
	// 0015B0C3 mov [0x0029FEA8], esi
	{ uint32_t ea = (uint32_t)(0x29FEA8u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 0015B0C9 mov [0x0029FEAC], esi
	{ uint32_t ea = (uint32_t)(0x29FEACu); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 0015B0CF mov [0x0029FEB0], esi
	{ uint32_t ea = (uint32_t)(0x29FEB0u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 0015B0D5 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 0015B0D6 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B090, __imp__sub_0015B090)

X86_FUNC(__imp__sub_0015B0E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B0E0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B0E0, __imp__sub_0015B0E0)

X86_FUNC(__imp__sub_0015B0F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B0F0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B0F0, __imp__sub_0015B0F0)

X86_FUNC(__imp__sub_0015B100) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B100 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B100, __imp__sub_0015B100)

X86_FUNC(__imp__sub_0015B110) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B110 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B110, __imp__sub_0015B110)

X86_FUNC(__imp__sub_0015B120) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B120 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 0015B121 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015B122 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0015B123 mov esi, 0x29F9BC
	{ ctx.esi = (uint32_t)(0x29F9BCu); }
	// 0015B128 mov ebx, 0x02
	{ ctx.ebx = (uint32_t)(0x2u); }
	// 0015B12D xor edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a ^ b); ctx.edi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B12F nop
loc_0015B130:
	// 0015B130 mov eax, [esi-0x10]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFF0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B133 sub esi, 0x14
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a - b); ctx.esi = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B136 cmp eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B138 jz 0x0015B146
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B146; }
	// 0015B13A push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B13B call 0x00028347
	X86_PUSH32(0x15B140u); sub_00028347(ctx, base);
	// 0015B140 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B143 mov [esi+0x04], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
loc_0015B146:
	// 0015B146 mov eax, [esi]
	{ uint32_t ea = (uint32_t)(ctx.esi); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B148 cmp eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B14A jz 0x0015B157
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B157; }
	// 0015B14C push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B14D call 0x00028347
	X86_PUSH32(0x15B152u); sub_00028347(ctx, base);
	// 0015B152 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B155 mov [esi], edi
	{ uint32_t ea = (uint32_t)(ctx.esi); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
loc_0015B157:
	// 0015B157 dec ebx
	{ uint32_t a = (uint32_t)(ctx.ebx);  uint32_t r = (uint32_t)(a - 1); ctx.ebx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B158 mov [esi-0x0C], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFF4u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 0015B15B mov [esi-0x08], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 0015B15E mov [esi-0x04], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 0015B161 jnz 0x0015B130
	if (!zf) { X86_BARRIER(); goto loc_0015B130; }
	// 0015B163 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 0015B164 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 0015B165 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 0015B166 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B120, __imp__sub_0015B120)

X86_FUNC(__imp__sub_0015B170) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B170 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B170, __imp__sub_0015B170)

X86_FUNC(__imp__sub_0015B180) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B180 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B180, __imp__sub_0015B180)

X86_FUNC(__imp__sub_0015B190) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B190 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B190, __imp__sub_0015B190)

X86_FUNC(__imp__sub_0015B1A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B1A0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B1A0, __imp__sub_0015B1A0)

X86_FUNC(__imp__sub_0015B1B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B1B0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B1B0, __imp__sub_0015B1B0)

X86_FUNC(__imp__sub_0015B1C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B1C0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B1C0, __imp__sub_0015B1C0)

X86_FUNC(__imp__sub_0015B1D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B1D0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B1D0, __imp__sub_0015B1D0)

X86_FUNC(__imp__sub_0015B1E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B1E0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B1E0, __imp__sub_0015B1E0)

X86_FUNC(__imp__sub_0015B1F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B1F0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B1F0, __imp__sub_0015B1F0)

X86_FUNC(__imp__sub_0015B200) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B200 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B200, __imp__sub_0015B200)

X86_FUNC(__imp__sub_0015B210) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B210 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B210, __imp__sub_0015B210)

X86_FUNC(__imp__sub_0015B220) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B220 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B220, __imp__sub_0015B220)

X86_FUNC(__imp__sub_0015B230) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B230 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B230, __imp__sub_0015B230)

X86_FUNC(__imp__sub_0015B240) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B240 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B240, __imp__sub_0015B240)

X86_FUNC(__imp__sub_0015B250) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B250 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B250, __imp__sub_0015B250)

X86_FUNC(__imp__sub_0015B260) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B260 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B260, __imp__sub_0015B260)

X86_FUNC(__imp__sub_0015B270) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B270 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B270, __imp__sub_0015B270)

X86_FUNC(__imp__sub_0015B280) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B280 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B280, __imp__sub_0015B280)

X86_FUNC(__imp__sub_0015B290) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B290 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B290, __imp__sub_0015B290)

X86_FUNC(__imp__sub_0015B2A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B2A0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B2A0, __imp__sub_0015B2A0)

X86_FUNC(__imp__sub_0015B2B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B2B0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B2B0, __imp__sub_0015B2B0)

X86_FUNC(__imp__sub_0015B2C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B2C0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B2C0, __imp__sub_0015B2C0)

X86_FUNC(__imp__sub_0015B2D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B2D0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B2D0, __imp__sub_0015B2D0)

X86_FUNC(__imp__sub_0015B2E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B2E0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B2E0, __imp__sub_0015B2E0)

X86_FUNC(__imp__sub_0015B2F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B2F0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B2F0, __imp__sub_0015B2F0)

X86_FUNC(__imp__sub_0015B300) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B300 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B300, __imp__sub_0015B300)

X86_FUNC(__imp__sub_0015B310) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B310 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B310, __imp__sub_0015B310)

X86_FUNC(__imp__sub_0015B320) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B320 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B320, __imp__sub_0015B320)

X86_FUNC(__imp__sub_0015B330) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B330 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B330, __imp__sub_0015B330)

X86_FUNC(__imp__sub_0015B340) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B340 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B340, __imp__sub_0015B340)

X86_FUNC(__imp__sub_0015B350) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B350 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 0015B351 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015B352 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0015B353 mov esi, 0x29E65C
	{ ctx.esi = (uint32_t)(0x29E65Cu); }
	// 0015B358 mov ebx, 0x03
	{ ctx.ebx = (uint32_t)(0x3u); }
	// 0015B35D xor edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a ^ b); ctx.edi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B35F nop
loc_0015B360:
	// 0015B360 mov eax, [esi-0x10]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFF0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B363 sub esi, 0x14
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a - b); ctx.esi = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B366 cmp eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B368 jz 0x0015B376
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B376; }
	// 0015B36A push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B36B call 0x00028347
	X86_PUSH32(0x15B370u); sub_00028347(ctx, base);
	// 0015B370 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B373 mov [esi+0x04], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
loc_0015B376:
	// 0015B376 mov eax, [esi]
	{ uint32_t ea = (uint32_t)(ctx.esi); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B378 cmp eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B37A jz 0x0015B387
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B387; }
	// 0015B37C push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B37D call 0x00028347
	X86_PUSH32(0x15B382u); sub_00028347(ctx, base);
	// 0015B382 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B385 mov [esi], edi
	{ uint32_t ea = (uint32_t)(ctx.esi); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
loc_0015B387:
	// 0015B387 dec ebx
	{ uint32_t a = (uint32_t)(ctx.ebx);  uint32_t r = (uint32_t)(a - 1); ctx.ebx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B388 mov [esi-0x0C], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFF4u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 0015B38B mov [esi-0x08], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 0015B38E mov [esi-0x04], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 0015B391 jnz 0x0015B360
	if (!zf) { X86_BARRIER(); goto loc_0015B360; }
	// 0015B393 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 0015B394 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 0015B395 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 0015B396 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B350, __imp__sub_0015B350)

X86_FUNC(__imp__sub_0015B3A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B3A0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B3A0, __imp__sub_0015B3A0)

X86_FUNC(__imp__sub_0015B3B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B3B0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B3B0, __imp__sub_0015B3B0)

X86_FUNC(__imp__sub_0015B3C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B3C0 mov eax, 0x29E5D8
	{ ctx.eax = (uint32_t)(0x29E5D8u); }
	// 0015B3C5 mov ecx, 0x08
	{ ctx.ecx = (uint32_t)(0x8u); }
	// 0015B3CA lea ebx, [ebx]
	ctx.ebx = (uint32_t)((uint32_t)(ctx.ebx));
loc_0015B3D0:
	// 0015B3D0 sub eax, 0x3C
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x3Cu); uint32_t r = (uint32_t)(a - b); ctx.eax = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B3D3 dec ecx
	{ uint32_t a = (uint32_t)(ctx.ecx);  uint32_t r = (uint32_t)(a - 1); ctx.ecx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B3D4 mov dword ptr [eax], 0x204398
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(0x204398u); }
	// 0015B3DA jnz 0x0015B3D0
	if (!zf) { X86_BARRIER(); goto loc_0015B3D0; }
	// 0015B3DC ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B3C0, __imp__sub_0015B3C0)

X86_FUNC(__imp__sub_0015B3E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B3E0 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015B3E1 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0015B3E2 mov esi, 0x29E404
	{ ctx.esi = (uint32_t)(0x29E404u); }
	// 0015B3E7 mov edi, 0x04
	{ ctx.edi = (uint32_t)(0x4u); }
	// 0015B3EC lea esp, [esp]
	ctx.esp = (uint32_t)((uint32_t)(ctx.esp));
loc_0015B3F0:
	// 0015B3F0 sub esi, 0x494
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(0x494u); uint32_t r = (uint32_t)(a - b); ctx.esi = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B3F6 mov ecx, [esi-0x18]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFE8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015B3F9 test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B3FB lea eax, [esi-0x18]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esi + 0xFFFFFFE8u));
	// 0015B3FE jz 0x0015B406
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B406; }
	// 0015B400 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B401 call 0x0006B740
	X86_PUSH32(0x15B406u); sub_0006B740(ctx, base);
loc_0015B406:
	// 0015B406 mov eax, [esi]
	{ uint32_t ea = (uint32_t)(ctx.esi); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B408 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B40A jz 0x0015B41B
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B41B; }
	// 0015B40C push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B40D call 0x00028347
	X86_PUSH32(0x15B412u); sub_00028347(ctx, base);
	// 0015B412 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B415 mov dword ptr [esi], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esi); X86_MEM32(ea) = (uint32_t)(0x0u); }
loc_0015B41B:
	// 0015B41B mov ecx, [esi+0x18]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x18u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015B41E cmp ecx, 0x7FFFFFFF
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(0x7FFFFFFFu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B424 lea eax, [esi+0x18]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esi + 0x18u));
	// 0015B427 jz 0x0015B42F
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B42F; }
	// 0015B429 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B42A call 0x0006B160
	X86_PUSH32(0x15B42Fu); sub_0006B160(ctx, base);
loc_0015B42F:
	// 0015B42F dec edi
	{ uint32_t a = (uint32_t)(ctx.edi);  uint32_t r = (uint32_t)(a - 1); ctx.edi = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B430 jnz 0x0015B3F0
	if (!zf) { X86_BARRIER(); goto loc_0015B3F0; }
	// 0015B432 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 0015B433 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 0015B434 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B3E0, __imp__sub_0015B3E0)

X86_FUNC(__imp__sub_0015B440) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B440 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 0015B441 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015B442 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0015B443 mov esi, 0x29D168
	{ ctx.esi = (uint32_t)(0x29D168u); }
	// 0015B448 mov ebx, 0x1F
	{ ctx.ebx = (uint32_t)(0x1Fu); }
	// 0015B44D xor edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a ^ b); ctx.edi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B44F nop
loc_0015B450:
	// 0015B450 mov eax, [esi-0x10]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFF0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B453 sub esi, 0x14
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a - b); ctx.esi = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B456 cmp eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B458 jz 0x0015B466
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B466; }
	// 0015B45A push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B45B call 0x00028347
	X86_PUSH32(0x15B460u); sub_00028347(ctx, base);
	// 0015B460 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B463 mov [esi+0x04], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
loc_0015B466:
	// 0015B466 mov eax, [esi]
	{ uint32_t ea = (uint32_t)(ctx.esi); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B468 cmp eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B46A jz 0x0015B477
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B477; }
	// 0015B46C push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B46D call 0x00028347
	X86_PUSH32(0x15B472u); sub_00028347(ctx, base);
	// 0015B472 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B475 mov [esi], edi
	{ uint32_t ea = (uint32_t)(ctx.esi); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
loc_0015B477:
	// 0015B477 dec ebx
	{ uint32_t a = (uint32_t)(ctx.ebx);  uint32_t r = (uint32_t)(a - 1); ctx.ebx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B478 mov [esi-0x0C], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFF4u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 0015B47B mov [esi-0x08], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 0015B47E mov [esi-0x04], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 0015B481 jnz 0x0015B450
	if (!zf) { X86_BARRIER(); goto loc_0015B450; }
	// 0015B483 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 0015B484 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 0015B485 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 0015B486 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B440, __imp__sub_0015B440)

X86_FUNC(__imp__sub_0015B490) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B490 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B490, __imp__sub_0015B490)

X86_FUNC(__imp__sub_0015B4A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B4A0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B4A0, __imp__sub_0015B4A0)

X86_FUNC(__imp__sub_0015B4B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B4B0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B4B0, __imp__sub_0015B4B0)

X86_FUNC(__imp__sub_0015B4C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B4C0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B4C0, __imp__sub_0015B4C0)

X86_FUNC(__imp__sub_0015B4D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B4D0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B4D0, __imp__sub_0015B4D0)

X86_FUNC(__imp__sub_0015B4E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B4E0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B4E0, __imp__sub_0015B4E0)

X86_FUNC(__imp__sub_0015B4F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B4F0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B4F0, __imp__sub_0015B4F0)

X86_FUNC(__imp__sub_0015B500) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B500 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B500, __imp__sub_0015B500)

X86_FUNC(__imp__sub_0015B510) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B510 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B510, __imp__sub_0015B510)

X86_FUNC(__imp__sub_0015B520) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B520 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B520, __imp__sub_0015B520)

X86_FUNC(__imp__sub_0015B530) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B530 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B530, __imp__sub_0015B530)

X86_FUNC(__imp__sub_0015B540) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B540 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B540, __imp__sub_0015B540)

X86_FUNC(__imp__sub_0015B550) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B550 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B550, __imp__sub_0015B550)

X86_FUNC(__imp__sub_0015B560) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B560 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B560, __imp__sub_0015B560)

X86_FUNC(__imp__sub_0015B570) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B570 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B570, __imp__sub_0015B570)

X86_FUNC(__imp__sub_0015B580) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B580 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B580, __imp__sub_0015B580)

X86_FUNC(__imp__sub_0015B590) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B590 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B590, __imp__sub_0015B590)

X86_FUNC(__imp__sub_0015B5A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B5A0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B5A0, __imp__sub_0015B5A0)

X86_FUNC(__imp__sub_0015B5B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B5B0 mov eax, [0x00298B18]
	{ uint32_t ea = (uint32_t)(0x298B18u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B5B5 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B5B7 jz 0x0015B5C3
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B5C3; }
	// 0015B5B9 push 0x298B18
	{ uint32_t v = (uint32_t)(0x298B18u); X86_PUSH32(v); }
	// 0015B5BE call 0x0006B740
	X86_PUSH32(0x15B5C3u); sub_0006B740(ctx, base);
loc_0015B5C3:
	// 0015B5C3 mov eax, [0x00298B30]
	{ uint32_t ea = (uint32_t)(0x298B30u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B5C8 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B5CA jz 0x0015B5DF
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B5DF; }
	// 0015B5CC push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B5CD call 0x00028347
	X86_PUSH32(0x15B5D2u); sub_00028347(ctx, base);
	// 0015B5D2 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B5D5 mov dword ptr [0x00298B30], 0x00
	{ uint32_t ea = (uint32_t)(0x298B30u); X86_MEM32(ea) = (uint32_t)(0x0u); }
loc_0015B5DF:
	// 0015B5DF cmp dword ptr [0x00298B48], 0x7FFFFFFF
	{ uint32_t ea = (uint32_t)(0x298B48u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x7FFFFFFFu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B5E9 jz 0x0015B5F5
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B5F5; }
	// 0015B5EB push 0x298B48
	{ uint32_t v = (uint32_t)(0x298B48u); X86_PUSH32(v); }
	// 0015B5F0 call 0x0006B160
	X86_PUSH32(0x15B5F5u); sub_0006B160(ctx, base);
loc_0015B5F5:
	// 0015B5F5 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B5B0, __imp__sub_0015B5B0)

X86_FUNC(__imp__sub_0015B600) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B600 mov eax, [0x00297CA8]
	{ uint32_t ea = (uint32_t)(0x297CA8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B605 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B607 jz 0x0015B613
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B613; }
	// 0015B609 push 0x297CA8
	{ uint32_t v = (uint32_t)(0x297CA8u); X86_PUSH32(v); }
	// 0015B60E call 0x0006B740
	X86_PUSH32(0x15B613u); sub_0006B740(ctx, base);
loc_0015B613:
	// 0015B613 mov eax, [0x00297CC0]
	{ uint32_t ea = (uint32_t)(0x297CC0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B618 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B61A jz 0x0015B62F
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B62F; }
	// 0015B61C push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B61D call 0x00028347
	X86_PUSH32(0x15B622u); sub_00028347(ctx, base);
	// 0015B622 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B625 mov dword ptr [0x00297CC0], 0x00
	{ uint32_t ea = (uint32_t)(0x297CC0u); X86_MEM32(ea) = (uint32_t)(0x0u); }
loc_0015B62F:
	// 0015B62F cmp dword ptr [0x00297CD8], 0x7FFFFFFF
	{ uint32_t ea = (uint32_t)(0x297CD8u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x7FFFFFFFu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B639 jz 0x0015B645
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B645; }
	// 0015B63B push 0x297CD8
	{ uint32_t v = (uint32_t)(0x297CD8u); X86_PUSH32(v); }
	// 0015B640 call 0x0006B160
	X86_PUSH32(0x15B645u); sub_0006B160(ctx, base);
loc_0015B645:
	// 0015B645 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B600, __imp__sub_0015B600)

X86_FUNC(__imp__sub_0015B650) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B650 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B650, __imp__sub_0015B650)

X86_FUNC(__imp__sub_0015B660) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B660 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B660, __imp__sub_0015B660)

X86_FUNC(__imp__sub_0015B670) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B670 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B670, __imp__sub_0015B670)

X86_FUNC(__imp__sub_0015B680) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B680 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B680, __imp__sub_0015B680)

X86_FUNC(__imp__sub_0015B690) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B690 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B690, __imp__sub_0015B690)

X86_FUNC(__imp__sub_0015B6A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B6A0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B6A0, __imp__sub_0015B6A0)

X86_FUNC(__imp__sub_0015B6B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B6B0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B6B0, __imp__sub_0015B6B0)

X86_FUNC(__imp__sub_0015B6C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B6C0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B6C0, __imp__sub_0015B6C0)

X86_FUNC(__imp__sub_0015B6D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B6D0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B6D0, __imp__sub_0015B6D0)

X86_FUNC(__imp__sub_0015B6E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B6E0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B6E0, __imp__sub_0015B6E0)

X86_FUNC(__imp__sub_0015B6F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B6F0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B6F0, __imp__sub_0015B6F0)

X86_FUNC(__imp__sub_0015B700) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B700 mov eax, [0x00298650]
	{ uint32_t ea = (uint32_t)(0x298650u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B705 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B707 jz 0x0015B713
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B713; }
	// 0015B709 push 0x298650
	{ uint32_t v = (uint32_t)(0x298650u); X86_PUSH32(v); }
	// 0015B70E call 0x0006B740
	X86_PUSH32(0x15B713u); sub_0006B740(ctx, base);
loc_0015B713:
	// 0015B713 mov eax, [0x00298668]
	{ uint32_t ea = (uint32_t)(0x298668u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B718 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B71A jz 0x0015B72F
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B72F; }
	// 0015B71C push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B71D call 0x00028347
	X86_PUSH32(0x15B722u); sub_00028347(ctx, base);
	// 0015B722 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B725 mov dword ptr [0x00298668], 0x00
	{ uint32_t ea = (uint32_t)(0x298668u); X86_MEM32(ea) = (uint32_t)(0x0u); }
loc_0015B72F:
	// 0015B72F cmp dword ptr [0x00298680], 0x7FFFFFFF
	{ uint32_t ea = (uint32_t)(0x298680u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x7FFFFFFFu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B739 jz 0x0015B745
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B745; }
	// 0015B73B push 0x298680
	{ uint32_t v = (uint32_t)(0x298680u); X86_PUSH32(v); }
	// 0015B740 call 0x0006B160
	X86_PUSH32(0x15B745u); sub_0006B160(ctx, base);
loc_0015B745:
	// 0015B745 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B700, __imp__sub_0015B700)

X86_FUNC(__imp__sub_0015B750) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B750 mov eax, [0x002981B8]
	{ uint32_t ea = (uint32_t)(0x2981B8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B755 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B757 jz 0x0015B763
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B763; }
	// 0015B759 push 0x2981B8
	{ uint32_t v = (uint32_t)(0x2981B8u); X86_PUSH32(v); }
	// 0015B75E call 0x0006B740
	X86_PUSH32(0x15B763u); sub_0006B740(ctx, base);
loc_0015B763:
	// 0015B763 mov eax, [0x002981D0]
	{ uint32_t ea = (uint32_t)(0x2981D0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B768 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B76A jz 0x0015B77F
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B77F; }
	// 0015B76C push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B76D call 0x00028347
	X86_PUSH32(0x15B772u); sub_00028347(ctx, base);
	// 0015B772 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B775 mov dword ptr [0x002981D0], 0x00
	{ uint32_t ea = (uint32_t)(0x2981D0u); X86_MEM32(ea) = (uint32_t)(0x0u); }
loc_0015B77F:
	// 0015B77F cmp dword ptr [0x002981E8], 0x7FFFFFFF
	{ uint32_t ea = (uint32_t)(0x2981E8u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x7FFFFFFFu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B789 jz 0x0015B795
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B795; }
	// 0015B78B push 0x2981E8
	{ uint32_t v = (uint32_t)(0x2981E8u); X86_PUSH32(v); }
	// 0015B790 call 0x0006B160
	X86_PUSH32(0x15B795u); sub_0006B160(ctx, base);
loc_0015B795:
	// 0015B795 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B750, __imp__sub_0015B750)

X86_FUNC(__imp__sub_0015B7A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B7A0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B7A0, __imp__sub_0015B7A0)

X86_FUNC(__imp__sub_0015B7B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B7B0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B7B0, __imp__sub_0015B7B0)

X86_FUNC(__imp__sub_0015B7C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B7C0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B7C0, __imp__sub_0015B7C0)

X86_FUNC(__imp__sub_0015B7D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B7D0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B7D0, __imp__sub_0015B7D0)

X86_FUNC(__imp__sub_0015B7E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B7E0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B7E0, __imp__sub_0015B7E0)

X86_FUNC(__imp__sub_0015B7F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B7F0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B7F0, __imp__sub_0015B7F0)

X86_FUNC(__imp__sub_0015B800) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B800 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B800, __imp__sub_0015B800)

X86_FUNC(__imp__sub_0015B810) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B810 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B810, __imp__sub_0015B810)

X86_FUNC(__imp__sub_0015B820) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B820 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B820, __imp__sub_0015B820)

X86_FUNC(__imp__sub_0015B830) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B830 mov eax, [0x00267F48]
	{ uint32_t ea = (uint32_t)(0x267F48u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B835 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B837 mov dword ptr [0x00267F44], 0x1FBFD0
	{ uint32_t ea = (uint32_t)(0x267F44u); X86_MEM32(ea) = (uint32_t)(0x1FBFD0u); }
	// 0015B841 jz 0x0015B84D
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B84D; }
	// 0015B843 add eax, 0xFFFFFFFC
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFFFCu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B846 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B847 call 0x00028347
	X86_PUSH32(0x15B84Cu); sub_00028347(ctx, base);
	// 0015B84C pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
loc_0015B84D:
	// 0015B84D ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B830, __imp__sub_0015B830)

X86_FUNC(__imp__sub_0015B850) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B850 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B850, __imp__sub_0015B850)

X86_FUNC(__imp__sub_0015B860) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B860 mov eax, [0x00267F34]
	{ uint32_t ea = (uint32_t)(0x267F34u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B865 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B867 mov dword ptr [0x00267F30], 0x1FBD5C
	{ uint32_t ea = (uint32_t)(0x267F30u); X86_MEM32(ea) = (uint32_t)(0x1FBD5Cu); }
	// 0015B871 jz 0x0015B87D
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B87D; }
	// 0015B873 add eax, 0xFFFFFFFC
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFFFCu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B876 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015B877 call 0x00028347
	X86_PUSH32(0x15B87Cu); sub_00028347(ctx, base);
	// 0015B87C pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
loc_0015B87D:
	// 0015B87D ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B860, __imp__sub_0015B860)

X86_FUNC(__imp__sub_0015B880) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B880 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B880, __imp__sub_0015B880)

X86_FUNC(__imp__sub_0015B890) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B890 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B890, __imp__sub_0015B890)

X86_FUNC(__imp__sub_0015B8A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B8A0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B8A0, __imp__sub_0015B8A0)

X86_FUNC(__imp__sub_0015B8B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B8B0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B8B0, __imp__sub_0015B8B0)

X86_FUNC(__imp__sub_0015B8C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B8C0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B8C0, __imp__sub_0015B8C0)

X86_FUNC(__imp__sub_0015B8D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B8D0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B8D0, __imp__sub_0015B8D0)

X86_FUNC(__imp__sub_0015B8E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B8E0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B8E0, __imp__sub_0015B8E0)

X86_FUNC(__imp__sub_0015B8F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B8F0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B8F0, __imp__sub_0015B8F0)

X86_FUNC(__imp__sub_0015B900) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B900 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B900, __imp__sub_0015B900)

X86_FUNC(__imp__sub_0015B910) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B910 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B910, __imp__sub_0015B910)

X86_FUNC(__imp__sub_0015B920) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B920 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B920, __imp__sub_0015B920)

X86_FUNC(__imp__sub_0015B930) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B930 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B930, __imp__sub_0015B930)

X86_FUNC(__imp__sub_0015B940) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B940 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B940, __imp__sub_0015B940)

X86_FUNC(__imp__sub_0015B950) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B950 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B950, __imp__sub_0015B950)

X86_FUNC(__imp__sub_0015B960) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B960 mov eax, [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B964 mov ecx, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015B966 cmp ecx, eax
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B968 jz 0x0015B97C
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B97C; }
	// 0015B96A mov edx, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0015B96D mov [ecx+0x04], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015B970 mov ecx, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015B973 mov edx, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0015B975 mov [ecx], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015B977 mov [eax+0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015B97A mov [eax], eax
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
loc_0015B97C:
	// 0015B97C ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_0015B960, __imp__sub_0015B960)

X86_FUNC(__imp__sub_0015B97F) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B97F push 0x01
	{ uint32_t v = (uint32_t)(0x1u); X86_PUSH32(v); }
	// 0015B981 push [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015B985 push 0x626F5344
	{ uint32_t v = (uint32_t)(0x626F5344u); X86_PUSH32(v); }
	// 0015B98A call 0x0015E65A
	X86_PUSH32(0x15B98Fu); sub_0015E65A(ctx, base);
	// 0015B98F ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B97F, __imp__sub_0015B97F)

X86_FUNC(__imp__sub_0015B990) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B990 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 0015B991 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 0015B993 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 0015B994 mov [ebp-0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015B997 movzx eax, byte ptr fs:[0x00000024]
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0x24u); ctx.eax = (uint32_t)((uint8_t)(X86_MEM8(ea))); }
	// 0015B99F mov edx, [ebp-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0015B9A2 mov cl, 0x02
	{ ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | (uint8_t)(0x2u); }
	// 0015B9A4 cmp al, cl
	{ uint8_t a = (uint8_t)(((uint8_t)ctx.eax)), b = (uint8_t)(((uint8_t)ctx.ecx)); uint8_t r = (uint8_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 7) & 1; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0015B9A6 sbb eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t c0 = cf; uint32_t r = (uint32_t)(a - b - c0); ctx.eax = (uint32_t)(r); cf = (uint64_t)a < (uint64_t)b + c0; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B9A8 neg eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(0 - a); ctx.eax = (uint32_t)(r); cf = a != 0; of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B9AA mov [edx+0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015B9AD mov eax, [ebp-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B9B0 cmp dword ptr [eax+0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B9B4 jz 0x0015B9C1
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B9C1; }
	// 0015B9B6 call [0x001F6E40]
	X86_PUSH32(0x15B9BCu); x86_kernel(ctx, base, 160);
	// 0015B9BC mov ecx, [ebp-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015B9BF mov [ecx], al
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.eax)); }
loc_0015B9C1:
	// 0015B9C1 leave
	ctx.esp = ctx.ebp; ctx.ebp = X86_MEM32(ctx.esp); ctx.esp += 4;
	// 0015B9C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B990, __imp__sub_0015B990)

X86_FUNC(__imp__sub_0015B9C3) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B9C3 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015B9C4 mov esi, ecx
	{ ctx.esi = (uint32_t)(ctx.ecx); }
	// 0015B9C6 cmp dword ptr [esi+0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B9CA jz 0x0015B9D8
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015B9D8; }
	// 0015B9CC mov cl, [esi]
	{ uint32_t ea = (uint32_t)(ctx.esi); ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | (uint8_t)(X86_MEM8(ea)); }
	// 0015B9CE call [0x001F6DB8]
	X86_PUSH32(0x15B9D4u); x86_kernel(ctx, base, 161);
	// 0015B9D4 and dword ptr [esi+0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_0015B9D8:
	// 0015B9D8 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 0015B9D9 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B9C3, __imp__sub_0015B9C3)

X86_FUNC(__imp__sub_0015B9DA) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B9DA mov eax, fs:[0x00000058]
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0x58u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B9E0 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B9E2 jz 0x0015B9FE
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015B9FE; }
	// 0015B9E4 mov eax, [0x001795D0]
	{ uint32_t ea = (uint32_t)(0x1795D0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015B9E9 inc [0x001795D0]
	{ uint32_t ea = (uint32_t)(0x1795D0u); uint32_t a = (uint32_t)(X86_MEM32(ea));  uint32_t r = (uint32_t)(a + 1); X86_MEM32(ea) = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B9EF test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015B9F1 jnz 0x0015B9FE
	if (((uint32_t)(ca & cb)) != 0) { goto loc_0015B9FE; }
	// 0015B9F3 push 0x179C94
	{ uint32_t v = (uint32_t)(0x179C94u); X86_PUSH32(v); }
	// 0015B9F8 call [0x001F6E80]
	X86_PUSH32(0x15B9FEu); x86_kernel(ctx, base, 142);
loc_0015B9FE:
	// 0015B9FE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B9DA, __imp__sub_0015B9DA)

X86_FUNC(__imp__sub_0015B9FF) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015B9FF mov eax, fs:[0x00000058]
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0x58u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015BA05 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015BA07 jz 0x0015BA1C
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015BA1C; }
	// 0015BA09 dec [0x001795D0]
	{ uint32_t ea = (uint32_t)(0x1795D0u); uint32_t a = (uint32_t)(X86_MEM32(ea));  uint32_t r = (uint32_t)(a - 1); X86_MEM32(ea) = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015BA0F jnz 0x0015BA1C
	if (!zf) { goto loc_0015BA1C; }
	// 0015BA11 push 0x179C94
	{ uint32_t v = (uint32_t)(0x179C94u); X86_PUSH32(v); }
	// 0015BA16 call [0x001F6E84]
	X86_PUSH32(0x15BA1Cu); x86_kernel(ctx, base, 139);
loc_0015BA1C:
	// 0015BA1C ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015B9FF, __imp__sub_0015B9FF)

X86_FUNC(__imp__sub_0015BA1D) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015BA1D mov eax, [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015BA21 inc [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); uint32_t a = (uint32_t)(X86_MEM32(ea));  uint32_t r = (uint32_t)(a + 1); X86_MEM32(ea) = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015BA24 mov eax, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015BA27 ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_0015BA1D, __imp__sub_0015BA1D)

X86_FUNC(__imp__sub_0015BA2A) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015BA2A mov ecx, [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015BA2E mov eax, [ecx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015BA31 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015BA33 jbe 0x0015BA47
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015BA47; }
	// 0015BA35 dec eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a - 1); ctx.eax = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015BA36 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015BA38 mov [ecx+0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015BA3B jnz 0x0015BA47
	if (((uint32_t)(ca & cb)) != 0) { goto loc_0015BA47; }
	// 0015BA3D mov eax, [ecx]
	{ uint32_t ea = (uint32_t)(ctx.ecx); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015BA3F push 0x01
	{ uint32_t v = (uint32_t)(0x1u); X86_PUSH32(v); }
	// 0015BA41 call [eax]
	{ uint32_t t = X86_MEM32((uint32_t)(ctx.eax)); X86_PUSH32(0x15BA43u); x86_icall(ctx, base, t); }
	// 0015BA43 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015BA45 jmp 0x0015BA4A
	goto loc_0015BA4A;
loc_0015BA47:
	// 0015BA47 mov eax, [ecx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
loc_0015BA4A:
	// 0015BA4A ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_0015BA2A, __imp__sub_0015BA2A)

X86_FUNC(__imp__sub_0015BA4D) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015BA4D fld [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015BA51 fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 0015BA57 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0015BA59 test ah, 0x41
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x41u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0015BA5C jp 0x0015BA65
	if (pf) { goto loc_0015BA65; }
	// 0015BA5E mov eax, 0xFFFFD8F0
	{ ctx.eax = (uint32_t)(0xFFFFD8F0u); }
	// 0015BA63 jmp 0x0015BA91
	goto loc_0015BA91;
loc_0015BA65:
	// 0015BA65 fld [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015BA69 fcomp [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 0015BA6F fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0015BA71 test ah, 0x01
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x1u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0015BA74 jnz 0x0015BA7A
	if (((uint8_t)(ca & cb)) != 0) { goto loc_0015BA7A; }
	// 0015BA76 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015BA78 jmp 0x0015BA91
	goto loc_0015BA91;
loc_0015BA7A:
	// 0015BA7A fldlg2
	{ x87_push(ctx, 0.301029995663981195214); }
	// 0015BA7C push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 0015BA7D fld [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015BA81 fyl2x
	{ double v = X87_ST(1) * std::log2(X87_ST(0)); x87_pop(ctx); X87_ST(0) = v; }
	// 0015BA83 fmul [0x001F73C4]
	{ uint32_t ea = (uint32_t)(0x1F73C4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015BA89 fstp [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015BA8C call 0x0015F3AD
	X86_PUSH32(0x15BA91u); sub_0015F3AD(ctx, base);
loc_0015BA91:
	// 0015BA91 ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_0015BA4D, __imp__sub_0015BA4D)

X86_FUNC(__imp__sub_0015BA94) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015BA94 bsf eax, ecx
	{ uint32_t s = (uint32_t)ctx.ecx; zf = s == 0; if (s) { ctx.eax = (uint32_t)(__builtin_ctz(s)); } }
	// 0015BA97 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015BA94, __imp__sub_0015BA94)

X86_FUNC(__imp__sub_0015BA98) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015BA98 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 0015BA99 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 0015BA9B push [ebp+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x24u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BA9E fld [ebp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x1Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015BAA1 push [ebp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x20u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BAA4 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 0015BAA5 fstp [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015BAA8 push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BAAB push [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BAAE push [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BAB1 push [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BAB4 push [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BAB7 call [0x00179CC0]
	{ uint32_t t = X86_MEM32((uint32_t)(0x179CC0u)); X86_PUSH32(0x15BABDu); x86_icall(ctx, base, t); }
	// 0015BABD pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 0015BABE ret 0x20
	ctx.esp += 36; return;
}
X86_WEAK_FUNC(sub_0015BA98, __imp__sub_0015BA98)

X86_FUNC(__imp__sub_0015BAC1) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015BAC1 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 0015BAC2 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 0015BAC4 push [ebp+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x24u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BAC7 fld [ebp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x1Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015BACA push [ebp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x20u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BACD push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 0015BACE fstp [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015BAD1 push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BAD4 fld [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015BAD7 push [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BADA sub esp, 0x0C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015BADD fstp [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015BAE1 fld [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015BAE4 fstp [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015BAE8 fld [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015BAEB fstp [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015BAEE call [0x00179CCC]
	{ uint32_t t = X86_MEM32((uint32_t)(0x179CCCu)); X86_PUSH32(0x15BAF4u); x86_icall(ctx, base, t); }
	// 0015BAF4 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 0015BAF5 ret 0x20
	ctx.esp += 36; return;
}
X86_WEAK_FUNC(sub_0015BAC1, __imp__sub_0015BAC1)

X86_FUNC(__imp__sub_0015BAF8) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015BAF8 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 0015BAF9 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 0015BAFB push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BAFE fld [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015BB01 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 0015BB02 fstp [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015BB05 push [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BB08 push [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BB0B push [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015BB0E call [0x00179CD0]
	{ uint32_t t = X86_MEM32((uint32_t)(0x179CD0u)); X86_PUSH32(0x15BB14u); x86_icall(ctx, base, t); }
	// 0015BB14 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 0015BB15 ret 0x14
	ctx.esp += 24; return;
}
X86_WEAK_FUNC(sub_0015BAF8, __imp__sub_0015BAF8)

