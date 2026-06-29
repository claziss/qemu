/*
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation, or (at your option) any
 * later version. See the COPYING file in the top-level directory.
 */

#ifndef ARC_TARGET_ELF_H
#define ARC_TARGET_ELF_H

#ifdef TARGET_ARC64
#define ELF_MACHINE  EM_ARC_COMPACT3_64
#define ELF_CLASS    ELFCLASS64
#define ELF_DATA     ELFDATA2LSB

#define elf_check_machine(x) ((x) == EM_ARC_COMPACT3_64)
#else
#define ELF_MACHINE  EM_ARC_COMPACT2
#define ELF_CLASS    ELFCLASS32
#define ELF_DATA     ELFDATA2LSB

/*
 * qemu-arc covers all 32-bit ARC families:
 *   EM_ARC_COMPACT     (93)  : ARC classic v1 (arc600/arc700)
 *   EM_ARC_COMPACT2    (195) : ARC classic v2 (arcem/archs)
 *   EM_ARC_COMPACT3_32 (255) : ARCv3 32-bit (hs5x)
 */
#define elf_check_machine(x) \
    ((x) == EM_ARC_COMPACT || \
     (x) == EM_ARC_COMPACT2 || \
     (x) == EM_ARC_COMPACT3_32)
#endif

#define ELF_PLATFORM "arc"

#define USE_ELF_CORE_DUMP

static inline const char *cpu_get_model(uint32_t eflags)
{
    /* TYPE_ARC_CPU_ANY */
    return "any";
}

/* gregset layout mirrors struct user_pt_regs from linux/arch/arc/include/uapi/asm/ptrace.h */
typedef struct target_elf_gregset_t {
    struct {
        abi_ulong scratch[9];   /* r0-r12 */
        abi_ulong callee[14];   /* r13-r26 */
        abi_ulong blink;
        abi_ulong lp_end;
        abi_ulong lp_start;
        abi_ulong lp_count;
        abi_ulong status32;
        abi_ulong ret;          /* pc */
        abi_ulong ecr;
        abi_ulong efa;
        abi_ulong sp;
        abi_ulong r26;
    } scratch;
} target_elf_gregset_t;

#endif
