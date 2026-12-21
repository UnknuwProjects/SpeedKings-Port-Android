#include "x86_recomp_shared.h"

X86_FUNC(__imp__sub_0014FC50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0014FC50 mov ecx, [eax+0x8C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8Cu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0014FC56 sub ecx, 0x00
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ctx.ecx = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FC59 jz 0x0014FC73
	if (zf) { goto loc_0014FC73; }
	// 0014FC5B dec ecx
	{ uint32_t a = (uint32_t)(ctx.ecx);  uint32_t r = (uint32_t)(a - 1); ctx.ecx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FC5C jz 0x0014FC6E
	if (zf) { goto loc_0014FC6E; }
	// 0014FC5E sub ecx, 0x02
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x2u); uint32_t r = (uint32_t)(a - b); ctx.ecx = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FC61 jz 0x0014FC69
	if (zf) { goto loc_0014FC69; }
	// 0014FC63 mov eax, 0x01
	{ ctx.eax = (uint32_t)(0x1u); }
	// 0014FC68 ret
	ctx.esp += 4; return;
loc_0014FC69:
	// 0014FC69 jmp 0x0014F270
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_0014F270(ctx, base); return; }
loc_0014FC6E:
	// 0014FC6E jmp 0x0014F3A0
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_0014F3A0(ctx, base); return; }
loc_0014FC73:
	// 0014FC73 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0014FC74 call 0x0014F7D0
	X86_PUSH32(0x14FC79u); sub_0014F7D0(ctx, base);
	// 0014FC79 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0014FC50, __imp__sub_0014FC50)

X86_FUNC(__imp__sub_0014FC80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0014FC80 sub esp, 0x18
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x18u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FC83 fld [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FC85 lea edx, [esi+0x14]
	ctx.edx = (uint32_t)((uint32_t)(ctx.esi + 0x14u));
	// 0014FC88 fsub [esi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 0014FC8B lea ecx, [esp+0x0C]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.esp + 0xCu));
	// 0014FC8F fstp [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FC93 fld [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FC96 fsub [esi+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 0014FC99 fstp [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FC9D fld [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FCA0 lea eax, [esp]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esp));
	// 0014FCA4 fsub [esi+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x10u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 0014FCA7 fstp [esp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FCAB call 0x00149EC0
	X86_PUSH32(0x14FCB0u); sub_00149EC0(ctx, base);
	// 0014FCB0 fld [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FCB4 fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 0014FCBA fld [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FCBE fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0014FCC0 test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0014FCC3 jp 0x0014FCC7
	if (pf) { goto loc_0014FCC7; }
	// 0014FCC5 fchs
	{ X87_ST(0) = -X87_ST(0); }
loc_0014FCC7:
	// 0014FCC7 fld [esi+0x38]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x38u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FCCA fsub [esp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 0014FCCE fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 0014FCD0 fcompp
	{ x87_compare(ctx, X87_ST(0), X87_ST(1)); x87_pop(ctx); x87_pop(ctx); }
	// 0014FCD2 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0014FCD4 test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0014FCD7 jp 0x0014FD36
	if (pf) { goto loc_0014FD36; }
	// 0014FCD9 fld [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FCDD fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 0014FCE3 fld [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FCE7 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0014FCE9 test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0014FCEC jp 0x0014FCF0
	if (pf) { goto loc_0014FCF0; }
	// 0014FCEE fchs
	{ X87_ST(0) = -X87_ST(0); }
loc_0014FCF0:
	// 0014FCF0 fld [esi+0x40]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x40u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FCF3 fsub [esp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 0014FCF7 fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 0014FCF9 fcompp
	{ x87_compare(ctx, X87_ST(0), X87_ST(1)); x87_pop(ctx); x87_pop(ctx); }
	// 0014FCFB fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0014FCFD test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0014FD00 jp 0x0014FD36
	if (pf) { goto loc_0014FD36; }
	// 0014FD02 fld [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FD06 fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 0014FD0C fld [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FD10 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0014FD12 test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0014FD15 jp 0x0014FD19
	if (pf) { goto loc_0014FD19; }
	// 0014FD17 fchs
	{ X87_ST(0) = -X87_ST(0); }
loc_0014FD19:
	// 0014FD19 fld [esi+0x3C]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FD1C fsub [esp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 0014FD20 fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 0014FD22 fcompp
	{ x87_compare(ctx, X87_ST(0), X87_ST(1)); x87_pop(ctx); x87_pop(ctx); }
	// 0014FD24 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0014FD26 test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0014FD29 jp 0x0014FD36
	if (pf) { goto loc_0014FD36; }
	// 0014FD2B mov eax, 0x01
	{ ctx.eax = (uint32_t)(0x1u); }
	// 0014FD30 add esp, 0x18
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x18u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FD33 ret 0x04
	ctx.esp += 8; return;
loc_0014FD36:
	// 0014FD36 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FD38 add esp, 0x18
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x18u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FD3B ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_0014FC80, __imp__sub_0014FC80)

X86_FUNC(__imp__sub_0014FD40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0014FD40 sub esp, 0x18
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x18u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FD43 fld [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FD45 lea edx, [esi+0x1C]
	ctx.edx = (uint32_t)((uint32_t)(ctx.esi + 0x1Cu));
	// 0014FD48 fsub [esi+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x10u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 0014FD4B lea ecx, [esp+0x0C]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.esp + 0xCu));
	// 0014FD4F fstp [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FD53 fld [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FD56 fsub [esi+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x14u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 0014FD59 fstp [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FD5D fld [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FD60 lea eax, [esp]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esp));
	// 0014FD64 fsub [esi+0x18]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x18u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 0014FD67 fstp [esp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FD6B call 0x00149EC0
	X86_PUSH32(0x14FD70u); sub_00149EC0(ctx, base);
	// 0014FD70 fld [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FD74 fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 0014FD7A fld [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FD7E fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0014FD80 test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0014FD83 jp 0x0014FD87
	if (pf) { goto loc_0014FD87; }
	// 0014FD85 fchs
	{ X87_ST(0) = -X87_ST(0); }
loc_0014FD87:
	// 0014FD87 fcomp [esi+0x40]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x40u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 0014FD8A fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0014FD8C test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0014FD8F jp 0x0014FDDC
	if (pf) { goto loc_0014FDDC; }
	// 0014FD91 fld [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FD95 fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 0014FD9B fld [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FD9F fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0014FDA1 test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0014FDA4 jp 0x0014FDA8
	if (pf) { goto loc_0014FDA8; }
	// 0014FDA6 fchs
	{ X87_ST(0) = -X87_ST(0); }
loc_0014FDA8:
	// 0014FDA8 fcomp [esi+0x48]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x48u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 0014FDAB fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0014FDAD test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0014FDB0 jp 0x0014FDDC
	if (pf) { goto loc_0014FDDC; }
	// 0014FDB2 fld [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FDB6 fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 0014FDBC fld [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FDC0 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0014FDC2 test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0014FDC5 jp 0x0014FDC9
	if (pf) { goto loc_0014FDC9; }
	// 0014FDC7 fchs
	{ X87_ST(0) = -X87_ST(0); }
loc_0014FDC9:
	// 0014FDC9 fcomp [esi+0x44]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x44u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 0014FDCC fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0014FDCE test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0014FDD1 jp 0x0014FDDC
	if (pf) { goto loc_0014FDDC; }
	// 0014FDD3 mov eax, 0x01
	{ ctx.eax = (uint32_t)(0x1u); }
	// 0014FDD8 add esp, 0x18
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x18u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FDDB ret
	ctx.esp += 4; return;
loc_0014FDDC:
	// 0014FDDC xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FDDE add esp, 0x18
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x18u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FDE1 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0014FD40, __imp__sub_0014FD40)

X86_FUNC(__imp__sub_0014FDF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0014FDF0 mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 0014FDF2 call 0x00148080
	X86_PUSH32(0x14FDF7u); sub_00148080(ctx, base);
	// 0014FDF7 movsx eax, byte ptr [eax+esi*1]
	{ uint32_t ea = (uint32_t)(ctx.eax + ctx.esi); ctx.eax = (uint32_t)((uint32_t)(int8_t)(X86_MEM8(ea))); }
	// 0014FDFB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0014FDF0, __imp__sub_0014FDF0)

X86_FUNC(__imp__sub_0014FE00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0014FE00 sub esp, 0x10
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FE03 fld [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FE06 fld st0
	{ double v = X87_ST(0); x87_push(ctx, v); }
	// 0014FE08 fmul [eax+0x80]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x80u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0014FE0E fstp [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FE12 fld [eax+0x84]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x84u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FE18 fmul st0, st1
	{ double s = X87_ST(1); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0014FE1A fstp [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FE1E fmul [eax+0x88]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x88u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0014FE24 fld [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FE28 fadd [eax+0x5C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x5Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0014FE2B fld [eax+0x60]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x60u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FE2E fadd [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0014FE32 fld [eax+0x64]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x64u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FE35 fadd st0, st3
	{ double s = X87_ST(3); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0014FE37 fstp [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FE3B mov ecx, [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0014FE3F fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 0014FE41 mov [eax+0x9C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x9Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0014FE47 fstp [eax+0x94]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x94u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FE4D fstp [eax+0x98]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x98u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FE53 fstp st0
	{ X87_ST(0) = X87_ST(0); x87_pop(ctx); }
	// 0014FE55 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FE5B fdiv [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0014FE5E fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FE64 fdiv [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0014FE67 fld st0
	{ double v = X87_ST(0); x87_push(ctx, v); }
	// 0014FE69 fmul [eax+0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0014FE6C fmul st0, st2
	{ double s = X87_ST(2); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0014FE6E fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0014FE74 fstp [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FE78 fmul [eax+0x14]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0014FE7B fmulp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d * s)); x87_pop(ctx); }
	// 0014FE7D fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0014FE83 fld [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FE86 fld st0
	{ double v = X87_ST(0); x87_push(ctx, v); }
	// 0014FE88 fmul st0, st1
	{ double s = X87_ST(1); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0014FE8A fld st2
	{ double v = X87_ST(2); x87_push(ctx, v); }
	// 0014FE8C fmul st0, st3
	{ double s = X87_ST(3); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0014FE8E faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 0014FE90 fld [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FE94 fmul [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0014FE98 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 0014FE9A fsqrt
	{ X87_ST(0) = x87_prec(ctx, std::sqrt(X87_ST(0))); }
	// 0014FE9C fstp [eax+0x90]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x90u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FEA2 fstp st0
	{ X87_ST(0) = X87_ST(0); x87_pop(ctx); }
	// 0014FEA4 fstp st0
	{ X87_ST(0) = X87_ST(0); x87_pop(ctx); }
	// 0014FEA6 add esp, 0x10
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FEA9 ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_0014FE00, __imp__sub_0014FE00)

X86_FUNC(__imp__sub_0014FEB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0014FEB0 ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_0014FEB0, __imp__sub_0014FEB0)

X86_FUNC(__imp__sub_0014FEC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0014FEC0 lea ecx, [esi+0x04]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.esi + 0x4u));
	// 0014FEC3 call 0x00150800
	X86_PUSH32(0x14FEC8u); sub_00150800(ctx, base);
	// 0014FEC8 mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 0014FECA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0014FEC0, __imp__sub_0014FEC0)

X86_FUNC(__imp__sub_0014FED0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0014FED0 mov edx, [ecx+0x8C]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8Cu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0014FED6 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 0014FED7 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0014FED8 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 0014FEDA push edx
	{ uint32_t v = (uint32_t)(ctx.edx); X86_PUSH32(v); }
	// 0014FEDB lea edi, [ecx+0x04]
	ctx.edi = (uint32_t)((uint32_t)(ctx.ecx + 0x4u));
	// 0014FEDE mov ecx, [eax+0x4C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4Cu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0014FEE1 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 0014FEE2 mov ecx, [eax+0xB4]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xB4u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0014FEE8 xor edx, edx
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a ^ b); ctx.edx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FEEA test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FEEC mov ecx, [eax+0x50]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x50u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0014FEEF setnz dl
	{ ctx.edx = (ctx.edx & 0xFFFFFF00u) | (uint8_t)((((uint32_t)(ca & cb)) != 0) ? 1u : 0u); }
	// 0014FEF2 lea ebx, [eax+0x24]
	ctx.ebx = (uint32_t)((uint32_t)(ctx.eax + 0x24u));
	// 0014FEF5 push edx
	{ uint32_t v = (uint32_t)(ctx.edx); X86_PUSH32(v); }
	// 0014FEF6 mov edx, [eax+0x64]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x64u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0014FEF9 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 0014FEFA push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0014FEFB push edx
	{ uint32_t v = (uint32_t)(ctx.edx); X86_PUSH32(v); }
	// 0014FEFC mov eax, 0x01
	{ ctx.eax = (uint32_t)(0x1u); }
	// 0014FF01 call 0x0004D7C0
	X86_PUSH32(0x14FF06u); sub_0004D7C0(ctx, base);
	// 0014FF06 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 0014FF07 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 0014FF08 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0014FED0, __imp__sub_0014FED0)

X86_FUNC(__imp__sub_0014FF10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0014FF10 mov eax, [edx+0x90]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x90u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0014FF16 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0014FF17 lea ecx, [edx+0x94]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.edx + 0x94u));
	// 0014FF1D xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FF1F call 0x00073E20
	X86_PUSH32(0x14FF24u); sub_00073E20(ctx, base);
	// 0014FF24 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FF27 cmp eax, 0x01
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(0x1u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FF2A jz 0x0014FF39
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0014FF39; }
	// 0014FF2C mov eax, [edx+0x8C]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x8Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0014FF32 xor ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a ^ b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FF34 call 0x00075CF0
	X86_PUSH32(0x14FF39u); sub_00075CF0(ctx, base);
loc_0014FF39:
	// 0014FF39 ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_0014FF10, __imp__sub_0014FF10)

X86_FUNC(__imp__sub_0014FF40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0014FF40 mov eax, [ecx+0x30]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x30u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0014FF43 mov edx, [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0014FF47 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0014FF48 xor esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a ^ b); ctx.esi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FF4A test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FF4C push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0014FF4D jle 0x0014FF7C
	if (((int32_t)(ca & cb)) <= 0) { goto loc_0014FF7C; }
	// 0014FF4F xor edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a ^ b); ctx.edi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_0014FF51:
	// 0014FF51 mov eax, [ecx+0x28]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x28u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0014FF54 fld [eax+edi*1+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + ctx.edi + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FF58 add eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FF5A fmul [edx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0014FF5D fld [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FF60 inc esi
	{ uint32_t a = (uint32_t)(ctx.esi);  uint32_t r = (uint32_t)(a + 1); ctx.esi = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FF61 fmul [edx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0014FF64 add edi, 0x10
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.edi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FF67 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 0014FF69 fld [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FF6B fmul [edx]
	{ uint32_t ea = (uint32_t)(ctx.edx); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0014FF6D faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 0014FF6F fsubr [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (s - d)); }
	// 0014FF72 fstp [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FF75 mov eax, [ecx+0x30]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x30u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0014FF78 cmp esi, eax
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FF7A jl 0x0014FF51
	if ((int32_t)ca < (int32_t)cb) { X86_BARRIER(); goto loc_0014FF51; }
loc_0014FF7C:
	// 0014FF7C fld [ecx+0x50]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x50u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FF7F lea eax, [ecx+0x50]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ecx + 0x50u));
	// 0014FF82 fadd [edx]
	{ uint32_t ea = (uint32_t)(ctx.edx); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0014FF84 lea esi, [ecx+0x68]
	ctx.esi = (uint32_t)((uint32_t)(ctx.ecx + 0x68u));
	// 0014FF87 fstp [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FF89 fld [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FF8C fadd [edx]
	{ uint32_t ea = (uint32_t)(ctx.edx); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0014FF8E fstp [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FF91 fld [edx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FF94 fadd [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0014FF97 fstp [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FF9A fld [edx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FF9D fadd [eax+0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0014FFA0 fstp [eax+0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FFA3 fld [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FFA6 fadd [edx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0014FFA9 fstp [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FFAC fld [eax+0x14]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0014FFAF fadd [edx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0014FFB2 lea edx, [ecx+0x08]
	ctx.edx = (uint32_t)((uint32_t)(ctx.ecx + 0x8u));
	// 0014FFB5 mov edi, edx
	{ ctx.edi = (uint32_t)(ctx.edx); }
	// 0014FFB7 mov ecx, 0x06
	{ ctx.ecx = (uint32_t)(0x6u); }
	// 0014FFBC fstp [eax+0x14]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0014FFBF rep movsd
	{ x86_rep_movs(ctx, base, 4); }
	// 0014FFC1 mov ecx, eax
	{ ctx.ecx = (uint32_t)(ctx.eax); }
	// 0014FFC3 call 0x0001F760
	X86_PUSH32(0x14FFC8u); sub_0001F760(ctx, base);
	// 0014FFC8 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 0014FFC9 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 0014FFCA ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_0014FF40, __imp__sub_0014FF40)

X86_FUNC(__imp__sub_0014FFD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0014FFD0 mov eax, [esi+0x2C]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x2Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0014FFD3 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0014FFD4 xor edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a ^ b); ctx.edi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FFD6 cmp eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FFD8 jz 0x0014FFE9
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0014FFE9; }
	// 0014FFDA add eax, 0xFFFFFFFC
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFFFCu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FFDD push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0014FFDE call 0x00028347
	X86_PUSH32(0x14FFE3u); sub_00028347(ctx, base);
	// 0014FFE3 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FFE6 mov [esi+0x2C], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x2Cu); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
loc_0014FFE9:
	// 0014FFE9 mov eax, [esi+0x28]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x28u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0014FFEC cmp eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FFEE jz 0x0014FFFF
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0014FFFF; }
	// 0014FFF0 add eax, 0xFFFFFFFC
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFFFCu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FFF3 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0014FFF4 call 0x00028347
	X86_PUSH32(0x14FFF9u); sub_00028347(ctx, base);
	// 0014FFF9 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0014FFFC mov [esi+0x28], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x28u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
loc_0014FFFF:
	// 0014FFFF mov eax, [esi+0x24]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x24u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150002 cmp eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150004 jz 0x0015001A
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015001A; }
	// 00150006 cmp [esi+0x34], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x34u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150009 jz 0x0015001A
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015001A; }
	// 0015000B add eax, 0xFFFFFFFC
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFFFCu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	{ X86_SAVE_FLAGS(); sub_0015000E(ctx, base); return; }
loc_0015001A:
	// 0015001A mov [esi+0x30], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x30u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 0015001D mov [esi+0x34], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x34u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150020 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150021 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0014FFD0, __imp__sub_0014FFD0)

X86_FUNC(__imp__sub_0015000E) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015000E push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015000F call 0x00028347
	X86_PUSH32(0x150014u); sub_00028347(ctx, base);
	// 00150014 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150017 mov [esi+0x24], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x24u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 0015001A mov [esi+0x30], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x30u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 0015001D mov [esi+0x34], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x34u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150020 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150021 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015000E, __imp__sub_0015000E)

X86_FUNC(__imp__sub_00150030) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150030 mov eax, [esi+0x24]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x24u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150033 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00150034 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00150035 xor ebp, ebp
	{ uint32_t a = (uint32_t)(ctx.ebp); uint32_t b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a ^ b); ctx.ebp = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150037 cmp eax, ebp
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150039 jz 0x0015004D
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015004D; }
	// 0015003B add eax, 0xFFFFFFFC
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFFFCu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015003E push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015003F call 0x00028347
	X86_PUSH32(0x150044u); sub_00028347(ctx, base);
	// 00150044 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150047 mov [esi+0x24], ebp
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x24u); X86_MEM32(ea) = (uint32_t)(ctx.ebp); }
	// 0015004A mov [esi+0x30], ebp
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x30u); X86_MEM32(ea) = (uint32_t)(ctx.ebp); }
loc_0015004D:
	// 0015004D mov eax, [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150051 mov [esi+0x24], eax
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x24u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00150054 mov eax, [esi+0x28]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x28u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150057 cmp eax, ebp
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150059 jz 0x00150070
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00150070; }
	// 0015005B cmp edi, [esi+0x30]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x30u); uint32_t a = (uint32_t)(ctx.edi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015005E jz 0x0015009F
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015009F; }
	// 00150060 cmp eax, ebp
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150062 jz 0x00150070
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00150070; }
	// 00150064 add eax, 0xFFFFFFFC
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFFFCu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150067 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00150068 call 0x00028347
	X86_PUSH32(0x15006Du); sub_00028347(ctx, base);
	// 0015006D add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00150070:
	// 00150070 mov ecx, edi
	{ ctx.ecx = (uint32_t)(ctx.edi); }
	// 00150072 shl ecx, 0x04
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t c = (uint32_t)(0x4u) & 31; if (c) { uint32_t r = (uint32_t)((uint32_t)a << c); cf = c <= 32 ? ((uint32_t)a >> (32 - c)) & 1 : 0; of = ((uint32_t)(r >> 31) & 1) ^ cf; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); ctx.ecx = (uint32_t)(r); } }
	// 00150075 add ecx, 0x04
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150078 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 00150079 call 0x00028355
	X86_PUSH32(0x15007Eu); sub_00028355(ctx, base);
	// 0015007E add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150081 cmp eax, ebp
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150083 jz 0x0015009A
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015009A; }
	// 00150085 push 0x19200
	{ uint32_t v = (uint32_t)(0x19200u); X86_PUSH32(v); }
	// 0015008A push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0015008B lea ebx, [eax+0x04]
	ctx.ebx = (uint32_t)((uint32_t)(ctx.eax + 0x4u));
	// 0015008E push 0x10
	{ uint32_t v = (uint32_t)(0x10u); X86_PUSH32(v); }
	// 00150090 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00150091 mov [eax], edi
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150093 call 0x00011310
	X86_PUSH32(0x150098u); sub_00011310(ctx, base);
	// 00150098 jmp 0x0015009C
	goto loc_0015009C;
loc_0015009A:
	// 0015009A xor ebx, ebx
	{ uint32_t a = (uint32_t)(ctx.ebx); uint32_t b = (uint32_t)(ctx.ebx); uint32_t r = (uint32_t)(a ^ b); ctx.ebx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_0015009C:
	// 0015009C mov [esi+0x28], ebx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x28u); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
loc_0015009F:
	// 0015009F mov eax, [esi+0x2C]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x2Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001500A2 cmp eax, ebp
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001500A4 jz 0x001500BB
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_001500BB; }
	// 001500A6 cmp edi, [esi+0x30]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x30u); uint32_t a = (uint32_t)(ctx.edi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001500A9 jz 0x001500F6
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_001500F6; }
	// 001500AB cmp eax, ebp
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001500AD jz 0x001500BB
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_001500BB; }
	// 001500AF add eax, 0xFFFFFFFC
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFFFCu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001500B2 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 001500B3 call 0x00028347
	X86_PUSH32(0x1500B8u); sub_00028347(ctx, base);
	// 001500B8 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_001500BB:
	// 001500BB mov edx, edi
	{ ctx.edx = (uint32_t)(ctx.edi); }
	// 001500BD shl edx, 0x04
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t c = (uint32_t)(0x4u) & 31; if (c) { uint32_t r = (uint32_t)((uint32_t)a << c); cf = c <= 32 ? ((uint32_t)a >> (32 - c)) & 1 : 0; of = ((uint32_t)(r >> 31) & 1) ^ cf; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); ctx.edx = (uint32_t)(r); } }
	// 001500C0 add edx, 0x04
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.edx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001500C3 push edx
	{ uint32_t v = (uint32_t)(ctx.edx); X86_PUSH32(v); }
	// 001500C4 call 0x00028355
	X86_PUSH32(0x1500C9u); sub_00028355(ctx, base);
	// 001500C9 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001500CC cmp eax, ebp
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001500CE jz 0x001500F1
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_001500F1; }
	// 001500D0 push 0x19200
	{ uint32_t v = (uint32_t)(0x19200u); X86_PUSH32(v); }
	// 001500D5 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 001500D6 lea ebx, [eax+0x04]
	ctx.ebx = (uint32_t)((uint32_t)(ctx.eax + 0x4u));
	// 001500D9 push 0x10
	{ uint32_t v = (uint32_t)(0x10u); X86_PUSH32(v); }
	// 001500DB push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 001500DC mov [eax], edi
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 001500DE call 0x00011310
	X86_PUSH32(0x1500E3u); sub_00011310(ctx, base);
	// 001500E3 mov [esi+0x34], ebp
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x34u); X86_MEM32(ea) = (uint32_t)(ctx.ebp); }
	// 001500E6 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 001500E7 mov [esi+0x2C], ebx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x2Cu); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
	// 001500EA mov [esi+0x30], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x30u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 001500ED pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 001500EE ret 0x04
	ctx.esp += 8; return;
loc_001500F1:
	// 001500F1 xor ebx, ebx
	{ uint32_t a = (uint32_t)(ctx.ebx); uint32_t b = (uint32_t)(ctx.ebx); uint32_t r = (uint32_t)(a ^ b); ctx.ebx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001500F3 mov [esi+0x2C], ebx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x2Cu); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
loc_001500F6:
	// 001500F6 mov [esi+0x34], ebp
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x34u); X86_MEM32(ea) = (uint32_t)(ctx.ebp); }
	// 001500F9 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 001500FA mov [esi+0x30], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x30u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 001500FD pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 001500FE ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_00150030, __imp__sub_00150030)

X86_FUNC(__imp__sub_00150110) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150110 test esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150112 mov eax, [ebx+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x24u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150115 jnz 0x00150139
	if (((uint32_t)(ca & cb)) != 0) { goto loc_00150139; }
	// 00150117 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150119 jz 0x0015012A
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015012A; }
	// 0015011B add eax, 0xFFFFFFFC
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFFFCu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015011E push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015011F call 0x00028347
	X86_PUSH32(0x150124u); sub_00028347(ctx, base);
	// 00150124 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150127 mov [ebx+0x24], esi
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x24u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
loc_0015012A:
	// 0015012A mov dword ptr [ebx+0x30], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x30u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00150131 mov dword ptr [ebx+0x34], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x34u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00150138 ret
	ctx.esp += 4; return;
loc_00150139:
	// 00150139 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015013B push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0015013C jz 0x0015015A
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015015A; }
	// 0015013E cmp esi, [ebx+0x30]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x30u); uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150141 jnz 0x0015014A
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_0015014A; }
	// 00150143 mov ecx, [ebx+0x34]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x34u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150146 test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150148 jnz 0x00150189
	if (((uint32_t)(ca & cb)) != 0) { goto loc_00150189; }
loc_0015014A:
	// 0015014A test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015014C jz 0x0015015A
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015015A; }
	// 0015014E add eax, 0xFFFFFFFC
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFFFCu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150151 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00150152 call 0x00028347
	X86_PUSH32(0x150157u); sub_00028347(ctx, base);
	// 00150157 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_0015015A:
	// 0015015A mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 0015015C shl eax, 0x04
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t c = (uint32_t)(0x4u) & 31; if (c) { uint32_t r = (uint32_t)((uint32_t)a << c); cf = c <= 32 ? ((uint32_t)a >> (32 - c)) & 1 : 0; of = ((uint32_t)(r >> 31) & 1) ^ cf; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); ctx.eax = (uint32_t)(r); } }
	// 0015015F add eax, 0x04
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150162 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00150163 call 0x00028355
	X86_PUSH32(0x150168u); sub_00028355(ctx, base);
	// 00150168 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015016B test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015016D jz 0x00150184
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00150184; }
	// 0015016F push 0x19200
	{ uint32_t v = (uint32_t)(0x19200u); X86_PUSH32(v); }
	// 00150174 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00150175 lea edi, [eax+0x04]
	ctx.edi = (uint32_t)((uint32_t)(ctx.eax + 0x4u));
	// 00150178 push 0x10
	{ uint32_t v = (uint32_t)(0x10u); X86_PUSH32(v); }
	// 0015017A push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0015017B mov [eax], esi
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 0015017D call 0x00011310
	X86_PUSH32(0x150182u); sub_00011310(ctx, base);
	// 00150182 jmp 0x00150186
	goto loc_00150186;
loc_00150184:
	// 00150184 xor edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a ^ b); ctx.edi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00150186:
	// 00150186 mov [ebx+0x24], edi
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x24u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
loc_00150189:
	// 00150189 mov eax, [ebx+0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x28u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015018C test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015018E jz 0x001501A5
	if (((uint32_t)(ca & cb)) == 0) { goto loc_001501A5; }
	// 00150190 cmp esi, [ebx+0x30]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x30u); uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150193 jz 0x001501D4
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_001501D4; }
	// 00150195 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150197 jz 0x001501A5
	if (((uint32_t)(ca & cb)) == 0) { goto loc_001501A5; }
	// 00150199 add eax, 0xFFFFFFFC
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFFFCu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015019C push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015019D call 0x00028347
	X86_PUSH32(0x1501A2u); sub_00028347(ctx, base);
	// 001501A2 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_001501A5:
	// 001501A5 mov ecx, esi
	{ ctx.ecx = (uint32_t)(ctx.esi); }
	// 001501A7 shl ecx, 0x04
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t c = (uint32_t)(0x4u) & 31; if (c) { uint32_t r = (uint32_t)((uint32_t)a << c); cf = c <= 32 ? ((uint32_t)a >> (32 - c)) & 1 : 0; of = ((uint32_t)(r >> 31) & 1) ^ cf; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); ctx.ecx = (uint32_t)(r); } }
	// 001501AA add ecx, 0x04
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001501AD push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 001501AE call 0x00028355
	X86_PUSH32(0x1501B3u); sub_00028355(ctx, base);
	// 001501B3 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001501B6 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001501B8 jz 0x001501CF
	if (((uint32_t)(ca & cb)) == 0) { goto loc_001501CF; }
	// 001501BA push 0x19200
	{ uint32_t v = (uint32_t)(0x19200u); X86_PUSH32(v); }
	// 001501BF push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001501C0 lea edi, [eax+0x04]
	ctx.edi = (uint32_t)((uint32_t)(ctx.eax + 0x4u));
	// 001501C3 push 0x10
	{ uint32_t v = (uint32_t)(0x10u); X86_PUSH32(v); }
	// 001501C5 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 001501C6 mov [eax], esi
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 001501C8 call 0x00011310
	X86_PUSH32(0x1501CDu); sub_00011310(ctx, base);
	// 001501CD jmp 0x001501D1
	goto loc_001501D1;
loc_001501CF:
	// 001501CF xor edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a ^ b); ctx.edi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_001501D1:
	// 001501D1 mov [ebx+0x28], edi
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x28u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
loc_001501D4:
	// 001501D4 mov eax, [ebx+0x2C]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x2Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001501D7 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001501D9 jz 0x001501F0
	if (((uint32_t)(ca & cb)) == 0) { goto loc_001501F0; }
	// 001501DB cmp esi, [ebx+0x30]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x30u); uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001501DE jz 0x0015022C
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0015022C; }
	// 001501E0 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001501E2 jz 0x001501F0
	if (((uint32_t)(ca & cb)) == 0) { goto loc_001501F0; }
	// 001501E4 add eax, 0xFFFFFFFC
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFFFCu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001501E7 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 001501E8 call 0x00028347
	X86_PUSH32(0x1501EDu); sub_00028347(ctx, base);
	// 001501ED add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_001501F0:
	// 001501F0 mov edx, esi
	{ ctx.edx = (uint32_t)(ctx.esi); }
	// 001501F2 shl edx, 0x04
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t c = (uint32_t)(0x4u) & 31; if (c) { uint32_t r = (uint32_t)((uint32_t)a << c); cf = c <= 32 ? ((uint32_t)a >> (32 - c)) & 1 : 0; of = ((uint32_t)(r >> 31) & 1) ^ cf; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); ctx.edx = (uint32_t)(r); } }
	// 001501F5 add edx, 0x04
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.edx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001501F8 push edx
	{ uint32_t v = (uint32_t)(ctx.edx); X86_PUSH32(v); }
	// 001501F9 call 0x00028355
	X86_PUSH32(0x1501FEu); sub_00028355(ctx, base);
	// 001501FE add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150201 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150203 jz 0x00150227
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00150227; }
	// 00150205 push 0x19200
	{ uint32_t v = (uint32_t)(0x19200u); X86_PUSH32(v); }
	// 0015020A push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015020B lea edi, [eax+0x04]
	ctx.edi = (uint32_t)((uint32_t)(ctx.eax + 0x4u));
	// 0015020E push 0x10
	{ uint32_t v = (uint32_t)(0x10u); X86_PUSH32(v); }
	// 00150210 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150211 mov [eax], esi
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00150213 call 0x00011310
	X86_PUSH32(0x150218u); sub_00011310(ctx, base);
	// 00150218 mov [ebx+0x2C], edi
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x2Cu); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 0015021B mov [ebx+0x30], esi
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x30u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 0015021E mov dword ptr [ebx+0x34], 0x01
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x34u); X86_MEM32(ea) = (uint32_t)(0x1u); }
	// 00150225 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150226 ret
	ctx.esp += 4; return;
loc_00150227:
	// 00150227 xor edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a ^ b); ctx.edi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150229 mov [ebx+0x2C], edi
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x2Cu); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
loc_0015022C:
	// 0015022C mov [ebx+0x30], esi
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x30u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 0015022F mov dword ptr [ebx+0x34], 0x01
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x34u); X86_MEM32(ea) = (uint32_t)(0x1u); }
	// 00150236 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150237 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00150110, __imp__sub_00150110)

X86_FUNC(__imp__sub_00150240) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150240 sub esp, 0x10
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150243 mov eax, [esp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x18u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150247 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00150248 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00150249 mov ebp, [esp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 0015024D mov ebx, ecx
	{ ctx.ebx = (uint32_t)(ctx.ecx); }
	// 0015024F push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00150250 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150251 lea edi, [ebx+0x08]
	ctx.edi = (uint32_t)((uint32_t)(ctx.ebx + 0x8u));
	// 00150254 lea esi, [ebx+0x68]
	ctx.esi = (uint32_t)((uint32_t)(ctx.ebx + 0x68u));
	// 00150257 mov ecx, 0x06
	{ ctx.ecx = (uint32_t)(0x6u); }
	// 0015025C mov [esp+0x10], edi
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150260 rep movsd
	{ x86_rep_movs(ctx, base, 4); }
	// 00150262 mov ecx, ebp
	{ ctx.ecx = (uint32_t)(ctx.ebp); }
	// 00150264 call 0x00021420
	X86_PUSH32(0x150269u); sub_00021420(ctx, base);
	// 00150269 mov eax, [ebx+0x30]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x30u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015026C xor edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a ^ b); ctx.edi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015026E cmp eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150270 mov [esp+0x24], edi
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x24u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150274 jle 0x001502D7
	if ((int32_t)ca <= (int32_t)cb) { goto loc_001502D7; }
loc_00150276:
	// 00150276 mov edx, [ebx+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x24u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150279 mov esi, [ebx+0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x28u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 0015027C add edx, edi
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a + b); ctx.edx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015027E mov ecx, 0x297AD8
	{ ctx.ecx = (uint32_t)(0x297AD8u); }
	// 00150283 lea eax, [esp+0x14]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esp + 0x14u));
	// 00150287 add esi, edi
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a + b); ctx.esi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150289 call 0x001425C0
	X86_PUSH32(0x15028Eu); sub_001425C0(ctx, base);
	// 0015028E mov ecx, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150290 mov [esi], ecx
	{ uint32_t ea = (uint32_t)(ctx.esi); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150292 mov edx, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150295 mov [esi+0x04], edx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150298 mov eax, [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015029B mov [esi+0x08], eax
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015029E mov ecx, [ebx+0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x28u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001502A1 fld [ecx+edi*1+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + ctx.edi + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001502A5 mov edx, [ebx+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x24u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 001502A8 lea eax, [ecx+edi*1]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ecx + ctx.edi));
	// 001502AB fmul [ebp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001502AE fld [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001502B1 add edi, 0x10
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.edi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001502B4 fmul [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001502B7 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 001502B9 fld [ebp]
	{ uint32_t ea = (uint32_t)(ctx.ebp); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001502BC fmul [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001502BE faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 001502C0 fsubr [edx+edi*1-0x04]
	{ uint32_t ea = (uint32_t)(ctx.edx + ctx.edi + 0xFFFFFFFCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (s - d)); }
	// 001502C4 fstp [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001502C7 mov eax, [esp+0x24]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x24u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001502CB mov ecx, [ebx+0x30]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x30u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001502CE inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001502CF cmp eax, ecx
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001502D1 mov [esp+0x24], eax
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x24u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001502D5 jl 0x00150276
	if ((int32_t)ca < (int32_t)cb) { X86_BARRIER(); goto loc_00150276; }
loc_001502D7:
	// 001502D7 lea eax, [ebx+0x50]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebx + 0x50u));
	// 001502DA mov edi, eax
	{ ctx.edi = (uint32_t)(ctx.eax); }
	// 001502DC lea esi, [ebx+0x38]
	ctx.esi = (uint32_t)((uint32_t)(ctx.ebx + 0x38u));
	// 001502DF mov ecx, 0x06
	{ ctx.ecx = (uint32_t)(0x6u); }
	// 001502E4 rep movsd
	{ x86_rep_movs(ctx, base, 4); }
	// 001502E6 fld [ebp]
	{ uint32_t ea = (uint32_t)(ctx.ebp); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001502E9 fadd [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001502EB fstp [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001502ED fld [ebp]
	{ uint32_t ea = (uint32_t)(ctx.ebp); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001502F0 fadd [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001502F3 fstp [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001502F6 fld [ebp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001502F9 fadd [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001502FC mov edx, [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150300 mov ecx, eax
	{ ctx.ecx = (uint32_t)(ctx.eax); }
	// 00150302 fstp [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150305 fld [ebp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150308 fadd [eax+0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015030B fstp [eax+0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015030E fld [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150311 fadd [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00150314 fstp [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150317 fld [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015031A fadd [eax+0x14]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015031D fstp [eax+0x14]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150320 call 0x0001F760
	X86_PUSH32(0x150325u); sub_0001F760(ctx, base);
	// 00150325 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150326 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00150327 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 00150328 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00150329 add esp, 0x10
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015032C ret 0x08
	ctx.esp += 12; return;
}
X86_WEAK_FUNC(sub_00150240, __imp__sub_00150240)

X86_FUNC(__imp__sub_00150330) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150330 sub esp, 0x14
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150333 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00150334 mov ebx, ecx
	{ ctx.ebx = (uint32_t)(ctx.ecx); }
	// 00150336 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00150337 mov ebp, [esp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 0015033B push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015033C push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0015033D lea eax, [ebx+0x50]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebx + 0x50u));
	// 00150340 mov esi, eax
	{ ctx.esi = (uint32_t)(ctx.eax); }
	// 00150342 lea edi, [ebx+0x68]
	ctx.edi = (uint32_t)((uint32_t)(ctx.ebx + 0x68u));
	// 00150345 mov ecx, 0x06
	{ ctx.ecx = (uint32_t)(0x6u); }
	// 0015034A rep movsd
	{ x86_rep_movs(ctx, base, 4); }
	// 0015034C mov esi, eax
	{ ctx.esi = (uint32_t)(ctx.eax); }
	// 0015034E lea edi, [ebx+0x08]
	ctx.edi = (uint32_t)((uint32_t)(ctx.ebx + 0x8u));
	// 00150351 mov ecx, 0x06
	{ ctx.ecx = (uint32_t)(0x6u); }
	// 00150356 mov [esp+0x10], eax
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015035A mov [esp+0x14], edi
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 0015035E rep movsd
	{ x86_rep_movs(ctx, base, 4); }
	// 00150360 mov ecx, [ebx+0x2C]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x2Cu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150363 mov eax, [ebx+0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x28u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150366 mov [ebx+0x28], ecx
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x28u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150369 mov [ebx+0x2C], eax
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x2Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015036C mov eax, [esp+0x2C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x2Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150370 mov ecx, ebp
	{ ctx.ecx = (uint32_t)(ctx.ebp); }
	// 00150372 call 0x00021420
	X86_PUSH32(0x150377u); sub_00021420(ctx, base);
	// 00150377 mov eax, [ebx+0x30]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x30u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015037A xor edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a ^ b); ctx.edi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015037C cmp eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015037E mov [esp+0x28], edi
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x28u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150382 jle 0x001503E4
	if ((int32_t)ca <= (int32_t)cb) { goto loc_001503E4; }
loc_00150384:
	// 00150384 mov edx, [ebx+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x24u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150387 mov esi, [ebx+0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x28u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 0015038A add edx, edi
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a + b); ctx.edx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015038C mov ecx, 0x297AD8
	{ ctx.ecx = (uint32_t)(0x297AD8u); }
	// 00150391 lea eax, [esp+0x18]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esp + 0x18u));
	// 00150395 add esi, edi
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a + b); ctx.esi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150397 call 0x001425C0
	X86_PUSH32(0x15039Cu); sub_001425C0(ctx, base);
	// 0015039C mov edx, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0015039E mov [esi], edx
	{ uint32_t ea = (uint32_t)(ctx.esi); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 001503A0 mov ecx, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001503A3 mov [esi+0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001503A6 mov edx, [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 001503A9 mov [esi+0x08], edx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 001503AC mov eax, [ebx+0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x28u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001503AF fld [eax+edi*1+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + ctx.edi + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001503B3 mov ecx, [ebx+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x24u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001503B6 add eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001503B8 fmul [ebp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001503BB fld [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001503BE add edi, 0x10
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.edi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001503C1 fmul [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001503C4 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 001503C6 fld [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001503C8 fmul [ebp]
	{ uint32_t ea = (uint32_t)(ctx.ebp); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001503CB faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 001503CD fsubr [ecx+edi*1-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + ctx.edi + 0xFFFFFFFCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (s - d)); }
	// 001503D1 fstp [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001503D4 mov eax, [esp+0x28]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x28u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001503D8 mov ecx, [ebx+0x30]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x30u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001503DB inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001503DC cmp eax, ecx
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001503DE mov [esp+0x28], eax
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x28u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001503E2 jl 0x00150384
	if ((int32_t)ca < (int32_t)cb) { X86_BARRIER(); goto loc_00150384; }
loc_001503E4:
	// 001503E4 mov eax, [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001503E8 mov edi, eax
	{ ctx.edi = (uint32_t)(ctx.eax); }
	// 001503EA lea esi, [ebx+0x38]
	ctx.esi = (uint32_t)((uint32_t)(ctx.ebx + 0x38u));
	// 001503ED mov ecx, 0x06
	{ ctx.ecx = (uint32_t)(0x6u); }
	// 001503F2 rep movsd
	{ x86_rep_movs(ctx, base, 4); }
	// 001503F4 fld [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001503F6 fadd [ebp]
	{ uint32_t ea = (uint32_t)(ctx.ebp); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001503F9 fstp [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001503FB fld [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001503FE fadd [ebp]
	{ uint32_t ea = (uint32_t)(ctx.ebp); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00150401 fstp [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150404 fld [ebp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150407 fadd [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015040A mov edx, [esp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0015040E mov ecx, eax
	{ ctx.ecx = (uint32_t)(ctx.eax); }
	// 00150410 fstp [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150413 fld [ebp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150416 fadd [eax+0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00150419 fstp [eax+0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015041C fld [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015041F fadd [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00150422 fstp [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150425 fld [eax+0x14]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150428 fadd [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015042B fstp [eax+0x14]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015042E call 0x0001F760
	X86_PUSH32(0x150433u); sub_0001F760(ctx, base);
	// 00150433 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150434 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00150435 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 00150436 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00150437 add esp, 0x14
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015043A ret 0x08
	ctx.esp += 12; return;
}
X86_WEAK_FUNC(sub_00150330, __imp__sub_00150330)

X86_FUNC(__imp__sub_00150440) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150440 sub esp, 0x0C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150443 mov eax, [esp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150447 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00150448 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00150449 mov ebp, [esp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x18u); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 0015044D push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015044E mov ebx, ecx
	{ ctx.ebx = (uint32_t)(ctx.ecx); }
	// 00150450 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150451 mov ecx, ebp
	{ ctx.ecx = (uint32_t)(ctx.ebp); }
	// 00150453 call 0x00021420
	X86_PUSH32(0x150458u); sub_00021420(ctx, base);
	// 00150458 mov eax, [ebx+0x30]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x30u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015045B xor esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a ^ b); ctx.esi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015045D cmp eax, esi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015045F mov [esp+0x20], esi
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00150463 jle 0x001504F6
	if ((int32_t)ca <= (int32_t)cb) { goto loc_001504F6; }
	// 00150469 lea esp, [esp]
	ctx.esp = (uint32_t)((uint32_t)(ctx.esp));
loc_00150470:
	// 00150470 mov edx, [ebx+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x24u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150473 mov edi, [ebx+0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x28u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00150476 add edx, esi
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a + b); ctx.edx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150478 mov ecx, 0x297AD8
	{ ctx.ecx = (uint32_t)(0x297AD8u); }
	// 0015047D lea eax, [esp+0x10]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esp + 0x10u));
	// 00150481 add edi, esi
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a + b); ctx.edi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150483 call 0x001425C0
	X86_PUSH32(0x150488u); sub_001425C0(ctx, base);
	// 00150488 mov ecx, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015048A mov [edi], ecx
	{ uint32_t ea = (uint32_t)(ctx.edi); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015048C mov edx, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0015048F mov [edi+0x04], edx
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150492 mov eax, [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150495 mov [edi+0x08], eax
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00150498 mov ecx, [ebx+0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x28u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015049B fld [esi+ecx*1+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esi + ctx.ecx + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015049F mov edx, [ebx+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x24u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 001504A2 lea eax, [esi+ecx*1]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esi + ctx.ecx));
	// 001504A5 fmul [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001504A8 fld [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001504AB fmul [ebp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001504AE faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 001504B0 fld [ebp]
	{ uint32_t ea = (uint32_t)(ctx.ebp); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001504B3 fmul [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001504B5 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 001504B7 fsubr [esi+edx*1+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esi + ctx.edx + 0xCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (s - d)); }
	// 001504BB fstp [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001504BE mov eax, [ebx+0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x28u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001504C1 mov ecx, [ebx+0x2C]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x2Cu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001504C4 mov edx, [eax+esi*1]
	{ uint32_t ea = (uint32_t)(ctx.eax + ctx.esi); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 001504C7 add eax, esi
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001504C9 add ecx, esi
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001504CB mov [ecx], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 001504CD mov edx, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 001504D0 mov [ecx+0x04], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 001504D3 mov edx, [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 001504D6 mov [ecx+0x08], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 001504D9 fld [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001504DC mov eax, [esp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001504E0 fstp [ecx+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001504E3 mov ecx, [ebx+0x30]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x30u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001504E6 inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001504E7 add esi, 0x10
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.esi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001504EA cmp eax, ecx
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001504EC mov [esp+0x20], eax
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001504F0 jl 0x00150470
	if ((int32_t)ca < (int32_t)cb) { X86_BARRIER(); goto loc_00150470; }
loc_001504F6:
	// 001504F6 mov eax, [0x001F9990]
	{ uint32_t ea = (uint32_t)(0x1F9990u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001504FB fld [0x001F9990]
	{ uint32_t ea = (uint32_t)(0x1F9990u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150501 mov [ebx+0x38], eax
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x38u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00150504 fchs
	{ X87_ST(0) = -X87_ST(0); }
	// 00150506 fst [ebx+0x44]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x44u); X86_MEMF32(ea) = (float)X87_ST(0); }
	// 00150509 lea esi, [ebx+0x38]
	ctx.esi = (uint32_t)((uint32_t)(ctx.ebx + 0x38u));
	// 0015050C fst [esi+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x10u); X86_MEMF32(ea) = (float)X87_ST(0); }
	// 0015050F mov ecx, eax
	{ ctx.ecx = (uint32_t)(ctx.eax); }
	// 00150511 mov [esi+0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150514 fstp [esi+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150517 mov edx, eax
	{ ctx.edx = (uint32_t)(ctx.eax); }
	// 00150519 mov [esi+0x08], edx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015051C lea eax, [ebx+0x50]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebx + 0x50u));
	// 0015051F mov ecx, 0x06
	{ ctx.ecx = (uint32_t)(0x6u); }
	// 00150524 mov edi, eax
	{ ctx.edi = (uint32_t)(ctx.eax); }
	// 00150526 rep movsd
	{ x86_rep_movs(ctx, base, 4); }
	// 00150528 fld [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015052A fadd [ebp]
	{ uint32_t ea = (uint32_t)(ctx.ebp); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015052D fstp [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015052F fld [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150532 fadd [ebp]
	{ uint32_t ea = (uint32_t)(ctx.ebp); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00150535 fstp [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150538 fld [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015053B fadd [ebp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015053E lea edi, [ebx+0x68]
	ctx.edi = (uint32_t)((uint32_t)(ctx.ebx + 0x68u));
	// 00150541 mov ecx, 0x06
	{ ctx.ecx = (uint32_t)(0x6u); }
	// 00150546 mov esi, eax
	{ ctx.esi = (uint32_t)(ctx.eax); }
	// 00150548 fstp [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015054B fld [eax+0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015054E fadd [ebp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00150551 fstp [eax+0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150554 fld [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150557 fadd [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015055A fstp [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015055D fld [eax+0x14]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150560 fadd [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00150563 fstp [eax+0x14]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150566 rep movsd
	{ x86_rep_movs(ctx, base, 4); }
	// 00150568 lea edi, [ebx+0x08]
	ctx.edi = (uint32_t)((uint32_t)(ctx.ebx + 0x8u));
	// 0015056B mov ecx, 0x06
	{ ctx.ecx = (uint32_t)(0x6u); }
	// 00150570 mov esi, eax
	{ ctx.esi = (uint32_t)(ctx.eax); }
	// 00150572 rep movsd
	{ x86_rep_movs(ctx, base, 4); }
	// 00150574 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150575 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00150576 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 00150577 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00150578 add esp, 0x0C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015057B ret 0x08
	ctx.esp += 12; return;
}
X86_WEAK_FUNC(sub_00150440, __imp__sub_00150440)

X86_FUNC(__imp__sub_00150580) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150580 sub esp, 0x10
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150583 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00150584 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00150585 mov ebp, [esp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 00150589 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015058A push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0015058B mov esi, eax
	{ ctx.esi = (uint32_t)(ctx.eax); }
	// 0015058D mov ebx, ecx
	{ ctx.ebx = (uint32_t)(ctx.ecx); }
	// 0015058F call 0x00150110
	X86_PUSH32(0x150594u); sub_00150110(ctx, base);
	// 00150594 xor edx, edx
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a ^ b); ctx.edx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150596 cmp esi, 0x04
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150599 mov [esp+0x10], edx
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015059D jl 0x00150670
	if ((int32_t)ca < (int32_t)cb) { goto loc_00150670; }
	// 001505A3 mov ecx, 0x08
	{ ctx.ecx = (uint32_t)(0x8u); }
	// 001505A8 sub ecx, ebp
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a - b); ctx.ecx = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001505AA mov [esp+0x18], ecx
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x18u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001505AE mov ecx, 0x18
	{ ctx.ecx = (uint32_t)(0x18u); }
	// 001505B3 sub ecx, ebp
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a - b); ctx.ecx = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001505B5 mov edx, 0xFFFFFFE8
	{ ctx.edx = (uint32_t)(0xFFFFFFE8u); }
	// 001505BA sub edx, ebp
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a - b); ctx.edx = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001505BC mov edi, 0x03
	{ ctx.edi = (uint32_t)(0x3u); }
	// 001505C1 lea eax, [ebp+0x18]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0x18u));
	// 001505C4 mov [esp+0x1C], ecx
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001505C8 mov [esp+0x14], edx
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 001505CC jmp 0x001505D2
	goto loc_001505D2;
loc_001505CE:
	// 001505CE mov edx, [esp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
loc_001505D2:
	// 001505D2 mov ecx, [ebx+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x24u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001505D5 mov ebp, [eax-0x18]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFE8u); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 001505D8 add edx, eax
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a + b); ctx.edx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001505DA mov [ecx+edx*1], ebp
	{ uint32_t ea = (uint32_t)(ctx.ecx + ctx.edx); X86_MEM32(ea) = (uint32_t)(ctx.ebp); }
	// 001505DD mov ebp, [eax-0x14]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFECu); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 001505E0 add ecx, edx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001505E2 mov [ecx+0x04], ebp
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.ebp); }
	// 001505E5 mov ebp, [eax-0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFF0u); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 001505E8 mov [ecx+0x08], ebp
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.ebp); }
	// 001505EB fld [eax-0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFF4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001505EE mov ebp, [esp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x18u); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 001505F2 fstp [ecx+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001505F5 mov ecx, [ebx+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x24u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001505F8 lea ecx, [edx+ecx*1+0x10]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.edx + ctx.ecx + 0x10u));
	// 001505FC mov edx, [eax-0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFF8u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 001505FF mov [ecx], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150601 mov edx, [eax-0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFFCu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150604 mov [ecx+0x04], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150607 mov edx, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150609 mov [ecx+0x08], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015060C fld [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015060F fstp [ecx+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150612 mov ecx, [ebx+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x24u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150615 mov edx, [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150618 add ecx, ebp
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015061A mov ebp, [esp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 0015061E mov [ecx+eax*1], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150621 mov edx, [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150624 add ecx, eax
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150626 mov [ecx+0x04], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150629 mov edx, [eax+0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0015062C mov [ecx+0x08], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015062F fld [eax+0x14]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150632 fstp [ecx+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150635 mov ecx, [ebx+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x24u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150638 mov edx, [eax+0x18]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x18u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0015063B add ecx, ebp
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015063D add ecx, eax
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015063F mov [ecx], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150641 mov edx, [eax+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x1Cu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150644 mov [ecx+0x04], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150647 mov edx, [eax+0x20]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x20u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0015064A mov [ecx+0x08], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015064D fld [eax+0x24]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x24u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150650 mov edx, [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150654 add edx, 0x04
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.edx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150657 add edi, 0x04
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.edi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015065A add eax, 0x40
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x40u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015065D cmp edi, esi
	{ uint32_t a = (uint32_t)(ctx.edi), b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015065F fstp [ecx+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150662 mov [esp+0x10], edx
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150666 jl 0x001505CE
	if ((int32_t)ca < (int32_t)cb) { X86_BARRIER(); goto loc_001505CE; }
	// 0015066C mov ebp, [esp+0x24]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x24u); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
loc_00150670:
	// 00150670 cmp edx, esi
	{ uint32_t a = (uint32_t)(ctx.edx), b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150672 jnl 0x001506A9
	if ((int32_t)ca >= (int32_t)cb) { goto loc_001506A9; }
	// 00150674 mov eax, edx
	{ ctx.eax = (uint32_t)(ctx.edx); }
	// 00150676 shl eax, 0x04
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t c = (uint32_t)(0x4u) & 31; if (c) { uint32_t r = (uint32_t)((uint32_t)a << c); cf = c <= 32 ? ((uint32_t)a >> (32 - c)) & 1 : 0; of = ((uint32_t)(r >> 31) & 1) ^ cf; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); ctx.eax = (uint32_t)(r); } }
	// 00150679 mov edi, 0xFFFFFFF8
	{ ctx.edi = (uint32_t)(0xFFFFFFF8u); }
	// 0015067E sub edi, ebp
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a - b); ctx.edi = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150680 lea ecx, [eax+ebp*1+0x08]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.eax + ctx.ebp + 0x8u));
	// 00150684 sub esi, edx
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a - b); ctx.esi = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00150686:
	// 00150686 mov eax, [ebx+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x24u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150689 mov edx, [ecx-0x08]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0xFFFFFFF8u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0015068C add eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015068E add eax, ecx
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150690 mov [eax], edx
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150692 mov edx, [ecx-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0xFFFFFFFCu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150695 mov [eax+0x04], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150698 mov edx, [ecx]
	{ uint32_t ea = (uint32_t)(ctx.ecx); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0015069A mov [eax+0x08], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015069D fld [ecx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001506A0 add ecx, 0x10
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001506A3 dec esi
	{ uint32_t a = (uint32_t)(ctx.esi);  uint32_t r = (uint32_t)(a - 1); ctx.esi = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001506A4 fstp [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001506A7 jnz 0x00150686
	if (!zf) { X86_BARRIER(); goto loc_00150686; }
loc_001506A9:
	// 001506A9 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 001506AA pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001506AB pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 001506AC pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 001506AD add esp, 0x10
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001506B0 ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_00150580, __imp__sub_00150580)

X86_FUNC(__imp__sub_001506C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001506C0 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 001506C1 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 001506C2 movsx ebp, byte ptr [ebx]
	{ uint32_t ea = (uint32_t)(ctx.ebx); ctx.ebp = (uint32_t)((uint32_t)(int8_t)(X86_MEM8(ea))); }
	// 001506C5 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001506C6 lea esi, [ebx+0x01]
	ctx.esi = (uint32_t)((uint32_t)(ctx.ebx + 0x1u));
	// 001506C9 xor ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a ^ b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001506CB test ebp, ebp
	{ uint32_t a = (uint32_t)(ctx.ebp), b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001506CD push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 001506CE mov [esp+0x0C], esi
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 001506D2 mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 001506D4 jz 0x001506DF
	if (((uint32_t)(ca & cb)) == 0) { goto loc_001506DF; }
loc_001506D6:
	// 001506D6 movsx edx, byte ptr [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.edx = (uint32_t)((uint32_t)(int8_t)(X86_MEM8(ea))); }
	// 001506D9 inc ecx
	{ uint32_t a = (uint32_t)(ctx.ecx);  uint32_t r = (uint32_t)(a + 1); ctx.ecx = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001506DA inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001506DB test edx, edx
	{ uint32_t a = (uint32_t)(ctx.edx), b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001506DD jnz 0x001506D6
	if (((uint32_t)(ca & cb)) != 0) { X86_BARRIER(); goto loc_001506D6; }
loc_001506DF:
	// 001506DF lea edi, [ecx-0x01]
	ctx.edi = (uint32_t)((uint32_t)(ctx.ecx + 0xFFFFFFFFu));
	// 001506E2 test edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001506E4 jnl 0x001506F1
	if (((int32_t)(ca & cb)) >= 0) { goto loc_001506F1; }
	// 001506E6 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_001506E8:
	// 001506E8 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 001506E9 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001506EA pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 001506EB pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001506EC ret
	ctx.esp += 4; return;
loc_001506ED:
	// 001506ED mov esi, [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
loc_001506F1:
	// 001506F1 test edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001506F3 mov ecx, edi
	{ ctx.ecx = (uint32_t)(ctx.edi); }
	// 001506F5 mov eax, ebx
	{ ctx.eax = (uint32_t)(ctx.ebx); }
	// 001506F7 jnl 0x0015070D
	if (((int32_t)(ca & cb)) >= 0) { goto loc_0015070D; }
	// 001506F9 xor edx, edx
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a ^ b); ctx.edx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001506FB test ebp, ebp
	{ uint32_t a = (uint32_t)(ctx.ebp), b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001506FD mov ecx, esi
	{ ctx.ecx = (uint32_t)(ctx.esi); }
	// 001506FF jz 0x0015070A
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015070A; }
loc_00150701:
	// 00150701 movsx esi, byte ptr [ecx]
	{ uint32_t ea = (uint32_t)(ctx.ecx); ctx.esi = (uint32_t)((uint32_t)(int8_t)(X86_MEM8(ea))); }
	// 00150704 inc edx
	{ uint32_t a = (uint32_t)(ctx.edx);  uint32_t r = (uint32_t)(a + 1); ctx.edx = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150705 inc ecx
	{ uint32_t a = (uint32_t)(ctx.ecx);  uint32_t r = (uint32_t)(a + 1); ctx.ecx = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150706 test esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150708 jnz 0x00150701
	if (((uint32_t)(ca & cb)) != 0) { X86_BARRIER(); goto loc_00150701; }
loc_0015070A:
	// 0015070A lea ecx, [edx+edi*1]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.edx + ctx.edi));
loc_0015070D:
	// 0015070D test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015070F jle 0x00150724
	if (((int32_t)(ca & cb)) <= 0) { goto loc_00150724; }
loc_00150711:
	// 00150711 movsx edx, byte ptr [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.edx = (uint32_t)((uint32_t)(int8_t)(X86_MEM8(ea))); }
	// 00150714 dec ecx
	{ uint32_t a = (uint32_t)(ctx.ecx);  uint32_t r = (uint32_t)(a - 1); ctx.ecx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150715 mov esi, eax
	{ ctx.esi = (uint32_t)(ctx.eax); }
	// 00150717 inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150718 test edx, edx
	{ uint32_t a = (uint32_t)(ctx.edx), b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015071A jz 0x00150722
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00150722; }
	// 0015071C test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015071E jnle 0x00150711
	if (((int32_t)(ca & cb)) > 0) { X86_BARRIER(); goto loc_00150711; }
	// 00150720 jmp 0x00150724
	goto loc_00150724;
loc_00150722:
	// 00150722 mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
loc_00150724:
	// 00150724 movsx eax, byte ptr [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.eax = (uint32_t)((uint32_t)(int8_t)(X86_MEM8(ea))); }
	// 00150727 cmp eax, [esp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015072B jz 0x00150737
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00150737; }
	// 0015072D dec edi
	{ uint32_t a = (uint32_t)(ctx.edi);  uint32_t r = (uint32_t)(a - 1); ctx.edi = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015072E jns 0x001506ED
	if (!sf) { X86_BARRIER(); goto loc_001506ED; }
	// 00150730 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150731 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00150732 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150734 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 00150735 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00150736 ret
	ctx.esp += 4; return;
loc_00150737:
	// 00150737 test edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150739 mov ecx, edi
	{ ctx.ecx = (uint32_t)(ctx.edi); }
	// 0015073B mov eax, ebx
	{ ctx.eax = (uint32_t)(ctx.ebx); }
	// 0015073D jnl 0x0015075C
	if (((int32_t)(ca & cb)) >= 0) { goto loc_0015075C; }
	// 0015073F mov ecx, [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150743 xor edx, edx
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a ^ b); ctx.edx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150745 test ebp, ebp
	{ uint32_t a = (uint32_t)(ctx.ebp), b = (uint32_t)(ctx.ebp); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150747 jz 0x00150759
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00150759; }
	// 00150749 lea esp, [esp]
	ctx.esp = (uint32_t)((uint32_t)(ctx.esp));
loc_00150750:
	// 00150750 movsx esi, byte ptr [ecx]
	{ uint32_t ea = (uint32_t)(ctx.ecx); ctx.esi = (uint32_t)((uint32_t)(int8_t)(X86_MEM8(ea))); }
	// 00150753 inc edx
	{ uint32_t a = (uint32_t)(ctx.edx);  uint32_t r = (uint32_t)(a + 1); ctx.edx = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150754 inc ecx
	{ uint32_t a = (uint32_t)(ctx.ecx);  uint32_t r = (uint32_t)(a + 1); ctx.ecx = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150755 test esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150757 jnz 0x00150750
	if (((uint32_t)(ca & cb)) != 0) { X86_BARRIER(); goto loc_00150750; }
loc_00150759:
	// 00150759 lea ecx, [edx+edi*1]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.edx + ctx.edi));
loc_0015075C:
	// 0015075C test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015075E jle 0x001506E8
	if (((int32_t)(ca & cb)) <= 0) { X86_BARRIER(); goto loc_001506E8; }
loc_00150760:
	// 00150760 movsx edx, byte ptr [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.edx = (uint32_t)((uint32_t)(int8_t)(X86_MEM8(ea))); }
	// 00150763 dec ecx
	{ uint32_t a = (uint32_t)(ctx.ecx);  uint32_t r = (uint32_t)(a - 1); ctx.ecx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150764 mov esi, eax
	{ ctx.esi = (uint32_t)(ctx.eax); }
	// 00150766 inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150767 test edx, edx
	{ uint32_t a = (uint32_t)(ctx.edx), b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150769 jz 0x00150774
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00150774; }
	// 0015076B test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015076D jnle 0x00150760
	if (((int32_t)(ca & cb)) > 0) { X86_BARRIER(); goto loc_00150760; }
	// 0015076F pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150770 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00150771 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 00150772 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00150773 ret
	ctx.esp += 4; return;
loc_00150774:
	// 00150774 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150775 mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 00150777 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00150778 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 00150779 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015077A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001506C0, __imp__sub_001506C0)

X86_FUNC(__imp__sub_00150780) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150780 sub esp, 0x18
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x18u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150783 fld [ecx]
	{ uint32_t ea = (uint32_t)(ctx.ecx); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150785 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00150786 fsub [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 00150788 xor esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a ^ b); ctx.esi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015078A fstp [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015078E fld [ecx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150791 fsub [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 00150794 fstp [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150798 fld [ecx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015079B lea ecx, [esp+0x04]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.esp + 0x4u));
	// 0015079F fsub [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 001507A2 lea eax, [esp+0x10]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esp + 0x10u));
	// 001507A6 fstp [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001507AA call 0x00149EC0
	X86_PUSH32(0x1507AFu); sub_00149EC0(ctx, base);
	// 001507AF fld [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001507B3 fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 001507B9 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 001507BB test ah, 0x41
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x41u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 001507BE jnz 0x001507C5
	if (((uint8_t)(ca & cb)) != 0) { goto loc_001507C5; }
	// 001507C0 mov esi, 0x01
	{ ctx.esi = (uint32_t)(0x1u); }
loc_001507C5:
	// 001507C5 fld [esp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x18u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001507C9 fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 001507CF fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 001507D1 test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 001507D4 jp 0x001507D9
	if (pf) { goto loc_001507D9; }
	// 001507D6 add esi, 0x02
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(0x2u); uint32_t r = (uint32_t)(a + b); ctx.esi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_001507D9:
	// 001507D9 fld [esp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001507DD fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 001507E3 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 001507E5 test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 001507E8 jp 0x001507ED
	if (pf) { goto loc_001507ED; }
	// 001507EA add esi, 0x04
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_001507ED:
	// 001507ED mov ecx, esi
	{ ctx.ecx = (uint32_t)(ctx.esi); }
	// 001507EF mov eax, 0x01
	{ ctx.eax = (uint32_t)(0x1u); }
	// 001507F4 shl eax, cl
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t c = (uint32_t)(((uint8_t)ctx.ecx)) & 31; if (c) { uint32_t r = (uint32_t)((uint32_t)a << c); cf = c <= 32 ? ((uint32_t)a >> (32 - c)) & 1 : 0; of = ((uint32_t)(r >> 31) & 1) ^ cf; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); ctx.eax = (uint32_t)(r); } }
	// 001507F6 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001507F7 add esp, 0x18
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x18u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001507FA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00150780, __imp__sub_00150780)

X86_FUNC(__imp__sub_00150800) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150800 mov eax, ecx
	{ ctx.eax = (uint32_t)(ctx.ecx); }
	// 00150802 xor ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a ^ b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150804 mov [eax+0x38], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x38u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150807 mov [eax+0x3C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x3Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015080A mov edx, 0x3F800000
	{ ctx.edx = (uint32_t)(0x3F800000u); }
	// 0015080F mov [eax+0x40], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x40u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150812 mov [eax+0x44], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x44u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150815 mov [eax+0x48], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x48u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150818 mov [eax+0x4C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015081B mov [eax+0x50], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x50u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015081E mov [eax+0x54], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x54u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150821 mov dword ptr [eax], 0x3F333333
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(0x3F333333u); }
	// 00150827 mov dword ptr [eax+0x04], 0x3F000000
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEM32(ea) = (uint32_t)(0x3F000000u); }
	// 0015082E mov dword ptr [eax+0x08], 0x42C80000
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); X86_MEM32(ea) = (uint32_t)(0x42C80000u); }
	// 00150835 mov [eax+0x0C], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150838 mov dword ptr [eax+0x10], 0x3F400000
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); X86_MEM32(ea) = (uint32_t)(0x3F400000u); }
	// 0015083F mov [eax+0x30], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x30u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150842 mov [eax+0x37], cl
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x37u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 00150845 mov [eax+0x36], cl
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x36u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 00150848 mov [eax+0x35], cl
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x35u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 0015084B mov [eax+0x34], cl
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x34u); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 0015084E mov [eax+0x1C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x1Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150851 mov [eax+0x20], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x20u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150854 mov [eax+0x24], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x24u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150857 mov [eax+0x28], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x28u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015085A mov [eax+0x14], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015085D mov [eax+0x18], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x18u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150860 mov [eax+0x38], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x38u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150863 mov [eax+0x3C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x3Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150866 mov [eax+0x40], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x40u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150869 mov [eax+0x44], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x44u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015086C mov [eax+0x48], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x48u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015086F mov [eax+0x4C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150872 mov [eax+0x50], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x50u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150875 mov [eax+0x54], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x54u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150878 mov [eax+0x64], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x64u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015087B mov [eax+0x68], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x68u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015087E mov [eax+0x6C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x6Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150881 mov [eax+0x70], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x70u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150884 mov [eax+0x74], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x74u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150887 mov [eax+0x78], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x78u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015088A mov [eax+0x7C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x7Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015088D mov [eax+0x80], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x80u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150893 mov [eax+0x84], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x84u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150899 mov [eax+0x60], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x60u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015089C mov [eax+0x5C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x5Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015089F mov [eax+0x58], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x58u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001508A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00150800, __imp__sub_00150800)

X86_FUNC(__imp__sub_001508B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001508B0 cmp eax, 0x0C
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001508B3 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001508B4 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 001508B5 jnl 0x001508DB
	if ((int32_t)ca >= (int32_t)cb) { goto loc_001508DB; }
	// 001508B7 mov esi, 0x01
	{ ctx.esi = (uint32_t)(0x1u); }
	// 001508BC shl esi, cl
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t c = (uint32_t)(((uint8_t)ctx.ecx)) & 31; if (c) { uint32_t r = (uint32_t)((uint32_t)a << c); cf = c <= 32 ? ((uint32_t)a >> (32 - c)) & 1 : 0; of = ((uint32_t)(r >> 31) & 1) ^ cf; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); ctx.esi = (uint32_t)(r); } }
loc_001508BE:
	// 001508BE mov edi, [0x001D0920]
	{ uint32_t ea = (uint32_t)(0x1D0920u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 001508C4 or edi, esi
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a | b); ctx.edi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001508C6 shl ecx, 0x05
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t c = (uint32_t)(0x5u) & 31; if (c) { uint32_t r = (uint32_t)((uint32_t)a << c); cf = c <= 32 ? ((uint32_t)a >> (32 - c)) & 1 : 0; of = ((uint32_t)(r >> 31) & 1) ^ cf; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); ctx.ecx = (uint32_t)(r); } }
	// 001508C9 mov [0x001D0920], edi
	{ uint32_t ea = (uint32_t)(0x1D0920u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 001508CF add ecx, eax
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001508D1 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 001508D2 mov [ecx*4+0x1CE690], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx * 4u + 0x1CE690u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 001508D9 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001508DA ret
	ctx.esp += 4; return;
loc_001508DB:
	// 001508DB cmp eax, 0x16
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(0x16u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001508DE jnl 0x001508E9
	if ((int32_t)ca >= (int32_t)cb) { goto loc_001508E9; }
	// 001508E0 mov esi, [eax*4+0x21AA98]
	{ uint32_t ea = (uint32_t)(ctx.eax * 4u + 0x21AA98u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 001508E7 jmp 0x001508BE
	X86_BARRIER();
	goto loc_001508BE;
loc_001508E9:
	// 001508E9 cmp eax, 0x1C
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(0x1Cu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001508EC jnz 0x001508F8
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_001508F8; }
	// 001508EE push edx
	{ uint32_t v = (uint32_t)(ctx.edx); X86_PUSH32(v); }
	// 001508EF push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 001508F0 call 0x001BF2B0
	X86_PUSH32(0x1508F5u); sub_001BF2B0(ctx, base);
	// 001508F5 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 001508F6 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001508F7 ret
	ctx.esp += 4; return;
loc_001508F8:
	// 001508F8 cmp eax, 0x1D
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(0x1Du); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001508FB jnz 0x00150907
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150907; }
	// 001508FD push edx
	{ uint32_t v = (uint32_t)(ctx.edx); X86_PUSH32(v); }
	// 001508FE push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 001508FF call 0x001BF430
	X86_PUSH32(0x150904u); sub_001BF430(ctx, base);
	// 00150904 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150905 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00150906 ret
	ctx.esp += 4; return;
loc_00150907:
	// 00150907 cmp eax, 0x1E
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(0x1Eu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015090A jnz 0x00150916
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150916; }
	// 0015090C push edx
	{ uint32_t v = (uint32_t)(ctx.edx); X86_PUSH32(v); }
	// 0015090D push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 0015090E call 0x001BF480
	X86_PUSH32(0x150913u); sub_001BF480(ctx, base);
	// 00150913 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150914 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00150915 ret
	ctx.esp += 4; return;
loc_00150916:
	// 00150916 cmp eax, 0x1B
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(0x1Bu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150919 jnle 0x00150923
	if ((int32_t)ca > (int32_t)cb) { goto loc_00150923; }
	// 0015091B push edx
	{ uint32_t v = (uint32_t)(ctx.edx); X86_PUSH32(v); }
	// 0015091C push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015091D push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 0015091E call 0x001BF3C0
	X86_PUSH32(0x150923u); sub_001BF3C0(ctx, base);
loc_00150923:
	// 00150923 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150924 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00150925 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001508B0, __imp__sub_001508B0)

X86_FUNC(__imp__sub_00150930) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150930 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00150931 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00150932 mov dword ptr [edi], 0x1FC054
	{ uint32_t ea = (uint32_t)(ctx.edi); X86_MEM32(ea) = (uint32_t)(0x1FC054u); }
	// 00150938 lea esi, [edi+0x0C]
	ctx.esi = (uint32_t)((uint32_t)(ctx.edi + 0xCu));
	// 0015093B mov ebx, 0x04
	{ ctx.ebx = (uint32_t)(0x4u); }
loc_00150940:
	// 00150940 mov ecx, esi
	{ ctx.ecx = (uint32_t)(ctx.esi); }
	// 00150942 call 0x00150800
	X86_PUSH32(0x150947u); sub_00150800(ctx, base);
	// 00150947 add esi, 0x88
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(0x88u); uint32_t r = (uint32_t)(a + b); ctx.esi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015094D dec ebx
	{ uint32_t a = (uint32_t)(ctx.ebx);  uint32_t r = (uint32_t)(a - 1); ctx.ebx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015094E jnz 0x00150940
	if (!zf) { X86_BARRIER(); goto loc_00150940; }
	// 00150950 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150952 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00150953 mov [edi+0x08], eax
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00150956 mov [edi+0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00150959 mov dword ptr [edi+0x22C], 0x3F800000
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x22Cu); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00150963 mov eax, edi
	{ ctx.eax = (uint32_t)(ctx.edi); }
	// 00150965 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00150966 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00150930, __imp__sub_00150930)

X86_FUNC(__imp__sub_00150970) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150970 sub esp, 0x58
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x58u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150973 fld [0x0021AFD8]
	{ uint32_t ea = (uint32_t)(0x21AFD8u); x87_push(ctx, X86_MEMF64(ea)); }
	// 00150979 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 0015097A fcos
	{ X87_ST(0) = std::cos(X87_ST(0)); ctx.fsw &= ~0x400; }
	// 0015097C push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015097D mov ebx, eax
	{ ctx.ebx = (uint32_t)(ctx.eax); }
	// 0015097F lea eax, [esp+0x18]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esp + 0x18u));
	// 00150983 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00150984 lea esi, [esp+0x40]
	ctx.esi = (uint32_t)((uint32_t)(ctx.esp + 0x40u));
	// 00150988 mov dword ptr [esp+0x1C], 0x3F800000
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00150990 mov dword ptr [esp+0x20], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00150998 mov dword ptr [esp+0x24], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x24u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001509A0 mov dword ptr [esp+0x28], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x28u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001509A8 mov dword ptr [esp+0x34], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x34u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001509B0 fld [0x0021AFD8]
	{ uint32_t ea = (uint32_t)(0x21AFD8u); x87_push(ctx, X86_MEMF64(ea)); }
	// 001509B6 fsin
	{ X87_ST(0) = std::sin(X87_ST(0)); ctx.fsw &= ~0x400; }
	// 001509B8 fld st0
	{ double v = X87_ST(0); x87_push(ctx, v); }
	// 001509BA fchs
	{ X87_ST(0) = -X87_ST(0); }
	// 001509BC fld st2
	{ double v = X87_ST(2); x87_push(ctx, v); }
	// 001509BE fstp [esp+0x2C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x2Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001509C2 fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 001509C4 fstp [esp+0x30]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x30u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001509C8 fstp [esp+0x38]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x38u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001509CC fstp [esp+0x3C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x3Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001509D0 call 0x00011060
	X86_PUSH32(0x1509D5u); sub_00011060(ctx, base);
	// 001509D5 lea ecx, [esp+0x18]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.esp + 0x18u));
	// 001509D9 cmp ecx, eax
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001509DB jz 0x00150A19
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00150A19; }
	// 001509DD mov edx, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 001509DF fld [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001509E2 mov ecx, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001509E5 mov [esp+0x18], edx
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x18u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 001509E9 mov edx, [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 001509EC mov [esp+0x1C], ecx
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001509F0 mov ecx, [eax+0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001509F3 mov [esp+0x24], edx
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x24u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 001509F7 mov edx, [eax+0x14]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 001509FA mov [esp+0x28], ecx
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x28u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001509FE mov ecx, [eax+0x18]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x18u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150A01 mov [esp+0x2C], edx
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x2Cu); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150A05 mov edx, [eax+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x1Cu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150A08 mov eax, [eax+0x20]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x20u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150A0B mov [esp+0x30], ecx
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x30u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150A0F mov [esp+0x34], edx
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x34u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150A13 mov [esp+0x38], eax
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x38u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00150A17 jmp 0x00150A1D
	goto loc_00150A1D;
loc_00150A19:
	// 00150A19 fld [esp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); x87_push(ctx, (double)X86_MEMF32(ea)); }
loc_00150A1D:
	// 00150A1D mov ecx, [ebx]
	{ uint32_t ea = (uint32_t)(ctx.ebx); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150A1F mov [edi+0x64], ecx
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x64u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150A22 mov edx, [ebx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x4u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150A25 mov ecx, [esp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x18u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150A29 mov [edi+0x68], edx
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x68u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150A2C mov eax, [ebx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150A2F mov edx, [esp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150A33 mov [edi+0x6C], eax
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x6Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00150A36 fstp [edi+0x78]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x78u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150A39 fld [esp+0x30]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x30u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150A3D mov [edi+0x70], ecx
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x70u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150A40 fchs
	{ X87_ST(0) = -X87_ST(0); }
	// 00150A42 mov [edi+0x74], edx
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x74u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150A45 fld [esp+0x34]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x34u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150A49 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00150A4B fchs
	{ X87_ST(0) = -X87_ST(0); }
	// 00150A4D push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00150A4F fld [esp+0x40]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x40u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150A53 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00150A55 fchs
	{ X87_ST(0) = -X87_ST(0); }
	// 00150A57 mov ebx, 0x3F800000
	{ ctx.ebx = (uint32_t)(0x3F800000u); }
	// 00150A5C fstp [esp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150A60 mov eax, [esp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150A64 fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 00150A66 mov [edi+0x90], eax
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x90u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00150A6C fstp [edi+0x88]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x88u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150A72 push 0x3F000000
	{ uint32_t v = (uint32_t)(0x3F000000u); X86_PUSH32(v); }
	// 00150A77 lea esi, [esp+0x18]
	ctx.esi = (uint32_t)((uint32_t)(ctx.esp + 0x18u));
	// 00150A7B fstp [edi+0x8C]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150A81 fld [esp+0x34]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x34u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150A85 fchs
	{ X87_ST(0) = -X87_ST(0); }
	// 00150A87 fld [esp+0x38]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x38u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150A8B fchs
	{ X87_ST(0) = -X87_ST(0); }
	// 00150A8D fld [esp+0x3C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150A91 fchs
	{ X87_ST(0) = -X87_ST(0); }
	// 00150A93 fstp [esp+0x24]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x24u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150A97 mov ecx, [esp+0x24]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x24u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150A9B fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 00150A9D mov [edi+0x84], ecx
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x84u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150AA3 fstp [edi+0x7C]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x7Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150AA6 fstp [edi+0x80]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x80u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150AAC mov dword ptr [edi+0x14], 0x42C80000
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x14u); X86_MEM32(ea) = (uint32_t)(0x42C80000u); }
	// 00150AB3 mov dword ptr [edi+0x10], 0x3DCCCCCD
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x10u); X86_MEM32(ea) = (uint32_t)(0x3DCCCCCDu); }
	// 00150ABA mov dword ptr [edi+0x0C], 0x3F333333
	{ uint32_t ea = (uint32_t)(ctx.edi + 0xCu); X86_MEM32(ea) = (uint32_t)(0x3F333333u); }
	// 00150AC1 mov [edi+0x20], ebx
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x20u); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
	// 00150AC4 call 0x000118E0
	X86_PUSH32(0x150AC9u); sub_000118E0(ctx, base);
	// 00150AC9 mov edx, [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150ACD mov [edi+0x40], edx
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x40u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150AD0 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00150AD1 mov [edi+0x4C], ebx
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4Cu); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
	// 00150AD4 mov [edi+0x50], ebx
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x50u); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
	// 00150AD7 mov dword ptr [edi+0x44], 0x00
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x44u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00150ADE mov dword ptr [edi+0x48], 0x00
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x48u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00150AE5 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00150AE6 add esp, 0x58
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x58u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150AE9 ret 0x08
	ctx.esp += 12; return;
}
X86_WEAK_FUNC(sub_00150970, __imp__sub_00150970)

X86_FUNC(__imp__sub_00150AF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150AF0 cmp esi, 0x5C
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x5Cu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150AF3 jnl 0x00150B0B
	if ((int32_t)ca >= (int32_t)cb) { goto loc_00150B0B; }
	// 00150AF5 mov ecx, [esi*4+0x21ABA0]
	{ uint32_t ea = (uint32_t)(ctx.esi * 4u + 0x21ABA0u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150AFC mov edx, edi
	{ ctx.edx = (uint32_t)(ctx.edi); }
	// 00150AFE call 0x001BF280
	X86_PUSH32(0x150B03u); sub_001BF280(ctx, base);
	// 00150B03 mov [esi*4+0x1D0928], edi
	{ uint32_t ea = (uint32_t)(ctx.esi * 4u + 0x1D0928u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150B0A ret
	ctx.esp += 4; return;
loc_00150B0B:
	// 00150B0B cmp esi, 0x88
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x88u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150B11 jnl 0x00150B30
	if ((int32_t)ca >= (int32_t)cb) { goto loc_00150B30; }
	// 00150B13 mov ecx, [0x001D0920]
	{ uint32_t ea = (uint32_t)(0x1D0920u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150B19 mov eax, [esi*4+0x21A980]
	{ uint32_t ea = (uint32_t)(ctx.esi * 4u + 0x21A980u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150B20 or ecx, eax
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a | b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150B22 mov [0x001D0920], ecx
	{ uint32_t ea = (uint32_t)(0x1D0920u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00150B28 mov [esi*4+0x1D0928], edi
	{ uint32_t ea = (uint32_t)(ctx.esi * 4u + 0x1D0928u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150B2F ret
	ctx.esp += 4; return;
loc_00150B30:
	// 00150B30 jnz 0x00150B4F
	if (!zf) { goto loc_00150B4F; }
	// 00150B32 mov ecx, [0x001D0918]
	{ uint32_t ea = (uint32_t)(0x1D0918u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150B38 mov [ecx+0x378], edi
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x378u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150B3E or dword ptr [0x001D0920], 0x4000
	{ uint32_t ea = (uint32_t)(0x1D0920u); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x4000u); uint32_t r = (uint32_t)(a | b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150B48 mov [0x001D0B48], edi
	{ uint32_t ea = (uint32_t)(0x1D0B48u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150B4E ret
	ctx.esp += 4; return;
loc_00150B4F:
	// 00150B4F cmp esi, 0x89
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x89u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150B55 jnz 0x00150B5E
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150B5E; }
	// 00150B57 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150B58 call 0x001BF200
	X86_PUSH32(0x150B5Du); sub_001BF200(ctx, base);
	// 00150B5D ret
	ctx.esp += 4; return;
loc_00150B5E:
	// 00150B5E cmp esi, 0x8A
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x8Au); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150B64 jnz 0x00150B6D
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150B6D; }
	// 00150B66 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150B67 call 0x001BE940
	X86_PUSH32(0x150B6Cu); sub_001BE940(ctx, base);
	// 00150B6C ret
	ctx.esp += 4; return;
loc_00150B6D:
	// 00150B6D cmp esi, 0x8B
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x8Bu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150B73 jnz 0x00150B7C
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150B7C; }
	// 00150B75 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150B76 call 0x001BF130
	X86_PUSH32(0x150B7Bu); sub_001BF130(ctx, base);
	// 00150B7B ret
	ctx.esp += 4; return;
loc_00150B7C:
	// 00150B7C cmp esi, 0x8C
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x8Cu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150B82 jnz 0x00150B8B
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150B8B; }
	// 00150B84 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150B85 call 0x001BF180
	X86_PUSH32(0x150B8Au); sub_001BF180(ctx, base);
	// 00150B8A ret
	ctx.esp += 4; return;
loc_00150B8B:
	// 00150B8B cmp esi, 0x8D
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x8Du); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150B91 jnz 0x00150B9A
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150B9A; }
	// 00150B93 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150B94 call 0x001BF1A0
	X86_PUSH32(0x150B99u); sub_001BF1A0(ctx, base);
	// 00150B99 ret
	ctx.esp += 4; return;
loc_00150B9A:
	// 00150B9A cmp esi, 0x8E
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x8Eu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150BA0 jnz 0x00150BA9
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150BA9; }
	// 00150BA2 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150BA3 call 0x001BEA70
	X86_PUSH32(0x150BA8u); sub_001BEA70(ctx, base);
	// 00150BA8 ret
	ctx.esp += 4; return;
loc_00150BA9:
	// 00150BA9 cmp esi, 0x8F
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x8Fu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150BAF jnz 0x00150BB8
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150BB8; }
	// 00150BB1 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150BB2 call 0x001BEAC0
	X86_PUSH32(0x150BB7u); sub_001BEAC0(ctx, base);
	// 00150BB7 ret
	ctx.esp += 4; return;
loc_00150BB8:
	// 00150BB8 cmp esi, 0x90
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x90u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150BBE jnz 0x00150BC7
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150BC7; }
	// 00150BC0 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150BC1 call 0x001BEB60
	X86_PUSH32(0x150BC6u); sub_001BEB60(ctx, base);
	// 00150BC6 ret
	ctx.esp += 4; return;
loc_00150BC7:
	// 00150BC7 cmp esi, 0x91
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x91u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150BCD jnz 0x00150BD6
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150BD6; }
	// 00150BCF push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150BD0 call 0x001BEBF0
	X86_PUSH32(0x150BD5u); sub_001BEBF0(ctx, base);
	// 00150BD5 ret
	ctx.esp += 4; return;
loc_00150BD6:
	// 00150BD6 cmp esi, 0x93
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x93u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150BDC jnz 0x00150BE5
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150BE5; }
	// 00150BDE push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150BDF call 0x001BE9A0
	X86_PUSH32(0x150BE4u); sub_001BE9A0(ctx, base);
	// 00150BE4 ret
	ctx.esp += 4; return;
loc_00150BE5:
	// 00150BE5 cmp esi, 0x92
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x92u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150BEB jnz 0x00150BF4
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150BF4; }
	// 00150BED push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150BEE call 0x001BEA20
	X86_PUSH32(0x150BF3u); sub_001BEA20(ctx, base);
	// 00150BF3 ret
	ctx.esp += 4; return;
loc_00150BF4:
	// 00150BF4 cmp esi, 0x94
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x94u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150BFA jnz 0x00150C03
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150C03; }
	// 00150BFC push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150BFD call 0x001BEC70
	X86_PUSH32(0x150C02u); sub_001BEC70(ctx, base);
	// 00150C02 ret
	ctx.esp += 4; return;
loc_00150C03:
	// 00150C03 cmp esi, 0x95
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x95u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150C09 jnz 0x00150C12
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150C12; }
	// 00150C0B push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150C0C call 0x001BEF40
	X86_PUSH32(0x150C11u); sub_001BEF40(ctx, base);
	// 00150C11 ret
	ctx.esp += 4; return;
loc_00150C12:
	// 00150C12 cmp esi, 0x96
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x96u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150C18 jnz 0x00150C21
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150C21; }
	// 00150C1A push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150C1B call 0x001BF0D0
	X86_PUSH32(0x150C20u); sub_001BF0D0(ctx, base);
	// 00150C20 ret
	ctx.esp += 4; return;
loc_00150C21:
	// 00150C21 cmp esi, 0x97
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x97u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150C27 jnz 0x00150C30
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150C30; }
	// 00150C29 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150C2A call 0x001BE8C0
	X86_PUSH32(0x150C2Fu); sub_001BE8C0(ctx, base);
	// 00150C2F ret
	ctx.esp += 4; return;
loc_00150C30:
	// 00150C30 cmp esi, 0x98
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x98u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150C36 jnz 0x00150C3F
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150C3F; }
	// 00150C38 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150C39 call 0x001BF050
	X86_PUSH32(0x150C3Eu); sub_001BF050(ctx, base);
	// 00150C3E ret
	ctx.esp += 4; return;
loc_00150C3F:
	// 00150C3F cmp esi, 0x99
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x99u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150C45 jnz 0x00150C4E
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150C4E; }
	// 00150C47 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150C48 call 0x001BF090
	X86_PUSH32(0x150C4Du); sub_001BF090(ctx, base);
	// 00150C4D ret
	ctx.esp += 4; return;
loc_00150C4E:
	// 00150C4E cmp esi, 0x9A
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x9Au); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150C54 jnz 0x00150C5D
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150C5D; }
	// 00150C56 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150C57 call 0x001BEFF0
	X86_PUSH32(0x150C5Cu); sub_001BEFF0(ctx, base);
	// 00150C5C ret
	ctx.esp += 4; return;
loc_00150C5D:
	// 00150C5D cmp esi, 0x9B
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x9Bu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150C63 jnz 0x00150C6C
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150C6C; }
	// 00150C65 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150C66 call 0x001BF020
	X86_PUSH32(0x150C6Bu); sub_001BF020(ctx, base);
	// 00150C6B ret
	ctx.esp += 4; return;
loc_00150C6C:
	// 00150C6C cmp esi, 0x9C
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x9Cu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150C72 jnz 0x00150C7B
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150C7B; }
	// 00150C74 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150C75 call 0x001BE900
	X86_PUSH32(0x150C7Au); sub_001BE900(ctx, base);
	// 00150C7A ret
	ctx.esp += 4; return;
loc_00150C7B:
	// 00150C7B cmp esi, 0x9D
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x9Du); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150C81 jnz 0x00150C8A
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150C8A; }
	// 00150C83 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150C84 call 0x001BECD0
	X86_PUSH32(0x150C89u); sub_001BECD0(ctx, base);
	// 00150C89 ret
	ctx.esp += 4; return;
loc_00150C8A:
	// 00150C8A cmp esi, 0x9E
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x9Eu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150C90 jnz 0x00150C99
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150C99; }
	// 00150C92 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150C93 call 0x001BF0B0
	X86_PUSH32(0x150C98u); sub_001BF0B0(ctx, base);
	// 00150C98 ret
	ctx.esp += 4; return;
loc_00150C99:
	// 00150C99 cmp esi, 0x9F
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x9Fu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150C9F jnz 0x00150CA8
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150CA8; }
	// 00150CA1 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150CA2 call 0x001BED40
	X86_PUSH32(0x150CA7u); sub_001BED40(ctx, base);
	// 00150CA7 ret
	ctx.esp += 4; return;
loc_00150CA8:
	// 00150CA8 cmp esi, 0xA0
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0xA0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150CAE jnz 0x00150CB7
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150CB7; }
	// 00150CB0 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150CB1 call 0x001BEDC0
	X86_PUSH32(0x150CB6u); sub_001BEDC0(ctx, base);
	// 00150CB6 ret
	ctx.esp += 4; return;
loc_00150CB7:
	// 00150CB7 cmp esi, 0xA1
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0xA1u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150CBD jnz 0x00150CC6
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150CC6; }
	// 00150CBF push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150CC0 call 0x001BEE00
	X86_PUSH32(0x150CC5u); sub_001BEE00(ctx, base);
	// 00150CC5 ret
	ctx.esp += 4; return;
loc_00150CC6:
	// 00150CC6 cmp esi, 0xA2
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0xA2u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150CCC jnz 0x00150CD5
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150CD5; }
	// 00150CCE push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150CCF call 0x001BEE70
	X86_PUSH32(0x150CD4u); sub_001BEE70(ctx, base);
	// 00150CD4 ret
	ctx.esp += 4; return;
loc_00150CD5:
	// 00150CD5 cmp esi, 0xA3
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0xA3u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150CDB jnz 0x00150CE4
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150CE4; }
	// 00150CDD push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150CDE call 0x001BEEE0
	X86_PUSH32(0x150CE3u); sub_001BEEE0(ctx, base);
	// 00150CE3 ret
	ctx.esp += 4; return;
loc_00150CE4:
	// 00150CE4 cmp esi, 0xA4
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0xA4u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150CEA jnz 0x00150CF3
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150CF3; }
	// 00150CEC push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150CED call 0x001BEF00
	X86_PUSH32(0x150CF2u); sub_001BEF00(ctx, base);
	// 00150CF2 ret
	ctx.esp += 4; return;
loc_00150CF3:
	// 00150CF3 cmp esi, 0xA5
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0xA5u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150CF9 jnz 0x00150D01
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150D01; }
	// 00150CFB push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150CFC call 0x001BEF20
	X86_PUSH32(0x150D01u); sub_001BEF20(ctx, base);
loc_00150D01:
	// 00150D01 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00150AF0, __imp__sub_00150AF0)

X86_FUNC(__imp__sub_00150D10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150D10 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 00150D11 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00150D12 mov ebx, ecx
	{ ctx.ebx = (uint32_t)(ctx.ecx); }
	// 00150D14 fld [ebx+0x22C]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x22Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150D1A fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 00150D20 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 00150D22 test ah, 0x41
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x41u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00150D25 jnz 0x00150E3C
	if (((uint8_t)(ca & cb)) != 0) { goto loc_00150E3C; }
	// 00150D2B mov eax, [ebx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150D2E push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00150D2F mov esi, [ebx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00150D32 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150D33 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00150D34 lea edi, [ebx+0x0C]
	ctx.edi = (uint32_t)((uint32_t)(ctx.ebx + 0xCu));
	// 00150D37 call 0x0007AA20
	X86_PUSH32(0x150D3Cu); sub_0007AA20(ctx, base);
	// 00150D3C xor edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a ^ b); ctx.edi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150D3E push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150D3F call 0x00011D40
	X86_PUSH32(0x150D44u); sub_00011D40(ctx, base);
	// 00150D44 mov eax, [0x00287D7C]
	{ uint32_t ea = (uint32_t)(0x287D7Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150D49 mov esi, 0x207
	{ ctx.esi = (uint32_t)(0x207u); }
	// 00150D4E add esp, 0x08
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x8u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150D51 cmp eax, esi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150D53 jz 0x00150D6D
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00150D6D; }
	// 00150D55 mov edx, esi
	{ ctx.edx = (uint32_t)(ctx.esi); }
	// 00150D57 mov ecx, 0x40354
	{ ctx.ecx = (uint32_t)(0x40354u); }
	// 00150D5C mov [0x00287D7C], esi
	{ uint32_t ea = (uint32_t)(0x287D7Cu); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00150D62 call 0x001BF280
	X86_PUSH32(0x150D67u); sub_001BF280(ctx, base);
	// 00150D67 mov [0x001D0A0C], esi
	{ uint32_t ea = (uint32_t)(0x1D0A0Cu); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
loc_00150D6D:
	// 00150D6D cmp [0x00287CA4], edi
	{ uint32_t ea = (uint32_t)(0x287CA4u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150D73 jz 0x00150D8D
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00150D8D; }
	// 00150D75 xor edx, edx
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a ^ b); ctx.edx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150D77 mov ecx, 0x4035C
	{ ctx.ecx = (uint32_t)(0x4035Cu); }
	// 00150D7C mov [0x00287CA4], edi
	{ uint32_t ea = (uint32_t)(0x287CA4u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150D82 call 0x001BF280
	X86_PUSH32(0x150D87u); sub_001BF280(ctx, base);
	// 00150D87 mov [0x001D0A28], edi
	{ uint32_t ea = (uint32_t)(0x1D0A28u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
loc_00150D8D:
	// 00150D8D mov eax, 0x2981B8
	{ ctx.eax = (uint32_t)(0x2981B8u); }
	// 00150D92 xor ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a ^ b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150D94 call 0x00075CF0
	X86_PUSH32(0x150D99u); sub_00075CF0(ctx, base);
	// 00150D99 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00150D9F fsub [ebx+0x22C]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x22Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 00150DA5 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150DA6 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150DA7 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150DA8 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 00150DA9 lea esi, [esp+0x1C]
	ctx.esi = (uint32_t)((uint32_t)(ctx.esp + 0x1Cu));
	// 00150DAD fstp [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00150DB0 call 0x000118E0
	X86_PUSH32(0x150DB5u); sub_000118E0(ctx, base);
	// 00150DB5 mov ecx, [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150DB9 push 0x0A
	{ uint32_t v = (uint32_t)(0xAu); X86_PUSH32(v); }
	// 00150DBB push 0xBF800000
	{ uint32_t v = (uint32_t)(0xBF800000u); X86_PUSH32(v); }
	// 00150DC0 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 00150DC1 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00150DC6 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00150DCB push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150DCC push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150DCD push 0x40000000
	{ uint32_t v = (uint32_t)(0x40000000u); X86_PUSH32(v); }
	// 00150DD2 push 0x40000000
	{ uint32_t v = (uint32_t)(0x40000000u); X86_PUSH32(v); }
	// 00150DD7 push 0xBF800000
	{ uint32_t v = (uint32_t)(0xBF800000u); X86_PUSH32(v); }
	// 00150DDC push 0xBF800000
	{ uint32_t v = (uint32_t)(0xBF800000u); X86_PUSH32(v); }
	// 00150DE1 call 0x00079050
	X86_PUSH32(0x150DE6u); sub_00079050(ctx, base);
	// 00150DE6 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150DE7 call 0x00011A70
	X86_PUSH32(0x150DECu); sub_00011A70(ctx, base);
	// 00150DEC mov eax, [0x00287D7C]
	{ uint32_t ea = (uint32_t)(0x287D7Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150DF1 mov esi, 0x203
	{ ctx.esi = (uint32_t)(0x203u); }
	// 00150DF6 add esp, 0x30
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x30u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150DF9 cmp eax, esi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150DFB jz 0x00150E15
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00150E15; }
	// 00150DFD mov edx, esi
	{ ctx.edx = (uint32_t)(ctx.esi); }
	// 00150DFF mov ecx, 0x40354
	{ ctx.ecx = (uint32_t)(0x40354u); }
	// 00150E04 mov [0x00287D7C], esi
	{ uint32_t ea = (uint32_t)(0x287D7Cu); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00150E0A call 0x001BF280
	X86_PUSH32(0x150E0Fu); sub_001BF280(ctx, base);
	// 00150E0F mov [0x001D0A0C], esi
	{ uint32_t ea = (uint32_t)(0x1D0A0Cu); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
loc_00150E15:
	// 00150E15 cmp [0x00287CA4], edi
	{ uint32_t ea = (uint32_t)(0x287CA4u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150E1B jnz 0x00150E3A
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00150E3A; }
	// 00150E1D mov esi, 0x01
	{ ctx.esi = (uint32_t)(0x1u); }
	// 00150E22 mov edx, esi
	{ ctx.edx = (uint32_t)(ctx.esi); }
	// 00150E24 mov ecx, 0x4035C
	{ ctx.ecx = (uint32_t)(0x4035Cu); }
	// 00150E29 mov [0x00287CA4], esi
	{ uint32_t ea = (uint32_t)(0x287CA4u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00150E2F call 0x001BF280
	X86_PUSH32(0x150E34u); sub_001BF280(ctx, base);
	// 00150E34 mov [0x001D0A28], esi
	{ uint32_t ea = (uint32_t)(0x1D0A28u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
loc_00150E3A:
	// 00150E3A pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150E3B pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
loc_00150E3C:
	// 00150E3C pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00150E3D pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00150E3E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00150D10, __imp__sub_00150D10)

X86_FUNC(__imp__sub_00150E40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150E40 push 0x484
	{ uint32_t v = (uint32_t)(0x484u); X86_PUSH32(v); }
	// 00150E45 call 0x00028355
	X86_PUSH32(0x150E4Au); sub_00028355(ctx, base);
	// 00150E4A add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150E4D test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150E4F jz 0x00150E5A
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00150E5A; }
	// 00150E51 mov ecx, eax
	{ ctx.ecx = (uint32_t)(ctx.eax); }
	// 00150E53 call 0x0006BE80
	X86_PUSH32(0x150E58u); sub_0006BE80(ctx, base);
	// 00150E58 jmp 0x00150E5C
	goto loc_00150E5C;
loc_00150E5A:
	// 00150E5A xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00150E5C:
	// 00150E5C mov ecx, [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150E60 mov edx, [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150E64 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00150E65 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150E66 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00150E68 push 0x800
	{ uint32_t v = (uint32_t)(0x800u); X86_PUSH32(v); }
	// 00150E6D push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 00150E6E push edx
	{ uint32_t v = (uint32_t)(ctx.edx); X86_PUSH32(v); }
	// 00150E6F push 0xFFFFFFFF
	{ uint32_t v = (uint32_t)(0xFFFFFFFFu); X86_PUSH32(v); }
	// 00150E71 mov edi, eax
	{ ctx.edi = (uint32_t)(ctx.eax); }
	// 00150E73 mov [esi+0x08], eax
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00150E76 call 0x0006BAD0
	X86_PUSH32(0x150E7Bu); sub_0006BAD0(ctx, base);
	// 00150E7B mov eax, [esi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150E7E mov edx, [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150E82 mov ebx, [0x00296F3C]
	{ uint32_t ea = (uint32_t)(0x296F3Cu); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00150E88 push 0xFFFFFFFF
	{ uint32_t v = (uint32_t)(0xFFFFFFFFu); X86_PUSH32(v); }
	// 00150E8A push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00150E8C push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00150E8D call 0x000832B0
	X86_PUSH32(0x150E92u); sub_000832B0(ctx, base);
	// 00150E92 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150E93 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00150E94 ret 0x0C
	ctx.esp += 16; return;
}
X86_WEAK_FUNC(sub_00150E40, __imp__sub_00150E40)

X86_FUNC(__imp__sub_00150EA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150EA0 mov ecx, [edi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150EA3 test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150EA5 jz 0x00150F00
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00150F00; }
	// 00150EA7 mov eax, [0x00296F3C]
	{ uint32_t ea = (uint32_t)(0x296F3Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150EAC push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00150EAD call 0x00083240
	X86_PUSH32(0x150EB2u); sub_00083240(ctx, base);
	// 00150EB2 mov esi, [edi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00150EB5 test esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150EB7 jz 0x00150EF8
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00150EF8; }
	// 00150EB9 cmp dword ptr [esi], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esi); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150EBC jz 0x00150EC4
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00150EC4; }
	// 00150EBE push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00150EBF call 0x0006B740
	X86_PUSH32(0x150EC4u); sub_0006B740(ctx, base);
loc_00150EC4:
	// 00150EC4 mov eax, [esi+0x18]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x18u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150EC7 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150EC9 jz 0x00150EDB
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00150EDB; }
	// 00150ECB push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00150ECC call 0x00028347
	X86_PUSH32(0x150ED1u); sub_00028347(ctx, base);
	// 00150ED1 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150ED4 mov dword ptr [esi+0x18], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x18u); X86_MEM32(ea) = (uint32_t)(0x0u); }
loc_00150EDB:
	// 00150EDB mov ecx, [esi+0x30]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x30u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00150EDE cmp ecx, 0x7FFFFFFF
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(0x7FFFFFFFu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150EE4 lea eax, [esi+0x30]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esi + 0x30u));
	// 00150EE7 jz 0x00150EEF
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00150EEF; }
	// 00150EE9 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00150EEA call 0x0006B160
	X86_PUSH32(0x150EEFu); sub_0006B160(ctx, base);
loc_00150EEF:
	// 00150EEF push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00150EF0 call 0x00028347
	X86_PUSH32(0x150EF5u); sub_00028347(ctx, base);
	// 00150EF5 add esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00150EF8:
	// 00150EF8 mov dword ptr [edi+0x08], 0x00
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00150EFF pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
loc_00150F00:
	// 00150F00 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00150EA0, __imp__sub_00150EA0)

X86_FUNC(__imp__sub_00150F10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150F10 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150F11 mov edi, ecx
	{ ctx.edi = (uint32_t)(ctx.ecx); }
	// 00150F13 mov dword ptr [edi], 0x1FC054
	{ uint32_t ea = (uint32_t)(ctx.edi); X86_MEM32(ea) = (uint32_t)(0x1FC054u); }
	// 00150F19 call 0x00150EA0
	X86_PUSH32(0x150F1Eu); sub_00150EA0(ctx, base);
	// 00150F1E mov dword ptr [edi], 0x1FC064
	{ uint32_t ea = (uint32_t)(ctx.edi); X86_MEM32(ea) = (uint32_t)(0x1FC064u); }
	// 00150F24 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150F25 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00150F10, __imp__sub_00150F10)

X86_FUNC(__imp__sub_00150F30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150F30 mov dx, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.edx = (ctx.edx & 0xFFFF0000u) | (uint16_t)(X86_MEM16(ea)); }
	// 00150F33 mov [ecx+0x104], dx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x104u); X86_MEM16(ea) = (uint16_t)(((uint16_t)ctx.edx)); }
	// 00150F3A mov dx, [eax+0x02]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x2u); ctx.edx = (ctx.edx & 0xFFFF0000u) | (uint16_t)(X86_MEM16(ea)); }
	// 00150F3E mov [ecx+0x106], dx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x106u); X86_MEM16(ea) = (uint16_t)(((uint16_t)ctx.edx)); }
	// 00150F45 mov edx, [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150F48 mov [ecx+0x10C], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x10Cu); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150F4E mov edx, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150F51 mov [ecx+0x108], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x108u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150F57 mov edx, [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150F5A mov [ecx+0x110], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x110u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150F60 mov edx, [eax+0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150F63 mov [ecx+0x114], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x114u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150F69 mov edx, [eax+0x14]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150F6C push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00150F6D mov [ecx+0x118], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x118u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150F73 lea edx, [eax+0x18]
	ctx.edx = (uint32_t)((uint32_t)(ctx.eax + 0x18u));
	// 00150F76 lea esi, [ecx+0x12C]
	ctx.esi = (uint32_t)((uint32_t)(ctx.ecx + 0x12Cu));
	// 00150F7C cmp esi, edx
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00150F7E jz 0x00150FB6
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00150FB6; }
	// 00150F80 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150F81 mov edi, [edx]
	{ uint32_t ea = (uint32_t)(ctx.edx); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00150F83 mov [esi], edi
	{ uint32_t ea = (uint32_t)(ctx.esi); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150F85 mov edi, [edx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x4u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00150F88 mov [esi+0x04], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150F8B mov edi, [edx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x8u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00150F8E mov [esi+0x08], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150F91 mov edi, [edx+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0xCu); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00150F94 mov [esi+0x0C], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xCu); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150F97 mov edi, [edx+0x10]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x10u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00150F9A mov [esi+0x10], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x10u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150F9D mov edi, [edx+0x14]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x14u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00150FA0 mov [esi+0x14], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x14u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150FA3 mov edi, [edx+0x18]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x18u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00150FA6 mov [esi+0x18], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x18u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150FA9 mov edi, [edx+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x1Cu); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00150FAC mov [esi+0x1C], edi
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x1Cu); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00150FAF mov edx, [edx+0x20]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x20u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150FB2 mov [esi+0x20], edx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x20u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150FB5 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
loc_00150FB6:
	// 00150FB6 mov edx, [eax+0x40]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x40u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150FB9 mov [ecx+0x11C], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x11Cu); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150FBF mov edx, [eax+0x44]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x44u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150FC2 mov [ecx+0x120], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x120u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150FC8 mov edx, [eax+0x48]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x48u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00150FCB mov [ecx+0x124], edx
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x124u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00150FD1 mov eax, [eax+0x3C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x3Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00150FD4 mov [ecx+0x128], eax
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x128u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00150FDA pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00150FDB ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_00150F30, __imp__sub_00150F30)

X86_FUNC(__imp__sub_00150FE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00150FE0 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00150FE1 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00150FE2 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00150FE3 mov esi, [0x0029711C]
	{ uint32_t ea = (uint32_t)(0x29711Cu); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00150FE9 mov ebp, ecx
	{ ctx.ebp = (uint32_t)(ctx.ecx); }
	// 00150FEB push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00150FEC lea edi, [ebp+0x34]
	ctx.edi = (uint32_t)((uint32_t)(ctx.ebp + 0x34u));
	// 00150FEF call 0x00059230
	X86_PUSH32(0x150FF4u); sub_00059230(ctx, base);
	// 00150FF4 lea ebx, [ebp+0x28]
	ctx.ebx = (uint32_t)((uint32_t)(ctx.ebp + 0x28u));
	// 00150FF7 call 0x00143E50
	X86_PUSH32(0x150FFCu); sub_00143E50(ctx, base);
	// 00150FFC pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00150FFD pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00150FFE mov ecx, ebp
	{ ctx.ecx = (uint32_t)(ctx.ebp); }
	// 00151000 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 00151001 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00151002 jmp 0x0009D210
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_0009D210(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00150FE0, __imp__sub_00150FE0)

X86_FUNC(__imp__sub_00151010) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151010 xor ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a ^ b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151012 mov [eax], cx
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM16(ea) = (uint16_t)(((uint16_t)ctx.ecx)); }
	// 00151015 or edx, 0xFFFFFFFF
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a | b); ctx.edx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151018 mov [eax+0x02], dx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x2u); X86_MEM16(ea) = (uint16_t)(((uint16_t)ctx.edx)); }
	// 0015101C mov [eax+0x08], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015101F mov [eax+0x04], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00151022 mov [eax+0x14], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151025 mov [eax+0x10], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151028 mov [eax+0x0C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015102B mov edx, 0x3F800000
	{ ctx.edx = (uint32_t)(0x3F800000u); }
	// 00151030 mov [eax+0x18], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x18u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00151033 mov [eax+0x1C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x1Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151036 mov [eax+0x20], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x20u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151039 mov [eax+0x24], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x24u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015103C mov [eax+0x28], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x28u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015103F mov [eax+0x2C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x2Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151042 mov [eax+0x30], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x30u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151045 mov [eax+0x34], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x34u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151048 mov [eax+0x38], edx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x38u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015104B mov [eax+0x48], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x48u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015104E mov [eax+0x44], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x44u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151051 mov [eax+0x40], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x40u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151054 mov [eax+0x3C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x3Cu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151057 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151010, __imp__sub_00151010)

X86_FUNC(__imp__sub_00151060) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151060 sub esp, 0x4C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4Cu); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151063 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00151064 mov esi, eax
	{ ctx.esi = (uint32_t)(ctx.eax); }
	// 00151066 mov edx, [esi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00151069 and edx, 0xFFFFFFE7
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(0xFFFFFFE7u); uint32_t r = (uint32_t)(a & b); ctx.edx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015106C push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0015106D lea eax, [esi+0x28]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esi + 0x28u));
	// 00151070 mov [esi+0x08], edx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00151073 call 0x00143EB0
	X86_PUSH32(0x151078u); sub_00143EB0(ctx, base);
	// 00151078 mov eax, [esp+0x58]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x58u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015107C mov ecx, [esp+0x5C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x5Cu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151080 mov [esp+0x10], eax
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151084 mov [esp+0x0C], ecx
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151088 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 0015108A lea eax, [esp+0x0C]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esp + 0xCu));
	// 0015108E mov ecx, esi
	{ ctx.ecx = (uint32_t)(ctx.esi); }
	// 00151090 mov word ptr [esp+0x0C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); X86_MEM16(ea) = (uint16_t)(0x0u); }
	// 00151097 mov word ptr [esp+0x0E], 0xFFFF
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xEu); X86_MEM16(ea) = (uint16_t)(0xFFFFFFFFu); }
	// 0015109E mov dword ptr [esp+0x20], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001510A6 mov dword ptr [esp+0x1C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001510AE mov dword ptr [esp+0x18], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x18u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001510B6 mov dword ptr [esp+0x24], 0x3F800000
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x24u); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 001510BE mov dword ptr [esp+0x28], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x28u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001510C6 mov dword ptr [esp+0x2C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x2Cu); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001510CE mov dword ptr [esp+0x30], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x30u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001510D6 mov dword ptr [esp+0x34], 0x3F800000
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x34u); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 001510DE mov dword ptr [esp+0x38], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x38u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001510E6 mov dword ptr [esp+0x3C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x3Cu); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001510EE mov dword ptr [esp+0x40], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x40u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001510F6 mov dword ptr [esp+0x44], 0x3F800000
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x44u); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 001510FE mov dword ptr [esp+0x54], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x54u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00151106 mov dword ptr [esp+0x50], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x50u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 0015110E mov dword ptr [esp+0x4C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4Cu); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00151116 mov dword ptr [esp+0x48], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x48u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 0015111E call 0x00150F30
	X86_PUSH32(0x151123u); sub_00150F30(ctx, base);
	// 00151123 lea edi, [esi+0x34]
	ctx.edi = (uint32_t)((uint32_t)(ctx.esi + 0x34u));
	// 00151126 mov esi, [0x0029711C]
	{ uint32_t ea = (uint32_t)(0x29711Cu); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 0015112C lea edx, [esp+0x58]
	ctx.edx = (uint32_t)((uint32_t)(ctx.esp + 0x58u));
	// 00151130 push edx
	{ uint32_t v = (uint32_t)(ctx.edx); X86_PUSH32(v); }
	// 00151131 add esi, 0x0C
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a + b); ctx.esi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151134 mov [esp+0x5C], edi
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x5Cu); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00151138 call 0x000202F0
	X86_PUSH32(0x15113Du); sub_000202F0(ctx, base);
	// 0015113D mov dword ptr [edi+0x44], 0x01
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x44u); X86_MEM32(ea) = (uint32_t)(0x1u); }
	// 00151144 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00151145 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00151146 add esp, 0x4C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4Cu); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151149 ret 0x08
	ctx.esp += 12; return;
}
X86_WEAK_FUNC(sub_00151060, __imp__sub_00151060)

X86_FUNC(__imp__sub_00151150) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151150 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00151151 mov esi, 0x1C
	{ ctx.esi = (uint32_t)(0x1Cu); }
	// 00151156 call 0x0009D1B0
	X86_PUSH32(0x15115Bu); sub_0009D1B0(ctx, base);
	// 0015115B mov esi, eax
	{ ctx.esi = (uint32_t)(ctx.eax); }
	// 0015115D test esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015115F jz 0x00151172
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00151172; }
	// 00151161 mov eax, [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151165 mov ecx, [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151169 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015116A push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 0015116B mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 0015116D call 0x00151060
	X86_PUSH32(0x151172u); sub_00151060(ctx, base);
loc_00151172:
	// 00151172 mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 00151174 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00151175 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151150, __imp__sub_00151150)

X86_FUNC(__imp__sub_00151180) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151180 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00151181 mov esi, ecx
	{ ctx.esi = (uint32_t)(ctx.ecx); }
	// 00151183 mov dword ptr [esi], 0x1FFF84
	{ uint32_t ea = (uint32_t)(ctx.esi); X86_MEM32(ea) = (uint32_t)(0x1FFF84u); }
	// 00151189 mov dword ptr [esi+0x28], 0x1FFF6C
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x28u); X86_MEM32(ea) = (uint32_t)(0x1FFF6Cu); }
	// 00151190 lea ecx, [esi+0x34]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.esi + 0x34u));
	// 00151193 mov dword ptr [esi+0x28], 0x200850
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x28u); X86_MEM32(ea) = (uint32_t)(0x200850u); }
	// 0015119A call 0x0004D050
	X86_PUSH32(0x15119Fu); sub_0004D050(ctx, base);
	// 0015119F mov dword ptr [esi+0x28], 0x200890
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x28u); X86_MEM32(ea) = (uint32_t)(0x200890u); }
	// 001511A6 mov dword ptr [esi], 0x2008A0
	{ uint32_t ea = (uint32_t)(ctx.esi); X86_MEM32(ea) = (uint32_t)(0x2008A0u); }
	// 001511AC pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001511AD ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151180, __imp__sub_00151180)

X86_FUNC(__imp__sub_001511B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001511B0 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001511B2 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001511B3 mov esi, ecx
	{ ctx.esi = (uint32_t)(ctx.ecx); }
	// 001511B5 or ecx, 0xFFFFFFFF
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a | b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001511B8 mov [esi+0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001511BB mov [esi+0x0C], ecx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001511BE mov dword ptr [esi], 0x2008A0
	{ uint32_t ea = (uint32_t)(ctx.esi); X86_MEM32(ea) = (uint32_t)(0x2008A0u); }
	// 001511C4 mov [esi+0x08], eax
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001511C7 mov [esi+0x10], eax
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x10u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001511CA mov [esi+0x14], eax
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x14u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001511CD mov [esi+0x18], eax
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x18u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001511D0 mov [esi+0x1C], eax
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x1Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001511D3 mov [esi+0x20], eax
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x20u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001511D6 mov [esi+0x24], eax
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x24u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001511D9 lea ecx, [esi+0x34]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.esi + 0x34u));
	// 001511DC mov [esi+0x2C], eax
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x2Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001511DF mov [esi+0x30], eax
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x30u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001511E2 mov dword ptr [esi+0x28], 0x200850
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x28u); X86_MEM32(ea) = (uint32_t)(0x200850u); }
	// 001511E9 call 0x0004C840
	X86_PUSH32(0x1511EEu); sub_0004C840(ctx, base);
	// 001511EE mov dword ptr [esi], 0x1FFF84
	{ uint32_t ea = (uint32_t)(ctx.esi); X86_MEM32(ea) = (uint32_t)(0x1FFF84u); }
	// 001511F4 mov dword ptr [esi+0x28], 0x1FFF6C
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x28u); X86_MEM32(ea) = (uint32_t)(0x1FFF6Cu); }
	// 001511FB mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 001511FD pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001511FE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001511B0, __imp__sub_001511B0)

X86_FUNC(__imp__sub_00151200) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151200 sub esp, 0x18
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x18u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151203 fld [edx]
	{ uint32_t ea = (uint32_t)(ctx.edx); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151205 fsub [esi]
	{ uint32_t ea = (uint32_t)(ctx.esi); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 00151207 fld [esi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015120A fsubr [edx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (s - d)); }
	// 0015120D fld [esi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151210 fsubr [edx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (s - d)); }
	// 00151213 fld [edx]
	{ uint32_t ea = (uint32_t)(ctx.edx); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151215 fsub [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 00151217 fstp [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015121B fld [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015121E fsubr [edx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (s - d)); }
	// 00151221 fstp [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00151225 fld [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151228 fsubr [edx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (s - d)); }
	// 0015122B fld st0
	{ double v = X87_ST(0); x87_push(ctx, v); }
	// 0015122D fmul st0, st3
	{ double s = X87_ST(3); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015122F fld [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151233 fmul st0, st3
	{ double s = X87_ST(3); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00151235 fsubp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d - s)); x87_pop(ctx); }
	// 00151237 fstp [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015123B mov eax, [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015123F fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 00151241 mov [ecx], eax
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151243 fmul [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00151247 fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 00151249 fmul st0, st3
	{ double s = X87_ST(3); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015124B fsubp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d - s)); x87_pop(ctx); }
	// 0015124D fstp [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00151251 fld [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151255 mov eax, [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151259 fmulp st2, st0
	{ double s = X87_ST(0); double d = X87_ST(2); X87_ST(2) = x87_prec(ctx, (d * s)); x87_pop(ctx); }
	// 0015125B mov [ecx+0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015125E fld [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151262 fmul st0, st1
	{ double s = X87_ST(1); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00151264 fsubp st2, st0
	{ double s = X87_ST(0); double d = X87_ST(2); X87_ST(2) = x87_prec(ctx, (d - s)); x87_pop(ctx); }
	// 00151266 fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 00151268 fst [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); X86_MEMF32(ea) = (float)X87_ST(0); }
	// 0015126C fstp st1
	{ X87_ST(1) = X87_ST(0); x87_pop(ctx); }
	// 0015126E fst [ecx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); X86_MEMF32(ea) = (float)X87_ST(0); }
	// 00151271 fld [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151275 fld [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151279 fld st0
	{ double v = X87_ST(0); x87_push(ctx, v); }
	// 0015127B fmul st0, st1
	{ double s = X87_ST(1); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015127D fld st2
	{ double v = X87_ST(2); x87_push(ctx, v); }
	// 0015127F fmul st0, st3
	{ double s = X87_ST(3); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00151281 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 00151283 fld st3
	{ double v = X87_ST(3); x87_push(ctx, v); }
	// 00151285 fmul st0, st4
	{ double s = X87_ST(4); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00151287 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 00151289 fsqrt
	{ X87_ST(0) = x87_prec(ctx, std::sqrt(X87_ST(0))); }
	// 0015128B fstp st3
	{ X87_ST(3) = X87_ST(0); x87_pop(ctx); }
	// 0015128D fstp st0
	{ X87_ST(0) = X87_ST(0); x87_pop(ctx); }
	// 0015128F fstp st0
	{ X87_ST(0) = X87_ST(0); x87_pop(ctx); }
	// 00151291 fcom [0x001F82EC]
	{ uint32_t ea = (uint32_t)(0x1F82ECu); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); }
	// 00151297 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 00151299 test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0015129C jp 0x001512B3
	if (pf) { goto loc_001512B3; }
	// 0015129E xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001512A0 fstp st0
	{ X87_ST(0) = X87_ST(0); x87_pop(ctx); }
	// 001512A2 mov [ecx+0x08], eax
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001512A5 mov [ecx+0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001512A8 mov [ecx], eax
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001512AA mov [ecx+0x0C], eax
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0xCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001512AD mov eax, ecx
	{ ctx.eax = (uint32_t)(ctx.ecx); }
	// 001512AF add esp, 0x18
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x18u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001512B2 ret
	ctx.esp += 4; return;
loc_001512B3:
	// 001512B3 fdivr [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (s / d)); }
	// 001512B9 mov eax, ecx
	{ ctx.eax = (uint32_t)(ctx.ecx); }
	// 001512BB fld [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001512BF fmul st0, st1
	{ double s = X87_ST(1); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001512C1 fst [ecx]
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEMF32(ea) = (float)X87_ST(0); }
	// 001512C3 fld [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001512C7 fmul st0, st2
	{ double s = X87_ST(2); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001512C9 fst [ecx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); X86_MEMF32(ea) = (float)X87_ST(0); }
	// 001512CC fld [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001512D0 fmul st0, st3
	{ double s = X87_ST(3); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001512D2 fst [ecx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); X86_MEMF32(ea) = (float)X87_ST(0); }
	// 001512D5 fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 001512D7 fmul [edx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001512DA fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 001512DC fmul [edx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001512DF faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 001512E1 fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 001512E3 fmul [edx]
	{ uint32_t ea = (uint32_t)(ctx.edx); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001512E5 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 001512E7 fchs
	{ X87_ST(0) = -X87_ST(0); }
	// 001512E9 fstp [ecx+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001512EC fstp st0
	{ X87_ST(0) = X87_ST(0); x87_pop(ctx); }
	// 001512EE add esp, 0x18
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x18u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001512F1 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151200, __imp__sub_00151200)

X86_FUNC(__imp__sub_00151300) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151300 call 0x00151200
	X86_PUSH32(0x151305u); sub_00151200(ctx, base);
	// 00151305 mov eax, ecx
	{ ctx.eax = (uint32_t)(ctx.ecx); }
	// 00151307 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151300, __imp__sub_00151300)

X86_FUNC(__imp__sub_00151310) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151310 sub esp, 0x0C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151313 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151315 jz 0x0015131C
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015131C; }
	// 00151317 call 0x0001F130
	X86_PUSH32(0x15131Cu); sub_0001F130(ctx, base);
loc_0015131C:
	// 0015131C push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 0015131D push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015131E mov ecx, 0x297AD8
	{ ctx.ecx = (uint32_t)(0x297AD8u); }
	// 00151323 lea eax, [esp+0x08]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esp + 0x8u));
	// 00151327 mov edx, ebx
	{ ctx.edx = (uint32_t)(ctx.ebx); }
	// 00151329 call 0x001425C0
	X86_PUSH32(0x15132Eu); sub_001425C0(ctx, base);
	// 0015132E mov ecx, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151330 mov [ebx], ecx
	{ uint32_t ea = (uint32_t)(ctx.ebx); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151332 mov edx, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00151335 mov [ebx+0x04], edx
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00151338 fld [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015133B fst [ebx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x8u); X86_MEMF32(ea) = (float)X87_ST(0); }
	// 0015133E lea esi, [ebx+0x18]
	ctx.esi = (uint32_t)((uint32_t)(ctx.ebx + 0x18u));
	// 00151341 fmul [edi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00151344 mov ebp, 0x03
	{ ctx.ebp = (uint32_t)(0x3u); }
	// 00151349 fld [edi]
	{ uint32_t ea = (uint32_t)(ctx.edi); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015134B fmul [ebx]
	{ uint32_t ea = (uint32_t)(ctx.ebx); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015134D faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 0015134F fld [ebx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151352 fmul [edi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00151355 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 00151357 fsubr [ebx+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0xCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (s - d)); }
	// 0015135A fstp [ebx+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015135D lea ecx, [ecx]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ecx));
loc_00151360:
	// 00151360 lea edx, [esi-0x08]
	ctx.edx = (uint32_t)((uint32_t)(ctx.esi + 0xFFFFFFF8u));
	// 00151363 mov ecx, 0x297AD8
	{ ctx.ecx = (uint32_t)(0x297AD8u); }
	// 00151368 lea eax, [esp+0x08]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esp + 0x8u));
	// 0015136C call 0x001425C0
	X86_PUSH32(0x151371u); sub_001425C0(ctx, base);
	// 00151371 mov ecx, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151373 mov [edx], ecx
	{ uint32_t ea = (uint32_t)(ctx.edx); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151375 mov ecx, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151378 mov [esi-0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015137B mov eax, [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015137E mov [esi], eax
	{ uint32_t ea = (uint32_t)(ctx.esi); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151380 fld [edi]
	{ uint32_t ea = (uint32_t)(ctx.edi); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151382 fmul [edx]
	{ uint32_t ea = (uint32_t)(ctx.edx); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00151384 add esi, 0x10
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.esi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151387 dec ebp
	{ uint32_t a = (uint32_t)(ctx.ebp);  uint32_t r = (uint32_t)(a - 1); ctx.ebp = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151388 fld [esi-0x14]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015138B fmul [edi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015138E faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 00151390 fld [edi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151393 fmul [esi-0x10]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFF0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00151396 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 00151398 fsubr [esi-0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFF4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (s - d)); }
	// 0015139B fstp [esi-0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xFFFFFFF4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015139E jnz 0x00151360
	if (!zf) { X86_BARRIER(); goto loc_00151360; }
	// 001513A0 mov ecx, [0x001F9990]
	{ uint32_t ea = (uint32_t)(0x1F9990u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001513A6 fld [0x001F9990]
	{ uint32_t ea = (uint32_t)(0x1F9990u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001513AC fchs
	{ X87_ST(0) = -X87_ST(0); }
	// 001513AE mov edx, ecx
	{ ctx.edx = (uint32_t)(ctx.ecx); }
	// 001513B0 mov eax, ecx
	{ ctx.eax = (uint32_t)(ctx.ecx); }
	// 001513B2 fst [ebx+0x4C]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x4Cu); X86_MEMF32(ea) = (float)X87_ST(0); }
	// 001513B5 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001513B6 fst [ebx+0x50]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x50u); X86_MEMF32(ea) = (float)X87_ST(0); }
	// 001513B9 fstp [ebx+0x54]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x54u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001513BC mov [ebx+0x40], ecx
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x40u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001513BF mov [ebx+0x44], edx
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x44u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 001513C2 mov [ebx+0x48], eax
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x48u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001513C5 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 001513C6 add esp, 0x0C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001513C9 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151310, __imp__sub_00151310)

X86_FUNC(__imp__sub_001513D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001513D0 sub esp, 0x20
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x20u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001513D3 fld [ecx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001513D6 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001513D7 fmul [edx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001513DA mov esi, eax
	{ ctx.esi = (uint32_t)(ctx.eax); }
	// 001513DC fld [ecx]
	{ uint32_t ea = (uint32_t)(ctx.ecx); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001513DE fmul [edx]
	{ uint32_t ea = (uint32_t)(ctx.edx); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001513E0 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 001513E2 fld [ecx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001513E5 fmul [edx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001513E8 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 001513EA fadd [edx+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0xCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001513ED fstp [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001513F1 fld [esi]
	{ uint32_t ea = (uint32_t)(ctx.esi); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001513F3 fmul [edx]
	{ uint32_t ea = (uint32_t)(ctx.edx); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001513F5 fld [esi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001513F8 fmul [edx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001513FB faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 001513FD fld [esi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151400 fmul [edx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00151403 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 00151405 fadd [edx+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0xCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00151408 fstp [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015140C fld [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151410 fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 00151416 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 00151418 test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0015141B jp 0x00151425
	if (pf) { goto loc_00151425; }
	// 0015141D fld [0x0021AD70]
	{ uint32_t ea = (uint32_t)(0x21AD70u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151423 jmp 0x0015142B
	goto loc_0015142B;
loc_00151425:
	// 00151425 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
loc_0015142B:
	// 0015142B fld [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015142F fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 00151435 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 00151437 test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0015143A jp 0x00151444
	if (pf) { goto loc_00151444; }
	// 0015143C fld [0x0021AD70]
	{ uint32_t ea = (uint32_t)(0x21AD70u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151442 jmp 0x0015144A
	goto loc_0015144A;
loc_00151444:
	// 00151444 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
loc_0015144A:
	// 0015144A fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 0015144C fcomp st1
	{ x87_compare(ctx, X87_ST(0), X87_ST(1)); x87_pop(ctx); }
	// 0015144E fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 00151450 fstp st0
	{ X87_ST(0) = X87_ST(0); x87_pop(ctx); }
	// 00151452 test ah, 0x44
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x44u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151455 jnp 0x0015152D
	if (!pf) { goto loc_0015152D; }
	// 0015145B fld [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015145F fsub [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 00151463 fcom [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); }
	// 00151469 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0015146B test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0015146E jp 0x00151472
	if (pf) { goto loc_00151472; }
	// 00151470 fchs
	{ X87_ST(0) = -X87_ST(0); }
loc_00151472:
	// 00151472 fcomp [0x001F8404]
	{ uint32_t ea = (uint32_t)(0x1F8404u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 00151478 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0015147A test ah, 0x05
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x5u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0015147D jnp 0x0015152D
	if (!pf) { goto loc_0015152D; }
	// 00151483 fld [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151487 mov eax, [esp+0x28]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x28u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015148B fsub [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 0015148F fdivr [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (s / d)); }
	// 00151493 fld st0
	{ double v = X87_ST(0); x87_push(ctx, v); }
	// 00151495 fstp [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00151497 fld [esi]
	{ uint32_t ea = (uint32_t)(ctx.esi); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151499 fsub [ecx]
	{ uint32_t ea = (uint32_t)(ctx.ecx); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 0015149B fld [esi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015149E fsub [ecx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 001514A1 fstp [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001514A5 fld [esi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001514A8 xor esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a ^ b); ctx.esi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001514AA fsub [ecx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 001514AD fstp [esp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001514B1 fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 001514B3 fstp [esp+0x28]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x28u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001514B7 fmul [esp+0x28]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x28u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001514BB fld [esp+0x28]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x28u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001514BF fmul [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001514C3 fld [esp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001514C7 fmul [esp+0x28]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x28u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001514CB fstp [esp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001514CF fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 001514D1 fadd [ecx]
	{ uint32_t ea = (uint32_t)(ctx.ecx); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001514D3 fstp [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001514D7 fadd [ecx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001514DA fstp [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001514DE fld [esp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001514E2 fadd [ecx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001514E5 lea ecx, [edx+0x14]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.edx + 0x14u));
	// 001514E8 fstp [esp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001514EC lea esp, [esp]
	ctx.esp = (uint32_t)((uint32_t)(ctx.esp));
loc_001514F0:
	// 001514F0 fld [ecx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001514F3 fmul [esp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001514F7 fld [ecx-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0xFFFFFFFCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001514FA fmul [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001514FE faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 00151500 fld [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151504 fmul [ecx]
	{ uint32_t ea = (uint32_t)(ctx.ecx); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00151506 faddp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d + s)); x87_pop(ctx); }
	// 00151508 fadd [ecx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015150B fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 00151511 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 00151513 test ah, 0x41
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x41u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151516 jz 0x0015152D
	if (((uint8_t)(ca & cb)) == 0) { goto loc_0015152D; }
	// 00151518 inc esi
	{ uint32_t a = (uint32_t)(ctx.esi);  uint32_t r = (uint32_t)(a + 1); ctx.esi = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151519 add ecx, 0x10
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015151C cmp esi, 0x03
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0x3u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015151F jl 0x001514F0
	if ((int32_t)ca < (int32_t)cb) { X86_BARRIER(); goto loc_001514F0; }
	// 00151521 mov eax, 0x01
	{ ctx.eax = (uint32_t)(0x1u); }
	// 00151526 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00151527 add esp, 0x20
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x20u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015152A ret 0x04
	ctx.esp += 8; return;
loc_0015152D:
	// 0015152D xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015152F pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00151530 add esp, 0x20
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x20u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151533 ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_001513D0, __imp__sub_001513D0)

X86_FUNC(__imp__sub_00151540) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151540 mov eax, [0x001F9990]
	{ uint32_t ea = (uint32_t)(0x1F9990u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151545 fld [0x001F9990]
	{ uint32_t ea = (uint32_t)(0x1F9990u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015154B sub esp, 0x0C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015154E fchs
	{ X87_ST(0) = -X87_ST(0); }
	// 00151550 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00151551 fst [edi+0x4C]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4Cu); X86_MEMF32(ea) = (float)X87_ST(0); }
	// 00151554 lea ebx, [edi+0x40]
	ctx.ebx = (uint32_t)((uint32_t)(ctx.edi + 0x40u));
	// 00151557 mov ecx, eax
	{ ctx.ecx = (uint32_t)(ctx.eax); }
	// 00151559 fst [ebx+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x10u); X86_MEMF32(ea) = (float)X87_ST(0); }
	// 0015155C mov edx, eax
	{ ctx.edx = (uint32_t)(ctx.eax); }
	// 0015155E fstp [ebx+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00151561 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00151562 mov ebp, [esp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 00151566 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00151567 mov esi, [esp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 0015156B mov [ebx], eax
	{ uint32_t ea = (uint32_t)(ctx.ebx); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015156D mov [ebx+0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151570 mov [ebx+0x08], edx
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00151573 mov edx, [esp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00151577 mov eax, ebp
	{ ctx.eax = (uint32_t)(ctx.ebp); }
	// 00151579 mov ecx, edi
	{ ctx.ecx = (uint32_t)(ctx.edi); }
	// 0015157B call 0x00151200
	X86_PUSH32(0x151580u); sub_00151200(ctx, base);
	// 00151580 fld [edi]
	{ uint32_t ea = (uint32_t)(ctx.edi); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151582 fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 00151588 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0015158A test ah, 0x44
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x44u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0015158D jp 0x001515BA
	if (pf) { goto loc_001515BA; }
	// 0015158F fld [edi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151592 fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 00151598 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0015159A test ah, 0x44
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x44u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0015159D jp 0x001515BA
	if (pf) { goto loc_001515BA; }
	// 0015159F fld [edi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001515A2 fcomp [0x0021AD18]
	{ uint32_t ea = (uint32_t)(0x21AD18u); x87_compare(ctx, X87_ST(0), (double)X86_MEMF32(ea)); x87_pop(ctx); }
	// 001515A8 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 001515AA test ah, 0x44
	{ uint8_t a = (uint8_t)(((uint8_t)(ctx.eax >> 8))), b = (uint8_t)(0x44u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 001515AD jp 0x001515BA
	if (pf) { goto loc_001515BA; }
	// 001515AF pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001515B0 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 001515B1 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001515B3 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 001515B4 add esp, 0x0C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001515B7 ret 0x10
	ctx.esp += 20; return;
loc_001515BA:
	// 001515BA mov esi, [esp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 001515BE fld [esi]
	{ uint32_t ea = (uint32_t)(ctx.esi); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001515C0 mov edx, [esp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 001515C4 fadd [edi]
	{ uint32_t ea = (uint32_t)(ctx.edi); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001515C6 lea ecx, [edi+0x10]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.edi + 0x10u));
	// 001515C9 lea eax, [esp+0x0C]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esp + 0xCu));
	// 001515CD fstp [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001515D1 fld [esi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001515D4 fadd [edi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001515D7 fstp [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001515DB fld [esi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001515DE fadd [edi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001515E1 fstp [esp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001515E5 call 0x00151200
	X86_PUSH32(0x1515EAu); sub_00151200(ctx, base);
	// 001515EA fld [ebp]
	{ uint32_t ea = (uint32_t)(ctx.ebp); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001515ED mov edx, [esp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 001515F1 fadd [edi]
	{ uint32_t ea = (uint32_t)(ctx.edi); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001515F3 lea ecx, [edi+0x20]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.edi + 0x20u));
	// 001515F6 lea eax, [esp+0x0C]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esp + 0xCu));
	// 001515FA mov esi, ebp
	{ ctx.esi = (uint32_t)(ctx.ebp); }
	// 001515FC fstp [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00151600 fld [ebp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151603 fadd [edi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00151606 fstp [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015160A fld [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015160D fadd [edi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00151610 fstp [esp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00151614 call 0x00151200
	X86_PUSH32(0x151619u); sub_00151200(ctx, base);
	// 00151619 mov esi, [esp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 0015161D fld [esi]
	{ uint32_t ea = (uint32_t)(ctx.esi); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015161F lea ecx, [edi+0x30]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.edi + 0x30u));
	// 00151622 fadd [edi]
	{ uint32_t ea = (uint32_t)(ctx.edi); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00151624 lea eax, [esp+0x0C]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esp + 0xCu));
	// 00151628 mov edx, ebp
	{ ctx.edx = (uint32_t)(ctx.ebp); }
	// 0015162A fstp [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015162E fld [esi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00151631 fadd [edi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00151634 fstp [esp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00151638 fld [esi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 0015163B fadd [edi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015163E fstp [esp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00151642 call 0x00151200
	X86_PUSH32(0x151647u); sub_00151200(ctx, base);
	// 00151647 mov esi, [0x001F840C]
	{ uint32_t ea = (uint32_t)(0x1F840Cu); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 0015164D mov edx, [esp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x1Cu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00151651 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00151652 mov ecx, ebx
	{ ctx.ecx = (uint32_t)(ctx.ebx); }
	// 00151654 call 0x000210F0
	X86_PUSH32(0x151659u); sub_000210F0(ctx, base);
	// 00151659 mov edx, [esp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 0015165D push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015165E mov ecx, ebx
	{ ctx.ecx = (uint32_t)(ctx.ebx); }
	// 00151660 call 0x000210F0
	X86_PUSH32(0x151665u); sub_000210F0(ctx, base);
	// 00151665 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00151666 mov edx, ebp
	{ ctx.edx = (uint32_t)(ctx.ebp); }
	// 00151668 mov ecx, ebx
	{ ctx.ecx = (uint32_t)(ctx.ebx); }
	// 0015166A call 0x000210F0
	X86_PUSH32(0x15166Fu); sub_000210F0(ctx, base);
	// 0015166F pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00151670 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 00151671 mov eax, 0x01
	{ ctx.eax = (uint32_t)(0x1u); }
	// 00151676 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00151677 add esp, 0x0C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015167A ret 0x10
	ctx.esp += 20; return;
}
X86_WEAK_FUNC(sub_00151540, __imp__sub_00151540)

X86_FUNC(__imp__sub_00151680) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151680 mov ecx, [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151684 lea eax, [esp+0x08]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esp + 0x8u));
	// 00151688 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00151689 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 0015168A push edx
	{ uint32_t v = (uint32_t)(ctx.edx); X86_PUSH32(v); }
	// 0015168B call 0x00038820
	X86_PUSH32(0x151690u); sub_00038820(ctx, base);
	// 00151690 add esp, 0x0C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151693 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151680, __imp__sub_00151680)

X86_FUNC(__imp__sub_001516A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001516A0 call 0x000DFA70
	X86_PUSH32(0x1516A5u); sub_000DFA70(ctx, base);
	// 001516A5 call 0x000E00D0
	X86_PUSH32(0x1516AAu); sub_000E00D0(ctx, base);
	// 001516AA call 0x000DF3D0
	X86_PUSH32(0x1516AFu); sub_000DF3D0(ctx, base);
	// 001516AF xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001516B1 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001516A0, __imp__sub_001516A0)

X86_FUNC(__imp__sub_001516C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001516C0 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 001516C1 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 001516C3 sub esp, 0x20
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x20u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001516C6 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001516C9 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001516CA push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 001516CB push 0x08
	{ uint32_t v = (uint32_t)(0x8u); X86_PUSH32(v); }
	// 001516CD pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001516CE mov esi, 0x21B3E4
	{ ctx.esi = (uint32_t)(0x21B3E4u); }
	// 001516D3 lea edi, [ebp-0x20]
	ctx.edi = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFE0u));
	// 001516D6 rep movsd
	{ x86_rep_movs(ctx, base, 4); }
	// 001516D8 mov [ebp-0x08], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001516DB mov eax, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001516DE mov [ebp-0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001516E1 lea eax, [ebp-0x0C]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFF4u));
	// 001516E4 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 001516E5 push [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001516E8 push [ebp-0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001516EB push [ebp-0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE0u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001516EE call 0x00022702
	X86_PUSH32(0x1516F3u); sub_00022702(ctx, base);
	// 001516F3 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 001516F4 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001516F5 leave
	ctx.esp = ctx.ebp; ctx.ebp = X86_MEM32(ctx.esp); ctx.esp += 4;
	// 001516F6 ret 0x08
	ctx.esp += 12; return;
}
X86_WEAK_FUNC(sub_001516C0, __imp__sub_001516C0)

X86_FUNC(__imp__sub_001516FC) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001516FC mov edx, 0x26B488
	{ ctx.edx = (uint32_t)(0x26B488u); }
	// 00151701 jmp 0x0002C623
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_0002C623(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001516FC, __imp__sub_001516FC)

X86_FUNC(__imp__sub_00151706) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	goto loc_00151706;
loc_0002C5A8:
	// 0002C5A8 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 0002C5A9 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 0002C5AB add esp, 0xFFFFFD30
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0xFFFFFD30u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0002C5B1 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 0002C5B2 fwait
	// 0002C5B3 fnstcw [ebp-0xA4]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFF5Cu); X86_MEM16(ea) = ctx.fcw; }
	// 0002C5B9 fwait
	// 0002C5BA cmp dword ptr [0x0021FE38], 0x00
	{ uint32_t ea = (uint32_t)(0x21FE38u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0002C5C1 jz 0x0002C5D7
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_0002C5D7; }
loc_0002C5C3:
	// 0002C5C3 call 0x0002CA87
	X86_PUSH32(0x2C5C8u); sub_0002CA87(ctx, base);
	// 0002C5C8 or byte ptr [ebp-0x2C8], 0x03
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFD38u); uint8_t a = (uint8_t)(X86_MEM8(ea)); uint8_t b = (uint8_t)(0x3u); uint8_t r = (uint8_t)(a | b); X86_MEM8(ea) = (uint8_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0002C5CF call 0x0002C672
	X86_PUSH32(0x2C5D4u); sub_0002C672(ctx, base);
	// 0002C5D4 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 0002C5D5 leave
	ctx.esp = ctx.ebp; ctx.ebp = X86_MEM32(ctx.esp); ctx.esp += 4;
	// 0002C5D6 ret
	ctx.esp += 4; return;
loc_0002C5D7:
	// 0002C5D7 fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 0002C5D9 fst [ebp-0x86]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFF7Au); X86_MEMF64(ea) = X87_ST(0); }
	// 0002C5DF fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
	// 0002C5E1 fst [ebp-0x7E]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFF82u); X86_MEMF64(ea) = X87_ST(0); }
	// 0002C5E4 jmp 0x0002C5C3
	X86_BARRIER();
	goto loc_0002C5C3;
loc_00151706:
	// 00151706 mov edx, 0x26B488
	{ ctx.edx = (uint32_t)(0x26B488u); }
	// 0015170B jmp 0x0002C5A8
	X86_BARRIER();
	goto loc_0002C5A8;
}
X86_WEAK_FUNC(sub_00151706, __imp__sub_00151706)

X86_FUNC(__imp__sub_00151710) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151710 fxch st1
	{ double t = X87_ST(0); X87_ST(0) = X87_ST(1); X87_ST(1) = t; }
loc_00151712:
	// 00151712 fprem
	{ X87_ST(0) = std::fmod(X87_ST(0), X87_ST(1)); ctx.fsw &= ~0x400; }
	// 00151714 fwait
	// 00151715 fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 00151717 fwait
	// 00151718 sahf
	{ uint32_t h = (ctx.eax >> 8) & 0xFF; sf = (h >> 7) & 1; zf = (h >> 6) & 1; pf = (h >> 2) & 1; cf = h & 1; }
	// 00151719 jp 0x00151712
	if (pf) { X86_BARRIER(); goto loc_00151712; }
	// 0015171B fstp st1
	{ X87_ST(1) = X87_ST(0); x87_pop(ctx); }
	// 0015171D ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151710, __imp__sub_00151710)

X86_FUNC(__imp__sub_0015171E) {
	const uint32_t x86_frame = ctx.esp;
	try {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015171E push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 0015171F mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 00151721 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 00151722 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00151723 mov eax, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151726 add eax, 0x0C
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151729 mov [ebp-0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015172C mov ebx, fs:[0x00000000]
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00151733 mov eax, [ebx]
	{ uint32_t ea = (uint32_t)(ctx.ebx); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151735 mov fs:[0x00000000], eax
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015173B mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015173E mov ebx, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00151741 mov esp, [ebx-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0xFFFFFFFCu); ctx.esp = (uint32_t)(X86_MEM32(ea)); }
	// 00151744 mov ebp, [ebp-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 00151747 jmp eax
	{ uint32_t t = ctx.eax; X86_SAVE_FLAGS(); x86_icall(ctx, base, t); return; }
	} catch (const X86Resume& r) {
		if (r.esp >= x86_frame) throw;
		x86_resume(ctx, base, r);
	}
}
X86_WEAK_FUNC(sub_0015171E, __imp__sub_0015171E)

X86_FUNC(__imp__sub_00151749) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151749 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 0015174A leave
	ctx.esp = ctx.ebp; ctx.ebp = X86_MEM32(ctx.esp); ctx.esp += 4;
	// 0015174B ret 0x08
	ctx.esp += 12; return;
}
X86_WEAK_FUNC(sub_00151749, __imp__sub_00151749)

X86_FUNC(__imp__sub_0015174E) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015174E pop eax
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.eax = (uint32_t)(v); }
	// 0015174F pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151750 xchg [esp], eax
	{ uint32_t ea = (uint32_t)(ctx.esp); uint32_t old = __atomic_exchange_n(X86_PTR(uint32_t, ea), (uint32_t)(ctx.eax), __ATOMIC_SEQ_CST); ctx.eax = (uint32_t)(old); }
	// 00151753 jmp eax
	{ uint32_t t = ctx.eax; X86_SAVE_FLAGS(); x86_icall(ctx, base, t); return; }
}
X86_WEAK_FUNC(sub_0015174E, __imp__sub_0015174E)

X86_FUNC(__imp__sub_00151755) {
	const uint32_t x86_frame = ctx.esp;
	try {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151755 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00151756 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 00151758 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 00151759 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 0015175A push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 0015175B push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015175C push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0015175D mov esi, fs:[0x00000000]
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00151764 mov [ebp-0x04], esi
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00151767 mov dword ptr [ebp-0x08], 0x15177E
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(0x15177Eu); }
	// 0015176E push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00151770 push [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151773 push [ebp-0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151776 push [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151779 call 0x00030510
	X86_PUSH32(0x15177Eu); sub_00030510(ctx, base);
	// 0015177E mov eax, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151781 mov eax, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151784 and eax, 0xFFFFFFFD
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFFFDu); uint32_t r = (uint32_t)(a & b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151787 mov ecx, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015178A mov [ecx+0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015178D mov edi, fs:[0x00000000]
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00151794 mov ebx, [ebp-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00151797 mov [ebx], edi
	{ uint32_t ea = (uint32_t)(ctx.ebx); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00151799 mov fs:[0x00000000], ebx
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
	// 001517A0 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 001517A1 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001517A2 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 001517A3 leave
	ctx.esp = ctx.ebp; ctx.ebp = X86_MEM32(ctx.esp); ctx.esp += 4;
	// 001517A4 ret 0x08
	ctx.esp += 12; return;
	} catch (const X86Resume& r) {
		if (r.esp >= x86_frame) throw;
		x86_resume(ctx, base, r);
	}
}
X86_WEAK_FUNC(sub_00151755, __imp__sub_00151755)

X86_FUNC(__imp__sub_001517A7) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001517A7 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 001517A8 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 001517AA sub esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001517AD push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 001517AE push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001517AF push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 001517B0 cld
	ctx.df = 0;
	// 001517B1 mov [ebp-0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001517B4 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001517B6 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 001517B7 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 001517B8 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 001517B9 push [ebp-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001517BC push [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001517BF push [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001517C2 push [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001517C5 push [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001517C8 call 0x001523B5
	X86_PUSH32(0x1517CDu); sub_001523B5(ctx, base);
	// 001517CD add esp, 0x20
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x20u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001517D0 mov [ebp-0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001517D3 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 001517D4 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001517D5 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 001517D6 mov eax, [ebp-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001517D9 mov esp, ebp
	{ ctx.esp = (uint32_t)(ctx.ebp); }
	// 001517DB pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 001517DC ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001517A7, __imp__sub_001517A7)

X86_FUNC(__imp__sub_001517DD) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001517DD cld
	ctx.df = 0;
	// 001517DE mov eax, [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001517E2 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001517E4 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 001517E5 push [eax+0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001517E8 push [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001517EB push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 001517ED push [esp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001517F1 push [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001517F4 push [esp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x20u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001517F8 call 0x001523B5
	X86_PUSH32(0x1517FDu); sub_001523B5(ctx, base);
	// 001517FD add esp, 0x20
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x20u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151800 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001517DD, __imp__sub_001517DD)

X86_FUNC(__imp__sub_00151801) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151801 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00151802 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 00151804 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00151805 cld
	ctx.df = 0;
	// 00151806 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151809 mov eax, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015180C and eax, 0x66
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x66u); uint32_t r = (uint32_t)(a & b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015180F test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151811 jz 0x00151822
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00151822; }
	// 00151813 mov eax, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151816 mov dword ptr [eax+0x24], 0x01
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x24u); X86_MEM32(ea) = (uint32_t)(0x1u); }
	// 0015181D xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015181F inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151820 jmp 0x0015186F
	goto loc_0015186F;
loc_00151822:
	// 00151822 push 0x01
	{ uint32_t v = (uint32_t)(0x1u); X86_PUSH32(v); }
	// 00151824 mov eax, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151827 push [eax+0x14]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015182A mov eax, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015182D push [eax+0x10]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151830 mov eax, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151833 push [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151836 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00151838 push [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015183B mov eax, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015183E push [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151841 push [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151844 call 0x001523B5
	X86_PUSH32(0x151849u); sub_001523B5(ctx, base);
	// 00151849 add esp, 0x20
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x20u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015184C mov eax, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015184F cmp dword ptr [eax+0x24], 0x00
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x24u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151853 jnz 0x00151860
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00151860; }
	// 00151855 push [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151858 push [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015185B call 0x00151755
	X86_PUSH32(0x151860u); sub_00151755(ctx, base);
loc_00151860:
	// 00151860 mov ebx, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00151863 mov esp, [ebx+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x1Cu); ctx.esp = (uint32_t)(X86_MEM32(ea)); }
	// 00151866 mov ebp, [ebx+0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x20u); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 00151869 jmp [ebx+0x18]
	{ uint32_t t = X86_MEM32((uint32_t)(ctx.ebx + 0x18u)); X86_SAVE_FLAGS(); x86_icall(ctx, base, t); return; }
loc_0015186F:
	// 0015186F pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00151870 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 00151871 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151801, __imp__sub_00151801)

X86_FUNC(__imp__sub_0015186C) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015186C xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015186E inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015186F pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00151870 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 00151871 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015186C, __imp__sub_0015186C)

X86_FUNC(__imp__sub_00151872) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151872 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00151873 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 00151875 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 00151876 cmp dword ptr [ebp+0x0C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015187A push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 0015187B push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015187C push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0015187D mov edi, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00151880 mov esi, [edi+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0xCu); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00151883 mov ebx, [edi+0x10]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x10u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00151886 mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 00151888 mov [ebp-0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015188B mov [ebp+0x08], esi
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 0015188E jl 0x001518C8
	if ((int32_t)ca < (int32_t)cb) { goto loc_001518C8; }
loc_00151890:
	// 00151890 cmp esi, 0xFFFFFFFF
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151893 jnz 0x0015189A
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_0015189A; }
	// 00151895 call 0x0002DC21
	X86_PUSH32(0x15189Au); sub_0002DC21(ctx, base);
loc_0015189A:
	// 0015189A mov ecx, [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015189D dec esi
	{ uint32_t a = (uint32_t)(ctx.esi);  uint32_t r = (uint32_t)(a - 1); ctx.esi = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015189E lea eax, [esi+esi*4]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esi + ctx.esi * 4u));
	// 001518A1 lea eax, [ebx+eax*4]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebx + ctx.eax * 4u));
	// 001518A4 cmp [eax+0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001518A7 jnl 0x001518AE
	if ((int32_t)ca >= (int32_t)cb) { goto loc_001518AE; }
	// 001518A9 cmp ecx, [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001518AC jle 0x001518B3
	if ((int32_t)ca <= (int32_t)cb) { goto loc_001518B3; }
loc_001518AE:
	// 001518AE cmp esi, 0xFFFFFFFF
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001518B1 jnz 0x001518BF
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_001518BF; }
loc_001518B3:
	// 001518B3 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001518B6 dec [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t a = (uint32_t)(X86_MEM32(ea));  uint32_t r = (uint32_t)(a - 1); X86_MEM32(ea) = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001518B9 mov [ebp-0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001518BC mov [ebp+0x08], esi
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
loc_001518BF:
	// 001518BF cmp dword ptr [ebp+0x0C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001518C3 jnl 0x00151890
	if ((int32_t)ca >= (int32_t)cb) { X86_BARRIER(); goto loc_00151890; }
	// 001518C5 mov eax, [ebp-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
loc_001518C8:
	// 001518C8 mov ecx, [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001518CB inc esi
	{ uint32_t a = (uint32_t)(ctx.esi);  uint32_t r = (uint32_t)(a + 1); ctx.esi = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001518CC mov [ecx], esi
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 001518CE mov ecx, [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001518D1 mov [ecx], eax
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001518D3 cmp eax, [edi+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0xCu); uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001518D6 jnbe 0x001518DC
	if ((uint32_t)ca > (uint32_t)cb) { goto loc_001518DC; }
	// 001518D8 cmp esi, eax
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001518DA jbe 0x001518E1
	if ((uint32_t)ca <= (uint32_t)cb) { goto loc_001518E1; }
loc_001518DC:
	// 001518DC call 0x0002DC21
	X86_PUSH32(0x1518E1u); sub_0002DC21(ctx, base);
loc_001518E1:
	// 001518E1 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 001518E2 lea eax, [esi+esi*4]
	ctx.eax = (uint32_t)((uint32_t)(ctx.esi + ctx.esi * 4u));
	// 001518E5 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001518E6 lea eax, [ebx+eax*4]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebx + ctx.eax * 4u));
	// 001518E9 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 001518EA leave
	ctx.esp = ctx.ebp; ctx.ebp = X86_MEM32(ctx.esp); ctx.esp += 4;
	// 001518EB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151872, __imp__sub_00151872)

X86_FUNC(__imp__sub_001518EC) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001518EC mov eax, [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001518F0 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001518F1 mov esi, [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 001518F5 mov [esi], eax
	{ uint32_t ea = (uint32_t)(ctx.esi); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001518F7 call 0x0002D904
	X86_PUSH32(0x1518FCu); sub_0002D904(ctx, base);
	// 001518FC mov eax, [eax+0x80]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x80u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151902 mov [esi+0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151905 call 0x0002D904
	X86_PUSH32(0x15190Au); sub_0002D904(ctx, base);
	// 0015190A mov [eax+0x80], esi
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x80u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00151910 mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 00151912 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00151913 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001518EC, __imp__sub_001518EC)

X86_FUNC(__imp__sub_00151914) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151914 call 0x0002D904
	X86_PUSH32(0x151919u); sub_0002D904(ctx, base);
	// 00151919 mov eax, [eax+0x80]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x80u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015191F jmp 0x0015192C
	goto loc_0015192C;
loc_00151921:
	// 00151921 mov ecx, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151923 cmp ecx, [esp+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x4u); uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151927 jz 0x00151932
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00151932; }
	// 00151929 mov eax, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
loc_0015192C:
	// 0015192C test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015192E jnz 0x00151921
	if (((uint32_t)(ca & cb)) != 0) { X86_BARRIER(); goto loc_00151921; }
	// 00151930 inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151931 ret
	ctx.esp += 4; return;
loc_00151932:
	// 00151932 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151934 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151914, __imp__sub_00151914)

X86_FUNC(__imp__sub_00151935) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151935 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00151936 call 0x0002D904
	X86_PUSH32(0x15193Bu); sub_0002D904(ctx, base);
	// 0015193B mov esi, [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 0015193F cmp esi, [eax+0x80]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x80u); uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151945 jnz 0x00151957
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00151957; }
	// 00151947 call 0x0002D904
	X86_PUSH32(0x15194Cu); sub_0002D904(ctx, base);
	// 0015194C mov ecx, [esi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015194F mov [eax+0x80], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x80u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151955 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00151956 ret
	ctx.esp += 4; return;
loc_00151957:
	// 00151957 call 0x0002D904
	X86_PUSH32(0x15195Cu); sub_0002D904(ctx, base);
	// 0015195C mov eax, [eax+0x80]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x80u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151962 jmp 0x0015196D
	goto loc_0015196D;
loc_00151964:
	// 00151964 mov ecx, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151967 cmp esi, ecx
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151969 jz 0x00151979
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00151979; }
	// 0015196B mov eax, ecx
	{ ctx.eax = (uint32_t)(ctx.ecx); }
loc_0015196D:
	// 0015196D cmp dword ptr [eax+0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151971 jnz 0x00151964
	if ((uint32_t)ca != (uint32_t)cb) { X86_BARRIER(); goto loc_00151964; }
	// 00151973 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00151974 jmp 0x0002DC21
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_0002DC21(ctx, base); return; }
loc_00151979:
	// 00151979 mov ecx, [esi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015197C mov [eax+0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015197F pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00151980 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151935, __imp__sub_00151935)

X86_FUNC(__imp__sub_00151981) {
	const uint32_t x86_frame = ctx.esp;
	try {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151981 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00151982 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 00151984 sub esp, 0x14
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151987 mov eax, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015198A and dword ptr [ebp-0x14], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015198E mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151991 mov [ebp-0x0C], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151994 mov eax, [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151997 inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151998 mov dword ptr [ebp-0x10], 0x1517DD
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); X86_MEM32(ea) = (uint32_t)(0x1517DDu); }
	// 0015199F mov [ebp-0x08], ecx
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001519A2 mov [ebp-0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001519A5 mov eax, fs:[0x00000000]
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001519AB mov [ebp-0x14], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001519AE lea eax, [ebp-0x14]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFECu));
	// 001519B1 mov fs:[0x00000000], eax
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001519B7 push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001519BA push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 001519BB push [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001519BE call 0x00152460
	X86_PUSH32(0x1519C3u); sub_00152460(ctx, base);
	// 001519C3 mov ecx, eax
	{ ctx.ecx = (uint32_t)(ctx.eax); }
	// 001519C5 mov eax, [ebp-0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001519C8 mov fs:[0x00000000], eax
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001519CE mov eax, ecx
	{ ctx.eax = (uint32_t)(ctx.ecx); }
	// 001519D0 leave
	ctx.esp = ctx.ebp; ctx.ebp = X86_MEM32(ctx.esp); ctx.esp += 4;
	// 001519D1 ret
	ctx.esp += 4; return;
	} catch (const X86Resume& r) {
		if (r.esp >= x86_frame) throw;
		x86_resume(ctx, base, r);
	}
}
X86_WEAK_FUNC(sub_00151981, __imp__sub_00151981)

X86_FUNC(__imp__sub_001519D2) {
	const uint32_t x86_frame = ctx.esp;
	try {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001519D2 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 001519D3 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 001519D5 sub esp, 0x34
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x34u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001519D8 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 001519D9 and dword ptr [ebp-0x28], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD8u); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001519DD mov dword ptr [ebp-0x24], 0x151801
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFDCu); X86_MEM32(ea) = (uint32_t)(0x151801u); }
	// 001519E4 mov eax, [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001519E7 mov [ebp-0x20], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001519EA mov eax, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001519ED mov [ebp-0x1C], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001519F0 mov eax, [ebp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x1Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001519F3 mov [ebp-0x18], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001519F6 mov eax, [ebp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x20u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001519F9 mov [ebp-0x14], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001519FC and dword ptr [ebp-0x10], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151A00 and dword ptr [ebp-0x0C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF4u); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151A04 and dword ptr [ebp-0x08], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF8u); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151A08 and dword ptr [ebp-0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151A0C mov dword ptr [ebp-0x10], 0x151A55
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); X86_MEM32(ea) = (uint32_t)(0x151A55u); }
	// 00151A13 mov [ebp-0x0C], esp
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF4u); X86_MEM32(ea) = (uint32_t)(ctx.esp); }
	// 00151A16 mov [ebp-0x08], ebp
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(ctx.ebp); }
	// 00151A19 mov eax, fs:[0x00000000]
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151A1F mov [ebp-0x28], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151A22 lea eax, [ebp-0x28]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFD8u));
	// 00151A25 mov fs:[0x00000000], eax
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151A2B mov dword ptr [ebp-0x34], 0x01
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFCCu); X86_MEM32(ea) = (uint32_t)(0x1u); }
	// 00151A32 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151A35 mov [ebp-0x30], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151A38 mov eax, [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151A3B mov [ebp-0x2C], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151A3E lea eax, [ebp-0x30]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFD0u));
	// 00151A41 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00151A42 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151A45 push [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151A47 call 0x0002D904
	X86_PUSH32(0x151A4Cu); sub_0002D904(ctx, base);
	// 00151A4C call [eax+0x70]
	{ uint32_t t = X86_MEM32((uint32_t)(ctx.eax + 0x70u)); X86_PUSH32(0x151A4Fu); x86_icall(ctx, base, t); }
	// 00151A4F pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151A50 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151A51 and dword ptr [ebp-0x34], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFCCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151A55 cmp dword ptr [ebp-0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151A59 jz 0x00151A72
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00151A72; }
	// 00151A5B mov ebx, fs:[0x00000000]
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00151A62 mov eax, [ebx]
	{ uint32_t ea = (uint32_t)(ctx.ebx); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151A64 mov ebx, [ebp-0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD8u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00151A67 mov [ebx], eax
	{ uint32_t ea = (uint32_t)(ctx.ebx); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151A69 mov fs:[0x00000000], ebx
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
	// 00151A70 jmp 0x00151A7B
	goto loc_00151A7B;
loc_00151A72:
	// 00151A72 mov eax, [ebp-0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151A75 mov fs:[0x00000000], eax
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
loc_00151A7B:
	// 00151A7B mov eax, [ebp-0x34]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFCCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151A7E pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00151A7F leave
	ctx.esp = ctx.ebp; ctx.ebp = X86_MEM32(ctx.esp); ctx.esp += 4;
	// 00151A80 ret
	ctx.esp += 4; return;
	} catch (const X86Resume& r) {
		if (r.esp >= x86_frame) throw;
		x86_resume(ctx, base, r);
	}
}
X86_WEAK_FUNC(sub_001519D2, __imp__sub_001519D2)

X86_FUNC(__imp__sub_00151A84) {
	const uint32_t x86_frame = ctx.esp;
	try {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151A84 push 0xFFFFFFFF
	{ uint32_t v = (uint32_t)(0xFFFFFFFFu); X86_PUSH32(v); }
	// 00151A86 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00151A87 mov eax, fs:[0x00000000]
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151A8D push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00151A8E mov eax, [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151A92 mov fs:[0x00000000], esp
	{ uint32_t ea = (uint32_t)(ctx.fs_base + 0u); X86_MEM32(ea) = (uint32_t)(ctx.esp); }
	// 00151A99 mov [esp+0x0C], ebp
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); X86_MEM32(ea) = (uint32_t)(ctx.ebp); }
	// 00151A9D lea ebp, [esp+0x0C]
	ctx.ebp = (uint32_t)((uint32_t)(ctx.esp + 0xCu));
	// 00151AA1 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00151AA2 ret
	ctx.esp += 4; return;
	} catch (const X86Resume& r) {
		if (r.esp >= x86_frame) throw;
		x86_resume(ctx, base, r);
	}
}
X86_WEAK_FUNC(sub_00151A84, __imp__sub_00151A84)

X86_FUNC(__imp__sub_00151AA4) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151AA4 sub esp, 0x0C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151AA7 fst [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); X86_MEMF64(ea) = X87_ST(0); }
	// 00151AAA call 0x0002CCC8
	X86_PUSH32(0x151AAFu); sub_0002CCC8(ctx, base);
	// 00151AAF call 0x00151AC1
	X86_PUSH32(0x151AB4u); sub_00151AC1(ctx, base);
	// 00151AB4 add esp, 0x0C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151AB7 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151AA4, __imp__sub_00151AA4)

X86_FUNC(__imp__sub_00151AB8) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151AB8 lea edx, [esp+0x04]
	ctx.edx = (uint32_t)((uint32_t)(ctx.esp + 0x4u));
	// 00151ABC call 0x0002CC85
	X86_PUSH32(0x151AC1u); sub_0002CC85(ctx, base);
	{ X86_SAVE_FLAGS(); sub_00151AC1(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00151AB8, __imp__sub_00151AB8)

X86_FUNC(__imp__sub_00151AC1) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	goto loc_00151AC1;
loc_0002CCDE:
	// 0002CCDE cmp word ptr [esp], 0x27F
	{ uint32_t ea = (uint32_t)(ctx.esp); uint16_t a = (uint16_t)(X86_MEM16(ea)), b = (uint16_t)(0x27Fu); uint16_t r = (uint16_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 15) & 1; zf = r == 0; sf = (uint32_t)(r >> 15) & 1; pf = X86_PARITY(r); }
	// 0002CCE4 jz 0x0002CCE9
	if ((uint16_t)ca == (uint16_t)cb) { goto loc_0002CCE9; }
	// 0002CCE6 fldcw [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); ctx.fcw = X86_MEM16(ea); }
loc_0002CCE9:
	// 0002CCE9 pop edx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edx = (uint32_t)(v); }
	// 0002CCEA ret
	ctx.esp += 4; return;
loc_0002CCEB:
	// 0002CCEB mov ax, [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); ctx.eax = (ctx.eax & 0xFFFF0000u) | (uint16_t)(X86_MEM16(ea)); }
	// 0002CCEF cmp ax, 0x27F
	{ uint16_t a = (uint16_t)(((uint16_t)ctx.eax)), b = (uint16_t)(0x27Fu); uint16_t r = (uint16_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 15) & 1; zf = r == 0; sf = (uint32_t)(r >> 15) & 1; pf = X86_PARITY(r); }
	// 0002CCF3 jz 0x0002CD13
	if ((uint16_t)ca == (uint16_t)cb) { goto loc_0002CD13; }
	// 0002CCF5 and ax, 0x20
	{ uint16_t a = (uint16_t)(((uint16_t)ctx.eax)); uint16_t b = (uint16_t)(0x20u); uint16_t r = (uint16_t)(a & b); ctx.eax = (ctx.eax & 0xFFFF0000u) | (uint16_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 15) & 1; pf = X86_PARITY(r); }
	// 0002CCF9 jz 0x0002CD10
	if (zf) { goto loc_0002CD10; }
	// 0002CCFB fwait
	// 0002CCFC fnstsw ax
	{ ctx.eax = (ctx.eax & 0xFFFF0000u) | x87_status(ctx); }
	// 0002CCFE and ax, 0x20
	{ uint16_t a = (uint16_t)(((uint16_t)ctx.eax)); uint16_t b = (uint16_t)(0x20u); uint16_t r = (uint16_t)(a & b); ctx.eax = (ctx.eax & 0xFFFF0000u) | (uint16_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 15) & 1; pf = X86_PARITY(r); }
	// 0002CD02 jz 0x0002CD10
	if (zf) { goto loc_0002CD10; }
	// 0002CD04 mov eax, 0x08
	{ ctx.eax = (uint32_t)(0x8u); }
	// 0002CD09 call 0x0002CC03
	X86_PUSH32(0x2CD0Eu); sub_0002CC03(ctx, base);
	// 0002CD0E pop edx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edx = (uint32_t)(v); }
	// 0002CD0F ret
	ctx.esp += 4; return;
loc_0002CD10:
	// 0002CD10 fldcw [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); ctx.fcw = X86_MEM16(ea); }
loc_0002CD13:
	// 0002CD13 pop edx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edx = (uint32_t)(v); }
	// 0002CD14 ret
	ctx.esp += 4; return;
loc_00151AC1:
	// 00151AC1 push edx
	{ uint32_t v = (uint32_t)(ctx.edx); X86_PUSH32(v); }
	// 00151AC2 fwait
	// 00151AC3 fnstcw [esp]
	{ uint32_t ea = (uint32_t)(ctx.esp); X86_MEM16(ea) = ctx.fcw; }
	// 00151AC6 jz 0x00151B35
	if (zf) { goto loc_00151B35; }
	// 00151AC8 cmp word ptr [esp], 0x27F
	{ uint32_t ea = (uint32_t)(ctx.esp); uint16_t a = (uint16_t)(X86_MEM16(ea)), b = (uint16_t)(0x27Fu); uint16_t r = (uint16_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 15) & 1; zf = r == 0; sf = (uint32_t)(r >> 15) & 1; pf = X86_PARITY(r); }
	// 00151ACE jz 0x00151AD5
	if ((uint16_t)ca == (uint16_t)cb) { goto loc_00151AD5; }
	// 00151AD0 call 0x0002CC55
	X86_PUSH32(0x151AD5u); sub_0002CC55(ctx, base);
loc_00151AD5:
	// 00151AD5 cmp eax, 0x3FF00000
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(0x3FF00000u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151ADA jnb 0x00151B07
	if ((uint32_t)ca >= (uint32_t)cb) { goto loc_00151B07; }
	// 00151ADC fld1
	{ x87_push(ctx, 1.0); }
	// 00151ADE fadd st0, st1
	{ double s = X87_ST(1); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00151AE0 fld1
	{ x87_push(ctx, 1.0); }
	// 00151AE2 fsub st0, st2
	{ double s = X87_ST(2); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d - s)); }
	// 00151AE4 fmulp st1, st0
	{ double s = X87_ST(0); double d = X87_ST(1); X87_ST(1) = x87_prec(ctx, (d * s)); x87_pop(ctx); }
	// 00151AE6 fsqrt
	{ X87_ST(0) = x87_prec(ctx, std::sqrt(X87_ST(0))); }
	// 00151AE8 fpatan
	{ double v = std::atan2(X87_ST(1), X87_ST(0)); x87_pop(ctx); X87_ST(0) = v; }
loc_00151AEA:
	// 00151AEA cmp dword ptr [0x0026E790], 0x00
	{ uint32_t ea = (uint32_t)(0x26E790u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151AF1 jnz 0x0002CCDE
	if ((uint32_t)ca != (uint32_t)cb) { X86_BARRIER(); goto loc_0002CCDE; }
	// 00151AF7 mov edx, 0x0E
	{ ctx.edx = (uint32_t)(0xEu); }
	// 00151AFC lea ecx, [0x0026B4D8]
	ctx.ecx = (uint32_t)((uint32_t)(0x26B4D8u));
	// 00151B02 jmp 0x0002CCEB
	X86_BARRIER();
	goto loc_0002CCEB;
loc_00151B07:
	// 00151B07 jnbe 0x00151B43
	if (!(cf | zf)) { goto loc_00151B43; }
	// 00151B09 mov eax, [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151B0D mov ecx, eax
	{ ctx.ecx = (uint32_t)(ctx.eax); }
	// 00151B0F and eax, 0xFFFFF
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFu); uint32_t r = (uint32_t)(a & b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151B14 or eax, [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a | b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151B18 jnz 0x00151B43
	if (!zf) { goto loc_00151B43; }
	// 00151B1A and ecx, 0x80000000
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x80000000u); uint32_t r = (uint32_t)(a & b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151B20 fstp st0
	{ X87_ST(0) = X87_ST(0); x87_pop(ctx); }
	// 00151B22 fld [0x0021F6EA]
	{ uint32_t ea = (uint32_t)(0x21F6EAu); x87_push(ctx, x87_load80(X86_PTR(uint8_t, ea))); }
	// 00151B28 jz 0x00151AEA
	if (zf) { X86_BARRIER(); goto loc_00151AEA; }
	// 00151B2A fchs
	{ X87_ST(0) = -X87_ST(0); }
	// 00151B2C jmp 0x00151AEA
	X86_BARRIER();
	goto loc_00151AEA;
loc_00151B2E:
	// 00151B2E call 0x0002CC6C
	X86_PUSH32(0x151B33u); sub_0002CC6C(ctx, base);
	// 00151B33 jmp 0x00151B50
	goto loc_00151B50;
loc_00151B35:
	// 00151B35 test eax, 0xFFFFF
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(0xFFFFFu); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151B3A jnz 0x00151B2E
	if (((uint32_t)(ca & cb)) != 0) { X86_BARRIER(); goto loc_00151B2E; }
	// 00151B3C cmp dword ptr [esp+0x08], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151B41 jnz 0x00151B2E
	if ((uint32_t)ca != (uint32_t)cb) { X86_BARRIER(); goto loc_00151B2E; }
loc_00151B43:
	// 00151B43 fstp st0
	{ X87_ST(0) = X87_ST(0); x87_pop(ctx); }
	// 00151B45 fld [0x0021F6E0]
	{ uint32_t ea = (uint32_t)(0x21F6E0u); x87_push(ctx, x87_load80(X86_PTR(uint8_t, ea))); }
	// 00151B4B mov eax, 0x01
	{ ctx.eax = (uint32_t)(0x1u); }
loc_00151B50:
	// 00151B50 cmp dword ptr [0x0026E790], 0x00
	{ uint32_t ea = (uint32_t)(0x26E790u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151B57 jnz 0x0002CCDE
	if ((uint32_t)ca != (uint32_t)cb) { X86_BARRIER(); goto loc_0002CCDE; }
	// 00151B5D mov edx, 0x0E
	{ ctx.edx = (uint32_t)(0xEu); }
	// 00151B62 lea ecx, [0x0026B4D8]
	ctx.ecx = (uint32_t)((uint32_t)(0x26B4D8u));
	// 00151B68 call 0x0002CC03
	X86_PUSH32(0x151B6Du); sub_0002CC03(ctx, base);
	// 00151B6D pop edx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edx = (uint32_t)(v); }
	// 00151B6E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151AC1, __imp__sub_00151AC1)

X86_FUNC(__imp__sub_00151B6F) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151B6F push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00151B70 mov esi, [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00151B74 mov eax, [esi]
	{ uint32_t ea = (uint32_t)(ctx.esi); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151B76 cmp dword ptr [eax], 0xE06D7363
	{ uint32_t ea = (uint32_t)(ctx.eax); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0xE06D7363u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151B7C jnz 0x00151B92
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00151B92; }
	// 00151B7E cmp dword ptr [eax+0x10], 0x03
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x3u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151B82 jnz 0x00151B92
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00151B92; }
	// 00151B84 cmp dword ptr [eax+0x14], 0x19930520
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x19930520u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151B8B jnz 0x00151B92
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00151B92; }
	// 00151B8D call 0x0002DBE5
	X86_PUSH32(0x151B92u); sub_0002DBE5(ctx, base);
loc_00151B92:
	// 00151B92 mov eax, [0x002C131C]
	{ uint32_t ea = (uint32_t)(0x2C131Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151B97 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151B99 jz 0x00151BAF
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00151BAF; }
	// 00151B9B push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00151B9C call 0x001524E2
	X86_PUSH32(0x151BA1u); sub_001524E2(ctx, base);
	// 00151BA1 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151BA3 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151BA4 jz 0x00151BAF
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00151BAF; }
	// 00151BA6 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00151BA7 call [0x002C131C]
	{ uint32_t t = X86_MEM32((uint32_t)(0x2C131Cu)); X86_PUSH32(0x151BADu); x86_icall(ctx, base, t); }
	// 00151BAD jmp 0x00151BB1
	goto loc_00151BB1;
loc_00151BAF:
	// 00151BAF xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00151BB1:
	// 00151BB1 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00151BB2 ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_00151B6F, __imp__sub_00151B6F)

X86_FUNC(__imp__sub_00151BB5) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151BB5 push 0x151B6F
	{ uint32_t v = (uint32_t)(0x151B6Fu); X86_PUSH32(v); }
	// 00151BBA call 0x000227A4
	X86_PUSH32(0x151BBFu); sub_000227A4(ctx, base);
	// 00151BBF mov [0x002C131C], eax
	{ uint32_t ea = (uint32_t)(0x2C131Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151BC4 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151BC6 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151BB5, __imp__sub_00151BB5)

X86_FUNC(__imp__sub_00151BC7) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151BC7 push [0x002C131C]
	{ uint32_t ea = (uint32_t)(0x2C131Cu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151BCD call 0x000227A4
	X86_PUSH32(0x151BD2u); sub_000227A4(ctx, base);
	// 00151BD2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151BC7, __imp__sub_00151BC7)

X86_FUNC(__imp__sub_00151BD3) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151BD3 mov eax, [edi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151BD6 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151BD8 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00151BD9 jz 0x00151C40
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00151C40; }
	// 00151BDB lea esi, [eax+0x08]
	ctx.esi = (uint32_t)((uint32_t)(ctx.eax + 0x8u));
	// 00151BDE cmp byte ptr [esi], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esi); uint8_t a = (uint8_t)(X86_MEM8(ea)), b = (uint8_t)(0x0u); uint8_t r = (uint8_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 7) & 1; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151BE1 jz 0x00151C40
	if ((uint8_t)ca == (uint8_t)cb) { goto loc_00151C40; }
	// 00151BE3 mov ecx, [edx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edx + 0x4u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151BE6 cmp eax, ecx
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151BE8 jz 0x00151C1A
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00151C1A; }
	// 00151BEA lea eax, [ecx+0x08]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ecx + 0x8u));
	// 00151BED push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
loc_00151BEE:
	// 00151BEE mov bl, [esi]
	{ uint32_t ea = (uint32_t)(ctx.esi); ctx.ebx = (ctx.ebx & 0xFFFFFF00u) | (uint8_t)(X86_MEM8(ea)); }
	// 00151BF0 mov cl, bl
	{ ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | (uint8_t)(((uint8_t)ctx.ebx)); }
	// 00151BF2 cmp bl, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); uint8_t a = (uint8_t)(((uint8_t)ctx.ebx)), b = (uint8_t)(X86_MEM8(ea)); uint8_t r = (uint8_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 7) & 1; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151BF4 jnz 0x00151C10
	if ((uint8_t)ca != (uint8_t)cb) { goto loc_00151C10; }
	// 00151BF6 test cl, cl
	{ uint8_t a = (uint8_t)(((uint8_t)ctx.ecx)), b = (uint8_t)(((uint8_t)ctx.ecx)); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151BF8 jz 0x00151C0C
	if (((uint8_t)(ca & cb)) == 0) { goto loc_00151C0C; }
	// 00151BFA mov bl, [esi+0x01]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x1u); ctx.ebx = (ctx.ebx & 0xFFFFFF00u) | (uint8_t)(X86_MEM8(ea)); }
	// 00151BFD mov cl, bl
	{ ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | (uint8_t)(((uint8_t)ctx.ebx)); }
	// 00151BFF cmp bl, [eax+0x01]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x1u); uint8_t a = (uint8_t)(((uint8_t)ctx.ebx)), b = (uint8_t)(X86_MEM8(ea)); uint8_t r = (uint8_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 7) & 1; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151C02 jnz 0x00151C10
	if ((uint8_t)ca != (uint8_t)cb) { goto loc_00151C10; }
	// 00151C04 inc esi
	{ uint32_t a = (uint32_t)(ctx.esi);  uint32_t r = (uint32_t)(a + 1); ctx.esi = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C05 inc esi
	{ uint32_t a = (uint32_t)(ctx.esi);  uint32_t r = (uint32_t)(a + 1); ctx.esi = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C06 inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C07 inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C08 test cl, cl
	{ uint8_t a = (uint8_t)(((uint8_t)ctx.ecx)), b = (uint8_t)(((uint8_t)ctx.ecx)); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151C0A jnz 0x00151BEE
	if (((uint8_t)(ca & cb)) != 0) { X86_BARRIER(); goto loc_00151BEE; }
loc_00151C0C:
	// 00151C0C xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C0E jmp 0x00151C15
	goto loc_00151C15;
loc_00151C10:
	// 00151C10 sbb eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t c0 = cf; uint32_t r = (uint32_t)(a - b - c0); ctx.eax = (uint32_t)(r); cf = (uint64_t)a < (uint64_t)b + c0; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C12 sbb eax, 0xFFFFFFFF
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xFFFFFFFFu); uint32_t c0 = cf; uint32_t r = (uint32_t)(a - b - c0); ctx.eax = (uint32_t)(r); cf = (uint64_t)a < (uint64_t)b + c0; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00151C15:
	// 00151C15 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C17 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00151C18 jnz 0x00151C3C
	if (((uint32_t)(ca & cb)) != 0) { goto loc_00151C3C; }
loc_00151C1A:
	// 00151C1A test byte ptr [edx], 0x02
	{ uint32_t ea = (uint32_t)(ctx.edx); uint8_t a = (uint8_t)(X86_MEM8(ea)), b = (uint8_t)(0x2u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151C1D jz 0x00151C24
	if (((uint8_t)(ca & cb)) == 0) { goto loc_00151C24; }
	// 00151C1F test byte ptr [edi], 0x08
	{ uint32_t ea = (uint32_t)(ctx.edi); uint8_t a = (uint8_t)(X86_MEM8(ea)), b = (uint8_t)(0x8u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151C22 jz 0x00151C3C
	if (((uint8_t)(ca & cb)) == 0) { goto loc_00151C3C; }
loc_00151C24:
	// 00151C24 mov eax, [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151C28 mov eax, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151C2A test al, 0x01
	{ uint8_t a = (uint8_t)(((uint8_t)ctx.eax)), b = (uint8_t)(0x1u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151C2C jz 0x00151C33
	if (((uint8_t)(ca & cb)) == 0) { goto loc_00151C33; }
	// 00151C2E test byte ptr [edi], 0x01
	{ uint32_t ea = (uint32_t)(ctx.edi); uint8_t a = (uint8_t)(X86_MEM8(ea)), b = (uint8_t)(0x1u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151C31 jz 0x00151C3C
	if (((uint8_t)(ca & cb)) == 0) { goto loc_00151C3C; }
loc_00151C33:
	// 00151C33 test al, 0x02
	{ uint8_t a = (uint8_t)(((uint8_t)ctx.eax)), b = (uint8_t)(0x2u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151C35 jz 0x00151C40
	if (((uint8_t)(ca & cb)) == 0) { goto loc_00151C40; }
	// 00151C37 test byte ptr [edi], 0x02
	{ uint32_t ea = (uint32_t)(ctx.edi); uint8_t a = (uint8_t)(X86_MEM8(ea)), b = (uint8_t)(0x2u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151C3A jnz 0x00151C40
	if (((uint8_t)(ca & cb)) != 0) { goto loc_00151C40; }
loc_00151C3C:
	// 00151C3C xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C3E pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00151C3F ret
	ctx.esp += 4; return;
loc_00151C40:
	// 00151C40 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C42 inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C43 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00151C44 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151BD3, __imp__sub_00151BD3)

X86_FUNC(__imp__sub_00151C45) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151C45 mov eax, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151C47 cmp dword ptr [eax], 0xE06D7363
	{ uint32_t ea = (uint32_t)(ctx.eax); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0xE06D7363u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C4D jz 0x00151C52
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00151C52; }
	// 00151C4F xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C51 ret
	ctx.esp += 4; return;
loc_00151C52:
	// 00151C52 call 0x0002D904
	X86_PUSH32(0x151C57u); sub_0002D904(ctx, base);
	// 00151C57 and dword ptr [eax+0x7C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x7Cu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C5B jmp 0x0002DBE5
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_0002DBE5(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00151C45, __imp__sub_00151C45)

X86_FUNC(__imp__sub_00151C60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151C60 push 0x10
	{ uint32_t v = (uint32_t)(0x10u); X86_PUSH32(v); }
	// 00151C62 push 0x21B408
	{ uint32_t v = (uint32_t)(0x21B408u); X86_PUSH32(v); }
	// 00151C67 call 0x0002895C
	X86_PUSH32(0x151C6Cu); sub_0002895C(ctx, base);
	// 00151C6C mov ebx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00151C6F mov esi, [ebx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00151C72 mov [ebp-0x1C], esi
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00151C75 call 0x0002D904
	X86_PUSH32(0x151C7Au); sub_0002D904(ctx, base);
	// 00151C7A add eax, 0x7C
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x7Cu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C7D inc [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); uint32_t a = (uint32_t)(X86_MEM32(ea));  uint32_t r = (uint32_t)(a + 1); X86_MEM32(ea) = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C7F and dword ptr [ebp-0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C83 mov edi, [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
loc_00151C86:
	// 00151C86 cmp esi, [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C89 jz 0x00151CEF
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00151CEF; }
	// 00151C8B cmp esi, 0xFFFFFFFF
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C8E jle 0x00151C95
	if ((int32_t)ca <= (int32_t)cb) { goto loc_00151C95; }
	// 00151C90 cmp esi, [edi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4u); uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C93 jl 0x00151C9A
	if ((int32_t)ca < (int32_t)cb) { goto loc_00151C9A; }
loc_00151C95:
	// 00151C95 call 0x0002DC21
	X86_PUSH32(0x151C9Au); sub_0002DC21(ctx, base);
loc_00151C9A:
	// 00151C9A mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 00151C9C shl eax, 0x03
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t c = (uint32_t)(0x3u) & 31; if (c) { uint32_t r = (uint32_t)((uint32_t)a << c); cf = c <= 32 ? ((uint32_t)a >> (32 - c)) & 1 : 0; of = ((uint32_t)(r >> 31) & 1) ^ cf; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); ctx.eax = (uint32_t)(r); } }
	// 00151C9F mov ecx, [edi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151CA2 add ecx, eax
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151CA4 mov esi, [ecx]
	{ uint32_t ea = (uint32_t)(ctx.ecx); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00151CA6 mov [ebp-0x20], esi
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE0u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00151CA9 mov dword ptr [ebp-0x04], 0x01
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(0x1u); }
	// 00151CB0 cmp dword ptr [ecx+0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151CB4 jz 0x00151CCB
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00151CCB; }
	// 00151CB6 mov [ebx+0x08], esi
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00151CB9 push 0x103
	{ uint32_t v = (uint32_t)(0x103u); X86_PUSH32(v); }
	// 00151CBE push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00151CBF mov ecx, [edi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151CC2 push [ecx+eax*1+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + ctx.eax + 0x4u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151CC6 call 0x00152460
	X86_PUSH32(0x151CCBu); sub_00152460(ctx, base);
loc_00151CCB:
	// 00151CCB and dword ptr [ebp-0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151CCF jmp 0x00151CEA
	goto loc_00151CEA;
loc_00151CEA:
	// 00151CEA mov [ebp-0x1C], esi
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00151CED jmp 0x00151C86
	X86_BARRIER();
	goto loc_00151C86;
loc_00151CEF:
	// 00151CEF or dword ptr [ebp-0x04], 0xFFFFFFFF
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a | b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151CF3 call 0x00151D11
	X86_PUSH32(0x151CF8u); sub_00151D11(ctx, base);
	// 00151CF8 cmp esi, [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151CFB jz 0x00151D02
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00151D02; }
	// 00151CFD call 0x0002DC21
	X86_PUSH32(0x151D02u); sub_0002DC21(ctx, base);
loc_00151D02:
	// 00151D02 mov [ebx+0x08], esi
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00151D05 call 0x00028997
	X86_PUSH32(0x151D0Au); sub_00028997(ctx, base);
	// 00151D0A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151C60, __imp__sub_00151C60)

X86_FUNC(__imp__sub_00151CD1) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151CD1 mov eax, [ebp-0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151CD4 call 0x00151C45
	X86_PUSH32(0x151CD9u); sub_00151C45(ctx, base);
	// 00151CD9 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151CD1, __imp__sub_00151CD1)

X86_FUNC(__imp__sub_00151CDA) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	goto loc_00151CDA;
loc_00151C86:
	// 00151C86 cmp esi, [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C89 jz 0x00151CEF
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00151CEF; }
	// 00151C8B cmp esi, 0xFFFFFFFF
	{ uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C8E jle 0x00151C95
	if ((int32_t)ca <= (int32_t)cb) { goto loc_00151C95; }
	// 00151C90 cmp esi, [edi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4u); uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151C93 jl 0x00151C9A
	if ((int32_t)ca < (int32_t)cb) { goto loc_00151C9A; }
loc_00151C95:
	// 00151C95 call 0x0002DC21
	X86_PUSH32(0x151C9Au); sub_0002DC21(ctx, base);
loc_00151C9A:
	// 00151C9A mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 00151C9C shl eax, 0x03
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t c = (uint32_t)(0x3u) & 31; if (c) { uint32_t r = (uint32_t)((uint32_t)a << c); cf = c <= 32 ? ((uint32_t)a >> (32 - c)) & 1 : 0; of = ((uint32_t)(r >> 31) & 1) ^ cf; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); ctx.eax = (uint32_t)(r); } }
	// 00151C9F mov ecx, [edi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151CA2 add ecx, eax
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151CA4 mov esi, [ecx]
	{ uint32_t ea = (uint32_t)(ctx.ecx); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00151CA6 mov [ebp-0x20], esi
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE0u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00151CA9 mov dword ptr [ebp-0x04], 0x01
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(0x1u); }
	// 00151CB0 cmp dword ptr [ecx+0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151CB4 jz 0x00151CCB
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00151CCB; }
	// 00151CB6 mov [ebx+0x08], esi
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00151CB9 push 0x103
	{ uint32_t v = (uint32_t)(0x103u); X86_PUSH32(v); }
	// 00151CBE push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00151CBF mov ecx, [edi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151CC2 push [ecx+eax*1+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + ctx.eax + 0x4u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151CC6 call 0x00152460
	X86_PUSH32(0x151CCBu); sub_00152460(ctx, base);
loc_00151CCB:
	// 00151CCB and dword ptr [ebp-0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151CCF jmp 0x00151CEA
	goto loc_00151CEA;
loc_00151CDA:
	// 00151CDA mov esp, [ebp-0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); ctx.esp = (uint32_t)(X86_MEM32(ea)); }
	// 00151CDD and dword ptr [ebp-0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151CE1 mov edi, [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00151CE4 mov ebx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00151CE7 mov esi, [ebp-0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE0u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
loc_00151CEA:
	// 00151CEA mov [ebp-0x1C], esi
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00151CED jmp 0x00151C86
	X86_BARRIER();
	goto loc_00151C86;
loc_00151CEF:
	// 00151CEF or dword ptr [ebp-0x04], 0xFFFFFFFF
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a | b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151CF3 call 0x00151D11
	X86_PUSH32(0x151CF8u); sub_00151D11(ctx, base);
	// 00151CF8 cmp esi, [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151CFB jz 0x00151D02
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00151D02; }
	// 00151CFD call 0x0002DC21
	X86_PUSH32(0x151D02u); sub_0002DC21(ctx, base);
loc_00151D02:
	// 00151D02 mov [ebx+0x08], esi
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00151D05 call 0x00028997
	X86_PUSH32(0x151D0Au); sub_00028997(ctx, base);
	// 00151D0A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151CDA, __imp__sub_00151CDA)

X86_FUNC(__imp__sub_00151D0B) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151D0B mov ebx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00151D0E mov esi, [ebp-0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	{ X86_SAVE_FLAGS(); sub_00151D11(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00151D0B, __imp__sub_00151D0B)

X86_FUNC(__imp__sub_00151D11) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151D11 call 0x0002D904
	X86_PUSH32(0x151D16u); sub_0002D904(ctx, base);
	// 00151D16 cmp dword ptr [eax+0x7C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x7Cu); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151D1A jle 0x00151D26
	if ((int32_t)ca <= (int32_t)cb) { goto loc_00151D26; }
	// 00151D1C call 0x0002D904
	X86_PUSH32(0x151D21u); sub_0002D904(ctx, base);
	// 00151D21 add eax, 0x7C
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x7Cu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151D24 dec [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); uint32_t a = (uint32_t)(X86_MEM32(ea));  uint32_t r = (uint32_t)(a - 1); X86_MEM32(ea) = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00151D26:
	// 00151D26 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151D11, __imp__sub_00151D11)

X86_FUNC(__imp__sub_00151D27) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151D27 push 0x08
	{ uint32_t v = (uint32_t)(0x8u); X86_PUSH32(v); }
	// 00151D29 push 0x21B420
	{ uint32_t v = (uint32_t)(0x21B420u); X86_PUSH32(v); }
	// 00151D2E call 0x0002895C
	X86_PUSH32(0x151D33u); sub_0002895C(ctx, base);
	// 00151D33 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151D36 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151D38 jz 0x00151D55
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00151D55; }
	// 00151D3A mov ecx, [eax+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x1Cu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151D3D mov ecx, [ecx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151D40 test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151D42 jz 0x00151D55
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00151D55; }
	// 00151D44 and dword ptr [ebp-0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151D48 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 00151D49 push [eax+0x18]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151D4C call 0x0015174E
	X86_PUSH32(0x151D51u); sub_0015174E(ctx, base);
	// 00151D51 or dword ptr [ebp-0x04], 0xFFFFFFFF
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a | b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00151D55:
	// 00151D55 call 0x00028997
	X86_PUSH32(0x151D5Au); sub_00028997(ctx, base);
	// 00151D5A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151D27, __imp__sub_00151D27)

X86_FUNC(__imp__sub_00151D5B) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151D5B xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151D5D cmp [ebp+0x0C], al
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint8_t a = (uint8_t)(X86_MEM8(ea)), b = (uint8_t)(((uint8_t)ctx.eax)); uint8_t r = (uint8_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 7) & 1; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151D60 setnz al
	{ ctx.eax = (ctx.eax & 0xFFFFFF00u) | (uint8_t)(((uint8_t)ca != (uint8_t)cb) ? 1u : 0u); }
	// 00151D63 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151D5B, __imp__sub_00151D5B)

X86_FUNC(__imp__sub_00151D64) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151D64 mov esp, [ebp-0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); ctx.esp = (uint32_t)(X86_MEM32(ea)); }
	// 00151D67 jmp 0x0002DBE5
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_0002DBE5(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00151D64, __imp__sub_00151D64)

X86_FUNC(__imp__sub_00151D6C) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151D6C mov edx, [ecx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00151D6F push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00151D70 mov esi, eax
	{ ctx.esi = (uint32_t)(ctx.eax); }
	// 00151D72 mov eax, [ecx]
	{ uint32_t ea = (uint32_t)(ctx.ecx); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151D74 add eax, esi
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151D76 test edx, edx
	{ uint32_t a = (uint32_t)(ctx.edx), b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151D78 jl 0x00151D87
	if (((int32_t)(ca & cb)) < 0) { goto loc_00151D87; }
	// 00151D7A mov ecx, [ecx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151D7D mov esi, [edx+esi*1]
	{ uint32_t ea = (uint32_t)(ctx.edx + ctx.esi); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00151D80 mov ecx, [esi+ecx*1]
	{ uint32_t ea = (uint32_t)(ctx.esi + ctx.ecx); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151D83 add ecx, edx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151D85 add eax, ecx
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00151D87:
	// 00151D87 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00151D88 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151D6C, __imp__sub_00151D6C)

X86_FUNC(__imp__sub_00151D89) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151D89 push 0x40
	{ uint32_t v = (uint32_t)(0x40u); X86_PUSH32(v); }
	// 00151D8B push 0x21B430
	{ uint32_t v = (uint32_t)(0x21B430u); X86_PUSH32(v); }
	// 00151D90 call 0x0002895C
	X86_PUSH32(0x151D95u); sub_0002895C(ctx, base);
	// 00151D95 mov ebx, ecx
	{ ctx.ebx = (uint32_t)(ctx.ecx); }
	// 00151D97 mov edi, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00151D9A mov esi, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00151D9D mov [ebp-0x1C], ebx
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
	// 00151DA0 and dword ptr [ebp-0x20], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE0u); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151DA4 mov eax, [edi-0x04]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0xFFFFFFFCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151DA7 mov [ebp-0x24], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFDCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151DAA push [esi+0x18]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151DAD lea eax, [ebp-0x2C]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFD4u));
	// 00151DB0 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00151DB1 call 0x001518EC
	X86_PUSH32(0x151DB6u); sub_001518EC(ctx, base);
	// 00151DB6 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151DB7 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151DB8 mov [ebp-0x30], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151DBB call 0x0002D904
	X86_PUSH32(0x151DC0u); sub_0002D904(ctx, base);
	// 00151DC0 mov eax, [eax+0x74]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x74u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151DC3 mov [ebp-0x34], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFCCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151DC6 call 0x0002D904
	X86_PUSH32(0x151DCBu); sub_0002D904(ctx, base);
	// 00151DCB mov eax, [eax+0x78]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x78u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151DCE mov [ebp-0x38], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFC8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151DD1 call 0x0002D904
	X86_PUSH32(0x151DD6u); sub_0002D904(ctx, base);
	// 00151DD6 mov [eax+0x74], esi
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x74u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00151DD9 call 0x0002D904
	X86_PUSH32(0x151DDEu); sub_0002D904(ctx, base);
	// 00151DDE mov ecx, [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151DE1 mov [eax+0x78], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x78u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151DE4 and dword ptr [ebp-0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151DE8 mov dword ptr [ebp-0x04], 0x01
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(0x1u); }
	// 00151DEF push [ebp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x1Cu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151DF2 push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151DF5 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00151DF6 push [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151DF9 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00151DFA call 0x00151981
	X86_PUSH32(0x151DFFu); sub_00151981(ctx, base);
	// 00151DFF add esp, 0x14
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151E02 mov [ebp-0x1C], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151E05 and dword ptr [ebp-0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151E09 jmp 0x00151EB1
	goto loc_00151EB1;
loc_00151EB1:
	// 00151EB1 or dword ptr [ebp-0x04], 0xFFFFFFFF
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a | b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151EB5 call 0x00151ECC
	X86_PUSH32(0x151EBAu); sub_00151ECC(ctx, base);
	// 00151EBA mov eax, [ebp-0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151EBD call 0x00028997
	X86_PUSH32(0x151EC2u); sub_00028997(ctx, base);
	// 00151EC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151D89, __imp__sub_00151D89)

X86_FUNC(__imp__sub_00151E0E) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151E0E mov eax, [ebp-0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151E11 mov eax, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151E13 mov [ebp-0x3C], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFC4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151E16 mov eax, [ebp-0x3C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFC4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151E19 cmp dword ptr [eax], 0xE06D7363
	{ uint32_t ea = (uint32_t)(ctx.eax); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0xE06D7363u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151E1F jnz 0x00151E46
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00151E46; }
	// 00151E21 mov eax, [ebp-0x3C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFC4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151E24 cmp dword ptr [eax+0x10], 0x03
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x3u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151E28 jnz 0x00151E46
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00151E46; }
	// 00151E2A mov eax, [ebp-0x3C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFC4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151E2D cmp dword ptr [eax+0x14], 0x19930520
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x19930520u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151E34 jnz 0x00151E46
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00151E46; }
	// 00151E36 mov eax, [ebp-0x3C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFC4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151E39 cmp dword ptr [eax+0x1C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x1Cu); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151E3D mov dword ptr [ebp-0x40], 0x01
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFC0u); X86_MEM32(ea) = (uint32_t)(0x1u); }
	// 00151E44 jz 0x00151E4D
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00151E4D; }
loc_00151E46:
	// 00151E46 mov dword ptr [ebp-0x40], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFC0u); X86_MEM32(ea) = (uint32_t)(0x0u); }
loc_00151E4D:
	// 00151E4D mov eax, [ebp-0x40]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFC0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151E50 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151E0E, __imp__sub_00151E0E)

X86_FUNC(__imp__sub_00151E51) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151E51 mov esp, [ebp-0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); ctx.esp = (uint32_t)(X86_MEM32(ea)); }
	// 00151E54 mov ecx, [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151E57 mov eax, [ecx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151E5A mov [ebp-0x44], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFBCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151E5D mov edi, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00151E60 mov eax, [edi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151E63 mov [ebp-0x48], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFB8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151E66 mov edx, [ecx+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x10u); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00151E69 mov [ebp-0x4C], edx
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFB4u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00151E6C xor edx, edx
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a ^ b); ctx.edx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00151E6E:
	// 00151E6E mov [ebp-0x50], edx
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFB0u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00151E71 cmp edx, [ecx+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0xCu); uint32_t a = (uint32_t)(ctx.edx), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151E74 jnb 0x00151E9A
	if ((uint32_t)ca >= (uint32_t)cb) { goto loc_00151E9A; }
	// 00151E76 lea esi, [edx+edx*4]
	ctx.esi = (uint32_t)((uint32_t)(ctx.edx + ctx.edx * 4u));
	// 00151E79 mov ebx, [ebp-0x4C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFB4u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00151E7C lea esi, [ebx+esi*4]
	ctx.esi = (uint32_t)((uint32_t)(ctx.ebx + ctx.esi * 4u));
	// 00151E7F mov ebx, [esi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00151E82 cmp eax, ebx
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.ebx); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151E84 jle 0x00151EC3
	if ((int32_t)ca <= (int32_t)cb) { goto loc_00151EC3; }
	// 00151E86 cmp eax, [esi+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151E89 jnle 0x00151EC3
	if ((int32_t)ca > (int32_t)cb) { goto loc_00151EC3; }
	// 00151E8B lea eax, [ebx+0x01]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebx + 0x1u));
	// 00151E8E mov [ebp-0x48], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFB8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151E91 mov edx, [ebp-0x44]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFBCu); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00151E94 mov eax, [edx+eax*8]
	{ uint32_t ea = (uint32_t)(ctx.edx + ctx.eax * 8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151E97 mov [ebp-0x48], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFB8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
loc_00151E9A:
	// 00151E9A push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00151E9B push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 00151E9C xor esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a ^ b); ctx.esi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151E9E push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00151E9F push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00151EA0 call 0x00151C60
	X86_PUSH32(0x151EA5u); sub_00151C60(ctx, base);
	// 00151EA5 add esp, 0x10
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151EA8 mov [ebp-0x1C], esi
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00151EAB mov [ebp-0x04], esi
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00151EAE mov esi, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00151EB1 or dword ptr [ebp-0x04], 0xFFFFFFFF
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a | b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151EB5 call 0x00151ECC
	X86_PUSH32(0x151EBAu); sub_00151ECC(ctx, base);
	// 00151EBA mov eax, [ebp-0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151EBD call 0x00028997
	X86_PUSH32(0x151EC2u); sub_00028997(ctx, base);
	// 00151EC2 ret
	ctx.esp += 4; return;
loc_00151EC3:
	// 00151EC3 inc edx
	{ uint32_t a = (uint32_t)(ctx.edx);  uint32_t r = (uint32_t)(a + 1); ctx.edx = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151EC4 jmp 0x00151E6E
	X86_BARRIER();
	goto loc_00151E6E;
}
X86_WEAK_FUNC(sub_00151E51, __imp__sub_00151E51)

X86_FUNC(__imp__sub_00151EC6) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151EC6 mov edi, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00151EC9 mov esi, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	{ X86_SAVE_FLAGS(); sub_00151ECC(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00151EC6, __imp__sub_00151EC6)

X86_FUNC(__imp__sub_00151ECC) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151ECC mov eax, [ebp-0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFDCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151ECF mov [edi-0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.edi + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151ED2 push [ebp-0x30]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD0u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151ED5 call 0x00151935
	X86_PUSH32(0x151EDAu); sub_00151935(ctx, base);
	// 00151EDA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151EDB call 0x0002D904
	X86_PUSH32(0x151EE0u); sub_0002D904(ctx, base);
	// 00151EE0 mov ecx, [ebp-0x34]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFCCu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151EE3 mov [eax+0x74], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x74u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151EE6 call 0x0002D904
	X86_PUSH32(0x151EEBu); sub_0002D904(ctx, base);
	// 00151EEB mov ecx, [ebp-0x38]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFC8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151EEE mov [eax+0x78], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x78u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00151EF1 cmp dword ptr [esi], 0xE06D7363
	{ uint32_t ea = (uint32_t)(ctx.esi); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0xE06D7363u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151EF7 jnz 0x00151F2F
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00151F2F; }
	// 00151EF9 cmp dword ptr [esi+0x10], 0x03
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x10u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x3u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151EFD jnz 0x00151F2F
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00151F2F; }
	// 00151EFF cmp dword ptr [esi+0x14], 0x19930520
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x14u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x19930520u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151F06 jnz 0x00151F2F
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00151F2F; }
	// 00151F08 cmp dword ptr [ebp-0x20], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE0u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151F0C jnz 0x00151F2F
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00151F2F; }
	// 00151F0E cmp dword ptr [ebp-0x1C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151F12 jz 0x00151F2F
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00151F2F; }
	// 00151F14 push [esi+0x18]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151F17 call 0x00151914
	X86_PUSH32(0x151F1Cu); sub_00151914(ctx, base);
	// 00151F1C pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151F1D test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151F1F jz 0x00151F2F
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00151F2F; }
	// 00151F21 call 0x00028DDA
	X86_PUSH32(0x151F26u); sub_00028DDA(ctx, base);
	// 00151F26 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00151F27 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00151F28 call 0x00151D27
	X86_PUSH32(0x151F2Du); sub_00151D27(ctx, base);
	// 00151F2D pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151F2E pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
loc_00151F2F:
	// 00151F2F ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151ECC, __imp__sub_00151ECC)

X86_FUNC(__imp__sub_00151F30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00151F30 push 0x08
	{ uint32_t v = (uint32_t)(0x8u); X86_PUSH32(v); }
	// 00151F32 push 0x21B448
	{ uint32_t v = (uint32_t)(0x21B448u); X86_PUSH32(v); }
	// 00151F37 call 0x0002895C
	X86_PUSH32(0x151F3Cu); sub_0002895C(ctx, base);
	// 00151F3C mov esi, ecx
	{ ctx.esi = (uint32_t)(ctx.ecx); }
	// 00151F3E mov eax, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151F41 mov edi, edx
	{ ctx.edi = (uint32_t)(ctx.edx); }
	// 00151F43 mov ebx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00151F46 mov ecx, [eax+0x04]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151F49 test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151F4B jz 0x0015209A
	if (((uint32_t)(ca & cb)) == 0) { goto loc_0015209A; }
	// 00151F51 cmp byte ptr [ecx+0x08], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); uint8_t a = (uint8_t)(X86_MEM8(ea)), b = (uint8_t)(0x0u); uint8_t r = (uint8_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 7) & 1; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151F55 jz 0x0015209A
	if ((uint8_t)ca == (uint8_t)cb) { goto loc_0015209A; }
	// 00151F5B mov ecx, [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00151F5E test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151F60 jnz 0x00151F6C
	if (((uint32_t)(ca & cb)) != 0) { goto loc_00151F6C; }
	// 00151F62 test byte ptr [eax+0x03], 0x80
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x3u); uint8_t a = (uint8_t)(X86_MEM8(ea)), b = (uint8_t)(0xFFFFFF80u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151F66 jz 0x0015209A
	if (((uint8_t)(ca & cb)) == 0) { goto loc_0015209A; }
loc_00151F6C:
	// 00151F6C mov eax, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151F6E test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151F70 js 0x00151F76
	if (((int32_t)(ca & cb)) < 0) { goto loc_00151F76; }
	// 00151F72 lea edi, [ecx+edi*1+0x0C]
	ctx.edi = (uint32_t)((uint32_t)(ctx.ecx + ctx.edi + 0xCu));
loc_00151F76:
	// 00151F76 and dword ptr [ebp-0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151F7A push 0x01
	{ uint32_t v = (uint32_t)(0x1u); X86_PUSH32(v); }
	// 00151F7C push [ebx+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151F7F test al, 0x08
	{ uint8_t a = (uint8_t)(((uint8_t)ctx.eax)), b = (uint8_t)(0x8u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151F81 jz 0x00151FB8
	if (((uint8_t)(ca & cb)) == 0) { goto loc_00151FB8; }
	// 00151F83 call 0x001524AC
	X86_PUSH32(0x151F88u); sub_001524AC(ctx, base);
	// 00151F88 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151F89 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151F8A test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151F8C jz 0x00152091
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152091; }
	// 00151F92 push 0x01
	{ uint32_t v = (uint32_t)(0x1u); X86_PUSH32(v); }
	// 00151F94 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00151F95 call 0x001524C7
	X86_PUSH32(0x151F9Au); sub_001524C7(ctx, base);
	// 00151F9A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151F9B pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151F9C test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151F9E jz 0x00152091
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152091; }
	// 00151FA4 mov eax, [ebx+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x18u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151FA7 mov [edi], eax
	{ uint32_t ea = (uint32_t)(ctx.edi); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
loc_00151FA9:
	// 00151FA9 lea ecx, [esi+0x08]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.esi + 0x8u));
	// 00151FAC call 0x00151D6C
	X86_PUSH32(0x151FB1u); sub_00151D6C(ctx, base);
	// 00151FB1 mov [edi], eax
	{ uint32_t ea = (uint32_t)(ctx.edi); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00151FB3 jmp 0x00152096
	goto loc_00152096;
loc_00151FB8:
	// 00151FB8 test byte ptr [esi], 0x01
	{ uint32_t ea = (uint32_t)(ctx.esi); uint8_t a = (uint8_t)(X86_MEM8(ea)), b = (uint8_t)(0x1u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00151FBB jz 0x00152003
	if (((uint8_t)(ca & cb)) == 0) { goto loc_00152003; }
	// 00151FBD call 0x001524AC
	X86_PUSH32(0x151FC2u); sub_001524AC(ctx, base);
	// 00151FC2 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151FC3 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151FC4 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151FC6 jz 0x00152091
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152091; }
	// 00151FCC push 0x01
	{ uint32_t v = (uint32_t)(0x1u); X86_PUSH32(v); }
	// 00151FCE push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00151FCF call 0x001524C7
	X86_PUSH32(0x151FD4u); sub_001524C7(ctx, base);
	// 00151FD4 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151FD5 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00151FD6 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151FD8 jz 0x00152091
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152091; }
	// 00151FDE push [esi+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151FE1 push [ebx+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00151FE4 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00151FE5 call 0x000289F0
	X86_PUSH32(0x151FEAu); sub_000289F0(ctx, base);
	// 00151FEA add esp, 0x0C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151FED cmp dword ptr [esi+0x14], 0x04
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x14u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151FF1 jnz 0x00152096
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00152096; }
	// 00151FF7 mov eax, [edi]
	{ uint32_t ea = (uint32_t)(ctx.edi); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00151FF9 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00151FFB jz 0x00152096
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152096; }
	// 00152001 jmp 0x00151FA9
	X86_BARRIER();
	goto loc_00151FA9;
loc_00152003:
	// 00152003 cmp dword ptr [esi+0x18], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x18u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152007 jnz 0x0015203C
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_0015203C; }
	// 00152009 call 0x001524AC
	X86_PUSH32(0x15200Eu); sub_001524AC(ctx, base);
	// 0015200E pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015200F pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152010 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152012 jz 0x00152091
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152091; }
	// 00152014 push 0x01
	{ uint32_t v = (uint32_t)(0x1u); X86_PUSH32(v); }
	// 00152016 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00152017 call 0x001524C7
	X86_PUSH32(0x15201Cu); sub_001524C7(ctx, base);
	// 0015201C pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015201D pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015201E test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152020 jz 0x00152091
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152091; }
	// 00152022 push [esi+0x14]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152025 lea ecx, [esi+0x08]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.esi + 0x8u));
	// 00152028 mov eax, [ebx+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x18u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015202B call 0x00151D6C
	X86_PUSH32(0x152030u); sub_00151D6C(ctx, base);
	// 00152030 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00152031 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00152032 call 0x000289F0
	X86_PUSH32(0x152037u); sub_000289F0(ctx, base);
	// 00152037 add esp, 0x0C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015203A jmp 0x00152096
	goto loc_00152096;
loc_0015203C:
	// 0015203C call 0x001524AC
	X86_PUSH32(0x152041u); sub_001524AC(ctx, base);
	// 00152041 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152042 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152043 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152045 jz 0x00152091
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152091; }
	// 00152047 push 0x01
	{ uint32_t v = (uint32_t)(0x1u); X86_PUSH32(v); }
	// 00152049 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0015204A call 0x001524C7
	X86_PUSH32(0x15204Fu); sub_001524C7(ctx, base);
	// 0015204F pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152050 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152051 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152053 jz 0x00152091
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152091; }
	// 00152055 push [esi+0x18]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152058 call 0x001524E2
	X86_PUSH32(0x15205Du); sub_001524E2(ctx, base);
	// 0015205D pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015205E test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152060 jz 0x00152091
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152091; }
	// 00152062 mov eax, [ebx+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x18u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152065 lea ecx, [esi+0x08]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.esi + 0x8u));
	// 00152068 test byte ptr [esi], 0x04
	{ uint32_t ea = (uint32_t)(ctx.esi); uint8_t a = (uint8_t)(X86_MEM8(ea)), b = (uint8_t)(0x4u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0015206B jz 0x00152080
	if (((uint8_t)(ca & cb)) == 0) { goto loc_00152080; }
	// 0015206D push 0x01
	{ uint32_t v = (uint32_t)(0x1u); X86_PUSH32(v); }
	// 0015206F call 0x00151D6C
	X86_PUSH32(0x152074u); sub_00151D6C(ctx, base);
	// 00152074 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00152075 push [esi+0x18]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152078 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00152079 call 0x0015174E
	X86_PUSH32(0x15207Eu); sub_0015174E(ctx, base);
	// 0015207E jmp 0x00152096
	goto loc_00152096;
loc_00152080:
	// 00152080 call 0x00151D6C
	X86_PUSH32(0x152085u); sub_00151D6C(ctx, base);
	// 00152085 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00152086 push [esi+0x18]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152089 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 0015208A call 0x0015174E
	X86_PUSH32(0x15208Fu); sub_0015174E(ctx, base);
	// 0015208F jmp 0x00152096
	goto loc_00152096;
loc_00152091:
	// 00152091 call 0x0002DC21
	X86_PUSH32(0x152096u); sub_0002DC21(ctx, base);
loc_00152096:
	// 00152096 or dword ptr [ebp-0x04], 0xFFFFFFFF
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a | b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_0015209A:
	// 0015209A call 0x00028997
	X86_PUSH32(0x15209Fu); sub_00028997(ctx, base);
	// 0015209F ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00151F30, __imp__sub_00151F30)

X86_FUNC(__imp__sub_001520A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001520A0 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001520A2 inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001520A3 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001520A0, __imp__sub_001520A0)

X86_FUNC(__imp__sub_001520A4) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001520A4 mov esp, [ebp-0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); ctx.esp = (uint32_t)(X86_MEM32(ea)); }
	// 001520A7 jmp 0x0002DBE5
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_0002DBE5(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001520A4, __imp__sub_001520A4)

X86_FUNC(__imp__sub_001520AC) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001520AC push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 001520AD mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 001520AF test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001520B1 jz 0x001520C0
	if (((uint32_t)(ca & cb)) == 0) { goto loc_001520C0; }
	// 001520B3 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 001520B4 push [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001520B7 mov edx, esi
	{ ctx.edx = (uint32_t)(ctx.esi); }
	// 001520B9 call 0x00151F30
	X86_PUSH32(0x1520BEu); sub_00151F30(ctx, base);
	// 001520BE pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001520BF pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
loc_001520C0:
	// 001520C0 cmp dword ptr [ebp+0x1C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x1Cu); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001520C4 push [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001520C7 jnz 0x001520CC
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_001520CC; }
	// 001520C9 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001520CA jmp 0x001520CF
	goto loc_001520CF;
loc_001520CC:
	// 001520CC push [ebp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x1Cu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
loc_001520CF:
	// 001520CF call 0x00151755
	X86_PUSH32(0x1520D4u); sub_00151755(ctx, base);
	// 001520D4 push [edi]
	{ uint32_t ea = (uint32_t)(ctx.edi); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001520D6 push [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001520D9 push [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001520DC push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001520DD call 0x00151C60
	X86_PUSH32(0x1520E2u); sub_00151C60(ctx, base);
	// 001520E2 mov eax, [edi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001520E5 push 0x100
	{ uint32_t v = (uint32_t)(0x100u); X86_PUSH32(v); }
	// 001520EA push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001520ED inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001520EE push [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001520F1 mov [esi+0x08], eax
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001520F4 push [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001520F7 mov ecx, [ebx+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0xCu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001520FA push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001520FB push [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001520FE call 0x00151D89
	X86_PUSH32(0x152103u); sub_00151D89(ctx, base);
	// 00152103 add esp, 0x28
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x28u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152106 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152108 jz 0x00152111
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152111; }
	// 0015210A push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015210B push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015210C call 0x0015171E
	X86_PUSH32(0x152111u); sub_0015171E(ctx, base);
loc_00152111:
	// 00152111 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 00152112 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001520AC, __imp__sub_001520AC)

X86_FUNC(__imp__sub_00152113) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152113 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00152114 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 00152116 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 00152117 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 00152118 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00152119 mov esi, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 0015211C cmp dword ptr [esi], 0x80000003
	{ uint32_t ea = (uint32_t)(ctx.esi); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x80000003u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152122 jz 0x001521D0
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_001521D0; }
	// 00152128 call 0x0002D904
	X86_PUSH32(0x15212Du); sub_0002D904(ctx, base);
	// 0015212D cmp dword ptr [eax+0x70], 0x00
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x70u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152131 jz 0x00152152
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00152152; }
	// 00152133 push [ebp+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x24u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152136 push [ebp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x20u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152139 push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015213C push [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015213F push [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152142 push [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152145 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00152146 call 0x001519D2
	X86_PUSH32(0x15214Bu); sub_001519D2(ctx, base);
	// 0015214B add esp, 0x1C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x1Cu); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015214E test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152150 jnz 0x001521D0
	if (((uint32_t)(ca & cb)) != 0) { goto loc_001521D0; }
loc_00152152:
	// 00152152 mov esi, [ebp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x1Cu); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00152155 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00152156 lea eax, [ebp-0x08]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFF8u));
	// 00152159 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015215A lea eax, [ebp-0x04]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFFCu));
	// 0015215D push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015215E push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015215F push [ebp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x20u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152162 push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152165 call 0x00151872
	X86_PUSH32(0x15216Au); sub_00151872(ctx, base);
	// 0015216A mov edi, eax
	{ ctx.edi = (uint32_t)(ctx.eax); }
	// 0015216C mov eax, [ebp-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015216F add esp, 0x14
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152172 cmp eax, [ebp-0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF8u); uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152175 jnb 0x001521CF
	if ((uint32_t)ca >= (uint32_t)cb) { goto loc_001521CF; }
	// 00152177 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
loc_00152178:
	// 00152178 cmp esi, [edi]
	{ uint32_t ea = (uint32_t)(ctx.edi); uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015217A jl 0x001521C0
	if ((int32_t)ca < (int32_t)cb) { goto loc_001521C0; }
	// 0015217C cmp esi, [edi+0x04]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x4u); uint32_t a = (uint32_t)(ctx.esi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015217F jnle 0x001521C0
	if ((int32_t)ca > (int32_t)cb) { goto loc_001521C0; }
	// 00152181 mov eax, [edi+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152184 mov ecx, [edi+0x10]
	{ uint32_t ea = (uint32_t)(ctx.edi + 0x10u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152187 shl eax, 0x04
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t c = (uint32_t)(0x4u) & 31; if (c) { uint32_t r = (uint32_t)((uint32_t)a << c); cf = c <= 32 ? ((uint32_t)a >> (32 - c)) & 1 : 0; of = ((uint32_t)(r >> 31) & 1) ^ cf; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); ctx.eax = (uint32_t)(r); } }
	// 0015218A add eax, ecx
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015218C mov ecx, [eax-0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFF4u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015218F test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152191 jz 0x00152199
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152199; }
	// 00152193 cmp byte ptr [ecx+0x08], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); uint8_t a = (uint8_t)(X86_MEM8(ea)), b = (uint8_t)(0x0u); uint8_t r = (uint8_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 7) & 1; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00152197 jnz 0x001521C0
	if ((uint8_t)ca != (uint8_t)cb) { goto loc_001521C0; }
loc_00152199:
	// 00152199 mov esi, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 0015219C push 0x01
	{ uint32_t v = (uint32_t)(0x1u); X86_PUSH32(v); }
	// 0015219E push [ebp+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x24u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001521A1 lea ebx, [eax-0x10]
	ctx.ebx = (uint32_t)((uint32_t)(ctx.eax + 0xFFFFFFF0u));
	// 001521A4 push [ebp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x20u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001521A7 xor ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a ^ b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001521A9 push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001521AC push [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001521AF push [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001521B2 push [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001521B5 call 0x001520AC
	X86_PUSH32(0x1521BAu); sub_001520AC(ctx, base);
	// 001521BA mov esi, [ebp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x1Cu); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 001521BD add esp, 0x1C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x1Cu); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_001521C0:
	// 001521C0 inc [ebp-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea));  uint32_t r = (uint32_t)(a + 1); X86_MEM32(ea) = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001521C3 mov eax, [ebp-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001521C6 add edi, 0x14
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a + b); ctx.edi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001521C9 cmp eax, [ebp-0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF8u); uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001521CC jb 0x00152178
	if ((uint32_t)ca < (uint32_t)cb) { X86_BARRIER(); goto loc_00152178; }
	// 001521CE pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
loc_001521CF:
	// 001521CF pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
loc_001521D0:
	// 001521D0 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001521D1 leave
	ctx.esp = ctx.ebp; ctx.ebp = X86_MEM32(ctx.esp); ctx.esp += 4;
	// 001521D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152113, __imp__sub_00152113)

X86_FUNC(__imp__sub_001521D3) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001521D3 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 001521D4 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 001521D6 sub esp, 0x2C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x2Cu); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001521D9 mov eax, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001521DC mov eax, [eax+0x08]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001521DF and byte ptr [ebp-0x1C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); uint8_t a = (uint8_t)(X86_MEM8(ea)); uint8_t b = (uint8_t)(0x0u); uint8_t r = (uint8_t)(a & b); X86_MEM8(ea) = (uint8_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 001521E3 cmp eax, 0xFFFFFFFF
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001521E6 mov [ebp-0x18], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001521E9 jl 0x001521F3
	if ((int32_t)ca < (int32_t)cb) { goto loc_001521F3; }
	// 001521EB mov ecx, [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001521EE cmp eax, [ecx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x4u); uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001521F1 jl 0x001521F8
	if ((int32_t)ca < (int32_t)cb) { goto loc_001521F8; }
loc_001521F3:
	// 001521F3 call 0x0002DC21
	X86_PUSH32(0x1521F8u); sub_0002DC21(ctx, base);
loc_001521F8:
	// 001521F8 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 001521F9 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001521FA mov esi, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 001521FD push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 001521FE mov edi, 0xE06D7363
	{ ctx.edi = (uint32_t)(0xE06D7363u); }
	// 00152203 cmp [esi], edi
	{ uint32_t ea = (uint32_t)(ctx.esi); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152205 jnz 0x0015238A
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_0015238A; }
	// 0015220B cmp dword ptr [esi+0x10], 0x03
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x10u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x3u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015220F mov ebx, 0x19930520
	{ ctx.ebx = (uint32_t)(0x19930520u); }
	// 00152214 jnz 0x00152281
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00152281; }
	// 00152216 cmp [esi+0x14], ebx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x14u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(ctx.ebx); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152219 jnz 0x00152281
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00152281; }
	// 0015221B cmp dword ptr [esi+0x1C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x1Cu); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015221F jnz 0x00152281
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00152281; }
	// 00152221 call 0x0002D904
	X86_PUSH32(0x152226u); sub_0002D904(ctx, base);
	// 00152226 cmp dword ptr [eax+0x74], 0x00
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x74u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015222A jz 0x00152382
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00152382; }
	// 00152230 call 0x0002D904
	X86_PUSH32(0x152235u); sub_0002D904(ctx, base);
	// 00152235 mov esi, [eax+0x74]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x74u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00152238 mov [ebp+0x08], esi
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 0015223B call 0x0002D904
	X86_PUSH32(0x152240u); sub_0002D904(ctx, base);
	// 00152240 mov eax, [eax+0x78]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x78u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152243 push 0x01
	{ uint32_t v = (uint32_t)(0x1u); X86_PUSH32(v); }
	// 00152245 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00152246 mov [ebp+0x10], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00152249 mov byte ptr [ebp-0x1C], 0x01
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); X86_MEM8(ea) = (uint8_t)(0x1u); }
	// 0015224D call 0x001524AC
	X86_PUSH32(0x152252u); sub_001524AC(ctx, base);
	// 00152252 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152254 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152255 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152256 jnz 0x0015225D
	if (((uint32_t)(ca & cb)) != 0) { goto loc_0015225D; }
	// 00152258 call 0x0002DC21
	X86_PUSH32(0x15225Du); sub_0002DC21(ctx, base);
loc_0015225D:
	// 0015225D cmp [esi], edi
	{ uint32_t ea = (uint32_t)(ctx.esi); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015225F jnz 0x00152387
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00152387; }
	// 00152265 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152268 cmp dword ptr [eax+0x10], 0x03
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x10u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x3u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015226C jnz 0x0015227E
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_0015227E; }
	// 0015226E cmp [eax+0x14], ebx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(ctx.ebx); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152271 jnz 0x0015227E
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_0015227E; }
	// 00152273 cmp dword ptr [eax+0x1C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x1Cu); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152277 jnz 0x0015227E
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_0015227E; }
	// 00152279 call 0x0002DC21
	X86_PUSH32(0x15227Eu); sub_0002DC21(ctx, base);
loc_0015227E:
	// 0015227E mov esi, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
loc_00152281:
	// 00152281 cmp [esi], edi
	{ uint32_t ea = (uint32_t)(ctx.esi); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152283 jnz 0x0015238A
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_0015238A; }
	// 00152289 cmp dword ptr [esi+0x10], 0x03
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x10u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x3u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015228D jnz 0x0015238A
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_0015238A; }
	// 00152293 cmp [esi+0x14], ebx
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x14u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(ctx.ebx); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152296 jnz 0x0015238A
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_0015238A; }
	// 0015229C mov edi, [ebp-0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 0015229F lea eax, [ebp-0x24]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFDCu));
	// 001522A2 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 001522A3 lea eax, [ebp-0x08]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFF8u));
	// 001522A6 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 001522A7 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 001522A8 push [ebp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x20u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001522AB push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001522AE call 0x00151872
	X86_PUSH32(0x1522B3u); sub_00151872(ctx, base);
	// 001522B3 add esp, 0x14
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001522B6 mov ebx, eax
	{ ctx.ebx = (uint32_t)(ctx.eax); }
	// 001522B8 jmp 0x00152363
	goto loc_00152363;
loc_001522BD:
	// 001522BD cmp [ebx], edi
	{ uint32_t ea = (uint32_t)(ctx.ebx); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001522BF jnle 0x0015235D
	if ((int32_t)ca > (int32_t)cb) { goto loc_0015235D; }
	// 001522C5 cmp edi, [ebx+0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x4u); uint32_t a = (uint32_t)(ctx.edi), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001522C8 jnle 0x0015235D
	if ((int32_t)ca > (int32_t)cb) { goto loc_0015235D; }
	// 001522CE mov eax, [ebx+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0x10u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001522D1 mov [ebp-0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001522D4 mov eax, [ebx+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebx + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001522D7 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001522D9 mov [ebp-0x14], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001522DC jle 0x0015235A
	if (((int32_t)(ca & cb)) <= 0) { goto loc_0015235A; }
	// 001522DE mov eax, [esi+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x1Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001522E1 mov eax, [eax+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001522E4 lea ecx, [eax+0x04]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.eax + 0x4u));
	// 001522E7 mov eax, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001522E9 mov [ebp-0x28], ecx
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001522EC mov [ebp-0x2C], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
loc_001522EF:
	// 001522EF mov eax, [ebp-0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001522F2 mov [ebp-0x0C], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001522F5 mov eax, [ebp-0x2C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001522F8 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001522FA mov [ebp-0x10], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001522FD jle 0x00152320
	if (((int32_t)(ca & cb)) <= 0) { goto loc_00152320; }
loc_001522FF:
	// 001522FF mov eax, [ebp-0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152302 push [esi+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x1Cu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152305 mov edx, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.edx = (uint32_t)(X86_MEM32(ea)); }
	// 00152307 mov edi, [ebp-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 0015230A call 0x00151BD3
	X86_PUSH32(0x15230Fu); sub_00151BD3(ctx, base);
	// 0015230F test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152311 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152312 jnz 0x0015232F
	if (((uint32_t)(ca & cb)) != 0) { goto loc_0015232F; }
	// 00152314 dec [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); uint32_t a = (uint32_t)(X86_MEM32(ea));  uint32_t r = (uint32_t)(a - 1); X86_MEM32(ea) = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152317 add dword ptr [ebp-0x0C], 0x04
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF4u); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); X86_MEM32(ea) = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015231B cmp [ebp-0x10], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015231E jnle 0x001522FF
	if ((int32_t)ca > (int32_t)cb) { X86_BARRIER(); goto loc_001522FF; }
loc_00152320:
	// 00152320 dec [ebp-0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); uint32_t a = (uint32_t)(X86_MEM32(ea));  uint32_t r = (uint32_t)(a - 1); X86_MEM32(ea) = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152323 add dword ptr [ebp-0x04], 0x10
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); X86_MEM32(ea) = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152327 cmp dword ptr [ebp-0x14], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015232B jnle 0x001522EF
	if ((int32_t)ca > (int32_t)cb) { X86_BARRIER(); goto loc_001522EF; }
	// 0015232D jmp 0x0015235A
	goto loc_0015235A;
loc_0015232F:
	// 0015232F push [ebp-0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152332 mov edi, ebx
	{ ctx.edi = (uint32_t)(ctx.ebx); }
	// 00152334 push [ebp+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x24u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152337 mov ebx, [ebp-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 0015233A push [ebp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x20u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015233D mov ecx, edx
	{ ctx.ecx = (uint32_t)(ctx.edx); }
	// 0015233F push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152342 push [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152345 push [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152348 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00152349 mov esi, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 0015234C call 0x001520AC
	X86_PUSH32(0x152351u); sub_001520AC(ctx, base);
	// 00152351 mov esi, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00152354 mov ebx, [ebp-0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE0u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00152357 add esp, 0x1C
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x1Cu); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_0015235A:
	// 0015235A mov edi, [ebp-0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
loc_0015235D:
	// 0015235D inc [ebp-0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF8u); uint32_t a = (uint32_t)(X86_MEM32(ea));  uint32_t r = (uint32_t)(a + 1); X86_MEM32(ea) = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152360 add ebx, 0x14
	{ uint32_t a = (uint32_t)(ctx.ebx); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a + b); ctx.ebx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00152363:
	// 00152363 mov eax, [ebp-0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152366 cmp eax, [ebp-0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFDCu); uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(X86_MEM32(ea)); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152369 mov [ebp-0x20], ebx
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE0u); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
	// 0015236C jb 0x001522BD
	if ((uint32_t)ca < (uint32_t)cb) { X86_BARRIER(); goto loc_001522BD; }
	// 00152372 cmp byte ptr [ebp+0x1C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x1Cu); uint8_t a = (uint8_t)(X86_MEM8(ea)), b = (uint8_t)(0x0u); uint8_t r = (uint8_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 7) & 1; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 00152376 jz 0x00152382
	if ((uint8_t)ca == (uint8_t)cb) { goto loc_00152382; }
	// 00152378 push 0x01
	{ uint32_t v = (uint32_t)(0x1u); X86_PUSH32(v); }
	// 0015237A push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015237B call 0x00151D27
	X86_PUSH32(0x152380u); sub_00151D27(ctx, base);
	// 00152380 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152381 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
loc_00152382:
	// 00152382 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00152383 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00152384 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00152385 leave
	ctx.esp = ctx.ebp; ctx.ebp = X86_MEM32(ctx.esp); ctx.esp += 4;
	// 00152386 ret
	ctx.esp += 4; return;
loc_00152387:
	// 00152387 mov esi, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
loc_0015238A:
	// 0015238A cmp byte ptr [ebp+0x1C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x1Cu); uint8_t a = (uint8_t)(X86_MEM8(ea)), b = (uint8_t)(0x0u); uint8_t r = (uint8_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 7) & 1; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 0015238E jnz 0x001523B0
	if ((uint8_t)ca != (uint8_t)cb) { goto loc_001523B0; }
	// 00152390 push [ebp+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x24u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152393 push [ebp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x20u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152396 push [ebp-0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152399 push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015239C push [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015239F push [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001523A2 push [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001523A5 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001523A6 call 0x00152113
	X86_PUSH32(0x1523ABu); sub_00152113(ctx, base);
	// 001523AB add esp, 0x20
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x20u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001523AE jmp 0x00152382
	X86_BARRIER();
	goto loc_00152382;
loc_001523B0:
	// 001523B0 jmp 0x0002DBE5
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_0002DBE5(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001521D3, __imp__sub_001521D3)

X86_FUNC(__imp__sub_001523B5) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001523B5 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 001523B6 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 001523B8 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001523B9 mov esi, [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 001523BC mov eax, [esi]
	{ uint32_t ea = (uint32_t)(ctx.esi); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001523BE push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 001523BF and eax, 0x1FFFFFFF
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x1FFFFFFFu); uint32_t r = (uint32_t)(a & b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001523C4 mov edi, 0x19930520
	{ ctx.edi = (uint32_t)(0x19930520u); }
	// 001523C9 cmp eax, edi
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001523CB jz 0x001523D2
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_001523D2; }
	// 001523CD call 0x0002DC21
	X86_PUSH32(0x1523D2u); sub_0002DC21(ctx, base);
loc_001523D2:
	// 001523D2 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001523D5 test byte ptr [eax+0x04], 0x66
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); uint8_t a = (uint8_t)(X86_MEM8(ea)), b = (uint8_t)(0x66u); uint8_t r = (uint8_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 7) & 1; pf = X86_PARITY(r); }
	// 001523D9 jz 0x001523FA
	if (((uint8_t)(ca & cb)) == 0) { goto loc_001523FA; }
	// 001523DB cmp dword ptr [esi+0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esi + 0x4u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001523DF jz 0x00152450
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00152450; }
	// 001523E1 cmp dword ptr [ebp+0x1C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x1Cu); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001523E5 jnz 0x00152450
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00152450; }
	// 001523E7 push 0xFFFFFFFF
	{ uint32_t v = (uint32_t)(0xFFFFFFFFu); X86_PUSH32(v); }
	// 001523E9 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001523EA push [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001523ED push [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001523F0 call 0x00151C60
	X86_PUSH32(0x1523F5u); sub_00151C60(ctx, base);
	// 001523F5 add esp, 0x10
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001523F8 jmp 0x00152450
	goto loc_00152450;
loc_001523FA:
	// 001523FA cmp dword ptr [esi+0x0C], 0x00
	{ uint32_t ea = (uint32_t)(ctx.esi + 0xCu); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001523FE jz 0x00152450
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00152450; }
	// 00152400 cmp dword ptr [eax], 0xE06D7363
	{ uint32_t ea = (uint32_t)(ctx.eax); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(0xE06D7363u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152406 jnz 0x00152434
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_00152434; }
	// 00152408 cmp [eax+0x14], edi
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x14u); uint32_t a = (uint32_t)(X86_MEM32(ea)), b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015240B jbe 0x00152434
	if ((uint32_t)ca <= (uint32_t)cb) { goto loc_00152434; }
	// 0015240D mov ecx, [eax+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x1Cu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152410 mov ecx, [ecx+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ecx + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152413 test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152415 jz 0x00152434
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152434; }
	// 00152417 movzx edx, byte ptr [ebp+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x24u); ctx.edx = (uint32_t)((uint8_t)(X86_MEM8(ea))); }
	// 0015241B push edx
	{ uint32_t v = (uint32_t)(ctx.edx); X86_PUSH32(v); }
	// 0015241C push [ebp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x20u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015241F push [ebp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x1Cu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152422 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00152423 push [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152426 push [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152429 push [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015242C push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 0015242D call ecx
	{ uint32_t t = ctx.ecx; X86_PUSH32(0x15242Fu); x86_icall(ctx, base, t); }
	// 0015242F add esp, 0x20
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x20u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152432 jmp 0x00152453
	goto loc_00152453;
loc_00152434:
	// 00152434 push [ebp+0x20]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x20u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152437 push [ebp+0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x1Cu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015243A push [ebp+0x24]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x24u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 0015243D push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 0015243E push [ebp+0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x14u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152441 push [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152444 push [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152447 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00152448 call 0x001521D3
	X86_PUSH32(0x15244Du); sub_001521D3(ctx, base);
	// 0015244D add esp, 0x20
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x20u); uint32_t r = (uint32_t)(a + b); ctx.esp = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00152450:
	// 00152450 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152452 inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00152453:
	// 00152453 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00152454 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00152455 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 00152456 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001523B5, __imp__sub_001523B5)

X86_FUNC(__imp__sub_00152460) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152460 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00152461 mov ebp, esp
	{ ctx.ebp = (uint32_t)(ctx.esp); }
	// 00152463 sub esp, 0x04
	{ uint32_t a = (uint32_t)(ctx.esp); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a - b); ctx.esp = (uint32_t)(r); cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152466 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00152467 push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 00152468 mov eax, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015246B add eax, 0x0C
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0xCu); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015246E mov [ebp-0x04], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00152471 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152474 push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00152475 push [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152478 mov ecx, [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015247B mov ebp, [ebp-0x04]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 0015247E call 0x00028DFD
	X86_PUSH32(0x152483u); sub_00028DFD(ctx, base);
	// 00152483 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00152484 push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00152485 call eax
	{ uint32_t t = ctx.eax; X86_PUSH32(0x152487u); x86_icall(ctx, base, t); }
	// 00152487 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00152488 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00152489 mov ebx, ebp
	{ ctx.ebx = (uint32_t)(ctx.ebp); }
	// 0015248B pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 0015248C mov ecx, [ebp+0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x10u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015248F push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00152490 mov ebp, ebx
	{ ctx.ebp = (uint32_t)(ctx.ebx); }
	// 00152492 cmp ecx, 0x100
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(0x100u); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152498 jnz 0x0015249F
	if ((uint32_t)ca != (uint32_t)cb) { goto loc_0015249F; }
	// 0015249A mov ecx, 0x02
	{ ctx.ecx = (uint32_t)(0x2u); }
loc_0015249F:
	// 0015249F push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 001524A0 call 0x00028DFD
	X86_PUSH32(0x1524A5u); sub_00028DFD(ctx, base);
	// 001524A5 pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 001524A6 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001524A7 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 001524A8 leave
	ctx.esp = ctx.ebp; ctx.ebp = X86_MEM32(ctx.esp); ctx.esp += 4;
	// 001524A9 ret 0x0C
	ctx.esp += 16; return;
}
X86_WEAK_FUNC(sub_00152460, __imp__sub_00152460)

X86_FUNC(__imp__sub_001524AC) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001524AC push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001524AD push [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001524B1 xor esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a ^ b); ctx.esi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001524B3 push [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001524B7 inc esi
	{ uint32_t a = (uint32_t)(ctx.esi);  uint32_t r = (uint32_t)(a + 1); ctx.esi = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001524B8 call 0x001524F9
	X86_PUSH32(0x1524BDu); sub_001524F9(ctx, base);
	// 001524BD test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001524BF jz 0x001524C3
	if (((uint32_t)(ca & cb)) == 0) { goto loc_001524C3; }
	// 001524C1 xor esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a ^ b); ctx.esi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_001524C3:
	// 001524C3 mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 001524C5 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001524C6 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001524AC, __imp__sub_001524AC)

X86_FUNC(__imp__sub_001524C7) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001524C7 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001524C8 push [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001524CC xor esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a ^ b); ctx.esi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001524CE push [esp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001524D2 inc esi
	{ uint32_t a = (uint32_t)(ctx.esi);  uint32_t r = (uint32_t)(a + 1); ctx.esi = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001524D3 call 0x0015255E
	X86_PUSH32(0x1524D8u); sub_0015255E(ctx, base);
	// 001524D8 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001524DA jz 0x001524DE
	if (((uint32_t)(ca & cb)) == 0) { goto loc_001524DE; }
	// 001524DC xor esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a ^ b); ctx.esi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_001524DE:
	// 001524DE mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 001524E0 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001524E1 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001524C7, __imp__sub_001524C7)

X86_FUNC(__imp__sub_001524E2) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001524E2 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 001524E3 push [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001524E7 xor esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a ^ b); ctx.esi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001524E9 inc esi
	{ uint32_t a = (uint32_t)(ctx.esi);  uint32_t r = (uint32_t)(a + 1); ctx.esi = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001524EA call 0x001525C7
	X86_PUSH32(0x1524EFu); sub_001525C7(ctx, base);
	// 001524EF test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001524F1 jz 0x001524F5
	if (((uint32_t)(ca & cb)) == 0) { goto loc_001524F5; }
	// 001524F3 xor esi, esi
	{ uint32_t a = (uint32_t)(ctx.esi); uint32_t b = (uint32_t)(ctx.esi); uint32_t r = (uint32_t)(a ^ b); ctx.esi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_001524F5:
	// 001524F5 mov eax, esi
	{ ctx.eax = (uint32_t)(ctx.esi); }
	// 001524F7 pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 001524F8 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001524E2, __imp__sub_001524E2)

X86_FUNC(__imp__sub_001524F9) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001524F9 push 0x10
	{ uint32_t v = (uint32_t)(0x10u); X86_PUSH32(v); }
	// 001524FB push 0x21B458
	{ uint32_t v = (uint32_t)(0x21B458u); X86_PUSH32(v); }
	// 00152500 call 0x0002895C
	X86_PUSH32(0x152505u); sub_0002895C(ctx, base);
	// 00152505 mov ecx, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152508 test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015250A jz 0x00152544
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152544; }
	// 0015250C mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015250F test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152511 jz 0x00152559
	if (((uint32_t)(ca & cb)) == 0) { goto loc_00152559; }
	// 00152513 lea edx, [eax+ecx*1-0x01]
	ctx.edx = (uint32_t)((uint32_t)(ctx.eax + ctx.ecx + 0xFFFFFFFFu));
	// 00152517 cmp edx, eax
	{ uint32_t a = (uint32_t)(ctx.edx), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152519 jb 0x00152559
	if ((uint32_t)ca < (uint32_t)cb) { goto loc_00152559; }
	// 0015251B and dword ptr [ebp-0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015251F mov cl, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | (uint8_t)(X86_MEM8(ea)); }
	// 00152521 mov ecx, 0xFFFFF000
	{ ctx.ecx = (uint32_t)(0xFFFFF000u); }
	// 00152526 and eax, ecx
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152528 mov [ebp-0x1C], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015252B and edx, ecx
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ctx.edx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015252D mov [ebp-0x20], edx
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE0u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
loc_00152530:
	// 00152530 cmp eax, edx
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152532 jz 0x00152540
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_00152540; }
	// 00152534 add eax, 0x1000
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x1000u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152539 mov [ebp-0x1C], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015253C mov cl, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | (uint8_t)(X86_MEM8(ea)); }
	// 0015253E jmp 0x00152530
	X86_BARRIER();
	goto loc_00152530;
loc_00152540:
	// 00152540 or dword ptr [ebp-0x04], 0xFFFFFFFF
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a | b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00152544:
	// 00152544 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_00152546:
	// 00152546 call 0x00028997
	X86_PUSH32(0x15254Bu); sub_00028997(ctx, base);
	// 0015254B ret 0x08
	ctx.esp += 12; return;
loc_00152559:
	// 00152559 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015255B inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015255C jmp 0x00152546
	X86_BARRIER();
	goto loc_00152546;
}
X86_WEAK_FUNC(sub_001524F9, __imp__sub_001524F9)

X86_FUNC(__imp__sub_0015254E) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015254E xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152550 inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152551 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015254E, __imp__sub_0015254E)

X86_FUNC(__imp__sub_00152552) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	goto loc_00152552;
loc_00152546:
	// 00152546 call 0x00028997
	X86_PUSH32(0x15254Bu); sub_00028997(ctx, base);
	// 0015254B ret 0x08
	ctx.esp += 12; return;
loc_00152552:
	// 00152552 mov esp, [ebp-0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); ctx.esp = (uint32_t)(X86_MEM32(ea)); }
	// 00152555 or dword ptr [ebp-0x04], 0xFFFFFFFF
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a | b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152559 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015255B inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015255C jmp 0x00152546
	X86_BARRIER();
	goto loc_00152546;
}
X86_WEAK_FUNC(sub_00152552, __imp__sub_00152552)

X86_FUNC(__imp__sub_0015255E) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015255E push 0x10
	{ uint32_t v = (uint32_t)(0x10u); X86_PUSH32(v); }
	// 00152560 push 0x21B468
	{ uint32_t v = (uint32_t)(0x21B468u); X86_PUSH32(v); }
	// 00152565 call 0x0002895C
	X86_PUSH32(0x15256Au); sub_0002895C(ctx, base);
	// 0015256A mov ecx, [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015256D test ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx), b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015256F jz 0x001525AD
	if (((uint32_t)(ca & cb)) == 0) { goto loc_001525AD; }
	// 00152571 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152574 test eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a & b); ca = a; cb = b; cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152576 jz 0x001525C2
	if (((uint32_t)(ca & cb)) == 0) { goto loc_001525C2; }
	// 00152578 lea edx, [eax+ecx*1-0x01]
	ctx.edx = (uint32_t)((uint32_t)(ctx.eax + ctx.ecx + 0xFFFFFFFFu));
	// 0015257C cmp edx, eax
	{ uint32_t a = (uint32_t)(ctx.edx), b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015257E jb 0x001525C2
	if ((uint32_t)ca < (uint32_t)cb) { goto loc_001525C2; }
	// 00152580 and dword ptr [ebp-0x04], 0x00
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0x0u); uint32_t r = (uint32_t)(a & b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152584 mov cl, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | (uint8_t)(X86_MEM8(ea)); }
	// 00152586 mov [eax], cl
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 00152588 mov ecx, 0xFFFFF000
	{ ctx.ecx = (uint32_t)(0xFFFFF000u); }
	// 0015258D and eax, ecx
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015258F mov [ebp-0x1C], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00152592 and edx, ecx
	{ uint32_t a = (uint32_t)(ctx.edx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a & b); ctx.edx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152594 mov [ebp-0x20], edx
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE0u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
loc_00152597:
	// 00152597 cmp eax, edx
	{ uint32_t a = (uint32_t)(ctx.eax), b = (uint32_t)(ctx.edx); uint32_t r = (uint32_t)(a - b); ca = a; cb = b; cf = a < b; of = (uint32_t)(((a ^ b) & (a ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152599 jz 0x001525A9
	if ((uint32_t)ca == (uint32_t)cb) { goto loc_001525A9; }
	// 0015259B add eax, 0x1000
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x1000u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001525A0 mov [ebp-0x1C], eax
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001525A3 mov cl, [eax]
	{ uint32_t ea = (uint32_t)(ctx.eax); ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | (uint8_t)(X86_MEM8(ea)); }
	// 001525A5 mov [eax], cl
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM8(ea) = (uint8_t)(((uint8_t)ctx.ecx)); }
	// 001525A7 jmp 0x00152597
	X86_BARRIER();
	goto loc_00152597;
loc_001525A9:
	// 001525A9 or dword ptr [ebp-0x04], 0xFFFFFFFF
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a | b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_001525AD:
	// 001525AD xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
loc_001525AF:
	// 001525AF call 0x00028997
	X86_PUSH32(0x1525B4u); sub_00028997(ctx, base);
	// 001525B4 ret 0x08
	ctx.esp += 12; return;
loc_001525C2:
	// 001525C2 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001525C4 inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001525C5 jmp 0x001525AF
	X86_BARRIER();
	goto loc_001525AF;
}
X86_WEAK_FUNC(sub_0015255E, __imp__sub_0015255E)

X86_FUNC(__imp__sub_001525B7) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001525B7 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001525B9 inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001525BA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001525B7, __imp__sub_001525B7)

X86_FUNC(__imp__sub_001525BB) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	goto loc_001525BB;
loc_001525AF:
	// 001525AF call 0x00028997
	X86_PUSH32(0x1525B4u); sub_00028997(ctx, base);
	// 001525B4 ret 0x08
	ctx.esp += 12; return;
loc_001525BB:
	// 001525BB mov esp, [ebp-0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); ctx.esp = (uint32_t)(X86_MEM32(ea)); }
	// 001525BE or dword ptr [ebp-0x04], 0xFFFFFFFF
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFFCu); uint32_t a = (uint32_t)(X86_MEM32(ea)); uint32_t b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a | b); X86_MEM32(ea) = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001525C2 xor eax, eax
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(ctx.eax); uint32_t r = (uint32_t)(a ^ b); ctx.eax = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001525C4 inc eax
	{ uint32_t a = (uint32_t)(ctx.eax);  uint32_t r = (uint32_t)(a + 1); ctx.eax = (uint32_t)(r); of = r == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001525C5 jmp 0x001525AF
	X86_BARRIER();
	goto loc_001525AF;
}
X86_WEAK_FUNC(sub_001525BB, __imp__sub_001525BB)

X86_FUNC(__imp__sub_001525C7) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001525C7 push 0x01
	{ uint32_t v = (uint32_t)(0x1u); X86_PUSH32(v); }
	// 001525C9 push [esp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.esp + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001525CD call 0x001524F9
	X86_PUSH32(0x1525D2u); sub_001524F9(ctx, base);
	// 001525D2 ret 0x04
	ctx.esp += 8; return;
}
X86_WEAK_FUNC(sub_001525C7, __imp__sub_001525C7)

X86_FUNC(__imp__sub_001525D5) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001525D5 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001525D8 jmp 0x001EC3A1
	{ X86_SAVE_FLAGS(); sub_001EC3A1(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001525D5, __imp__sub_001525D5)

X86_FUNC(__imp__sub_001525DD) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001525DD mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001525E0 add eax, 0x10
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001525E3 jmp 0x001EC2EA
	{ X86_SAVE_FLAGS(); sub_001EC2EA(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001525DD, __imp__sub_001525DD)

X86_FUNC(__imp__sub_001525E8) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001525E8 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001525EB add eax, 0x20
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x20u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001525EE jmp 0x001EC2EA
	{ X86_SAVE_FLAGS(); sub_001EC2EA(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001525E8, __imp__sub_001525E8)

X86_FUNC(__imp__sub_001525F3) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001525F3 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001525F6 add eax, 0x30
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x30u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001525F9 jmp 0x001EC2EA
	{ X86_SAVE_FLAGS(); sub_001EC2EA(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001525F3, __imp__sub_001525F3)

X86_FUNC(__imp__sub_001525FE) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001525FE mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152601 add eax, 0x40
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x40u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152604 jmp 0x001EC2EA
	{ X86_SAVE_FLAGS(); sub_001EC2EA(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001525FE, __imp__sub_001525FE)

X86_FUNC(__imp__sub_00152609) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152609 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015260C add eax, 0x50
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x50u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015260F jmp 0x001EC2EA
	{ X86_SAVE_FLAGS(); sub_001EC2EA(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152609, __imp__sub_00152609)

X86_FUNC(__imp__sub_00152614) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152614 mov eax, 0x21B524
	{ ctx.eax = (uint32_t)(0x21B524u); }
	// 00152619 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152614, __imp__sub_00152614)

X86_FUNC(__imp__sub_0015261E) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015261E mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152621 add eax, 0x08
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x8u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152624 jmp 0x001D1DD8
	{ X86_SAVE_FLAGS(); sub_001D1DD8(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015261E, __imp__sub_0015261E)

X86_FUNC(__imp__sub_00152629) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152629 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 0015262C add eax, 0x20
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x20u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015262F jmp 0x001D1DD8
	{ X86_SAVE_FLAGS(); sub_001D1DD8(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152629, __imp__sub_00152629)

X86_FUNC(__imp__sub_00152634) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152634 push 0x1EC06D
	{ uint32_t v = (uint32_t)(0x1EC06Du); X86_PUSH32(v); }
	// 00152639 push 0x11
	{ uint32_t v = (uint32_t)(0x11u); X86_PUSH32(v); }
	// 0015263B push 0x4C
	{ uint32_t v = (uint32_t)(0x4Cu); X86_PUSH32(v); }
	// 0015263D mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152640 add eax, 0x40
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x40u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152643 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00152644 call 0x00029DAE
	X86_PUSH32(0x152649u); sub_00029DAE(ctx, base);
	// 00152649 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152634, __imp__sub_00152634)

X86_FUNC(__imp__sub_0015264A) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015264A mov edi, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 0015264D add edi, 0x54C
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(0x54Cu); uint32_t r = (uint32_t)(a + b); ctx.edi = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152653 jmp 0x001EBD67
	goto loc_001EBD67;
loc_001EBD67:
	// 001EBD67 jmp 0x001EBD6C
	{ X86_SAVE_FLAGS(); sub_001EBD6C(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015264A, __imp__sub_0015264A)

X86_FUNC(__imp__sub_00152658) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152658 mov eax, 0x21B560
	{ ctx.eax = (uint32_t)(0x21B560u); }
	// 0015265D jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152658, __imp__sub_00152658)

X86_FUNC(__imp__sub_00152662) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152662 mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152665 add eax, 0x08
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x8u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152668 jmp 0x001D1DD8
	{ X86_SAVE_FLAGS(); sub_001D1DD8(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152662, __imp__sub_00152662)

X86_FUNC(__imp__sub_0015266D) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015266D mov eax, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152670 add eax, 0x20
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x20u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152673 jmp 0x001D1DD8
	{ X86_SAVE_FLAGS(); sub_001D1DD8(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015266D, __imp__sub_0015266D)

X86_FUNC(__imp__sub_00152678) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152678 mov eax, 0x21B58C
	{ ctx.eax = (uint32_t)(0x21B58Cu); }
	// 0015267D jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152678, __imp__sub_00152678)

X86_FUNC(__imp__sub_00152682) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152682 lea ecx, [ebp-0x1C]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFE4u));
	// 00152685 jmp 0x001E502B
	{ X86_SAVE_FLAGS(); sub_001E502B(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152682, __imp__sub_00152682)

X86_FUNC(__imp__sub_0015268A) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015268A mov eax, 0x21B5B0
	{ ctx.eax = (uint32_t)(0x21B5B0u); }
	// 0015268F jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015268A, __imp__sub_0015268A)

X86_FUNC(__imp__sub_00152694) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152694 lea ecx, [ebp+0x0C]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xCu));
	// 00152697 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152694, __imp__sub_00152694)

X86_FUNC(__imp__sub_0015269C) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015269C mov eax, 0x21B5D4
	{ ctx.eax = (uint32_t)(0x21B5D4u); }
	// 001526A1 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015269C, __imp__sub_0015269C)

X86_FUNC(__imp__sub_001526A6) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001526A6 lea edi, [ebp-0x18]
	ctx.edi = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFE8u));
	// 001526A9 jmp 0x001EBD67
	goto loc_001EBD67;
loc_001EBD67:
	// 001EBD67 jmp 0x001EBD6C
	{ X86_SAVE_FLAGS(); sub_001EBD6C(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001526A6, __imp__sub_001526A6)

X86_FUNC(__imp__sub_001526AE) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001526AE mov eax, 0x21B5F8
	{ ctx.eax = (uint32_t)(0x21B5F8u); }
	// 001526B3 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001526AE, __imp__sub_001526AE)

X86_FUNC(__imp__sub_001526B8) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001526B8 mov ecx, [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001526BB jmp 0x001DD186
	goto loc_001DD186;
loc_001DD186:
	// 001DD186 mov dword ptr [ecx], 0x1F8110
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8110u); }
	// 001DD18C push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 001DD18D mov ecx, 0x1EF604
	{ ctx.ecx = (uint32_t)(0x1EF604u); }
	// 001DD192 call 0x001E4DED
	X86_PUSH32(0x1DD197u); sub_001E4DED(ctx, base);
	// 001DD197 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001526B8, __imp__sub_001526B8)

X86_FUNC(__imp__sub_001526C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001526C0 mov ecx, [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001526C3 add ecx, 0x04
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001526C6 jmp 0x001E4FA3
	{ X86_SAVE_FLAGS(); sub_001E4FA3(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001526C0, __imp__sub_001526C0)

X86_FUNC(__imp__sub_001526CB) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001526CB mov ecx, [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001526CE add ecx, 0x14
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001526D1 jmp 0x001E2B91
	{ X86_SAVE_FLAGS(); sub_001E2B91(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001526CB, __imp__sub_001526CB)

X86_FUNC(__imp__sub_001526D6) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001526D6 mov ecx, [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001526D9 add ecx, 0x28
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x28u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001526DC jmp 0x001E2B91
	{ X86_SAVE_FLAGS(); sub_001E2B91(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001526D6, __imp__sub_001526D6)

X86_FUNC(__imp__sub_001526E1) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001526E1 mov ecx, [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001526E4 add ecx, 0x3C
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x3Cu); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001526E7 jmp 0x001E2B91
	{ X86_SAVE_FLAGS(); sub_001E2B91(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001526E1, __imp__sub_001526E1)

X86_FUNC(__imp__sub_001526EC) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001526EC mov eax, 0x21B63C
	{ ctx.eax = (uint32_t)(0x21B63Cu); }
	// 001526F1 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001526EC, __imp__sub_001526EC)

X86_FUNC(__imp__sub_001526F6) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001526F6 lea ecx, [ebp+0x18]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0x18u));
	// 001526F9 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001526F6, __imp__sub_001526F6)

X86_FUNC(__imp__sub_001526FE) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001526FE lea ecx, [ebp+0x10]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0x10u));
	// 00152701 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001526FE, __imp__sub_001526FE)

X86_FUNC(__imp__sub_00152706) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152706 mov eax, 0x21B668
	{ ctx.eax = (uint32_t)(0x21B668u); }
	// 0015270B jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152706, __imp__sub_00152706)

X86_FUNC(__imp__sub_00152710) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152710 mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152713 jmp 0x001DD186
	goto loc_001DD186;
loc_001DD186:
	// 001DD186 mov dword ptr [ecx], 0x1F8110
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8110u); }
	// 001DD18C push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 001DD18D mov ecx, 0x1EF604
	{ ctx.ecx = (uint32_t)(0x1EF604u); }
	// 001DD192 call 0x001E4DED
	X86_PUSH32(0x1DD197u); sub_001E4DED(ctx, base);
	// 001DD197 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152710, __imp__sub_00152710)

X86_FUNC(__imp__sub_00152718) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152718 mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015271B add ecx, 0x18
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x18u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015271E jmp 0x001DD3A5
	goto loc_001DD3A5;
loc_001DD3A5:
	// 001DD3A5 mov dword ptr [ecx], 0x1F8108
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8108u); }
	// 001DD3AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152718, __imp__sub_00152718)

X86_FUNC(__imp__sub_00152723) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152723 mov eax, 0x21B6B8
	{ ctx.eax = (uint32_t)(0x21B6B8u); }
	// 00152728 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152723, __imp__sub_00152723)

X86_FUNC(__imp__sub_0015272D) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015272D lea ecx, [ebp+0x08]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0x8u));
	// 00152730 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015272D, __imp__sub_0015272D)

X86_FUNC(__imp__sub_00152735) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152735 mov eax, 0x21B6DC
	{ ctx.eax = (uint32_t)(0x21B6DCu); }
	// 0015273A jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152735, __imp__sub_00152735)

X86_FUNC(__imp__sub_0015273F) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015273F lea edi, [ebp-0x20]
	ctx.edi = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFE0u));
	// 00152742 jmp 0x001EBD67
	goto loc_001EBD67;
loc_001EBD67:
	// 001EBD67 jmp 0x001EBD6C
	{ X86_SAVE_FLAGS(); sub_001EBD6C(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015273F, __imp__sub_0015273F)

X86_FUNC(__imp__sub_00152747) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152747 mov eax, 0x21B700
	{ ctx.eax = (uint32_t)(0x21B700u); }
	// 0015274C jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152747, __imp__sub_00152747)

X86_FUNC(__imp__sub_00152751) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152751 lea eax, [ebp-0x44]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFBCu));
	// 00152754 jmp 0x001D1DD8
	{ X86_SAVE_FLAGS(); sub_001D1DD8(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152751, __imp__sub_00152751)

X86_FUNC(__imp__sub_00152759) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152759 lea eax, [ebp-0x38]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFC8u));
	// 0015275C jmp 0x001D1DD8
	{ X86_SAVE_FLAGS(); sub_001D1DD8(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152759, __imp__sub_00152759)

X86_FUNC(__imp__sub_00152761) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152761 mov eax, 0x21B72C
	{ ctx.eax = (uint32_t)(0x21B72Cu); }
	// 00152766 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152761, __imp__sub_00152761)

X86_FUNC(__imp__sub_0015276B) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015276B lea edi, [ebp-0x14]
	ctx.edi = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFECu));
	// 0015276E jmp 0x001EBD67
	goto loc_001EBD67;
loc_001EBD67:
	// 001EBD67 jmp 0x001EBD6C
	{ X86_SAVE_FLAGS(); sub_001EBD6C(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015276B, __imp__sub_0015276B)

X86_FUNC(__imp__sub_00152773) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152773 mov eax, 0x21B750
	{ ctx.eax = (uint32_t)(0x21B750u); }
	// 00152778 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152773, __imp__sub_00152773)

X86_FUNC(__imp__sub_0015277D) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015277D lea eax, [ebp-0x1C]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFE4u));
	// 00152780 jmp 0x001D1DD8
	{ X86_SAVE_FLAGS(); sub_001D1DD8(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015277D, __imp__sub_0015277D)

X86_FUNC(__imp__sub_00152785) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152785 mov eax, 0x21B774
	{ ctx.eax = (uint32_t)(0x21B774u); }
	// 0015278A jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152785, __imp__sub_00152785)

X86_FUNC(__imp__sub_0015278F) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015278F lea eax, [ebp-0x2C]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFD4u));
	// 00152792 jmp 0x001D1DD8
	{ X86_SAVE_FLAGS(); sub_001D1DD8(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015278F, __imp__sub_0015278F)

X86_FUNC(__imp__sub_00152797) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152797 lea eax, [ebp-0x20]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFE0u));
	// 0015279A jmp 0x001D1DD8
	{ X86_SAVE_FLAGS(); sub_001D1DD8(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152797, __imp__sub_00152797)

X86_FUNC(__imp__sub_0015279F) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015279F mov eax, 0x21B7A0
	{ ctx.eax = (uint32_t)(0x21B7A0u); }
	// 001527A4 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015279F, __imp__sub_0015279F)

X86_FUNC(__imp__sub_001527A9) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001527A9 mov ecx, [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001527AC jmp 0x001E2BBA
	{ X86_SAVE_FLAGS(); sub_001E2BBA(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001527A9, __imp__sub_001527A9)

X86_FUNC(__imp__sub_001527B1) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001527B1 mov eax, 0x21B7C4
	{ ctx.eax = (uint32_t)(0x21B7C4u); }
	// 001527B6 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001527B1, __imp__sub_001527B1)

X86_FUNC(__imp__sub_001527BB) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001527BB lea ecx, [ebp-0x28]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFD8u));
	// 001527BE jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001527BB, __imp__sub_001527BB)

X86_FUNC(__imp__sub_001527C3) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001527C3 mov eax, 0x21B7E8
	{ ctx.eax = (uint32_t)(0x21B7E8u); }
	// 001527C8 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001527C3, __imp__sub_001527C3)

X86_FUNC(__imp__sub_001527CD) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001527CD push [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001527D0 call 0x001E9685
	X86_PUSH32(0x1527D5u); sub_001E9685(ctx, base);
	// 001527D5 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001527D6 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001527CD, __imp__sub_001527CD)

X86_FUNC(__imp__sub_001527D7) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001527D7 push [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001527DA call 0x001E9685
	X86_PUSH32(0x1527DFu); sub_001E9685(ctx, base);
	// 001527DF pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001527E0 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001527D7, __imp__sub_001527D7)

X86_FUNC(__imp__sub_001527E1) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001527E1 push [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001527E4 call 0x001E9685
	X86_PUSH32(0x1527E9u); sub_001E9685(ctx, base);
	// 001527E9 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001527EA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001527E1, __imp__sub_001527E1)

X86_FUNC(__imp__sub_001527EB) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001527EB push [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001527EE call 0x001E9685
	X86_PUSH32(0x1527F3u); sub_001E9685(ctx, base);
	// 001527F3 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001527F4 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001527EB, __imp__sub_001527EB)

X86_FUNC(__imp__sub_001527F5) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001527F5 mov eax, 0x21B824
	{ ctx.eax = (uint32_t)(0x21B824u); }
	// 001527FA jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001527F5, __imp__sub_001527F5)

X86_FUNC(__imp__sub_001527FF) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001527FF mov ecx, [ebp-0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152802 jmp 0x001DD186
	goto loc_001DD186;
loc_001DD186:
	// 001DD186 mov dword ptr [ecx], 0x1F8110
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8110u); }
	// 001DD18C push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 001DD18D mov ecx, 0x1EF604
	{ ctx.ecx = (uint32_t)(0x1EF604u); }
	// 001DD192 call 0x001E4DED
	X86_PUSH32(0x1DD197u); sub_001E4DED(ctx, base);
	// 001DD197 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001527FF, __imp__sub_001527FF)

X86_FUNC(__imp__sub_00152807) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152807 mov ecx, [ebp-0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015280A add ecx, 0x14
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015280D jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152807, __imp__sub_00152807)

X86_FUNC(__imp__sub_00152812) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152812 mov ecx, [ebp-0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152815 add ecx, 0x1C
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x1Cu); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152818 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152812, __imp__sub_00152812)

X86_FUNC(__imp__sub_0015281D) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015281D mov ecx, [ebp-0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152820 add ecx, 0x24
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x24u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152823 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015281D, __imp__sub_0015281D)

X86_FUNC(__imp__sub_00152828) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152828 mov eax, 0x21B860
	{ ctx.eax = (uint32_t)(0x21B860u); }
	// 0015282D jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152828, __imp__sub_00152828)

X86_FUNC(__imp__sub_00152832) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152832 lea ecx, [ebp+0x0C]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xCu));
	// 00152835 jmp 0x001DD3A5
	goto loc_001DD3A5;
loc_001DD3A5:
	// 001DD3A5 mov dword ptr [ecx], 0x1F8108
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8108u); }
	// 001DD3AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152832, __imp__sub_00152832)

X86_FUNC(__imp__sub_0015283A) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015283A lea ecx, [ebp-0x4C]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFB4u));
	// 0015283D jmp 0x001DD3A5
	goto loc_001DD3A5;
loc_001DD3A5:
	// 001DD3A5 mov dword ptr [ecx], 0x1F8108
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8108u); }
	// 001DD3AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015283A, __imp__sub_0015283A)

X86_FUNC(__imp__sub_00152842) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152842 lea ecx, [ebp-0x38]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFC8u));
	// 00152845 jmp 0x001DD3A5
	goto loc_001DD3A5;
loc_001DD3A5:
	// 001DD3A5 mov dword ptr [ecx], 0x1F8108
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8108u); }
	// 001DD3AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152842, __imp__sub_00152842)

X86_FUNC(__imp__sub_0015284A) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015284A mov eax, 0x21B894
	{ ctx.eax = (uint32_t)(0x21B894u); }
	// 0015284F jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015284A, __imp__sub_0015284A)

X86_FUNC(__imp__sub_00152854) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152854 lea ecx, [ebp-0x18]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFE8u));
	// 00152857 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152854, __imp__sub_00152854)

X86_FUNC(__imp__sub_0015285C) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015285C mov eax, 0x21B8B8
	{ ctx.eax = (uint32_t)(0x21B8B8u); }
	// 00152861 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015285C, __imp__sub_0015285C)

X86_FUNC(__imp__sub_00152866) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152866 lea ecx, [ebp+0x1C]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0x1Cu));
	// 00152869 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152866, __imp__sub_00152866)

X86_FUNC(__imp__sub_0015286E) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015286E mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152871 jmp 0x001DD186
	goto loc_001DD186;
loc_001DD186:
	// 001DD186 mov dword ptr [ecx], 0x1F8110
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8110u); }
	// 001DD18C push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 001DD18D mov ecx, 0x1EF604
	{ ctx.ecx = (uint32_t)(0x1EF604u); }
	// 001DD192 call 0x001E4DED
	X86_PUSH32(0x1DD197u); sub_001E4DED(ctx, base);
	// 001DD197 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015286E, __imp__sub_0015286E)

X86_FUNC(__imp__sub_00152876) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152876 mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152879 add ecx, 0x10
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015287C jmp 0x001E4E91
	{ X86_SAVE_FLAGS(); sub_001E4E91(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152876, __imp__sub_00152876)

X86_FUNC(__imp__sub_00152881) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152881 push [ebp+0x0C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xCu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152884 call 0x001E9685
	X86_PUSH32(0x152889u); sub_001E9685(ctx, base);
	// 00152889 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015288A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152881, __imp__sub_00152881)

X86_FUNC(__imp__sub_0015288B) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015288B mov eax, 0x21B8F4
	{ ctx.eax = (uint32_t)(0x21B8F4u); }
	// 00152890 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015288B, __imp__sub_0015288B)

X86_FUNC(__imp__sub_00152895) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152895 push [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152898 call 0x001E9685
	X86_PUSH32(0x15289Du); sub_001E9685(ctx, base);
	// 0015289D pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015289E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152895, __imp__sub_00152895)

X86_FUNC(__imp__sub_0015289F) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015289F mov eax, 0x21BB6C
	{ ctx.eax = (uint32_t)(0x21BB6Cu); }
	// 001528A4 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015289F, __imp__sub_0015289F)

X86_FUNC(__imp__sub_001528A9) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001528A9 lea ecx, [ebp+0x1C]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0x1Cu));
	// 001528AC jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001528A9, __imp__sub_001528A9)

X86_FUNC(__imp__sub_001528B1) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001528B1 mov eax, 0x21B68C
	{ ctx.eax = (uint32_t)(0x21B68Cu); }
	// 001528B6 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001528B1, __imp__sub_001528B1)

X86_FUNC(__imp__sub_001528BB) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001528BB lea ecx, [ebp-0x48]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFB8u));
	// 001528BE jmp 0x001DD3A5
	goto loc_001DD3A5;
loc_001DD3A5:
	// 001DD3A5 mov dword ptr [ecx], 0x1F8108
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8108u); }
	// 001DD3AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001528BB, __imp__sub_001528BB)

X86_FUNC(__imp__sub_001528C3) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001528C3 lea ecx, [ebp-0x1C]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFE4u));
	// 001528C6 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001528C3, __imp__sub_001528C3)

X86_FUNC(__imp__sub_001528CB) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001528CB lea ecx, [ebp-0x24]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFDCu));
	// 001528CE jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001528CB, __imp__sub_001528CB)

X86_FUNC(__imp__sub_001528D3) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001528D3 mov eax, 0x21B928
	{ ctx.eax = (uint32_t)(0x21B928u); }
	// 001528D8 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001528D3, __imp__sub_001528D3)

X86_FUNC(__imp__sub_001528DD) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001528DD lea ecx, [ebp+0x10]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0x10u));
	// 001528E0 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001528DD, __imp__sub_001528DD)

X86_FUNC(__imp__sub_001528E5) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001528E5 mov eax, 0x21B94C
	{ ctx.eax = (uint32_t)(0x21B94Cu); }
	// 001528EA jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001528E5, __imp__sub_001528E5)

X86_FUNC(__imp__sub_001528EF) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001528EF mov ecx, [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001528F2 jmp 0x001DD186
	goto loc_001DD186;
loc_001DD186:
	// 001DD186 mov dword ptr [ecx], 0x1F8110
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8110u); }
	// 001DD18C push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 001DD18D mov ecx, 0x1EF604
	{ ctx.ecx = (uint32_t)(0x1EF604u); }
	// 001DD192 call 0x001E4DED
	X86_PUSH32(0x1DD197u); sub_001E4DED(ctx, base);
	// 001DD197 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001528EF, __imp__sub_001528EF)

X86_FUNC(__imp__sub_001528F7) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001528F7 mov ecx, [ebp-0x10]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFF0u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 001528FA add ecx, 0x18
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x18u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001528FD jmp 0x001DD3A5
	goto loc_001DD3A5;
loc_001DD3A5:
	// 001DD3A5 mov dword ptr [ecx], 0x1F8108
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8108u); }
	// 001DD3AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001528F7, __imp__sub_001528F7)

X86_FUNC(__imp__sub_00152902) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152902 mov eax, 0x21B978
	{ ctx.eax = (uint32_t)(0x21B978u); }
	// 00152907 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152902, __imp__sub_00152902)

X86_FUNC(__imp__sub_0015290C) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015290C lea ecx, [ebp+0x1C]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0x1Cu));
	// 0015290F jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015290C, __imp__sub_0015290C)

X86_FUNC(__imp__sub_00152914) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152914 lea ecx, [ebp+0x14]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0x14u));
	// 00152917 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152914, __imp__sub_00152914)

X86_FUNC(__imp__sub_0015291C) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015291C lea ecx, [ebp-0x44]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFBCu));
	// 0015291F jmp 0x001E502B
	{ X86_SAVE_FLAGS(); sub_001E502B(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015291C, __imp__sub_0015291C)

X86_FUNC(__imp__sub_00152924) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152924 lea ecx, [ebp-0x48]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFB8u));
	// 00152927 jmp 0x001DD3A5
	goto loc_001DD3A5;
loc_001DD3A5:
	// 001DD3A5 mov dword ptr [ecx], 0x1F8108
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8108u); }
	// 001DD3AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152924, __imp__sub_00152924)

X86_FUNC(__imp__sub_0015292C) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015292C mov eax, 0x21B9B4
	{ ctx.eax = (uint32_t)(0x21B9B4u); }
	// 00152931 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015292C, __imp__sub_0015292C)

X86_FUNC(__imp__sub_00152936) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152936 lea ecx, [ebp-0x24]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFDCu));
	// 00152939 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152936, __imp__sub_00152936)

X86_FUNC(__imp__sub_0015293E) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015293E mov eax, 0x21B9D8
	{ ctx.eax = (uint32_t)(0x21B9D8u); }
	// 00152943 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015293E, __imp__sub_0015293E)

X86_FUNC(__imp__sub_00152948) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152948 lea ecx, [ebp-0x30]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFD0u));
	// 0015294B jmp 0x001DD3A5
	goto loc_001DD3A5;
loc_001DD3A5:
	// 001DD3A5 mov dword ptr [ecx], 0x1F8108
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8108u); }
	// 001DD3AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152948, __imp__sub_00152948)

X86_FUNC(__imp__sub_00152950) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152950 mov eax, 0x21B9FC
	{ ctx.eax = (uint32_t)(0x21B9FCu); }
	// 00152955 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152950, __imp__sub_00152950)

X86_FUNC(__imp__sub_0015295A) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015295A mov ecx, [ebp-0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 0015295D jmp 0x001DD186
	goto loc_001DD186;
loc_001DD186:
	// 001DD186 mov dword ptr [ecx], 0x1F8110
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8110u); }
	// 001DD18C push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 001DD18D mov ecx, 0x1EF604
	{ ctx.ecx = (uint32_t)(0x1EF604u); }
	// 001DD192 call 0x001E4DED
	X86_PUSH32(0x1DD197u); sub_001E4DED(ctx, base);
	// 001DD197 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015295A, __imp__sub_0015295A)

X86_FUNC(__imp__sub_00152962) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152962 mov ecx, [ebp-0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152965 add ecx, 0x10
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152968 jmp 0x001E4E91
	{ X86_SAVE_FLAGS(); sub_001E4E91(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152962, __imp__sub_00152962)

X86_FUNC(__imp__sub_0015296D) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015296D mov eax, 0x21BA28
	{ ctx.eax = (uint32_t)(0x21BA28u); }
	// 00152972 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_0015296D, __imp__sub_0015296D)

X86_FUNC(__imp__sub_00152977) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152977 lea ecx, [ebp+0x1C]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0x1Cu));
	// 0015297A jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152977, __imp__sub_00152977)

X86_FUNC(__imp__sub_0015297F) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 0015297F lea ecx, [ebp+0x14]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0x14u));
	// 00152982 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_0015297F, __imp__sub_0015297F)

X86_FUNC(__imp__sub_00152987) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152987 mov eax, 0x21BA54
	{ ctx.eax = (uint32_t)(0x21BA54u); }
	// 0015298C jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152987, __imp__sub_00152987)

X86_FUNC(__imp__sub_00152991) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152991 lea eax, [ebp-0x28]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFD8u));
	// 00152994 jmp 0x001D1DD8
	{ X86_SAVE_FLAGS(); sub_001D1DD8(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152991, __imp__sub_00152991)

X86_FUNC(__imp__sub_00152999) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152999 lea eax, [ebp-0x34]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFCCu));
	// 0015299C jmp 0x001D1DD8
	{ X86_SAVE_FLAGS(); sub_001D1DD8(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152999, __imp__sub_00152999)

X86_FUNC(__imp__sub_001529A1) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001529A1 mov eax, 0x21BA80
	{ ctx.eax = (uint32_t)(0x21BA80u); }
	// 001529A6 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001529A1, __imp__sub_001529A1)

X86_FUNC(__imp__sub_001529AB) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001529AB lea eax, [ebp-0x18]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFE8u));
	// 001529AE jmp 0x001D1DD8
	{ X86_SAVE_FLAGS(); sub_001D1DD8(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001529AB, __imp__sub_001529AB)

X86_FUNC(__imp__sub_001529B3) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001529B3 mov eax, 0x21BAA4
	{ ctx.eax = (uint32_t)(0x21BAA4u); }
	// 001529B8 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001529B3, __imp__sub_001529B3)

X86_FUNC(__imp__sub_001529BD) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001529BD lea ecx, [ebp+0x18]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0x18u));
	// 001529C0 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001529BD, __imp__sub_001529BD)

X86_FUNC(__imp__sub_001529C5) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001529C5 lea ecx, [ebp-0x14]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFECu));
	// 001529C8 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001529C5, __imp__sub_001529C5)

X86_FUNC(__imp__sub_001529CD) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001529CD mov eax, 0x21BAD0
	{ ctx.eax = (uint32_t)(0x21BAD0u); }
	// 001529D2 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001529CD, __imp__sub_001529CD)

X86_FUNC(__imp__sub_001529D7) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001529D7 lea ecx, [ebp-0x2C]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFD4u));
	// 001529DA jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001529D7, __imp__sub_001529D7)

X86_FUNC(__imp__sub_001529DF) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001529DF mov eax, 0x21BAF4
	{ ctx.eax = (uint32_t)(0x21BAF4u); }
	// 001529E4 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_001529DF, __imp__sub_001529DF)

X86_FUNC(__imp__sub_001529E9) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001529E9 push [ebp-0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001529EC call 0x001E9685
	X86_PUSH32(0x1529F1u); sub_001E9685(ctx, base);
	// 001529F1 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001529F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001529E9, __imp__sub_001529E9)

X86_FUNC(__imp__sub_001529F3) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001529F3 push [ebp-0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 001529F6 call 0x001E9685
	X86_PUSH32(0x1529FBu); sub_001E9685(ctx, base);
	// 001529FB pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001529FC ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001529F3, __imp__sub_001529F3)

X86_FUNC(__imp__sub_001529FD) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001529FD push [ebp-0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152A00 call 0x001E9685
	X86_PUSH32(0x152A05u); sub_001E9685(ctx, base);
	// 00152A05 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152A06 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001529FD, __imp__sub_001529FD)

X86_FUNC(__imp__sub_00152A07) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A07 push [ebp-0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152A0A call 0x001E9685
	X86_PUSH32(0x152A0Fu); sub_001E9685(ctx, base);
	// 00152A0F pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152A10 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152A07, __imp__sub_00152A07)

X86_FUNC(__imp__sub_00152A11) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A11 push [ebp-0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152A14 call 0x001E9685
	X86_PUSH32(0x152A19u); sub_001E9685(ctx, base);
	// 00152A19 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152A1A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152A11, __imp__sub_00152A11)

X86_FUNC(__imp__sub_00152A1B) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A1B push [ebp-0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152A1E call 0x001E9685
	X86_PUSH32(0x152A23u); sub_001E9685(ctx, base);
	// 00152A23 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152A24 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152A1B, __imp__sub_00152A1B)

X86_FUNC(__imp__sub_00152A25) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A25 push [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152A28 call 0x001E9685
	X86_PUSH32(0x152A2Du); sub_001E9685(ctx, base);
	// 00152A2D pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152A2E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152A25, __imp__sub_00152A25)

X86_FUNC(__imp__sub_00152A2F) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A2F mov eax, 0x21BB48
	{ ctx.eax = (uint32_t)(0x21BB48u); }
	// 00152A34 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152A2F, __imp__sub_00152A2F)

X86_FUNC(__imp__sub_00152A39) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A39 lea ecx, [ebp-0xA0]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFF60u));
	// 00152A3F jmp 0x001DD3A5
	goto loc_001DD3A5;
loc_001DD3A5:
	// 001DD3A5 mov dword ptr [ecx], 0x1F8108
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8108u); }
	// 001DD3AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152A39, __imp__sub_00152A39)

X86_FUNC(__imp__sub_00152A44) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A44 lea ecx, [ebp-0xC8]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFF38u));
	// 00152A4A jmp 0x001DD3A5
	goto loc_001DD3A5;
loc_001DD3A5:
	// 001DD3A5 mov dword ptr [ecx], 0x1F8108
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8108u); }
	// 001DD3AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152A44, __imp__sub_00152A44)

X86_FUNC(__imp__sub_00152A4F) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A4F lea ecx, [ebp-0x44]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFBCu));
	// 00152A52 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152A4F, __imp__sub_00152A4F)

X86_FUNC(__imp__sub_00152A57) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A57 lea ecx, [ebp-0x3C]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFC4u));
	// 00152A5A jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152A57, __imp__sub_00152A57)

X86_FUNC(__imp__sub_00152A5F) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A5F lea ecx, [ebp-0x50]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFB0u));
	// 00152A62 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152A5F, __imp__sub_00152A5F)

X86_FUNC(__imp__sub_00152A67) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A67 lea ecx, [ebp-0x64]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFF9Cu));
	// 00152A6A jmp 0x001DD3A5
	goto loc_001DD3A5;
loc_001DD3A5:
	// 001DD3A5 mov dword ptr [ecx], 0x1F8108
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8108u); }
	// 001DD3AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152A67, __imp__sub_00152A67)

X86_FUNC(__imp__sub_00152A6F) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A6F lea ecx, [ebp-0x50]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFB0u));
	// 00152A72 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152A6F, __imp__sub_00152A6F)

X86_FUNC(__imp__sub_00152A77) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A77 lea ecx, [ebp-0x28]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFD8u));
	// 00152A7A jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152A77, __imp__sub_00152A77)

X86_FUNC(__imp__sub_00152A7F) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A7F lea ecx, [ebp-0x64]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFF9Cu));
	// 00152A82 jmp 0x001DD3A5
	goto loc_001DD3A5;
loc_001DD3A5:
	// 001DD3A5 mov dword ptr [ecx], 0x1F8108
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8108u); }
	// 001DD3AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152A7F, __imp__sub_00152A7F)

X86_FUNC(__imp__sub_00152A87) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A87 mov eax, 0x21BBD0
	{ ctx.eax = (uint32_t)(0x21BBD0u); }
	// 00152A8C jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152A87, __imp__sub_00152A87)

X86_FUNC(__imp__sub_00152A91) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A91 lea ecx, [ebp+0x14]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0x14u));
	// 00152A94 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152A91, __imp__sub_00152A91)

X86_FUNC(__imp__sub_00152A99) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152A99 mov eax, 0x21BBF4
	{ ctx.eax = (uint32_t)(0x21BBF4u); }
	// 00152A9E jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152A99, __imp__sub_00152A99)

X86_FUNC(__imp__sub_00152AA3) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152AA3 lea ecx, [ebp+0x10]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0x10u));
	// 00152AA6 jmp 0x001DD3A5
	goto loc_001DD3A5;
loc_001DD3A5:
	// 001DD3A5 mov dword ptr [ecx], 0x1F8108
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8108u); }
	// 001DD3AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152AA3, __imp__sub_00152AA3)

X86_FUNC(__imp__sub_00152AAB) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152AAB mov eax, 0x21BC28
	{ ctx.eax = (uint32_t)(0x21BC28u); }
	// 00152AB0 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152AAB, __imp__sub_00152AAB)

X86_FUNC(__imp__sub_00152AB5) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152AB5 mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152AB8 jmp 0x001DD186
	goto loc_001DD186;
loc_001DD186:
	// 001DD186 mov dword ptr [ecx], 0x1F8110
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8110u); }
	// 001DD18C push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 001DD18D mov ecx, 0x1EF604
	{ ctx.ecx = (uint32_t)(0x1EF604u); }
	// 001DD192 call 0x001E4DED
	X86_PUSH32(0x1DD197u); sub_001E4DED(ctx, base);
	// 001DD197 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152AB5, __imp__sub_00152AB5)

X86_FUNC(__imp__sub_00152ABD) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152ABD mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152AC0 add ecx, 0x14
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152AC3 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152ABD, __imp__sub_00152ABD)

X86_FUNC(__imp__sub_00152AC8) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152AC8 mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152ACB add ecx, 0x1C
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x1Cu); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152ACE jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152AC8, __imp__sub_00152AC8)

X86_FUNC(__imp__sub_00152AD3) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152AD3 mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152AD6 add ecx, 0x24
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x24u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152AD9 jmp 0x001DD20B
	goto loc_001DD20B;
loc_001DD20B:
	// 001DD20B mov dword ptr [ecx], 0x1F810C
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F810Cu); }
	// 001DD211 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152AD3, __imp__sub_00152AD3)

X86_FUNC(__imp__sub_00152ADE) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152ADE push [ebp-0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152AE1 call 0x001E9685
	X86_PUSH32(0x152AE6u); sub_001E9685(ctx, base);
	// 00152AE6 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152AE7 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152ADE, __imp__sub_00152ADE)

X86_FUNC(__imp__sub_00152AE8) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152AE8 push [ebp-0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152AEB call 0x001E9685
	X86_PUSH32(0x152AF0u); sub_001E9685(ctx, base);
	// 00152AF0 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152AF1 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152AE8, __imp__sub_00152AE8)

X86_FUNC(__imp__sub_00152AF2) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152AF2 push [ebp-0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152AF5 call 0x001E9685
	X86_PUSH32(0x152AFAu); sub_001E9685(ctx, base);
	// 00152AFA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152AFB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152AF2, __imp__sub_00152AF2)

X86_FUNC(__imp__sub_00152AFC) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152AFC push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152AFF call 0x001E9685
	X86_PUSH32(0x152B04u); sub_001E9685(ctx, base);
	// 00152B04 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152B05 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152AFC, __imp__sub_00152AFC)

X86_FUNC(__imp__sub_00152B06) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B06 push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152B09 call 0x001E9685
	X86_PUSH32(0x152B0Eu); sub_001E9685(ctx, base);
	// 00152B0E pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152B0F ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152B06, __imp__sub_00152B06)

X86_FUNC(__imp__sub_00152B10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B10 push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152B13 call 0x001E9685
	X86_PUSH32(0x152B18u); sub_001E9685(ctx, base);
	// 00152B18 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152B19 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152B10, __imp__sub_00152B10)

X86_FUNC(__imp__sub_00152B1A) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B1A push [ebp+0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x18u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152B1D call 0x001E9685
	X86_PUSH32(0x152B22u); sub_001E9685(ctx, base);
	// 00152B22 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152B23 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152B1A, __imp__sub_00152B1A)

X86_FUNC(__imp__sub_00152B24) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B24 mov eax, 0x21BCA0
	{ ctx.eax = (uint32_t)(0x21BCA0u); }
	// 00152B29 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152B24, __imp__sub_00152B24)

X86_FUNC(__imp__sub_00152B2E) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B2E mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152B31 jmp 0x001DD186
	goto loc_001DD186;
loc_001DD186:
	// 001DD186 mov dword ptr [ecx], 0x1F8110
	{ uint32_t ea = (uint32_t)(ctx.ecx); X86_MEM32(ea) = (uint32_t)(0x1F8110u); }
	// 001DD18C push ecx
	{ uint32_t v = (uint32_t)(ctx.ecx); X86_PUSH32(v); }
	// 001DD18D mov ecx, 0x1EF604
	{ ctx.ecx = (uint32_t)(0x1EF604u); }
	// 001DD192 call 0x001E4DED
	X86_PUSH32(0x1DD197u); sub_001E4DED(ctx, base);
	// 001DD197 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152B2E, __imp__sub_00152B2E)

X86_FUNC(__imp__sub_00152B36) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B36 mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152B39 add ecx, 0x04
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x4u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152B3C jmp 0x001E4FA3
	{ X86_SAVE_FLAGS(); sub_001E4FA3(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152B36, __imp__sub_00152B36)

X86_FUNC(__imp__sub_00152B41) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B41 mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152B44 add ecx, 0x14
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152B47 jmp 0x001E2B91
	{ X86_SAVE_FLAGS(); sub_001E2B91(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152B41, __imp__sub_00152B41)

X86_FUNC(__imp__sub_00152B4C) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B4C mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152B4F add ecx, 0x28
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x28u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152B52 jmp 0x001E2B91
	{ X86_SAVE_FLAGS(); sub_001E2B91(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152B4C, __imp__sub_00152B4C)

X86_FUNC(__imp__sub_00152B57) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B57 mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152B5A add ecx, 0x3C
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x3Cu); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152B5D jmp 0x001E2B91
	{ X86_SAVE_FLAGS(); sub_001E2B91(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152B57, __imp__sub_00152B57)

X86_FUNC(__imp__sub_00152B62) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B62 push [ebp-0x14]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFECu); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152B65 call 0x001E9685
	X86_PUSH32(0x152B6Au); sub_001E9685(ctx, base);
	// 00152B6A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152B6B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152B62, __imp__sub_00152B62)

X86_FUNC(__imp__sub_00152B6C) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B6C push [ebp-0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152B6F call 0x001E9685
	X86_PUSH32(0x152B74u); sub_001E9685(ctx, base);
	// 00152B74 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152B75 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152B6C, __imp__sub_00152B6C)

X86_FUNC(__imp__sub_00152B76) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B76 push [ebp-0x28]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFD8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152B79 call 0x001E9685
	X86_PUSH32(0x152B7Eu); sub_001E9685(ctx, base);
	// 00152B7E pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152B7F ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152B76, __imp__sub_00152B76)

X86_FUNC(__imp__sub_00152B80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B80 mov eax, 0x21BD00
	{ ctx.eax = (uint32_t)(0x21BD00u); }
	// 00152B85 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152B80, __imp__sub_00152B80)

X86_FUNC(__imp__sub_00152B8A) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B8A mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152B8D jmp 0x001E2BBA
	{ X86_SAVE_FLAGS(); sub_001E2BBA(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152B8A, __imp__sub_00152B8A)

X86_FUNC(__imp__sub_00152B92) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152B92 mov ecx, [ebp+0x08]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0x8u); ctx.ecx = (uint32_t)(X86_MEM32(ea)); }
	// 00152B95 add ecx, 0x88
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0x88u); uint32_t r = (uint32_t)(a + b); ctx.ecx = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00152B9B jmp 0x001E502B
	{ X86_SAVE_FLAGS(); sub_001E502B(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152B92, __imp__sub_00152B92)

X86_FUNC(__imp__sub_00152BA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152BA0 mov eax, 0x21BD2C
	{ ctx.eax = (uint32_t)(0x21BD2Cu); }
	// 00152BA5 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152BA0, __imp__sub_00152BA0)

X86_FUNC(__imp__sub_00152BAA) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152BAA lea ecx, [ebp-0x60]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFA0u));
	// 00152BAD jmp 0x001E502B
	{ X86_SAVE_FLAGS(); sub_001E502B(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152BAA, __imp__sub_00152BAA)

X86_FUNC(__imp__sub_00152BB2) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152BB2 lea ecx, [ebp-0x70]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFF90u));
	// 00152BB5 jmp 0x001E502B
	{ X86_SAVE_FLAGS(); sub_001E502B(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152BB2, __imp__sub_00152BB2)

X86_FUNC(__imp__sub_00152BBA) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152BBA lea ecx, [ebp-0x30]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFD0u));
	// 00152BBD jmp 0x001E4FA3
	{ X86_SAVE_FLAGS(); sub_001E4FA3(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152BBA, __imp__sub_00152BBA)

X86_FUNC(__imp__sub_00152BC2) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152BC2 lea ecx, [ebp-0x40]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFC0u));
	// 00152BC5 jmp 0x001E4FA3
	{ X86_SAVE_FLAGS(); sub_001E4FA3(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152BC2, __imp__sub_00152BC2)

X86_FUNC(__imp__sub_00152BCA) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152BCA lea ecx, [ebp-0x50]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFB0u));
	// 00152BCD jmp 0x001E4E91
	{ X86_SAVE_FLAGS(); sub_001E4E91(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152BCA, __imp__sub_00152BCA)

X86_FUNC(__imp__sub_00152BD2) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152BD2 push [ebp-0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152BD5 call 0x001E9685
	X86_PUSH32(0x152BDAu); sub_001E9685(ctx, base);
	// 00152BDA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152BDB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152BD2, __imp__sub_00152BD2)

X86_FUNC(__imp__sub_00152BDC) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152BDC mov eax, 0x21BD78
	{ ctx.eax = (uint32_t)(0x21BD78u); }
	// 00152BE1 jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152BDC, __imp__sub_00152BDC)

X86_FUNC(__imp__sub_00152BE6) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152BE6 lea ecx, [ebp-0x30]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFD0u));
	// 00152BE9 jmp 0x001E502B
	{ X86_SAVE_FLAGS(); sub_001E502B(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152BE6, __imp__sub_00152BE6)

X86_FUNC(__imp__sub_00152BEE) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152BEE lea ecx, [ebp-0x20]
	ctx.ecx = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFE0u));
	// 00152BF1 jmp 0x001E518E
	{ X86_SAVE_FLAGS(); sub_001E518E(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152BEE, __imp__sub_00152BEE)

X86_FUNC(__imp__sub_00152BF6) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152BF6 mov eax, 0x21BDA4
	{ ctx.eax = (uint32_t)(0x21BDA4u); }
	// 00152BFB jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152BF6, __imp__sub_00152BF6)

X86_FUNC(__imp__sub_00152C00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152C00 push [ebp-0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152C03 call 0x001E9685
	X86_PUSH32(0x152C08u); sub_001E9685(ctx, base);
	// 00152C08 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152C09 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152C00, __imp__sub_00152C00)

X86_FUNC(__imp__sub_00152C0A) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152C0A push [ebp-0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152C0D call 0x001E9685
	X86_PUSH32(0x152C12u); sub_001E9685(ctx, base);
	// 00152C12 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152C13 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152C0A, __imp__sub_00152C0A)

X86_FUNC(__imp__sub_00152C14) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152C14 push [ebp-0x18]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE8u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152C17 call 0x001E9685
	X86_PUSH32(0x152C1Cu); sub_001E9685(ctx, base);
	// 00152C1C pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152C1D ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152C14, __imp__sub_00152C14)

X86_FUNC(__imp__sub_00152C1E) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152C1E push [ebp-0x1C]
	{ uint32_t ea = (uint32_t)(ctx.ebp + 0xFFFFFFE4u); uint32_t v = (uint32_t)(X86_MEM32(ea)); X86_PUSH32(v); }
	// 00152C21 call 0x001E9685
	X86_PUSH32(0x152C26u); sub_001E9685(ctx, base);
	// 00152C26 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152C27 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152C1E, __imp__sub_00152C1E)

X86_FUNC(__imp__sub_00152C28) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152C28 mov eax, 0x21BE14
	{ ctx.eax = (uint32_t)(0x21BE14u); }
	// 00152C2D jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152C28, __imp__sub_00152C28)

X86_FUNC(__imp__sub_00152C32) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152C32 lea eax, [ebp-0x30]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFFD0u));
	// 00152C35 jmp 0x001D7668
	{ X86_SAVE_FLAGS(); sub_001D7668(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152C32, __imp__sub_00152C32)

X86_FUNC(__imp__sub_00152C3A) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152C3A lea eax, [ebp-0x40C]
	ctx.eax = (uint32_t)((uint32_t)(ctx.ebp + 0xFFFFFBF4u));
	// 00152C40 push eax
	{ uint32_t v = (uint32_t)(ctx.eax); X86_PUSH32(v); }
	// 00152C41 call 0x001E6F16
	X86_PUSH32(0x152C46u); sub_001E6F16(ctx, base);
	// 00152C46 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152C3A, __imp__sub_00152C3A)

X86_FUNC(__imp__sub_00152C47) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152C47 mov eax, 0x21BE40
	{ ctx.eax = (uint32_t)(0x21BE40u); }
	// 00152C4C jmp 0x001517A7
	X86_BARRIER();
	{ X86_SAVE_FLAGS(); sub_001517A7(ctx, base); return; }
}
X86_WEAK_FUNC(sub_00152C47, __imp__sub_00152C47)

X86_FUNC(__imp__sub_00152C60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152C60 fld [0x001FB2A8]
	{ uint32_t ea = (uint32_t)(0x1FB2A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152C66 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00152C68 fstp [0x002A0F1C]
	{ uint32_t ea = (uint32_t)(0x2A0F1Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152C6E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152C60, __imp__sub_00152C60)

X86_FUNC(__imp__sub_00152C70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152C70 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152C76 fdiv [0x001FB2A8]
	{ uint32_t ea = (uint32_t)(0x1FB2A8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00152C7C fstp [0x002A0F10]
	{ uint32_t ea = (uint32_t)(0x2A0F10u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152C82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152C70, __imp__sub_00152C70)

X86_FUNC(__imp__sub_00152C90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152C90 fld [0x001FB2A8]
	{ uint32_t ea = (uint32_t)(0x1FB2A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152C96 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00152C9C fstp [0x002A0F14]
	{ uint32_t ea = (uint32_t)(0x2A0F14u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152CA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152C90, __imp__sub_00152C90)

X86_FUNC(__imp__sub_00152CB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152CB0 fld [0x001FB2A8]
	{ uint32_t ea = (uint32_t)(0x1FB2A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152CB6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00152CBC fstp [0x002A0F0C]
	{ uint32_t ea = (uint32_t)(0x2A0F0Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152CC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152CB0, __imp__sub_00152CB0)

X86_FUNC(__imp__sub_00152CD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152CD0 mov eax, [0x001FB2B4]
	{ uint32_t ea = (uint32_t)(0x1FB2B4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152CD5 mov [0x002A0F18], eax
	{ uint32_t ea = (uint32_t)(0x2A0F18u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00152CDA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152CD0, __imp__sub_00152CD0)

X86_FUNC(__imp__sub_00152CE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152CE0 fld [0x001FB28C]
	{ uint32_t ea = (uint32_t)(0x1FB28Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152CE6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00152CE8 fstp [0x002A0F08]
	{ uint32_t ea = (uint32_t)(0x2A0F08u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152CEE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152CE0, __imp__sub_00152CE0)

X86_FUNC(__imp__sub_00152CF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152CF0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152CF6 fdiv [0x001FB28C]
	{ uint32_t ea = (uint32_t)(0x1FB28Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00152CFC fstp [0x002A0E68]
	{ uint32_t ea = (uint32_t)(0x2A0E68u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152D02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152CF0, __imp__sub_00152CF0)

X86_FUNC(__imp__sub_00152D10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152D10 fld [0x001FB28C]
	{ uint32_t ea = (uint32_t)(0x1FB28Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152D16 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00152D1C fstp [0x002A0F00]
	{ uint32_t ea = (uint32_t)(0x2A0F00u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152D22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152D10, __imp__sub_00152D10)

X86_FUNC(__imp__sub_00152D30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152D30 fld [0x001FB28C]
	{ uint32_t ea = (uint32_t)(0x1FB28Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152D36 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00152D3C fstp [0x002A0E64]
	{ uint32_t ea = (uint32_t)(0x2A0E64u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152D42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152D30, __imp__sub_00152D30)

X86_FUNC(__imp__sub_00152D50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152D50 mov eax, [0x001FB298]
	{ uint32_t ea = (uint32_t)(0x1FB298u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152D55 mov [0x002A0F04], eax
	{ uint32_t ea = (uint32_t)(0x2A0F04u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00152D5A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152D50, __imp__sub_00152D50)

X86_FUNC(__imp__sub_00152D60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152D60 fld [0x001FB27C]
	{ uint32_t ea = (uint32_t)(0x1FB27Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152D66 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00152D68 fstp [0x002A0E60]
	{ uint32_t ea = (uint32_t)(0x2A0E60u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152D6E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152D60, __imp__sub_00152D60)

X86_FUNC(__imp__sub_00152D70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152D70 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152D76 fdiv [0x001FB27C]
	{ uint32_t ea = (uint32_t)(0x1FB27Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00152D7C fstp [0x002A0E54]
	{ uint32_t ea = (uint32_t)(0x2A0E54u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152D82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152D70, __imp__sub_00152D70)

X86_FUNC(__imp__sub_00152D90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152D90 fld [0x001FB27C]
	{ uint32_t ea = (uint32_t)(0x1FB27Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152D96 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00152D9C fstp [0x002A0E58]
	{ uint32_t ea = (uint32_t)(0x2A0E58u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152DA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152D90, __imp__sub_00152D90)

X86_FUNC(__imp__sub_00152DB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152DB0 fld [0x001FB27C]
	{ uint32_t ea = (uint32_t)(0x1FB27Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152DB6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00152DBC fstp [0x002A0E50]
	{ uint32_t ea = (uint32_t)(0x2A0E50u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152DC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152DB0, __imp__sub_00152DB0)

X86_FUNC(__imp__sub_00152DD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152DD0 mov eax, [0x001FB288]
	{ uint32_t ea = (uint32_t)(0x1FB288u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152DD5 mov [0x002A0E5C], eax
	{ uint32_t ea = (uint32_t)(0x2A0E5Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00152DDA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152DD0, __imp__sub_00152DD0)

X86_FUNC(__imp__sub_00152DE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152DE0 fld [0x001FB26C]
	{ uint32_t ea = (uint32_t)(0x1FB26Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152DE6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00152DE8 fstp [0x002A0E4C]
	{ uint32_t ea = (uint32_t)(0x2A0E4Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152DEE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152DE0, __imp__sub_00152DE0)

X86_FUNC(__imp__sub_00152DF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152DF0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152DF6 fdiv [0x001FB26C]
	{ uint32_t ea = (uint32_t)(0x1FB26Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00152DFC fstp [0x002A0CD8]
	{ uint32_t ea = (uint32_t)(0x2A0CD8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152E02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152DF0, __imp__sub_00152DF0)

X86_FUNC(__imp__sub_00152E10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152E10 fld [0x001FB26C]
	{ uint32_t ea = (uint32_t)(0x1FB26Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152E16 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00152E1C fstp [0x002A0CDC]
	{ uint32_t ea = (uint32_t)(0x2A0CDCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152E22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152E10, __imp__sub_00152E10)

X86_FUNC(__imp__sub_00152E30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152E30 fld [0x001FB26C]
	{ uint32_t ea = (uint32_t)(0x1FB26Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152E36 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00152E3C fstp [0x002A0CD4]
	{ uint32_t ea = (uint32_t)(0x2A0CD4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152E42 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152E30, __imp__sub_00152E30)

X86_FUNC(__imp__sub_00152E50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152E50 mov eax, [0x001FB278]
	{ uint32_t ea = (uint32_t)(0x1FB278u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152E55 mov [0x002A0E48], eax
	{ uint32_t ea = (uint32_t)(0x2A0E48u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00152E5A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152E50, __imp__sub_00152E50)

X86_FUNC(__imp__sub_00152E60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152E60 push 0x15AF50
	{ uint32_t v = (uint32_t)(0x15AF50u); X86_PUSH32(v); }
	// 00152E65 call 0x00028443
	X86_PUSH32(0x152E6Au); sub_00028443(ctx, base);
	// 00152E6A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00152E6B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152E60, __imp__sub_00152E60)

X86_FUNC(__imp__sub_00152E70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152E70 fld [0x001FB25C]
	{ uint32_t ea = (uint32_t)(0x1FB25Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152E76 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00152E78 fstp [0x002A0CD0]
	{ uint32_t ea = (uint32_t)(0x2A0CD0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152E7E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152E70, __imp__sub_00152E70)

X86_FUNC(__imp__sub_00152E80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152E80 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152E86 fdiv [0x001FB25C]
	{ uint32_t ea = (uint32_t)(0x1FB25Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00152E8C fstp [0x002A0CC4]
	{ uint32_t ea = (uint32_t)(0x2A0CC4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152E92 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152E80, __imp__sub_00152E80)

X86_FUNC(__imp__sub_00152EA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152EA0 fld [0x001FB25C]
	{ uint32_t ea = (uint32_t)(0x1FB25Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152EA6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00152EAC fstp [0x002A0CC8]
	{ uint32_t ea = (uint32_t)(0x2A0CC8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152EB2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152EA0, __imp__sub_00152EA0)

X86_FUNC(__imp__sub_00152EC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152EC0 fld [0x001FB25C]
	{ uint32_t ea = (uint32_t)(0x1FB25Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152EC6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00152ECC fstp [0x002A0CC0]
	{ uint32_t ea = (uint32_t)(0x2A0CC0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152ED2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152EC0, __imp__sub_00152EC0)

X86_FUNC(__imp__sub_00152EE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152EE0 mov eax, [0x001FB268]
	{ uint32_t ea = (uint32_t)(0x1FB268u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152EE5 mov [0x002A0CCC], eax
	{ uint32_t ea = (uint32_t)(0x2A0CCCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00152EEA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152EE0, __imp__sub_00152EE0)

X86_FUNC(__imp__sub_00152EF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152EF0 fld [0x001FB244]
	{ uint32_t ea = (uint32_t)(0x1FB244u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152EF6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00152EF8 fstp [0x002A0CB8]
	{ uint32_t ea = (uint32_t)(0x2A0CB8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152EFE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152EF0, __imp__sub_00152EF0)

X86_FUNC(__imp__sub_00152F00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152F00 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152F06 fdiv [0x001FB244]
	{ uint32_t ea = (uint32_t)(0x1FB244u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00152F0C fstp [0x002A0CAC]
	{ uint32_t ea = (uint32_t)(0x2A0CACu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152F12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152F00, __imp__sub_00152F00)

X86_FUNC(__imp__sub_00152F20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152F20 fld [0x001FB244]
	{ uint32_t ea = (uint32_t)(0x1FB244u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152F26 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00152F2C fstp [0x002A0CB0]
	{ uint32_t ea = (uint32_t)(0x2A0CB0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152F32 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152F20, __imp__sub_00152F20)

X86_FUNC(__imp__sub_00152F40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152F40 fld [0x001FB244]
	{ uint32_t ea = (uint32_t)(0x1FB244u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152F46 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00152F4C fstp [0x002A0CA4]
	{ uint32_t ea = (uint32_t)(0x2A0CA4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152F52 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152F40, __imp__sub_00152F40)

X86_FUNC(__imp__sub_00152F60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152F60 mov eax, [0x001FB250]
	{ uint32_t ea = (uint32_t)(0x1FB250u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00152F65 mov [0x002A0CB4], eax
	{ uint32_t ea = (uint32_t)(0x2A0CB4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00152F6A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152F60, __imp__sub_00152F60)

X86_FUNC(__imp__sub_00152F70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152F70 fld [0x001FB258]
	{ uint32_t ea = (uint32_t)(0x1FB258u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152F76 fmul [0x0021AEDC]
	{ uint32_t ea = (uint32_t)(0x21AEDCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00152F7C fstp [0x002A0CA8]
	{ uint32_t ea = (uint32_t)(0x2A0CA8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152F82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152F70, __imp__sub_00152F70)

X86_FUNC(__imp__sub_00152F90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152F90 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152F96 fdiv [0x002A0CA8]
	{ uint32_t ea = (uint32_t)(0x2A0CA8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00152F9C fstp [0x002A0CBC]
	{ uint32_t ea = (uint32_t)(0x2A0CBCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152FA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152F90, __imp__sub_00152F90)

X86_FUNC(__imp__sub_00152FB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152FB0 fld [0x001FB230]
	{ uint32_t ea = (uint32_t)(0x1FB230u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152FB6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00152FB8 fstp [0x002A0CA0]
	{ uint32_t ea = (uint32_t)(0x2A0CA0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152FBE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152FB0, __imp__sub_00152FB0)

X86_FUNC(__imp__sub_00152FC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152FC0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152FC6 fdiv [0x001FB230]
	{ uint32_t ea = (uint32_t)(0x1FB230u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00152FCC fstp [0x002A0C90]
	{ uint32_t ea = (uint32_t)(0x2A0C90u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152FD2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152FC0, __imp__sub_00152FC0)

X86_FUNC(__imp__sub_00152FE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00152FE0 fld [0x001FB230]
	{ uint32_t ea = (uint32_t)(0x1FB230u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00152FE6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00152FEC fstp [0x002A0C94]
	{ uint32_t ea = (uint32_t)(0x2A0C94u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00152FF2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00152FE0, __imp__sub_00152FE0)

X86_FUNC(__imp__sub_00153000) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153000 fld [0x001FB230]
	{ uint32_t ea = (uint32_t)(0x1FB230u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153006 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015300C fstp [0x002A0C8C]
	{ uint32_t ea = (uint32_t)(0x2A0C8Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153012 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153000, __imp__sub_00153000)

X86_FUNC(__imp__sub_00153020) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153020 mov eax, [0x001FB23C]
	{ uint32_t ea = (uint32_t)(0x1FB23Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153025 mov [0x002A0C98], eax
	{ uint32_t ea = (uint32_t)(0x2A0C98u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015302A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153020, __imp__sub_00153020)

X86_FUNC(__imp__sub_00153030) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153030 fld [0x001FB240]
	{ uint32_t ea = (uint32_t)(0x1FB240u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153036 fmul [0x001FB240]
	{ uint32_t ea = (uint32_t)(0x1FB240u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015303C fstp [0x002A0C9C]
	{ uint32_t ea = (uint32_t)(0x2A0C9Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153042 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153030, __imp__sub_00153030)

X86_FUNC(__imp__sub_00153050) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153050 fld [0x001FB224]
	{ uint32_t ea = (uint32_t)(0x1FB224u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153056 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00153058 fstp [0x002A0C88]
	{ uint32_t ea = (uint32_t)(0x2A0C88u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015305E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153050, __imp__sub_00153050)

X86_FUNC(__imp__sub_00153060) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153060 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153066 fdiv [0x001FB224]
	{ uint32_t ea = (uint32_t)(0x1FB224u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015306C fstp [0x002A0C80]
	{ uint32_t ea = (uint32_t)(0x2A0C80u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153072 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153060, __imp__sub_00153060)

X86_FUNC(__imp__sub_00153080) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153080 fld [0x001FB224]
	{ uint32_t ea = (uint32_t)(0x1FB224u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153086 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015308C fstp [0x002A0C84]
	{ uint32_t ea = (uint32_t)(0x2A0C84u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153092 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153080, __imp__sub_00153080)

X86_FUNC(__imp__sub_001530A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001530A0 fld [0x001FB224]
	{ uint32_t ea = (uint32_t)(0x1FB224u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001530A6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001530AC fstp [0x002A0C7C]
	{ uint32_t ea = (uint32_t)(0x2A0C7Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001530B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001530A0, __imp__sub_001530A0)

X86_FUNC(__imp__sub_001530C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001530C0 fld [0x001FB218]
	{ uint32_t ea = (uint32_t)(0x1FB218u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001530C6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001530C8 fstp [0x002A0C78]
	{ uint32_t ea = (uint32_t)(0x2A0C78u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001530CE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001530C0, __imp__sub_001530C0)

X86_FUNC(__imp__sub_001530D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001530D0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001530D6 fdiv [0x001FB218]
	{ uint32_t ea = (uint32_t)(0x1FB218u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001530DC fstp [0x002A0C70]
	{ uint32_t ea = (uint32_t)(0x2A0C70u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001530E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001530D0, __imp__sub_001530D0)

X86_FUNC(__imp__sub_001530F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001530F0 fld [0x001FB218]
	{ uint32_t ea = (uint32_t)(0x1FB218u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001530F6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001530FC fstp [0x002A0C74]
	{ uint32_t ea = (uint32_t)(0x2A0C74u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153102 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001530F0, __imp__sub_001530F0)

X86_FUNC(__imp__sub_00153110) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153110 fld [0x001FB218]
	{ uint32_t ea = (uint32_t)(0x1FB218u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153116 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015311C fstp [0x002A0C6C]
	{ uint32_t ea = (uint32_t)(0x2A0C6Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153122 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153110, __imp__sub_00153110)

X86_FUNC(__imp__sub_00153130) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153130 push 0x15AF60
	{ uint32_t v = (uint32_t)(0x15AF60u); X86_PUSH32(v); }
	// 00153135 call 0x00028443
	X86_PUSH32(0x15313Au); sub_00028443(ctx, base);
	// 0015313A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015313B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153130, __imp__sub_00153130)

X86_FUNC(__imp__sub_00153140) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153140 fld [0x001FB1DC]
	{ uint32_t ea = (uint32_t)(0x1FB1DCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153146 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00153148 fstp [0x002A0C68]
	{ uint32_t ea = (uint32_t)(0x2A0C68u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015314E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153140, __imp__sub_00153140)

X86_FUNC(__imp__sub_00153150) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153150 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153156 fdiv [0x001FB1DC]
	{ uint32_t ea = (uint32_t)(0x1FB1DCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015315C fstp [0x002A0BF8]
	{ uint32_t ea = (uint32_t)(0x2A0BF8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153162 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153150, __imp__sub_00153150)

X86_FUNC(__imp__sub_00153170) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153170 fld [0x001FB1DC]
	{ uint32_t ea = (uint32_t)(0x1FB1DCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153176 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015317C fstp [0x002A0C60]
	{ uint32_t ea = (uint32_t)(0x2A0C60u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153182 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153170, __imp__sub_00153170)

X86_FUNC(__imp__sub_00153190) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153190 fld [0x001FB1DC]
	{ uint32_t ea = (uint32_t)(0x1FB1DCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153196 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015319C fstp [0x002A0BF4]
	{ uint32_t ea = (uint32_t)(0x2A0BF4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001531A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153190, __imp__sub_00153190)

X86_FUNC(__imp__sub_001531B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001531B0 mov eax, [0x001FB1E8]
	{ uint32_t ea = (uint32_t)(0x1FB1E8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001531B5 mov [0x002A0C64], eax
	{ uint32_t ea = (uint32_t)(0x2A0C64u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001531BA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001531B0, __imp__sub_001531B0)

X86_FUNC(__imp__sub_001531C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001531C0 push 0x15AF70
	{ uint32_t v = (uint32_t)(0x15AF70u); X86_PUSH32(v); }
	// 001531C5 call 0x00028443
	X86_PUSH32(0x1531CAu); sub_00028443(ctx, base);
	// 001531CA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001531CB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001531C0, __imp__sub_001531C0)

X86_FUNC(__imp__sub_001531D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001531D0 fld [0x001FB188]
	{ uint32_t ea = (uint32_t)(0x1FB188u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001531D6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001531D8 fstp [0x002A0BB4]
	{ uint32_t ea = (uint32_t)(0x2A0BB4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001531DE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001531D0, __imp__sub_001531D0)

X86_FUNC(__imp__sub_001531E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001531E0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001531E6 fdiv [0x001FB188]
	{ uint32_t ea = (uint32_t)(0x1FB188u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001531EC fstp [0x002A0BA0]
	{ uint32_t ea = (uint32_t)(0x2A0BA0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001531F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001531E0, __imp__sub_001531E0)

X86_FUNC(__imp__sub_00153200) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153200 fld [0x001FB188]
	{ uint32_t ea = (uint32_t)(0x1FB188u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153206 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015320C fstp [0x002A0BAC]
	{ uint32_t ea = (uint32_t)(0x2A0BACu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153212 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153200, __imp__sub_00153200)

X86_FUNC(__imp__sub_00153220) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153220 fld [0x001FB188]
	{ uint32_t ea = (uint32_t)(0x1FB188u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153226 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015322C fstp [0x002A0AE8]
	{ uint32_t ea = (uint32_t)(0x2A0AE8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153232 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153220, __imp__sub_00153220)

X86_FUNC(__imp__sub_00153240) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153240 mov eax, [0x001FB194]
	{ uint32_t ea = (uint32_t)(0x1FB194u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153245 mov [0x002A0BB0], eax
	{ uint32_t ea = (uint32_t)(0x2A0BB0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015324A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153240, __imp__sub_00153240)

X86_FUNC(__imp__sub_00153250) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153250 push 0x15AF80
	{ uint32_t v = (uint32_t)(0x15AF80u); X86_PUSH32(v); }
	// 00153255 call 0x00028443
	X86_PUSH32(0x15325Au); sub_00028443(ctx, base);
	// 0015325A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015325B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153250, __imp__sub_00153250)

X86_FUNC(__imp__sub_00153260) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153260 mov eax, [0x001FB188]
	{ uint32_t ea = (uint32_t)(0x1FB188u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153265 mov [0x002A0BB8], eax
	{ uint32_t ea = (uint32_t)(0x2A0BB8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015326A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153260, __imp__sub_00153260)

X86_FUNC(__imp__sub_00153270) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153270 fld [0x001FB188]
	{ uint32_t ea = (uint32_t)(0x1FB188u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153276 fmul [0x0021AD5C]
	{ uint32_t ea = (uint32_t)(0x21AD5Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015327C fstp [0x002A0BA4]
	{ uint32_t ea = (uint32_t)(0x2A0BA4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153282 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153270, __imp__sub_00153270)

X86_FUNC(__imp__sub_00153290) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153290 push 0x15AF90
	{ uint32_t v = (uint32_t)(0x15AF90u); X86_PUSH32(v); }
	// 00153295 call 0x00028443
	X86_PUSH32(0x15329Au); sub_00028443(ctx, base);
	// 0015329A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015329B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153290, __imp__sub_00153290)

X86_FUNC(__imp__sub_001532A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001532A0 fld [0x001FB1A8]
	{ uint32_t ea = (uint32_t)(0x1FB1A8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001532A6 fmul [0x001FB1A8]
	{ uint32_t ea = (uint32_t)(0x1FB1A8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001532AC fstp [0x002A0AE4]
	{ uint32_t ea = (uint32_t)(0x2A0AE4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001532B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001532A0, __imp__sub_001532A0)

X86_FUNC(__imp__sub_001532C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001532C0 fld [0x001FB1AC]
	{ uint32_t ea = (uint32_t)(0x1FB1ACu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001532C6 fmul [0x001FB1AC]
	{ uint32_t ea = (uint32_t)(0x1FB1ACu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001532CC fstp [0x002A0BA8]
	{ uint32_t ea = (uint32_t)(0x2A0BA8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001532D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001532C0, __imp__sub_001532C0)

X86_FUNC(__imp__sub_001532E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001532E0 fld [0x001FB148]
	{ uint32_t ea = (uint32_t)(0x1FB148u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001532E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001532E8 fstp [0x002A0AE0]
	{ uint32_t ea = (uint32_t)(0x2A0AE0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001532EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001532E0, __imp__sub_001532E0)

X86_FUNC(__imp__sub_001532F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001532F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001532F6 fdiv [0x001FB148]
	{ uint32_t ea = (uint32_t)(0x1FB148u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001532FC fstp [0x002A0AD4]
	{ uint32_t ea = (uint32_t)(0x2A0AD4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153302 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001532F0, __imp__sub_001532F0)

X86_FUNC(__imp__sub_00153310) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153310 fld [0x001FB148]
	{ uint32_t ea = (uint32_t)(0x1FB148u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153316 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015331C fstp [0x002A0AD8]
	{ uint32_t ea = (uint32_t)(0x2A0AD8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153322 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153310, __imp__sub_00153310)

X86_FUNC(__imp__sub_00153330) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153330 fld [0x001FB148]
	{ uint32_t ea = (uint32_t)(0x1FB148u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153336 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015333C fstp [0x002A0AD0]
	{ uint32_t ea = (uint32_t)(0x2A0AD0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153342 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153330, __imp__sub_00153330)

X86_FUNC(__imp__sub_00153350) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153350 mov eax, [0x001FB160]
	{ uint32_t ea = (uint32_t)(0x1FB160u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153355 mov [0x002A0ADC], eax
	{ uint32_t ea = (uint32_t)(0x2A0ADCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015335A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153350, __imp__sub_00153350)

X86_FUNC(__imp__sub_00153360) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153360 fld [0x001FAFEC]
	{ uint32_t ea = (uint32_t)(0x1FAFECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153366 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00153368 fstp [0x002A0AB0]
	{ uint32_t ea = (uint32_t)(0x2A0AB0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015336E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153360, __imp__sub_00153360)

X86_FUNC(__imp__sub_00153370) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153370 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153376 fdiv [0x001FAFEC]
	{ uint32_t ea = (uint32_t)(0x1FAFECu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015337C fstp [0x002A0A7C]
	{ uint32_t ea = (uint32_t)(0x2A0A7Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153382 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153370, __imp__sub_00153370)

X86_FUNC(__imp__sub_00153390) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153390 fld [0x001FAFEC]
	{ uint32_t ea = (uint32_t)(0x1FAFECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153396 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015339C fstp [0x002A0A94]
	{ uint32_t ea = (uint32_t)(0x2A0A94u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001533A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153390, __imp__sub_00153390)

X86_FUNC(__imp__sub_001533B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001533B0 fld [0x001FAFEC]
	{ uint32_t ea = (uint32_t)(0x1FAFECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001533B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001533BC fstp [0x002A0A78]
	{ uint32_t ea = (uint32_t)(0x2A0A78u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001533C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001533B0, __imp__sub_001533B0)

X86_FUNC(__imp__sub_001533D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001533D0 mov eax, [0x001FAFF8]
	{ uint32_t ea = (uint32_t)(0x1FAFF8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001533D5 mov [0x002A0A98], eax
	{ uint32_t ea = (uint32_t)(0x2A0A98u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001533DA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001533D0, __imp__sub_001533D0)

X86_FUNC(__imp__sub_001533E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001533E0 push 0x15AFA0
	{ uint32_t v = (uint32_t)(0x15AFA0u); X86_PUSH32(v); }
	// 001533E5 call 0x00028443
	X86_PUSH32(0x1533EAu); sub_00028443(ctx, base);
	// 001533EA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001533EB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001533E0, __imp__sub_001533E0)

X86_FUNC(__imp__sub_001533F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001533F0 mov eax, [0x001FAFEC]
	{ uint32_t ea = (uint32_t)(0x1FAFECu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001533F5 mov [0x002A0AB4], eax
	{ uint32_t ea = (uint32_t)(0x2A0AB4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001533FA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001533F0, __imp__sub_001533F0)

X86_FUNC(__imp__sub_00153400) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153400 push 0x15AFB0
	{ uint32_t v = (uint32_t)(0x15AFB0u); X86_PUSH32(v); }
	// 00153405 call 0x00028443
	X86_PUSH32(0x15340Au); sub_00028443(ctx, base);
	// 0015340A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015340B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153400, __imp__sub_00153400)

X86_FUNC(__imp__sub_00153410) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153410 push 0x15AFC0
	{ uint32_t v = (uint32_t)(0x15AFC0u); X86_PUSH32(v); }
	// 00153415 call 0x00028443
	X86_PUSH32(0x15341Au); sub_00028443(ctx, base);
	// 0015341A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015341B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153410, __imp__sub_00153410)

X86_FUNC(__imp__sub_00153420) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153420 mov eax, [0x001FAFEC]
	{ uint32_t ea = (uint32_t)(0x1FAFECu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153425 mov [0x002A0AB8], eax
	{ uint32_t ea = (uint32_t)(0x2A0AB8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015342A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153420, __imp__sub_00153420)

X86_FUNC(__imp__sub_00153430) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153430 push 0x15AFD0
	{ uint32_t v = (uint32_t)(0x15AFD0u); X86_PUSH32(v); }
	// 00153435 call 0x00028443
	X86_PUSH32(0x15343Au); sub_00028443(ctx, base);
	// 0015343A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015343B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153430, __imp__sub_00153430)

X86_FUNC(__imp__sub_00153440) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153440 fld [0x001FAFEC]
	{ uint32_t ea = (uint32_t)(0x1FAFECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153446 fmul [0x0021ADB4]
	{ uint32_t ea = (uint32_t)(0x21ADB4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015344C fstp [0x002A0ACC]
	{ uint32_t ea = (uint32_t)(0x2A0ACCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153452 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153440, __imp__sub_00153440)

X86_FUNC(__imp__sub_00153460) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153460 push 0x15AFE0
	{ uint32_t v = (uint32_t)(0x15AFE0u); X86_PUSH32(v); }
	// 00153465 call 0x00028443
	X86_PUSH32(0x15346Au); sub_00028443(ctx, base);
	// 0015346A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015346B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153460, __imp__sub_00153460)

X86_FUNC(__imp__sub_00153470) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153470 mov eax, [0x001FAFEC]
	{ uint32_t ea = (uint32_t)(0x1FAFECu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153475 mov [0x002A0A90], eax
	{ uint32_t ea = (uint32_t)(0x2A0A90u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015347A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153470, __imp__sub_00153470)

X86_FUNC(__imp__sub_00153480) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153480 push 0x15AFF0
	{ uint32_t v = (uint32_t)(0x15AFF0u); X86_PUSH32(v); }
	// 00153485 call 0x00028443
	X86_PUSH32(0x15348Au); sub_00028443(ctx, base);
	// 0015348A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015348B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153480, __imp__sub_00153480)

X86_FUNC(__imp__sub_00153490) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153490 fld [0x001FAFEC]
	{ uint32_t ea = (uint32_t)(0x1FAFECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153496 fmul [0x0021ADB4]
	{ uint32_t ea = (uint32_t)(0x21ADB4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015349C fstp [0x002A0AAC]
	{ uint32_t ea = (uint32_t)(0x2A0AACu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001534A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153490, __imp__sub_00153490)

X86_FUNC(__imp__sub_001534B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001534B0 push 0x15B000
	{ uint32_t v = (uint32_t)(0x15B000u); X86_PUSH32(v); }
	// 001534B5 call 0x00028443
	X86_PUSH32(0x1534BAu); sub_00028443(ctx, base);
	// 001534BA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001534BB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001534B0, __imp__sub_001534B0)

X86_FUNC(__imp__sub_001534C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001534C0 mov eax, [0x001FAFEC]
	{ uint32_t ea = (uint32_t)(0x1FAFECu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001534C5 mov [0x002A08E8], eax
	{ uint32_t ea = (uint32_t)(0x2A08E8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001534CA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001534C0, __imp__sub_001534C0)

X86_FUNC(__imp__sub_001534D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001534D0 push 0x15B010
	{ uint32_t v = (uint32_t)(0x15B010u); X86_PUSH32(v); }
	// 001534D5 call 0x00028443
	X86_PUSH32(0x1534DAu); sub_00028443(ctx, base);
	// 001534DA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001534DB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001534D0, __imp__sub_001534D0)

X86_FUNC(__imp__sub_001534E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001534E0 fld [0x001FAFDC]
	{ uint32_t ea = (uint32_t)(0x1FAFDCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001534E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001534E8 fstp [0x002A08E4]
	{ uint32_t ea = (uint32_t)(0x2A08E4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001534EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001534E0, __imp__sub_001534E0)

X86_FUNC(__imp__sub_001534F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001534F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001534F6 fdiv [0x001FAFDC]
	{ uint32_t ea = (uint32_t)(0x1FAFDCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001534FC fstp [0x002A08D8]
	{ uint32_t ea = (uint32_t)(0x2A08D8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153502 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001534F0, __imp__sub_001534F0)

X86_FUNC(__imp__sub_00153510) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153510 fld [0x001FAFDC]
	{ uint32_t ea = (uint32_t)(0x1FAFDCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153516 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015351C fstp [0x002A08DC]
	{ uint32_t ea = (uint32_t)(0x2A08DCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153522 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153510, __imp__sub_00153510)

X86_FUNC(__imp__sub_00153530) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153530 fld [0x001FAFDC]
	{ uint32_t ea = (uint32_t)(0x1FAFDCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153536 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015353C fstp [0x002A08D4]
	{ uint32_t ea = (uint32_t)(0x2A08D4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153542 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153530, __imp__sub_00153530)

X86_FUNC(__imp__sub_00153550) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153550 mov eax, [0x001FAFE8]
	{ uint32_t ea = (uint32_t)(0x1FAFE8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153555 mov [0x002A08E0], eax
	{ uint32_t ea = (uint32_t)(0x2A08E0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015355A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153550, __imp__sub_00153550)

X86_FUNC(__imp__sub_00153560) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153560 fld [0x001FAFCC]
	{ uint32_t ea = (uint32_t)(0x1FAFCCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153566 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00153568 fstp [0x002A08D0]
	{ uint32_t ea = (uint32_t)(0x2A08D0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015356E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153560, __imp__sub_00153560)

X86_FUNC(__imp__sub_00153570) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153570 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153576 fdiv [0x001FAFCC]
	{ uint32_t ea = (uint32_t)(0x1FAFCCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015357C fstp [0x002A08C4]
	{ uint32_t ea = (uint32_t)(0x2A08C4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153582 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153570, __imp__sub_00153570)

X86_FUNC(__imp__sub_00153590) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153590 fld [0x001FAFCC]
	{ uint32_t ea = (uint32_t)(0x1FAFCCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153596 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015359C fstp [0x002A08C8]
	{ uint32_t ea = (uint32_t)(0x2A08C8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001535A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153590, __imp__sub_00153590)

X86_FUNC(__imp__sub_001535B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001535B0 fld [0x001FAFCC]
	{ uint32_t ea = (uint32_t)(0x1FAFCCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001535B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001535BC fstp [0x002A08C0]
	{ uint32_t ea = (uint32_t)(0x2A08C0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001535C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001535B0, __imp__sub_001535B0)

X86_FUNC(__imp__sub_001535D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001535D0 mov eax, [0x001FAFD8]
	{ uint32_t ea = (uint32_t)(0x1FAFD8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001535D5 mov [0x002A08CC], eax
	{ uint32_t ea = (uint32_t)(0x2A08CCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001535DA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001535D0, __imp__sub_001535D0)

X86_FUNC(__imp__sub_001535E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001535E0 fld [0x001FAFB8]
	{ uint32_t ea = (uint32_t)(0x1FAFB8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001535E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001535E8 fstp [0x002A08BC]
	{ uint32_t ea = (uint32_t)(0x2A08BCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001535EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001535E0, __imp__sub_001535E0)

X86_FUNC(__imp__sub_001535F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001535F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001535F6 fdiv [0x001FAFB8]
	{ uint32_t ea = (uint32_t)(0x1FAFB8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001535FC fstp [0x002A08B0]
	{ uint32_t ea = (uint32_t)(0x2A08B0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153602 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001535F0, __imp__sub_001535F0)

X86_FUNC(__imp__sub_00153610) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153610 fld [0x001FAFB8]
	{ uint32_t ea = (uint32_t)(0x1FAFB8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153616 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015361C fstp [0x002A08B4]
	{ uint32_t ea = (uint32_t)(0x2A08B4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153622 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153610, __imp__sub_00153610)

X86_FUNC(__imp__sub_00153630) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153630 fld [0x001FAFB8]
	{ uint32_t ea = (uint32_t)(0x1FAFB8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153636 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015363C fstp [0x002A08AC]
	{ uint32_t ea = (uint32_t)(0x2A08ACu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153642 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153630, __imp__sub_00153630)

X86_FUNC(__imp__sub_00153650) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153650 mov eax, [0x001FAFC4]
	{ uint32_t ea = (uint32_t)(0x1FAFC4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153655 mov [0x002A08B8], eax
	{ uint32_t ea = (uint32_t)(0x2A08B8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015365A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153650, __imp__sub_00153650)

X86_FUNC(__imp__sub_00153660) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153660 fld [0x001FAFA8]
	{ uint32_t ea = (uint32_t)(0x1FAFA8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153666 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00153668 fstp [0x002A08A8]
	{ uint32_t ea = (uint32_t)(0x2A08A8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015366E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153660, __imp__sub_00153660)

X86_FUNC(__imp__sub_00153670) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153670 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153676 fdiv [0x001FAFA8]
	{ uint32_t ea = (uint32_t)(0x1FAFA8u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015367C fstp [0x002A089C]
	{ uint32_t ea = (uint32_t)(0x2A089Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153682 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153670, __imp__sub_00153670)

X86_FUNC(__imp__sub_00153690) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153690 fld [0x001FAFA8]
	{ uint32_t ea = (uint32_t)(0x1FAFA8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153696 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015369C fstp [0x002A08A0]
	{ uint32_t ea = (uint32_t)(0x2A08A0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001536A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153690, __imp__sub_00153690)

X86_FUNC(__imp__sub_001536B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001536B0 fld [0x001FAFA8]
	{ uint32_t ea = (uint32_t)(0x1FAFA8u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001536B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001536BC fstp [0x002A0898]
	{ uint32_t ea = (uint32_t)(0x2A0898u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001536C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001536B0, __imp__sub_001536B0)

X86_FUNC(__imp__sub_001536D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001536D0 mov eax, [0x001FAFB4]
	{ uint32_t ea = (uint32_t)(0x1FAFB4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001536D5 mov [0x002A08A4], eax
	{ uint32_t ea = (uint32_t)(0x2A08A4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001536DA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001536D0, __imp__sub_001536D0)

X86_FUNC(__imp__sub_001536E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001536E0 fld [0x001FAF98]
	{ uint32_t ea = (uint32_t)(0x1FAF98u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001536E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001536E8 fstp [0x002A0594]
	{ uint32_t ea = (uint32_t)(0x2A0594u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001536EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001536E0, __imp__sub_001536E0)

X86_FUNC(__imp__sub_001536F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001536F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001536F6 fdiv [0x001FAF98]
	{ uint32_t ea = (uint32_t)(0x1FAF98u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001536FC fstp [0x002A0588]
	{ uint32_t ea = (uint32_t)(0x2A0588u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153702 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001536F0, __imp__sub_001536F0)

X86_FUNC(__imp__sub_00153710) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153710 fld [0x001FAF98]
	{ uint32_t ea = (uint32_t)(0x1FAF98u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153716 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015371C fstp [0x002A058C]
	{ uint32_t ea = (uint32_t)(0x2A058Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153722 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153710, __imp__sub_00153710)

X86_FUNC(__imp__sub_00153730) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153730 fld [0x001FAF98]
	{ uint32_t ea = (uint32_t)(0x1FAF98u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153736 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015373C fstp [0x002A0584]
	{ uint32_t ea = (uint32_t)(0x2A0584u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153742 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153730, __imp__sub_00153730)

X86_FUNC(__imp__sub_00153750) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153750 mov eax, [0x001FAFA4]
	{ uint32_t ea = (uint32_t)(0x1FAFA4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153755 mov [0x002A0590], eax
	{ uint32_t ea = (uint32_t)(0x2A0590u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015375A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153750, __imp__sub_00153750)

X86_FUNC(__imp__sub_00153760) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153760 push 0x15B020
	{ uint32_t v = (uint32_t)(0x15B020u); X86_PUSH32(v); }
	// 00153765 call 0x00028443
	X86_PUSH32(0x15376Au); sub_00028443(ctx, base);
	// 0015376A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015376B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153760, __imp__sub_00153760)

X86_FUNC(__imp__sub_00153770) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153770 mov ecx, 0x2A0100
	{ ctx.ecx = (uint32_t)(0x2A0100u); }
	// 00153775 call 0x0006BE80
	X86_PUSH32(0x15377Au); sub_0006BE80(ctx, base);
	// 0015377A push 0x15B030
	{ uint32_t v = (uint32_t)(0x15B030u); X86_PUSH32(v); }
	// 0015377F call 0x00028443
	X86_PUSH32(0x153784u); sub_00028443(ctx, base);
	// 00153784 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00153785 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153770, __imp__sub_00153770)

X86_FUNC(__imp__sub_00153790) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153790 fld [0x001FAF88]
	{ uint32_t ea = (uint32_t)(0x1FAF88u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153796 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00153798 fstp [0x002A00FC]
	{ uint32_t ea = (uint32_t)(0x2A00FCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015379E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153790, __imp__sub_00153790)

X86_FUNC(__imp__sub_001537A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001537A0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001537A6 fdiv [0x001FAF88]
	{ uint32_t ea = (uint32_t)(0x1FAF88u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001537AC fstp [0x0029FEF0]
	{ uint32_t ea = (uint32_t)(0x29FEF0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001537B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001537A0, __imp__sub_001537A0)

X86_FUNC(__imp__sub_001537C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001537C0 fld [0x001FAF88]
	{ uint32_t ea = (uint32_t)(0x1FAF88u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001537C6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001537CC fstp [0x0029FEF4]
	{ uint32_t ea = (uint32_t)(0x29FEF4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001537D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001537C0, __imp__sub_001537C0)

X86_FUNC(__imp__sub_001537E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001537E0 fld [0x001FAF88]
	{ uint32_t ea = (uint32_t)(0x1FAF88u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001537E6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001537EC fstp [0x0029FEEC]
	{ uint32_t ea = (uint32_t)(0x29FEECu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001537F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001537E0, __imp__sub_001537E0)

X86_FUNC(__imp__sub_00153800) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153800 mov eax, [0x001FAF94]
	{ uint32_t ea = (uint32_t)(0x1FAF94u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153805 mov [0x002A00F8], eax
	{ uint32_t ea = (uint32_t)(0x2A00F8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015380A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153800, __imp__sub_00153800)

X86_FUNC(__imp__sub_00153810) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153810 push 0x15B080
	{ uint32_t v = (uint32_t)(0x15B080u); X86_PUSH32(v); }
	// 00153815 call 0x00028443
	X86_PUSH32(0x15381Au); sub_00028443(ctx, base);
	// 0015381A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015381B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153810, __imp__sub_00153810)

X86_FUNC(__imp__sub_00153820) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153820 fld [0x001FAF70]
	{ uint32_t ea = (uint32_t)(0x1FAF70u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153826 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00153828 fstp [0x0029FEE8]
	{ uint32_t ea = (uint32_t)(0x29FEE8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015382E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153820, __imp__sub_00153820)

X86_FUNC(__imp__sub_00153830) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153830 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153836 fdiv [0x001FAF70]
	{ uint32_t ea = (uint32_t)(0x1FAF70u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015383C fstp [0x0029FEDC]
	{ uint32_t ea = (uint32_t)(0x29FEDCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153842 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153830, __imp__sub_00153830)

X86_FUNC(__imp__sub_00153850) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153850 fld [0x001FAF70]
	{ uint32_t ea = (uint32_t)(0x1FAF70u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153856 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015385C fstp [0x0029FEE0]
	{ uint32_t ea = (uint32_t)(0x29FEE0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153862 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153850, __imp__sub_00153850)

X86_FUNC(__imp__sub_00153870) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153870 fld [0x001FAF70]
	{ uint32_t ea = (uint32_t)(0x1FAF70u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153876 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015387C fstp [0x0029FED8]
	{ uint32_t ea = (uint32_t)(0x29FED8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153882 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153870, __imp__sub_00153870)

X86_FUNC(__imp__sub_00153890) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153890 mov eax, [0x001FAF7C]
	{ uint32_t ea = (uint32_t)(0x1FAF7Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153895 mov [0x0029FEE4], eax
	{ uint32_t ea = (uint32_t)(0x29FEE4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015389A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153890, __imp__sub_00153890)

X86_FUNC(__imp__sub_001538A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001538A0 fld [0x001FAF60]
	{ uint32_t ea = (uint32_t)(0x1FAF60u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001538A6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001538A8 fstp [0x0029FED4]
	{ uint32_t ea = (uint32_t)(0x29FED4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001538AE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001538A0, __imp__sub_001538A0)

X86_FUNC(__imp__sub_001538B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001538B0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001538B6 fdiv [0x001FAF60]
	{ uint32_t ea = (uint32_t)(0x1FAF60u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001538BC fstp [0x0029FEC8]
	{ uint32_t ea = (uint32_t)(0x29FEC8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001538C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001538B0, __imp__sub_001538B0)

X86_FUNC(__imp__sub_001538D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001538D0 fld [0x001FAF60]
	{ uint32_t ea = (uint32_t)(0x1FAF60u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001538D6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001538DC fstp [0x0029FECC]
	{ uint32_t ea = (uint32_t)(0x29FECCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001538E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001538D0, __imp__sub_001538D0)

X86_FUNC(__imp__sub_001538F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001538F0 fld [0x001FAF60]
	{ uint32_t ea = (uint32_t)(0x1FAF60u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001538F6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001538FC fstp [0x0029FEC4]
	{ uint32_t ea = (uint32_t)(0x29FEC4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153902 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001538F0, __imp__sub_001538F0)

X86_FUNC(__imp__sub_00153910) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153910 mov eax, [0x001FAF6C]
	{ uint32_t ea = (uint32_t)(0x1FAF6Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153915 mov [0x0029FED0], eax
	{ uint32_t ea = (uint32_t)(0x29FED0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015391A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153910, __imp__sub_00153910)

X86_FUNC(__imp__sub_00153920) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153920 fld [0x001FAF50]
	{ uint32_t ea = (uint32_t)(0x1FAF50u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153926 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00153928 fstp [0x0029FEC0]
	{ uint32_t ea = (uint32_t)(0x29FEC0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015392E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153920, __imp__sub_00153920)

X86_FUNC(__imp__sub_00153930) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153930 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153936 fdiv [0x001FAF50]
	{ uint32_t ea = (uint32_t)(0x1FAF50u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015393C fstp [0x0029FEA0]
	{ uint32_t ea = (uint32_t)(0x29FEA0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153942 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153930, __imp__sub_00153930)

X86_FUNC(__imp__sub_00153950) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153950 fld [0x001FAF50]
	{ uint32_t ea = (uint32_t)(0x1FAF50u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153956 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015395C fstp [0x0029FEA4]
	{ uint32_t ea = (uint32_t)(0x29FEA4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153962 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153950, __imp__sub_00153950)

X86_FUNC(__imp__sub_00153970) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153970 fld [0x001FAF50]
	{ uint32_t ea = (uint32_t)(0x1FAF50u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153976 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015397C fstp [0x0029FE9C]
	{ uint32_t ea = (uint32_t)(0x29FE9Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153982 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153970, __imp__sub_00153970)

X86_FUNC(__imp__sub_00153990) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153990 mov eax, [0x001FAF5C]
	{ uint32_t ea = (uint32_t)(0x1FAF5Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153995 mov [0x0029FEBC], eax
	{ uint32_t ea = (uint32_t)(0x29FEBCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015399A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153990, __imp__sub_00153990)

X86_FUNC(__imp__sub_001539A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001539A0 push 0x15B090
	{ uint32_t v = (uint32_t)(0x15B090u); X86_PUSH32(v); }
	// 001539A5 call 0x00028443
	X86_PUSH32(0x1539AAu); sub_00028443(ctx, base);
	// 001539AA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001539AB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001539A0, __imp__sub_001539A0)

X86_FUNC(__imp__sub_001539B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001539B0 fld [0x001FAF40]
	{ uint32_t ea = (uint32_t)(0x1FAF40u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001539B6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001539B8 fstp [0x0029FE98]
	{ uint32_t ea = (uint32_t)(0x29FE98u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001539BE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001539B0, __imp__sub_001539B0)

X86_FUNC(__imp__sub_001539C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001539C0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001539C6 fdiv [0x001FAF40]
	{ uint32_t ea = (uint32_t)(0x1FAF40u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001539CC fstp [0x0029FE8C]
	{ uint32_t ea = (uint32_t)(0x29FE8Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001539D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001539C0, __imp__sub_001539C0)

X86_FUNC(__imp__sub_001539E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001539E0 fld [0x001FAF40]
	{ uint32_t ea = (uint32_t)(0x1FAF40u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001539E6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001539EC fstp [0x0029FE90]
	{ uint32_t ea = (uint32_t)(0x29FE90u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001539F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001539E0, __imp__sub_001539E0)

X86_FUNC(__imp__sub_00153A00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153A00 fld [0x001FAF40]
	{ uint32_t ea = (uint32_t)(0x1FAF40u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153A06 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00153A0C fstp [0x0029FE88]
	{ uint32_t ea = (uint32_t)(0x29FE88u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153A12 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153A00, __imp__sub_00153A00)

X86_FUNC(__imp__sub_00153A20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153A20 mov eax, [0x001FAF4C]
	{ uint32_t ea = (uint32_t)(0x1FAF4Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153A25 mov [0x0029FE94], eax
	{ uint32_t ea = (uint32_t)(0x29FE94u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153A2A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153A20, __imp__sub_00153A20)

X86_FUNC(__imp__sub_00153A30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153A30 fld [0x001FAF30]
	{ uint32_t ea = (uint32_t)(0x1FAF30u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153A36 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00153A38 fstp [0x0029FA94]
	{ uint32_t ea = (uint32_t)(0x29FA94u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153A3E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153A30, __imp__sub_00153A30)

X86_FUNC(__imp__sub_00153A40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153A40 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153A46 fdiv [0x001FAF30]
	{ uint32_t ea = (uint32_t)(0x1FAF30u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00153A4C fstp [0x0029FA88]
	{ uint32_t ea = (uint32_t)(0x29FA88u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153A52 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153A40, __imp__sub_00153A40)

X86_FUNC(__imp__sub_00153A60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153A60 fld [0x001FAF30]
	{ uint32_t ea = (uint32_t)(0x1FAF30u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153A66 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00153A6C fstp [0x0029FA8C]
	{ uint32_t ea = (uint32_t)(0x29FA8Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153A72 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153A60, __imp__sub_00153A60)

X86_FUNC(__imp__sub_00153A80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153A80 fld [0x001FAF30]
	{ uint32_t ea = (uint32_t)(0x1FAF30u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00153A86 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00153A8C fstp [0x0029FA84]
	{ uint32_t ea = (uint32_t)(0x29FA84u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00153A92 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153A80, __imp__sub_00153A80)

X86_FUNC(__imp__sub_00153AA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153AA0 mov eax, [0x001FAF3C]
	{ uint32_t ea = (uint32_t)(0x1FAF3Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153AA5 mov [0x0029FA90], eax
	{ uint32_t ea = (uint32_t)(0x29FA90u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153AAA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153AA0, __imp__sub_00153AA0)

X86_FUNC(__imp__sub_00153AB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00153AB0 mov eax, [0x00267BB0]
	{ uint32_t ea = (uint32_t)(0x267BB0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00153AB5 push ebx
	{ uint32_t v = (uint32_t)(ctx.ebx); X86_PUSH32(v); }
	// 00153AB6 mov ebx, [0x00267BC0]
	{ uint32_t ea = (uint32_t)(0x267BC0u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00153ABC push ebp
	{ uint32_t v = (uint32_t)(ctx.ebp); X86_PUSH32(v); }
	// 00153ABD mov ebp, [0x00267BC4]
	{ uint32_t ea = (uint32_t)(0x267BC4u); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 00153AC3 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00153AC4 mov esi, [0x00267BB4]
	{ uint32_t ea = (uint32_t)(0x267BB4u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00153ACA mov [0x0029FAC8], esi
	{ uint32_t ea = (uint32_t)(0x29FAC8u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00153AD0 mov esi, [0x00267BB8]
	{ uint32_t ea = (uint32_t)(0x267BB8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00153AD6 mov [0x0029FAF8], esi
	{ uint32_t ea = (uint32_t)(0x29FAF8u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00153ADC mov esi, [0x00267BBC]
	{ uint32_t ea = (uint32_t)(0x267BBCu); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00153AE2 or ecx, 0xFFFFFFFF
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(0xFFFFFFFFu); uint32_t r = (uint32_t)(a | b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00153AE5 mov edx, 0x03
	{ ctx.edx = (uint32_t)(0x3u); }
	// 00153AEA push edi
	{ uint32_t v = (uint32_t)(ctx.edi); X86_PUSH32(v); }
	// 00153AEB xor edi, edi
	{ uint32_t a = (uint32_t)(ctx.edi); uint32_t b = (uint32_t)(ctx.edi); uint32_t r = (uint32_t)(a ^ b); ctx.edi = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00153AED mov [0x0029FA98], eax
	{ uint32_t ea = (uint32_t)(0x29FA98u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153AF2 mov eax, 0x21A41C
	{ ctx.eax = (uint32_t)(0x21A41Cu); }
	// 00153AF7 mov [0x0029FB28], esi
	{ uint32_t ea = (uint32_t)(0x29FB28u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00153AFD mov esi, 0x07
	{ ctx.esi = (uint32_t)(0x7u); }
	// 00153B02 mov [0x0029FB58], ebx
	{ uint32_t ea = (uint32_t)(0x29FB58u); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
	// 00153B08 mov ebx, 0x01
	{ ctx.ebx = (uint32_t)(0x1u); }
	// 00153B0D mov dword ptr [0x0029FA9C], 0x21A40C
	{ uint32_t ea = (uint32_t)(0x29FA9Cu); X86_MEM32(ea) = (uint32_t)(0x21A40Cu); }
	// 00153B17 mov [0x0029FAA0], eax
	{ uint32_t ea = (uint32_t)(0x29FAA0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153B1C mov dword ptr [0x0029FAA4], 0x3F028F5C
	{ uint32_t ea = (uint32_t)(0x29FAA4u); X86_MEM32(ea) = (uint32_t)(0x3F028F5Cu); }
	// 00153B26 mov dword ptr [0x0029FAA8], 0x3E851EB8
	{ uint32_t ea = (uint32_t)(0x29FAA8u); X86_MEM32(ea) = (uint32_t)(0x3E851EB8u); }
	// 00153B30 mov dword ptr [0x0029FAAC], 0x3D8F5C29
	{ uint32_t ea = (uint32_t)(0x29FAACu); X86_MEM32(ea) = (uint32_t)(0x3D8F5C29u); }
	// 00153B3A mov dword ptr [0x0029FAB0], 0x00
	{ uint32_t ea = (uint32_t)(0x29FAB0u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00153B44 mov dword ptr [0x0029FAB4], 0x443B8000
	{ uint32_t ea = (uint32_t)(0x29FAB4u); X86_MEM32(ea) = (uint32_t)(0x443B8000u); }
	// 00153B4E mov dword ptr [0x0029FAB8], 0x00
	{ uint32_t ea = (uint32_t)(0x29FAB8u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00153B58 mov dword ptr [0x0029FABC], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FABCu); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00153B62 mov [0x0029FAC0], edx
	{ uint32_t ea = (uint32_t)(0x29FAC0u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00153B68 mov [0x0029FAC4], ecx
	{ uint32_t ea = (uint32_t)(0x29FAC4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00153B6E mov dword ptr [0x0029FACC], 0x21A428
	{ uint32_t ea = (uint32_t)(0x29FACCu); X86_MEM32(ea) = (uint32_t)(0x21A428u); }
	// 00153B78 mov [0x0029FAD0], eax
	{ uint32_t ea = (uint32_t)(0x29FAD0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153B7D mov dword ptr [0x0029FAD4], 0x3E4CCCCD
	{ uint32_t ea = (uint32_t)(0x29FAD4u); X86_MEM32(ea) = (uint32_t)(0x3E4CCCCDu); }
	// 00153B87 mov dword ptr [0x0029FAD8], 0x3E4CCCCD
	{ uint32_t ea = (uint32_t)(0x29FAD8u); X86_MEM32(ea) = (uint32_t)(0x3E4CCCCDu); }
	// 00153B91 mov dword ptr [0x0029FADC], 0x3E4CCCCD
	{ uint32_t ea = (uint32_t)(0x29FADCu); X86_MEM32(ea) = (uint32_t)(0x3E4CCCCDu); }
	// 00153B9B mov dword ptr [0x0029FAE0], 0x00
	{ uint32_t ea = (uint32_t)(0x29FAE0u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00153BA5 mov dword ptr [0x0029FAE4], 0x44160000
	{ uint32_t ea = (uint32_t)(0x29FAE4u); X86_MEM32(ea) = (uint32_t)(0x44160000u); }
	// 00153BAF mov dword ptr [0x0029FAE8], 0x00
	{ uint32_t ea = (uint32_t)(0x29FAE8u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00153BB9 mov dword ptr [0x0029FAEC], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FAECu); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00153BC3 mov [0x0029FAF0], edx
	{ uint32_t ea = (uint32_t)(0x29FAF0u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00153BC9 mov [0x0029FAF4], edi
	{ uint32_t ea = (uint32_t)(0x29FAF4u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153BCF mov dword ptr [0x0029FAFC], 0x21A438
	{ uint32_t ea = (uint32_t)(0x29FAFCu); X86_MEM32(ea) = (uint32_t)(0x21A438u); }
	// 00153BD9 mov [0x0029FB00], eax
	{ uint32_t ea = (uint32_t)(0x29FB00u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153BDE mov dword ptr [0x0029FB04], 0x3EE147AE
	{ uint32_t ea = (uint32_t)(0x29FB04u); X86_MEM32(ea) = (uint32_t)(0x3EE147AEu); }
	// 00153BE8 mov dword ptr [0x0029FB08], 0x3F028F5C
	{ uint32_t ea = (uint32_t)(0x29FB08u); X86_MEM32(ea) = (uint32_t)(0x3F028F5Cu); }
	// 00153BF2 mov dword ptr [0x0029FB0C], 0x3F028F5C
	{ uint32_t ea = (uint32_t)(0x29FB0Cu); X86_MEM32(ea) = (uint32_t)(0x3F028F5Cu); }
	// 00153BFC mov [0x0029FB10], edi
	{ uint32_t ea = (uint32_t)(0x29FB10u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153C02 mov dword ptr [0x0029FB14], 0x41F00000
	{ uint32_t ea = (uint32_t)(0x29FB14u); X86_MEM32(ea) = (uint32_t)(0x41F00000u); }
	// 00153C0C mov [0x0029FB18], edi
	{ uint32_t ea = (uint32_t)(0x29FB18u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153C12 mov dword ptr [0x0029FB1C], 0x3CA3D70A
	{ uint32_t ea = (uint32_t)(0x29FB1Cu); X86_MEM32(ea) = (uint32_t)(0x3CA3D70Au); }
	// 00153C1C mov [0x0029FB20], edx
	{ uint32_t ea = (uint32_t)(0x29FB20u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00153C22 mov [0x0029FB24], ecx
	{ uint32_t ea = (uint32_t)(0x29FB24u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00153C28 mov dword ptr [0x0029FB2C], 0x21A44C
	{ uint32_t ea = (uint32_t)(0x29FB2Cu); X86_MEM32(ea) = (uint32_t)(0x21A44Cu); }
	// 00153C32 mov [0x0029FB30], eax
	{ uint32_t ea = (uint32_t)(0x29FB30u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153C37 mov dword ptr [0x0029FB34], 0x3E6147AE
	{ uint32_t ea = (uint32_t)(0x29FB34u); X86_MEM32(ea) = (uint32_t)(0x3E6147AEu); }
	// 00153C41 mov dword ptr [0x0029FB38], 0x3E6147AE
	{ uint32_t ea = (uint32_t)(0x29FB38u); X86_MEM32(ea) = (uint32_t)(0x3E6147AEu); }
	// 00153C4B mov dword ptr [0x0029FB3C], 0x3E6147AE
	{ uint32_t ea = (uint32_t)(0x29FB3Cu); X86_MEM32(ea) = (uint32_t)(0x3E6147AEu); }
	// 00153C55 mov [0x0029FB40], edi
	{ uint32_t ea = (uint32_t)(0x29FB40u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153C5B mov dword ptr [0x0029FB44], 0x43960000
	{ uint32_t ea = (uint32_t)(0x29FB44u); X86_MEM32(ea) = (uint32_t)(0x43960000u); }
	// 00153C65 mov [0x0029FB48], edi
	{ uint32_t ea = (uint32_t)(0x29FB48u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153C6B mov dword ptr [0x0029FB4C], 0x3F000000
	{ uint32_t ea = (uint32_t)(0x29FB4Cu); X86_MEM32(ea) = (uint32_t)(0x3F000000u); }
	// 00153C75 mov [0x0029FB50], esi
	{ uint32_t ea = (uint32_t)(0x29FB50u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00153C7B mov [0x0029FB54], edi
	{ uint32_t ea = (uint32_t)(0x29FB54u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153C81 mov dword ptr [0x0029FB5C], 0x21A458
	{ uint32_t ea = (uint32_t)(0x29FB5Cu); X86_MEM32(ea) = (uint32_t)(0x21A458u); }
	// 00153C8B mov [0x0029FB60], eax
	{ uint32_t ea = (uint32_t)(0x29FB60u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153C90 mov dword ptr [0x0029FB64], 0x3E19999A
	{ uint32_t ea = (uint32_t)(0x29FB64u); X86_MEM32(ea) = (uint32_t)(0x3E19999Au); }
	// 00153C9A mov dword ptr [0x0029FB68], 0x3E19999A
	{ uint32_t ea = (uint32_t)(0x29FB68u); X86_MEM32(ea) = (uint32_t)(0x3E19999Au); }
	// 00153CA4 mov dword ptr [0x0029FB6C], 0x3E23D70A
	{ uint32_t ea = (uint32_t)(0x29FB6Cu); X86_MEM32(ea) = (uint32_t)(0x3E23D70Au); }
	// 00153CAE mov [0x0029FB70], edi
	{ uint32_t ea = (uint32_t)(0x29FB70u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153CB4 mov dword ptr [0x0029FB74], 0x43A68000
	{ uint32_t ea = (uint32_t)(0x29FB74u); X86_MEM32(ea) = (uint32_t)(0x43A68000u); }
	// 00153CBE mov [0x0029FB78], edi
	{ uint32_t ea = (uint32_t)(0x29FB78u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153CC4 mov dword ptr [0x0029FB7C], 0x3ECCCCCD
	{ uint32_t ea = (uint32_t)(0x29FB7Cu); X86_MEM32(ea) = (uint32_t)(0x3ECCCCCDu); }
	// 00153CCE mov [0x0029FB80], esi
	{ uint32_t ea = (uint32_t)(0x29FB80u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00153CD4 mov [0x0029FB84], ebx
	{ uint32_t ea = (uint32_t)(0x29FB84u); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
	// 00153CDA mov [0x0029FB88], ebp
	{ uint32_t ea = (uint32_t)(0x29FB88u); X86_MEM32(ea) = (uint32_t)(ctx.ebp); }
	// 00153CE0 mov dword ptr [0x0029FB8C], 0x21A468
	{ uint32_t ea = (uint32_t)(0x29FB8Cu); X86_MEM32(ea) = (uint32_t)(0x21A468u); }
	// 00153CEA mov [0x0029FB90], eax
	{ uint32_t ea = (uint32_t)(0x29FB90u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153CEF mov [0x0029FB94], edi
	{ uint32_t ea = (uint32_t)(0x29FB94u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153CF5 mov [0x0029FB98], edi
	{ uint32_t ea = (uint32_t)(0x29FB98u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153CFB mov ebp, [0x00267BC8]
	{ uint32_t ea = (uint32_t)(0x267BC8u); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 00153D01 mov [0x0029FC14], ebx
	{ uint32_t ea = (uint32_t)(0x29FC14u); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
	// 00153D07 mov ebx, [0x00267BD0]
	{ uint32_t ea = (uint32_t)(0x267BD0u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00153D0D mov [0x0029FC18], ebx
	{ uint32_t ea = (uint32_t)(0x29FC18u); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
	// 00153D13 mov ebx, [0x00267BD4]
	{ uint32_t ea = (uint32_t)(0x267BD4u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00153D19 mov [0x0029FB9C], edi
	{ uint32_t ea = (uint32_t)(0x29FB9Cu); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D1F mov [0x0029FBA0], edi
	{ uint32_t ea = (uint32_t)(0x29FBA0u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D25 mov [0x0029FBA8], edi
	{ uint32_t ea = (uint32_t)(0x29FBA8u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D2B mov [0x0029FBB8], ebp
	{ uint32_t ea = (uint32_t)(0x29FBB8u); X86_MEM32(ea) = (uint32_t)(ctx.ebp); }
	// 00153D31 mov ebp, [0x00267BCC]
	{ uint32_t ea = (uint32_t)(0x267BCCu); ctx.ebp = (uint32_t)(X86_MEM32(ea)); }
	// 00153D37 mov [0x0029FBD0], edi
	{ uint32_t ea = (uint32_t)(0x29FBD0u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D3D mov [0x0029FBD8], edi
	{ uint32_t ea = (uint32_t)(0x29FBD8u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D43 mov [0x0029FBDC], edi
	{ uint32_t ea = (uint32_t)(0x29FBDCu); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D49 mov [0x0029FC00], edi
	{ uint32_t ea = (uint32_t)(0x29FC00u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D4F mov [0x0029FC08], edi
	{ uint32_t ea = (uint32_t)(0x29FC08u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D55 mov [0x0029FC30], edi
	{ uint32_t ea = (uint32_t)(0x29FC30u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D5B mov [0x0029FC38], edi
	{ uint32_t ea = (uint32_t)(0x29FC38u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D61 mov [0x0029FC48], ebx
	{ uint32_t ea = (uint32_t)(0x29FC48u); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
	// 00153D67 mov ebx, [0x00267BD8]
	{ uint32_t ea = (uint32_t)(0x267BD8u); ctx.ebx = (uint32_t)(X86_MEM32(ea)); }
	// 00153D6D mov [0x0029FC60], edi
	{ uint32_t ea = (uint32_t)(0x29FC60u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D73 mov [0x0029FC68], edi
	{ uint32_t ea = (uint32_t)(0x29FC68u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D79 mov [0x0029FC90], edi
	{ uint32_t ea = (uint32_t)(0x29FC90u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D7F mov [0x0029FC98], edi
	{ uint32_t ea = (uint32_t)(0x29FC98u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D85 mov [0x0029FCA4], edi
	{ uint32_t ea = (uint32_t)(0x29FCA4u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153D8B mov edi, [0x00267BDC]
	{ uint32_t ea = (uint32_t)(0x267BDCu); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00153D91 mov dword ptr [0x0029FBA4], 0x43910000
	{ uint32_t ea = (uint32_t)(0x29FBA4u); X86_MEM32(ea) = (uint32_t)(0x43910000u); }
	// 00153D9B mov dword ptr [0x0029FBAC], 0x3F19999A
	{ uint32_t ea = (uint32_t)(0x29FBACu); X86_MEM32(ea) = (uint32_t)(0x3F19999Au); }
	// 00153DA5 mov [0x0029FBB0], esi
	{ uint32_t ea = (uint32_t)(0x29FBB0u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00153DAB mov [0x0029FBB4], ecx
	{ uint32_t ea = (uint32_t)(0x29FBB4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00153DB1 mov dword ptr [0x0029FBBC], 0x21A474
	{ uint32_t ea = (uint32_t)(0x29FBBCu); X86_MEM32(ea) = (uint32_t)(0x21A474u); }
	// 00153DBB mov [0x0029FBC0], eax
	{ uint32_t ea = (uint32_t)(0x29FBC0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153DC0 mov dword ptr [0x0029FBC4], 0x3F170A3D
	{ uint32_t ea = (uint32_t)(0x29FBC4u); X86_MEM32(ea) = (uint32_t)(0x3F170A3Du); }
	// 00153DCA mov dword ptr [0x0029FBC8], 0x3EFAE148
	{ uint32_t ea = (uint32_t)(0x29FBC8u); X86_MEM32(ea) = (uint32_t)(0x3EFAE148u); }
	// 00153DD4 mov dword ptr [0x0029FBCC], 0x3E851EB8
	{ uint32_t ea = (uint32_t)(0x29FBCCu); X86_MEM32(ea) = (uint32_t)(0x3E851EB8u); }
	// 00153DDE mov dword ptr [0x0029FBD4], 0x443B8000
	{ uint32_t ea = (uint32_t)(0x29FBD4u); X86_MEM32(ea) = (uint32_t)(0x443B8000u); }
	// 00153DE8 mov [0x0029FBE0], edx
	{ uint32_t ea = (uint32_t)(0x29FBE0u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00153DEE mov [0x0029FBE4], ecx
	{ uint32_t ea = (uint32_t)(0x29FBE4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00153DF4 mov [0x0029FBE8], ebp
	{ uint32_t ea = (uint32_t)(0x29FBE8u); X86_MEM32(ea) = (uint32_t)(ctx.ebp); }
	// 00153DFA mov dword ptr [0x0029FBEC], 0x21A488
	{ uint32_t ea = (uint32_t)(0x29FBECu); X86_MEM32(ea) = (uint32_t)(0x21A488u); }
	// 00153E04 mov [0x0029FBF0], eax
	{ uint32_t ea = (uint32_t)(0x29FBF0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153E09 mov dword ptr [0x0029FBF4], 0x3F47AE14
	{ uint32_t ea = (uint32_t)(0x29FBF4u); X86_MEM32(ea) = (uint32_t)(0x3F47AE14u); }
	// 00153E13 mov dword ptr [0x0029FBF8], 0x3F47AE14
	{ uint32_t ea = (uint32_t)(0x29FBF8u); X86_MEM32(ea) = (uint32_t)(0x3F47AE14u); }
	// 00153E1D mov dword ptr [0x0029FBFC], 0x3F47AE14
	{ uint32_t ea = (uint32_t)(0x29FBFCu); X86_MEM32(ea) = (uint32_t)(0x3F47AE14u); }
	// 00153E27 mov dword ptr [0x0029FC04], 0x43C80000
	{ uint32_t ea = (uint32_t)(0x29FC04u); X86_MEM32(ea) = (uint32_t)(0x43C80000u); }
	// 00153E31 mov dword ptr [0x0029FC0C], 0x3ECCCCCD
	{ uint32_t ea = (uint32_t)(0x29FC0Cu); X86_MEM32(ea) = (uint32_t)(0x3ECCCCCDu); }
	// 00153E3B mov [0x0029FC10], edx
	{ uint32_t ea = (uint32_t)(0x29FC10u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00153E41 mov dword ptr [0x0029FC1C], 0x21A498
	{ uint32_t ea = (uint32_t)(0x29FC1Cu); X86_MEM32(ea) = (uint32_t)(0x21A498u); }
	// 00153E4B mov [0x0029FC20], eax
	{ uint32_t ea = (uint32_t)(0x29FC20u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153E50 mov dword ptr [0x0029FC24], 0x3F733333
	{ uint32_t ea = (uint32_t)(0x29FC24u); X86_MEM32(ea) = (uint32_t)(0x3F733333u); }
	// 00153E5A mov dword ptr [0x0029FC28], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FC28u); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00153E64 mov dword ptr [0x0029FC2C], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FC2Cu); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00153E6E mov dword ptr [0x0029FC34], 0x44598000
	{ uint32_t ea = (uint32_t)(0x29FC34u); X86_MEM32(ea) = (uint32_t)(0x44598000u); }
	// 00153E78 mov dword ptr [0x0029FC3C], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FC3Cu); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00153E82 mov [0x0029FC40], edx
	{ uint32_t ea = (uint32_t)(0x29FC40u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00153E88 mov [0x0029FC44], ecx
	{ uint32_t ea = (uint32_t)(0x29FC44u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00153E8E mov dword ptr [0x0029FC4C], 0x21A4A4
	{ uint32_t ea = (uint32_t)(0x29FC4Cu); X86_MEM32(ea) = (uint32_t)(0x21A4A4u); }
	// 00153E98 mov [0x0029FC50], eax
	{ uint32_t ea = (uint32_t)(0x29FC50u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153E9D mov dword ptr [0x0029FC54], 0x3EE147AE
	{ uint32_t ea = (uint32_t)(0x29FC54u); X86_MEM32(ea) = (uint32_t)(0x3EE147AEu); }
	// 00153EA7 mov dword ptr [0x0029FC58], 0x3F028F5C
	{ uint32_t ea = (uint32_t)(0x29FC58u); X86_MEM32(ea) = (uint32_t)(0x3F028F5Cu); }
	// 00153EB1 mov dword ptr [0x0029FC5C], 0x3F028F5C
	{ uint32_t ea = (uint32_t)(0x29FC5Cu); X86_MEM32(ea) = (uint32_t)(0x3F028F5Cu); }
	// 00153EBB mov dword ptr [0x0029FC64], 0x41700000
	{ uint32_t ea = (uint32_t)(0x29FC64u); X86_MEM32(ea) = (uint32_t)(0x41700000u); }
	// 00153EC5 mov dword ptr [0x0029FC6C], 0x3C23D70A
	{ uint32_t ea = (uint32_t)(0x29FC6Cu); X86_MEM32(ea) = (uint32_t)(0x3C23D70Au); }
	// 00153ECF mov [0x0029FC70], edx
	{ uint32_t ea = (uint32_t)(0x29FC70u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00153ED5 mov [0x0029FC74], ecx
	{ uint32_t ea = (uint32_t)(0x29FC74u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00153EDB mov [0x0029FC78], ebx
	{ uint32_t ea = (uint32_t)(0x29FC78u); X86_MEM32(ea) = (uint32_t)(ctx.ebx); }
	// 00153EE1 mov dword ptr [0x0029FC7C], 0x21A4B4
	{ uint32_t ea = (uint32_t)(0x29FC7Cu); X86_MEM32(ea) = (uint32_t)(0x21A4B4u); }
	// 00153EEB mov [0x0029FC80], eax
	{ uint32_t ea = (uint32_t)(0x29FC80u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153EF0 mov dword ptr [0x0029FC84], 0x3E4CCCCD
	{ uint32_t ea = (uint32_t)(0x29FC84u); X86_MEM32(ea) = (uint32_t)(0x3E4CCCCDu); }
	// 00153EFA mov dword ptr [0x0029FC88], 0x3E4CCCCD
	{ uint32_t ea = (uint32_t)(0x29FC88u); X86_MEM32(ea) = (uint32_t)(0x3E4CCCCDu); }
	// 00153F04 mov dword ptr [0x0029FC8C], 0x3E4CCCCD
	{ uint32_t ea = (uint32_t)(0x29FC8Cu); X86_MEM32(ea) = (uint32_t)(0x3E4CCCCDu); }
	// 00153F0E mov dword ptr [0x0029FC94], 0x44160000
	{ uint32_t ea = (uint32_t)(0x29FC94u); X86_MEM32(ea) = (uint32_t)(0x44160000u); }
	// 00153F18 mov dword ptr [0x0029FC9C], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FC9Cu); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00153F22 mov [0x0029FCA0], edx
	{ uint32_t ea = (uint32_t)(0x29FCA0u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00153F28 mov [0x0029FCA8], edi
	{ uint32_t ea = (uint32_t)(0x29FCA8u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153F2E mov dword ptr [0x0029FCAC], 0x21A4C4
	{ uint32_t ea = (uint32_t)(0x29FCACu); X86_MEM32(ea) = (uint32_t)(0x21A4C4u); }
	// 00153F38 mov [0x0029FCB0], eax
	{ uint32_t ea = (uint32_t)(0x29FCB0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153F3D mov dword ptr [0x0029FCB4], 0x3F5C28F6
	{ uint32_t ea = (uint32_t)(0x29FCB4u); X86_MEM32(ea) = (uint32_t)(0x3F5C28F6u); }
	// 00153F47 mov dword ptr [0x0029FCB8], 0x3F5C28F6
	{ uint32_t ea = (uint32_t)(0x29FCB8u); X86_MEM32(ea) = (uint32_t)(0x3F5C28F6u); }
	// 00153F51 mov dword ptr [0x0029FCBC], 0x3F7AE148
	{ uint32_t ea = (uint32_t)(0x29FCBCu); X86_MEM32(ea) = (uint32_t)(0x3F7AE148u); }
	// 00153F5B mov dword ptr [0x0029FCC0], 0x42C80000
	{ uint32_t ea = (uint32_t)(0x29FCC0u); X86_MEM32(ea) = (uint32_t)(0x42C80000u); }
	// 00153F65 mov dword ptr [0x0029FCC4], 0x43DC0000
	{ uint32_t ea = (uint32_t)(0x29FCC4u); X86_MEM32(ea) = (uint32_t)(0x43DC0000u); }
	// 00153F6F mov edi, [0x00267BE0]
	{ uint32_t ea = (uint32_t)(0x267BE0u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00153F75 mov [0x0029FCD8], edi
	{ uint32_t ea = (uint32_t)(0x29FCD8u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153F7B mov edi, [0x00267BE4]
	{ uint32_t ea = (uint32_t)(0x267BE4u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00153F81 mov [0x0029FD08], edi
	{ uint32_t ea = (uint32_t)(0x29FD08u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153F87 mov edi, [0x00267BE8]
	{ uint32_t ea = (uint32_t)(0x267BE8u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00153F8D mov [0x0029FD38], edi
	{ uint32_t ea = (uint32_t)(0x29FD38u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153F93 mov edi, [0x00267BEC]
	{ uint32_t ea = (uint32_t)(0x267BECu); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00153F99 mov [0x0029FD68], edi
	{ uint32_t ea = (uint32_t)(0x29FD68u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153F9F mov edi, [0x00267BF0]
	{ uint32_t ea = (uint32_t)(0x267BF0u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00153FA5 mov [0x0029FD98], edi
	{ uint32_t ea = (uint32_t)(0x29FD98u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 00153FAB mov edi, [0x00267BF4]
	{ uint32_t ea = (uint32_t)(0x267BF4u); ctx.edi = (uint32_t)(X86_MEM32(ea)); }
	// 00153FB1 mov dword ptr [0x0029FCC8], 0x00
	{ uint32_t ea = (uint32_t)(0x29FCC8u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00153FBB mov dword ptr [0x0029FCCC], 0x3F000000
	{ uint32_t ea = (uint32_t)(0x29FCCCu); X86_MEM32(ea) = (uint32_t)(0x3F000000u); }
	// 00153FC5 mov [0x0029FCD0], edx
	{ uint32_t ea = (uint32_t)(0x29FCD0u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00153FCB mov [0x0029FCD4], ecx
	{ uint32_t ea = (uint32_t)(0x29FCD4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00153FD1 mov dword ptr [0x0029FCDC], 0x21A4D0
	{ uint32_t ea = (uint32_t)(0x29FCDCu); X86_MEM32(ea) = (uint32_t)(0x21A4D0u); }
	// 00153FDB mov [0x0029FCE0], eax
	{ uint32_t ea = (uint32_t)(0x29FCE0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00153FE0 mov dword ptr [0x0029FCE4], 0x00
	{ uint32_t ea = (uint32_t)(0x29FCE4u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00153FEA mov dword ptr [0x0029FCE8], 0x00
	{ uint32_t ea = (uint32_t)(0x29FCE8u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00153FF4 mov dword ptr [0x0029FCEC], 0x00
	{ uint32_t ea = (uint32_t)(0x29FCECu); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00153FFE mov dword ptr [0x0029FCF0], 0x00
	{ uint32_t ea = (uint32_t)(0x29FCF0u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00154008 mov dword ptr [0x0029FCF4], 0x42200000
	{ uint32_t ea = (uint32_t)(0x29FCF4u); X86_MEM32(ea) = (uint32_t)(0x42200000u); }
	// 00154012 mov dword ptr [0x0029FCF8], 0x00
	{ uint32_t ea = (uint32_t)(0x29FCF8u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 0015401C mov dword ptr [0x0029FCFC], 0x3D4CCCCD
	{ uint32_t ea = (uint32_t)(0x29FCFCu); X86_MEM32(ea) = (uint32_t)(0x3D4CCCCDu); }
	// 00154026 mov [0x0029FD00], esi
	{ uint32_t ea = (uint32_t)(0x29FD00u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 0015402C mov [0x0029FD04], ecx
	{ uint32_t ea = (uint32_t)(0x29FD04u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00154032 mov dword ptr [0x0029FD0C], 0x21A4E0
	{ uint32_t ea = (uint32_t)(0x29FD0Cu); X86_MEM32(ea) = (uint32_t)(0x21A4E0u); }
	// 0015403C mov [0x0029FD10], eax
	{ uint32_t ea = (uint32_t)(0x29FD10u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154041 mov dword ptr [0x0029FD14], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FD14u); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 0015404B mov dword ptr [0x0029FD18], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FD18u); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00154055 mov dword ptr [0x0029FD1C], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FD1Cu); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 0015405F mov dword ptr [0x0029FD20], 0x00
	{ uint32_t ea = (uint32_t)(0x29FD20u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00154069 mov dword ptr [0x0029FD24], 0x447A0000
	{ uint32_t ea = (uint32_t)(0x29FD24u); X86_MEM32(ea) = (uint32_t)(0x447A0000u); }
	// 00154073 mov dword ptr [0x0029FD28], 0x00
	{ uint32_t ea = (uint32_t)(0x29FD28u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 0015407D mov dword ptr [0x0029FD2C], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FD2Cu); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00154087 mov [0x0029FD30], edx
	{ uint32_t ea = (uint32_t)(0x29FD30u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015408D mov [0x0029FD34], ecx
	{ uint32_t ea = (uint32_t)(0x29FD34u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00154093 mov dword ptr [0x0029FD3C], 0x21A4EC
	{ uint32_t ea = (uint32_t)(0x29FD3Cu); X86_MEM32(ea) = (uint32_t)(0x21A4ECu); }
	// 0015409D mov [0x0029FD40], eax
	{ uint32_t ea = (uint32_t)(0x29FD40u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001540A2 mov dword ptr [0x0029FD44], 0x3F47AE14
	{ uint32_t ea = (uint32_t)(0x29FD44u); X86_MEM32(ea) = (uint32_t)(0x3F47AE14u); }
	// 001540AC mov dword ptr [0x0029FD48], 0x3F47AE14
	{ uint32_t ea = (uint32_t)(0x29FD48u); X86_MEM32(ea) = (uint32_t)(0x3F47AE14u); }
	// 001540B6 mov dword ptr [0x0029FD4C], 0x3F47AE14
	{ uint32_t ea = (uint32_t)(0x29FD4Cu); X86_MEM32(ea) = (uint32_t)(0x3F47AE14u); }
	// 001540C0 mov dword ptr [0x0029FD50], 0x00
	{ uint32_t ea = (uint32_t)(0x29FD50u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001540CA mov dword ptr [0x0029FD54], 0x43C80000
	{ uint32_t ea = (uint32_t)(0x29FD54u); X86_MEM32(ea) = (uint32_t)(0x43C80000u); }
	// 001540D4 mov dword ptr [0x0029FD58], 0x00
	{ uint32_t ea = (uint32_t)(0x29FD58u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001540DE mov dword ptr [0x0029FD5C], 0x3ECCCCCD
	{ uint32_t ea = (uint32_t)(0x29FD5Cu); X86_MEM32(ea) = (uint32_t)(0x3ECCCCCDu); }
	// 001540E8 mov [0x0029FD60], edx
	{ uint32_t ea = (uint32_t)(0x29FD60u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 001540EE mov [0x0029FD64], ecx
	{ uint32_t ea = (uint32_t)(0x29FD64u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001540F4 mov dword ptr [0x0029FD6C], 0x21A4FC
	{ uint32_t ea = (uint32_t)(0x29FD6Cu); X86_MEM32(ea) = (uint32_t)(0x21A4FCu); }
	// 001540FE mov [0x0029FD70], eax
	{ uint32_t ea = (uint32_t)(0x29FD70u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154103 mov dword ptr [0x0029FD74], 0x00
	{ uint32_t ea = (uint32_t)(0x29FD74u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 0015410D mov dword ptr [0x0029FD78], 0x00
	{ uint32_t ea = (uint32_t)(0x29FD78u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00154117 mov dword ptr [0x0029FD7C], 0x00
	{ uint32_t ea = (uint32_t)(0x29FD7Cu); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00154121 mov dword ptr [0x0029FD80], 0x447A0000
	{ uint32_t ea = (uint32_t)(0x29FD80u); X86_MEM32(ea) = (uint32_t)(0x447A0000u); }
	// 0015412B mov dword ptr [0x0029FD84], 0x447A0000
	{ uint32_t ea = (uint32_t)(0x29FD84u); X86_MEM32(ea) = (uint32_t)(0x447A0000u); }
	// 00154135 mov dword ptr [0x0029FD88], 0x00
	{ uint32_t ea = (uint32_t)(0x29FD88u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 0015413F mov dword ptr [0x0029FD8C], 0x00
	{ uint32_t ea = (uint32_t)(0x29FD8Cu); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00154149 mov [0x0029FD90], edx
	{ uint32_t ea = (uint32_t)(0x29FD90u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015414F mov [0x0029FD94], ecx
	{ uint32_t ea = (uint32_t)(0x29FD94u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00154155 mov dword ptr [0x0029FD9C], 0x21A50C
	{ uint32_t ea = (uint32_t)(0x29FD9Cu); X86_MEM32(ea) = (uint32_t)(0x21A50Cu); }
	// 0015415F mov [0x0029FDA0], eax
	{ uint32_t ea = (uint32_t)(0x29FDA0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154164 mov dword ptr [0x0029FDA4], 0x00
	{ uint32_t ea = (uint32_t)(0x29FDA4u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 0015416E mov dword ptr [0x0029FDA8], 0x00
	{ uint32_t ea = (uint32_t)(0x29FDA8u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00154178 mov dword ptr [0x0029FDAC], 0x00
	{ uint32_t ea = (uint32_t)(0x29FDACu); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00154182 mov dword ptr [0x0029FDB0], 0x00
	{ uint32_t ea = (uint32_t)(0x29FDB0u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 0015418C mov dword ptr [0x0029FDB4], 0x43FA0000
	{ uint32_t ea = (uint32_t)(0x29FDB4u); X86_MEM32(ea) = (uint32_t)(0x43FA0000u); }
	// 00154196 mov dword ptr [0x0029FDB8], 0x00
	{ uint32_t ea = (uint32_t)(0x29FDB8u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001541A0 mov dword ptr [0x0029FDBC], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FDBCu); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 001541AA mov [0x0029FDC0], esi
	{ uint32_t ea = (uint32_t)(0x29FDC0u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 001541B0 mov [0x0029FDC4], ecx
	{ uint32_t ea = (uint32_t)(0x29FDC4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001541B6 mov [0x0029FDC8], edi
	{ uint32_t ea = (uint32_t)(0x29FDC8u); X86_MEM32(ea) = (uint32_t)(ctx.edi); }
	// 001541BC mov dword ptr [0x0029FDCC], 0x21A518
	{ uint32_t ea = (uint32_t)(0x29FDCCu); X86_MEM32(ea) = (uint32_t)(0x21A518u); }
	// 001541C6 mov [0x0029FDD0], eax
	{ uint32_t ea = (uint32_t)(0x29FDD0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001541CB mov dword ptr [0x0029FDD4], 0x3D8F5C29
	{ uint32_t ea = (uint32_t)(0x29FDD4u); X86_MEM32(ea) = (uint32_t)(0x3D8F5C29u); }
	// 001541D5 mov dword ptr [0x0029FDD8], 0x3DA3D70A
	{ uint32_t ea = (uint32_t)(0x29FDD8u); X86_MEM32(ea) = (uint32_t)(0x3DA3D70Au); }
	// 001541DF mov dword ptr [0x0029FDDC], 0x3E23D70A
	{ uint32_t ea = (uint32_t)(0x29FDDCu); X86_MEM32(ea) = (uint32_t)(0x3E23D70Au); }
	// 001541E9 mov dword ptr [0x0029FDE0], 0x00
	{ uint32_t ea = (uint32_t)(0x29FDE0u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001541F3 mov dword ptr [0x0029FDE4], 0x43C80000
	{ uint32_t ea = (uint32_t)(0x29FDE4u); X86_MEM32(ea) = (uint32_t)(0x43C80000u); }
	// 001541FD mov dword ptr [0x0029FDE8], 0x00
	{ uint32_t ea = (uint32_t)(0x29FDE8u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00154207 mov dword ptr [0x0029FDEC], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FDECu); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00154211 mov [0x0029FDF0], esi
	{ uint32_t ea = (uint32_t)(0x29FDF0u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00154217 mov esi, [0x00267BF8]
	{ uint32_t ea = (uint32_t)(0x267BF8u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 0015421D mov [0x0029FDF8], esi
	{ uint32_t ea = (uint32_t)(0x29FDF8u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 00154223 mov esi, [0x00267BFC]
	{ uint32_t ea = (uint32_t)(0x267BFCu); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00154229 mov [0x0029FE28], esi
	{ uint32_t ea = (uint32_t)(0x29FE28u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 0015422F mov esi, [0x00267C00]
	{ uint32_t ea = (uint32_t)(0x267C00u); ctx.esi = (uint32_t)(X86_MEM32(ea)); }
	// 00154235 pop edi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.edi = (uint32_t)(v); }
	// 00154236 mov [0x0029FE58], esi
	{ uint32_t ea = (uint32_t)(0x29FE58u); X86_MEM32(ea) = (uint32_t)(ctx.esi); }
	// 0015423C pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 0015423D pop ebp
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebp = (uint32_t)(v); }
	// 0015423E mov [0x0029FDF4], ecx
	{ uint32_t ea = (uint32_t)(0x29FDF4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00154244 mov dword ptr [0x0029FDFC], 0x21A524
	{ uint32_t ea = (uint32_t)(0x29FDFCu); X86_MEM32(ea) = (uint32_t)(0x21A524u); }
	// 0015424E mov [0x0029FE00], eax
	{ uint32_t ea = (uint32_t)(0x29FE00u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154253 mov dword ptr [0x0029FE04], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FE04u); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 0015425D mov dword ptr [0x0029FE08], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FE08u); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00154267 mov dword ptr [0x0029FE0C], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FE0Cu); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00154271 mov dword ptr [0x0029FE10], 0x00
	{ uint32_t ea = (uint32_t)(0x29FE10u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 0015427B mov dword ptr [0x0029FE14], 0x43FA0000
	{ uint32_t ea = (uint32_t)(0x29FE14u); X86_MEM32(ea) = (uint32_t)(0x43FA0000u); }
	// 00154285 mov dword ptr [0x0029FE18], 0x00
	{ uint32_t ea = (uint32_t)(0x29FE18u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 0015428F mov dword ptr [0x0029FE1C], 0x3F000000
	{ uint32_t ea = (uint32_t)(0x29FE1Cu); X86_MEM32(ea) = (uint32_t)(0x3F000000u); }
	// 00154299 mov [0x0029FE20], edx
	{ uint32_t ea = (uint32_t)(0x29FE20u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 0015429F mov [0x0029FE24], ecx
	{ uint32_t ea = (uint32_t)(0x29FE24u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001542A5 mov dword ptr [0x0029FE2C], 0x21A534
	{ uint32_t ea = (uint32_t)(0x29FE2Cu); X86_MEM32(ea) = (uint32_t)(0x21A534u); }
	// 001542AF mov [0x0029FE30], eax
	{ uint32_t ea = (uint32_t)(0x29FE30u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001542B4 mov dword ptr [0x0029FE34], 0x3F170A3D
	{ uint32_t ea = (uint32_t)(0x29FE34u); X86_MEM32(ea) = (uint32_t)(0x3F170A3Du); }
	// 001542BE mov dword ptr [0x0029FE38], 0x3EFAE148
	{ uint32_t ea = (uint32_t)(0x29FE38u); X86_MEM32(ea) = (uint32_t)(0x3EFAE148u); }
	// 001542C8 mov dword ptr [0x0029FE3C], 0x3E851EB8
	{ uint32_t ea = (uint32_t)(0x29FE3Cu); X86_MEM32(ea) = (uint32_t)(0x3E851EB8u); }
	// 001542D2 mov dword ptr [0x0029FE40], 0x00
	{ uint32_t ea = (uint32_t)(0x29FE40u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001542DC mov dword ptr [0x0029FE44], 0x443B8000
	{ uint32_t ea = (uint32_t)(0x29FE44u); X86_MEM32(ea) = (uint32_t)(0x443B8000u); }
	// 001542E6 mov dword ptr [0x0029FE48], 0x00
	{ uint32_t ea = (uint32_t)(0x29FE48u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001542F0 mov dword ptr [0x0029FE4C], 0x00
	{ uint32_t ea = (uint32_t)(0x29FE4Cu); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 001542FA mov [0x0029FE50], edx
	{ uint32_t ea = (uint32_t)(0x29FE50u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00154300 mov [0x0029FE54], ecx
	{ uint32_t ea = (uint32_t)(0x29FE54u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00154306 mov dword ptr [0x0029FE5C], 0x21A544
	{ uint32_t ea = (uint32_t)(0x29FE5Cu); X86_MEM32(ea) = (uint32_t)(0x21A544u); }
	// 00154310 mov [0x0029FE60], eax
	{ uint32_t ea = (uint32_t)(0x29FE60u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154315 mov dword ptr [0x0029FE64], 0x3F733333
	{ uint32_t ea = (uint32_t)(0x29FE64u); X86_MEM32(ea) = (uint32_t)(0x3F733333u); }
	// 0015431F mov dword ptr [0x0029FE68], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FE68u); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00154329 mov dword ptr [0x0029FE6C], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FE6Cu); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 00154333 mov dword ptr [0x0029FE70], 0x00
	{ uint32_t ea = (uint32_t)(0x29FE70u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 0015433D mov dword ptr [0x0029FE74], 0x44598000
	{ uint32_t ea = (uint32_t)(0x29FE74u); X86_MEM32(ea) = (uint32_t)(0x44598000u); }
	// 00154347 mov dword ptr [0x0029FE78], 0x00
	{ uint32_t ea = (uint32_t)(0x29FE78u); X86_MEM32(ea) = (uint32_t)(0x0u); }
	// 00154351 mov dword ptr [0x0029FE7C], 0x3F800000
	{ uint32_t ea = (uint32_t)(0x29FE7Cu); X86_MEM32(ea) = (uint32_t)(0x3F800000u); }
	// 0015435B mov [0x0029FE80], edx
	{ uint32_t ea = (uint32_t)(0x29FE80u); X86_MEM32(ea) = (uint32_t)(ctx.edx); }
	// 00154361 mov [0x0029FE84], ecx
	{ uint32_t ea = (uint32_t)(0x29FE84u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00154367 pop ebx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ebx = (uint32_t)(v); }
	// 00154368 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00153AB0, __imp__sub_00153AB0)

X86_FUNC(__imp__sub_00154370) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154370 fld [0x001FAF20]
	{ uint32_t ea = (uint32_t)(0x1FAF20u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154376 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154378 fstp [0x0029FA80]
	{ uint32_t ea = (uint32_t)(0x29FA80u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015437E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154370, __imp__sub_00154370)

X86_FUNC(__imp__sub_00154380) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154380 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154386 fdiv [0x001FAF20]
	{ uint32_t ea = (uint32_t)(0x1FAF20u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015438C fstp [0x0029FA74]
	{ uint32_t ea = (uint32_t)(0x29FA74u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154392 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154380, __imp__sub_00154380)

X86_FUNC(__imp__sub_001543A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001543A0 fld [0x001FAF20]
	{ uint32_t ea = (uint32_t)(0x1FAF20u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001543A6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001543AC fstp [0x0029FA78]
	{ uint32_t ea = (uint32_t)(0x29FA78u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001543B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001543A0, __imp__sub_001543A0)

X86_FUNC(__imp__sub_001543C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001543C0 fld [0x001FAF20]
	{ uint32_t ea = (uint32_t)(0x1FAF20u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001543C6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001543CC fstp [0x0029FA70]
	{ uint32_t ea = (uint32_t)(0x29FA70u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001543D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001543C0, __imp__sub_001543C0)

X86_FUNC(__imp__sub_001543E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001543E0 mov eax, [0x001FAF2C]
	{ uint32_t ea = (uint32_t)(0x1FAF2Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001543E5 mov [0x0029FA7C], eax
	{ uint32_t ea = (uint32_t)(0x29FA7Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001543EA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001543E0, __imp__sub_001543E0)

X86_FUNC(__imp__sub_001543F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001543F0 fld [0x001FAF10]
	{ uint32_t ea = (uint32_t)(0x1FAF10u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001543F6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001543F8 fstp [0x0029FA6C]
	{ uint32_t ea = (uint32_t)(0x29FA6Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001543FE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001543F0, __imp__sub_001543F0)

X86_FUNC(__imp__sub_00154400) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154400 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154406 fdiv [0x001FAF10]
	{ uint32_t ea = (uint32_t)(0x1FAF10u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015440C fstp [0x0029FA60]
	{ uint32_t ea = (uint32_t)(0x29FA60u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154412 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154400, __imp__sub_00154400)

X86_FUNC(__imp__sub_00154420) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154420 fld [0x001FAF10]
	{ uint32_t ea = (uint32_t)(0x1FAF10u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154426 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015442C fstp [0x0029FA64]
	{ uint32_t ea = (uint32_t)(0x29FA64u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154432 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154420, __imp__sub_00154420)

X86_FUNC(__imp__sub_00154440) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154440 fld [0x001FAF10]
	{ uint32_t ea = (uint32_t)(0x1FAF10u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154446 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015444C fstp [0x0029FA5C]
	{ uint32_t ea = (uint32_t)(0x29FA5Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154452 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154440, __imp__sub_00154440)

X86_FUNC(__imp__sub_00154460) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154460 mov eax, [0x001FAF1C]
	{ uint32_t ea = (uint32_t)(0x1FAF1Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154465 mov [0x0029FA68], eax
	{ uint32_t ea = (uint32_t)(0x29FA68u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015446A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154460, __imp__sub_00154460)

X86_FUNC(__imp__sub_00154470) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154470 fld [0x001FAEFC]
	{ uint32_t ea = (uint32_t)(0x1FAEFCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154476 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154478 fstp [0x0029FA4C]
	{ uint32_t ea = (uint32_t)(0x29FA4Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015447E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154470, __imp__sub_00154470)

X86_FUNC(__imp__sub_00154480) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154480 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154486 fdiv [0x001FAEFC]
	{ uint32_t ea = (uint32_t)(0x1FAEFCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015448C fstp [0x0029FA34]
	{ uint32_t ea = (uint32_t)(0x29FA34u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154492 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154480, __imp__sub_00154480)

X86_FUNC(__imp__sub_001544A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001544A0 fld [0x001FAEFC]
	{ uint32_t ea = (uint32_t)(0x1FAEFCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001544A6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001544AC fstp [0x0029FA38]
	{ uint32_t ea = (uint32_t)(0x29FA38u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001544B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001544A0, __imp__sub_001544A0)

X86_FUNC(__imp__sub_001544C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001544C0 fld [0x001FAEFC]
	{ uint32_t ea = (uint32_t)(0x1FAEFCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001544C6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001544CC fstp [0x0029FA24]
	{ uint32_t ea = (uint32_t)(0x29FA24u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001544D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001544C0, __imp__sub_001544C0)

X86_FUNC(__imp__sub_001544E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001544E0 mov eax, [0x001FAF08]
	{ uint32_t ea = (uint32_t)(0x1FAF08u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001544E5 mov [0x0029FA48], eax
	{ uint32_t ea = (uint32_t)(0x29FA48u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001544EA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001544E0, __imp__sub_001544E0)

X86_FUNC(__imp__sub_001544F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001544F0 push 0x15B0E0
	{ uint32_t v = (uint32_t)(0x15B0E0u); X86_PUSH32(v); }
	// 001544F5 call 0x00028443
	X86_PUSH32(0x1544FAu); sub_00028443(ctx, base);
	// 001544FA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001544FB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001544F0, __imp__sub_001544F0)

X86_FUNC(__imp__sub_00154500) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154500 push 0x15B0F0
	{ uint32_t v = (uint32_t)(0x15B0F0u); X86_PUSH32(v); }
	// 00154505 call 0x00028443
	X86_PUSH32(0x15450Au); sub_00028443(ctx, base);
	// 0015450A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015450B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154500, __imp__sub_00154500)

X86_FUNC(__imp__sub_00154510) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154510 push 0x15B100
	{ uint32_t v = (uint32_t)(0x15B100u); X86_PUSH32(v); }
	// 00154515 call 0x00028443
	X86_PUSH32(0x15451Au); sub_00028443(ctx, base);
	// 0015451A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015451B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154510, __imp__sub_00154510)

X86_FUNC(__imp__sub_00154520) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154520 push 0x15B110
	{ uint32_t v = (uint32_t)(0x15B110u); X86_PUSH32(v); }
	// 00154525 call 0x00028443
	X86_PUSH32(0x15452Au); sub_00028443(ctx, base);
	// 0015452A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015452B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154520, __imp__sub_00154520)

X86_FUNC(__imp__sub_00154530) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154530 fld [0x001FAEEC]
	{ uint32_t ea = (uint32_t)(0x1FAEECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154536 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154538 fstp [0x0029F9D4]
	{ uint32_t ea = (uint32_t)(0x29F9D4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015453E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154530, __imp__sub_00154530)

X86_FUNC(__imp__sub_00154540) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154540 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154546 fdiv [0x001FAEEC]
	{ uint32_t ea = (uint32_t)(0x1FAEECu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015454C fstp [0x0029F9C8]
	{ uint32_t ea = (uint32_t)(0x29F9C8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154552 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154540, __imp__sub_00154540)

X86_FUNC(__imp__sub_00154560) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154560 fld [0x001FAEEC]
	{ uint32_t ea = (uint32_t)(0x1FAEECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154566 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015456C fstp [0x0029F9CC]
	{ uint32_t ea = (uint32_t)(0x29F9CCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154572 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154560, __imp__sub_00154560)

X86_FUNC(__imp__sub_00154580) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154580 fld [0x001FAEEC]
	{ uint32_t ea = (uint32_t)(0x1FAEECu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154586 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015458C fstp [0x0029F9C4]
	{ uint32_t ea = (uint32_t)(0x29F9C4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154592 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154580, __imp__sub_00154580)

X86_FUNC(__imp__sub_001545A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001545A0 mov eax, [0x001FAEF8]
	{ uint32_t ea = (uint32_t)(0x1FAEF8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001545A5 mov [0x0029F9D0], eax
	{ uint32_t ea = (uint32_t)(0x29F9D0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001545AA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001545A0, __imp__sub_001545A0)

X86_FUNC(__imp__sub_001545B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001545B0 mov eax, 0x29F9E0
	{ ctx.eax = (uint32_t)(0x29F9E0u); }
	// 001545B5 mov edx, 0x04
	{ ctx.edx = (uint32_t)(0x4u); }
	// 001545BA xor ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a ^ b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001545BC lea esp, [esp]
	ctx.esp = (uint32_t)((uint32_t)(ctx.esp));
loc_001545C0:
	// 001545C0 mov [eax-0x08], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001545C3 mov [eax-0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001545C6 mov [eax], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001545C8 mov [eax+0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001545CB add eax, 0x10
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001545CE dec edx
	{ uint32_t a = (uint32_t)(ctx.edx);  uint32_t r = (uint32_t)(a - 1); ctx.edx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001545CF jnz 0x001545C0
	if (!zf) { X86_BARRIER(); goto loc_001545C0; }
	// 001545D1 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001545B0, __imp__sub_001545B0)

X86_FUNC(__imp__sub_001545E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001545E0 fld [0x001FAEDC]
	{ uint32_t ea = (uint32_t)(0x1FAEDCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001545E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001545E8 fstp [0x0029F9C0]
	{ uint32_t ea = (uint32_t)(0x29F9C0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001545EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001545E0, __imp__sub_001545E0)

X86_FUNC(__imp__sub_001545F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001545F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001545F6 fdiv [0x001FAEDC]
	{ uint32_t ea = (uint32_t)(0x1FAEDCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001545FC fstp [0x0029F9B4]
	{ uint32_t ea = (uint32_t)(0x29F9B4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154602 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001545F0, __imp__sub_001545F0)

X86_FUNC(__imp__sub_00154610) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154610 fld [0x001FAEDC]
	{ uint32_t ea = (uint32_t)(0x1FAEDCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154616 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015461C fstp [0x0029F9B8]
	{ uint32_t ea = (uint32_t)(0x29F9B8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154622 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154610, __imp__sub_00154610)

X86_FUNC(__imp__sub_00154630) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154630 fld [0x001FAEDC]
	{ uint32_t ea = (uint32_t)(0x1FAEDCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154636 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015463C fstp [0x0029F9B0]
	{ uint32_t ea = (uint32_t)(0x29F9B0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154642 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154630, __imp__sub_00154630)

X86_FUNC(__imp__sub_00154650) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154650 mov eax, [0x001FAEE8]
	{ uint32_t ea = (uint32_t)(0x1FAEE8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154655 mov [0x0029F9BC], eax
	{ uint32_t ea = (uint32_t)(0x29F9BCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015465A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154650, __imp__sub_00154650)

X86_FUNC(__imp__sub_00154660) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154660 fld [0x001FAECC]
	{ uint32_t ea = (uint32_t)(0x1FAECCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154666 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154668 fstp [0x0029F984]
	{ uint32_t ea = (uint32_t)(0x29F984u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015466E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154660, __imp__sub_00154660)

X86_FUNC(__imp__sub_00154670) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154670 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154676 fdiv [0x001FAECC]
	{ uint32_t ea = (uint32_t)(0x1FAECCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015467C fstp [0x0029F978]
	{ uint32_t ea = (uint32_t)(0x29F978u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154682 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154670, __imp__sub_00154670)

X86_FUNC(__imp__sub_00154690) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154690 fld [0x001FAECC]
	{ uint32_t ea = (uint32_t)(0x1FAECCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154696 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015469C fstp [0x0029F97C]
	{ uint32_t ea = (uint32_t)(0x29F97Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001546A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154690, __imp__sub_00154690)

X86_FUNC(__imp__sub_001546B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001546B0 fld [0x001FAECC]
	{ uint32_t ea = (uint32_t)(0x1FAECCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001546B6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001546BC fstp [0x0029F974]
	{ uint32_t ea = (uint32_t)(0x29F974u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001546C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001546B0, __imp__sub_001546B0)

X86_FUNC(__imp__sub_001546D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001546D0 mov eax, [0x001FAED8]
	{ uint32_t ea = (uint32_t)(0x1FAED8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001546D5 mov [0x0029F980], eax
	{ uint32_t ea = (uint32_t)(0x29F980u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001546DA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001546D0, __imp__sub_001546D0)

X86_FUNC(__imp__sub_001546E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001546E0 mov eax, 0x29F990
	{ ctx.eax = (uint32_t)(0x29F990u); }
	// 001546E5 mov edx, 0x02
	{ ctx.edx = (uint32_t)(0x2u); }
	// 001546EA xor ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a ^ b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 001546EC lea esp, [esp]
	ctx.esp = (uint32_t)((uint32_t)(ctx.esp));
loc_001546F0:
	// 001546F0 mov [eax-0x08], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001546F3 mov [eax-0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001546F6 mov [eax], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001546F8 mov [eax+0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001546FB mov [eax+0x08], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 001546FE add eax, 0x14
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x14u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00154701 dec edx
	{ uint32_t a = (uint32_t)(ctx.edx);  uint32_t r = (uint32_t)(a - 1); ctx.edx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00154702 jnz 0x001546F0
	if (!zf) { X86_BARRIER(); goto loc_001546F0; }
	// 00154704 push 0x15B120
	{ uint32_t v = (uint32_t)(0x15B120u); X86_PUSH32(v); }
	// 00154709 call 0x00028443
	X86_PUSH32(0x15470Eu); sub_00028443(ctx, base);
	// 0015470E pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015470F ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001546E0, __imp__sub_001546E0)

X86_FUNC(__imp__sub_00154710) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154710 fld [0x001FAEBC]
	{ uint32_t ea = (uint32_t)(0x1FAEBCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154716 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154718 fstp [0x0029F970]
	{ uint32_t ea = (uint32_t)(0x29F970u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015471E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154710, __imp__sub_00154710)

X86_FUNC(__imp__sub_00154720) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154720 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154726 fdiv [0x001FAEBC]
	{ uint32_t ea = (uint32_t)(0x1FAEBCu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015472C fstp [0x0029F964]
	{ uint32_t ea = (uint32_t)(0x29F964u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154732 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154720, __imp__sub_00154720)

X86_FUNC(__imp__sub_00154740) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154740 fld [0x001FAEBC]
	{ uint32_t ea = (uint32_t)(0x1FAEBCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154746 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015474C fstp [0x0029F968]
	{ uint32_t ea = (uint32_t)(0x29F968u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154752 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154740, __imp__sub_00154740)

X86_FUNC(__imp__sub_00154760) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154760 fld [0x001FAEBC]
	{ uint32_t ea = (uint32_t)(0x1FAEBCu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154766 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015476C fstp [0x0029F960]
	{ uint32_t ea = (uint32_t)(0x29F960u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154772 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154760, __imp__sub_00154760)

X86_FUNC(__imp__sub_00154780) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154780 mov eax, [0x001FAEC8]
	{ uint32_t ea = (uint32_t)(0x1FAEC8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154785 mov [0x0029F96C], eax
	{ uint32_t ea = (uint32_t)(0x29F96Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015478A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154780, __imp__sub_00154780)

X86_FUNC(__imp__sub_00154790) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154790 fld [0x001FAEA4]
	{ uint32_t ea = (uint32_t)(0x1FAEA4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154796 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154798 fstp [0x0029F95C]
	{ uint32_t ea = (uint32_t)(0x29F95Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015479E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154790, __imp__sub_00154790)

X86_FUNC(__imp__sub_001547A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001547A0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001547A6 fdiv [0x001FAEA4]
	{ uint32_t ea = (uint32_t)(0x1FAEA4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001547AC fstp [0x0029F950]
	{ uint32_t ea = (uint32_t)(0x29F950u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001547B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001547A0, __imp__sub_001547A0)

X86_FUNC(__imp__sub_001547C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001547C0 fld [0x001FAEA4]
	{ uint32_t ea = (uint32_t)(0x1FAEA4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001547C6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001547CC fstp [0x0029F954]
	{ uint32_t ea = (uint32_t)(0x29F954u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001547D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001547C0, __imp__sub_001547C0)

X86_FUNC(__imp__sub_001547E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001547E0 fld [0x001FAEA4]
	{ uint32_t ea = (uint32_t)(0x1FAEA4u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001547E6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001547EC fstp [0x0029F94C]
	{ uint32_t ea = (uint32_t)(0x29F94Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001547F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001547E0, __imp__sub_001547E0)

X86_FUNC(__imp__sub_00154800) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154800 mov eax, [0x001FAEB4]
	{ uint32_t ea = (uint32_t)(0x1FAEB4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154805 mov [0x0029F958], eax
	{ uint32_t ea = (uint32_t)(0x29F958u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015480A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154800, __imp__sub_00154800)

X86_FUNC(__imp__sub_00154810) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154810 fld [0x001FAE94]
	{ uint32_t ea = (uint32_t)(0x1FAE94u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154816 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154818 fstp [0x0029F948]
	{ uint32_t ea = (uint32_t)(0x29F948u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015481E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154810, __imp__sub_00154810)

X86_FUNC(__imp__sub_00154820) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154820 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154826 fdiv [0x001FAE94]
	{ uint32_t ea = (uint32_t)(0x1FAE94u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015482C fstp [0x0029F93C]
	{ uint32_t ea = (uint32_t)(0x29F93Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154832 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154820, __imp__sub_00154820)

X86_FUNC(__imp__sub_00154840) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154840 fld [0x001FAE94]
	{ uint32_t ea = (uint32_t)(0x1FAE94u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154846 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015484C fstp [0x0029F940]
	{ uint32_t ea = (uint32_t)(0x29F940u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154852 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154840, __imp__sub_00154840)

X86_FUNC(__imp__sub_00154860) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154860 fld [0x001FAE94]
	{ uint32_t ea = (uint32_t)(0x1FAE94u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154866 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015486C fstp [0x0029F938]
	{ uint32_t ea = (uint32_t)(0x29F938u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154872 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154860, __imp__sub_00154860)

X86_FUNC(__imp__sub_00154880) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154880 mov eax, [0x001FAEA0]
	{ uint32_t ea = (uint32_t)(0x1FAEA0u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154885 mov [0x0029F944], eax
	{ uint32_t ea = (uint32_t)(0x29F944u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015488A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154880, __imp__sub_00154880)

X86_FUNC(__imp__sub_00154890) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154890 fld [0x001FAE6C]
	{ uint32_t ea = (uint32_t)(0x1FAE6Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154896 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154898 fstp [0x0029F934]
	{ uint32_t ea = (uint32_t)(0x29F934u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015489E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154890, __imp__sub_00154890)

X86_FUNC(__imp__sub_001548A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001548A0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001548A6 fdiv [0x001FAE6C]
	{ uint32_t ea = (uint32_t)(0x1FAE6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001548AC fstp [0x0029F928]
	{ uint32_t ea = (uint32_t)(0x29F928u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001548B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001548A0, __imp__sub_001548A0)

X86_FUNC(__imp__sub_001548C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001548C0 fld [0x001FAE6C]
	{ uint32_t ea = (uint32_t)(0x1FAE6Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001548C6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001548CC fstp [0x0029F92C]
	{ uint32_t ea = (uint32_t)(0x29F92Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001548D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001548C0, __imp__sub_001548C0)

X86_FUNC(__imp__sub_001548E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001548E0 fld [0x001FAE6C]
	{ uint32_t ea = (uint32_t)(0x1FAE6Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001548E6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001548EC fstp [0x0029F924]
	{ uint32_t ea = (uint32_t)(0x29F924u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001548F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001548E0, __imp__sub_001548E0)

X86_FUNC(__imp__sub_00154900) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154900 mov eax, [0x001FAE78]
	{ uint32_t ea = (uint32_t)(0x1FAE78u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154905 mov [0x0029F930], eax
	{ uint32_t ea = (uint32_t)(0x29F930u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015490A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154900, __imp__sub_00154900)

X86_FUNC(__imp__sub_00154910) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154910 fld [0x001FAE4C]
	{ uint32_t ea = (uint32_t)(0x1FAE4Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154916 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154918 fstp [0x0029F920]
	{ uint32_t ea = (uint32_t)(0x29F920u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015491E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154910, __imp__sub_00154910)

X86_FUNC(__imp__sub_00154920) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154920 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154926 fdiv [0x001FAE4C]
	{ uint32_t ea = (uint32_t)(0x1FAE4Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015492C fstp [0x0029F914]
	{ uint32_t ea = (uint32_t)(0x29F914u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154932 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154920, __imp__sub_00154920)

X86_FUNC(__imp__sub_00154940) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154940 fld [0x001FAE4C]
	{ uint32_t ea = (uint32_t)(0x1FAE4Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154946 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015494C fstp [0x0029F918]
	{ uint32_t ea = (uint32_t)(0x29F918u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154952 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154940, __imp__sub_00154940)

X86_FUNC(__imp__sub_00154960) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154960 fld [0x001FAE4C]
	{ uint32_t ea = (uint32_t)(0x1FAE4Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154966 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015496C fstp [0x0029F910]
	{ uint32_t ea = (uint32_t)(0x29F910u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154972 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154960, __imp__sub_00154960)

X86_FUNC(__imp__sub_00154980) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154980 mov eax, [0x001FAE58]
	{ uint32_t ea = (uint32_t)(0x1FAE58u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154985 mov [0x0029F91C], eax
	{ uint32_t ea = (uint32_t)(0x29F91Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015498A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154980, __imp__sub_00154980)

X86_FUNC(__imp__sub_00154990) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154990 fld [0x001FAE3C]
	{ uint32_t ea = (uint32_t)(0x1FAE3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154996 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154998 fstp [0x0029F90C]
	{ uint32_t ea = (uint32_t)(0x29F90Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015499E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154990, __imp__sub_00154990)

X86_FUNC(__imp__sub_001549A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001549A0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001549A6 fdiv [0x001FAE3C]
	{ uint32_t ea = (uint32_t)(0x1FAE3Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001549AC fstp [0x0029F900]
	{ uint32_t ea = (uint32_t)(0x29F900u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001549B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001549A0, __imp__sub_001549A0)

X86_FUNC(__imp__sub_001549C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001549C0 fld [0x001FAE3C]
	{ uint32_t ea = (uint32_t)(0x1FAE3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001549C6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001549CC fstp [0x0029F904]
	{ uint32_t ea = (uint32_t)(0x29F904u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001549D2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001549C0, __imp__sub_001549C0)

X86_FUNC(__imp__sub_001549E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001549E0 fld [0x001FAE3C]
	{ uint32_t ea = (uint32_t)(0x1FAE3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001549E6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001549EC fstp [0x0029F8FC]
	{ uint32_t ea = (uint32_t)(0x29F8FCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001549F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001549E0, __imp__sub_001549E0)

X86_FUNC(__imp__sub_00154A00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154A00 mov eax, [0x001FAE48]
	{ uint32_t ea = (uint32_t)(0x1FAE48u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154A05 mov [0x0029F908], eax
	{ uint32_t ea = (uint32_t)(0x29F908u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154A0A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154A00, __imp__sub_00154A00)

X86_FUNC(__imp__sub_00154A10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154A10 fld [0x001FAE28]
	{ uint32_t ea = (uint32_t)(0x1FAE28u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154A16 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154A18 fstp [0x0029F8F8]
	{ uint32_t ea = (uint32_t)(0x29F8F8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154A1E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154A10, __imp__sub_00154A10)

X86_FUNC(__imp__sub_00154A20) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154A20 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154A26 fdiv [0x001FAE28]
	{ uint32_t ea = (uint32_t)(0x1FAE28u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00154A2C fstp [0x0029F8EC]
	{ uint32_t ea = (uint32_t)(0x29F8ECu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154A32 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154A20, __imp__sub_00154A20)

X86_FUNC(__imp__sub_00154A40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154A40 fld [0x001FAE28]
	{ uint32_t ea = (uint32_t)(0x1FAE28u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154A46 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154A4C fstp [0x0029F8F0]
	{ uint32_t ea = (uint32_t)(0x29F8F0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154A52 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154A40, __imp__sub_00154A40)

X86_FUNC(__imp__sub_00154A60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154A60 fld [0x001FAE28]
	{ uint32_t ea = (uint32_t)(0x1FAE28u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154A66 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154A6C fstp [0x0029F8E8]
	{ uint32_t ea = (uint32_t)(0x29F8E8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154A72 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154A60, __imp__sub_00154A60)

X86_FUNC(__imp__sub_00154A80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154A80 mov eax, [0x001FAE34]
	{ uint32_t ea = (uint32_t)(0x1FAE34u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154A85 mov [0x0029F8F4], eax
	{ uint32_t ea = (uint32_t)(0x29F8F4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154A8A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154A80, __imp__sub_00154A80)

X86_FUNC(__imp__sub_00154A90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154A90 fld [0x001FA3B0]
	{ uint32_t ea = (uint32_t)(0x1FA3B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154A96 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154A98 fstp [0x0029F8A0]
	{ uint32_t ea = (uint32_t)(0x29F8A0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154A9E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154A90, __imp__sub_00154A90)

X86_FUNC(__imp__sub_00154AA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154AA0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154AA6 fdiv [0x001FA3B0]
	{ uint32_t ea = (uint32_t)(0x1FA3B0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00154AAC fstp [0x0029F894]
	{ uint32_t ea = (uint32_t)(0x29F894u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154AB2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154AA0, __imp__sub_00154AA0)

X86_FUNC(__imp__sub_00154AC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154AC0 fld [0x001FA3B0]
	{ uint32_t ea = (uint32_t)(0x1FA3B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154AC6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154ACC fstp [0x0029F898]
	{ uint32_t ea = (uint32_t)(0x29F898u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154AD2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154AC0, __imp__sub_00154AC0)

X86_FUNC(__imp__sub_00154AE0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154AE0 fld [0x001FA3B0]
	{ uint32_t ea = (uint32_t)(0x1FA3B0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154AE6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154AEC fstp [0x0029F890]
	{ uint32_t ea = (uint32_t)(0x29F890u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154AF2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154AE0, __imp__sub_00154AE0)

X86_FUNC(__imp__sub_00154B00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154B00 mov eax, [0x001FA3BC]
	{ uint32_t ea = (uint32_t)(0x1FA3BCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154B05 mov [0x0029F89C], eax
	{ uint32_t ea = (uint32_t)(0x29F89Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154B0A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154B00, __imp__sub_00154B00)

X86_FUNC(__imp__sub_00154B10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154B10 mov eax, 0x29F8B0
	{ ctx.eax = (uint32_t)(0x29F8B0u); }
	// 00154B15 mov edx, 0x04
	{ ctx.edx = (uint32_t)(0x4u); }
	// 00154B1A xor ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a ^ b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00154B1C lea esp, [esp]
	ctx.esp = (uint32_t)((uint32_t)(ctx.esp));
loc_00154B20:
	// 00154B20 mov [eax-0x08], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00154B23 mov [eax-0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00154B26 mov [eax], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00154B28 mov [eax+0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00154B2B add eax, 0x10
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x10u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00154B2E dec edx
	{ uint32_t a = (uint32_t)(ctx.edx);  uint32_t r = (uint32_t)(a - 1); ctx.edx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00154B2F jnz 0x00154B20
	if (!zf) { X86_BARRIER(); goto loc_00154B20; }
	// 00154B31 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154B10, __imp__sub_00154B10)

X86_FUNC(__imp__sub_00154B40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154B40 fld [0x001FA398]
	{ uint32_t ea = (uint32_t)(0x1FA398u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154B46 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154B48 fstp [0x0029F88C]
	{ uint32_t ea = (uint32_t)(0x29F88Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154B4E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154B40, __imp__sub_00154B40)

X86_FUNC(__imp__sub_00154B50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154B50 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154B56 fdiv [0x001FA398]
	{ uint32_t ea = (uint32_t)(0x1FA398u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00154B5C fstp [0x0029F880]
	{ uint32_t ea = (uint32_t)(0x29F880u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154B62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154B50, __imp__sub_00154B50)

X86_FUNC(__imp__sub_00154B70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154B70 fld [0x001FA398]
	{ uint32_t ea = (uint32_t)(0x1FA398u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154B76 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154B7C fstp [0x0029F884]
	{ uint32_t ea = (uint32_t)(0x29F884u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154B82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154B70, __imp__sub_00154B70)

X86_FUNC(__imp__sub_00154B90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154B90 fld [0x001FA398]
	{ uint32_t ea = (uint32_t)(0x1FA398u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154B96 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154B9C fstp [0x0029F87C]
	{ uint32_t ea = (uint32_t)(0x29F87Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154BA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154B90, __imp__sub_00154B90)

X86_FUNC(__imp__sub_00154BB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154BB0 mov eax, [0x001FA3A8]
	{ uint32_t ea = (uint32_t)(0x1FA3A8u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154BB5 mov [0x0029F888], eax
	{ uint32_t ea = (uint32_t)(0x29F888u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154BBA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154BB0, __imp__sub_00154BB0)

X86_FUNC(__imp__sub_00154BC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154BC0 fld [0x001FA380]
	{ uint32_t ea = (uint32_t)(0x1FA380u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154BC6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154BC8 fstp [0x0029F878]
	{ uint32_t ea = (uint32_t)(0x29F878u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154BCE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154BC0, __imp__sub_00154BC0)

X86_FUNC(__imp__sub_00154BD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154BD0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154BD6 fdiv [0x001FA380]
	{ uint32_t ea = (uint32_t)(0x1FA380u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00154BDC fstp [0x0029F86C]
	{ uint32_t ea = (uint32_t)(0x29F86Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154BE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154BD0, __imp__sub_00154BD0)

X86_FUNC(__imp__sub_00154BF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154BF0 fld [0x001FA380]
	{ uint32_t ea = (uint32_t)(0x1FA380u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154BF6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154BFC fstp [0x0029F870]
	{ uint32_t ea = (uint32_t)(0x29F870u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154C02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154BF0, __imp__sub_00154BF0)

X86_FUNC(__imp__sub_00154C10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154C10 fld [0x001FA380]
	{ uint32_t ea = (uint32_t)(0x1FA380u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154C16 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154C1C fstp [0x0029F868]
	{ uint32_t ea = (uint32_t)(0x29F868u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154C22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154C10, __imp__sub_00154C10)

X86_FUNC(__imp__sub_00154C30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154C30 mov eax, [0x001FA38C]
	{ uint32_t ea = (uint32_t)(0x1FA38Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154C35 mov [0x0029F874], eax
	{ uint32_t ea = (uint32_t)(0x29F874u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154C3A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154C30, __imp__sub_00154C30)

X86_FUNC(__imp__sub_00154C40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154C40 fld [0x001FA370]
	{ uint32_t ea = (uint32_t)(0x1FA370u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154C46 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154C48 fstp [0x0029F864]
	{ uint32_t ea = (uint32_t)(0x29F864u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154C4E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154C40, __imp__sub_00154C40)

X86_FUNC(__imp__sub_00154C50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154C50 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154C56 fdiv [0x001FA370]
	{ uint32_t ea = (uint32_t)(0x1FA370u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00154C5C fstp [0x0029F858]
	{ uint32_t ea = (uint32_t)(0x29F858u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154C62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154C50, __imp__sub_00154C50)

X86_FUNC(__imp__sub_00154C70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154C70 fld [0x001FA370]
	{ uint32_t ea = (uint32_t)(0x1FA370u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154C76 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154C7C fstp [0x0029F85C]
	{ uint32_t ea = (uint32_t)(0x29F85Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154C82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154C70, __imp__sub_00154C70)

X86_FUNC(__imp__sub_00154C90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154C90 fld [0x001FA370]
	{ uint32_t ea = (uint32_t)(0x1FA370u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154C96 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154C9C fstp [0x0029F854]
	{ uint32_t ea = (uint32_t)(0x29F854u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154CA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154C90, __imp__sub_00154C90)

X86_FUNC(__imp__sub_00154CB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154CB0 mov eax, [0x001FA37C]
	{ uint32_t ea = (uint32_t)(0x1FA37Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154CB5 mov [0x0029F860], eax
	{ uint32_t ea = (uint32_t)(0x29F860u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154CBA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154CB0, __imp__sub_00154CB0)

X86_FUNC(__imp__sub_00154CC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154CC0 fld [0x001FA360]
	{ uint32_t ea = (uint32_t)(0x1FA360u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154CC6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154CC8 fstp [0x0029F814]
	{ uint32_t ea = (uint32_t)(0x29F814u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154CCE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154CC0, __imp__sub_00154CC0)

X86_FUNC(__imp__sub_00154CD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154CD0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154CD6 fdiv [0x001FA360]
	{ uint32_t ea = (uint32_t)(0x1FA360u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00154CDC fstp [0x0029EF94]
	{ uint32_t ea = (uint32_t)(0x29EF94u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154CE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154CD0, __imp__sub_00154CD0)

X86_FUNC(__imp__sub_00154CF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154CF0 fld [0x001FA360]
	{ uint32_t ea = (uint32_t)(0x1FA360u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154CF6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154CFC fstp [0x0029EF98]
	{ uint32_t ea = (uint32_t)(0x29EF98u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154D02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154CF0, __imp__sub_00154CF0)

X86_FUNC(__imp__sub_00154D10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154D10 fld [0x001FA360]
	{ uint32_t ea = (uint32_t)(0x1FA360u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154D16 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154D1C fstp [0x0029EF90]
	{ uint32_t ea = (uint32_t)(0x29EF90u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154D22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154D10, __imp__sub_00154D10)

X86_FUNC(__imp__sub_00154D30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154D30 mov eax, [0x001FA36C]
	{ uint32_t ea = (uint32_t)(0x1FA36Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154D35 mov [0x0029F810], eax
	{ uint32_t ea = (uint32_t)(0x29F810u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154D3A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154D30, __imp__sub_00154D30)

X86_FUNC(__imp__sub_00154D40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154D40 push 0x15B170
	{ uint32_t v = (uint32_t)(0x15B170u); X86_PUSH32(v); }
	// 00154D45 call 0x00028443
	X86_PUSH32(0x154D4Au); sub_00028443(ctx, base);
	// 00154D4A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00154D4B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154D40, __imp__sub_00154D40)

X86_FUNC(__imp__sub_00154D50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154D50 push 0x15B180
	{ uint32_t v = (uint32_t)(0x15B180u); X86_PUSH32(v); }
	// 00154D55 call 0x00028443
	X86_PUSH32(0x154D5Au); sub_00028443(ctx, base);
	// 00154D5A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00154D5B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154D50, __imp__sub_00154D50)

X86_FUNC(__imp__sub_00154D60) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154D60 push 0x15B190
	{ uint32_t v = (uint32_t)(0x15B190u); X86_PUSH32(v); }
	// 00154D65 call 0x00028443
	X86_PUSH32(0x154D6Au); sub_00028443(ctx, base);
	// 00154D6A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00154D6B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154D60, __imp__sub_00154D60)

X86_FUNC(__imp__sub_00154D70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154D70 push 0x15B1A0
	{ uint32_t v = (uint32_t)(0x15B1A0u); X86_PUSH32(v); }
	// 00154D75 call 0x00028443
	X86_PUSH32(0x154D7Au); sub_00028443(ctx, base);
	// 00154D7A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00154D7B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154D70, __imp__sub_00154D70)

X86_FUNC(__imp__sub_00154D80) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154D80 fld [0x001FA324]
	{ uint32_t ea = (uint32_t)(0x1FA324u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154D86 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154D88 fstp [0x0029EF80]
	{ uint32_t ea = (uint32_t)(0x29EF80u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154D8E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154D80, __imp__sub_00154D80)

X86_FUNC(__imp__sub_00154D90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154D90 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154D96 fdiv [0x001FA324]
	{ uint32_t ea = (uint32_t)(0x1FA324u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00154D9C fstp [0x0029EF1C]
	{ uint32_t ea = (uint32_t)(0x29EF1Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154DA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154D90, __imp__sub_00154D90)

X86_FUNC(__imp__sub_00154DB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154DB0 fld [0x001FA324]
	{ uint32_t ea = (uint32_t)(0x1FA324u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154DB6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154DBC fstp [0x0029EF78]
	{ uint32_t ea = (uint32_t)(0x29EF78u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154DC2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154DB0, __imp__sub_00154DB0)

X86_FUNC(__imp__sub_00154DD0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154DD0 fld [0x001FA324]
	{ uint32_t ea = (uint32_t)(0x1FA324u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154DD6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154DDC fstp [0x0029EF18]
	{ uint32_t ea = (uint32_t)(0x29EF18u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154DE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154DD0, __imp__sub_00154DD0)

X86_FUNC(__imp__sub_00154DF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154DF0 mov eax, [0x001FA330]
	{ uint32_t ea = (uint32_t)(0x1FA330u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154DF5 mov [0x0029EF7C], eax
	{ uint32_t ea = (uint32_t)(0x29EF7Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154DFA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154DF0, __imp__sub_00154DF0)

X86_FUNC(__imp__sub_00154E00) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154E00 push 0x15B1B0
	{ uint32_t v = (uint32_t)(0x15B1B0u); X86_PUSH32(v); }
	// 00154E05 call 0x00028443
	X86_PUSH32(0x154E0Au); sub_00028443(ctx, base);
	// 00154E0A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00154E0B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154E00, __imp__sub_00154E00)

X86_FUNC(__imp__sub_00154E10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154E10 fld [0x001FA338]
	{ uint32_t ea = (uint32_t)(0x1FA338u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154E16 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154E1C fstp [0x0029EF84]
	{ uint32_t ea = (uint32_t)(0x29EF84u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154E22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154E10, __imp__sub_00154E10)

X86_FUNC(__imp__sub_00154E30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154E30 push 0x15B1C0
	{ uint32_t v = (uint32_t)(0x15B1C0u); X86_PUSH32(v); }
	// 00154E35 call 0x00028443
	X86_PUSH32(0x154E3Au); sub_00028443(ctx, base);
	// 00154E3A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00154E3B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154E30, __imp__sub_00154E30)

X86_FUNC(__imp__sub_00154E40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154E40 push 0x15B1D0
	{ uint32_t v = (uint32_t)(0x15B1D0u); X86_PUSH32(v); }
	// 00154E45 call 0x00028443
	X86_PUSH32(0x154E4Au); sub_00028443(ctx, base);
	// 00154E4A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00154E4B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154E40, __imp__sub_00154E40)

X86_FUNC(__imp__sub_00154E50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154E50 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154E56 fdiv [0x001FA34C]
	{ uint32_t ea = (uint32_t)(0x1FA34Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00154E5C fstp [0x0029EF8C]
	{ uint32_t ea = (uint32_t)(0x29EF8Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154E62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154E50, __imp__sub_00154E50)

X86_FUNC(__imp__sub_00154E70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154E70 fld [0x001FA35C]
	{ uint32_t ea = (uint32_t)(0x1FA35Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154E76 fmul [0x001FA35C]
	{ uint32_t ea = (uint32_t)(0x1FA35Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154E7C fstp [0x0029EF04]
	{ uint32_t ea = (uint32_t)(0x29EF04u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154E82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154E70, __imp__sub_00154E70)

X86_FUNC(__imp__sub_00154E90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154E90 push 0x15B1E0
	{ uint32_t v = (uint32_t)(0x15B1E0u); X86_PUSH32(v); }
	// 00154E95 call 0x00028443
	X86_PUSH32(0x154E9Au); sub_00028443(ctx, base);
	// 00154E9A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00154E9B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154E90, __imp__sub_00154E90)

X86_FUNC(__imp__sub_00154EA0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154EA0 fld [0x001FA34C]
	{ uint32_t ea = (uint32_t)(0x1FA34Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154EA6 fmul [0x001FA34C]
	{ uint32_t ea = (uint32_t)(0x1FA34Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154EAC fstp [0x0029EF88]
	{ uint32_t ea = (uint32_t)(0x29EF88u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154EB2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154EA0, __imp__sub_00154EA0)

X86_FUNC(__imp__sub_00154EC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154EC0 fld [0x001FA314]
	{ uint32_t ea = (uint32_t)(0x1FA314u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154EC6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154EC8 fstp [0x0029EF00]
	{ uint32_t ea = (uint32_t)(0x29EF00u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154ECE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154EC0, __imp__sub_00154EC0)

X86_FUNC(__imp__sub_00154ED0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154ED0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154ED6 fdiv [0x001FA314]
	{ uint32_t ea = (uint32_t)(0x1FA314u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00154EDC fstp [0x0029EEF4]
	{ uint32_t ea = (uint32_t)(0x29EEF4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154EE2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154ED0, __imp__sub_00154ED0)

X86_FUNC(__imp__sub_00154EF0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154EF0 fld [0x001FA314]
	{ uint32_t ea = (uint32_t)(0x1FA314u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154EF6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154EFC fstp [0x0029EEF8]
	{ uint32_t ea = (uint32_t)(0x29EEF8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154F02 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154EF0, __imp__sub_00154EF0)

X86_FUNC(__imp__sub_00154F10) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154F10 fld [0x001FA314]
	{ uint32_t ea = (uint32_t)(0x1FA314u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154F16 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154F1C fstp [0x0029EEF0]
	{ uint32_t ea = (uint32_t)(0x29EEF0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154F22 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154F10, __imp__sub_00154F10)

X86_FUNC(__imp__sub_00154F30) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154F30 mov eax, [0x001FA320]
	{ uint32_t ea = (uint32_t)(0x1FA320u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154F35 mov [0x0029EEFC], eax
	{ uint32_t ea = (uint32_t)(0x29EEFCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154F3A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154F30, __imp__sub_00154F30)

X86_FUNC(__imp__sub_00154F40) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154F40 fld [0x001FA300]
	{ uint32_t ea = (uint32_t)(0x1FA300u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154F46 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00154F48 fstp [0x0029EEE8]
	{ uint32_t ea = (uint32_t)(0x29EEE8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154F4E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154F40, __imp__sub_00154F40)

X86_FUNC(__imp__sub_00154F50) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154F50 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154F56 fdiv [0x001FA300]
	{ uint32_t ea = (uint32_t)(0x1FA300u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 00154F5C fstp [0x0029EEC8]
	{ uint32_t ea = (uint32_t)(0x29EEC8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154F62 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154F50, __imp__sub_00154F50)

X86_FUNC(__imp__sub_00154F70) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154F70 fld [0x001FA300]
	{ uint32_t ea = (uint32_t)(0x1FA300u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154F76 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154F7C fstp [0x0029EECC]
	{ uint32_t ea = (uint32_t)(0x29EECCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154F82 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154F70, __imp__sub_00154F70)

X86_FUNC(__imp__sub_00154F90) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154F90 fld [0x001FA300]
	{ uint32_t ea = (uint32_t)(0x1FA300u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00154F96 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 00154F9C fstp [0x0029EEC4]
	{ uint32_t ea = (uint32_t)(0x29EEC4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00154FA2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154F90, __imp__sub_00154F90)

X86_FUNC(__imp__sub_00154FB0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154FB0 mov eax, [0x001FA30C]
	{ uint32_t ea = (uint32_t)(0x1FA30Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00154FB5 mov [0x0029EED0], eax
	{ uint32_t ea = (uint32_t)(0x29EED0u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 00154FBA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154FB0, __imp__sub_00154FB0)

X86_FUNC(__imp__sub_00154FC0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00154FC0 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00154FC1 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00154FC6 push 0x3F008081
	{ uint32_t v = (uint32_t)(0x3F008081u); X86_PUSH32(v); }
	// 00154FCB push 0x3E9C9C9D
	{ uint32_t v = (uint32_t)(0x3E9C9C9Du); X86_PUSH32(v); }
	// 00154FD0 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00154FD5 mov esi, 0x29EED4
	{ ctx.esi = (uint32_t)(0x29EED4u); }
	// 00154FDA call 0x000118E0
	X86_PUSH32(0x154FDFu); sub_000118E0(ctx, base);
	// 00154FDF push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00154FE1 push 0x3F109091
	{ uint32_t v = (uint32_t)(0x3F109091u); X86_PUSH32(v); }
	// 00154FE6 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00154FEB push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00154FF0 mov esi, 0x29EED8
	{ ctx.esi = (uint32_t)(0x29EED8u); }
	// 00154FF5 call 0x000118E0
	X86_PUSH32(0x154FFAu); sub_000118E0(ctx, base);
	// 00154FFA push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00154FFC push 0x3C008081
	{ uint32_t v = (uint32_t)(0x3C008081u); X86_PUSH32(v); }
	// 00155001 push 0x3F2AAAAB
	{ uint32_t v = (uint32_t)(0x3F2AAAABu); X86_PUSH32(v); }
	// 00155006 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 0015500B mov esi, 0x29EEDC
	{ ctx.esi = (uint32_t)(0x29EEDCu); }
	// 00155010 call 0x000118E0
	X86_PUSH32(0x155015u); sub_000118E0(ctx, base);
	// 00155015 push 0x00
	{ uint32_t v = (uint32_t)(0x0u); X86_PUSH32(v); }
	// 00155017 push 0x3F46C6C7
	{ uint32_t v = (uint32_t)(0x3F46C6C7u); X86_PUSH32(v); }
	// 0015501C push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00155021 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00155026 mov esi, 0x29EEE0
	{ ctx.esi = (uint32_t)(0x29EEE0u); }
	// 0015502B call 0x000118E0
	X86_PUSH32(0x155030u); sub_000118E0(ctx, base);
	// 00155030 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00155035 push 0x3F008081
	{ uint32_t v = (uint32_t)(0x3F008081u); X86_PUSH32(v); }
	// 0015503A push 0x3E9C9C9D
	{ uint32_t v = (uint32_t)(0x3E9C9C9Du); X86_PUSH32(v); }
	// 0015503F push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00155044 mov esi, 0x29EEE4
	{ ctx.esi = (uint32_t)(0x29EEE4u); }
	// 00155049 call 0x000118E0
	X86_PUSH32(0x15504Eu); sub_000118E0(ctx, base);
	// 0015504E pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 0015504F ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00154FC0, __imp__sub_00154FC0)

X86_FUNC(__imp__sub_00155050) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155050 fld [0x001FA140]
	{ uint32_t ea = (uint32_t)(0x1FA140u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155056 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155058 fstp [0x0029EEC0]
	{ uint32_t ea = (uint32_t)(0x29EEC0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015505E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155050, __imp__sub_00155050)

X86_FUNC(__imp__sub_00155060) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155060 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155066 fdiv [0x001FA140]
	{ uint32_t ea = (uint32_t)(0x1FA140u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015506C fstp [0x0029EEB4]
	{ uint32_t ea = (uint32_t)(0x29EEB4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155072 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155060, __imp__sub_00155060)

X86_FUNC(__imp__sub_00155080) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155080 fld [0x001FA140]
	{ uint32_t ea = (uint32_t)(0x1FA140u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155086 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015508C fstp [0x0029EEB8]
	{ uint32_t ea = (uint32_t)(0x29EEB8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155092 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155080, __imp__sub_00155080)

X86_FUNC(__imp__sub_001550A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001550A0 fld [0x001FA140]
	{ uint32_t ea = (uint32_t)(0x1FA140u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001550A6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001550AC fstp [0x0029EEB0]
	{ uint32_t ea = (uint32_t)(0x29EEB0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001550B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001550A0, __imp__sub_001550A0)

X86_FUNC(__imp__sub_001550C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001550C0 mov eax, [0x001FA14C]
	{ uint32_t ea = (uint32_t)(0x1FA14Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001550C5 mov [0x0029EEBC], eax
	{ uint32_t ea = (uint32_t)(0x29EEBCu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001550CA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001550C0, __imp__sub_001550C0)

X86_FUNC(__imp__sub_001550D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001550D0 fld [0x001FA130]
	{ uint32_t ea = (uint32_t)(0x1FA130u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001550D6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001550D8 fstp [0x0029EEAC]
	{ uint32_t ea = (uint32_t)(0x29EEACu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001550DE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001550D0, __imp__sub_001550D0)

X86_FUNC(__imp__sub_001550E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001550E0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001550E6 fdiv [0x001FA130]
	{ uint32_t ea = (uint32_t)(0x1FA130u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001550EC fstp [0x0029ED1C]
	{ uint32_t ea = (uint32_t)(0x29ED1Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001550F2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001550E0, __imp__sub_001550E0)

X86_FUNC(__imp__sub_00155100) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155100 fld [0x001FA130]
	{ uint32_t ea = (uint32_t)(0x1FA130u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155106 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015510C fstp [0x0029ED20]
	{ uint32_t ea = (uint32_t)(0x29ED20u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155112 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155100, __imp__sub_00155100)

X86_FUNC(__imp__sub_00155120) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155120 fld [0x001FA130]
	{ uint32_t ea = (uint32_t)(0x1FA130u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155126 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015512C fstp [0x0029ED18]
	{ uint32_t ea = (uint32_t)(0x29ED18u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155132 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155120, __imp__sub_00155120)

X86_FUNC(__imp__sub_00155140) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155140 mov eax, [0x001FA13C]
	{ uint32_t ea = (uint32_t)(0x1FA13Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155145 mov [0x0029EEA8], eax
	{ uint32_t ea = (uint32_t)(0x29EEA8u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015514A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155140, __imp__sub_00155140)

X86_FUNC(__imp__sub_00155150) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155150 push 0x15B210
	{ uint32_t v = (uint32_t)(0x15B210u); X86_PUSH32(v); }
	// 00155155 call 0x00028443
	X86_PUSH32(0x15515Au); sub_00028443(ctx, base);
	// 0015515A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015515B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155150, __imp__sub_00155150)

X86_FUNC(__imp__sub_00155160) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155160 mov eax, 0x29EC60
	{ ctx.eax = (uint32_t)(0x29EC60u); }
	// 00155165 mov edx, 0x08
	{ ctx.edx = (uint32_t)(0x8u); }
	// 0015516A xor ecx, ecx
	{ uint32_t a = (uint32_t)(ctx.ecx); uint32_t b = (uint32_t)(ctx.ecx); uint32_t r = (uint32_t)(a ^ b); ctx.ecx = (uint32_t)(r); cf = 0; of = 0; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 0015516C lea esp, [esp]
	ctx.esp = (uint32_t)((uint32_t)(ctx.esp));
loc_00155170:
	// 00155170 mov [eax-0x08], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFF8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00155173 mov [eax-0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xFFFFFFFCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00155176 mov [eax], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00155178 mov [eax+0x04], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x4u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015517B mov [eax+0x08], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0x8u); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 0015517E mov [eax+0x0C], ecx
	{ uint32_t ea = (uint32_t)(ctx.eax + 0xCu); X86_MEM32(ea) = (uint32_t)(ctx.ecx); }
	// 00155181 add eax, 0x18
	{ uint32_t a = (uint32_t)(ctx.eax); uint32_t b = (uint32_t)(0x18u); uint32_t r = (uint32_t)(a + b); ctx.eax = (uint32_t)(r); cf = r < a; of = (uint32_t)(((a ^ r) & (b ^ r)) >> 31) & 1; zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00155184 dec edx
	{ uint32_t a = (uint32_t)(ctx.edx);  uint32_t r = (uint32_t)(a - 1); ctx.edx = (uint32_t)(r); of = a == (uint32_t)(1u << 31); zf = r == 0; sf = (uint32_t)(r >> 31) & 1; pf = X86_PARITY(r); }
	// 00155185 jnz 0x00155170
	if (!zf) { X86_BARRIER(); goto loc_00155170; }
	// 00155187 push 0x15B220
	{ uint32_t v = (uint32_t)(0x15B220u); X86_PUSH32(v); }
	// 0015518C call 0x00028443
	X86_PUSH32(0x155191u); sub_00028443(ctx, base);
	// 00155191 pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 00155192 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155160, __imp__sub_00155160)

X86_FUNC(__imp__sub_001551A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001551A0 fld [0x001FA120]
	{ uint32_t ea = (uint32_t)(0x1FA120u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001551A6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001551A8 fstp [0x0029EC54]
	{ uint32_t ea = (uint32_t)(0x29EC54u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001551AE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001551A0, __imp__sub_001551A0)

X86_FUNC(__imp__sub_001551B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001551B0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001551B6 fdiv [0x001FA120]
	{ uint32_t ea = (uint32_t)(0x1FA120u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001551BC fstp [0x0029EBE4]
	{ uint32_t ea = (uint32_t)(0x29EBE4u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001551C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001551B0, __imp__sub_001551B0)

X86_FUNC(__imp__sub_001551D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001551D0 fld [0x001FA120]
	{ uint32_t ea = (uint32_t)(0x1FA120u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001551D6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001551DC fstp [0x0029EBE8]
	{ uint32_t ea = (uint32_t)(0x29EBE8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001551E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001551D0, __imp__sub_001551D0)

X86_FUNC(__imp__sub_001551F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001551F0 fld [0x001FA120]
	{ uint32_t ea = (uint32_t)(0x1FA120u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001551F6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001551FC fstp [0x0029EBE0]
	{ uint32_t ea = (uint32_t)(0x29EBE0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155202 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001551F0, __imp__sub_001551F0)

X86_FUNC(__imp__sub_00155210) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155210 mov eax, [0x001FA12C]
	{ uint32_t ea = (uint32_t)(0x1FA12Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155215 mov [0x0029EC50], eax
	{ uint32_t ea = (uint32_t)(0x29EC50u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015521A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155210, __imp__sub_00155210)

X86_FUNC(__imp__sub_00155220) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155220 push 0x15B230
	{ uint32_t v = (uint32_t)(0x15B230u); X86_PUSH32(v); }
	// 00155225 call 0x00028443
	X86_PUSH32(0x15522Au); sub_00028443(ctx, base);
	// 0015522A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015522B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155220, __imp__sub_00155220)

X86_FUNC(__imp__sub_00155230) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155230 push 0x15B240
	{ uint32_t v = (uint32_t)(0x15B240u); X86_PUSH32(v); }
	// 00155235 call 0x00028443
	X86_PUSH32(0x15523Au); sub_00028443(ctx, base);
	// 0015523A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015523B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155230, __imp__sub_00155230)

X86_FUNC(__imp__sub_00155240) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155240 fld [0x001FA110]
	{ uint32_t ea = (uint32_t)(0x1FA110u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155246 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155248 fstp [0x0029EB78]
	{ uint32_t ea = (uint32_t)(0x29EB78u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015524E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155240, __imp__sub_00155240)

X86_FUNC(__imp__sub_00155250) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155250 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155256 fdiv [0x001FA110]
	{ uint32_t ea = (uint32_t)(0x1FA110u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015525C fstp [0x0029EB6C]
	{ uint32_t ea = (uint32_t)(0x29EB6Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155262 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155250, __imp__sub_00155250)

X86_FUNC(__imp__sub_00155270) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155270 fld [0x001FA110]
	{ uint32_t ea = (uint32_t)(0x1FA110u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155276 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015527C fstp [0x0029EB70]
	{ uint32_t ea = (uint32_t)(0x29EB70u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155282 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155270, __imp__sub_00155270)

X86_FUNC(__imp__sub_00155290) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155290 fld [0x001FA110]
	{ uint32_t ea = (uint32_t)(0x1FA110u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155296 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015529C fstp [0x0029EB68]
	{ uint32_t ea = (uint32_t)(0x29EB68u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001552A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155290, __imp__sub_00155290)

X86_FUNC(__imp__sub_001552B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001552B0 mov eax, [0x001FA11C]
	{ uint32_t ea = (uint32_t)(0x1FA11Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001552B5 mov [0x0029EB74], eax
	{ uint32_t ea = (uint32_t)(0x29EB74u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001552BA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001552B0, __imp__sub_001552B0)

X86_FUNC(__imp__sub_001552C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001552C0 fld [0x001FA100]
	{ uint32_t ea = (uint32_t)(0x1FA100u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001552C6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001552C8 fstp [0x0029EB64]
	{ uint32_t ea = (uint32_t)(0x29EB64u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001552CE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001552C0, __imp__sub_001552C0)

X86_FUNC(__imp__sub_001552D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001552D0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001552D6 fdiv [0x001FA100]
	{ uint32_t ea = (uint32_t)(0x1FA100u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001552DC fstp [0x0029EB58]
	{ uint32_t ea = (uint32_t)(0x29EB58u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001552E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001552D0, __imp__sub_001552D0)

X86_FUNC(__imp__sub_001552F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001552F0 fld [0x001FA100]
	{ uint32_t ea = (uint32_t)(0x1FA100u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001552F6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001552FC fstp [0x0029EB5C]
	{ uint32_t ea = (uint32_t)(0x29EB5Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155302 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001552F0, __imp__sub_001552F0)

X86_FUNC(__imp__sub_00155310) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155310 fld [0x001FA100]
	{ uint32_t ea = (uint32_t)(0x1FA100u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155316 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015531C fstp [0x0029EB54]
	{ uint32_t ea = (uint32_t)(0x29EB54u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155322 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155310, __imp__sub_00155310)

X86_FUNC(__imp__sub_00155330) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155330 mov eax, [0x001FA10C]
	{ uint32_t ea = (uint32_t)(0x1FA10Cu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155335 mov [0x0029EB60], eax
	{ uint32_t ea = (uint32_t)(0x29EB60u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015533A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155330, __imp__sub_00155330)

X86_FUNC(__imp__sub_00155340) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155340 fld [0x001FA0F0]
	{ uint32_t ea = (uint32_t)(0x1FA0F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155346 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155348 fstp [0x0029EB50]
	{ uint32_t ea = (uint32_t)(0x29EB50u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015534E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155340, __imp__sub_00155340)

X86_FUNC(__imp__sub_00155350) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155350 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155356 fdiv [0x001FA0F0]
	{ uint32_t ea = (uint32_t)(0x1FA0F0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015535C fstp [0x0029EB44]
	{ uint32_t ea = (uint32_t)(0x29EB44u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155362 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155350, __imp__sub_00155350)

X86_FUNC(__imp__sub_00155370) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155370 fld [0x001FA0F0]
	{ uint32_t ea = (uint32_t)(0x1FA0F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155376 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015537C fstp [0x0029EB48]
	{ uint32_t ea = (uint32_t)(0x29EB48u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155382 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155370, __imp__sub_00155370)

X86_FUNC(__imp__sub_00155390) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155390 fld [0x001FA0F0]
	{ uint32_t ea = (uint32_t)(0x1FA0F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155396 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015539C fstp [0x0029EB40]
	{ uint32_t ea = (uint32_t)(0x29EB40u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001553A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155390, __imp__sub_00155390)

X86_FUNC(__imp__sub_001553B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001553B0 mov eax, [0x001FA0FC]
	{ uint32_t ea = (uint32_t)(0x1FA0FCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001553B5 mov [0x0029EB4C], eax
	{ uint32_t ea = (uint32_t)(0x29EB4Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001553BA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001553B0, __imp__sub_001553B0)

X86_FUNC(__imp__sub_001553C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001553C0 fld [0x001FA0E0]
	{ uint32_t ea = (uint32_t)(0x1FA0E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001553C6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001553C8 fstp [0x0029EB3C]
	{ uint32_t ea = (uint32_t)(0x29EB3Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001553CE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001553C0, __imp__sub_001553C0)

X86_FUNC(__imp__sub_001553D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001553D0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001553D6 fdiv [0x001FA0E0]
	{ uint32_t ea = (uint32_t)(0x1FA0E0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001553DC fstp [0x0029EB30]
	{ uint32_t ea = (uint32_t)(0x29EB30u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001553E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001553D0, __imp__sub_001553D0)

X86_FUNC(__imp__sub_001553F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001553F0 fld [0x001FA0E0]
	{ uint32_t ea = (uint32_t)(0x1FA0E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001553F6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001553FC fstp [0x0029EB34]
	{ uint32_t ea = (uint32_t)(0x29EB34u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155402 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001553F0, __imp__sub_001553F0)

X86_FUNC(__imp__sub_00155410) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155410 fld [0x001FA0E0]
	{ uint32_t ea = (uint32_t)(0x1FA0E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155416 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015541C fstp [0x0029EB2C]
	{ uint32_t ea = (uint32_t)(0x29EB2Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155422 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155410, __imp__sub_00155410)

X86_FUNC(__imp__sub_00155430) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155430 mov eax, [0x001FA0EC]
	{ uint32_t ea = (uint32_t)(0x1FA0ECu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155435 mov [0x0029EB38], eax
	{ uint32_t ea = (uint32_t)(0x29EB38u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015543A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155430, __imp__sub_00155430)

X86_FUNC(__imp__sub_00155440) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155440 fld [0x001F9A98]
	{ uint32_t ea = (uint32_t)(0x1F9A98u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155446 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155448 fstp [0x0029E9B8]
	{ uint32_t ea = (uint32_t)(0x29E9B8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015544E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155440, __imp__sub_00155440)

X86_FUNC(__imp__sub_00155450) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155450 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155456 fdiv [0x001F9A98]
	{ uint32_t ea = (uint32_t)(0x1F9A98u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015545C fstp [0x0029E98C]
	{ uint32_t ea = (uint32_t)(0x29E98Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155462 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155450, __imp__sub_00155450)

X86_FUNC(__imp__sub_00155470) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155470 fld [0x001F9A98]
	{ uint32_t ea = (uint32_t)(0x1F9A98u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155476 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015547C fstp [0x0029E9A8]
	{ uint32_t ea = (uint32_t)(0x29E9A8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155482 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155470, __imp__sub_00155470)

X86_FUNC(__imp__sub_00155490) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155490 fld [0x001F9A98]
	{ uint32_t ea = (uint32_t)(0x1F9A98u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155496 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015549C fstp [0x0029E988]
	{ uint32_t ea = (uint32_t)(0x29E988u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001554A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155490, __imp__sub_00155490)

X86_FUNC(__imp__sub_001554B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001554B0 mov eax, [0x001F9AA4]
	{ uint32_t ea = (uint32_t)(0x1F9AA4u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001554B5 mov [0x0029E9B4], eax
	{ uint32_t ea = (uint32_t)(0x29E9B4u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001554BA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001554B0, __imp__sub_001554B0)

X86_FUNC(__imp__sub_001554C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001554C0 push 0x15B250
	{ uint32_t v = (uint32_t)(0x15B250u); X86_PUSH32(v); }
	// 001554C5 call 0x00028443
	X86_PUSH32(0x1554CAu); sub_00028443(ctx, base);
	// 001554CA pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 001554CB ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001554C0, __imp__sub_001554C0)

X86_FUNC(__imp__sub_001554D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001554D0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001554D6 fdiv [0x001FA08C]
	{ uint32_t ea = (uint32_t)(0x1FA08Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001554DC fstp [0x0029E9CC]
	{ uint32_t ea = (uint32_t)(0x29E9CCu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001554E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001554D0, __imp__sub_001554D0)

X86_FUNC(__imp__sub_001554F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001554F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001554F6 fdiv [0x001FA090]
	{ uint32_t ea = (uint32_t)(0x1FA090u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001554FC fstp [0x0029EAF0]
	{ uint32_t ea = (uint32_t)(0x29EAF0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155502 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001554F0, __imp__sub_001554F0)

X86_FUNC(__imp__sub_00155510) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155510 fld [0x001FA090]
	{ uint32_t ea = (uint32_t)(0x1FA090u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155516 fadd [0x001FA08C]
	{ uint32_t ea = (uint32_t)(0x1FA08Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 0015551C fstp [0x0029E990]
	{ uint32_t ea = (uint32_t)(0x29E990u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155522 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155510, __imp__sub_00155510)

X86_FUNC(__imp__sub_00155530) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155530 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155536 fdiv [0x0029E990]
	{ uint32_t ea = (uint32_t)(0x29E990u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015553C fstp [0x0029E9AC]
	{ uint32_t ea = (uint32_t)(0x29E9ACu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155542 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155530, __imp__sub_00155530)

X86_FUNC(__imp__sub_00155550) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155550 fld [0x001FA094]
	{ uint32_t ea = (uint32_t)(0x1FA094u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155556 fmul [0x0021B3E0]
	{ uint32_t ea = (uint32_t)(0x21B3E0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015555C fstp [0x0029E980]
	{ uint32_t ea = (uint32_t)(0x29E980u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155562 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155550, __imp__sub_00155550)

X86_FUNC(__imp__sub_00155570) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155570 fld [0x001FA094]
	{ uint32_t ea = (uint32_t)(0x1FA094u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155576 fmul [0x0021AE38]
	{ uint32_t ea = (uint32_t)(0x21AE38u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015557C fstp [0x0029E9B0]
	{ uint32_t ea = (uint32_t)(0x29E9B0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155582 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155570, __imp__sub_00155570)

X86_FUNC(__imp__sub_00155590) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155590 fld [0x001FA094]
	{ uint32_t ea = (uint32_t)(0x1FA094u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155596 fmul [0x0021AFE4]
	{ uint32_t ea = (uint32_t)(0x21AFE4u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015559C fstp [0x0029E994]
	{ uint32_t ea = (uint32_t)(0x29E994u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001555A2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155590, __imp__sub_00155590)

X86_FUNC(__imp__sub_001555B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001555B0 fld [0x0029E994]
	{ uint32_t ea = (uint32_t)(0x29E994u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001555B6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001555BC fstp [0x0029EB04]
	{ uint32_t ea = (uint32_t)(0x29EB04u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001555C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001555B0, __imp__sub_001555B0)

X86_FUNC(__imp__sub_001555D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001555D0 fld [0x001FA094]
	{ uint32_t ea = (uint32_t)(0x1FA094u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001555D6 fmul [0x0021AD10]
	{ uint32_t ea = (uint32_t)(0x21AD10u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001555DC fstp [0x0029EB18]
	{ uint32_t ea = (uint32_t)(0x29EB18u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001555E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001555D0, __imp__sub_001555D0)

X86_FUNC(__imp__sub_001555F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001555F0 fld [0x001FA094]
	{ uint32_t ea = (uint32_t)(0x1FA094u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001555F6 fmul [0x0021AE14]
	{ uint32_t ea = (uint32_t)(0x21AE14u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001555FC fstp [0x0029E984]
	{ uint32_t ea = (uint32_t)(0x29E984u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155602 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001555F0, __imp__sub_001555F0)

X86_FUNC(__imp__sub_00155610) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155610 push 0x15B260
	{ uint32_t v = (uint32_t)(0x15B260u); X86_PUSH32(v); }
	// 00155615 call 0x00028443
	X86_PUSH32(0x15561Au); sub_00028443(ctx, base);
	// 0015561A pop ecx
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.ecx = (uint32_t)(v); }
	// 0015561B ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155610, __imp__sub_00155610)

X86_FUNC(__imp__sub_00155620) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155620 fld [0x001F9A54]
	{ uint32_t ea = (uint32_t)(0x1F9A54u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155626 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155628 fstp [0x0029E97C]
	{ uint32_t ea = (uint32_t)(0x29E97Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015562E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155620, __imp__sub_00155620)

X86_FUNC(__imp__sub_00155630) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155630 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155636 fdiv [0x001F9A54]
	{ uint32_t ea = (uint32_t)(0x1F9A54u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015563C fstp [0x0029E970]
	{ uint32_t ea = (uint32_t)(0x29E970u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155642 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155630, __imp__sub_00155630)

X86_FUNC(__imp__sub_00155650) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155650 fld [0x001F9A54]
	{ uint32_t ea = (uint32_t)(0x1F9A54u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155656 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015565C fstp [0x0029E974]
	{ uint32_t ea = (uint32_t)(0x29E974u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155662 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155650, __imp__sub_00155650)

X86_FUNC(__imp__sub_00155670) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155670 fld [0x001F9A54]
	{ uint32_t ea = (uint32_t)(0x1F9A54u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155676 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015567C fstp [0x0029E96C]
	{ uint32_t ea = (uint32_t)(0x29E96Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155682 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155670, __imp__sub_00155670)

X86_FUNC(__imp__sub_00155690) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155690 mov eax, [0x001F9A60]
	{ uint32_t ea = (uint32_t)(0x1F9A60u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155695 mov [0x0029E978], eax
	{ uint32_t ea = (uint32_t)(0x29E978u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015569A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155690, __imp__sub_00155690)

X86_FUNC(__imp__sub_001556A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001556A0 fld [0x001F9A44]
	{ uint32_t ea = (uint32_t)(0x1F9A44u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001556A6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001556A8 fstp [0x0029E968]
	{ uint32_t ea = (uint32_t)(0x29E968u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001556AE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001556A0, __imp__sub_001556A0)

X86_FUNC(__imp__sub_001556B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001556B0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001556B6 fdiv [0x001F9A44]
	{ uint32_t ea = (uint32_t)(0x1F9A44u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001556BC fstp [0x0029E95C]
	{ uint32_t ea = (uint32_t)(0x29E95Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001556C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001556B0, __imp__sub_001556B0)

X86_FUNC(__imp__sub_001556D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001556D0 fld [0x001F9A44]
	{ uint32_t ea = (uint32_t)(0x1F9A44u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001556D6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001556DC fstp [0x0029E960]
	{ uint32_t ea = (uint32_t)(0x29E960u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001556E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001556D0, __imp__sub_001556D0)

X86_FUNC(__imp__sub_001556F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001556F0 fld [0x001F9A44]
	{ uint32_t ea = (uint32_t)(0x1F9A44u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001556F6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001556FC fstp [0x0029E958]
	{ uint32_t ea = (uint32_t)(0x29E958u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155702 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001556F0, __imp__sub_001556F0)

X86_FUNC(__imp__sub_00155710) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155710 mov eax, [0x001F9A50]
	{ uint32_t ea = (uint32_t)(0x1F9A50u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155715 mov [0x0029E964], eax
	{ uint32_t ea = (uint32_t)(0x29E964u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015571A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155710, __imp__sub_00155710)

X86_FUNC(__imp__sub_00155720) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155720 fld [0x001F9A34]
	{ uint32_t ea = (uint32_t)(0x1F9A34u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155726 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155728 fstp [0x0029E954]
	{ uint32_t ea = (uint32_t)(0x29E954u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015572E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155720, __imp__sub_00155720)

X86_FUNC(__imp__sub_00155730) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155730 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155736 fdiv [0x001F9A34]
	{ uint32_t ea = (uint32_t)(0x1F9A34u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015573C fstp [0x0029E948]
	{ uint32_t ea = (uint32_t)(0x29E948u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155742 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155730, __imp__sub_00155730)

X86_FUNC(__imp__sub_00155750) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155750 fld [0x001F9A34]
	{ uint32_t ea = (uint32_t)(0x1F9A34u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155756 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015575C fstp [0x0029E94C]
	{ uint32_t ea = (uint32_t)(0x29E94Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155762 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155750, __imp__sub_00155750)

X86_FUNC(__imp__sub_00155770) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155770 fld [0x001F9A34]
	{ uint32_t ea = (uint32_t)(0x1F9A34u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155776 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015577C fstp [0x0029E944]
	{ uint32_t ea = (uint32_t)(0x29E944u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155782 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155770, __imp__sub_00155770)

X86_FUNC(__imp__sub_00155790) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155790 mov eax, [0x001F9A40]
	{ uint32_t ea = (uint32_t)(0x1F9A40u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155795 mov [0x0029E950], eax
	{ uint32_t ea = (uint32_t)(0x29E950u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015579A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155790, __imp__sub_00155790)

X86_FUNC(__imp__sub_001557A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001557A0 fld [0x001F9A24]
	{ uint32_t ea = (uint32_t)(0x1F9A24u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001557A6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001557A8 fstp [0x0029E940]
	{ uint32_t ea = (uint32_t)(0x29E940u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001557AE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001557A0, __imp__sub_001557A0)

X86_FUNC(__imp__sub_001557B0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001557B0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001557B6 fdiv [0x001F9A24]
	{ uint32_t ea = (uint32_t)(0x1F9A24u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001557BC fstp [0x0029E930]
	{ uint32_t ea = (uint32_t)(0x29E930u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001557C2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001557B0, __imp__sub_001557B0)

X86_FUNC(__imp__sub_001557D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001557D0 fld [0x001F9A24]
	{ uint32_t ea = (uint32_t)(0x1F9A24u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001557D6 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001557DC fstp [0x0029E938]
	{ uint32_t ea = (uint32_t)(0x29E938u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001557E2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001557D0, __imp__sub_001557D0)

X86_FUNC(__imp__sub_001557F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001557F0 fld [0x001F9A24]
	{ uint32_t ea = (uint32_t)(0x1F9A24u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001557F6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001557FC fstp [0x0029E92C]
	{ uint32_t ea = (uint32_t)(0x29E92Cu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155802 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001557F0, __imp__sub_001557F0)

X86_FUNC(__imp__sub_00155810) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155810 mov eax, [0x001F9A30]
	{ uint32_t ea = (uint32_t)(0x1F9A30u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155815 mov [0x0029E93C], eax
	{ uint32_t ea = (uint32_t)(0x29E93Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015581A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155810, __imp__sub_00155810)

X86_FUNC(__imp__sub_00155820) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155820 push esi
	{ uint32_t v = (uint32_t)(ctx.esi); X86_PUSH32(v); }
	// 00155821 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00155826 push 0x3F169697
	{ uint32_t v = (uint32_t)(0x3F169697u); X86_PUSH32(v); }
	// 0015582B push 0x3E189899
	{ uint32_t v = (uint32_t)(0x3E189899u); X86_PUSH32(v); }
	// 00155830 push 0x3F800000
	{ uint32_t v = (uint32_t)(0x3F800000u); X86_PUSH32(v); }
	// 00155835 mov esi, 0x29E934
	{ ctx.esi = (uint32_t)(0x29E934u); }
	// 0015583A call 0x000118E0
	X86_PUSH32(0x15583Fu); sub_000118E0(ctx, base);
	// 0015583F pop esi
	{ uint32_t v = X86_MEM32(ctx.esp); ctx.esp += 4; ctx.esi = (uint32_t)(v); }
	// 00155840 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155820, __imp__sub_00155820)

X86_FUNC(__imp__sub_00155850) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155850 fld [0x001F9A14]
	{ uint32_t ea = (uint32_t)(0x1F9A14u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155856 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155858 fstp [0x0029E928]
	{ uint32_t ea = (uint32_t)(0x29E928u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015585E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155850, __imp__sub_00155850)

X86_FUNC(__imp__sub_00155860) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155860 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155866 fdiv [0x001F9A14]
	{ uint32_t ea = (uint32_t)(0x1F9A14u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 0015586C fstp [0x0029E918]
	{ uint32_t ea = (uint32_t)(0x29E918u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155872 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155860, __imp__sub_00155860)

X86_FUNC(__imp__sub_00155880) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155880 fld [0x001F9A14]
	{ uint32_t ea = (uint32_t)(0x1F9A14u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155886 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015588C fstp [0x0029E920]
	{ uint32_t ea = (uint32_t)(0x29E920u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155892 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155880, __imp__sub_00155880)

X86_FUNC(__imp__sub_001558A0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001558A0 fld [0x001F9A14]
	{ uint32_t ea = (uint32_t)(0x1F9A14u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001558A6 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 001558AC fstp [0x0029E914]
	{ uint32_t ea = (uint32_t)(0x29E914u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001558B2 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001558A0, __imp__sub_001558A0)

X86_FUNC(__imp__sub_001558C0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001558C0 mov eax, [0x001F9A20]
	{ uint32_t ea = (uint32_t)(0x1F9A20u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001558C5 mov [0x0029E924], eax
	{ uint32_t ea = (uint32_t)(0x29E924u); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001558CA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001558C0, __imp__sub_001558C0)

X86_FUNC(__imp__sub_001558D0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001558D0 mov eax, [0x00296F74]
	{ uint32_t ea = (uint32_t)(0x296F74u); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 001558D5 mov [0x0029E91C], eax
	{ uint32_t ea = (uint32_t)(0x29E91Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 001558DA ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001558D0, __imp__sub_001558D0)

X86_FUNC(__imp__sub_001558E0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001558E0 fld [0x001F99F0]
	{ uint32_t ea = (uint32_t)(0x1F99F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001558E6 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 001558E8 fstp [0x0029E910]
	{ uint32_t ea = (uint32_t)(0x29E910u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 001558EE ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001558E0, __imp__sub_001558E0)

X86_FUNC(__imp__sub_001558F0) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 001558F0 fld [0x0021AD3C]
	{ uint32_t ea = (uint32_t)(0x21AD3Cu); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 001558F6 fdiv [0x001F99F0]
	{ uint32_t ea = (uint32_t)(0x1F99F0u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d / s)); }
	// 001558FC fstp [0x0029E8F0]
	{ uint32_t ea = (uint32_t)(0x29E8F0u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155902 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_001558F0, __imp__sub_001558F0)

X86_FUNC(__imp__sub_00155910) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155910 fld [0x001F99F0]
	{ uint32_t ea = (uint32_t)(0x1F99F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155916 fmul [0x0021AD48]
	{ uint32_t ea = (uint32_t)(0x21AD48u); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015591C fstp [0x0029E908]
	{ uint32_t ea = (uint32_t)(0x29E908u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155922 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155910, __imp__sub_00155910)

X86_FUNC(__imp__sub_00155930) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155930 fld [0x001F99F0]
	{ uint32_t ea = (uint32_t)(0x1F99F0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155936 fmul [0x0021AD6C]
	{ uint32_t ea = (uint32_t)(0x21AD6Cu); double s = (double)X86_MEMF32(ea); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d * s)); }
	// 0015593C fstp [0x0029E8EC]
	{ uint32_t ea = (uint32_t)(0x29E8ECu); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 00155942 ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155930, __imp__sub_00155930)

X86_FUNC(__imp__sub_00155950) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155950 mov eax, [0x001F99FC]
	{ uint32_t ea = (uint32_t)(0x1F99FCu); ctx.eax = (uint32_t)(X86_MEM32(ea)); }
	// 00155955 mov [0x0029E90C], eax
	{ uint32_t ea = (uint32_t)(0x29E90Cu); X86_MEM32(ea) = (uint32_t)(ctx.eax); }
	// 0015595A ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155950, __imp__sub_00155950)

X86_FUNC(__imp__sub_00155960) {
	X86_LOAD_FLAGS();
	uint32_t ca = 0, cb = 0;
	(void)ca; (void)cb;
	// 00155960 fld [0x001F99E0]
	{ uint32_t ea = (uint32_t)(0x1F99E0u); x87_push(ctx, (double)X86_MEMF32(ea)); }
	// 00155966 fadd st0, st0
	{ double s = X87_ST(0); double d = X87_ST(0); X87_ST(0) = x87_prec(ctx, (d + s)); }
	// 00155968 fstp [0x0029E8E8]
	{ uint32_t ea = (uint32_t)(0x29E8E8u); X86_MEMF32(ea) = (float)X87_ST(0); x87_pop(ctx); }
	// 0015596E ret
	ctx.esp += 4; return;
}
X86_WEAK_FUNC(sub_00155960, __imp__sub_00155960)

