typedef void (*PowerCallback)(int result, int *out);

extern int Wireless_Send(unsigned int code, PowerCallback callback, int *out);

int Ov020_SendDuelLinkData(PowerCallback callback, int *out) {
    return Wireless_Send(0x5, callback, out);
}
