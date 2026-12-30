typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0xa4];
    u16 unkA4;
} Ov015Scroll;

typedef struct {
    u8 pad0[0x4a8];
    int unk4A8;
} Ov015State;

extern Ov015Scroll data_ov015_0226b8a8;
extern Ov015State data_ov015_0226b4a8;
extern int func_02018ba4(void);
extern int func_02018bf4(void);

void func_ov015_02260488(void) {
    data_ov015_0226b8a8.unkA4 = func_02018ba4() << 8;
    data_ov015_0226b4a8.unk4A8 = func_02018bf4();
}
