typedef unsigned char u8;
typedef unsigned int u32;

#define REG_DB_BG1OFS (*(volatile u32 *)0x04001014)
#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)

typedef struct {
    u8 pad0[0x68];
    u32 unk68_0 : 11;
    u32 unk68_11 : 8;
    u32 unk68_19 : 8;
    u32 unk68_27 : 5;
} UnkStruct;

extern UnkStruct data_ov015_0226b9c4;
extern void Ov000_HidePlanes(int screen, int planes);
extern void Ov000_UpdateScreens(void);
extern void func_ov015_02265d2c(void);

void func_ov015_02265858(void) {
    data_ov015_0226b9c4.unk68_11 = 1;
    data_ov015_0226b9c4.unk68_19 = 0x40;
    Ov000_HidePlanes(1, 0xe);
    Ov000_UpdateScreens();
    func_ov015_02265d2c();
    REG_DB_BG1OFS = 0;
    REG_DB_BG2OFS = 0;
}
