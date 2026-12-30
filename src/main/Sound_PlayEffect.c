typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SoundEntry SoundEntry;

extern u16 data_021ab708;
extern unsigned int func_0202f68c(unsigned int id);
extern SoundEntry *func_0202d92c(u32 id, int slot, int value, int flags);

SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags) {
    if ((data_021ab708 & 0x4000) == 0) {
        return 0;
    }
    return func_0202d92c(func_0202f68c(id) | 0x1000000, slot, value, flags | 0x1000);
}
