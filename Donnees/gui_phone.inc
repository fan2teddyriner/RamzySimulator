/* gui_phone.inc - interface du téléphone (messages de Penguilly Tanguy David) + panneau Royalties de la page Finances. */

static int ph_off, ph_contact;  /* 0 Penguilly / 1 Chantal */   /* nombre de messages récents masqués (défilement vers le haut) */
static int ph_lines(int mw, int sz, const char *s) {   /* nombre de lignes après retour à la ligne (même algorithme que wrap) */
    char line[260], t[300], w[128]; int lines = 0; const char *p = s; line[0] = 0;
    while (*p) {
        int k = 0; while (*p && *p != ' ' && k < 127) w[k++] = *p++; w[k] = 0; while (*p == ' ') p++;
        scpy(t, line, 300); if (line[0]) scat(t, " ", 300); scat(t, w, 300);
        if (line[0] && d_tw(t, sz, 0) > mw) { lines++; scpy(line, w, 260); } else scpy(line, t, 260);
    }
    if (line[0]) lines++;
    return lines < 1 ? 1 : lines;
}
static char ph_in[240];   /* texte en cours de saisie */
static void ph_send(const char *t) { if (ph_contact) ch_send(t); else pg_user_say(t, p_ms()); ph_off = 0; snd(SN_POP, 2); }
static void modal_phone(void) {
    const int W = 404, H = 650, bx = (SW - W) / 2, by = 22;
    d_dim(0, 0, SW, SH, 175);
    d_shadow(bx, by, W, H, 34); d_rrect(bx, by, W, H, 34, 0x05070Au); d_rframe(bx, by, W, H, 34, 0x3A475Cu);
    int sx = bx + 12, sy = by + 14, sw = W - 24, sh = H - 28;
    d_rrect(sx, sy, sw, sh, 24, 0x10161Fu);
    d_rrect(bx + W / 2 - 38, by + 6, 76, 8, 4, 0x05070Au);                    /* encoche */
    if (ph_contact) PHN.ch_unread = 0; else PHN.unread = 0;
    PhMsg *hist = ph_contact ? PHN.ch_m : PHN.m;
    int count = ph_contact ? PHN.ch_n : PHN.nm;
    /* en-tête du contact */
    d_rrect(sx, sy, sw, 105, 24, 0x1A2433u); d_rect(sx, sy + 40, sw, 65, 0x1A2433u); d_rect(sx, sy + 104, sw, 1, 0x2B3546u);
    d_oval(sx + 16, sy + 22, 42, 42, ph_contact ? 0xA45465u : 0x4C7FBFu); TC(sx + 37, sy + 33, C_WHT, 16, 1, ph_contact ? "CH" : "IA");
    TF(sx + 68, sy + 24, sw - 124, C_TXT, 15, 1, "%s", ph_contact ? CH_NAME : PH_NAME);
    if (btn(sx + 10, sy + 73, 175, 25, "Penguilly Tanguy David", ph_contact ? C_PAN2 : C_ACC, 1)) { ph_contact = 0; ph_off = 0; ph_in[0] = 0; }
    if (btn(sx + 194, sy + 73, 175, 25, "Chantal Ladessus", ph_contact ? C_ACC : C_PAN2, 1)) { ph_contact = 1; ph_off = 0; ph_in[0] = 0; }
    if (!ph_contact && pg_busy()) T(sx + 68, sy + 46, C_YEL, 12, 0, "écrit%s", (p_ms() / 300) % 3 == 0 ? "." : (p_ms() / 300) % 3 == 1 ? ".." : "...");
    else T(sx + 68, sy + 46, C_GRN, 12, 0, ph_contact ? "● Parodie · répond à tes messages" : "● 100 % local · réseau neuronal");
    if (btn(sx + sw - 46, sy + 26, 32, 30, "X", C_PAN2, 1) || k_esc) { m_click = 0; modal = MD_NONE; tbuf_next = 0; return; }
    /* zone de discussion */
    int ax = sx + 10, ay = sy + 113, aw = sw - 20, ah = 331, mw = 270;
    int top = count - 1 - ph_off; if (top < 0) top = 0;
    if (k_up && ph_off < count - 1) ph_off++;
    if (k_down && ph_off > 0) ph_off--;
    int yb = ay + ah;
    if (!ph_contact && pg_busy() && ph_off == 0) {   /* bulle de réponse de Penguilly Tanguy David */
        int dots = (int)((p_ms() / 280) % 4); yb -= 34;
        d_rrect(ax, yb, 62, 28, 12, 0x2A3446u);
        for (int i = 0; i < 3; i++) d_oval(ax + 14 + i * 14, yb + 11 + (i == dots - 1 ? -3 : 0), 6, 6, i == dots - 1 ? C_TXT : C_DIM);
        yb -= 6;
    }
    for (int i = top; i >= 0; i--) {
        PhMsg *m = &hist[i]; int nl = ph_lines(mw - 20, 13, m->t), bh = nl * 17 + 16;
        if (yb - bh - 16 < ay) break;
        int bw = mw; if (nl == 1) { bw = d_tw(m->t, 13, 0) + 22; if (bw > mw) bw = mw; }
        int bxx = m->me ? ax + aw - bw : ax;
        yb -= bh;
        d_rrect(bxx, yb, bw, bh, 12, m->me ? 0x1F6E4Au : 0x2A3446u);
        wrap(bxx + 10, yb + 8, bw - 20, C_TXT, 13, 0, m->t, 17, 12);
        yb -= 16; T(m->me ? ax + aw - 52 : ax + 4, yb + 2, C_DIM, 10, 0, "S%d", m->week);
        yb -= 4;
    }
    if (count == 0) TC(sx + sw / 2, ay + 180, C_DIM, 13, 0, "Aucun message pour le moment.");
    if (ph_off < count - 1 && count > 1) { if (btn(sx + sw - 44, ay + 2, 32, 24, "▲", C_PAN2, 1)) ph_off++; }
    if (ph_off > 0) { if (btn(sx + sw - 44, ay + ah - 26, 32, 24, "▼", C_PAN2, 1)) ph_off--; }
    /* saisie libre */
    d_rect(sx, sy + 450, sw, 1, 0x2B3546u);
    int fx = sx + 12, fy = sy + 460, fw = sw - 24 - 86;
    d_rrect(fx, fy, fw, 34, 17, 0x0D1117u); d_rframe(fx, fy, fw, 34, 17, C_ACC);
    if (ph_in[0]) {
        const char *tail = ph_in;   /* on n'affiche que la fin si le texte est trop long */
        while (*tail && d_tw(tail, 14, 0) > fw - 34) { tail++; while (((unsigned char)*tail & 0xC0) == 0x80) tail++; }
        T(fx + 14, fy + 8, C_TXT, 14, 0, "%s|", tail);
    } else T(fx + 14, fy + 8, C_DIM, 14, 0, ph_contact ? "Écris à Chantal…" : "Écris à Penguilly…");
    tbuf_next = ph_in; tcap_next = (int)sizeof ph_in;
    int can = ph_in[0] != 0;
    if ((btn(fx + fw + 8, fy, 78, 34, "Envoyer", C_ACC, can) || (k_enter && can))) { m_click = 0; ph_send(ph_in); ph_in[0] = 0; }
    /* raccourcis */
    T(sx + 14, sy + 506, C_DIM, 11, 1, "RACCOURCIS");
    static const char *LB[6] = {"Que faire maintenant ?", "Mes finances", "Mon bonheur", "Mes projets", "Mes offres", "Une blague"};
    static const char *CHB[6] = {"Yo Chantal", "Mon argent", "Bonjour", "Ma famille", "Merci !", "C'est drôle"};
    for (int i = 0; i < 6; i++) {
        int qw = (sw - 24 - 12) / 3, qx = sx + 12 + (i % 3) * (qw + 6), qy = sy + 526 + (i / 3) * 36;
        if (btn(qx, qy, qw, 30, ph_contact ? CHB[i] : i == 0 ? "Que faire ?" : LB[i], i == 0 ? C_ACC : C_PAN2, 1)) { m_click = 0; ph_send(ph_contact ? CHB[i] : LB[i]); }
    }
    T(sx + 14, sy + sh - 24, C_DIM, 10, 0, "Écris ce que tu veux · Entrée = envoyer · Échap = fermer · ↑ ↓ = défiler");
}

/* ---------- Finances : royalties ---------- */
static void fin_royalties(int x, int y, int w, int h) {
    panel(x, y, w, h, "ROYALTIES · 1 AN APRÈS LA SORTIE");
    T(x + 14, y + 40, C_DIM, 12, 0, "Cumul versé"); TR(x + w - 14, y + 40, C_GRN, 13, 1, "%s", eur(PHN.roy_total));
    T(x + 14, y + 58, C_DIM, 12, 0, "Prévision / mois (brut)"); TR(x + w - 14, y + 58, C_TXT, 13, 1, "%s", eur(roy_forecast() * 52 / 12));
    int order[MAXROY], n = 0; long long key[MAXROY];
    for (int i = 0; i < MAXROY; i++) if (PHN.roy[i].used) { int wk = g.week - PHN.roy[i].relw - 52; key[i] = wk >= 0 ? 1000000000LL + roy_expected(&PHN.roy[i]) : 1000 + wk; order[n++] = i; }   /* d'abord celles qui rapportent, puis les plus proches */
    for (int a = 1; a < n; a++) { int v = order[a], b = a - 1; while (b >= 0 && key[order[b]] < key[v]) { order[b + 1] = order[b]; b--; } order[b + 1] = v; }
    int ry = y + 82, shown = 0;
    for (int k = 0; k < n && shown < 3; k++) {
        Roy *r = &PHN.roy[order[k]]; int wk = g.week - r->relw - 52; char tg[8]; int c = 0;
        if (r->roles & R_PROD) tg[c++] = 'P'; if (r->roles & R_ACT) tg[c++] = 'A'; if (r->roles & R_DIR) tg[c++] = 'R'; if (r->roles & R_WRI) tg[c++] = 'S'; tg[c] = 0;
        TF(x + 14, ry, w - 150, C_TXT, 12, 1, "%s", r->title);
        if (wk < 0) TR(x + w - 14, ry, C_YEL, 12, 0, "dans %d sem.", -wk);
        else TR(x + w - 14, ry, C_GRN, 12, 1, "%s / mois", eur(roy_expected(r) * 52 / 12));
        T(x + 14, ry + 16, C_DIM, 11, 0, "%s · casquettes %s · versé %s", TN[r->type], tg, eur(r->paid));
        ry += 34; shown++;
    }
    if (!n) wrap(x + 14, y + 90, w - 28, C_DIM, 12, 0, "Aucune œuvre pour l'instant. Un an après sa sortie, chaque film, série ou spectacle te verse des droits pendant 5 ans.", 16, 4);
    else T(x + 14, y + h - 20, C_DIM, 10, 0, "%s%s", n > shown ? "+ autres œuvres · " : "", "P producteur · A acteur · R réalisateur · S scénariste");
}
