/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * ARC ELF core helper for linux-user emulation.
 */

#include "qemu/osdep.h"
#include "qemu.h"
#include "loader.h"
#include "target_elf.h"


const char *get_elf_cpu_model(uint32_t eflags)
{
    return "any";
}

void elf_core_copy_regs(target_elf_gregset_t *r, const CPUARCState *env)
{
    int i;

    /* scratch regs r0-r12 */
    for (i = 0; i < 9; i++) {
        r->scratch.scratch[i] = tswapal(env->r[i]);
    }
    /* callee regs r13-r26 */
    for (i = 0; i < 14; i++) {
        r->scratch.callee[i] = tswapal(env->r[13 + i]);
    }
    r->scratch.blink  = tswapal(CPU_BLINK(env));
    r->scratch.sp     = tswapal(CPU_SP(env));
    r->scratch.ret    = tswapal(env->pc);
}
