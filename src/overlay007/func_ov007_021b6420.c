typedef unsigned int u32;

#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    char padc[0x24];
} Struct_ov007_021b8e90;

typedef struct {
    char pad0[0x18];
    int unk18;
} Struct_ov007_021b8ecc;

extern Struct_ov007_021b8e90 data_ov007_021b8e90;
extern Struct_ov007_021b8ecc data_ov007_021b8ecc;
extern u32 data_02067c84;
extern u32 data_02093e54;

extern int func_ov007_021b6c58(Struct_ov007_021b8e90 *arg0);
extern int func_ov007_021b7b78(Struct_ov007_021b8ecc *arg0);
extern int ScriptPlayer_Update(void);
extern void func_0200b2dc(void);
extern int func_ov007_021b6c50(Struct_ov007_021b8e90 *arg0);
extern int func_ov007_021b7b70(Struct_ov007_021b8ecc *arg0);
extern int ScriptPlayer_Draw(void);
extern void func_0200aec4(void);

int func_ov007_021b6420(void) {
    int running = 1;

    if (func_ov007_021b6c58(&data_ov007_021b8e90) == 0) {
        running = 0;
    }
    func_ov007_021b7b78(&data_ov007_021b8ecc);
    ScriptPlayer_Update();
    func_0200b2dc();
    func_ov007_021b6c50(&data_ov007_021b8e90);
    func_ov007_021b7b70(&data_ov007_021b8ecc);
    ScriptPlayer_Draw();
    func_0200aec4();
    REG_SWAP_BUFFERS = (data_02067c84 << 1) | data_02093e54;
    return running == 0;
}
