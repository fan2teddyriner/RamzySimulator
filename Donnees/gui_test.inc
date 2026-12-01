static void d_scene_region(int x,int y,int w,int h,void (*draw)(void),int slot) { (void)x; (void)y; (void)w; (void)h; (void)slot; draw(); }
static void d_scene(void (*draw)(void)) { draw(); }
/* gui_test.inc - backend de TEST sous Linux (aucun rapport avec la version Windows).
 * Enregistre les commandes de dessin dans un fichier texte (rendu ensuite en PNG par render.py),
 * permet de "cliquer" sur un bouton par son libellé et de faire du fuzzing aléatoire. */
#include <stdio.h>

static FILE *cmdf;
static void d_rect(int x, int y, int w, int h, col c) { if (cmdf) fprintf(cmdf, "R %d %d %d %d %06x\n", x, y, w, h, c); }
static void d_line(int x1, int y1, int x2, int y2, col c) { if (cmdf) fprintf(cmdf, "L %d %d %d %d %06x\n", x1, y1, x2, y2, c); }
static void d_oval(int x, int y, int w, int h, col c) { if (cmdf) fprintf(cmdf, "E %d %d %d %d %06x\n", x, y, w, h, c); }
static void d_tri(int x1,int y1,int x2,int y2,int x3,int y3,col c) {
    if (cmdf) fprintf(cmdf, "P %d %d %d %d %d %d %06x\n",x1,y1,x2,y2,x3,y3,c);
}
static void d_dim(int x, int y, int w, int h, int a) { if (cmdf) fprintf(cmdf, "D %d %d %d %d %d\n", x, y, w, h, a); }
static void d_rrect(int x, int y, int w, int h, int r, col c) { if (cmdf) fprintf(cmdf, "Q %d %d %d %d %d %06x 255\n", x, y, w, h, r, c); }
static void d_rrect_a(int x, int y, int w, int h, int r, col c, int a) { if (cmdf) fprintf(cmdf, "Q %d %d %d %d %d %06x %d\n", x, y, w, h, r, c, a); }
static void d_rgrad(int x, int y, int w, int h, int r, col c1, col c2) { if (cmdf) fprintf(cmdf, "G %d %d %d %d %d %06x %06x\n", x, y, w, h, r, c1, c2); }
static void d_rframe(int x, int y, int w, int h, int r, col c) { if (cmdf) fprintf(cmdf, "F %d %d %d %d %d %06x\n", x, y, w, h, r, c); }
static void d_linew(int x1, int y1, int x2, int y2, col c, int w) { if (cmdf) fprintf(cmdf, "W %d %d %d %d %06x %d\n", x1, y1, x2, y2, c, w); }
static void d_shadow(int x, int y, int w, int h, int r) { for (int i = 1; i <= 5; i++) d_rrect_a(x - i, y - i + 4, w + 2 * i, h + 2 * i, r + i, 0x000000u, 15); }
static void d_img(int id, int x, int y, int w, int h) {
    if (!cmdf || id < 0 || id >= NSPR || !spr_px[id]) return;
    char fn[64]; sf(fn, 64, "/tmp/shots/spr_%d.bin", id); static int dumped[NSPR];
    if (!dumped[id]) { dumped[id] = 1; FILE *f = fopen(fn, "wb"); if (f) { int hd[2] = {spr_w[id], spr_h[id]}; fwrite(hd, 4, 2, f); fwrite(spr_px[id], 4, (size_t)(spr_w[id] * spr_h[id]), f); fclose(f); } }
    fprintf(cmdf, "I %d %d %d %d %d\n", id, x, y, w, h);
}
static void p_timer(int ms) { (void)ms; }
static unsigned test_ms;
static unsigned p_ms(void) { return test_ms; }
static int fs_test;
static void p_fullscreen(void) { fs_test = !fs_test; }
static int p_isfs(void) { return fs_test; }
static void d_text(int x, int y, const char *s, col c, int sz, int bold) { if (cmdf) fprintf(cmdf, "T %d %d %06x %d %d %s\n", x, y, c, sz, bold, s); }
static int d_tw(const char *s, int sz, int bold) { return (int)((float)cpcount(s) * (float)sz * (bold ? 0.58f : 0.53f)); }

typedef struct { char label[48]; int x, y, w, h; } BReg;
static BReg breg[600]; static int nbreg;
static void dbg_btn(const char *label, int x, int y, int w, int h) {
    if (nbreg < 600) { scpy(breg[nbreg].label, label, 48); breg[nbreg].x = x; breg[nbreg].y = y; breg[nbreg].w = w; breg[nbreg].h = h; nbreg++; }
}
static void frame(void) { nbreg = 0; ui_frame(); }
static void snap(const char *name) {
    char path[128]; sf(path, 128, "/tmp/shots/%s.cmd", name); cmdf = fopen(path, "w");
    mx = my = -1; frame(); if (cmdf) fclose(cmdf); cmdf = 0;
}
static int click(const char *label) { /* clique sur le dernier bouton enregistré portant ce libellé (la modale est dessinée en dernier) */
    for (int i = nbreg - 1; i >= 0; i--) if (!strncmp(breg[i].label, label, 47)) {
        mx = breg[i].x + breg[i].w / 2; my = breg[i].y + breg[i].h / 2; m_click = 1; frame(); mx = my = -1; frame(); return 1;
    }
    return 0;
}
