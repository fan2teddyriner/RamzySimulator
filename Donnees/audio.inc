/* audio.inc - musique de fond + bruitages, 100 % synthétisés (aucun fichier son).
 * Le moteur (mixeur + séquenceur + instruments) est indépendant de la plateforme : au_render() remplit un tampon PCM 16 bits mono.
 * Windows : sortie par winmm (waveOut) dans un thread dédié. Linux (tests) : pas de sortie, mais au_render() reste utilisable
 * (voir audiotest.c qui écrit des fichiers WAV). Réglages mémorisés dans ramzy.aud.
 * Touches : M = musique on/off, N = bruitages on/off. */

#define AU_RATE 44100
#define AU_NV 48

enum { AW_SIN, AW_TRI, AW_SQR, AW_SAW, AW_NOISE, AW_HAT, AW_EP, AW_PLK, AW_BELL };
enum { SN_NONE, SN_CLICK, SN_TAB, SN_POP, SN_COIN, SN_WARN, SN_ERR, SN_WEEK, SN_EVENT, SN_FANFARE, SN_OVER, SN_ALARM, SN_PLOP, SN_HEART, SN_SAD, SN_HIT, SN_PARRY, SN_KO, SN_FIGHT, SN_SIGN, SN_PRIZE, SN_COUNT };

typedef struct {
    int on, delay, wave, send, bus;
    float f, df, fmin, ph, e, att, dec, amp, lp, lpc, dlp, y;
    int up;
} AuV;
static AuV au_v[AU_NV];
static int au_vi;
static volatile int au_music_on = 1, au_sfx_on = 1;
static volatile int au_req[32], au_rh, au_rt;
static float au_mg, au_rnd_s = 1.0f;
static float au_dl[16384]; static int au_dw; static float au_dlp;
static float au_mlp;

static float au_sin(float t) {          /* t en tours */
    t -= (float)(int)t; if (t < 0) t += 1.0f;
    float u = t < 0.5f ? t : t - 1.0f;
    float a = u < 0 ? -u : u;
    float y = 8.0f * u * (1.0f - 2.0f * a);
    float ay = y < 0 ? -y : y;
    return y + 0.225f * (y * ay - y);
}
static float au_noise(void) {
    static unsigned s = 22222u;
    s = s * 1664525u + 1013904223u;
    return (float)(int)(s >> 8) / 8388608.0f - 1.0f;
}
static float au_mtof(int n) {           /* note MIDI -> Hz */
    static const float b[12] = {261.626f, 277.183f, 293.665f, 311.127f, 329.628f, 349.228f, 369.994f, 391.995f, 415.305f, 440.0f, 466.164f, 493.883f};
    int o = n / 12 - 5, k = n % 12; float f = b[k];
    while (o > 0) { f *= 2.0f; o--; }
    while (o < 0) { f *= 0.5f; o++; }
    return f;
}
static AuV *au_tone(int bus, int wave, float f, float amp, float tau, float att, float delay_s, float slide, int send) {
    AuV *v = 0;
    for (int i = 0; i < AU_NV; i++) if (!au_v[i].on) { v = &au_v[i]; break; }
    if (!v) { v = &au_v[au_vi++ % AU_NV]; }
    memset(v, 0, sizeof *v);
    v->on = 1; v->bus = bus; v->wave = wave; v->f = f; v->amp = amp; v->send = send;
    v->delay = (int)(delay_s * AU_RATE);
    v->df = 1.0f + slide * 0.693147f / (float)AU_RATE;
    v->dec = 1.0f - 1.0f / (tau * (float)AU_RATE);
    if (att > 0) { v->up = 1; v->e = 0; v->att = 1.0f / (att * (float)AU_RATE); } else v->e = 1.0f;
    v->dlp = 1.0f;
    return v;
}
#define SFX(w, f, a, tau, d) au_tone(0, w, f, a, tau, 0, d, 0, 0)

/* ---------- bruitages ---------- */
static void au_fire(int id) {
    AuV *v;
    if (!au_sfx_on) return;
    switch (id) {
    case SN_CLICK:  au_tone(0, AW_SIN, 1500, 0.20f, 0.018f, 0, 0, -2, 0); au_tone(0, AW_HAT, 0, 0.07f, 0.006f, 0, 0, 0, 0); break;
    case SN_TAB:    au_tone(0, AW_TRI, 700, 0.20f, 0.03f, 0, 0, 0, 0); au_tone(0, AW_TRI, 1050, 0.15f, 0.04f, 0, 0.04f, 0, 0); break;
    case SN_POP:    au_tone(0, AW_SIN, 420, 0.28f, 0.05f, 0, 0, 6, 0); break;
    case SN_COIN:   au_tone(0, AW_BELL, 988, 0.24f, 0.12f, 0, 0, 0, 0); au_tone(0, AW_BELL, 1319, 0.26f, 0.35f, 0, 0.075f, 0, 0); au_tone(0, AW_SIN, 2637, 0.07f, 0.2f, 0, 0.075f, 0, 0); break;
    case SN_WARN:   au_tone(0, AW_TRI, 523, 0.22f, 0.12f, 0, 0, 0, 0); au_tone(0, AW_TRI, 392, 0.22f, 0.18f, 0, 0.1f, 0, 0); break;
    case SN_ERR:    v = au_tone(0, AW_SQR, 140, 0.20f, 0.09f, 0, 0, 0, 0); v->lpc = 0.2f;
                    v = au_tone(0, AW_SQR, 105, 0.20f, 0.14f, 0, 0.11f, 0, 0); v->lpc = 0.2f; break;
    case SN_WEEK:   au_tone(0, AW_SIN, 80, 0.32f, 0.08f, 0, 0, -4, 0);
                    v = au_tone(0, AW_NOISE, 0, 0.30f, 0.12f, 0.12f, 0, 0, 0); v->lpc = 0.04f; v->dlp = 1.00017f;
                    au_tone(0, AW_PLK, 523, 0.18f, 0.15f, 0, 0.12f, 0, 0); au_tone(0, AW_PLK, 784, 0.18f, 0.2f, 0, 0.2f, 0, 0); break;
    case SN_EVENT:  au_tone(0, AW_BELL, 659, 0.26f, 0.35f, 0, 0, 0, 0); au_tone(0, AW_BELL, 523, 0.26f, 0.5f, 0, 0.28f, 0, 0); break;
    case SN_FANFARE: { static const float n[4] = {523, 659, 784, 1047};
                    for (int i = 0; i < 4; i++) { v = au_tone(0, AW_SAW, n[i], 0.13f, i == 3 ? 0.5f : 0.16f, 0, 0.1f * i, 0, 0); v->lpc = 0.15f; au_tone(0, AW_SIN, n[i] * 0.5f, 0.12f, i == 3 ? 0.5f : 0.16f, 0, 0.1f * i, 0, 0); } } break;
    case SN_OVER:   { static const float n[4] = {330, 311, 294, 247};
                    for (int i = 0; i < 4; i++) { v = au_tone(0, AW_SAW, n[i], 0.18f, i == 3 ? 0.6f : 0.3f, 0, 0.35f * i, 0, 0); v->lpc = 0.08f; } } break;
    case SN_SAD:    { static const float n[3] = {440, 392, 330};
                    for (int i = 0; i < 3; i++) { v = au_tone(0, AW_TRI, n[i], 0.22f, 0.3f, 0, 0.22f * i, 0, 0); v->lpc = 0.3f; } } break;
    case SN_ALARM:  for (int i = 0; i < 4; i++) { v = au_tone(0, AW_SQR, (i & 1) ? 660.0f : 880.0f, 0.16f, 0.12f, 0, 0.15f * i, 0, 0); v->lpc = 0.2f; } break;
    case SN_PLOP:   au_tone(0, AW_SIN, 300, 0.28f, 0.06f, 0, 0, 5, 0); au_tone(0, AW_HAT, 0, 0.05f, 0.01f, 0, 0, 0, 0); break;
    case SN_HEART:  au_tone(0, AW_SIN, 600, 0.22f, 0.05f, 0, 0, 8, 0); au_tone(0, AW_SIN, 900, 0.18f, 0.08f, 0, 0.06f, 0, 0); break;
    case SN_HIT:    v = au_tone(0, AW_NOISE, 0, 0.30f, 0.05f, 0, 0, 0, 0); v->lpc = 0.3f; au_tone(0, AW_SIN, 170, 0.38f, 0.10f, 0, 0, -10, 0); break;
    case SN_PARRY:  au_tone(0, AW_BELL, 1175, 0.22f, 0.22f, 0, 0, 0, 0); au_tone(0, AW_BELL, 1760, 0.18f, 0.30f, 0, 0.07f, 0, 0); break;
    case SN_KO:     { static const float n[4] = {392, 330, 262, 196}; for (int i = 0; i < 4; i++) { v = au_tone(0, AW_SQR, n[i], 0.18f, 0.22f, 0, 0.16f * (float)i, 0, 0); v->lpc = 0.25f; } au_tone(0, AW_SIN, 70, 0.45f, 0.5f, 0, 0.5f, -3, 0); } break;
    case SN_SIGN:
        au_tone(0,AW_HAT,0,0.16f,0.03f,0,0,0,0);
        au_tone(0,AW_PLK,523,0.18f,0.18f,0,0.035f,0,1);
        au_tone(0,AW_PLK,784,0.18f,0.25f,0,0.11f,0,1);
        break;
    case SN_PRIZE:
        for(int k=0;k<4;k++) {
            static const int notes[]={72,76,79,84};
            au_tone(0,AW_EP,au_mtof(notes[k]),0.20f,0.32f,0.004f,k*0.07f,0,1);
        }
        break;
    case SN_FIGHT:  au_tone(0, AW_SAW, 196, 0.16f, 0.18f, 0, 0, 0, 0); au_tone(0, AW_SAW, 294, 0.16f, 0.30f, 0, 0.20f, 0, 0); au_tone(0, AW_SAW, 392, 0.16f, 0.40f, 0, 0.40f, 0, 0); break;
    default: break;
    }
}

/* ---------- musique : boucle de 8 mesures, 84 BPM, style lo-fi chill (la mineur) ---------- */
static const unsigned char MC_EP[8][4] = {{60, 64, 67, 71}, {57, 60, 64, 65}, {55, 59, 60, 64}, {59, 62, 64, 67}, {53, 57, 60, 64}, {53, 59, 62, 67}, {55, 59, 62, 64}, {56, 59, 62, 64}};
static const unsigned char MC_BS[8] = {45, 41, 48, 43, 50, 43, 48, 40};
static const unsigned char MC_ML[8][3][2] = {{{2, 76}, {8, 72}, {11, 74}}, {{3, 72}, {6, 69}, {12, 72}}, {{2, 76}, {5, 79}, {10, 76}}, {{4, 74}, {8, 71}, {14, 67}},
                                            {{2, 77}, {8, 74}, {11, 72}}, {{3, 74}, {6, 71}, {12, 67}}, {{2, 79}, {8, 76}, {12, 74}}, {{4, 76}, {8, 74}, {10, 71}}};
static volatile int au_manor;
static int au_step; static float au_cnt;
static void au_mstep(int stp) {
    int bar = (stp / 16) & 7, s = stp % 16, i;
    if (au_mg < 0.002f && !au_music_on) return;
    if(au_manor==3)return;
    if(au_manor){
        static const int bass[]={38,38,34,37,38,41,33,37};
        static const int bells[]={74,77,76,69,73,70,65,73};
        if(s==0) au_tone(1,AW_TRI,au_mtof(bass[bar]),0.16f,0.9f,0.12f,0,0,1);
        if(s==2 || s==11) au_tone(1,AW_BELL,au_mtof(bells[bar]-(s==11?7:0)),0.15f,0.58f,0.01f,0,0,1);
        if(au_manor==2 && (s%4==0 || s%4==1))au_tone(1,AW_SIN,52,0.24f,0.085f,0,0,-3,0);
        return;
    }
    int track=stp/128;
    if(track) {
        static const int roots[2][8]={{48,53,50,55,48,53,55,55},{45,48,53,52,45,50,53,55}};
        static const int melody[2][8]={{0,4,7,9,12,9,7,4},{0,3,7,10,7,5,3,7}};
        int root=roots[track-1][bar];
        if(s%4==0 || (track==2 && s==11))
            au_tone(1,AW_SIN,112,0.33f,0.12f,0,0,-15,0);
        if(s==4 || s==12) au_tone(1,AW_NOISE,0,0.17f,0.065f,0,0,0,0);
        if(s%2==0) au_tone(1,AW_HAT,0,0.05f,s%4==2 ? 0.09f : 0.025f,0,0,0,0);
        if(s==0 || s==3 || s==8 || s==14)
            au_tone(1,AW_TRI,au_mtof(root-12+(s==14 ? 7 : 0)),0.28f,0.18f,0.004f,0,0,0);
        if((s%4)==2) for(int j=0;j<3;j++) {
            int interval=j==2 ? 7 : j==1 ? (track==1 ? 4 : 3) : 0;
            au_tone(1,AW_EP,au_mtof(root+interval+12),0.10f,0.19f,0.003f,0,0,1);
        }
        if((s+bar)%2==0 && s!=6)
            au_tone(1,AW_PLK,au_mtof(root+12+melody[track-1][(s/2+bar)%8]),0.12f,0.20f,0.002f,0,0,1);
        return;
    }
    if (s == 0 || s == 6 || s == 10) {            /* piano électrique (accords) */
        float vel = s == 0 ? 1.0f : s == 6 ? 0.6f : 0.7f;
        for (i = 0; i < 4; i++) au_tone(1, AW_EP, au_mtof(MC_EP[bar][i]), 0.10f * vel, s == 0 ? 0.9f : 0.45f, 0.004f, 0.012f * i, 0, 1);
    }
    if (s == 0) au_tone(1, AW_SIN, au_mtof(MC_BS[bar]), 0.34f, 0.7f, 0.005f, 0, 0, 0);
    if (s == 7) au_tone(1, AW_SIN, au_mtof(MC_BS[bar] + 7), 0.20f, 0.25f, 0.005f, 0, 0, 0);
    if (s == 12) au_tone(1, AW_SIN, au_mtof(MC_BS[bar] + 12), 0.22f, 0.3f, 0.005f, 0, 0, 0);
    if (s == 0 || s == 10 || (s == 7 && (bar & 1))) { AuV *v = au_tone(1, AW_SIN, 120, 0.42f, 0.11f, 0, 0, -14, 0); v->fmin = 42; }
    if (s == 4 || s == 12) { AuV *v = au_tone(1, AW_NOISE, 0, 0.20f, 0.09f, 0, 0, 0, 0); v->lpc = 0.35f; au_tone(1, AW_SIN, 190, 0.12f, 0.05f, 0, 0, 0, 0); }
    if ((s & 1) == 0) au_tone(1, AW_HAT, 0, s == 14 ? 0.06f : (s % 4 == 2 ? 0.05f : 0.035f), s == 14 ? 0.09f : 0.025f, 0, 0, 0, 0);
    for (i = 0; i < 3; i++) if (MC_ML[bar][i][0] == s) au_tone(1, AW_PLK, au_mtof(MC_ML[bar][i][1]), 0.13f, 0.45f, 0.002f, 0, 0, 1);
}

/* ---------- rendu ---------- */
static float au_osc(AuV *v) {
    float p = v->ph, s;
    switch (v->wave) {
    case AW_SIN: s = au_sin(p); break;
    case AW_TRI: s = p < 0.5f ? 4.0f * p - 1.0f : 3.0f - 4.0f * p; break;
    case AW_SQR: s = p < 0.5f ? 0.7f : -0.7f; break;
    case AW_SAW: s = 2.0f * p - 1.0f; break;
    case AW_NOISE: s = au_noise(); break;
    case AW_HAT: { float n = au_noise(); s = n - v->y; v->y += 0.6f * (n - v->y); } break;
    case AW_EP: { float e2 = v->e * v->e; s = au_sin(p) + 0.28f * au_sin(p * 2.0f) * e2 + 0.10f * au_sin(p * 7.0f) * e2 * e2; s *= 0.8f; } break;
    case AW_PLK: { float e2 = v->e * v->e; s = au_sin(p) + 0.35f * au_sin(p * 3.0f) * e2 + 0.12f * au_sin(p * 5.0f) * e2 * e2; s *= 0.8f; } break;
    default: s = au_sin(p) + 0.45f * au_sin(p * 2.76f) * v->e + 0.2f * au_sin(p * 5.4f) * v->e * v->e; s *= 0.75f; break;   /* cloche */
    }
    return s;
}
static void au_render(short *out, int n) {
    float msum, ssum, send, tap, tap2, m, tgt;
    while (au_rt != au_rh) { int id = au_req[au_rt]; au_rt = (au_rt + 1) & 31; au_fire(id); }
    for (int k = 0; k < n; k++) {
        if (au_cnt <= 0) {
            float base = 60.0f / (au_step<128 ? 84.0f : au_step<256 ? 112.0f : 124.0f) / 4.0f * (float)AU_RATE;
            au_mstep(au_step);
            au_cnt += (au_step & 1) ? base * 0.88f : base * 1.12f;    /* swing */
            au_step = (au_step + 1) % 384;
        }
        au_cnt -= 1.0f;
        msum = ssum = send = 0;
        for (int i = 0; i < AU_NV; i++) {
            AuV *v = &au_v[i]; float s;
            if (!v->on) continue;
            if (v->delay > 0) { v->delay--; continue; }
            s = au_osc(v);
            if (v->lpc > 0) { v->y += v->lpc * (s - v->y); s = v->y; if (v->wave != AW_HAT) { v->lpc *= v->dlp; if (v->lpc > 0.9f) v->lpc = 0.9f; } }
            s *= v->e * v->amp;
            v->ph += v->f / (float)AU_RATE; v->ph -= (float)(int)v->ph;
            v->f *= v->df; if (v->fmin > 0 && v->f < v->fmin) { v->f = v->fmin; v->df = 1.0f; }
            if (v->up) { v->e += v->att; if (v->e >= 1.0f) { v->e = 1.0f; v->up = 0; } } else { v->e *= v->dec; if (v->e < 0.0008f) v->on = 0; }
            if (v->bus) { msum += s; if (v->send) send += s; } else ssum += s;
        }
        /* écho / réverbération légère sur la musique */
        tap = au_dl[(au_dw + 16384 - 13230) & 16383]; tap2 = au_dl[(au_dw + 16384 - 5513) & 16383];
        au_dlp += 0.4f * (tap - au_dlp);
        au_dl[au_dw] = send * 0.8f + au_dlp * 0.36f; au_dw = (au_dw + 1) & 16383;
        tgt = au_music_on ? 1.0f : 0.0f; au_mg += (tgt - au_mg) * 0.0002f;
        au_mlp += 0.55f * (msum - au_mlp);                           /* adoucit la musique (chaleur) */
        m = (au_mlp + tap * 0.5f + tap2 * 0.18f) * au_mg * 0.50f + ssum * 1.3f;
        m = m * (27.0f + m * m) / (27.0f + 9.0f * m * m);          /* saturation douce */
        if (m > 1) m = 1; if (m < -1) m = -1;
        out[k] = au_manor==3 ? 0 : (short)(m * 30000.0f);
    }
}
/* demande de son (thread UI -> thread audio, file sans verrou) */
static void au_play(int id) { int nh = (au_rh + 1) & 31; if (nh != au_rt) { au_req[au_rh] = id; au_rh = nh; } }
static void au_prefs_save(void) { int v[2]; v[0] = au_music_on; v[1] = au_sfx_on; p_save("ramzy.aud", v, 8); }
static void au_toggle_music(void) { au_music_on = !au_music_on; au_prefs_save(); }
static void au_toggle_sfx(void) { au_sfx_on = !au_sfx_on; au_prefs_save(); if (au_sfx_on) au_play(SN_CLICK); }

#ifdef _WIN32
DLL int waveOutOpen(void **, unsigned, const void *, UPTR, UPTR, unsigned);
DLL int waveOutPrepareHeader(void *, void *, unsigned);
DLL int waveOutWrite(void *, void *, unsigned);
DLL int waveOutClose(void *);
DLL unsigned timeBeginPeriod(unsigned);
DLL void *CreateThread(void *, UPTR, unsigned (*)(void *), void *, unsigned, unsigned *);
DLL void Sleep(unsigned);
DLL int SetThreadPriority(void *, int);

#define AU_NB 5
#define AU_BN 512
typedef struct { char *data; unsigned len, rec; UPTR user; unsigned flags, loops; void *next; UPTR rsv; } AuHdr;
typedef struct { unsigned short tag, ch; unsigned rate, avg; unsigned short align, bits, cb; } AuFmt;
static AuHdr au_hdr[AU_NB]; static short au_buf[AU_NB][AU_BN]; static void *au_wo;
static unsigned au_thread(void *arg) {
    (void)arg;
    for (;;) {
        for (int i = 0; i < AU_NB; i++) if (au_hdr[i].flags & 1) { au_render(au_buf[i], AU_BN); waveOutWrite(au_wo, &au_hdr[i], (unsigned)sizeof(AuHdr)); }
        Sleep(3);
    }
    return 0;
}
static void au_init(void) {
    AuFmt f; int v[2]; void *th;
    if (p_load("ramzy.aud", v, 8)) { au_music_on = v[0] != 0; au_sfx_on = v[1] != 0; }
    au_mg = au_music_on ? 1.0f : 0.0f;
    f.tag = 1; f.ch = 1; f.rate = AU_RATE; f.bits = 16; f.align = 2; f.avg = AU_RATE * 2; f.cb = 0;
    timeBeginPeriod(1);
    if (waveOutOpen(&au_wo, 0xFFFFFFFFu, &f, 0, 0, 0) != 0) return;     /* WAVE_MAPPER, pas de callback : sans carte son le jeu continue en silence */
    for (int i = 0; i < AU_NB; i++) {
        memset(&au_hdr[i], 0, sizeof(AuHdr)); au_hdr[i].data = (char *)au_buf[i]; au_hdr[i].len = AU_BN * 2;
        waveOutPrepareHeader(au_wo, &au_hdr[i], (unsigned)sizeof(AuHdr));
        au_render(au_buf[i], AU_BN); waveOutWrite(au_wo, &au_hdr[i], (unsigned)sizeof(AuHdr));
    }
    th = CreateThread(0, 0, au_thread, 0, 0, 0);
    if (th) SetThreadPriority(th, 1);
}
#else
static void au_init(void) {}
#endif

/* ---------- branchement dans l'interface : un seul son par trame (le plus prioritaire) ---------- */
static int au_pend, au_pprio;
static void snd(int id, int prio) { if (prio >= au_pprio) { au_pend = id; au_pprio = prio; } }
static void snd_flush(void) { if (au_pend) au_play(au_pend); au_pend = 0; au_pprio = 0; }
