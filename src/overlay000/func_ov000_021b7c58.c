typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 17;
    u32 firstWeight : 5;
    u32 secondWeight : 5;
    u32 unk0_27 : 5;
    u8 pad4[0x28];
} Ov000Screen;

extern Ov000Screen gOv000_Screens[];

void func_ov000_021b7c58(int screen, int first, int second) {
    gOv000_Screens[screen].firstWeight = (u8)first;
    gOv000_Screens[screen].secondWeight = (u8)second;
}
