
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

#define xgen_S32_MIN ((xgen_s32)(-2147483648))
#define xgen_S32_MAX ((xgen_s32)(+2147483647))

/* Macros and keywords */

#if !defined(xgen_proc)
#   define  xgen_proc   static
#endif

#if !defined(xgen_Assert)
#   define  xgen_Assert(Expression, ErrorString) (void)0
#endif

/* Registers */

typedef xgen_u8 xgen_reg;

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

/* Labels and relocations:
 *      + Some x86_64 instructions can compute offsets to memory addresses using
 *        a signed 32-bit integer displacement. For example, the instruction
 *              mov rax, [rip - 0x7f]
 *        computes a memory address using the instruction pointer and the offset
 *        -0x7f. xgen uses xgen_label and xgen_rel32 to generate such instructions.
 *
 *      + xgen_label represents the target memory address, while xgen_rel32
 *        represents the offset displacement that needs to be computed. At the
 *        end of code generation, xgen will receive all xgen_rel32 entries
 *        from the user, and will proceed to compute and write in all necessary
 *        displacements in the code buffer.
 */

typedef enum xgen_label_kind
{
    xgen_LABEL_KIND_NONE    = 0,        /* Laben not yet specified */
    xgen_LABEL_KIND_OFFSET  = 1,        /* Offset within code buffer */
    xgen_LABEL_KIND_ADDRESS = 2,        /* Raw memory address */
} xgen_label_kind;

typedef struct xgen_label
{
    xgen_label_kind Kind;
    union
    {
        xgen_usize  Offset;
        void*       Address;
    };
} xgen_label;

typedef struct xgen_rel32
{
    xgen_label* Target;   /* Target label to perform compute an offset to */
    xgen_usize  Offset;   /* Offset within code buffer to REL32 displacement */
} xgen_rel32;

// Functions that work with labels and relocations are detailed below

/* Memory operand encoding */

typedef enum xgen_mem_kind
{
    xgen_MEM_KIND_REG = 0,              /* MemoryAddress = Reg64 */
    xgen_MEM_KIND_REG_DISP8,            /* MemoryAddress = Reg64 + Disp8 */
    xgen_MEM_KIND_REG_DISP32,           /* MemoryAddress = Reg64 + Disp32 */
    xgen_MEM_KIND_SIB,                  /* MemoryAddress = BaseReg64 + IndexReg64*Scale */
    xgen_MEM_KIND_SIB_DISP8,            /* MemoryAddress = BaseReg64 + IndexReg64*Scale + Disp8 */
    xgen_MEM_KIND_SIB_DISP32,           /* MemoryAddress = BaseReg64 + IndexReg64*Scale + Disp32 */
    xgen_MEM_KIND_REG_SCALE_DISP32,     /* MemoryAddress = Reg64*Scale + Disp32 */
    xgen_MEM_KIND_RIP_REL32,            /* MemoryAddress = InstructionPointer + Rel32 */
} xgen_mem_kind;

typedef enum xgen_sib_scale
{
    xgen_SCALE_1 = 0,
    xgen_SCALE_2 = 1,
    xgen_SCALE_4 = 2,
    xgen_SCALE_8 = 3,

    xgen_SCALE_COUNT,
} xgen_sib_scale;

typedef struct xgen_mem
{
    xgen_mem_kind Kind;

    union
    {
        xgen_reg64 Reg;

        struct
        {
            xgen_reg64      Base;
            xgen_reg64      Index;
            xgen_sib_scale  Scale;
        } Sib;
    };

    union
    {
        xgen_s8 Disp8;
        xgen_s32 Disp32;
        xgen_rel32* Rel32;
    };
} xgen_mem;

#define xgen_MemReg(R)                      &(xgen_mem){.Kind = xgen_MEM_KIND_REG,                  .Reg = R}
#define xgen_MemRegDisp8(R, D)              &(xgen_mem){.Kind = xgen_MEM_KIND_REG_DISP8,            .Reg = R, .Disp8 = D}
#define xgen_MemRegDisp32(R, D)             &(xgen_mem){.Kind = xgen_MEM_KIND_REG_DISP32,           .Reg = R, .Disp32 = D}

#define xgen_MemSib(B, I, S)                &(xgen_mem){.Kind = xgen_MEM_KIND_SIB,                  .Sib = {B, I, S}}
#define xgen_MemSibDisp8(B, I, S, D)        &(xgen_mem){.Kind = xgen_MEM_KIND_SIB_DISP8,            .Sib = {B, I, S}, .Disp8 = D}
#define xgen_MemSibDisp32(B, I, S, D)       &(xgen_mem){.Kind = xgen_MEM_KIND_SIB_DISP32,           .Sib = {B, I, S}, .Disp32 = D}

#define xgen_MemRegScaleDisp32(R, S, D)     &(xgen_mem){.Kind = xgen_MEM_KIND_REG_SCALE_DISP32,     .Sib = {0, R, S}, .Disp32 = D}

#define xgen_MemRipRel32(PointerToRel32)    &(xgen_mem){.Kind = xgen_MEM_KIND_RIP_REL32,            .Rel32 = PointerToRel32}

/* General */

typedef struct xgen_out xgen_out;

typedef struct xgen_begin_info
{
    void*       BufferBase;
    xgen_usize  BufferSize;
} xgen_begin_info;

xgen_proc void       xgen_BeginGenerating   (xgen_out* Out, xgen_begin_info* Info);    /* Begin generating code */
xgen_proc void       xgen_EndGenerating     (xgen_out* Out);                           /* End generating code */
xgen_proc xgen_usize xgen_GetGeneratedSize  (xgen_out* Out);                           /* Get amount of bytes already emitted to buffer. */
xgen_proc xgen_usize xgen_GetTotalSize      (xgen_out* Out);                           /* Get total bytes emitted. May be larger than buffer size */
xgen_proc void       xgen_SetCodeBase       (xgen_out* Out, void* BaseAddress);        /* Specifies base address for code. Once specified, labels containing raw memory addresses can be resolved. */
xgen_proc void       xgen_CopyCodeTo        (xgen_out* Out, void* Dest);                /* Copy generated code to a user-specified memory location */

/* Label and relocations */

#define xgen_LabelToBeSpecified()       (xgen_label){.Kind = xgen_LABEL_KIND_NONE}
#define xgen_LabelToAddress(Pointer)    (xgen_label){.Kind = xgen_LABEL_KIND_ADDRESS, .Address = Pointer}
#define xgen_Rel32To(PointerToLabel)    (xgen_rel32){.Target = PointerToLabel}

xgen_proc void xgen_SpecifyLabelHere(xgen_out* Out, xgen_label* Label);  /* Places label at the current instruction pointer. May be larger than buffer size */
xgen_proc void xgen_SpecifyLabelAddr(xgen_label* Label, void* Address); /* Specifies a label as referencing a particular memory address. */

xgen_proc void xgen_ResolveRel32(xgen_out* Out, xgen_rel32* Rel32);     /* Resolves a rel32 relocation. Placed labels can be resolved as along as they're initialized with a valid offset. Memory address labels require a base address set with xgen_SetCodeBase(). */

/* MOV instructions */

    /* MOV(reg, imm) instructions */

    xgen_proc void xgen_MovReg8Imm8     (xgen_out* Out, xgen_reg8  Reg, xgen_u8  Imm8);         /* mov reg, imm8 */
    xgen_proc void xgen_MovReg16Imm16   (xgen_out* Out, xgen_reg16 Reg, xgen_u16 Imm16);        /* mov reg, imm16 */
    xgen_proc void xgen_MovReg32Imm32   (xgen_out* Out, xgen_reg32 Reg, xgen_u32 Imm32);        /* mov reg, imm32 */
    xgen_proc void xgen_MovReg64Imm64   (xgen_out* Out, xgen_reg64 Reg, xgen_u64 Imm64);        /* mov reg, imm64 */

    /* MOV(reg, reg) instructions */

    xgen_proc void xgen_MovReg8Reg8     (xgen_out* Out, xgen_reg8  Dest, xgen_reg8  Source);    /* mov dest_reg8, source_reg8 */
    xgen_proc void xgen_MovReg16Reg16   (xgen_out* Out, xgen_reg16 Dest, xgen_reg16 Source);    /* mov dest_reg16, source_reg16 */
    xgen_proc void xgen_MovReg32Reg32   (xgen_out* Out, xgen_reg32 Dest, xgen_reg32 Source);    /* mov dest_reg32, source_reg32 */
    xgen_proc void xgen_MovReg64Reg64   (xgen_out* Out, xgen_reg64 Dest, xgen_reg64 Source);    /* mov dest_reg64, source_reg64 */

    /* MOV(reg, mem) instructions */

    xgen_proc void xgen_MovReg8Mem      (xgen_out* Out, xgen_reg8  Dest, xgen_mem* Source);     /* mov dest_reg8,  byte  [source_addr64] */
    xgen_proc void xgen_MovReg16Mem     (xgen_out* Out, xgen_reg16 Dest, xgen_mem* Source);     /* mov dest_reg16, word  [source_addr64] */
    xgen_proc void xgen_MovReg32Mem     (xgen_out* Out, xgen_reg32 Dest, xgen_mem* Source);     /* mov dest_reg32, dword [source_addr64] */
    xgen_proc void xgen_MovReg64Mem     (xgen_out* Out, xgen_reg64 Dest, xgen_mem* Source);     /* mov dest_reg64, qword [source_addr64] */

/* RET instructions */

    xgen_proc void xgen_Ret(xgen_out* Out); /* ret */

/* Implementation */

#if defined(XGEN_IMPLEMENTATION)

/* General */

struct xgen_out
{
    xgen_u8*    BufferBase;     /* Base address of target output buffer. */
    xgen_usize  BufferSize;     /* Maximum size of target output buffer. */
    xgen_usize  BufferUsed;     /* Bytes already emitted to target output buffer. */
    xgen_usize  TotalSize;      /* Total size of code emitted. May be larger than the target output buffer size. */
    void*       BaseAddress;    /* Base address of code specified by user */
};

xgen_proc void xgen_BeginGenerating(xgen_out* Out, xgen_begin_info* Info)
{
    Out->BufferBase = Info->BufferBase;
    Out->BufferSize = Info->BufferSize;
}

xgen_proc void xgen_EndGenerating(xgen_out* Out)
{
}

xgen_proc xgen_usize xgen_GetGeneratedSize(xgen_out* Out)
{
    return (Out->BufferUsed);
}

xgen_proc xgen_usize xgen_GetTotalSize(xgen_out* Out)
{
    return (Out->TotalSize);
}

xgen_proc void xgen_SetCodeBase(xgen_out* Out, void* BaseAddress)
{
    Out->BaseAddress = BaseAddress;
}

xgen_proc void xgen_CopyCodeTo(xgen_out* Out, void* DestInit)
{
    xgen_u8* Dest = (xgen_u8*)DestInit;
    xgen_u8* Source = (xgen_u8*)Out->BufferBase;

    for (xgen_usize Index = 0; Index < Out->BufferUsed; Index++)
        *Dest++ = *Source++;
}

/* Label and relocations */

xgen_proc void xgen_SpecifyLabelHere(xgen_out* Out, xgen_label* Label)
{
    xgen_Assert(Label->Kind == xgen_LABEL_KIND_NONE, "Label was already specified.");
    Label->Kind   = xgen_LABEL_KIND_OFFSET;
    Label->Offset = Out->TotalSize;
}

xgen_proc void xgen_SpecifyLabelAddr(xgen_label* Label, void* Address)
{
    xgen_Assert(Label->Kind == xgen_LABEL_KIND_NONE, "Label was already specified.");
    Label->Kind    = xgen_LABEL_KIND_ADDRESS;
    Label->Address = Address;
}

xgen_proc void xgen_ResolveRel32(xgen_out* Out, xgen_rel32* Rel32)
{
    xgen_Assert(Rel32->Target,                          "Rel32 target label is invalid");
    xgen_Assert(Rel32->Offset + 4 <= Out->TotalSize,    "Rel32 offset is invalid");

    xgen_label* Label = Rel32->Target;
    xgen_ssize Offset = 0;

    switch (Label->Kind)
    {
        case xgen_LABEL_KIND_NONE:
        {
            xgen_Assert(xgen_FALSE, "Rel32 target label is not specified. Cannot resolve.");
        } break;

        case xgen_LABEL_KIND_OFFSET:
        {
            xgen_Assert(Label->Offset <= Out->TotalSize, "Rel32 target label has invalid offset");
            Offset = (xgen_ssize)Label->Offset - (xgen_ssize)Rel32->Offset - 4;
        } break;

        case xgen_LABEL_KIND_ADDRESS:
        {
            xgen_Assert(Out->BaseAddress, "Rel32 target label is a raw memory address, which requires a base address to be set with xgen_SetCodeBase() before resolving.");

            xgen_ssize DestAddress      = (xgen_ssize)Label->Address;
            xgen_ssize SourceAddress    = (xgen_ssize)Out->BaseAddress + Rel32->Offset + 4;

            Offset = DestAddress - SourceAddress;
        } break;
    }

    xgen_Assert((Offset >= xgen_S32_MIN) && (Offset <= xgen_S32_MAX),
        "Computed displacement for rel32 is outside the limits of a signed 32-bit integer.");

    if (Rel32->Offset + 4 <= Out->BufferUsed)
    {
        xgen_s32* WriteAt = (xgen_s32*)((xgen_u8*)Out->BufferBase + Rel32->Offset);
        *WriteAt = (xgen_s32)Offset;
    }
}

/* Emit */

static void xgen__EmitBytes(xgen_out* Out, void* Data, xgen_usize Size)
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

static void xgen__Emit8 (xgen_out* Out, xgen_u8  Value) { xgen__EmitBytes(Out, &Value, 1); }
static void xgen__Emit16(xgen_out* Out, xgen_u16 Value) { xgen__EmitBytes(Out, &Value, 2); }
static void xgen__Emit24(xgen_out* Out, xgen_u32 Value) { xgen__EmitBytes(Out, &Value, 3); }
static void xgen__Emit32(xgen_out* Out, xgen_u32 Value) { xgen__EmitBytes(Out, &Value, 4); }
static void xgen__Emit40(xgen_out* Out, xgen_u64 Value) { xgen__EmitBytes(Out, &Value, 5); }
static void xgen__Emit48(xgen_out* Out, xgen_u64 Value) { xgen__EmitBytes(Out, &Value, 6); }
static void xgen__Emit56(xgen_out* Out, xgen_u64 Value) { xgen__EmitBytes(Out, &Value, 7); }
static void xgen__Emit64(xgen_out* Out, xgen_u64 Value) { xgen__EmitBytes(Out, &Value, 8); }

/* Construction macros. Least significant bits goes first. */

#define xgen__REX(B, X, R, W) \
    (0x40 | (B) | ((X) << 1) | ((R) << 2) | ((W) << 3))

#define xgen__ModRM(RM, Reg, Mode) \
    ((RM) | ((Reg) << 3) | ((Mode) << 6))

#define xgen__SIB(Base, Index, ScaleMode) \
    ((Base) | ((Index) << 3) | ((ScaleMode) << 6))

/* Emit info */

typedef enum xgen__emit_flag
{
    xgen__EMIT_FLAG_REX    = (0x01),
    xgen__EMIT_FLAG_SIB    = (0x02),
    xgen__EMIT_FLAG_DISP8  = (0x04),
    xgen__EMIT_FLAG_DISP32 = (0x08),
    xgen__EMIT_FLAG_REL32  = (0x10),
} xgen__emit_flags;

typedef struct xgen__operand_emit
{
    xgen__emit_flags EmitFlags;

    xgen_u8 REX;
    xgen_u8 ModRM;
    xgen_u8 SIB;

    union
    {
        xgen_s8 Disp8;
        xgen_s32 Disp32;
        xgen_rel32* Rel32;
    };
} xgen__emit_info;

// Assumes reg, reg/mem form. For 16, 32, and 64-bit registers.
static void xgen__GetEmitInfoRegMem(xgen__emit_info* Info, xgen_reg Reg, xgen_mem* Mem)
{
    if (Reg >= 8)
    {
        Info->EmitFlags |= xgen__EMIT_FLAG_REX;
        Info->REX       |= xgen__REX(0, 0, 1, 0);
    }

    Info->ModRM |= xgen__ModRM(0, Reg & 0x7, 0);

    switch (Mem->Kind)
    {
        case xgen_MEM_KIND_REG:
        {
            xgen_reg64 Source = Mem->Reg;

            xgen_Assert(Source < xgen_RegCount64, "Invalid 64-bit register");

            if (Source >= 8)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_REX;
                Info->REX       |= xgen__REX(1, 0, 0, 0);
            }

            if ((Source & 0x7) == 4)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_SIB;
                Info->ModRM     |= xgen__ModRM(0x4, 0x0, 0x0);
                Info->SIB       |= xgen__SIB(0x4, 0x4, 0x0);
            }
            else if ((Source & 0x7) == 5)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_SIB;
                Info->EmitFlags |= xgen__EMIT_FLAG_DISP8;
                Info->ModRM     |= xgen__ModRM(0x4, 0x0, 0x1);
                Info->SIB       |= xgen__SIB(0x5, 0x4, 0x0);
            }
            else
            {
                Info->ModRM |= xgen__ModRM(Source & 0x7, 0x0, 0x0);
            }
        } break;

        case xgen_MEM_KIND_REG_DISP8:
        {
            xgen_reg64 Source = Mem->Reg;

            xgen_Assert(Source < xgen_RegCount64, "Invalid 64-bit register");

            if (Source >= 8)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_REX;
                Info->REX       |= xgen__REX(1, 0, 0, 0);
            }

            Info->EmitFlags |= xgen__EMIT_FLAG_DISP8;
            Info->Disp8      = Mem->Disp8;

            if ((Source & 0x7) == 4)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_SIB;
                Info->ModRM     |= xgen__ModRM(0x4, 0, 0x1);
                Info->SIB       |= xgen__SIB(0x4, 0x4, 0x0);
            }
            else
            {
                Info->ModRM |= xgen__ModRM(Source & 0x7, 0, 0x1);
            }
        } break;

        case xgen_MEM_KIND_REG_DISP32:
        {
            xgen_reg64 Source = Mem->Reg;

            xgen_Assert(Source < xgen_RegCount64, "Invalid 64-bit register");

            if (Source >= 8)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_REX;
                Info->REX       |= xgen__REX(1, 0, 0, 0);
            }

            Info->EmitFlags |= xgen__EMIT_FLAG_DISP32;
            Info->Disp32     = Mem->Disp32;

            if ((Source & 0x7) == 4)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_SIB;
                Info->ModRM     |= xgen__ModRM(0x4, 0, 0x2);
                Info->SIB       |= xgen__SIB(0x4, 0x4, 0x0);
            }
            else
            {
                Info->ModRM |= xgen__ModRM(Source & 0x7, 0, 0x2);
            }
        } break;

        case xgen_MEM_KIND_SIB:
        {
            xgen_reg64      Base  = Mem->Sib.Base;
            xgen_reg64      Index = Mem->Sib.Index;
            xgen_sib_scale  Scale = Mem->Sib.Scale;

            xgen_Assert(Base  < xgen_RegCount64,  "Invalid 64-bit register");
            xgen_Assert(Index < xgen_RegCount64,  "Invalid 64-bit register");
            xgen_Assert(Scale < xgen_SCALE_COUNT, "Invalid SIB scale");

            if (Index == xgen_RSP) xgen_Assert(xgen_FALSE, "Invalid combination of operands");

            if (Base >= 8)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_REX;
                Info->REX       |= xgen__REX(1, 0, 0, 0);
            }

            if (Index >= 8)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_REX;
                Info->REX       |= xgen__REX(0, 1, 0, 0);
            }

            if ((Base & 0x7) == 5)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_SIB;
                Info->EmitFlags |= xgen__EMIT_FLAG_DISP8;
                Info->ModRM     |= xgen__ModRM(0x4, 0x0, 0x1);
                Info->SIB       |= xgen__SIB(Base & 0x7, Index & 0x7, Scale);
                Info->Disp8      = 0x00;
            }
            else
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_SIB;
                Info->ModRM     |= xgen__ModRM(0x4, 0x0, 0x0);
                Info->SIB       |= xgen__SIB(Base & 0x7, Index & 0x7, Scale);
            }
        } break;

        case xgen_MEM_KIND_SIB_DISP8:
        {
            xgen_reg64      Base  = Mem->Sib.Base;
            xgen_reg64      Index = Mem->Sib.Index;
            xgen_sib_scale  Scale = Mem->Sib.Scale;

            xgen_Assert(Base  < xgen_RegCount64,  "Invalid 64-bit register");
            xgen_Assert(Index < xgen_RegCount64,  "Invalid 64-bit register");
            xgen_Assert(Scale < xgen_SCALE_COUNT, "Invalid SIB scale");

            if (Index == xgen_RSP) xgen_Assert(xgen_FALSE, "Invalid combination of operands");

            if (Base >= 8)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_REX;
                Info->REX       |= xgen__REX(1, 0, 0, 0);
            }

            if (Index >= 8)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_REX;
                Info->REX       |= xgen__REX(0, 1, 0, 0);
            }

            Info->EmitFlags |= xgen__EMIT_FLAG_SIB;
            Info->EmitFlags |= xgen__EMIT_FLAG_DISP8;
            Info->ModRM     |= xgen__ModRM(0x4, 0x0, 0x1);
            Info->SIB       |= xgen__SIB(Base & 0x7, Index & 0x7, Scale);
            Info->Disp8      = Mem->Disp8;
        } break;

        case xgen_MEM_KIND_SIB_DISP32:
        {
            xgen_reg64      Base  = Mem->Sib.Base;
            xgen_reg64      Index = Mem->Sib.Index;
            xgen_sib_scale  Scale = Mem->Sib.Scale;

            xgen_Assert(Base  < xgen_RegCount64,  "Invalid 64-bit register");
            xgen_Assert(Index < xgen_RegCount64,  "Invalid 64-bit register");
            xgen_Assert(Scale < xgen_SCALE_COUNT, "Invalid SIB scale");

            if (Index == xgen_RSP) xgen_Assert(xgen_FALSE, "Invalid combination of operands");

            if (Base >= 8)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_REX;
                Info->REX       |= xgen__REX(1, 0, 0, 0);
            }

            if (Index >= 8)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_REX;
                Info->REX       |= xgen__REX(0, 1, 0, 0);
            }

            Info->EmitFlags |= xgen__EMIT_FLAG_SIB;
            Info->EmitFlags |= xgen__EMIT_FLAG_DISP32;
            Info->ModRM     |= xgen__ModRM(0x4, 0x0, 0x2);
            Info->SIB       |= xgen__SIB(Base & 0x7, Index & 0x7, Scale);
            Info->Disp32     = Mem->Disp32;
        } break;

        case xgen_MEM_KIND_REG_SCALE_DISP32:
        {
            xgen_reg64      Index = Mem->Sib.Index;
            xgen_sib_scale  Scale = Mem->Sib.Scale;

            if (Index >= 8)
            {
                Info->EmitFlags |= xgen__EMIT_FLAG_REX;
                Info->REX       |= xgen__REX(0, 1, 0, 0);
            }

            xgen_Assert(Index < xgen_RegCount64,  "Invalid 64-bit register");
            xgen_Assert(Scale < xgen_SCALE_COUNT, "Invalid SIB scale");

            if (Index == xgen_RSP) xgen_Assert(xgen_FALSE, "Invalid combination of operands");

            Info->EmitFlags |= xgen__EMIT_FLAG_SIB;
            Info->EmitFlags |= xgen__EMIT_FLAG_DISP32;
            Info->ModRM     |= xgen__ModRM(0x4, 0x0, 0x0);
            Info->SIB       |= xgen__SIB(xgen_RBP, Index & 0x7, Scale);
            Info->Disp32     = Mem->Disp32;
        } break;

        case xgen_MEM_KIND_RIP_REL32:
        {
            xgen_Assert(Mem->Rel32, "Invalid REL32");

            Info->EmitFlags |= xgen__EMIT_FLAG_REL32;
            Info->ModRM     |= xgen__ModRM(0x5, 0x0, 0x0);
            Info->Rel32      = Mem->Rel32;
        } break;
    }
}

// Assumes reg, reg/mem form. For 8-bit registers.
static void xgen__GetEmitInfoReg8Mem(xgen__emit_info* Info, xgen_reg8 Reg, xgen_mem* Mem)
{
    switch (Mem->Kind)
    {
        default: break;

        case xgen_MEM_KIND_REG:
        case xgen_MEM_KIND_REG_DISP8:
        case xgen_MEM_KIND_REG_DISP32:
        {
            xgen_reg64 Source = Mem->Reg;

            if ((Source >= 8) && ((Reg >= 4) && (Reg <= 7)))
                xgen_Assert(xgen_FALSE, "Invalid combination of operands");
        } break;

        case xgen_MEM_KIND_SIB:
        case xgen_MEM_KIND_SIB_DISP8:
        case xgen_MEM_KIND_SIB_DISP32:
        {
            xgen_reg64 Base  = Mem->Sib.Base;
            xgen_reg64 Index = Mem->Sib.Base;

            xgen_bool32 Extended = (Base >= 8) || (Index >= 8);

            if ((Extended) && ((Reg >= 4) && (Reg <= 7)))
                xgen_Assert(xgen_FALSE, "Invalid combination of operands");
        } break;
    }

    if (Reg >= 16)
    {
        Info->EmitFlags |= xgen__EMIT_FLAG_REX;
        Info->REX       |= xgen__REX(0, 0, 0, 0);
        Reg -= 12;
    }

    xgen__GetEmitInfoRegMem(Info, Reg, Mem);
}

static void xgen__EmitOpCode8WithInfo(xgen_out* Out, xgen_u8 OpCode, xgen__emit_info* EmitInfo)
{
    if (EmitInfo->EmitFlags & xgen__EMIT_FLAG_REX)
        xgen__Emit8(Out, EmitInfo->REX);

    xgen__Emit8(Out, OpCode);
    xgen__Emit8(Out, EmitInfo->ModRM);

    if (EmitInfo->EmitFlags & xgen__EMIT_FLAG_SIB)
        xgen__Emit8(Out, EmitInfo->SIB);

    if (EmitInfo->EmitFlags & xgen__EMIT_FLAG_DISP8)
        xgen__Emit8(Out, EmitInfo->Disp8);

    if (EmitInfo->EmitFlags & xgen__EMIT_FLAG_DISP32)
        xgen__Emit32(Out, EmitInfo->Disp32);

    if (EmitInfo->EmitFlags & xgen__EMIT_FLAG_REL32)
    {
        xgen_rel32* Rel32 = EmitInfo->Rel32;

        Rel32->Offset = Out->TotalSize;
        xgen__Emit32(Out, 0x00000000);
    }
}

/* MOV(reg, imm) instructions */

xgen_proc void xgen_MovReg8Imm8(xgen_out* Out, xgen_reg8  Reg, xgen_u8  Imm8)
{
    xgen_Assert(Reg < xgen_RegCount8, "Invalid 8-bit register");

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
    xgen_Assert(Reg < xgen_RegCount16, "Invalid 16-bit register");

    xgen__Emit8 (Out, 0x66);

    if (Reg >= 8)
        xgen__Emit8(Out, xgen__REX(1, 0, 0, 0));

    xgen__Emit8 (Out, 0xb8 + (Reg & 0x7));
    xgen__Emit16(Out, Imm16);
}

xgen_proc void xgen_MovReg32Imm32(xgen_out* Out, xgen_reg32 Reg, xgen_u32 Imm32)
{
    xgen_Assert(Reg < xgen_RegCount32, "Invalid 32-bit register");

    if (Reg >= 8)
        xgen__Emit8(Out, xgen__REX(1, 0, 0, 0));

    xgen__Emit8 (Out, 0xb8 + (Reg & 0x7));
    xgen__Emit32(Out, Imm32);
}

xgen_proc void xgen_MovReg64Imm64(xgen_out* Out, xgen_reg64 Reg, xgen_u64 Imm64)
{
    xgen_Assert(Reg < xgen_RegCount64, "Invalid 64-bit register");

    xgen_bool32 ExtendedReg = (Reg >= 8);

    xgen__Emit8 (Out, xgen__REX(ExtendedReg, 0, 0, 1));
    xgen__Emit8 (Out, 0xb8 + (Reg & 0x7));
    xgen__Emit64(Out, Imm64);
}

/* MOV(reg, reg) instructions */

xgen_proc void xgen_MovReg8Reg8(xgen_out* Out, xgen_reg8 Dest, xgen_reg8 Source)
{
    xgen_Assert(Dest   < xgen_RegCount8, "Invalid 8-bit register");
    xgen_Assert(Source < xgen_RegCount8, "Invalid 8-bit register");

    if ((Dest >= 16) && ((Source >= 4) && (Source <= 7)))
        xgen_Assert(xgen_FALSE, "Invalid combination of operands");

    if ((Source >= 16) && ((Dest >= 4) && (Dest <= 7)))
        xgen_Assert(xgen_FALSE, "Invalid combination of operands");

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
    xgen_Assert(Dest   < xgen_RegCount16, "Invalid 16-bit register");
    xgen_Assert(Source < xgen_RegCount16, "Invalid 16-bit register");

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
    xgen_Assert(Dest   < xgen_RegCount32, "Invalid 32-bit register");
    xgen_Assert(Source < xgen_RegCount32, "Invalid 32-bit register");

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
    xgen_Assert(Dest   < xgen_RegCount64, "Invalid 64-bit register");
    xgen_Assert(Source < xgen_RegCount64, "Invalid 64-bit register");

    xgen_bool32 ExtendedDest   = (Dest   >= 8);
    xgen_bool32 ExtendedSource = (Source >= 8);

    xgen__Emit8(Out, xgen__REX(ExtendedSource, 0, ExtendedDest, 1));
    xgen__Emit8(Out, 0x8b);
    xgen__Emit8(Out, xgen__ModRM(Source & 0x7, Dest & 0x7, 0x3));
}

/* MOV(reg, mem) instructions */

xgen_proc void xgen_MovReg8Mem(xgen_out* Out, xgen_reg8  Dest, xgen_mem* Source)
{
    xgen_Assert(Dest < xgen_RegCount8, "Invalid 8-bit register");

    xgen__emit_info EmitInfo = {0};
    xgen__GetEmitInfoReg8Mem(&EmitInfo, Dest, Source);
    xgen__EmitOpCode8WithInfo(Out, 0x8a, &EmitInfo);
}

xgen_proc void xgen_MovReg16Mem(xgen_out* Out, xgen_reg16 Dest, xgen_mem* Source)
{
    xgen_Assert(Dest < xgen_RegCount16, "Invalid 16-bit register");

    xgen__emit_info EmitInfo = {0};
    xgen__GetEmitInfoRegMem(&EmitInfo, Dest, Source);
    xgen__Emit8(Out, 0x66);
    xgen__EmitOpCode8WithInfo(Out, 0x8b, &EmitInfo);
}

xgen_proc void xgen_MovReg32Mem(xgen_out* Out, xgen_reg32 Dest, xgen_mem* Source)
{
    xgen_Assert(Dest < xgen_RegCount32, "Invalid 32-bit register");

    xgen__emit_info EmitInfo = {0};
    xgen__GetEmitInfoRegMem(&EmitInfo, Dest, Source);
    xgen__EmitOpCode8WithInfo(Out, 0x8b, &EmitInfo);
}

xgen_proc void xgen_MovReg64Mem(xgen_out* Out, xgen_reg64 Dest, xgen_mem* Source)
{
    xgen_Assert(Dest < xgen_RegCount64, "Invalid 64-bit register");

    xgen__emit_info EmitInfo = {0};
    xgen__GetEmitInfoRegMem(&EmitInfo, Dest, Source);

    EmitInfo.EmitFlags  |= xgen__EMIT_FLAG_REX;
    EmitInfo.REX        |= xgen__REX(0, 0, 0, 1);

    xgen__EmitOpCode8WithInfo(Out, 0x8b, &EmitInfo);
}

/* RET instructions */

xgen_proc void xgen_Ret(xgen_out* Out)
{
    xgen__Emit8(Out, 0xc3);
}

#endif /* XGEN_IMPLEMENTATION */
#endif /* __XGEN_H__ */

