
#ifndef __XGEN_H__
#define __XGEN_H__ (1)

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

#if !defined(xgen_proc)
#   define  xgen_proc   static
#endif

#if !defined(xgen_Assert)
#   define  xgen_Assert(...)
#endif

#define xgen_bool8      xgen_u8
#define xgen_bool32     xgen_u32

#define xgen_TRUE   (1)
#define xgen_FALSE  (0)

#define xgen_RegCount (16)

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
} xgen_reg64;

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

xgen_proc void          xgen_MovReg64Imm64      (xgen_out* Out, xgen_reg64 Reg, xgen_u64 Imm64);
xgen_proc void          xgen_Ret                (xgen_out* Out);

#if defined(XGEN_IMPLEMENTATION)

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

#define xgen__REX(B, X, R, W) \
    (0x40 | (B) | ((X) << 1) | ((R) << 2) | ((W) << 3))

#define xgen__ModRM(Mode, Reg, RM) \
    (((Mode) << 6) | ((Reg) << 3) | (RM))

#define xgen__REX_OpCode8(Out, REX, OpCode8) \
    xgen__Emit16(Out, (REX) | ((OpCode8) << 8))

#define xgen__REX_OpCode8_ModRM(Out, REX, OpCode8, ModRM) \
    xgen__Emit24(Out, (REX) | ((OpCode8) << 8) | ((ModRM) << 16))

xgen_proc void xgen_MovReg64Imm64(xgen_out* Out, xgen_reg64 Reg, xgen_u64 Imm64)
{
    xgen_bool32 ExtendedReg = (Reg >= 8);

    xgen__REX_OpCode8(
        Out,
        xgen__REX(ExtendedReg, 0, 0, 1),
        0xb8 + (Reg & 0x7)
    );

    xgen__Emit64(Out, Imm64);
}

xgen_proc void xgen_Ret(xgen_out* Out)
{
    xgen__Emit8(Out, 0xc3);
}

#endif /* XGEN_IMPLEMENTATION */
#endif /* __XGEN_H__ */

