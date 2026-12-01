/* gui_debate.inc - écran du débat télévisé : barres de PV façon Mortal Kombat, scène, chat, résultat. */

static void deb_quick(int kind, char *out) {   /* phrases toutes prêtes (à modifier ou envoyer) */
    int d = DBT.theme >= 0 ? DBT.theme : 0; int cost = prog_cost();
    switch (kind) {
    case 0: sf(out, 200, "Sur %s, vous proposez : %s. C'est irréaliste et les Français n'en veulent pas.", deb_domlc(d), deb_lc(deb_mo(d))); break;
    case 1: sf(out, 200, "Sur %s, je propose : %s. C'est concret, c'est chiffré.", deb_domlc(d), deb_lc(deb_mp(d))); break;
    case 2: if (cost >= 0) sf(out, 200, "Mon programme est chiffré à %d milliards d'euros par an. Et vous, vos chiffres sur %s ?", cost, deb_domlc(d));
            else sf(out, 200, "Mon programme dégage %d milliards d'économies par an. Et vous, vos chiffres sur %s ?", -cost, deb_domlc(d)); break;
    default: sf(out, 200, "Les Français attendent des réponses concrètes sur %s : pour leur famille, leur avenir, leur dignité.", deb_domlc(d)); break;
    }
}
static void deb_field(int x, int y, int w) {
    d_rrect(x, y, w, 38, 8, 0x0D1117u); d_rframe(x, y, w, 38, 8, C_ACC);
    char b[220]; scpy(b, DBT.input, 200);
    if (!b[0]) { T(x + 12, y + 10, C_DIM, 14, 0, "Écris ton argument et appuie sur Entrée…"); }
    else { char t[230]; sf(t, 230, "%s%s", b, (DBT.now / 450u) & 1u ? "|" : " ");
           while (d_tw(t, 14, 0) > w - 24) { int n = 0; const char *q = t; while (*q) { q++; n++; } /* retire le début tant que ça dépasse */
               int k = 1; while ((((unsigned char)t[k]) & 0xC0) == 0x80) k++; for (int i = 0; ; i++) { t[i] = t[i + k]; if (!t[i + k - 0] && !t[i]) break; if (!t[i]) break; } (void)n; }
           T(x + 12, y + 10, C_TXT, 14, 0, "%s", t); }
    tbuf_next = DBT.input; tcap_next = 200;
}
static void deb_bar(int x, int w, int who, float hp, float lag, col pc) {   /* barre de PV : ancrée au bord extérieur, le rouge « récent » côté centre */
    int y = 20, h = 28; float lowp = hp < 25.0f && ((DBT.now / 220u) & 1u);
    d_rrect(x - 4, y - 4, w + 8, h + 8, 6, 0x05070Au); d_rframe(x - 4, y - 4, w + 8, h + 8, 6, 0xB8902Au);
    d_rect(x, y, w, h, 0x2A0C0Cu);
    int wh = (int)((float)w * hp / 100.0f), wl = (int)((float)w * lag / 100.0f);
    if (wl > w) wl = w; if (wh > w) wh = w;
    if (wl > wh) { if (who == 0) d_rect(x + wh, y, wl - wh, h, 0xE23A2Eu); else d_rect(x + w - wl, y, wl - wh, h, 0xE23A2Eu); }
    if (wh > 0) { col c1 = lowp ? 0xFF5A4Au : 0xFFE45Cu, c2 = lowp ? 0xB01E14u : 0xE08A00u; int bx = who == 0 ? x : x + w - wh; d_rgrad(bx, y, wh, h, 0, c1, c2); d_rect(bx, y + 3, wh, 3, shade(c1, 40)); }
    for (int i = 1; i < 10; i++) d_rect(x + w * i / 10, y, 1, h, 0x1A1208u);
    d_rect(x, y + h - 2, w, 2, shade(pc, -20));
}
static void deb_fighter(int cx, int who, col body, col skin, int sx, int sy) {
    unsigned now = DBT.now, dt = now - DBT.knock_t[who], df = now - DBT.flash_t[who]; int kb = 0;
    if (DBT.knock_t[who] && dt < 350u) kb = (int)((350u - dt) * 0.07f) * (who ? 1 : -1);
    int bob = (int)(au_sin((float)(now % 2600u) / 2600.0f + 0.3f * (float)who) * 3.0f), x = cx + kb + sx, y = 150 + bob + sy;
    d_oval(x - 52, 270, 104, 18, 0x0A0D14u);
    d_rrect(x - 46, y + 58, 92, 80, 30, body); d_rrect(x - 7, y + 62, 14, 46, 5, 0xE8ECF2u); d_rrect(x - 30, y + 58, 60, 10, 5, shade(body, 40));
    d_oval(x - 24, y, 48, 58, skin); d_rrect(x - 27, y - 4, 54, 22, 11, shade(body, -70));
    if (DBT.knock_t[who] && dt < 350u) { d_line(x - 14, y + 26, x - 6, y + 32, 0x101010u); d_line(x - 14, y + 32, x - 6, y + 26, 0x101010u); d_line(x + 6, y + 26, x + 14, y + 32, 0x101010u); d_line(x + 6, y + 32, x + 14, y + 26, 0x101010u); }
    else { d_rrect(x - 14, y + 27, 7, 5, 2, 0x101010u); d_rrect(x + 7, y + 27, 7, 5, 2, 0x101010u); }
    d_rrect(x - 8, y + 42, 16, 4, 2, 0x7A3B3Bu);
    if (DBT.flash_t[who] && df < 220u) d_rrect_a(x - 48, y - 4, 96, 144, 28, 0xFFFFFFu, 170 - (int)df * 3 / 4);
    d_rgrad(cx - 84, 252, 168, 52, 8, 0x2C364Au, 0x161C28u); d_rframe(cx - 84, 252, 168, 52, 8, 0x3E4C66u); d_rrect(cx - 70, 262, 140, 6, 3, body);
}
static void deb_chat(int x, int y, int w, int h) {
    int yb = y + h, bw = 760;
    if (DBT.pend && DBT.stage == DS_LIVE) {
        yb -= 34; if (yb >= y) { int bx = x + w - bw; d_rrect(bx + bw - 90, yb, 90, 28, 12, 0x2A2030u); d_rframe(bx + bw - 90, yb, 90, 28, 12, shade(PARTY[DBT.opp].color, -40));
            for (int i = 0; i < 3; i++) { int up = (int)(((DBT.now / 180u) + (unsigned)i) % 3u == 0u ? 3 : 0); d_oval(bx + bw - 70 + i * 18, yb + 10 - up, 8, 8, C_DIM); } }
        yb -= 4;
    }
    for (int i = DBT.nlog - 1; i >= 0; i--) {
        DLine *l = &DBT.log[i];
        if (l->who == 2) { yb -= 24; if (yb < y) break; TC(x + w / 2, yb + 3, C_DIM, 12, 1, "%s", l->t); continue; }
        int lines = wrap(0, 0, bw - 28, 0, 13, 0, l->t, 17, 0); if (lines > 4) lines = 4; if (lines < 1) lines = 1;
        int bh = 26 + lines * 17 + 4; yb -= bh + 6; if (yb < y) break;
        int me = l->who == 0, bx = me ? x : x + w - bw; int speaker=l->who>=3?l->who-3:DBT.opp; col pc = me ? C_YEL : PARTY[speaker].color;
        d_rrect(bx, yb, bw, bh, 10, me ? 0x1E2A3Cu : 0x2A2230u); d_rframe(bx, yb, bw, bh, 10, shade(pc, -60)); d_rrect(bx, yb + 8, 4, bh - 16, 2, pc);
        T(bx + 14, yb + 5, pc, 11, 1, "%s", me ? "RAMZY" : l->who>=3?cand_name(speaker):PARTY[speaker].abbr);
        if (l->tag[0]) TR(bx + bw - 14, yb + 5, l->tag[0] == 'P' ? C_CYN : l->tag[0] == 'I' ? C_RED : C_YEL, 11, 1, "%s", l->tag);
        else if (l->dmg > 0) TR(bx + bw - 14, yb + 5, me ? C_GRN : C_RED, 11, 1, "-%d PV", l->dmg);
        wrap(bx + 14, yb + 22, bw - 28, C_TXT, 13, 0, l->t, 17, 4);
    }
}
static void deb_party_card(int x, int y, int w, int i) {
    col pc = PARTY[i].color; d_rgrad(x, y, w, 70, 10, shade(pc, -25), shade(pc, -95)); d_rframe(x, y, w, 70, 10, pc);
    T(x + 14, y + 8, C_WHT, 24, 1, "%s", PARTY[i].abbr); TF(x + 14, y + 42, w - 24, C_TXT, 12, 0, "%s · %s", PARTY[i].name, PARTY[i].tag);
}

static void deb_scene_live(void) {
    unsigned el = DBT.now - DBT.t0; int left = (int)((DEB_DUR - (el < DEB_DUR ? el : DEB_DUR)) / 1000u); col oc = PARTY[DBT.opp].color;
    d_rect(0, 0, SW, SH, 0x0A0D14u);
    d_rgrad(0, 0, SW, 106, 0, 0x151B28u, 0x0A0D14u);
    deb_bar(46, 478, 0, DBT.hp[0], DBT.lag[0], C_YEL); deb_bar(676, 478, 1, DBT.hp[1], DBT.lag[1], oc);
    d_rrect(552, 8, 96, 60, 8, 0x05070Au); d_rframe(552, 8, 96, 60, 8, 0xB8902Au);
    TC(600, 12, left <= 30 && ((DBT.now / 300u) & 1u) ? C_RED : C_YEL, 34, 1, "%d:%02d", left / 60, left % 60); TC(600, 52, C_DIM, 10, 1, "DÉBAT EN DIRECT");
    T(48, 56, C_YEL, 18, 1, "RAMZY"); T(48, 78, C_DIM, 11, 0, "Ton programme · attrait %d %% · %s Md€/an", (int)(prog_appeal() * 100.0f), dec((float)prog_cost(), 0));
    TR(1152, 56, oc, 18, 1, "%s", PARTY[DBT.opp].abbr); TR(1152, 78, C_DIM, 11, 0, "%s · %s", PARTY[DBT.opp].tag, DBT.round ? "second tour" : "premier tour");
    TC(286, 78, C_TXT, 11, 1, "%d PV", (int)(DBT.hp[0] + 0.5f)); TC(914, 78, C_TXT, 11, 1, "%d PV", (int)(DBT.hp[1] + 0.5f));
    /* scène */
    d_rgrad(0, 106, SW, 200, 0, 0x1B2640u, 0x0F1522u); d_rrect_a(120, 100, 340, 210, 120, 0x6FA8DCu, 14); d_rrect_a(740, 100, 340, 210, 120, oc, 18);
    int sx = 0, sy = 0; { unsigned dtp = DBT.now - (DBT.flash_t[0] > DBT.flash_t[1] ? DBT.flash_t[0] : DBT.flash_t[1]); if (DBT.flash_t[0] + DBT.flash_t[1] && dtp < 160u) { sx = (int)((DBT.now / 25u) % 3u) - 1; sy = (int)((DBT.now / 31u) % 3u) - 1; sx *= 3; sy *= 2; } }
    deb_fighter(300, 0, 0x2E9BE0u, 0x8FA0B8u, sx, sy); deb_fighter(900, 1, oc, 0xC9A58Au, sx, sy);
    /* carte du thème */
    d_rgrad(430, 124, 340, 92, 10, 0x1D2536u, 0x121826u); d_rframe(430, 124, 340, 92, 10, 0x3E4C66u);
    TC(600, 132, C_DIM, 11, 1, "THÈME EN COURS"); if (DBT.theme >= 0) { TF(446, 152, 308, C_WHT, 20, 1, "%s", topic_name(DBT.theme)); }
    { int ths = (int)(50u - (el / 1000u) % 50u); T(446, 188, C_DIM, 11, 0, "Parler du thème : dégâts +20 %%  ·  prochain thème dans %d s", ths); }
    if (DBT.combo >= 2) TC(300, 112, C_YEL, 16, 1, "COMBO x%d", DBT.combo);
    for (int i = 0; i < 10; i++) if (DBT.fx[i].on) { unsigned a = DBT.now - DBT.fx[i].t0; if (a > 1100u) { DBT.fx[i].on = 0; continue; }
        TC(DBT.fx[i].x, DBT.fx[i].y - (int)(a / 14u), DBT.fx[i].c, DBT.fx[i].big ? 36 : 26, 1, "%s%d", DBT.fx[i].c == C_CYN ? "+" : "-", DBT.fx[i].v); }
    if (DBT.banner[0] && (DBT.stage == DS_KO || DBT.now - DBT.banner_t < 1400u)) {
        int pulse = (int)(au_sin((float)((DBT.now - DBT.banner_t) % 600u) / 600.0f) * 4.0f);
        d_rrect_a(0, 226, SW, 70, 0, 0x000000u, 150); TC(600, 232 + pulse / 2, shade(DBT.banner_c, -80), 56 + pulse, 1, "%s", DBT.banner); TC(600, 230 + pulse / 2, DBT.banner_c, 56 + pulse, 1, "%s", DBT.banner);
    }
    /* chat + saisie */
    deb_chat(24, 312, 1152, 244);
    if (DBT.stage == DS_LIVE) {
        deb_field(24, 566, 1000);
        if (btn(1034, 566, 142, 38, "ENVOYER", C_ACC, DBT.input[0] != 0) || (k_enter && DBT.input[0])) { char t[200]; scpy(t, DBT.input, 200); deb_send(t); DBT.input[0] = 0; k_enter = 0; m_click = 0; }
        { static const char *ql[4] = {"Attaquer son programme", "Défendre le mien", "Citer des chiffres", "Parler aux Français"};
          for (int k = 0; k < 4; k++) if (btn(24 + k * 288, 614, 276, 30, ql[k], C_PAN2, 1)) { deb_quick(k, DBT.input); scpy(DBT.quick, DBT.input, 200); } }
        T(24, 654, C_DIM, 12, 0, "Cite les mesures de ton programme et du leur · reste sur le thème · évite les répétitions · réponds à leurs attaques pour parer (+PV).");
        T(24, 674, C_DIM, 11, 0, "Les boutons pré-remplissent une phrase : modifie-la avant d'envoyer pour frapper plus fort. Les insultes te coûtent des PV.");
        if (!DBT.confirm_quit) { if (btn(1034, 654, 142, 30, "Abandonner", C_RED, 1)) DBT.confirm_quit = 1; }
        else { TR(1176, 634, C_RED, 11, 1, "Forfait = défaite par K.O. Confirmer ?");
               if (btn(1034, 654, 68, 30, "Oui", C_RED, 1)) { DBT.hp[0] = 0; DBT.forfeit = 1; deb_log(2, "Modérateur : Ramzy déclare forfait.", 0, ""); deb_end(); }
               if (btn(1108, 654, 68, 30, "Non", C_PAN2, 1)) DBT.confirm_quit = 0; }
    } else { d_rrect_a(0, 556, SW, 144, 0, 0x000000u, 120); }
}

static void deb_scene_pick(void) {
    Pol *p = &g.pol; int x = 130, y = 80, w = 940, h = 540; d_rect(0, 0, SW, SH, 0x0A0D14u);
    d_rgrad(0, 0, SW, SH, 0, 0x151B28u, 0x0A0D14u); d_shadow(x, y, w, h, 12); d_rgrad(x, y, w, h, 12, 0x212A38u, 0x181F2Au); d_rframe(x, y, w, h, 12, 0x34425Au); d_rrect(x + 14, y, w - 28, 3, 1, C_RED);
    T(x + 24, y + 16, C_WHT, 24, 1, "DÉBAT TÉLÉVISÉ"); T(x + 24, y + 48, C_DIM, 13, 0, "Choisis ton adversaire. Un seul débat par adversaire (%d / %d disputés). Gagner un débat améliore ton score au premier tour et affaiblit ton rival.", p->deb_n, DEB_MAXR1);
    int idx[NPARTY], n = 0; float v[NPARTY]; for (int i = 0; i < NPARTY; i++) v[i] = (p->poll[i] > 0.5f && !(p->deb_mask >> i & 1)) ? p->poll[i] : 0;
    { int all[NPARTY + 1]; sort_desc(p->poll, all, NPARTY + 1); (void)all; }
    { int ord[NPARTY]; sort_desc(v, ord, NPARTY); for (int k = 0; k < NPARTY && n < 7; k++) if (v[ord[k]] > 0) idx[n++] = ord[k]; }
    if (!n) T(x + 24, y + 110, C_YEL, 15, 1, "Aucun adversaire disponible : tous les rivaux notables ont déjà été affrontés.");
    for (int k = 0; k < n; k++) {
        int i = idx[k], ry = y + 80 + k * 52, sel = DBT.sel == i, hv = hit(x + 14, ry, w - 28, 50);
        d_rrect(x + 14, ry, w - 28, 46, 9, sel ? 0x2B3A52u : hv ? 0x273245u : 0x1D2531u); d_rframe(x + 14, ry, w - 28, 46, 9, sel ? PARTY[i].color : 0x2B3546u); d_rrect(x + 14, ry + 7, 5, 32, 2, PARTY[i].color);
        T(x + 34, ry + 3, C_WHT, 18, 1, "%s", PARTY[i].abbr); TF(x + 34, ry + 26, 420, C_DIM, 11, 0, "%s · %s", PARTY[i].name, PARTY[i].tag);
        TR(x + 520, ry + 8, C_TXT, 15, 1, "%s %%", dec(p->poll[i], 1)); TR(x + 520, ry + 28, C_DIM, 10, 0, "sondages");
        { int gp = deb_gapn(i); TR(x + w - 40, ry + 8, gp >= 7 ? C_RED : gp >= 4 ? C_YEL : C_GRN, 13, 1, "%d désaccord%s frontal%s", gp, gp > 1 ? "s" : "", gp > 1 ? "s" : ""); TR(x + w - 40, ry + 29, C_DIM, 11, 0, "adversaire %s", p->base[i] > 18 ? "redoutable" : p->base[i] > 8 ? "solide" : "modeste"); }
        if (clicked(x + 14, ry, w - 28, 46, PARTY[i].abbr)) DBT.sel = i;
    }
    T(x + 24, y + h - 78, C_DIM, 12, 0, "Rappel : l'adversaire est présenté par son parti ; il ne parle qu'avec les positions simplifiées du jeu (aucune réplique prêtée à une personnalité réelle).");
    if (btn(x + 24, y + h - 50, 150, 38, "Retour", C_PAN2, 1) || k_esc) { m_click = 0; modal = MD_NONE; }
    if (btn(x + w - 264, y + h - 50, 240, 38, "AFFRONTER", C_RED, DBT.sel >= 0)) { DBT.opp = DBT.sel; DBT.stage = DS_INTRO; m_click = 0; }
}

static void deb_scene_intro(void) {
    int x = 190, y = 90, w = 820, h = 520, i = DBT.opp; col pc = PARTY[i].color; d_rect(0, 0, SW, SH, 0x0A0D14u); d_rgrad(0, 0, SW, SH, 0, 0x151B28u, 0x0A0D14u);
    d_shadow(x, y, w, h, 12); d_rgrad(x, y, w, h, 12, 0x212A38u, 0x181F2Au); d_rframe(x, y, w, h, 12, 0x34425Au); d_rrect(x + 14, y, w - 28, 3, 1, C_RED);
    TC(x + w / 2, y + 14, C_WHT, 26, 1, "%s", DBT.round ? "DÉBAT D'ENTRE-DEUX-TOURS" : "DÉBAT TÉLÉVISÉ");
    deb_party_card(x + 30, y + 64, 330, 0 < 1 ? i : i); d_rgrad(x + 460, y + 64, 330, 70, 10, 0x2E9BE0u - 0x202020u, 0x0F2236u); d_rframe(x + 460, y + 64, 330, 70, 10, C_ACC);
    T(x + 476, y + 72, C_WHT, 24, 1, "RAMZY"); T(x + 476, y + 106, C_TXT, 12, 0, "Ton programme : attrait %d %%", (int)(prog_appeal() * 100.0f));
    TC(x + w / 2, y + 84, C_YEL, 28, 1, "VS");
    const char *l[6] = {"5 minutes en direct, comme un combat : chacun a 100 PV. Atteindre 0 PV = K.O. et victoire immédiate.",
        "Écris tes arguments dans le chat (Entrée pour envoyer). L'adversaire te répond, t'attaque et exploite les failles de ton programme.",
        "Frappe fort : cite tes mesures et les leurs, vise un domaine où leur programme s'éloigne des attentes des Français.",
        "Un thème est imposé toutes les 50 secondes : y rester donne +20 % de dégâts. Réponds à une attaque sur son domaine pour parer (+PV).",
        "Silence = l'adversaire attaque. Répétitions, hors-sujet et insultes sont sanctionnés.",
        "Si personne n'est K.O. à la fin du chrono, celui qui a le plus de PV gagne le débat aux points : ça booste ses pourcentages."};
    for (int k = 0; k < 6; k++) { d_rrect(x + 30, y + 164 + k * 40 + 6, 6, 6, 3, C_ACC); wrap(x + 48, y + 164 + k * 40, w - 90, C_TXT, 13, 0, l[k], 17, 2); }
    { float mx_ = DBT.round ? 9.0f : 3.4f; T(x + 30, y + h - 108, C_YEL, 14, 1, "Enjeu : %s", DBT.round ? "jusqu'à ±10 points au second tour si tu domines le débat." : "jusqu'à ±5 points par débat au 1er tour (±10 max), ton rival perd des voix."); (void)mx_; }
    T(x + 30, y + h - 82, C_DIM, 12, 0, "Adversaire : %s · %s.", PARTY[i].name, PARTY[i].tag);
    if (btn(x + 30, y + h - 52, 150, 38, "Retour", C_PAN2, 1) || k_esc) { m_click = 0; if (DBT.round) modal = MD_NONE; else { DBT.stage = DS_PICK; } }
    if (btn(x + w - 290, y + h - 54, 260, 42, "COMMENCER LE DÉBAT", C_RED, 1) || k_enter) { m_click = 0; k_enter = 0; deb_begin(); }
}

static void deb_scene_result(void) {
    int x = 200, y = 70, w = 800, h = 560; Pol *p = &g.pol; deb_scene_live();
    d_dim(0, 0, SW, SH, 200); d_shadow(x, y, w, h, 12); d_rgrad(x, y, w, h, 12, 0x212A38u, 0x181F2Au); d_rframe(x, y, w, h, 12, 0x34425Au);
    static const char *KT[5] = {"VICTOIRE PAR K.O. !", "VICTOIRE AUX POINTS", "MATCH NUL", "DÉFAITE AUX POINTS", "DÉFAITE PAR K.O."};
    col kc = DBT.kind <= 1 ? C_GRN : DBT.kind == 2 ? C_YEL : C_RED; d_rrect(x + 14, y, w - 28, 3, 1, kc);
    TC(x + w / 2, y + 18, kc, 40, 1, "%s", KT[DBT.kind]);
    if (DBT.kind <= 1 && DBT.taken < 0.5f) TC(x + w / 2, y + 66, C_YEL, 16, 1, "FLAWLESS VICTORY : tu n'as pas perdu un seul PV !");
    else if (DBT.forfeit) TC(x + w / 2, y + 66, C_RED, 14, 1, "Forfait : l'adversaire remporte le débat.");
    d_rrect(x + 40, y + 100, 300, 18, 8, 0x0D1117u); d_rgrad(x + 40, y + 100, (int)(300.0f * DBT.hp[0] / 100.0f), 18, 8, 0xFFE45Cu, 0xE08A00u); T(x + 40, y + 124, C_TXT, 13, 1, "Ramzy : %d PV", (int)(DBT.hp[0] + 0.5f));
    d_rrect(x + w - 340, y + 100, 300, 18, 8, 0x0D1117u); { int bw = (int)(300.0f * DBT.hp[1] / 100.0f); d_rgrad(x + w - 40 - bw, y + 100, bw, 18, 8, shade(PARTY[DBT.opp].color, 40), shade(PARTY[DBT.opp].color, -30)); }
    TR(x + w - 40, y + 124, C_TXT, 13, 1, "%s : %d PV", PARTY[DBT.opp].abbr, (int)(DBT.hp[1] + 0.5f));
    T(x + 40, y + 170, C_DIM, 12, 1, "BILAN DU COMBAT");
    T(x + 40, y + 194, C_TXT, 13, 0, "Dégâts infligés : %d PV", (int)DBT.dealt); T(x + 40, y + 216, C_TXT, 13, 0, "Dégâts subis : %d PV", (int)DBT.taken);
    T(x + 40, y + 238, C_TXT, 13, 0, "Arguments : %d · parades : %d", DBT.nmsg, DBT.parries); T(x + 40, y + 260, C_TXT, 13, 0, "Meilleur combo : x%d · coups critiques : %d", DBT.bestcombo, DBT.ncrit);
    panel(x + 400, y + 160, 360, 190, "EFFET SUR LA PRÉSIDENTIELLE");
    if (DBT.round == 1) { TC(x + 580, y + 206, DBT.bonus >= 0 ? C_GRN : C_RED, 40, 1, "%s%s pts", DBT.bonus > 0.05f ? "+" : "", dec(DBT.bonus, 1)); wrap(x + 416, y + 266, 330, C_DIM, 12, 0, "Appliqué au second tour. Dominer le débat est le meilleur coup de pouce possible avant le vote.", 17, 3); }
    else { TC(x + 580, y + 206, DBT.bonus >= 0 ? C_GRN : C_RED, 30, 1, "%s %% → %s %%", dec(DBT.poll0, 1), dec(DBT.poll1, 1)); T(x + 416, y + 252, C_DIM, 12, 0, "Ton score dans les sondages (1er tour)"); T(x + 416, y + 274, C_TXT, 12, 0, "Rival (%s) : %s%s pt dans les intentions de vote", PARTY[DBT.opp].abbr, DBT.bonus > 0.05f ? "-" : DBT.bonus < -0.05f ? "+" : "", dec(fab(DBT.eff) * 4.0f, 1)); T(x + 416, y + 296, C_DIM, 12, 0, "Débats gagnés : %d · élan : %d", p->deb_wins, (int)p->momentum); }
    wrap(x + 40, y + 372, w - 80, C_DIM, 13, 0, DBT.kind == 0 ? "Les éditorialistes saluent ta prestation : tes mesures ont fait mouche et ton adversaire a vacillé." : DBT.kind == 1 ? "Pas de K.O., mais tu avais plus de PV au gong : tu gagnes le débat aux points et tes intentions de vote décollent." : DBT.kind == 2 ? "Égalité parfaite : les commentateurs renvoient dos à dos les deux candidats." : DBT.kind == 3 ? "Pas de K.O., mais ton adversaire avait plus de PV au gong : il gagne aux points et tes intentions de vote reculent." : "Ton adversaire a pris l'ascendant. Les Français retiendront surtout les attaques sur ton programme.", 19, 3);
    if (btn(x + w - 230, y + h - 56, 200, 40, "CONTINUER", C_GRN, 1) || k_enter) { m_click = 0; k_enter = 0; modal = MD_NONE; p_timer(100); say(DBT.kind <= 1 ? C_GRN : DBT.kind == 2 ? C_YEL : C_RED, "Débat : %s (%s%s).", deb_lc(KT[DBT.kind]), DBT.bonus >= 0 ? "+" : "", dec(DBT.bonus, 1)); }
}

static void modal_debate(void) {
    deb_tick(p_ms());
    switch (DBT.stage) {
    case DS_PICK: deb_scene_pick(); break;
    case DS_INTRO: deb_scene_intro(); break;
    case DS_LIVE: case DS_KO: deb_scene_live(); break;
    case DS_RESULT: deb_scene_result(); break;
    default: modal = MD_NONE; break;
    }
}
