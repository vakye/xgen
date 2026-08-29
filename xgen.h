
#ifndef __XGEN_H__
#define __XGEN_H__ (1)

/* Types */

#if !defined(XGEN_ALREADY_DEFINED_TYPES)
#   define xgen_s8      signed char
#   define xgen_s16     signed short
#   define xgen_s32     signed int
#   define xgen_s64     signed long long
#   define xgen_ssize   xgen_s64
#   define xgen_u8      unsigned char
#   define xgen_u16     unsigned short
#   define xgen_u32     unsigned int
#   define xgen_u64     unsigned long long
#   define xgen_usize   xgen_u64
#endif

#define xgen_bool8      xgen_u8
#define xgen_bool32     xgen_u32

/* Constants */

#define xgen_TRUE   (1)
#define xgen_FALSE  (0)

/* Macros and keywords */

#if !defined(xgen_proc)
#   define  xgen_proc   static
#endif

#if !defined(xgen_Assert)
#   define  xgen_Assert(...)
#endif

/* Registers */

typedef enum xgen_reg8
{
    xgen_AL     = 0,
    xgen_CL     = 1,
    xgen_DL     = 2,
    xgen_BL     = 3,
    xgen_AH     = 4,
    xgen_CH     = 5,
    xgen_DH     = 6,
    xgen_BH     = 7,

    /* If an 8-bit instruction contains one of the registers above this point 
     * then the x86_64 REX prefix is used, meaning that any AH, CH, DH, and BH
     * register automatically turns into SPL, BPL, SIL, and DIL respectively.
     * For example:
     *
     *          xgen_MovReg8Reg8(xgen_R8B, xgen_AH)
     *
     * will actually generate `mov r8b, spl` instead of `mov r8b, ah`.
     *
     * !!! Please be mindful of this x86_64 quirk when generating 8-bit instructions !!!
     */

    xgen_R8B    = 8,
    xgen_R9B    = 9,
    xgen_R10B   = 10,
    xgen_R11B   = 11,
    xgen_R12B   = 12,
    xgen_R13B   = 13,
    xgen_R14B   = 14,
    xgen_R15B   = 15,

    /* Not the actual register encoding index, but are xgen exclusive
     * indices for the code generator to recognize them.
     */
    xgen_SPL    = 16,
    xgen_BPL    = 17,
    xgen_SIL    = 18,
    xgen_DIL    = 19,

    xgen_RegCount8,
} xgen_reg8;

typedef enum xgen_reg16
{
    xgen_AX     = 0,
    xgen_CX     = 1,
    xgen_DX     = 2,
    xgen_BX     = 3,
    xgen_SP     = 4,
    xgen_BP     = 5,
    xgen_SI     = 6,
    xgen_DI     = 7,
    xgen_R8W    = 8,
    xgen_R9W    = 9,
    xgen_R10W   = 10,
    xgen_R11W   = 11,
    xgen_R12W   = 12,
    xgen_R13W   = 13,
    xgen_R14W   = 14,
    xgen_R15W   = 15,

    xgen_RegCount16,
} xgen_reg16;

typedef enum xgen_reg32
{
    xgen_EAX    = 0,
    xgen_ECX    = 1,
    xgen_EDX    = 2,
    xgen_EBX    = 3,
    xgen_ESP    = 4,
    xgen_EBP    = 5,
    xgen_ESI    = 6,
    xgen_EDI    = 7,
    xgen_R8D    = 8,
    xgen_R9D    = 9,
    xgen_R10D   = 10,
    xgen_R11D   = 11,
    xgen_R12D   = 12,
    xgen_R13D   = 13,
    xgen_R14D   = 14,
    xgen_R15D   = 15,

    xgen_RegCount32,
} xgen_reg32;

typedef enum xgen_reg64
{
    xgen_RAX = 0,
    xgen_RCX = 1,
    xgen_RDX = 2,
    xgen_RBX = 3,
    xgen_RSP = 4,
    xgen_RBP = 5,
    xgen_RSI = 6,
    xgen_RDI = 7,
    xgen_R8  = 8,
    xgen_R9  = 9,
    xgen_R10 = 10,
    xgen_R11 = 11,
    xgen_R12 = 12,
    xgen_R13 = 13,
    xgen_R14 = 14,
    xgen_R15 = 15,

    xgen_RegCount64,
} xgen_reg64;

/* General */

typedef struct xgen_out xgen_out;

typedef struct xgen_begin_info
{
    void*       BufferBase;
    xgen_usize  BufferSize;
} xgen_begin_info;

xgen_proc void          xgen_BeginGenerating    (xgen_out* Out, xgen_begin_info* Info);
xgen_proc void          xgen_EndGenerating      (xgen_out* Out);
xgen_proc xgen_usize    xgen_GetGeneratedSize   (xgen_out* Out);
xgen_proc xgen_usize    xgen_GetTotalSize       (xgen_out* Out);

/* MOV(reg, imm) instructions */
/* Example:
 *      xgen_MovReg64Imm64(Out, xgen_RAX, 100) => "mov rax, 100"
 */

xgen_proc void          xgen_MovReg8Imm8        (xgen_out* Out, xgen_reg8  Reg, xgen_u8  Imm8);
xgen_proc void          xgen_MovReg16Imm16      (xgen_out* Out, xgen_reg16 Reg, xgen_u16 Imm16);
xgen_proc void          xgen_MovReg32Imm32      (xgen_out* Out, xgen_reg32 Reg, xgen_u32 Imm32);
xgen_proc void          xgen_MovReg64Imm64      (xgen_out* Out, xgen_reg64 Reg, xgen_u64 Imm64);

/* MOV(reg, reg) instructions */
/* Example:
 *      xgen_MovReg32Reg32(Out, xgen_RAX, xgen_RCX) => "mov rax, rcx"
 */

xgen_proc void          xgen_MovReg8Reg8        (xgen_out* Out, xgen_reg8  Dest, xgen_reg8  Source);
xgen_proc void          xgen_MovReg16Reg16      (xgen_out* Out, xgen_reg16 Dest, xgen_reg16 Source);
xgen_proc void          xgen_MovReg32Reg32      (xgen_out* Out, xgen_reg32 Dest, xgen_reg32 Source);
xgen_proc void          xgen_MovReg64Reg64      (xgen_out* Out, xgen_reg64 Dest, xgen_reg64 Source);

/* MOV(reg, mem_reg) instructions */
/* Example:
 *      xgen_MovReg32MemReg64(Out, xgen_EAX, xgen_RCX) => "mov eax, [rcx]"
 */

xgen_proc void          xgen_MovReg8MemReg64    (xgen_out* Out, xgen_reg8  Dest, xgen_reg64 Source);
xgen_proc void          xgen_MovReg16MemReg64   (xgen_out* Out, xgen_reg16 Dest, xgen_reg64 Source);
xgen_proc void          xgen_MovReg32MemReg64   (xgen_out* Out, xgen_reg32 Dest, xgen_reg64 Source);
xgen_proc void          xgen_MovReg64MemReg64   (xgen_out* Out, xgen_reg64 Dest, xgen_reg64 Source);

/* RET instructions */
/* Example:
 *      xgen_Ret(Out) => "ret"
 */

xgen_proc void          xgen_Ret                (xgen_out* Out);

/* Implementation */

#if defined(XGEN_IMPLEMENTATION)

/* General */

struct xgen_out
{
    xgen_u8*    BufferBase;     /* Base address of target output buffer. */
    xgen_usize  BufferSize;     /* Maximum size of target output buffer. */
    xgen_usize  BufferUsed;     /* Bytes already emitted to target output buffer. */
    xgen_usize  TotalSize;      /* Total size of code emitted. May be larger than the target output buffer size. */
};

xgen_proc void xgen_BeginGenerating(xgen_out* Out, xgen_begin_info* Info)
{
    Out->BufferBase = Info->BufferBase;
    Out->BufferSize = Info->BufferSize;
}

xgen_proc void xgen_EndGenerating(xgen_out* Out)
{
    Out->BufferBase = 0;
    Out->BufferSize = 0;
}

xgen_proc xgen_usize xgen_GetGeneratedSize(xgen_out* Out)
{
    return (Out->BufferUsed);
}

xgen_proc xgen_usize xgen_GetTotalSize(xgen_out* Out)
{
    return (Out->TotalSize);
}

/* Emit */

xgen_proc void xgen__EmitBytes(xgen_out* Out, void* Data, xgen_usize Size)
{
    if (Out->BufferUsed + Size <= Out->BufferSize)
    {
        xgen_u8* Dest = Out->BufferBase + Out->BufferUsed;
        xgen_u8* Source = (xgen_u8*)Data;

        for (xgen_usize Index = 0; Index < Size; Index++)
            Dest[Index] = Source[Index];

        Out->BufferUsed += Size;
    }

    Out->TotalSize += Size;
}

xgen_proc void xgen__Emit8 (xgen_out* Out, xgen_u8  Value) { xgen__EmitBytes(Out, &Value, 1); }
xgen_proc void xgen__Emit16(xgen_out* Out, xgen_u16 Value) { xgen__EmitBytes(Out, &Value, 2); }
xgen_proc void xgen__Emit24(xgen_out* Out, xgen_u32 Value) { xgen__EmitBytes(Out, &Value, 3); }
xgen_proc void xgen__Emit32(xgen_out* Out, xgen_u32 Value) { xgen__EmitBytes(Out, &Value, 4); }
xgen_proc void xgen__Emit40(xgen_out* Out, xgen_u64 Value) { xgen__EmitBytes(Out, &Value, 5); }
xgen_proc void xgen__Emit48(xgen_out* Out, xgen_u64 Value) { xgen__EmitBytes(Out, &Value, 6); }
xgen_proc void xgen__Emit56(xgen_out* Out, xgen_u64 Value) { xgen__EmitBytes(Out, &Value, 7); }
xgen_proc void xgen__Emit64(xgen_out* Out, xgen_u64 Value) { xgen__EmitBytes(Out, &Value, 8); }

/* Construction macros. Least significant bits goes first. */

#define xgen__REX(B, X, R, W) \
    (0x40 | (B) | ((X) << 1) | ((R) << 2) | ((W) << 3))

#define xgen__ModRM(RM, Reg, Mode) \
    ((RM) | ((Reg) << 3) | ((Mode) << 6))

#define xgen__SIB(Base, Index, ScaleMode) \
    ((Base) | ((Index) << 3) | ((ScaleMode) << 6))

/* MOV(reg, imm) instructions */

xgen_proc void xgen_MovReg8Imm8(xgen_out* Out, xgen_reg8  Reg, xgen_u8  Imm8)
{
    if (Reg >= 16)
    {
        xgen__Emit8(Out, xgen__REX(0, 0, 0, 0));
        Reg -= 12;
    }
    else if (Reg >= 8)
    {
        xgen__Emit8(Out, xgen__REX(1, 0, 0, 0));
    }

    xgen__Emit8(Out, 0xb0 + (Reg & 0x7));
    xgen__Emit8(Out, Imm8);
}

xgen_proc void xgen_MovReg16Imm16(xgen_out* Out, xgen_reg16 Reg, xgen_u16 Imm16)
{
    xgen__Emit8 (Out, 0x66);

    if (Reg >= 8)
        xgen__Emit8(Out, xgen__REX(1, 0, 0, 0));

    xgen__Emit8 (Out, 0xb8 + (Reg & 0x7));
    xgen__Emit16(Out, Imm16);
}

xgen_proc void xgen_MovReg32Imm32(xgen_out* Out, xgen_reg32 Reg, xgen_u32 Imm32)
{
    if (Reg >= 8)
        xgen__Emit8(Out, xgen__REX(1, 0, 0, 0));

    xgen__Emit8 (Out, 0xb8 + (Reg & 0x7));
    xgen__Emit32(Out, Imm32);
}

xgen_proc void xgen_MovReg64Imm64(xgen_out* Out, xgen_reg64 Reg, xgen_u64 Imm64)
{
    xgen_bool32 ExtendedReg = (Reg >= 8);

    xgen__Emit8 (Out, xgen__REX(ExtendedReg, 0, 0, 1));
    xgen__Emit8 (Out, 0xb8 + (Reg & 0x7));
    xgen__Emit64(Out, Imm64);
}

/* MOV(reg, reg) instructions */

xgen_proc void xgen_MovReg8Reg8(xgen_out* Out, xgen_reg8 Dest, xgen_reg8 Source)
{
    xgen_bool32 ExtendedDest   = (Dest   >= 8);
    xgen_bool32 ExtendedSource = (Source >= 8);
    xgen_bool32 ShouldEmitREX  = ExtendedDest || ExtendedSource;

    if (Dest >= 16)
    {
        ExtendedDest = xgen_FALSE;
        Dest -= 12;
    }

    if (Source >= 16)
    {
        ExtendedSource = xgen_FALSE;
        Source -= 12;
    }

    xgen_u8 REX = xgen__REX(ExtendedSource, 0, ExtendedDest, 0);

    if (ShouldEmitREX)
        xgen__Emit8(Out, REX);

    xgen__Emit8(Out, 0x8a);
    xgen__Emit8(Out, xgen__ModRM(Source & 0x7, Dest & 0x7, 0x3));
}

xgen_proc void xgen_MovReg16Reg16(xgen_out* Out, xgen_reg16 Dest, xgen_reg16 Source)
{
    xgen_bool32 ExtendedDest   = (Dest   >= 8);
    xgen_bool32 ExtendedSource = (Source >= 8);

    xgen_u8 REX = xgen__REX(ExtendedSource, 0, ExtendedDest, 0);

    xgen__Emit8(Out, 0x66);

    if (REX & 0x7)
        xgen__Emit8(Out, REX);

    xgen__Emit8(Out, 0x8b);
    xgen__Emit8(Out, xgen__ModRM(Source & 0x7, Dest & 0x7, 0x3));
}

xgen_proc void xgen_MovReg32Reg32(xgen_out* Out, xgen_reg32 Dest, xgen_reg32 Source)
{
    xgen_bool32 ExtendedDest   = (Dest   >= 8);
    xgen_bool32 ExtendedSource = (Source >= 8);

    xgen_u8 REX = xgen__REX(ExtendedSource, 0, ExtendedDest, 0);

    if (REX & 0x7)
        xgen__Emit8(Out, REX);

    xgen__Emit8(Out, 0x8b);
    xgen__Emit8(Out, xgen__ModRM(Source & 0x7, Dest & 0x7, 0x3));
}

xgen_proc void xgen_MovReg64Reg64(xgen_out* Out, xgen_reg64 Dest, xgen_reg64 Source)
{
    xgen_bool32 ExtendedDest   = (Dest   >= 8);
    xgen_bool32 ExtendedSource = (Source >= 8);

    xgen__Emit8(Out, xgen__REX(ExtendedSource, 0, ExtendedDest, 1));
    xgen__Emit8(Out, 0x8b);
    xgen__Emit8(Out, xgen__ModRM(Source & 0x7, Dest & 0x7, 0x3));
}

/* MOV(reg, mem_reg) instructions */

xgen_proc void xgen_MovReg8MemReg64(xgen_out* Out, xgen_reg8 Dest, xgen_reg64 Source)
{
    xgen_bool32 ExtendedDest   = (Dest   >= 8);
    xgen_bool32 ExtendedSource = (Source >= 8);
    xgen_bool32 ShouldEmitREX  = ExtendedDest || ExtendedSource;
    xgen_bool32 ShouldUseSIB   = ((Source & 0x7) == 4) || ((Source & 0x7) == 5);

    if (Dest >= 16)
    {
        ExtendedDest = xgen_FALSE;
        Dest -= 12;
    }

    xgen_u8 REX = xgen__REX(ExtendedSource, 0, ExtendedDest, 0);

    if (ShouldEmitREX)
        xgen__Emit8(Out, REX);

    xgen__Emit8(Out, 0x8a);

    if ((Source & 0x7) == 5)
    {
        xgen__Emit8(Out, xgen__ModRM(0x4, Dest & 0x7, 0x01));
        xgen__Emit8(Out, xgen__SIB(Source & 0x7, 0x4, 0x0));
        xgen__Emit8(Out, 0x00);
    }
    else
    {
        xgen__Emit8(Out, xgen__ModRM(Source & 0x7, Dest & 0x7, 0x00));

        if (ShouldUseSIB)
            xgen__Emit8(Out, xgen__SIB(Source & 0x7, 0x4, 0x0));
    }
}

xgen_proc void xgen_MovReg16MemReg64(xgen_out* Out, xgen_reg16 Dest, xgen_reg64 Source)
{
    xgen_bool32 ExtendedDest   = (Dest   >= 8);
    xgen_bool32 ExtendedSource = (Source >= 8);
    xgen_bool32 ShouldEmitREX  = ExtendedDest || ExtendedSource;
    xgen_bool32 ShouldUseSIB   = ((Source & 0x7) == 4) || ((Source & 0x7) == 5);

    xgen_u8 REX = xgen__REX(ExtendedSource, 0, ExtendedDest, 0);

    xgen__Emit8(Out, 0x66);

    if (ShouldEmitREX)
        xgen__Emit8(Out, REX);

    xgen__Emit8(Out, 0x8b);

    if ((Source & 0x7) == 5)
    {
        xgen__Emit8(Out, xgen__ModRM(0x4, Dest & 0x7, 0x01));
        xgen__Emit8(Out, xgen__SIB(Source & 0x7, 0x4, 0x0));
        xgen__Emit8(Out, 0x00);
    }
    else
    {
        xgen__Emit8(Out, xgen__ModRM(Source & 0x7, Dest & 0x7, 0x00));

        if (ShouldUseSIB)
            xgen__Emit8(Out, xgen__SIB(Source & 0x7, 0x4, 0x0));
    }
}

xgen_proc void xgen_MovReg32MemReg64(xgen_out* Out, xgen_reg32 Dest, xgen_reg64 Source)
{
    xgen_bool32 ExtendedDest   = (Dest   >= 8);
    xgen_bool32 ExtendedSource = (Source >= 8);
    xgen_bool32 ShouldEmitREX  = ExtendedDest || ExtendedSource;
    xgen_bool32 ShouldUseSIB   = ((Source & 0x7) == 4) || ((Source & 0x7) == 5);

    xgen_u8 REX = xgen__REX(ExtendedSource, 0, ExtendedDest, 0);

    if (ShouldEmitREX)
        xgen__Emit8(Out, REX);

    xgen__Emit8(Out, 0x8b);

    if ((Source & 0x7) == 5)
    {
        xgen__Emit8(Out, xgen__ModRM(0x4, Dest & 0x7, 0x01));
        xgen__Emit8(Out, xgen__SIB(Source & 0x7, 0x4, 0x0));
        xgen__Emit8(Out, 0x00);
    }
    else
    {
        xgen__Emit8(Out, xgen__ModRM(Source & 0x7, Dest & 0x7, 0x00));

        if (ShouldUseSIB)
            xgen__Emit8(Out, xgen__SIB(Source & 0x7, 0x4, 0x0));
    }
}

xgen_proc void xgen_MovReg64MemReg64(xgen_out* Out, xgen_reg64 Dest, xgen_reg64 Source)
{
    xgen_bool32 ExtendedDest   = (Dest   >= 8);
    xgen_bool32 ExtendedSource = (Source >= 8);
    xgen_bool32 ShouldUseSIB   = ((Source & 0x7) == 4) || ((Source & 0x7) == 5);

    xgen__Emit8(Out, xgen__REX(ExtendedSource, 0, ExtendedDest, 1));
    xgen__Emit8(Out, 0x8b);

    if ((Source & 0x7) == 5)
    {
        xgen__Emit8(Out, xgen__ModRM(0x4, Dest & 0x7, 0x01));
        xgen__Emit8(Out, xgen__SIB(Source & 0x7, 0x4, 0x0));
        xgen__Emit8(Out, 0x00);
    }
    else
    {
        xgen__Emit8(Out, xgen__ModRM(Source & 0x7, Dest & 0x7, 0x00));

        if (ShouldUseSIB)
            xgen__Emit8(Out, xgen__SIB(Source & 0x7, 0x4, 0x0));
    }
}

/* RET instructions */

xgen_proc void xgen_Ret(xgen_out* Out)
{
    xgen__Emit8(Out, 0xc3);
}

#endif /* XGEN_IMPLEMENTATION */
#endif /* __XGEN_H__ */

