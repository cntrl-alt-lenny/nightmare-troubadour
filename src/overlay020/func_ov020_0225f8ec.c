#include "game/ov020_rewards.h"
#include "game/ov020_banner.h"
#include "game/scene2d.h"
#include "game/main_shared.h"
#include "game/ov020_shared.h"
#include "game/save.h"
#include "game/shared_scene.h"

extern Main_020974a8 data_020974a8;
extern int func_ov020_02265690(Ov020Banner *banner);
extern unsigned int func_02012f0c(int level);
extern void func_ov020_022641dc(Ov020Banner *banner, int mode, int index);
extern unsigned int Touch_IsPressed(void);
extern int func_ov020_02260038(Ov020Rewards *rewards, int kind);
extern int func_ov020_0225fcd0(Ov020Rewards *rewards, int line, int kind);

void func_ov020_0225f8ec(Ov020Rewards *rewards) {
    if (rewards->unk3c <= 0x5c) {
        int busy = 0;

        if (rewards->unk24 + 0x68 < rewards->unk20 * 16) {
            rewards->unk24 += 2;
            busy = 1;
        }
        if (rewards->unk44 != 0) {
            rewards->unk44--;
            busy = 1;
        } else if (func_ov020_02265690(&data_ov020_02282eb4) != 0) {
            busy = 1;
        } else if (rewards->unk40 != 0 && rewards->unk3c == 1) {
            rewards->unk40--;
            gSave.experienceTowardsNextLevel++;
            if (rewards->unk40 % 8 == 0) {
                Sound_PlayEffect(0x40, -1, 0, 1);
            }
            if (func_02012f0c(data_020974a8.unkf4) <= gSave.experienceTowardsNextLevel && data_020974a8.unkf4 < 99) {
                data_020974a8.unkf4++;
                gSave.experienceTowardsNextLevel = 0;
                rewards->unk8++;
                func_ov020_022641dc(&data_ov020_02282eb4, 5, 0);
            }
            busy = 1;
        } else if (rewards->unk40 != 0 && rewards->unk3c == 0x5c) {
            if (Touch_IsPressed() || (data_02094c60.unk44 & 1)) {
                gSave.points += rewards->unk40;
                rewards->unk40 = 0;
            } else {
                rewards->unk40--;
                gSave.points++;
            }
            if (rewards->unk40 % 8 == 0) {
                Sound_PlayEffect(0x40, -1, 0, 1);
            }
            busy = 1;
        }
        if (busy == 0) {
            if (rewards->unk3c == 0x5c) {
                rewards->unk3c++;
            } else if (gSharedState.frame % 31 == 0) {
                while (rewards->unk3c < 0x5c) {
                    int amount = func_ov020_02260038(rewards, rewards->unk3c + 1);

                    if (rewards->unk3c < 2 || rewards->unk3c + 1 == 0x5c || amount != 0) {
                        int lines = func_ov020_0225fcd0(rewards, rewards->unk20, rewards->unk3c + 1);

                        if (rewards->unk3c == 0) {
                            rewards->unk40 = amount;
                            rewards->unk44 = 60;
                        } else if (rewards->unk3c + 1 == 0x5c) {
                            rewards->unk40 = amount;
                            rewards->unk44 = 30;
                        } else {
                            rewards->unk48 += amount;
                        }
                        rewards->unk84[rewards->unk20++] = rewards->unk3c + 1;
                        if (lines > 1) {
                            rewards->unk84[rewards->unk20++] = (rewards->unk3c + 1) | 0x8000;
                        }
                        rewards->unk3c++;
                        Sound_PlayEffect(0x4a, -1, 0, 1);
                        break;
                    }
                    rewards->unk3c++;
                }
            }
        }
        data_ov020_02282ac8.unkAC = data_ov020_02282ac8.unkAC < 2 ? 2 : data_ov020_02282ac8.unkAC;
        rewards->unk1c = 2;
    } else {
        if (rewards->unk24 > 0 && rewards->unk1c == 1) {
            rewards->unk24 -= 2;
            func_ov020_0225fcd0(rewards, rewards->unk24 / 16, rewards->unk84[rewards->unk24 / 16]);
        }
        if (rewards->unk24 + 0x68 < rewards->unk20 * 16 && rewards->unk1c == 2) {
            rewards->unk24 += 2;
            func_ov020_0225fcd0(rewards, (rewards->unk24 + 0x67) / 16, rewards->unk84[(rewards->unk24 + 0x67) / 16]);
        }
    }
}
