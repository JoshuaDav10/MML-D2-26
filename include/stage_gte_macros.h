#ifndef STAGE_GTE_MACROS_H
#define STAGE_GTE_MACROS_H

#include "types.h"

/* The PS1 geometry unit, written as the SDK's inline macros do. */
#define gte_SetRotMatrix(m)                                                    \
    __asm__ volatile("lw $12, 0(%0)\n"                                          \
                     "lw $13, 4(%0)\n"                                          \
                     "ctc2 $12, $0\n"                                           \
                     "ctc2 $13, $1\n"                                           \
                     "lw $12, 8(%0)\n"                                          \
                     "lw $13, 12(%0)\n"                                         \
                     "lw $14, 16(%0)\n"                                         \
                     "ctc2 $12, $2\n"                                           \
                     "ctc2 $13, $3\n"                                           \
                     "ctc2 $14, $4"                                            \
                     : : "r"(m) : "$12", "$13", "$14")
#define gte_SetTransMatrix(m)                                                  \
    __asm__ volatile("lw $12, 20(%0)\n"                                         \
                     "lw $13, 24(%0)\n"                                         \
                     "ctc2 $12, $5\n"                                           \
                     "lw $14, 28(%0)\n"                                         \
                     "ctc2 $13, $6\n"                                           \
                     "ctc2 $14, $7"                                            \
                     : : "r"(m) : "$12", "$13", "$14")
#define gte_ldv0(v) __asm__ volatile("lwc2 $0, 0(%0)\nlwc2 $1, 4(%0)" : : "r"(v))
#define gte_rt() __asm__ volatile("nop\nnop\n.word 0x4A480012")
#define gte_rtps() __asm__ volatile("nop\nnop\n.word 0x4A180001")
#define gte_stlvnl(v)                                                          \
    __asm__ volatile("swc2 $25, 0(%0)\nswc2 $26, 4(%0)\nswc2 $27, 8(%0)"       \
                     : : "r"(v) : "memory")
#define gte_stsxy(v) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(v) : "memory")

#endif
