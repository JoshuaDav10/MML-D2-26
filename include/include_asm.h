#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

#define STRINGIFY_(x) #x
#define STRINGIFY(x) STRINGIFY_(x)

#ifndef PERMUTER

#ifndef INCLUDE_ASM

#define INCLUDE_ASM(FOLDER, NAME)                                              \
    __asm__(".section .text\n"                                                 \
            "\t.align\t2\n"                                                    \
            "\t.globl\t" #NAME "\n"                                            \
            "\t.ent\t" #NAME "\n" #NAME ":\n"                                  \
            ".include \"" FOLDER "/" #NAME ".s\"\n"                            \
            "\t.set reorder\n"                                                 \
            "\t.set at\n"                                                      \
            "\t.end\t" #NAME);
#endif

// omit .global
__asm__(".include \"macro.inc\"\n");

/* Read-only data layout of a stage file. See tools/verify/stage_rodata.py.
 *
 * The compiler aligns every jump table to 8 bytes from the start of its file's
 * read-only data. One of our files often covers several files of the original
 * program, each linked on a 4-byte boundary. RODATA_FILE(NN) marks such a
 * boundary: tables and constants below it go to a section of their own, which
 * the linker places like an original file. Number them upward in each file. */
#define RODATA_FILE(NN)                                                        \
    __asm__(".purgem rodata_here\n"                                            \
            ".macro rodata_here\n"                                             \
            "\t.section .rodata.f" #NN ",\"a\"\n"                              \
            ".endm\n")

/* Words the original has between two jump tables that no function listing
 * accounts for: constants of functions not written in C yet, or padding.
 * NAME is D_ and the address. Delete the line when C code emits the bytes. */
#define RODATA_WORDS(NAME, WORDS)                                              \
    __asm__("\t.pushsection .text\n"                                           \
            "\trodata_here\n"                                                  \
            "\t.align\t2\n"                                                    \
            "\t.globl\t" #NAME "\n" #NAME ":\n"                                \
            "\t.word\t" WORDS "\n"                                             \
            "\t.popsection\n")

#else
#define INCLUDE_ASM(FOLDER, NAME)
#define RODATA_FILE(NN) extern int rodata_file_mark_##NN
#define RODATA_WORDS(NAME, WORDS) extern int rodata_words_##NAME
#endif

#endif
