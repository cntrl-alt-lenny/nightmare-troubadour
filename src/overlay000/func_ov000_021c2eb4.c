#include "game/ov000_shared.h"

/* an argument is either the address or the number of a text */
typedef union {
    int number;
    char *text;
} ScriptArg;

typedef struct {
    int unk0;
    ScriptArg unk4;
    int unk8;
} ScriptCommand;

extern Ov000State data_ov000_0225d1d4;
extern char data_02097575[];
extern void func_ov000_021c0da0(char *);

int func_ov000_021c2eb4(ScriptCommand *command) {
    Ov000State *state = &data_ov000_0225d1d4;

    if (command->unk4.number & 0xff000000) {
        func_ov000_021c0da0(command->unk4.text);
    } else {
        func_ov000_021c0da0(command->unk4.number == 0 ? data_02097575 : GameText_Get(command->unk4.number + 0x259));
    }
    state->unk18_9 = command->unk8;
    return 1;
}
