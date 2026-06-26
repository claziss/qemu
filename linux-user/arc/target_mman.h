#ifndef ARC_TARGET_MMAN_H
#define ARC_TARGET_MMAN_H

/* ARC uses Linux generic mmap flags layout */
#include "../generic/target_mman.h"

/* ARC-specific MAP flags */
#define TASK_UNMAPPED_BASE      0x40000000ul
#define ELF_ET_DYN_BASE         (TASK_UNMAPPED_BASE + 0x1000000)

#endif
