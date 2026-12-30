#ifndef GAME_SOUND_LOAD_H_
#define GAME_SOUND_LOAD_H_

#include "game/sound_entry.h"

typedef struct SoundReadSlot {
    int unk0;
    SoundBlock *unk4;
    void *unk8;
    int unkc;
    unsigned int unk10;
    int unk14;
    int unk18;
    unsigned short unk1c;
    short unk1e;
    unsigned short unk20;
    unsigned short unk22;
} SoundReadSlot; /* 0x24 */

/* The archive data immediately follows its 0x20-byte list entry. */
struct SoundBlock {
    char pad0[8];
    SoundReadSlot *unk8;
    int unkc;
    unsigned int unk10;
    int unk14;
    unsigned char unk18;
    signed char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    char pad1c[4];
};

typedef struct {
    SoundBlock *unk0;
    int unk4;
    unsigned short unk8;
    unsigned short unka;
    unsigned short unkc;
    unsigned short unke;
    short unk10;
    short unk12;
    SoundBlock *unk14[];
} BankWork;

extern SoundBlock *func_0202fa88(unsigned int id);
extern SoundBlock *func_020311e8(SoundLoadRequest *owner, unsigned int id, int flags);
extern SoundLoadRequest *func_0202fe60(unsigned int soundId, int flags, int player);
extern SoundLoadRequest *func_0202fe44(unsigned int soundId, int flags, int player);
extern SoundLoadRequest *func_0202fe50(unsigned int soundId, int flags);

/* Set up the block list, read slots and load requests. */
extern int Sound_LoadGroup(SoundLoadRequest *request, int groupNo, int flags);

#endif /* GAME_SOUND_LOAD_H_ */
