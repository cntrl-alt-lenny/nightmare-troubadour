typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Script Script;

typedef struct {
    Script *script;
    int state;
    int timer;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
} ScriptHolder;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

#define REG_DB_BG3OFS (*(volatile u32 *)0x0400101c)

extern int data_ov007_021b8868[];
extern Unk02094c60 data_02094c60;
extern int Script_GetSharedValue(int index);
extern int func_ov007_021b6768(ScriptHolder *holder, int row, int line);
extern int func_020202fc(int index, int value);
extern u32 func_02006590(void);

int func_ov007_021b6994(ScriptHolder *holder) {
    int flags = Script_GetSharedValue(0);

    holder->unk28++;
    if (flags & 1) {
        holder->unk2C++;
    }
    if (holder->unk28 >= 0x69 && holder->unk2C < 0xe0) {
        if (++holder->unk20 >= 2) {
            holder->unk20 = 0;
            if (--holder->unk1C < 0) {
                holder->unk1C = 0xff;
            }
            if (++holder->unk24 >= 0x10) {
                holder->unk24 = 0;
                if (holder->unk14 < holder->unk10) {
                    func_ov007_021b6768(holder, holder->unk18, holder->unk14);
                } else {
                    func_ov007_021b6768(holder, holder->unk18, -1);
                    flags |= 1;
                }
                if (++holder->unk18 >= 0x10) {
                    holder->unk18 = 0;
                }
                holder->unk14++;
            }
        }
    }
    REG_DB_BG3OFS = ((-holder->unk1C << 16) & 0x1ff0000) | 0x1f8;

    if (holder->unk28 >= 0x186) {
        int time = holder->unk28 - 0x186;
        int picture = time / 540;
        int pictureTime = time % 540;

        flags &= ~6;
        if (picture >= 0 && picture < 10) {
            if (pictureTime == 0) {
                func_020202fc(2, data_ov007_021b8868[picture]);
                flags |= 2;
            } else if (pictureTime == 0x1c2) {
                flags |= 4;
            }
        }
    }
    {
        u16 pressed = data_02094c60.unk44;

        if (holder->unk2C >= 0x2df) {
            if ((pressed & 9) || func_02006590()) {
                flags |= 8;
            }
        }
    }
    func_020202fc(0, flags);
    return 1;
}
