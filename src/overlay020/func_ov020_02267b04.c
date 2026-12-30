typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef struct {
    char pad0[0x5a8];
    Ov020BoardLocation links[16];
    int linkCount;
    int unk5cc;
} Ov020BoardMarkers;

typedef struct {
    void *file;
    char pad4[4];
    int map;
    int tileOffset;
    short paletteOffset;
    char pad12[2];
    u16 layer : 4;
    u16 useExtendedPalette : 1;
    u16 unk14_5 : 11;
    char pad16[2];
    u32 x : 7;
    u32 y : 7;
    u32 extendedSlot : 3;
    u32 unk18_17 : 15;
    char pad1c[8];
} GraphicsLoadRequest;

typedef struct SoundEntry SoundEntry;

extern const char data_ov020_0227ef0c[];

extern int func_0201bafc(void *dest);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov020_02267b04(Ov020BoardMarkers *self, int player, int area, int linkNumber) {
    GraphicsLoadRequest load;
    Ov020BoardLocation location;
    void *file;
    int linkCount = self->linkCount;

    if (linkNumber - 1 != linkCount) {
        return;
    }
    location.player = player;
    location.area = area;
    location.index = 0;
    location.faceUp = 0;
    location.battlePosition = 0;
    self->links[self->linkCount++] = location;
    self->unk5cc = 16;
    file = func_02006d98(data_ov020_0227ef0c, 4);
    func_0201bafc(&load);
    load.file = file;
    load.layer = 9;
    load.tileOffset = 0x8f00;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
    Sound_PlayEffect(0x36, -1, 0, 1);
}
