
/* We're basically dumping every single instruction form we can, 
 * so we're turning off validations for now...
 */
#define xgen_Assert(Expression, ErrorString) if (!(Expression)) __builtin_trap()

#define XGEN_IMPLEMENTATION
#include "../xgen.h"

static void* MapExecutable(xgen_usize Size);
static void Exit(xgen_u8 Code);

typedef xgen_ssize program_entry(void);

__attribute__((force_align_arg_pointer))
void EntryPoint(void)
{
    #define Place_A_Debug_Break_And_Go_To_Disassembly_Here (void)0

    char CodeBuffer[65536] = {0};

    xgen_out Out = {0};

    xgen_label Label = xgen_LabelToBeSpecified();
    xgen_rel32 Rel32 = xgen_Rel32To(&Label);

    {
        xgen_BeginGenerating(&Out, &(xgen_begin_info){
            .BufferBase = CodeBuffer,
            .BufferSize = sizeof(CodeBuffer),
        });

        xgen_MovReg64Mem    (&Out, xgen_RAX, xgen_MemRipRel32(&Rel32));
        xgen_Ret            (&Out);

        xgen_EndGenerating(&Out);
    }

    xgen_usize CodeSize = xgen_GetGeneratedSize(&Out);

    if (xgen_GetTotalSize(&Out) != CodeSize) /* Not enough space in buffer... */
        Exit(1);

    program_entry* Program = (program_entry*)MapExecutable(CodeSize);

    // WARN(vak): This assumes that the operating system gives us an executable
    // mapping that contains the stack within a 2GB radius around the instruction
    // pointer. This is the case when I was testing this, but it might not work
    // for you if you're unlucky! :]

    xgen_u64 MyValue = 1337;

    xgen_SpecifyLabelAddr   (&Label, &MyValue);
    xgen_SetCodeBase        (&Out, (void*)Program);
    xgen_ResolveRel32       (&Out, &Rel32);
    xgen_CopyCodeTo         (&Out, (void*)Program);

    Place_A_Debug_Break_And_Go_To_Disassembly_Here;
    xgen_ssize ProgramResult = Program(); // NOTE(vak): Should get 1337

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

static void* MapExecutable(xgen_usize Size)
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
        Result = (void*)MapResult;

    return (Result);
}

static void Exit(xgen_u8 Code)
{
    LinuxSyscall(__NR_exit, Code, 0, 0, 0, 0, 0);
}

