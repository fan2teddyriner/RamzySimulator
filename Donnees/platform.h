/* platform.h - couche plateforme minimale.
 * Windows : programme "freestanding" (aucune CRT), uniquement kernel32.dll.
 * Linux   : version hôte pour les tests. */
#ifndef PLATFORM_H
#define PLATFORM_H
#include <stdarg.h>

typedef long long i64;
typedef unsigned int u32;

/* ---------- Utilitaires chaînes / mémoire ---------- */
static int slen(const char *s) { int n = 0; while (s[n]) n++; return n; }
/* Return the largest complete UTF-8 prefix of an already bounded string. */
static int utf8_complete(const char *s, int n) {
    if(n<=0) return 0;
    int first=n-1;
    while(first>0 && ((unsigned char)s[first]&0xc0)==0x80) first--;
    unsigned lead=(unsigned char)s[first];
    int bytes=lead<0x80 ? 1 : lead<0xe0 ? 2 : lead<0xf0 ? 3 : 4;
    return first+bytes>n ? first : n;
}
static void scpy(char *d,const char *s,int cap) {
    if(cap<=0) return;
    int n=0;
    while(n<cap-1 && s[n]) {d[n]=s[n];n++;}
    d[utf8_complete(d,n)]=0;
}
static void scat(char *d, const char *s, int cap) { int n = slen(d); scpy(d + n, s, cap - n); }

#ifdef _WIN32
#define DLL __declspec(dllimport)
DLL void *GetStdHandle(unsigned int);
DLL int WriteFile(void *, const void *, unsigned int, unsigned int *, void *);
DLL int ReadFile(void *, void *, unsigned int, unsigned int *, void *);
DLL int GetConsoleMode(void *, unsigned int *);
DLL int SetConsoleMode(void *, unsigned int);
DLL int SetConsoleOutputCP(unsigned int);
DLL int SetConsoleCP(unsigned int);
DLL int SetConsoleTitleA(const char *);
DLL void ExitProcess(unsigned int);
DLL unsigned int GetTickCount(void);
DLL void *CreateFileA(const char *, unsigned int, unsigned int, void *, unsigned int, unsigned int, void *);
DLL int CloseHandle(void *);

int _fltused = 1;
void *memset(void *d, int c, unsigned long long n) { unsigned char *p = d; while (n--) *p++ = (unsigned char)c; return d; }
void *memcpy(void *d, const void *s, unsigned long long n) { unsigned char *a = d; const unsigned char *b = s; while (n--) *a++ = *b++; return d; }
void *memmove(void *d, const void *s, unsigned long long n) {
    unsigned char *a = d; const unsigned char *b = s;
    if (a < b) { while (n--) *a++ = *b++; } else { a += n; b += n; while (n--) *--a = *--b; }
    return d;
}

DLL unsigned int GetModuleFileNameW(void *,unsigned short *,unsigned int);
DLL int SetCurrentDirectoryW(const unsigned short *);
static void game_directory(void){
    static unsigned short path[32768];
    unsigned n=GetModuleFileNameW(0,path,32768);
    if(!n || n>=32768)return;
    while(n && path[n-1]!=92 && path[n-1]!=47)n--;
    if(!n)return;
    path[n]=0;
    if(SetCurrentDirectoryW(path))SetCurrentDirectoryW((const unsigned short *)u"Donnees");
}
static void *hout, *hin;
static void p_init(void) {
    unsigned int m = 0;
    hout = GetStdHandle((unsigned int)-11);
    hin = GetStdHandle((unsigned int)-10);
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    if (GetConsoleMode(hout, &m)) SetConsoleMode(hout, m | 0x0004 | 0x0001); /* VT + processed */
    SetConsoleTitleA("Ramzy Simulator");
}
static void p_write(const char *s, int n) { unsigned int w; if (n > 0) WriteFile(hout, s, (unsigned int)n, &w, 0); }
static int p_readline(char *buf, int cap) {
    unsigned int got = 0; int n;
    if (!ReadFile(hin, buf, (unsigned int)(cap - 1), &got, 0) || got == 0) return -1;
    n = (int)got;
    while (n > 0 && (buf[n - 1] == '\r' || buf[n - 1] == '\n')) n--;
    buf[n] = 0;
    return n;
}
static u32 p_seed(void) { return GetTickCount() * 2654435761u + 12345u; }
static void p_exit(int c) { ExitProcess((unsigned int)c); }
static int p_save(const char *path, const void *d, int n) {
    unsigned int w = 0; void *h = CreateFileA(path, 0x40000000u, 0, 0, 2, 0x80, 0);
    if (h == (void *)-1) return 0;
    WriteFile(h, d, (unsigned int)n, &w, 0); CloseHandle(h);
    return (int)w == n;
}
static int p_load(const char *path, void *d, int n) {
    unsigned int r = 0; void *h = CreateFileA(path, 0x80000000u, 1, 0, 3, 0x80, 0);
    if (h == (void *)-1) return 0;
    ReadFile(h, d, (unsigned int)n, &r, 0); CloseHandle(h);
    return (int)r == n;
}
#else
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
static void p_init(void) {}
static void p_write(const char *s, int n) { if (n > 0 && write(1, s, (size_t)n) < 0) {} }
static int p_readline(char *buf, int cap) {
    int n = 0; char c;
    for (;;) {
        ssize_t r = read(0, &c, 1);
        if (r <= 0) { if (n == 0) return -1; break; }
        if (c == '\n') break;
        if (c != '\r' && n < cap - 1) buf[n++] = c;
    }
    buf[n] = 0; return n;
}
static u32 p_seed(void) { return (u32)time(0) * 2654435761u + 777u; }
static void p_exit(int c) { exit(c); }
static int p_save(const char *path, const void *d, int n) {
    int f = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644); if (f < 0) return 0;
    int w = (int)write(f, d, (size_t)n); close(f); return w == n;
}
static int p_load(const char *path, void *d, int n) {
    int f = open(path, O_RDONLY); if (f < 0) return 0;
    int r = (int)read(f, d, (size_t)n); close(f); return r == n;
}
#endif

/* ---------- Mini printf (UTF-8 aware pour la largeur) ---------- */
static int cpcount(const char *s) { int n = 0; for (; *s; s++) if (((unsigned char)*s & 0xC0) != 0x80) n++; return n; }

static int vsf(char *o, int cap, const char *f, va_list ap) {
    int n = 0;
#define PUT(c) do { if (n < cap - 1) o[n] = (char)(c); n++; } while (0)
    for (; *f; f++) {
        char tmp[40]; const char *s = tmp; int len = 0, dl = 0;
        int left = 0, zero = 0, w = 0, lng = 0;
        if (*f != '%') { PUT(*f); continue; }
        f++;
        while (*f == '-' || *f == '0') { if (*f == '-') left = 1; else zero = 1; f++; }
        while (*f >= '0' && *f <= '9') { w = w * 10 + (*f - '0'); f++; }
        while (*f == 'l') { lng = 1; f++; }
        switch (*f) {
        case 'd': {
            i64 v = lng ? va_arg(ap, i64) : (i64)va_arg(ap, int);
            unsigned long long u = v < 0 ? (unsigned long long)(-(v + 1)) + 1ULL : (unsigned long long)v;
            char t2[24]; int k = 0;
            do { t2[k++] = (char)('0' + (int)(u % 10)); u /= 10; } while (u);
            if (v < 0) tmp[len++] = '-';
            while (k) tmp[len++] = t2[--k];
            tmp[len] = 0; dl = len; break; }
        case 's': s = va_arg(ap, const char *); if (!s) s = "(null)"; len = slen(s); dl = cpcount(s); break;
        case 'c': tmp[0] = (char)va_arg(ap, int); len = 1; dl = 1; break;
        case '%': tmp[0] = '%'; len = 1; dl = 1; break;
        default: tmp[0] = '?'; len = 1; dl = 1; break;
        }
        if (!left) for (int i = dl; i < w; i++) PUT(zero ? '0' : ' ');
        for (int i = 0; i < len; i++) PUT(s[i]);
        if (left) for (int i = dl; i < w; i++) PUT(' ');
    }
    if (cap > 0) o[n < cap ? n : utf8_complete(o,cap-1)] = 0;
    return n;
#undef PUT
}
static int sf(char *o, int cap, const char *f, ...) { va_list ap; va_start(ap, f); int n = vsf(o, cap, f, ap); va_end(ap); return n; }
static void parody_into(const char *,char *,int);
static char pfbuf[16384];
static void pf(const char *f, ...) {
    va_list ap; va_start(ap, f); int n = vsf(pfbuf, (int)sizeof pfbuf, f, ap); va_end(ap);
    if (n >= (int)sizeof pfbuf) n = (int)sizeof pfbuf - 1;
    static char displayed[20000]; parody_into(pfbuf,displayed,sizeof displayed); p_write(displayed,slen(displayed));
}

/* ---------- Aléatoire (xorshift32) ---------- */
static u32 rs_ = 2463534242u;
static void rnd_seed(u32 s) { rs_ = s ? s : 2463534242u; }
static u32 rnd32(void) { rs_ ^= rs_ << 13; rs_ ^= rs_ >> 17; rs_ ^= rs_ << 5; return rs_; }
static int rnd(int a, int b) { if (b <= a) return a; return a + (int)(rnd32() % (u32)(b - a + 1)); }
static int chance(int pct) { return (int)(rnd32() % 100u) < pct; }

/* ---------- Couleurs ANSI ---------- */
#define RST "\x1b[0m"
#define BOLD "\x1b[1m"
#define DIM "\x1b[2m"
#define RED "\x1b[31m"
#define GRN "\x1b[32m"
#define YEL "\x1b[33m"
#define BLU "\x1b[34m"
#define MAG "\x1b[35m"
#define CYN "\x1b[36m"
#define WHT "\x1b[97m"
#define GRY "\x1b[90m"
#define CLS "\x1b[2J\x1b[H"
#endif
