/* gui_med.inc - interface de l'onglet « Médecine » (dossier Bonus) : labo de molécules (glisser-déposer + liaisons de valence),
 * catalogue, épidémie, et niveau 2D « Ramzy contre les zombies ». Dessin 100 % immediate-mode (voir gui.inc). */

#include "med_sprites.h"

/* ---------- Sprites : variantes de couleur calculées au démarrage à partir des deux images ---------- */
#define SPR_PL0 0        /* 0..5 : Ramzy, Doré, Vert, Glacé, Rouge, Scintillant */
#define SPR_PFLASH 6
#define SPR_Z0 7         /* zombie de base */
#define SPR_ZRED 8       /* sprinter */
#define SPR_ZBIG 9       /* colosse */
#define SPR_ZFLASH 10
static unsigned spr_store[NSPR][(124 + 4) * (99 + 4)];
static void spr_make(int id, const unsigned *src, int w, int h, int mode) {
    spr_w[id] = w; spr_h[id] = h; spr_px[id] = spr_store[id];
    for (int i = 0; i < w * h; i++) {
        unsigned p = src[i]; int a = (int)(p >> 24), r = (int)((p >> 16) & 255), gg = (int)((p >> 8) & 255), b = (int)(p & 255);
        int R = r, G = gg, B = b;
        switch (mode) {
        case 1: R = r * 115 / 100 + 45; G = gg + 28; B = b * 35 / 100; break;               /* doré */
        case 2: R = r * 45 / 100; G = gg * 105 / 100 + 25; B = b * 50 / 100; break;          /* vert */
        case 3: R = r * 55 / 100; G = gg * 85 / 100 + 30; B = b * 110 / 100 + 55; break;     /* glacé */
        case 4: R = r * 110 / 100 + 55; G = gg * 50 / 100; B = b * 45 / 100; break;          /* rouge */
        case 5: R = r * 105 / 100 + 30; G = gg + 18; B = b * 110 / 100 + 40; break;         /* scintillant */
        case 6: R = r + (255 - r) * 55 / 100; G = gg + (255 - gg) * 55 / 100; B = b + (255 - b) * 55 / 100; break;   /* flash de dégâts */
        case 7: R = r * 105 / 100 + 60; G = gg * 70 / 100; B = b * 60 / 100; break;          /* zombie sprinter */
        case 8: R = r * 60 / 100; G = gg * 85 / 100 + 10; B = b * 55 / 100; break;          /* zombie colosse */
        default: break;
        }
        if (R > 255) R = 255; if (G > 255) G = 255; if (B > 255) B = 255; if (R < 0) R = 0; if (G < 0) G = 0; if (B < 0) B = 0;
        spr_store[id][i] = ((unsigned)a << 24) | ((unsigned)(R * a / 255) << 16) | ((unsigned)(G * a / 255) << 8) | (unsigned)(B * a / 255);   /* alpha pré-multiplié */
    }
}
static void spr_init(void) {
    static int done; if (done) return; done = 1;
    static const int pm[6] = {0, 1, 2, 3, 4, 5};
    for (int i = 0; i < 6; i++) spr_make(SPR_PL0 + i, SRC_RAMZY_PX, SRC_RAMZY_W, SRC_RAMZY_H, pm[i]);
    spr_make(SPR_PFLASH, SRC_RAMZY_PX, SRC_RAMZY_W, SRC_RAMZY_H, 6);
    spr_make(SPR_Z0, SRC_ZOMBIE_PX, SRC_ZOMBIE_W, SRC_ZOMBIE_H, 0);
    spr_make(SPR_ZRED, SRC_ZOMBIE_PX, SRC_ZOMBIE_W, SRC_ZOMBIE_H, 7);
    spr_make(SPR_ZBIG, SRC_ZOMBIE_PX, SRC_ZOMBIE_W, SRC_ZOMBIE_H, 8);
    spr_make(SPR_ZFLASH, SRC_ZOMBIE_PX, SRC_ZOMBIE_W, SRC_ZOMBIE_H, 6);
}
static void img_fit(int id, int cx, int by, int w) {   /* dessine le sprite centré en cx, bas en by, largeur w */
    int h = w * spr_h[id] / spr_w[id]; d_img(id, cx - w / 2, by - h, w, h);
}

/* ---------- État de l'interface ---------- */
static const char *MEDTABS[3] = {"Laboratoire", "Catalogue", "Épidémie"};
static int med_tab, med_pause, med_cat_pg, med_end_done;
static Mol ed;                         /* molécule en cours sur la paillasse (non sauvegardée) */
static int ed_sel = -1, ed_tool = -1, drag_atom = -1, drag_pal = -1, drag_moved, press_x, press_y;
static int an_valid; static u64 an_hash; static MRes an_res;      /* résultat de l'analyse payante */
static char med_last[200]; static col med_lastc = C_DIM;
static int lv_sel = -1, lv_shovel;     /* niveau : carte sélectionnée / pelle */
static unsigned med_t0;

static void med_say(col c, const char *f, ...) { va_list ap; va_start(ap, f); vsf(med_last, (int)sizeof med_last, f, ap); va_end(ap); med_lastc = c; }

/* ---------- Dessin des atomes et des liaisons ---------- */
static int vtarget(int el, int s) { for (int i = 0; i < 3; i++) if (EVAL[el][i] >= s && EVAL[el][i] > 0) return EVAL[el][i]; return vmax(el); }
static col atom_txt(int el) { return el == E_H ? 0x20262Eu : C_WHT; }
static int atom_r(int el) { return el == E_H ? 13 : 18; }
static void draw_atom(const Mol *m, int i, int sel, int ghost) {
    const MAt *a = &m->at[i]; int r = atom_r(a->el), x = (int)a->x, y = (int)a->y, st = ghost ? 0 : vstate(a->el, vsum(m, i));
    col ring = st == 0 ? C_GRN : st < 0 ? C_YEL : C_RED;
    if (!ghost) { d_oval(x - r - 4, y - r - 4, 2 * r + 8, 2 * r + 8, ring); d_oval(x - r - 2, y - r - 2, 2 * r + 4, 2 * r + 4, 0x141A22u); }
    if (sel) d_oval(x - r - 6, y - r - 6, 2 * r + 12, 2 * r + 12, C_CYN), d_oval(x - r - 4, y - r - 4, 2 * r + 8, 2 * r + 8, ring);
    d_oval(x - r, y - r, 2 * r, 2 * r, ECOL[a->el]); d_oval(x - r + 3, y - r + 2, r, r / 2 + 1, shade(ECOL[a->el], 40));
    TC(x, y - (a->el == E_H ? 8 : 9), atom_txt(a->el), a->el == E_H ? 14 : 16, 1, "%s", ELS[a->el]);
    if (!ghost && a->el != E_H) { int s = vsum(m, i); T(x + r - 2, y + r - 6, st == 0 ? C_GRN : st < 0 ? C_YEL : C_RED, 11, 1, "%d/%d", s, vtarget(a->el, s)); }
}
static void draw_bond(const Mol *m, int k, int hot) {
    const MBd *b = &m->bd[k]; float ax = m->at[b->a].x, ay = m->at[b->a].y, bx = m->at[b->b].x, by = m->at[b->b].y, dx = bx - ax, dy = by - ay, d = msqrt(dx * dx + dy * dy + 0.01f);
    float nx = -dy / d, ny = dx / d; col c = hot ? C_YEL : 0xB8C2D0u;
    for (int q = 0; q < b->o; q++) { float off = b->o == 1 ? 0.0f : b->o == 2 ? (q ? 3.6f : -3.6f) : (float)(q - 1) * 6.0f; d_linew((int)(ax + nx * off), (int)(ay + ny * off), (int)(bx + nx * off), (int)(by + ny * off), c, 3); }
}
static float seg_dist(float px, float py, float ax, float ay, float bx, float by) {
    float dx = bx - ax, dy = by - ay, l2 = dx * dx + dy * dy + 0.01f, t = ((px - ax) * dx + (py - ay) * dy) / l2; if (t < 0) t = 0; if (t > 1) t = 1;
    float qx = ax + t * dx - px, qy = ay + t * dy - py; return msqrt(qx * qx + qy * qy);
}

/* ---------- Laboratoire ---------- */
static int ed_hit(int px, int py) { int best = -1; float bd = 1e9f; for (int i = 0; i < ed.n; i++) { float dx = ed.at[i].x - (float)px, dy = ed.at[i].y - (float)py, d = msqrt(dx * dx + dy * dy); if (d <= (float)atom_r(ed.at[i].el) + 5.0f && d < bd) { bd = d; best = i; } } return best; }
static void ed_changed(void) { an_valid = 0; }
static void ed_bond_click(int a, int b) {
    int k = mol_bond(&ed, a, b);
    if (k < 0) {
        if (vsum(&ed, a) + 1 > vmax(ed.at[a].el) || vsum(&ed, b) + 1 > vmax(ed.at[b].el)) { med_say(C_YEL, "Valence maximale atteinte : %s ne peut plus faire de liaison.", vsum(&ed, a) + 1 > vmax(ed.at[a].el) ? ELN[ed.at[a].el] : ELN[ed.at[b].el]); return; }
        mol_add_bond(&ed, a, b, 1); ed_changed(); return;
    }
    if (ed.bd[k].o >= 3) { mol_del_bond(&ed, k); ed_changed(); return; }
    if (vsum(&ed, a) + 1 > vmax(ed.at[a].el) || vsum(&ed, b) + 1 > vmax(ed.at[b].el)) { med_say(C_YEL, "Pas assez de valence pour une liaison double / triple."); return; }
    ed.bd[k].o++; ed_changed();
}
static void ed_place(int el, int px, int py) {
    if (ed.n >= MAXA) { med_say(C_YEL, "Paillasse pleine (%d atomes maximum).", MAXA); return; }
    mol_add_atom(&ed, el, (float)px, (float)py); ed_changed();
}
static void med_load_mol(int idx) {
    Mol t; if (!smiles_parse(MDB[idx].smi, &t)) return;
    mol_layout(&t, 0, 0, 480, 330); ed = t;
    for (int i = 0; i < ed.n; i++) { ed.at[i].x += (float)(CX + 190 + 277); ed.at[i].y += (float)(CY + 44 + 38 + 194); }
    ed_sel = -1; ed_tool = -1; ed_changed(); med_tab = 0;
}

static void lab_tab(int x, int y0) {
    const int cvx = x + 196, cvy = y0 + 38, cvw = 554, cvh = 388;
    int in_cv = mx >= cvx && mx < cvx + cvw && my >= cvy && my < cvy + cvh && !ui_block;
    /* --- palette --- */
    panel(x, y0, 176, 548, "ATOMES");
    for (int i = 0; i < NEL; i++) {
        int tx = x + 8 + (i % 2) * 80, ty = y0 + 40 + (i / 2) * 78, hv = hit(tx, ty, 76, 74);
        d_rrect(tx, ty, 76, 74, 8, hv || ed_tool == i || drag_pal == i ? 0x2A3A52u : 0x1F2733u); if (ed_tool == i) d_rframe(tx, ty, 76, 74, 8, C_CYN);
        d_oval(tx + 20, ty + 6, 36, 36, ECOL[i]); TC(tx + 38, ty + 15, atom_txt(i), 16, 1, "%s", ELS[i]);
        TC(tx + 38, ty + 45, C_TXT, 10, 1, "%s", ELN[i]);
        if (i == E_S) TC(tx + 38, ty + 58, C_DIM, 10, 0, "val. 2/4/6 · %d €", ECOST[i]); else if (i == E_P) TC(tx + 38, ty + 58, C_DIM, 10, 0, "val. 3/5 · %d €", ECOST[i]); else TC(tx + 38, ty + 58, C_DIM, 10, 0, "val. %d · %d €", EVAL[i][0], ECOST[i]);
        if (hv && m_press) { drag_pal = i; press_x = mx; press_y = my; drag_moved = 0; }
        dbg_btn(ELS[i], tx, ty, 76, 74);
    }
    wrap(x + 10, y0 + 40 + 4 * 78 + 6, 156, C_DIM, 11, 0, "Glisse un atome sur la paillasse (ou clique l'atome puis la paillasse). Clique un atome puis un autre : liaison simple, re-clique : double, triple, puis retrait. Clic droit : supprimer. Glisse un atome ici pour le jeter.", 15, 14);
    /* --- paillasse --- */
    panel(x + 186, y0, 574, 436, "PAILLASSE");
    T(x + 186 + 200, y0 + 9, C_DIM, 11, 0, "Anneaux : vert = valence complète, jaune = incomplète, rouge = dépassée");
    d_rrect(cvx, cvy, cvw, cvh, 8, 0x0D1218u); d_rframe(cvx, cvy, cvw, cvh, 8, 0x2B3546u);
    for (int gx = cvx + 20; gx < cvx + cvw; gx += 40) d_rect(gx, cvy + 4, 1, cvh - 8, 0x131A22u);
    for (int gy = cvy + 20; gy < cvy + cvh; gy += 40) d_rect(cvx + 4, gy, cvw - 8, 1, 0x131A22u);
    if (ed.n == 0) TC(cvx + cvw / 2, cvy + cvh / 2 - 22, C_DIM, 15, 0, "Glisse des atomes ici pour construire une molécule.");
    /* interactions */
    int hover_atom = in_cv ? ed_hit(mx, my) : -1;
    if (m_press && in_cv && drag_pal < 0) {
        if (hover_atom >= 0) { drag_atom = hover_atom; press_x = mx; press_y = my; drag_moved = 0; }
        else if (ed_tool >= 0) ed_place(ed_tool, mx, my);
        else ed_sel = -1;
    }
    if (drag_atom >= 0 && m_down) {
        if (drag_moved || (mx - press_x) * (mx - press_x) + (my - press_y) * (my - press_y) > 25) {
            drag_moved = 1; ed.at[drag_atom].x = (float)(mx < cvx + 14 ? cvx + 14 : mx > cvx + cvw - 14 ? cvx + cvw - 14 : mx); ed.at[drag_atom].y = (float)(my < cvy + 14 ? cvy + 14 : my > cvy + cvh - 14 ? cvy + cvh - 14 : my);
        }
    }
    if (m_rclick && in_cv) {
        if (hover_atom >= 0) { mol_del_atom(&ed, hover_atom); ed_sel = -1; ed_changed(); }
        else { int kb = -1; for (int k = 0; k < ed.nb; k++) if (seg_dist((float)mx, (float)my, ed.at[ed.bd[k].a].x, ed.at[ed.bd[k].a].y, ed.at[ed.bd[k].b].x, ed.at[ed.bd[k].b].y) < 8.0f) kb = k; if (kb >= 0) { mol_del_bond(&ed, kb); ed_changed(); } else { ed_tool = -1; ed_sel = -1; } }
    }
    if (m_rel) {
        if (drag_pal >= 0) {
            { int mv = drag_moved || (mx - press_x) * (mx - press_x) + (my - press_y) * (my - press_y) > 25;
              if (in_cv && mv) ed_place(drag_pal, mx, my);
              else if (!mv) ed_tool = ed_tool == drag_pal ? -1 : drag_pal; }
            drag_pal = -1;
        } else if (drag_atom >= 0) {
            if (!drag_moved) { if (ed_sel < 0) ed_sel = drag_atom; else if (ed_sel == drag_atom) ed_sel = -1; else { ed_bond_click(ed_sel, drag_atom); ed_sel = -1; } }
            else if (mx >= x && mx < x + 176 && my >= y0 && my < y0 + 548) { mol_del_atom(&ed, drag_atom); ed_sel = -1; ed_changed(); }
            drag_atom = -1;
        }
    }
    if ((drag_pal >= 0 || drag_atom >= 0) && !m_down && !m_rel) { drag_pal = -1; drag_atom = -1; }
    if (drag_pal >= 0 && m_down && !drag_moved && ((mx - press_x) * (mx - press_x) + (my - press_y) * (my - press_y) > 25)) drag_moved = 1;
    if (k_esc) { ed_tool = -1; ed_sel = -1; }
    /* dessin molécule */
    for (int k = 0; k < ed.nb; k++) draw_bond(&ed, k, in_cv && seg_dist((float)mx, (float)my, ed.at[ed.bd[k].a].x, ed.at[ed.bd[k].a].y, ed.at[ed.bd[k].b].x, ed.at[ed.bd[k].b].y) < 8.0f && hover_atom < 0);
    if (ed_sel >= 0 && ed_sel < ed.n && in_cv) d_linew((int)ed.at[ed_sel].x, (int)ed.at[ed_sel].y, mx, my, C_CYN, 2);
    for (int i = 0; i < ed.n; i++) draw_atom(&ed, i, i == ed_sel || i == hover_atom, 0);
    if (drag_pal >= 0 && drag_moved && m_down) { Mol gm; memset(&gm, 0, sizeof gm); mol_add_atom(&gm, drag_pal, (float)mx, (float)my); draw_atom(&gm, 0, 0, 1); }
    else if (ed_tool >= 0 && in_cv) { Mol gm; memset(&gm, 0, sizeof gm); mol_add_atom(&gm, ed_tool, (float)mx, (float)my); draw_atom(&gm, 0, 0, 1); }
    /* --- barre d'actions --- */
    panel(x + 186, y0 + 446, 574, 102, 0);
    MRes cur; mol_eval(&ed, &cur); int cost = mol_cost(&ed);
    { char lab[64]; sf(lab, 64, "SYNTHÉTISER  ·  %d €", cost);
      if (btn(x + 196, y0 + 456, 232, 40, lab, C_GRN, ed.n > 0)) {
          int v = med_synth(&ed); say(med_ok ? C_GRN : C_RED, "%s", med_msg); med_say(v == V_BAD ? C_RED : v == V_NEW ? C_YEL : med_ok ? C_GRN : C_YEL, "%s", med_msg);
          if (v == V_BAD) { ed.n = 0; ed.nb = 0; ed_sel = -1; } ed_changed();
      } }
    if (btn(x + 434, y0 + 456, 150, 40, "Analyser · 300 €", C_ACC, ed.n > 0 && g.med.fund >= 300 && cur.verdict != V_EMPTY)) { g.med.fund -= 300; an_valid = 1; an_res = cur; an_hash = cur.h ^ (u64)ed.nb; med_say(C_CYN, "Analyse terminée : voir le panneau de droite."); }
    if (btn(x + 590, y0 + 456, 160, 40, "Compléter en H", C_PAN2, ed.n > 0 && ed.n < MAXA)) { int a = mol_fillH(&ed, MAXA); for (int i = 0; i < ed.n; i++) { if (ed.at[i].x < cvx + 16) ed.at[i].x = (float)(cvx + 16); if (ed.at[i].x > cvx + cvw - 16) ed.at[i].x = (float)(cvx + cvw - 16); if (ed.at[i].y < cvy + 16) ed.at[i].y = (float)(cvy + 16); if (ed.at[i].y > cvy + cvh - 16) ed.at[i].y = (float)(cvy + cvh - 16); } ed_changed(); med_say(C_DIM, "%d hydrogène%s ajouté%s.", a, a > 1 ? "s" : "", a > 1 ? "s" : ""); }
    if (btn(x + 196, y0 + 504, 120, 32, "Tout effacer", C_PAN2, ed.n > 0)) { ed.n = 0; ed.nb = 0; ed_sel = -1; ed_changed(); }
    if (med_last[0]) wrap(x + 326, y0 + 504, 424, med_lastc, 12, 1, med_last, 15, 2); else T(x + 326, y0 + 510, C_DIM, 12, 0, "Une molécule inexistante ET instable libère un virus.");
    /* --- panneau d'analyse --- */
    int rx = x + 770; panel(rx, y0, 198, 548, "ANALYSE");
    TF(rx + 14, y0 + 42, 170, cur.verdict == V_EMPTY ? C_DIM : C_TXT, 24, 1, "%s", cur.verdict == V_EMPTY ? "—" : cur.formula);
    T(rx + 14, y0 + 78, C_DIM, 12, 0, "Atomes"); TR(rx + 184, y0 + 78, C_TXT, 12, 1, "%d / %d", ed.n, MAXA);
    T(rx + 14, y0 + 96, C_DIM, 12, 0, "Liaisons"); TR(rx + 184, y0 + 96, C_TXT, 12, 1, "%d", ed.nb);
    T(rx + 14, y0 + 114, C_DIM, 12, 0, "Valences"); if (ed.n == 0) TR(rx + 184, y0 + 114, C_DIM, 12, 1, "—"); else if (!cur.under && !cur.over) TR(rx + 184, y0 + 114, C_GRN, 12, 1, "complètes"); else TR(rx + 184, y0 + 114, cur.over ? C_RED : C_YEL, 12, 1, "%d à revoir", cur.under + cur.over);
    T(rx + 14, y0 + 132, C_DIM, 12, 0, "Connexe"); TR(rx + 184, y0 + 132, ed.n == 0 ? C_DIM : mol_connected(&ed) ? C_GRN : C_RED, 12, 1, ed.n == 0 ? "—" : mol_connected(&ed) ? "oui" : "non");
    d_rect(rx + 14, y0 + 154, 170, 1, C_LINE);
    if (an_valid && an_hash == (cur.h ^ (u64)ed.nb)) {
        const MRes *r = &an_res; col c = r->verdict == V_BAD ? C_RED : r->verdict == V_NEW ? C_YEL : r->verdict == V_KNOWN ? C_GRN : C_DIM;
        d_rrect(rx + 10, y0 + 162, 178, 140, 8, shade(c, -105)); d_rframe(rx + 10, y0 + 162, 178, 140, 8, shade(c, -40));
        TC(rx + 99, y0 + 170, c, 13, 1, "%s", r->verdict == V_BAD ? "INSTABLE" : r->verdict == V_NEW ? "INÉDITE ET STABLE" : r->verdict == V_KNOWN ? "MOLÉCULE CONNUE" : "ANALYSE");
        if (r->verdict == V_KNOWN) TC(rx + 99, y0 + 194, C_TXT, 13, 1, "%s", MDB[r->known].name);
        wrap(rx + 18, y0 + 216, 162, C_TXT, 11, 0, r->verdict == V_BAD ? r->why : r->verdict == V_NEW ? "Cohérente, jamais vue : tu peux la synthétiser pour un brevet." : r->verdict == V_KNOWN ? "Existe déjà : prime la 1re fois." : r->why, 15, 5);
    } else T(rx + 14, y0 + 164, C_DIM, 11, 0, "Pas d'analyse en cours."), wrap(rx + 14, y0 + 182, 172, C_DIM, 11, 0, "« Analyser » (300 €) révèle si la structure est connue, inédite ou instable, sans rien synthétiser.", 15, 4);
    d_rect(rx + 14, y0 + 316, 170, 1, C_LINE);
    T(rx + 14, y0 + 326, C_DIM, 11, 1, "LABORATOIRE");
    T(rx + 14, y0 + 346, C_DIM, 12, 0, "Budget"); TR(rx + 184, y0 + 346, g.med.fund < 0 ? C_RED : C_YEL, 13, 1, "%s", eur(g.med.fund));
    T(rx + 14, y0 + 366, C_DIM, 12, 0, "Recherche"); TR(rx + 184, y0 + 366, C_CYN, 13, 1, "%d pt", g.med.rp);
    T(rx + 14, y0 + 386, C_DIM, 12, 0, "Catalogue"); TR(rx + 184, y0 + 386, C_TXT, 13, 1, "%d / %d", g.med.nknown, NDB);
    T(rx + 14, y0 + 406, C_DIM, 12, 0, "Inédites"); TR(rx + 184, y0 + 406, C_MAG, 13, 1, "%d", g.med.discoveries);
    T(rx + 14, y0 + 426, C_DIM, 12, 0, "Virus lâchés"); TR(rx + 184, y0 + 426, g.med.fails ? C_RED : C_TXT, 13, 1, "%d", g.med.fails);
    if (g.med.vir) { d_rrect(rx + 10, y0 + 452, 178, 28, 7, 0x3A1A1Cu); TC(rx + 99, y0 + 458, C_RED, 12, 1, "VIRUS ACTIF : %d %%", g.med.inf10 / 10); if (clicked(rx + 10, y0 + 452, 178, 28, "Voir l'épidémie")) med_tab = 2; }
    static int amount_index;
    static const int amounts[]={100,1000,5000,25000};
    int amount=amounts[amount_index];char label[48];
    sf(label,sizeof label,"Montant · %s  »",eur(amount));
    if(btn(rx+10,y0+482,178,24,label,C_PAN2,1))amount_index=(amount_index+1)%4;
    if(btn(rx+10,y0+510,87,28,"Verser",C_ACC,g.cash>=amount)){
        pay_p(-amount,"Versement au laboratoire");g.med.fund+=amount;
    }
    i64 take=g.med.fund<amount?g.med.fund:amount;
    if(btn(rx+101,y0+510,87,28,"Retirer",C_PAN2,take>0)){
        g.med.fund-=take;pay_p(take,"Retrait du laboratoire");say(C_GRN,"%s versés sur ton compte.",eur(take));
    }
}

/* ---------- Catalogue ---------- */
static void cat_tab(int x, int y0) {
    panel(x, y0, CW, 548, "CATALOGUE DES MOLÉCULES");
    T(x + 340, y0 + 9, C_DIM, 11, 0, "Synthétise une molécule réelle pour l'inscrire au catalogue (prime), puis recharge-la pour la complexifier.");
    int per = 12, pages = (NDB + per - 1) / per; if (med_cat_pg >= pages) med_cat_pg = pages - 1; if (med_cat_pg < 0) med_cat_pg = 0;
    for (int r = 0; r < per && med_cat_pg * per + r < NDB; r++) {
        int i = med_cat_pg * per + r, ry = y0 + 42 + r * 30, k = g.med.known[i];
        d_rrect(x + 10, ry, CW - 20, 28, 6, r % 2 ? 0x1A212Cu : 0x1F2733u);
        T(x + 20, ry + 5, k ? C_TXT : C_DIM, 13, k, "%s", k ? MDB[i].name : "???");
        T(x + 340, ry + 5, k ? C_CYN : C_DIM, 13, 1, "%s", k ? MDB[i].form : "—");
        T(x + 500, ry + 6, C_DIM, 11, 0, k ? "au catalogue" : "pas encore synthétisée");
        if (k && btn(x + CW - 150, ry + 2, 130, 24, "Charger", C_ACC, 1)) med_load_mol(i);
        else if (k) dbg_btn("Charger", x + CW - 150, ry + 2, 130, 24);
    }
    if (btn(x + 14, y0 + 42 + 12 * 30 + 10, 120, 28, "« Précédent", C_PAN2, med_cat_pg > 0)) med_cat_pg--;
    if (btn(x + 142, y0 + 42 + 12 * 30 + 10, 120, 28, "Suivant »", C_PAN2, med_cat_pg < pages - 1)) med_cat_pg++;
    T(x + 276, y0 + 42 + 12 * 30 + 16, C_DIM, 12, 0, "Page %d / %d · %d / %d découvertes", med_cat_pg + 1, pages, g.med.nknown, NDB);
    T(x + 14, y0 + 42 + 12 * 30 + 52, C_MAG, 13, 1, "Molécules inédites inventées (%d)", g.med.nnovel);
    { int px = x + 14, py = y0 + 42 + 12 * 30 + 76; for (int i = 0; i < g.med.nnovel; i++) { if (px > x + CW - 120) { px = x + 14; py += 24; } px += pill(px, py, g.med.nov[i].formula, C_MAG); } }
}

/* ---------- Épidémie ---------- */
static int med_diffpct(void) { return 100 + g.med.strength * 6 + g.med.inf10 / 40; }
static int med_startsun(void) { int d = g.med.discoveries > 8 ? 8 : g.med.discoveries, s = 100 + 10 * d - g.med.inf10 / 25; return s < 50 ? 50 : s > 180 ? 180 : s; }
static void med_fight(void) {
    spr_init(); lvl_start(&LVL, med_diffpct(), med_startsun()); med_lvl_on = 1; med_pause = 0; med_end_done = 0; lv_sel = -1; lv_shovel = 0; g.med.pending = 0; modal = MD_NONE; page = PG_MED; p_timer(16);
}
static void epi_tab(int x, int y0) {
    Med *d = &g.med;
    panel(x, y0, 600, 548, "ÉTAT DU MONDE");
    if (!d->vir) {
        TC(x + 300, y0 + 150, C_GRN, 22, 1, "Aucun virus en circulation");
        wrap(x + 60, y0 + 196, 480, C_DIM, 14, 0, "Le monde est sain. Tant que tu ne synthétises que des molécules connues ou inédites mais stables, tout va bien. Mais une structure inexistante et instable libère un virus qui transforme les gens en zombies.", 20, 6);
        if (d->eradicated) TC(x + 300, y0 + 340, C_YEL, 15, 1, "Virus éradiqués : %d", d->eradicated);
    } else {
        int inf = d->inf10 / 10;
        for (int i = 0; i < 100; i++) { int cx = x + 30 + (i % 20) * 27, cy = y0 + 46 + (i / 20) * 27; d_rrect(cx, cy, 22, 22, 5, i < inf ? 0x3F9B3Fu : 0x1F3A55u); if (i < inf) { d_rect(cx + 5, cy + 7, 3, 3, 0x0B1B0Bu); d_rect(cx + 13, cy + 7, 3, 3, 0x0B1B0Bu); d_rect(cx + 6, cy + 14, 10, 2, 0x0B1B0Bu); } }
        T(x + 30, y0 + 186, C_DIM, 12, 1, "POPULATION CONTAMINÉE");
        bar(x + 30, y0 + 208, 540, 16, (float)inf); TR(x + 570, y0 + 184, inf >= 75 ? C_RED : inf >= 40 ? C_YEL : C_TXT, 22, 1, "%d %%", inf);
        T(x + 30, y0 + 240, C_DIM, 12, 0, "Souche : %s", d->vir_formula); T(x + 300, y0 + 240, C_DIM, 12, 0, "Virulence : %d / 5", d->strength);
        T(x + 30, y0 + 262, C_DIM, 12, 0, "Depuis %d semaine%s", d->vir_weeks, d->vir_weeks > 1 ? "s" : ""); if (d->quarantine > 0) T(x + 300, y0 + 262, C_CYN, 12, 1, "Quarantaine : %d sem. restantes", d->quarantine); else if (d->ignore) T(x + 300, y0 + 262, C_RED, 12, 1, "Tu laisses le virus se propager (+20 %%)");
        wrap(x + 30, y0 + 296, 540, C_DIM, 13, 0, "Chaque semaine l'infection progresse : santé, bonheur, notoriété et trésorerie en pâtissent. À 100 %, le monde tombe et la partie est perdue. Gagner une bataille fait reculer l'infection et déclenche une quarantaine ; perdre l'aggrave.", 19, 5);
        if (btn(x + 30, y0 + 410, 260, 50, "COMBATTRE LE VIRUS", C_RED, !med_lvl_on)) med_fight();
        if (btn(x + 310, y0 + 410, 260, 50, d->ignore ? "Tu laisses faire..." : "Laisser le virus se propager", C_PAN2, !d->ignore)) { med_ignore(); say(C_YEL, "Tu laisses le virus se propager."); }
        wrap(x + 30, y0 + 476, 540, C_DIM, 12, 0, "Combattre : un niveau 2D aléatoire, dur mais jamais impossible. Plus l'infection et la virulence sont élevées, plus il y a de zombies et moins tu as de soleils au départ.", 17, 3);
    }
    panel(x + 612, y0, CW - 612, 548, "BILAN");
    T(x + 628, y0 + 46, C_DIM, 12, 0, "Batailles gagnées"); TR(x + CW - 16, y0 + 46, C_GRN, 14, 1, "%d", d->won);
    T(x + 628, y0 + 72, C_DIM, 12, 0, "Batailles perdues"); TR(x + CW - 16, y0 + 72, C_RED, 14, 1, "%d", d->lost);
    T(x + 628, y0 + 98, C_DIM, 12, 0, "Virus éradiqués"); TR(x + CW - 16, y0 + 98, C_YEL, 14, 1, "%d", d->eradicated);
    T(x + 628, y0 + 124, C_DIM, 12, 0, "Virus lâchés"); TR(x + CW - 16, y0 + 124, C_TXT, 14, 1, "%d", d->fails);
    T(x + 628, y0 + 150, C_DIM, 12, 0, "Molécules inédites"); TR(x + CW - 16, y0 + 150, C_MAG, 14, 1, "%d", d->discoveries);
    d_rect(x + 628, y0 + 184, CW - 612 - 32, 1, C_LINE);
    T(x + 628, y0 + 196, C_DIM, 11, 1, "LES RAMZY DU COMBAT");
    for (int i = 0; i < NPL; i++) { int ry = y0 + 220 + i * 52; if (spr_px[SPR_PL0 + i]) img_fit(SPR_PL0 + i, x + 650, ry + 40, 52); T(x + 686, ry + 6, C_TXT, 12, 1, "%s · %d soleils", PD[i].name, PD[i].cost); wrap(x + 686, ry + 22, CW - 612 - 78, C_DIM, 10, 0, PD[i].desc, 12, 2); }
}

/* ---------- Niveau « zombies » ---------- */
#define GX (CX + 46)
#define GY (CY + 104)
static const col LAWN1 = 0x2F7A33u, LAWN2 = 0x35883Au;
static void draw_sun(int cx, int cy, int r, unsigned t) {
    for (int k = 0; k < 8; k++) { float a = 0.7854f * (float)k + (float)(t % 6000) / 955.0f; d_linew(cx + (int)(mcos(a) * (float)r * 0.9f), cy + (int)(msin(a) * (float)r * 0.9f), cx + (int)(mcos(a) * (float)r * 1.35f), cy + (int)(msin(a) * (float)r * 1.35f), 0xFFC83Du, 2); }
    d_oval(cx - r, cy - r, 2 * r, 2 * r, 0xFFC83Du); d_oval(cx - r + 4, cy - r + 4, 2 * r - 8, 2 * r - 8, 0xFFE27Au);
}
static void draw_star(int cx, int cy, int s, col c) { d_linew(cx - s, cy, cx + s, cy, c, 2); d_linew(cx, cy - s, cx, cy + s, c, 2); d_linew(cx - s * 7 / 10, cy - s * 7 / 10, cx + s * 7 / 10, cy + s * 7 / 10, c, 1); d_linew(cx - s * 7 / 10, cy + s * 7 / 10, cx + s * 7 / 10, cy - s * 7 / 10, c, 1); }
static void draw_plant(int type, int cx, int by, int w, int flash, unsigned t, int ghost) {
    (void)ghost; img_fit(flash > 0 ? SPR_PFLASH : SPR_PL0 + type, cx, by, w);
    if (type == 5) for (int k = 0; k < 5; k++) { unsigned ph = (t / 3 + (unsigned)k * 211u) % 900u; if (ph < 520) { int sx = cx - w / 2 + (int)((unsigned)(k * 37 + 11) % (unsigned)w), sy = by - (int)((unsigned)(k * 53 + 7) % (unsigned)(w * 3 / 4)) - 4, s = 2 + (int)(ph < 260 ? ph / 70u : (520 - ph) / 70u); draw_star(sx, sy, s, 0xFFFFFFu); } }
    if (type == 4) { d_rrect(cx - 7, by - w * 3 / 4 - 8, 14, 6, 2, 0x3A3A3Au); d_oval(cx - 3, by - w * 3 / 4 - 13, 6, 6, (t / 80) % 2 ? C_RED : C_YEL); }
}
static void draw_zombie(const LZ *z, unsigned t) {
    int ty = z->type, w = ty == 4 ? 104 : 74, cx = GX + (int)z->x, by = GY + z->row * CELLH + CELLH - 6 + (int)(msin((float)z->anim / 260.0f) * 2.5f);
    int id = z->flash > 0 ? SPR_ZFLASH : ty == 2 ? SPR_ZRED : ty == 4 ? SPR_ZBIG : SPR_Z0; int h = w * spr_h[id] / spr_w[id];
    d_oval(cx - w / 2 + 4, by - 5, w - 8, 10, 0x1E5A22u);
    img_fit(id, cx, by, w);
    if (ty == 1) { for (int k = 0; k < 14; k++) d_rect(cx - 2 - (k * 9) / 14 + 0, by - h - 12 + k, 5 + (k * 9) / 7, 1, 0xE98A2Au); d_rect(cx - 9, by - h + 2, 18, 3, 0xBF6A1Cu); }
    if (ty == 3) { d_rrect(cx - 15, by - h - 7, 30, 18, 4, 0x8E98A6u); d_rrect(cx - 18, by - h + 7, 36, 5, 2, 0x6C7683u); d_rect(cx - 10, by - h - 5, 4, 12, 0xB7C0CCu); }
    if (z->slow > 0) { d_oval(cx - w / 2 + 2, by - 7, w - 4, 14, 0x6CC4FFu); draw_star(cx + w / 3, by - h + 8, 7, 0xBFEAFFu); }
    if (z->hp < ZD[ty].hp) { int bw = 40, f = bw * z->hp / ZD[ty].hp; if (f < 1) f = 1; d_rect(cx - bw / 2, by - h - (ty == 1 || ty == 3 ? 24 : 10), bw, 4, 0x2A1010u); d_rect(cx - bw / 2, by - h - (ty == 1 || ty == 3 ? 24 : 10), f, 4, C_RED); }
}
static void level_backdrop(void) {
    /* Bordures éclairées et bandes de tonte. */
    d_rgrad(GX-9,GY-9,LC*CELLW+18,LR*CELLH+18,10,0x557456u,0x1C3732u);
    for (int r=0;r<LR;r++) {
        d_rect(GX,GY+r*CELLH,LC*CELLW,CELLH,r%2 ? LAWN1 : LAWN2);
        d_rect(GX,GY+r*CELLH,LC*CELLW,2,0x78A85Fu);
    }
    for (int c=1;c<LC;c++) d_rect(GX+c*CELLW,GY,1,LR*CELLH,0x2B6A42u);
}
static void level_draw(void) {
    Lvl *L = &LVL; unsigned t = p_ms();
    d_scene_region(GX-9,GY-9,LC*CELLW+18,LR*CELLH+18,level_backdrop,1);
    /* tondeuses (« dernière chance ») */
    for (int r = 0; r < LR; r++) if (L->mow[r] != 2) { int mxp = GX + (L->mow[r] == 1 ? (int)L->mowx[r] : -44), my_ = GY + r * CELLH + CELLH / 2; d_rrect(mxp - 14, my_ - 10, 34, 22, 4, C_RED); d_rect(mxp - 14, my_ - 14, 12, 6, 0xB0B0B0u); d_oval(mxp - 12, my_ + 8, 10, 10, 0x222222u); d_oval(mxp + 10, my_ + 8, 10, 10, 0x222222u); }
    /* survol */
    int hc = (mx - GX) >= 0 ? (mx - GX) / CELLW : -1, hr = (my - GY) >= 0 ? (my - GY) / CELLH : -1; int on = hc >= 0 && hc < LC && hr >= 0 && hr < LR && !ui_block;
    if (on && (lv_sel >= 0 || lv_shovel)) { d_rframe(GX + hc * CELLW + 2, GY + hr * CELLH + 2, CELLW - 4, CELLH - 4, 6, lv_shovel ? C_RED : C_YEL); if (lv_sel >= 0 && L->c[hr][hc].pl < 0) draw_plant(lv_sel, GX + hc * CELLW + CELLW / 2, GY + hr * CELLH + CELLH - 10, 64, 0, t, 1); }
    /* Group zombie indices by row once per frame; keep original render depth. */
    int head[LR], next[MAXZ];
    for (int r = 0; r < LR; r++) head[r] = -1;
    for (int i = MAXZ - 1; i >= 0; i--) if (L->z[i].used && (unsigned)L->z[i].row < LR) {
        int r = L->z[i].row; next[i] = head[r]; head[r] = i;
    }
    for (int r = 0; r < LR; r++) {
        for (int c = 0; c < LC; c++) { const LCell *k = &L->c[r][c]; if (k->pl < 0) continue; draw_plant(k->pl, GX + c * CELLW + CELLW / 2, GY + r * CELLH + CELLH - 8, 68, k->flash, t, 0);
            if (k->hp < PD[k->pl].hp && k->pl != 4) { int f = 40 * k->hp / PD[k->pl].hp; d_rect(GX + c * CELLW + 24, GY + r * CELLH + 4, 40, 4, 0x102A10u); d_rect(GX + c * CELLW + 24, GY + r * CELLH + 4, f < 1 ? 1 : f, 4, C_GRN); } }
        for (int i = head[r]; i >= 0; i = next[i]) draw_zombie(&L->z[i], t);
    }
    for (int i = 0; i < MAXPR; i++) { const LP *p = &L->p[i]; if (!p->used) continue; int px = GX + (int)p->x, py = GY + p->row * CELLH + 30;
        if (p->kind == 0) { d_oval(px - 6, py - 6, 12, 12, 0xFFE27Au); d_oval(px - 3, py - 3, 5, 5, C_WHT); } else if (p->kind == 1) { d_oval(px - 7, py - 7, 14, 14, 0x8FD8FFu); d_oval(px - 3, py - 3, 6, 6, C_WHT); } else { draw_star(px, py, 9, 0xFFF3A0u); d_oval(px - 3, py - 3, 6, 6, C_WHT); } }
    for (int i = 0; i < MAXFX; i++) { const LFx *f = &L->fx[i]; if (!f->age) continue; int ax = GX + (int)f->x, ay = GY + (int)f->y, a = f->age;
        if (f->kind == 3) { int r = a / 2 + 10; d_oval(ax - r, ay - r, 2 * r, 2 * r, a < 300 ? 0xFF8A1Eu : 0x6A3A20u); if (a < 300) d_oval(ax - r / 2, ay - r / 2, r, r, 0xFFE27Au); }
        else if (f->kind == 1) { int r = a / 20 + 6; d_oval(ax - r, ay - r + 0, 2 * r, 2 * r, 0x2D6A31u); }
        else if (f->kind == 2) { if (a < 300) draw_star(ax, ay, 8 + a / 40, 0xFFF3A0u); }
        else if (a < 140) draw_star(ax, ay, 4, 0xFFF3A0u); }
    for (int i = 0; i < MAXSUN; i++) { const LSun *s = &L->su[i]; if (!s->used) continue; if (s->age > 7000 && (t / 150) % 2) continue; draw_sun(GX + (int)s->x, GY + (int)s->y, 14, t); TC(GX + (int)s->x, GY + (int)s->y - 8, 0x7A4A00u, 11, 1, "%d", s->val); }
    /* HUD : soleils, cartes, pelle */
    panel(CX, CY, 112, 94, 0); draw_sun(CX + 56, CY + 30, 15, t); TC(CX + 56, CY + 56, C_YEL, 22, 1, "%d", L->sun); TC(CX + 56, CY + 78, C_DIM, 10, 0, "soleils");
    for (int i = 0; i < NPL; i++) {
        int cx = CX + 120 + i * 118, ok = L->sun >= PD[i].cost && L->cd[i] <= 0, hv = hit(cx, CY, 112, 94);
        d_rrect(cx, CY, 112, 94, 8, lv_sel == i ? 0x3A4A66u : hv ? 0x2A3446u : 0x1D2531u); d_rframe(cx, CY, 112, 94, 8, lv_sel == i ? C_YEL : 0x2B3546u);
        img_fit(SPR_PL0 + i, cx + 56, CY + 56, 66); TC(cx + 56, CY + 58, C_TXT, 10, 1, "%s", PD[i].name); TC(cx + 56, CY + 74, ok ? C_YEL : C_DIM, 12, 1, "%d", PD[i].cost);
        if (!ok) d_dim(cx, CY, 112, 94, 120);
        if (L->cd[i] > 0) { int hh = 94 * L->cd[i] / PD[i].cd; d_dim(cx, CY, 112, hh, 90); }
        if (clicked(cx, CY, 112, 94, PD[i].name)) { lv_sel = lv_sel == i ? -1 : i; lv_shovel = 0; }
    }
    { int sx = CX + 120 + 6 * 118; d_rrect(sx, CY, CW - (sx - CX), 94, 8, lv_shovel ? 0x4A2A2Au : 0x1D2531u); d_rframe(sx, CY, CW - (sx - CX), 94, 8, lv_shovel ? C_RED : 0x2B3546u); TC(sx + (CW - (sx - CX)) / 2, CY + 28, C_TXT, 12, 1, "PELLE"); TC(sx + (CW - (sx - CX)) / 2, CY + 50, C_DIM, 10, 0, "retire une plante"); if (clicked(sx, CY, CW - (sx - CX), 94, "Pelle")) { lv_shovel = !lv_shovel; lv_sel = -1; } }
    /* progression */
    { int px = GX, pw = LC * CELLW, py = GY + LR * CELLH + 14; d_rrect(px, py, pw, 12, 6, 0x0D1117u);
      int f = pw * (L->ms > L->dur ? L->dur : L->ms) / L->dur; if (f > 0) d_rrect(px, py, f < 12 ? 12 : f, 12, 6, L->state == 2 ? C_RED : C_GRN);
      for (int w = 0; w < L->nwave; w++) { int fx = px + pw * L->wavet[w] / L->dur; if (fx > px + pw - 4) fx = px + pw - 4; d_rect(fx, py - 4, 2, 20, w == L->nwave - 1 ? C_RED : C_YEL); }
      T(px, py + 18, C_DIM, 11, 0, "Zombies vaincus : %d / %d   ·   vagues marquées en jaune, grande vague finale en rouge", L->killed, L->total); }
    /* clics */
    if (!L->state && !med_pause) {
        if (m_press) { float fx = (float)(mx - GX), fy = (float)(my - GY); if (lvl_click_sun(L, fx, fy)) { m_click = 0; m_press = 0; } }
        if (m_click && on) { if (lv_shovel) { if (lvl_dig(L, hr, hc)) { m_click = 0; snd(SN_PLOP, 2); } } else if (lv_sel >= 0) { if (lvl_place(L, lv_sel, hr, hc)) { lv_sel = -1; m_click = 0; snd(SN_PLOP, 2); } else if (L->c[hr][hc].pl < 0) say(C_YEL, L->sun < PD[lv_sel].cost ? "Pas assez de soleils." : "Cette carte se recharge encore."); } }
        if (m_rclick) { lv_sel = -1; lv_shovel = 0; }
        if (k_esc) { lv_sel = -1; lv_shovel = 0; }
    }
    /* boutons */
    { int by = GY + LR * CELLH + 8; (void)by;
      if (!L->state) { if (btn(CX + CW - 250, GY + LR * CELLH + 12, 110, 26, med_pause ? "Reprendre" : "Pause", C_PAN2, 1)) { med_pause = !med_pause; } if (btn(CX + CW - 132, GY + LR * CELLH + 12, 122, 26, "Abandonner", C_RED, 1)) { L->state = 2; } } }
    if (med_pause && !L->state) { d_dim(GX, GY, LC * CELLW, LR * CELLH, 150); TC(GX + LC * CELLW / 2, GY + LR * CELLH / 2 - 18, C_WHT, 34, 1, "PAUSE"); }
    /* fin de niveau */
    if (L->state) {
        int w = 520, h = 250, x = GX + (LC * CELLW - w) / 2, y = GY + (LR * CELLH - h) / 2; d_dim(GX - 8, GY - 8, LC * CELLW + 16, LR * CELLH + 16, 150);
        d_shadow(x, y, w, h, 12); d_rgrad(x, y, w, h, 12, 0x212A38u, 0x181F2Au); d_rframe(x, y, w, h, 12, L->state == 1 ? C_GRN : C_RED);
        TC(x + w / 2, y + 22, L->state == 1 ? C_GRN : C_RED, 30, 1, L->state == 1 ? "VICTOIRE !" : "LES ZOMBIES ONT GAGNÉ");
        if (L->state == 1) wrap(x + 30, y + 80, w - 60, C_TXT, 14, 0, "Les zombies sont repoussés : l'infection recule de 30 à 55 points, une quarantaine de 6 semaines commence et le labo touche 2 000 € de subvention.", 20, 4);
        else wrap(x + 30, y + 80, w - 60, C_TXT, 14, 0, "Les zombies ont envahi le labo : l'infection grimpe de 15 points. Tu peux retenter le combat à tout moment depuis l'onglet Épidémie.", 20, 4);
        if (btn(x + w / 2 - 110, y + h - 70, 220, 44, "CONTINUER", L->state == 1 ? C_GRN : C_ACC, 1) || k_enter) {
            if (!med_end_done) { med_end_done = 1; int win = L->state == 1; med_level_result(win); say(win ? C_GRN : C_RED, win ? "Victoire contre les zombies !" : "Défaite : l'infection progresse."); }
            med_lvl_on = 0; med_tab = 2; p_timer(100); m_click = 0; if (g.over) scr = SC_OVER;
        }
    }
}
static int med_timer(void) {   /* interrogation 300 Hz ; physique à pas fixe de 8 ms (~125 Hz) */
    static unsigned last, remain;
    unsigned now = p_ms(), dt = last ? now - last : 0; last = now;
    if (!med_lvl_on || scr != SC_GAME || page != PG_MED || modal != MD_NONE || med_pause || LVL.state) {
        remain = 0; return 0;
    }
    if (dt > 120) dt = 120;   /* fenêtre déplacée / jeu temporairement bloqué */
    remain += dt;
    int stepped = 0;
    while (remain >= 8 && !LVL.state) { lvl_step(&LVL, 8); remain -= 8; stepped = 1; }
    return stepped;
}
static void page_med(void) {
    int x = CX, y = CY; med_init(); spr_init();
    if (!med_t0) med_t0 = p_ms();
    if (med_lvl_on) { level_draw(); return; }
    tabs_bar(x, y, 3, MEDTABS, &med_tab);
    if (g.med.vir) { d_oval(x + 2 * 158 + 134, y + 5, 12, 12, C_RED); d_oval(x + 2 * 158 + 137, y + 8, 6, 6, 0xFF9A9Au); }
    switch (med_tab) { case 0: lab_tab(x, y + 44); break; case 1: cat_tab(x, y + 44); break; default: epi_tab(x, y + 44); break; }
}
static void modal_virus(void) {
    spr_init(); Med *d = &g.med; int w = 640, h = 420, x, y; modal_box(w, h, "VIRUS ÉCHAPPÉ DU LABO !", &x, &y);
    d_rrect_a(x + 20, y + 60, w - 40, 130, 10, 0x6A1A1Cu, 120);
    img_fit(SPR_Z0, x + 110, y + 180, 150);
    T(x + 200, y + 72, C_RED, 18, 1, "Souche %s", d->vir_formula);
    T(x + 200, y + 100, C_TXT, 13, 0, "Virulence : %d / 5", d->strength); T(x + 200, y + 122, C_TXT, 13, 0, "Population déjà contaminée : %d %%", d->inf10 / 10);
    wrap(x + 200, y + 146, w - 230, C_DIM, 12, 0, "Cette molécule n'existe pas et n'est pas stable : elle a muté en virus. Les infectés se transforment en zombies.", 16, 3);
    wrap(x + 20, y + 206, w - 40, C_TXT, 14, 0, "Que fais-tu ? Combattre lance un niveau 2D : défends le labo avec les Ramzy. Laisser faire, c'est un risque énorme : l'infection s'accélère de 20 % chaque semaine, jusqu'à la fin du monde.", 20, 4);
    if (btn(x + 20, y + h - 110, 280, 54, "COMBATTRE LE VIRUS", C_RED, 1)) { m_click = 0; med_fight(); }
    if (btn(x + w - 300, y + h - 110, 280, 54, "Laisser le virus se propager", C_PAN2, 1)) { m_click = 0; med_ignore(); modal = MD_NONE; say(C_YEL, "Tu laisses le virus se propager..."); }
    T(x + 20, y + h - 40, C_DIM, 11, 0, "Tu pourras toujours changer d'avis depuis Bonus > Médecine > Épidémie.");
}
