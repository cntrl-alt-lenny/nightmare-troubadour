#include "game/memory_clear.h"

typedef unsigned int u32;
typedef struct {
    char pad0[0x34];
    void (*unk34)(int arg0);
    int (*unk38)(void);
    char pad3c[0xe8];
    int unk124;
    int unk128;
    u32 unk12c;
    u32 unk130;
} Story;

extern Story data_ov000_0225cf5c;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

typedef struct UnkStruct_02019a88 UnkStruct_02019a88;
typedef UnkStruct_02019a88 CardData;

extern Struct_02096fa8 data_02096fa8;
extern UnkStruct_02019a88 *func_02019aec(void);
extern void func_02027eb8(CardData *files);
extern void func_02026fd4(int unusedLanguage);
extern void func_ov000_021c0fd0(int size);
extern int func_ov000_021c11a8(void);

void func_ov000_021c1580(void) {
    MI_CpuClear32(&data_ov000_0225cf5c, sizeof(data_ov000_0225cf5c));
    func_02027eb8(func_02019aec());
    func_02026fd4(data_02096fa8.unk4_0);
    data_ov000_0225cf5c.unk34 = func_ov000_021c0fd0;
    data_ov000_0225cf5c.unk38 = func_ov000_021c11a8;
}
