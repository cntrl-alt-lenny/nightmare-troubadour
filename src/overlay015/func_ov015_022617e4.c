typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x1c];
    u32 unk1C_0 : 8;
    u32 unk1C_8 : 4;
    u32 unk1C_12 : 9;
    u32 unk1C_21 : 1;
    u32 unk1C_22 : 1;
    u8 unk20;
    u8 unk21;
    u8 pad22[2];
} Ov015Entry;

typedef struct {
    u8 pad0[0x4d5];
    u8 unk4D5;
} Ov015State;

extern Ov015State data_ov015_0226b4a8;
extern Ov015Entry data_ov015_0226b424[];
extern int func_ov015_02264838(Ov015Entry *entry);
extern void func_ov015_0226481c(Ov015Entry *self, u32 value);
extern void func_020189c8(int id);

void func_ov015_022617e4(void) {
    Ov015Entry *entry = &data_ov015_0226b424[data_ov015_0226b4a8.unk4D5];
    int value;

    if (entry == 0) {
        return;
    }
    value = func_ov015_02264838(entry);
    func_ov015_0226481c(entry, 1);
    switch (entry->unk21) {
    case 3:
        func_020189c8(0x34);
        return;
    case 2:
        func_020189c8(0x33);
        return;
    case 1:
        func_020189c8(0x32);
        return;
    case 6:
        func_020189c8(0x35);
        return;
    case 7:
        func_020189c8(0x36);
        return;
    case 8:
        func_020189c8(0x37);
        return;
    case 9:
        func_020189c8(0x38);
        return;
    case 10:
        func_020189c8(0x39);
        return;
    case 11:
        func_020189c8(0x3a);
        return;
    case 5:
        func_020189c8(0x31);
        return;
    }
    if (value == 0) {
        func_020189c8(0x3b);
        return;
    }
    func_020189c8(value);
}
