
/* We're basically dumping every single instruction form we can, 
 * so we're turning off validations for now...
 */
#define xgen_Assert(Expression, ErrorString) (void)0

#define XGEN_IMPLEMENTATION
#include "../xgen.h"

static void* MapExecutable(void* Code, xgen_usize Size);
static void Exit(xgen_u8 Code);

typedef xgen_ssize program_entry(void);

__attribute__((force_align_arg_pointer))
void EntryPoint(void)
{
    #define Place_A_Debug_Break_And_Go_To_Disassembly_Here (void)0

    char CodeBuffer[65536] = {0};

    xgen_out Out = {0};

    xgen_BeginGenerating(&Out, &(xgen_begin_info){
        .BufferBase = CodeBuffer,
        .BufferSize = sizeof(CodeBuffer),
    });

    /* MOV(reg, imm) dump */

    for (xgen_reg8 Reg = 0; Reg < xgen_RegCount8; Reg++)
        xgen_MovReg8Imm8(&Out, Reg, 0xde);

    for (xgen_reg16 Reg = 0; Reg < xgen_RegCount16; Reg++)
        xgen_MovReg16Imm16(&Out, Reg, 0xdead);

    for (xgen_reg32 Reg = 0; Reg < xgen_RegCount32; Reg++)
        xgen_MovReg32Imm32(&Out, Reg, 0xdeadbeef);

    for (xgen_reg64 Reg = 0; Reg < xgen_RegCount64; Reg++)
        xgen_MovReg64Imm64(&Out, Reg, 0xdeadbeefdeadbeef);

    /* MOV(reg, reg) dump */

    for (xgen_reg8 Dest = 0; Dest < xgen_RegCount8; Dest++)
        for (xgen_reg8 Source = 0; Source < xgen_RegCount8; Source++)
            xgen_MovReg8Reg8(&Out, Dest, Source);

    for (xgen_reg16 Dest = 0; Dest < xgen_RegCount16; Dest++)
        for (xgen_reg16 Source = 0; Source < xgen_RegCount16; Source++)
            xgen_MovReg16Reg16(&Out, Dest, Source);

    for (xgen_reg32 Dest = 0; Dest < xgen_RegCount32; Dest++)
        for (xgen_reg32 Source = 0; Source < xgen_RegCount32; Source++)
            xgen_MovReg32Reg32(&Out, Dest, Source);

    for (xgen_reg64 Dest = 0; Dest < xgen_RegCount64; Dest++)
        for (xgen_reg64 Source = 0; Source < xgen_RegCount64; Source++)
            xgen_MovReg64Reg64(&Out, Dest, Source);

    /* MOV(reg, mem_reg) dump */

    for (xgen_reg8 Dest = 0; Dest < xgen_RegCount8; Dest++)
        for (xgen_reg64 Source = 0; Source < xgen_RegCount64; Source++)
            xgen_MovReg8Mem(&Out, Dest, xgen_MemReg(Source));

    for (xgen_reg16 Dest = 0; Dest < xgen_RegCount16; Dest++)
        for (xgen_reg64 Source = 0; Source < xgen_RegCount64; Source++)
            xgen_MovReg16Mem(&Out, Dest, xgen_MemReg(Source));

    for (xgen_reg32 Dest = 0; Dest < xgen_RegCount32; Dest++)
        for (xgen_reg64 Source = 0; Source < xgen_RegCount64; Source++)
            xgen_MovReg32Mem(&Out, Dest, xgen_MemReg(Source));

    for (xgen_reg64 Dest = 0; Dest < xgen_RegCount64; Dest++)
        for (xgen_reg64 Source = 0; Source < xgen_RegCount64; Source++)
            xgen_MovReg64Mem(&Out, Dest, xgen_MemReg(Source));

    /* MOV(reg, mem_reg_disp8) dump */

    for (xgen_reg8 Dest = 0; Dest < xgen_RegCount8; Dest++)
        for (xgen_reg64 Source = 0; Source < xgen_RegCount64; Source++)
            xgen_MovReg8Mem(&Out, Dest, xgen_MemRegDisp8(Source, 127));

    for (xgen_reg16 Dest = 0; Dest < xgen_RegCount16; Dest++)
        for (xgen_reg64 Source = 0; Source < xgen_RegCount64; Source++)
            xgen_MovReg16Mem(&Out, Dest, xgen_MemRegDisp8(Source, -1));

    for (xgen_reg32 Dest = 0; Dest < xgen_RegCount32; Dest++)
        for (xgen_reg64 Source = 0; Source < xgen_RegCount64; Source++)
            xgen_MovReg32Mem(&Out, Dest, xgen_MemRegDisp8(Source, -128));

    for (xgen_reg64 Dest = 0; Dest < xgen_RegCount64; Dest++)
        for (xgen_reg64 Source = 0; Source < xgen_RegCount64; Source++)
            xgen_MovReg64Mem(&Out, Dest, xgen_MemRegDisp8(Source, 16));

    /* MOV(reg, mem_reg_disp32) dump */

    for (xgen_reg8 Dest = 0; Dest < xgen_RegCount8; Dest++)
        for (xgen_reg64 Source = 0; Source < xgen_RegCount64; Source++)
            xgen_MovReg8Mem(&Out, Dest, xgen_MemRegDisp32(Source, 2147483647));

    for (xgen_reg16 Dest = 0; Dest < xgen_RegCount16; Dest++)
        for (xgen_reg64 Source = 0; Source < xgen_RegCount64; Source++)
            xgen_MovReg16Mem(&Out, Dest, xgen_MemRegDisp32(Source, -1));

    for (xgen_reg32 Dest = 0; Dest < xgen_RegCount32; Dest++)
        for (xgen_reg64 Source = 0; Source < xgen_RegCount64; Source++)
            xgen_MovReg32Mem(&Out, Dest, xgen_MemRegDisp32(Source, -2147483648));

    for (xgen_reg64 Dest = 0; Dest < xgen_RegCount64; Dest++)
        for (xgen_reg64 Source = 0; Source < xgen_RegCount64; Source++)
            xgen_MovReg64Mem(&Out, Dest, xgen_MemRegDisp32(Source, 16));

    /* RET dump */

    xgen_Ret(&Out);

    xgen_EndGenerating(&Out);

    xgen_usize CodeSize = xgen_GetGeneratedSize(&Out);
    program_entry* Program = (program_entry*)MapExecutable(CodeBuffer, CodeSize);

    Place_A_Debug_Break_And_Go_To_Disassembly_Here;
    xgen_ssize ProgramResult = Program();

    Exit(0);
}

static xgen_ssize LinuxSyscall(
    xgen_usize SyscallNumber,
    xgen_usize Arg0, xgen_usize Arg1, xgen_usize Arg2,
    xgen_usize Arg3, xgen_usize Arg4, xgen_usize Arg5
)
{
    xgen_ssize Result = 0;

    register xgen_usize R10 __asm__("r10") = Arg3;
    register xgen_usize R8  __asm__("r8")  = Arg4;
    register xgen_usize R9  __asm__("r9")  = Arg5;

    __asm__ volatile (
        "syscall" :
        "=a"(Result) :
        "a"(SyscallNumber),
        "D"(Arg0),
        "S"(Arg1),
        "d"(Arg2),
        "r"(R10),
        "r"(R8),
        "r"(R9) :
        "memory", "rcx", "r11");

    return (Result);
}

#define __NR_mmap   (9)
#define __NR_exit   (60)

#define PROT_READ  (0x01)
#define PROT_WRITE (0x02)
#define PROT_EXEC  (0x04)

#define MAP_PRIVATE     (0x02)
#define MAP_ANONYMOUS   (0x20)

void* memset(void* DestInit, xgen_s32 Byte, xgen_usize Size)
{
    xgen_u8* Dest = (xgen_u8*)DestInit;

    while (Size--)
        *Dest++ = Byte;

    return (DestInit);
}

void* memcpy(void* DestInit, void* SourceInit, xgen_usize Size)
{
    xgen_u8* Dest = (xgen_u8*)DestInit;
    xgen_u8* Source = (xgen_u8*)SourceInit;

    while (Size--)
        *Dest++ = *Source++;

    return (DestInit);
}

static void* MapExecutable(void* Code, xgen_usize Size)
{
    xgen_ssize MapResult = LinuxSyscall(
        __NR_mmap,
        0,
        Size,
        PROT_READ|PROT_WRITE|PROT_EXEC,
        MAP_PRIVATE|MAP_ANONYMOUS,
        -1,
        0);

    void* Result = 0;

    if (MapResult > 0)
    {
        Result = (void*)MapResult;
        memcpy(Result, Code, Size);
    }

    return (Result);
}

static void Exit(xgen_u8 Code)
{
    LinuxSyscall(__NR_exit, Code, 0, 0, 0, 0, 0);
}

