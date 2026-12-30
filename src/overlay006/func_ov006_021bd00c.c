#include "game/save.h"
#include "game/ov006_shared.h"
#include "game/main_shared.h"

typedef signed short s16;

extern int data_ov006_021bf170[3];
extern Ov006_021bf234 data_ov006_021bf1d4[3];
extern Ov006_021bf234 data_ov006_021bf204[3];
extern Ov006_021bf234 data_ov006_021bf284[36];
extern Ov006_021bf234 data_ov006_021bf4c4[3][12];
extern Ov006_021bf234 data_ov006_021bf704[192];
extern Main_020974a8 data_020974a8;

extern int func_02018ce0(void);
extern int func_020274c8(int cardId);

int func_ov006_021bd00c(Ov006_021bb7dc *self) {
    Ov006_021bd748 *added;
    Ov006_021bd748 *node;
    int ok;
    Ov006_021bf234 *item;
    int i;
    int j;

    if (self->unk50 == 0) {
        self->unk54 = func_ov006_021bcfac(self);
        self->unk54->id = -1;
        self->unk54->unk10 = 0;
        self->unk54->unk16_0 = 1;
        for (i = 0; i < 3; i++) {
            node = func_ov006_021bcfac(self);
            node->id = -1;
            node->unk10 = &data_ov006_021bf204[i];
            func_ov006_021bcf20(self, self->unk54, node, 0);
            for (j = 0; j < data_ov006_021bf170[i]; j++) {
                added = func_ov006_021bcfac(self);
                added->id = -1;
                added->unk10 = &data_ov006_021bf4c4[i][j];
                func_ov006_021bcf20(self, node, added, 0);
            }
        }
        self->unk5C = 0;
        for (i = 0; i < sizeof(data_ov006_021bf704) / sizeof(data_ov006_021bf704[0]); i++) {
            item = &data_ov006_021bf704[i];
            ok = 1;
            switch (item->unk4) {
            case 0:
                break;
            case 1:
                ok = func_02018ce0() > 2 ? ok : 0;
                break;
            case 2:
                ok = func_02018ce0() > 7 ? ok : 0;
                break;
            case 3:
                ok = func_02018ce0() == 10 ? ok : 0;
                break;
            case 4: {
                s16 index = item->unk6 - 0x1386;
                if ((u16)index <= 2) {
                    ok = func_020274c8(0x1386) || func_020274c8(0x1387) || func_020274c8(0x1388);
                } else {
                    ok = func_020274c8(item->unk6);
                }
                break;
            }
            }
            if (ok) {
                added = func_ov006_021bcfac(self);
                added->id = i;
                added->unk10 = item;
                node = self->unk54->child;
                for (j = 0; j < item->unk0; j++) {
                    node = node->next;
                }
                node = node->child;
                for (j = 0; j < item->unk2; j++) {
                    node = node->next;
                }
                func_ov006_021bcf20(self, node, added, 0);
                if (((1u << (i % 32)) & gSave.unkc64[i / 32]) == 0) {
                    self->unk5C = 1;
                }
            }
        }
    } else {
        self->unk58 = func_ov006_021bcfac(self);
        self->unk58->id = -1;
        self->unk58->unk10 = 0;
        self->unk58->unk16_0 = 1;
        for (i = 0; i < 3; i++) {
            added = func_ov006_021bcfac(self);
            added->id = -1;
            added->unk10 = &data_ov006_021bf1d4[i];
            func_ov006_021bcf20(self, self->unk58, added, 0);
        }
        self->unk60 = 0;
        for (i = 0; i < sizeof(data_ov006_021bf284) / sizeof(data_ov006_021bf284[0]); i++) {
            item = &data_ov006_021bf284[i];
            ok = 1;
            if (item->unk4 == 5) {
                if (data_020974a8.unkf4 < item->unk6) {
                    ok = 0;
                }
            }
            if (ok) {
                added = func_ov006_021bcfac(self);
                added->id = i;
                added->unk10 = item;
                node = self->unk58->child;
                for (j = 0; j < item->unk0; j++) {
                    node = node->next;
                }
                func_ov006_021bcf20(self, node, added, 0);
                if (((1u << (i % 32)) & gSave.unkc84[i / 32]) == 0) {
                    self->unk60 = 1;
                }
            }
        }
    }
    return 1;
}
