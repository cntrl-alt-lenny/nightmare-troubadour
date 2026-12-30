/* In our own words, from this game's matched code and the public protocols (Ethernet, ARP, IPv4,
 * ICMP, UDP, TCP, SSL 3.0, X.509). Multi-byte header fields are big-endian on the wire, except the
 * echo id and sequence of a ping. and CPS_Tcp... calls then act on the socket of the running
 * thread. game/dwc_http.h has the HTTP client's own view of CpsSocket and CpsSsl. */
#ifndef GAME_CPS_H_
#define GAME_CPS_H_

#include <nitro/os_thread.h>
#include <nitro/types.h>

typedef struct CpsSocket CpsSocket;
typedef struct CpsSsl CpsSsl;

struct CpsSocket {
    OSThread *thread; /* 0x00: the thread that uses it; NULL: not in use */
    int unk04;
    u8 state;         /* 0x08: CPS_STATE_... */
    char unk09[0x5b];
}; /* 0x64 */

#define CPS_MD5_SIZE 16
#define CPS_SHA1_SIZE 20
#define CPS_SSL_SECRET_SIZE 0x30
#define CPS_SSL_RANDOM_SIZE 0x20
#define CPS_SSL_SESSION_ID_SIZE 0x20

typedef struct CpsMd5 {
    u32 state[4];              /* 0x00 */
    char unk10[0x48];
} CpsMd5;                      /* 0x58 */

typedef struct CpsSha1 {
    u32 state[5];              /* 0x00 */
    char unk14[0x48];
} CpsSha1;                     /* 0x5c */

typedef struct CpsRc4 {
    char unk00[0x102];
} CpsRc4; /* 0x102 */

/* A root certificate, or the key of an issuer. */
typedef struct CpsSslPublicKey {
    char unk00[0x14];
} CpsSslPublicKey;

typedef struct CpsSslPrivateKey {
    char unk00[0x30];
} CpsSslPrivateKey;

typedef struct CpsSslCertificate {
    char unk00[0x8];
} CpsSslCertificate;

/* 0x830 bytes: DwcHttp.ssl. */
struct CpsSsl {
    char unk00[0x455];
    u8 state;              /* 0x455: CPS_SSL_... */
    char unk456[0x3da];
}; /* 0x830 */

#endif
