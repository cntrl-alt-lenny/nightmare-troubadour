typedef unsigned char u8;
typedef unsigned short u16;
typedef int BOOL;

typedef struct {
    char pad0[0x190];
    int unk190;
} UnkOv022_02268e44;

typedef struct {
    char pad0[0x40];
    int unk40;
    char pad44[4];
    int unk48;
    char pad4c[0x14];
    int unk60;
    char pad64[0xc];
    int unk70;
} UnkOv022_02267e44;

typedef struct {
    char pad0[0x5cc];
    u8 unk5cc_0 : 3;
} Struct_02096fa8;

typedef struct {
    char unk0[0x100];
} UnkRequest;

typedef struct {
    u16 unk0;
    u16 unk2;
    UnkRequest unk4;
} UnkPacket;

extern UnkOv022_02268e44 data_ov022_02268e44;
extern UnkOv022_02267e44 data_ov022_02267e44;
extern Struct_02096fa8 data_02096fa8;

extern BOOL Wireless_IsConnected(void);
extern BOOL Wireless_IsBusy(void);
extern int Wireless_GetState(void);
extern BOOL Wireless_Send(int channel, void *buffer, int size);
extern int func_ov022_02263d28(void);
extern void func_ov022_02263e9c(void);
extern void func_02012060(int arg0, UnkRequest *request);
extern void func_ov022_0226361c(void);
extern void func_ov022_0225effc(void);

int func_ov022_02263504(void) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    UnkPacket packet;

    data_ov022_02268e44.unk190 = -1;
    if (!Wireless_IsConnected()) {
        scene->unk40 = 0;
        scene->unk48 = 0;
        scene->unk70 = 0;
    } else if (!func_ov022_02263d28() && !Wireless_IsBusy()) {
        switch (scene->unk48) {
        case 9:
            switch (Wireless_GetState()) {
            case 3:
            case 4:
                func_ov022_02263e9c();
                break;
            }
            break;
        case 10:
            switch (Wireless_GetState()) {
            case 3:
                if (scene->unk60 != 0) {
                    packet.unk0 = 6;
                    packet.unk2 = data_02096fa8.unk5cc_0;
                    func_02012060(0, &packet.unk4);
                    Wireless_Send(3, &packet, sizeof(packet));
                    scene->unk48++;
                }
                break;
            case 4:
                break;
            }
            break;
        case 11:
            Wireless_GetState();
            break;
        }
    }
    func_ov022_0226361c();
    func_ov022_0225effc();
    return 0;
}
