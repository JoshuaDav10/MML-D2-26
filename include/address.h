#ifndef ADDRESS_H
#define ADDRESS_H

/* Puts the address of NAME in the variable VAR with a lui/ori pair.
 *
 * The compiler writes a plain number that way, and the original has a few addresses as plain
 * numbers. A name lets the linker fill them in, so that they stay right when something moves.
 * NAME needs a line `top NAME` in config/names.us.txt, because %hi would round the upper half. */
#define ADDRESS_LUI_ORI(VAR, NAME)                                             \
    __asm__("lui %0,%%lo(" #NAME ".top)\n\tori %0,%0,%%lo(" #NAME ")" : "=r"(VAR))

/* ((u8 *)NAME)[INDEX], with the address of NAME formed in the same way */
#define LOAD_U8_LUI_ORI(NAME, INDEX)                                           \
    ({                                                                         \
        u32 loaded_;                                                           \
        __asm__(".set noat\n"                                                  \
                "\tlui $1,%%lo(" #NAME ".top)\n"                               \
                "\tori $1,$1,%%lo(" #NAME ")\n"                                \
                "\taddu $1,$1,%1\n"                                           \
                "\tlbu %0,0($1)\n"                                            \
                "\tnop\n"                                                     \
                "\t.set at" : "=r"(loaded_) : "r"(INDEX));                     \
        loaded_;                                                               \
    })

#endif
