typedef unsigned int u32;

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

typedef struct {
    char pad0[0xc];
    char *unkC;
} Ov000State;

typedef struct {
    char pad0[0x2c];
    char *unk2C;
} Struct_02096f64;

extern Ov000State data_ov000_0225d1d4;
extern Struct_02096f64 data_02096f64;

extern void func_02007320(char *block);
extern void NNS_FndFreeToExpHeap(char *o, int p);
extern char *func_ov000_021c408c(int arg0);
extern char *func_ov000_021c2c00(char *text);
extern void func_ov000_021c0c8c(char *text, int arg1);

int func_ov000_021c2b84(ScriptCommand *command) {
    Ov000State *state = &data_ov000_0225d1d4;

    if (state->unkC) {
        char *text = state->unkC;

        func_02007320(text);
        NNS_FndFreeToExpHeap(data_02096f64.unk2C, (int)text);
    }
    if ((u32)command->unk4.text & 0xff000000) {
        state->unkC = func_ov000_021c2c00(command->unk4.text);
    } else {
        state->unkC = func_ov000_021c2c00(func_ov000_021c408c(command->unk4.number));
    }
    func_ov000_021c0c8c(state->unkC, command->unk8);
    return 1;
}
