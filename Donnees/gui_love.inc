/* gui_love.inc - interface : « Mes proches » (famille) et dating sim clicker du dossier Bonus. */

static int kin_edit, kin_leave_confirm; static char kin_in[28];
static int love_filter, love_pg, love_shop, love_confirm, love_div;

static const char *numf(long long v) {   /* 1 234 567 · 12,3 M · 4,5 Md */
    static char b[6][32]; static int k; char *o = b[k++ % 6];
    if (v >= 1000000000LL) { sf(o, 32, "%d,%d Md", (int)(v / 1000000000LL), (int)(v / 100000000LL % 10)); return o; }
    if (v >= 10000000LL) { sf(o, 32, "%d,%d M", (int)(v / 1000000LL), (int)(v / 100000LL % 10)); return o; }
    { char t[32]; int n = 0, c = 0; unsigned long long u = (unsigned long long)(v < 0 ? 0 : v); do { if (c && c % 3 == 0) t[n++] = ' '; t[n++] = (char)('0' + (int)(u % 10)); u /= 10; c++; } while (u);
      int m = 0; while (n) o[m++] = t[--n]; o[m] = 0; }
    return o;
}
static const char *cps_s(long long m) { static char b[4][32]; static int k; char *o = b[k++ & 3]; sf(o, 32, "%s,%d", numf(m / 1000), (int)(m % 1000 / 100)); return o; }

/* ---------- Famille : « Mes proches » ---------- */
static void fam_tab_proches(int x, int y) {
    Kin *w = &LV.k[0];
    panel(x, y, CW, 84, "SITUATION FAMILIALE");
    T(x + 14, y + 46, C_DIM, 12, 0, "Bonheur familial"); bar(x + 130, y + 49, 200, 12, g.family); T(x + 340, y + 44, vcol(g.family), 15, 1, "%d", (int)g.family);
    T(x + 380, y + 46, C_DIM, 12, 0, "Moyenne des proches"); T(x + 520, y + 44, vcol((float)kin_avg()), 15, 1, "%d", kin_avg());
    if (w->used) {
        if (LV.wlow > 0) T(x + 580, y + 45, C_RED, 13, 1, "%s va partir !", w->name);
        else if (w->rel < 35) T(x + 580, y + 45, C_YEL, 13, 1, "%s s'éloigne : prends soin de la relation.", w->name);
        else T(x + 580, y + 45, C_DIM, 12, 0, "Relation très basse avec ton / ta conjoint(e) = rupture.");
    } else T(x + 580, y + 45, C_MAG, 13, 1, "Tu es seul(e). Rencontre quelqu'un dans Bonus > Dating Sim.");
    TF(x + 14, y + 65, CW - 28, C_DIM, 11, 0, "Noms génériques : renomme tes proches comme tu veux. Aucune vraie personne privée n'est représentée dans le jeu.");
    for (int i = 0; i < NKIN; i++) {
        Kin *k = &LV.k[i]; int cx = x + (i % 2) * 486, cy = y + 96 + (i / 2) * 150;
        panel(cx, cy, 482, 142, 0);
        d_oval(cx + 12, cy + 10, 40, 40, shade(i == 0 ? C_MAG : i < 3 ? C_ACC : C_CYN, -60 + i * 6));
        if (!k->used) {
            T(cx + 62, cy + 10, C_DIM, 15, 1, "%s", KROLE[i]);
            T(cx + 62, cy + 32, C_DIM, 12, 0, i == 0 ? "Personne pour l'instant." : "Absent(e).");
            if (i == 0) wrap(cx + 14, cy + 66, 450, C_DIM, 12, 0, "Tu peux rencontrer quelqu'un grâce au dating sim (dossier Bonus), puis l'épouser : il / elle prendra cette place.", 17, 3);
            continue;
        }
        TC(cx + 32, cy + 20, C_WHT, 15, 1, "%c", k->name[0] == (char)0xC3 ? 'E' : k->name[0]);
        TF(cx + 62, cy + 8, 250, C_TXT, 15, 1, "%s", k->name); T(cx + 62, cy + 28, C_DIM, 12, 0, "%s", KROLE[i]);
        if (i == 0 && LV.spouse[0]) pill(cx + 200, cy + 28, "MARIÉ(E)", C_MAG);
        if (i == 0 && LV.wlow > 0) pill(cx + 300, cy + 8, "ULTIMATUM", C_RED); else if (i == 0 && k->rel < 35) pill(cx + 300, cy + 8, "S'ÉLOIGNE", C_YEL);
        T(cx + 336, cy + 30, C_DIM, 11, 1, "RELATION"); bar(cx + 336, cy + 48, 94, 8, (float)k->rel); TR(cx + 470, cy + 44, vcol((float)k->rel), 14, 1, "%d", k->rel);
        if (kin_edit == i + 1) {
            T(cx + 14, cy + 62, C_DIM, 11, 1, "NOUVEAU NOM");
            field(cx + 14, cy + 78, 300, kin_in, 28, k->name);
            if (btn(cx + 324, cy + 80, 70, 30, "Valider", C_GRN, kin_in[0] != 0) || (k_enter && kin_in[0])) { scpy(k->name, kin_in, 28); if (i == 0 && LV.spouse[0]) {} kin_edit = 0; say(C_GRN, "Renommé(e) : %s.", k->name); }
            if (btn(cx + 400, cy + 80, 70, 30, "Annuler", C_PAN2, 1) || k_esc) kin_edit = 0;
            continue;
        }
        if (btn(cx + 14, cy + 70, 138, 28, k->seen ? "Déjà vu(e)" : "Passer du temps", C_ACC, !k->seen)) { kin_time(i); say(bz_ok ? C_GRN : C_YEL, "%s", bz_msg); }
        if (btn(cx + 160, cy + 70, 150, 28, "Cadeau (80 €)", C_PAN2, g.cash >= 80)) { kin_gift(i); say(bz_ok ? C_GRN : C_YEL, "%s", bz_msg); }
        if (btn(cx + 318, cy + 70, 150, 28, "Sortie (180 €)", C_PAN2, g.cash >= 180)) { kin_trip(i); say(bz_ok ? C_GRN : C_YEL, "%s", bz_msg); }
        if (btn(cx + 14, cy + 106, 110, 26, "Renommer", C_PAN2, 1)) { kin_edit = i + 1; kin_in[0] = 0; }
        if (i == 0) {
            if (kin_leave_confirm) {
                if (btn(cx + 134, cy + 106, 178, 26, "Confirmer : -50 bonheur", C_RED, 1)) {
                    love_quit_spouse(); say(C_YEL, "%s", bz_msg); kin_leave_confirm = 0;
                }
                if (btn(cx + 322, cy + 106, 94, 26, "Annuler", C_PAN2, 1)) kin_leave_confirm = 0;
            } else if (btn(cx + 134, cy + 106, 178, 26, "Quitter mon conjoint", C_RED, 1)) kin_leave_confirm = 1;
        } else TF(cx + 134, cy + 111, 330, C_DIM, 11, 0, "Temps et attentions entretiennent la relation.");
    }
}

/* ---------- Dating sim : dessin du cœur ---------- */
static void draw_heart(int cx, int cy, int s, col c) {
    d_oval(cx - s, cy - s * 9 / 10, s + 1, s + 1, c); d_oval(cx, cy - s * 9 / 10, s + 1, s + 1, c);
    int top = cy - s * 4 / 10, n = s * 14 / 10;
    d_tri(cx - s, top, cx + s, top, cx, top + n, c);
}

static int love_timer(void) {   /* cadence adaptée : zombies 60Hz, dating 30Hz, autres 10Hz */
    static unsigned lastsave;
    static int last_interval = 100;
    int game_active = scr == SC_GAME && modal == MD_NONE;
    int want_interval = game_active && med_lvl_on && page == PG_MED ? 16 :
                        game_active && page == PG_LOVE ? 33 : 100;
    unsigned now = p_ms();
    if (want_interval != last_interval) { p_timer(want_interval); last_interval = want_interval; }
    if (!lastsave) lastsave = now;
    { int dl = pg_tick(now); if (dl && modal == MD_PHONE) snd(SN_POP, 2); if (scr == SC_GAME && modal == MD_PHONE && (dl || pg_busy())) return 1; }   /* RAMZY IA écrit… */
    if (scr == SC_GAME && modal == MD_DEBATE) return 1;   /* débat en direct : chrono et PV animés */
    love_tick(now);
    if (med_lvl_on) { int r = med_timer(); if (r) return 1; }
    if (scr == SC_GAME && LV.init && now - lastsave > 60000u) { lastsave = now; save_game(); }
    if (scr==SC_GAME && page==PG_LOVE && modal==MD_NONE) {
        static long long last_charm=-1;
        static unsigned last_draw;
        static int was_animating;
        if (now-last_draw<32u) return 0;
        int animating=0;
        for (int i=0;i<NFLOAT;i++) animating|=dfl[i].age!=0;
        long long charm=love_charm();
        int redraw=animating || was_animating || charm!=last_charm;
        last_draw=now;
        last_charm=charm;
        was_animating=animating;
        return redraw;
    }
    return 0;
}

static const char *FILT[5] = {"Tous", "Proches", "Célébrités", "Espoirs", "Couples"};
static void page_love(void) {
    int x = CX, y = CY; long long charm = love_charm(), cps = love_cps_m();
    if (!LV.init) love_init();
    { static int pool_week = -1, pool_signed = -1, pool_ents = -1, pool_year = -1;
      if (pool_week != g.week || pool_signed != g.biz.signed_n || pool_ents != LV.nent || pool_year != g.biz.year || ndp == 0) {
          dp_build(); pool_week = g.week; pool_signed = g.biz.signed_n; pool_ents = LV.nent; pool_year = g.biz.year;
      }
    }
    /* ----- Charme : gros bouton ----- */
    panel(x, y, 340, 232, "CHARME");
    T(x + 14, y + 38, C_YEL, 26, 1, "%s", numf(charm));
    T(x + 14, y + 72, C_DIM, 12, 0, "+%s / seconde  ·  +%s par clic", cps_s(cps), numf(love_click_pow()));
    { int hx = x + 170, hy = y + 150, s = hit(hx - 60, hy - 50, 120, 110) ? 50 : 46;
      d_rgrad(hx-74,hy-54,148,112,56,0x502B4Cu,0x28223Cu);
      d_oval(hx-52,hy+42,104,11,0x241B31u);
      draw_heart(hx, hy, s, hit(hx - 60, hy - 50, 120, 110) ? 0xFF6B7Cu : C_RED);
      d_oval(hx - s * 7 / 10, hy - s * 7 / 10, s / 3, s / 4, 0xFFB3BCu);
      if (clicked(hx - 60, hy - 50, 120, 110, "Cœur")) { love_click(mx, my); snd(SN_HEART, 2); }
      for (int i = 0; i < NFLOAT; i++) if (dfl[i].age) T(dfl[i].x - 8, dfl[i].y - 10 - dfl[i].age / 12, C_YEL, 16, 1, "+%s", numf(dfl[i].v)); }
    T(x + 14, y + 208, C_DIM, 11, 0, "Mariages : %d  ·  clics : %d  ·  charme cumulé : %s", LV.nwed, LV.clicks, numf(LV.total_m / 1000));
    /* ----- Boutique ----- */
    panel(x, y + 244, 340, 348, "BOUTIQUE DU SÉDUCTEUR");
    if (btn(x + 14, y + 244 + 38, 150, 24, "Générateurs", love_shop == 0 ? C_ACC : C_PAN2, 1)) love_shop = 0;
    if (btn(x + 176, y + 244 + 38, 150, 24, "Améliorations", love_shop == 1 ? C_ACC : C_PAN2, 1)) love_shop = 1;
    int n = love_shop ? NUPG : NGEN;
    for (int i = 0; i < n; i++) {
        int ry = y + 244 + 68 + i * 33; long long c = love_shop ? UPG[i].cost : gen_cost(i); int owned = love_shop ? LV.upg[i] : LV.gen[i], ok = !(love_shop && owned) && charm >= c;
        d_rrect(x + 10, ry, 320, 31, 6, ok ? 0x23303Eu : 0x1A212Cu);
        if (hit(x + 10, ry, 320, 31)) d_rframe(x + 10, ry, 320, 31, 6, ok ? C_GRN : C_LINE);
        TF(x + 18, ry + 2, 190, C_TXT, 12, 1, "%s", love_shop ? UPG[i].n : GEN[i].n); T(x + 18, ry + 17, C_DIM, 10, 0, "%s", love_shop ? UPG[i].d : GEN[i].d);
        if (love_shop && owned) TR(x + 322, ry + 8, C_GRN, 12, 1, "Acquis");
        else { TR(x + 322, ry + 2, ok ? C_GRN : C_RED, 12, 1, "%s", numf(c)); if (!love_shop) TR(x + 322, ry + 17, C_DIM, 10, 0, "possédé : %d", owned); }
        if (clicked(x + 10, ry, 320, 31, love_shop ? UPG[i].n : GEN[i].n)) { if (love_shop) love_buy_upg(i); else love_buy_gen(i); say(bz_ok ? C_GRN : C_YEL, "%s", bz_msg); }
    }
    /* ----- Élu(e) du cœur ----- */
    int x2 = x + 352, w2 = 616; int ti = LV.target[0] ? dp_find(LV.target) : -1;
    panel(x2, y, w2, 232, "ÉLU(E) DE TON CŒUR");
    if (ti < 0) {
        T(x2 + 16, y + 52, C_TXT, 16, 1, "Choisis quelqu'un dans le carnet ci-dessous.");
        wrap(x2 + 16, y + 82, w2 - 32, C_DIM, 13, 0, "Gagne du charme en cliquant sur le cœur, puis utilise-le pour séduire : présente-toi, offre des compliments, des fleurs, des surprises, passe les étapes... jusqu'au mariage. Tous les personnages du jeu sont dans le carnet (les responsables politiques en sont exclus).", 19, 6);
    } else {
        DP *d = &dpool[ti]; DEnt *e = ent_find(d->name); int st = e ? e->stage : 0, af = e ? e->aff : 0; int wed = st >= 6;
        TF(x2 + 16, y + 38, 400, C_TXT, 20, 1, "%s", d->name); TF(x2 + 16, y + 64, 420, C_DIM, 12, 0, "%s · %d ans", d->job, d->age);
        { int px = x2 + 16; px += pill(px, y + 88, STG[st], st >= 4 ? C_MAG : st >= 2 ? C_GRN : C_CYN);
          if (d->src <= 1) pill(px, y + 88, d->src == 1 ? "TON ÉCURIE" : "CONTACT", C_YEL); }
        TR(x2 + w2 - 16, y + 42, C_DIM, 12, 0, "difficulté : prix ×%d,%d", dp_diff(d) / 100, dp_diff(d) % 100 / 10);
        T(x2 + 16, y + 118, C_DIM, 11, 1, "AFFECTION"); bar(x2 + 100, y + 121, 360, 10, (float)af); T(x2 + 472, y + 116, C_TXT, 14, 1, "%d / 100", af);
        for (int k = 0; k < 3; k++) {
            char lab[64]; long long c = dp_cost(d, GCOST[k]); sf(lab, 64, "%s · %s", GIFTN[k], numf(c));
            if (btn(x2 + 16 + k * 198, y + 142, 190, 28, lab, C_PAN2, !wed && st >= 1 && charm >= c && af < 100)) { love_gift(d, k); say(bz_ok ? C_GRN : C_YEL, "%s", bz_msg); }
        }
        if (wed) {
            T(x2 + 16, y + 186, C_MAG, 15, 1, "Marié(e) avec toi !");
            if (love_div) {
                T(x2 + 200, y + 176, C_YEL, 11, 1, "Quitter le conjoint : bonheur -50. Sûr(e) ?");
                if (btn(x2 + 200, y + 194, 150, 28, "Oui, divorcer", C_RED, 1)) { love_divorce(); say(bz_ok ? C_YEL : C_RED, "%s", bz_msg); love_div = 0; }
                if (btn(x2 + 360, y + 194, 100, 28, "Non", C_PAN2, 1) || k_esc) love_div = 0;
            } else if (btn(x2 + 200, y + 184, 150, 30, "Divorcer", C_RED, 1)) love_div = 1;
        } else {
            char lab[96]; long long c = dp_cost(d, SCOST[st]); int need = SNEED[st];
            int conflict = st == 5 && LV.k[0].used && !seq(LV.k[0].name, d->name);
            if (love_confirm && conflict) {
                T(x2 + 16, y + 176, C_YEL, 12, 1, "%s te quittera (partage des biens −30 %%, famille −30, bonheur −20). Épouser quand même ?", LV.k[0].name);
                if (btn(x2 + 16, y + 194, 260, 30, "Oui, divorcer et épouser", C_RED, charm >= c)) { love_step(d, 1); say(bz_ok ? C_GRN : C_YEL, "%s", bz_msg); love_confirm = 0; }
                if (btn(x2 + 286, y + 194, 110, 30, "Non", C_PAN2, 1) || k_esc) love_confirm = 0;
            } else {
                sf(lab, 96, "%s · %s", STA[st], numf(c));
                if (btn(x2 + 16, y + 180, 330, 36, lab, st == 5 ? C_MAG : C_GRN, af >= need && charm >= c)) {
                    if (conflict) love_confirm = 1; else { love_step(d, 0); say(bz_ok ? C_GRN : C_YEL, "%s", bz_msg); }
                }
                if (af < need) T(x2 + 358, y + 189, C_DIM, 12, 0, "Affection %d requise", need); else if (charm < c) T(x2 + 358, y + 189, C_DIM, 12, 0, "Il manque du charme");
            }
        }
    }
    /* ----- Carnet de séduction ----- */
    panel(x2, y + 244, w2, 348, 0);
    { int fx = x2 + 12; for (int f = 0; f < 5; f++) { if (btn(fx, y + 252, 110, 26, FILT[f], love_filter == f ? C_ACC : C_PAN2, 1)) { love_filter = f; love_pg = 0; } fx += 116; } }
    int idx[DPMAX], m = 0;
    for (int i = 0; i < ndp; i++) {
        const DP *d = &dpool[i];
        /* On ne consulte les 192 fiches de relations que pour l'onglet Couples.
         * Les autres filtres sont purement statiques et s'affichent à 30 Hz. */
        if (love_filter == 1 && d->src > 1) continue;
        if (love_filter == 2 && d->src != 2) continue;
        if (love_filter == 3 && d->src != 3) continue;
        if (love_filter == 4 && dp_stage(d) < 4) continue;
        idx[m++] = i;
    }
    int per = 6, pages = (m + per - 1) / per; if (pages < 1) pages = 1; if (love_pg >= pages) love_pg = pages - 1;
    for (int r = 0; r < per && love_pg * per + r < m; r++) {
        const DP *d = &dpool[idx[love_pg * per + r]]; int st = dp_stage(d), af = dp_aff(d), ry = y + 284 + r * 42;
        int cur = ti >= 0 && seq(d->name, LV.target);
        d_rrect(x2 + 10, ry, w2 - 20, 38, 7, cur ? 0x2A3A52u : r % 2 ? 0x1A212Cu : 0x1F2733u); if (cur) d_rframe(x2 + 10, ry, w2 - 20, 38, 7, C_ACC);
        else if (hit(x2 + 10, ry, w2 - 20, 38)) d_rframe(x2 + 10, ry, w2 - 20, 38, 7, C_LINE);
        TF(x2 + 20, ry + 3, 250, C_TXT, 13, 1, "%s", d->name); TF(x2 + 20, ry + 21, 300, C_DIM, 11, 0, "%s", d->job);
        pill(x2 + 330, ry + 9, STG[st], st >= 4 ? C_MAG : st >= 2 ? C_GRN : C_DIM);
        bar(x2 + 470, ry + 14, 90, 8, (float)af); TR(x2 + w2 - 18, ry + 10, C_DIM, 12, 0, "%d", af);
        if (clicked(x2 + 10, ry, w2 - 20, 38, "loverow")) { scpy(LV.target, d->name, 28); love_confirm = 0; love_div = 0; }
    }
    if (!m) T(x2 + 20, y + 244 + 60, C_DIM, 13, 0, "Personne dans cette catégorie pour l'instant.");
    if (btn(x2 + 12, y + 546, 120, 28, "« Précédent", C_PAN2, love_pg > 0)) love_pg--;
    if (btn(x2 + 140, y + 546, 120, 28, "Suivant »", C_PAN2, love_pg < pages - 1)) love_pg++;
    T(x2 + 272, y + 551, C_DIM, 12, 0, "Page %d / %d · %d personnage(s)", love_pg + 1, pages, m);
}
