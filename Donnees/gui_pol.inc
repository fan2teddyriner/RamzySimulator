/* gui_pol.inc - interface politique : partis, programme, campagne, comparateur, soirée électorale. */

static int pol_tab, pol_dom, confirm_leave;
static const char *POLTABS[6] = {"Mon parti", "Programme", "Campagne", "Comparateur","Institutions","Ministres"};
static const col POSCOL[5] = {0xD6336Cu, 0xE0809Au, 0x7A8699u, 0x6FA8DCu, 0x3B6FE0u};
static const char *DOMS[NDOM] = {"Fisc.", "Travail", "Social", "Santé", "Éduc.", "Sécu.", "Immig.", "Écolo", "Europe", "Défense", "Logt", "Instit."};

static float party_pos(int i, int d) {
    const signed char *a = PARTY[i].ax;
    switch (d) {
    case 4: return (float)(a[0] + a[1]) * 0.5f;
    case 5: case 6: return (float)a[1];
    case 7: return (float)a[2];
    case 8: return (float)a[3];
    case 9: return (float)(a[1] + a[3]) * 0.5f;
    case 11: return (float)a[4];
    default: return (float)a[0];
    }
}
static int result_party(int i){return i<NPARTY && g.season.result_party[i]?g.season.result_party[i]-1:i;}
static const char *vname(int i) {
    static char b[2][64]; static int k; char *o = b[k++ & 1];
    if (i == NPARTY) { scpy(o, "Ramzy (toi)", 64); return o; }
    sf(o, 64, "%s", g.season.results_name[i][0]?g.season.results_name[i]:g.pol.vyear==2027 && initial_ticket[i]?initial_ticket[i]:lead_at(i,g.pol.vcand[i],g.pol.vyear));
    return o;
}
static const char *cname_full(int i) {
    static char b[2][80]; static int k; char *o = b[k++ & 1];
    if (i == NPARTY) { scpy(o, "Ramzy (toi)", 80); return o; }
    sf(o, 80, "%s · %s", cand_name(i), g.season.rebel_slot==i+1?"diss.":PARTY[i].abbr); if(g.season.rebel_slot==i+1)sf(o,80,"%s · %s diss.",cand_name(i),PARTY[ticket_party(i)].abbr);return o;
}
static void sort_desc(const float *v, int *idx, int n) {
    for (int i = 0; i < n; i++) idx[i] = i;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (v[idx[j]] > v[idx[i]]) { int t = idx[i]; idx[i] = idx[j]; idx[j] = t; }
}
static void tabs_bar(int x, int y, int n, const char **names, int *sel) {
    for (int i = 0; i < n; i++) {
        int tx = x + i * 158, on = *sel == i, hv = hit(tx, y, 150, 34);
        if (on) d_rgrad(tx, y, 150, 34, 8, shade(C_ACC, 10), shade(C_ACC, -40)); else d_rgrad(tx, y, 150, 34, 8, hv ? 0x273245u : 0x1D2531u, 0x171E28u);
        d_rframe(tx, y, 150, 34, 8, on ? C_ACC : 0x2B3546u);
        TC(tx + 75, y + 8, on ? C_WHT : C_DIM, 14, 1, "%s", names[i]);
        if (clicked(tx, y, 150, 34, names[i])) *sel = i;
    }
    static const char *const tips[][2]={
        {"Société","Consulte les finances et les moyens de ta société."},{"Boîtes de prod","Clique sur Membres pour voir les salaires et les dates de fin de contrat."},{"Écurie","Retrouve les talents que tu as signés et gère leurs contrats."},
        {"Mes proches","Choisis un proche et passe du temps avec lui."},{"Maison & achats","Compare le prix et le gain de bonheur avant un achat."},
        {"Mon parti","Compare les partis, puis rejoins celui qui correspond à ton programme."},{"Programme","Choisis tes mesures dans au moins dix domaines pour préparer ta candidature."},{"Campagne","Vérifie les délais et recherche les 500 parrainages."},{"Comparateur","Lis une colonne pour comparer les positions sur un même thème."},{"Institutions","Consulte les forces politiques et les responsabilités de chacun."},{"Ministres","Examine les propositions de lois de tes ministres."},
        {"Laboratoire","Assemble des atomes et teste la molécule obtenue."},{"Catalogue","Consulte les molécules découvertes et leurs propriétés."},{"Épidémie","Suis la propagation et adapte ta réponse."},{"Mandat","Consulte ta situation et les actions disponibles à l’Élysée."},{"Réélection","Vérifie les conditions pour briguer un nouveau mandat."}
    };
    if(g.season.tutorial_active)for(int i=0;i<sizeof(tips)/sizeof(tips[0]);i++)if(seq(names[*sel],tips[i][0])){tutorial_hint=tips[i][1];break;}

}
static const char *res_text(int r) { return r == RS_OUT1 ? "éliminé(e) au premier tour" : r == RS_LOST2 ? "battu(e) au second tour" : r == RS_WON ? "élu(e) Président(e)" : r == RS_NOSPONS ? "parrainages insuffisants" : r == RS_ENDED ? "fin de mandat" : "—"; }

/* ---------- Onglet : mon parti ---------- */
static void tab_party(int x, int y) {
    Pol *p = &g.pol; ensure_cycle();
    if (!p->party1) {
        T(x, y, C_TXT, 15, 1, "Rejoins un parti politique (cotisation : 120 €)");
        T(x, y + 22, C_DIM, 12, 0, "Une fois membre, un champ « Politique » apparaît dans tes stats. Militer te donne de l'influence, nécessaire pour décrocher une investiture.");
        for (int k = 0, shown = 0; k <= NPARTY; k++) {
            int i = party_order[k];
            if (!party_joinable(i)) continue;
            int cx = x + (shown % 4) * 242, cy = y + 46 + (shown / 4) * 83, w = 232, h = 80, hv = hit(cx, cy, w, h);
            shown++;
            d_shadow(cx, cy, w, h, 9); d_rgrad(cx, cy, w, h, 9, hv ? 0x283346u : 0x1D2531u, 0x171E28u); d_rframe(cx, cy, w, h, 9, hv ? PARTY[i].color : 0x2B3546u);
            d_rrect(cx, cy + 8, 5, h - 16, 2, PARTY[i].color);
            T(cx + 18, cy + 8, PARTY[i].color, 17, 1, "%s", PARTY[i].abbr);
            TF(cx + 18, cy + 28, w - 28, C_TXT, 12, 1, "%s", PARTY[i].name);
            TF(cx + 18, cy + 40, w - 28, C_DIM, 11, 0, "%s", PARTY[i].tag);
            TF(cx + 18, cy + 52, w - 28, C_DIM, 11, 0, "Direction : %s", party_head(i));
            T(cx + 18, cy + 64, C_DIM, 11, 0, "Poids estimé : %s %%", dec(p->base[i], 1));
            if (clicked(cx, cy, w, h, PARTY[i].name)) { pol_join(i); say(pn_ok_ ? C_GRN : C_RED, "%s", pn_msg_); }
        }
        return;
    }
    { int i = p->party1 - 1; col pc = PARTY[i].color;
      panel(x, y, 470, 300, 0);
      d_rgrad(x + 14, y + 14, 442, 74, 10, shade(pc, -20), shade(pc, -90)); d_rframe(x + 14, y + 14, 442, 74, 10, pc);
      T(x + 30, y + 22, C_WHT, 26, 1, "%s", PARTY[i].abbr); TF(x + 30, y + 58, 400, C_WHT, 14, 1, "%s", PARTY[i].name);
      T(x + 20, y + 102, C_DIM, 13, 0, "Positionnement"); TR(x + 450, y + 102, C_TXT, 13, 1, "%s", PARTY[i].tag);
      T(x + 20, y + 126, C_DIM, 13, 0, "Direction"); TR(x + 450, y + 126, C_TXT, 13, 1, "%s", party_head(i));
      T(x + 20, y + 150, C_DIM, 13, 0, "Ton rang"); TR(x + 450, y + 150, C_YEL, 13, 1, "%s", RANKN[pol_rank()]);
      T(x + 20, y + 174, C_DIM, 13, 0, "Membre depuis"); TR(x + 450, y + 174, C_TXT, 13, 1, "%d semaines", g.week - p->join_week);
      barrow(x + 20, y + 204, 430, "Politique", p->infl);
      T(x + 20, y + 232, C_DIM, 12, 0, "Investiture pour la présidentielle %d : environ %d %% de chances", elec_year(p->cyc), (int)invest_chance());
      wrap(x + 20, y + 254, 440, C_DIM, 12, 0, "Plus tu militeras, plus ton parti te soutiendra. Le prestige et la notoriété (acteur célèbre) comptent aussi.", 16, 2); }
    panel(x + 482, y, 486, 300, "ACTIVITÉS POLITIQUES");
    for (int k = 0; k < NPA_; k++) {
        int ry = y + 44 + k * 62;
        T(x + 498, ry, C_TXT, 14, 1, "%s", PAN[k]); T(x + 498, ry + 22, C_DIM, 12, 0, "%s", PAD[k]);
        if (btn(x + 840, ry + 4, 110, 32, "Faire", C_ACC, 1)) { pol_party_action(k); say(pn_ok_ ? C_GRN : C_RED, "%s", pn_msg_); }
        d_rect(x + 498, ry + 50, 452, 1, 0x2B3546u);
    }
    panel(x, y + 312, CW, 236, "POLITIQUE & ÉLECTIONS");
    wrap(x + 20, y + 354, 560, C_DIM, 13, 0, "Dans l'onglet Programme, choisis au moins 10 domaines sur 21. Dans l'onglet Campagne, demande l'investiture de ton parti, récolte 500 parrainages d'élus puis fais campagne. Tu peux aussi te présenter en dissident ou sans étiquette, mais ce sera plus difficile.", 19, 5);
    if(!confirm_leave) T(x + 20, y + 470, C_DIM, 12, 0, "Élections présidentielles tous les 5 ans : sauf scrutin anticipé.");
    if (!confirm_leave) { if (btn(x + 20, y + 494, 200, 34, "Quitter le parti", C_RED, 1)) confirm_leave = 1; }
    else {
        T(x + 20, y + 474, C_RED, 13, 1, "Quitter %s ? Tu perds une partie de ton influence.", PARTY[p->party1 - 1].abbr);
        if (btn(x + 20, y + 494, 170, 34, "Oui, quitter", C_RED, 1)) { pol_leave(); say(C_YEL, "%s", pn_msg_); confirm_leave = 0; }
        if (btn(x + 202, y + 494, 110, 34, "Non", C_PAN2, 1)) confirm_leave = 0;
    }
}

/* ---------- Onglet : programme ---------- */
static void tab_prog(int x, int y) {
    Pol *p = &g.pol;
    panel(x, y, 330, 548, "21 DOMAINES");
    static int pg; if(btn(x+8,y+495,310,31,pg?"Domaines principaux":"Thèmes supplémentaires",C_PAN2,1)){pg=!pg;pol_dom=pg?NDOM:0;}
    for(int row=0;row<(pg?9:12);row++) {
        int d=row+(pg?NDOM:0);int ry = y + 38 + row * 37, sel = pol_dom == d;
        if (sel) d_rrect(x + 8, ry - 3, 314, 40, 7, C_PAN2); else if (hit(x + 8, ry - 3, 314, 40)) d_rrect(x + 8, ry - 3, 314, 40, 7, 0x1F2733u);
        T(x + 20, ry, sel ? C_TXT : C_DIM, 13, 1, "%s", topic_name(d));
        if ((*topic_choice(d))) { TF(x + 20, ry + 17, 250, C_DIM, 11, 0, "%s", topic_option(d,*topic_choice(d)-1)); d_rrect(x + 292, ry + 8, 20, 20, 5, POSCOL[(*topic_choice(d)) - 1]); }
        else { T(x + 20, ry + 17, C_YEL, 11, 0, "à définir"); d_rrect(x + 292, ry + 8, 20, 20, 5, 0x252E3Cu); }
        if (clicked(x + 8, ry - 3, 314, 40, topic_name(d))) pol_dom = d;
    }
    panel(x + 342, y, 626, 400, 0);
    T(x + 358, y + 12, C_TXT, 18, 1, "%s", topic_name(pol_dom)); T(x + 358, y + 38, C_DIM, 12, 0, "Choisis la mesure phare de ton programme (de la gauche vers la droite) :");
    for (int k = 0; k < 5; k++) {
        int ry = y + 66 + k * 66, on = (*topic_choice(pol_dom)) == k + 1, hv = hit(x + 352, ry, 606, 60);
        d_rgrad(x + 352, ry, 606, 60, 8, on ? shade(POSCOL[k], -75) : hv ? 0x273245u : 0x1D2531u, on ? shade(POSCOL[k], -95) : 0x171E28u); d_rframe(x + 352, ry, 606, 60, 8, on ? POSCOL[k] : 0x2B3546u);
        d_rrect(x + 352, ry + 8, 5, 44, 2, POSCOL[k]);
        wrap(x + 372, ry + 10, 440, on ? C_WHT : C_TXT, 13, on, topic_option(pol_dom,k), 18, 2);
        { int c = PCOST[topic_domain(pol_dom)][k]; TR(x + 944, ry + 10, c > 0 ? C_YEL : c < 0 ? C_GRN : C_DIM, 13, 1, "%s%d Md€/an", c > 0 ? "coût +" : c < 0 ? "économie " : "", c < 0 ? -c : c); }
        if (on) TR(x + 944, ry + 34, C_ACC, 12, 1, "choisi");
        if (clicked(x + 352, ry, 606, 60, topic_option(pol_dom,k))) { int was = (*topic_choice(pol_dom)); if(pol_dom<NDOM)pol_set_prog(pol_dom,k-2);else *topic_choice(pol_dom)=k+1; if (!was && pol_dom < NDOM - 1) pol_dom++; }
    }
    panel(x + 342, y + 412, 626, 136, 0);
    { int n = prog_done(), cost = prog_cost(); float inc = prog_incoh(), ap = prog_appeal();
      T(x + 358, y + 424, C_DIM, 12, 1, "BILAN DU PROGRAMME");
      T(x + 358, y + 446, n == NDOM+9 ? C_GRN : C_YEL, 14, 1, "Domaines : %d / %d (min. 10)", n, NDOM+9);
      T(x + 358, y + 468, C_TXT, 13, 0, "Chiffrage : %s%d Md€/an", cost > 0 ? "+" : "", cost);
      T(x + 358, y + 488, prog_cost_pen() > 0 ? C_RED : C_GRN, 12, 1, "%s", prog_cost_pen() > 0 ? "Crédibilité budgétaire fragile" : "Chiffrage crédible");
      T(x + 358, y + 508, inc > 0.5f ? C_RED : C_GRN, 12, 1, "%s", inc > 0.5f ? "Programme incohérent" : "Programme cohérent");
      T(x + 358, y + 526, C_DIM, 12, 0, "Attrait moyen : %d %%", (int)(ap * 100));
      for (int b = 0; b < NBLOC; b++) { int bx = x + 580 + (b / 4) * 196, by = y + 426 + (b % 4) * 26; TF(bx, by, 96, C_DIM, 11, 0, "%s", BN[b]); bar(bx + 98, by + 4, 70, 8, bloc_appeal(b) * 100.0f); } }
}

/* ---------- Onglet : campagne ---------- */
static void poll_rows(int x, int y, int rows_h, const float *v, const char *title, int me_hl) {
    int idx[NPARTY + 1]; float mxv = 10; sort_desc(v, idx, NPARTY + 1);
    for (int i = 0; i <= NPARTY; i++) if (v[i] > mxv) mxv = v[i];
    T(x, y, C_DIM, 12, 1, "%s", title);
    static int pg[2];int mode=rows_h==14?0:1,per=mode?20:15,total=0;
    for(int j=0;j<=NPARTY;j++)if(v[j]>.01f)total++;
    pg[mode]=cinema_pager(x,y+(mode?455:267),pg[mode],total,per);
    int shown = 0,valid=0;
    for (int k = 0; k <= NPARTY && shown < NPARTY + 1; k++) {
        int i = idx[k]; if (v[i] <= 0.01f) continue; if(valid++/per!=pg[mode])continue;
        int ry = y + 22 + shown * (rows_h>19?19:rows_h), me = i == NPARTY;
        if (me && me_hl) d_rrect(x - 6, ry - 3, 458, rows_h, 6, 0x2A2A14u);
        d_rrect(x, ry + 3, 4, rows_h - 10, 2, me ? C_YEL : i < NPARTY ? PARTY[i].color : C_YEL);
        TF(x + 12, ry, 190, me ? C_YEL : C_TXT, 12, me, "%s", cname_full(i));
        d_rrect(x + 210, ry + 5, 190, 9, 4, 0x0D1117u);
        { int bw = (int)(190.0f * v[i] / (mxv * 1.05f)); if (bw > 0) d_rgrad(x + 210, ry + 5, bw < 4 ? 4 : bw, 9, 4, shade(me ? C_YEL : PARTY[i].color, 30), shade(me ? C_YEL : PARTY[i].color, -30)); }
        TR(x + 448, ry, C_TXT, 12, 1, "%s %%", dec(v[i], 1));
        shown++;
    }
}

static void tab_camp(int x, int y) {
    Pol *p = &g.pol; int cyc = p->cyc; ensure_cycle();if(g.season.primary_debate==2 && !g.season.primary_winner)resolve_primary();
    int d1 = elec_d1(cyc), dl = spons_deadline(cyc), wk = (d1 - g.day) / 7;

    if (!is_cand()) {
        panel(x, y, CW, 212, 0);
        T(x + 20, y + 14, C_YEL, 20, 1, "Présidentielle %d", elec_year(cyc));
        T(x + 20, y + 46, C_DIM, 13, 0, "Premier tour : %s (dans %d semaines) · Second tour : %s", datestr(d1), wk < 0 ? 0 : wk, datestr(d1 + 14));
        T(x + 20, y + 68, C_DIM, 13, 0, "Date limite des 500 parrainages : %s", datestr(dl));
        { int ok1 = prog_done() >= 10, ok2 = g.day >= d1 - 365 && g.day <= dl-30, ok3 = !(g.pres.active && p->terms >= 2);
          T(x + 20, y + 98, ok1 ? C_GRN : C_RED, 13, 1, "%s Programme validé (%d/10 minimum)", ok1 ? "[OK]" : "[ ]", prog_done());
          T(x + 20, y + 120, ok2 ? C_GRN : C_RED, 13, 1, "%s Période de candidature %s", ok2 ? "[OK]" : "[ ]", ok2 ? "ouverte" : g.day > dl-30 ? "terminée pour ce scrutin" : "pas encore ouverte");
          if (g.pres.active) T(x + 20, y + 142, ok3 ? C_GRN : C_RED, 13, 1, "%s Mandats consécutifs : %d / 2", ok3 ? "[OK]" : "[ ]", p->terms);
          else T(x + 20, y + 142, p->party1 ? C_GRN : C_YEL, 13, 1, "%s", p->party1 ? "[OK] Membre d'un parti : investiture possible" : "[ ] Sans parti : candidat indépendant (parrainages très difficiles)");
          if (p->last_res) T(x + 20, y + 170, C_DIM, 12, 0, "Dernier résultat : %s", res_text(p->last_res));
          int en = pol_window() && ok1;
          int bx = x + 560, by = y + 90;
          if (g.pres.active) { if (btn(bx, by, 390, 42, "ME REPRÉSENTER (président sortant)", C_GRN, en && ok3)) { pol_declare(p->party1 ? 1 : 0); say(pn_ok_ ? C_GRN : C_RED, "%s", pn_msg_); } }
          else if (p->party1) {
              char l[80]; sf(l, 80, "Demander l'investiture de %s (≈ %d %%)", PARTY[p->party1 - 1].abbr, (int)invest_chance());
              if (btn(bx, by, 390, 42, l, C_GRN, en && !p->tried_inv)) { pol_declare(1); say(pn_ok_ ? C_GRN : C_RED, "%s", pn_msg_); }
              if (btn(bx, by + 52, 390, 36, "Me présenter en dissident", C_PAN2, en)) { pol_declare(2); say(pn_ok_ ? C_GRN : C_RED, "%s", pn_msg_); }
              if (p->tried_inv) T(bx, by + 98, C_RED, 12, 1, "Investiture refusée : dissident ou renoncement.");
          } else if (btn(bx, by, 390, 42, "ME PRÉSENTER (indépendant)", C_GRN, en)) { pol_declare(0); say(pn_ok_ ? C_GRN : C_RED, "%s", pn_msg_); } }
        panel(x, y + 224, CW, 324, 0);
        { float s[NPARTY + 1]; compute_poll(s, 0); poll_rows(x + 20, y + 234, 14, s, "RAPPORT DE FORCES ACTUEL (estimation de jeu, hors toi)", 0);
          wrap(x + 520, y + 260, 430, C_DIM, 12, 0, "Les intentions de vote évoluent avec la campagne. Une primaire peut réunir plusieurs partis autour d’une candidature commune.", 17, 4);
          if(g.day>=elec_d1(cyc)-365 && btn(x+520,y+363,360,35,"Primaire de coalition",C_ACC,1))modal=MD_PRIMARY; }
        return;
    }
    /* candidat déclaré */
    panel(x, y, 470, 548, 0);
    if (p->stage == ST_BETWEEN) poll_rows(x + 18, y + 12, 24, p->r1, "RÉSULTATS DU 1ER TOUR · ENTRE-DEUX-TOURS", 1);
    else poll_rows(x + 18, y + 12, 24, p->poll, "SONDAGES D'INTENTIONS DE VOTE (1er tour)", 1);
    panel(x + 482, y, 486, 200, 0);
    { const char *st = p->stage == ST_SPONS ? "Collecte des parrainages" : p->stage == ST_CAMP ? "Campagne du premier tour" : "Entre-deux-tours";
      T(x + 498, y + 12, C_YEL, 17, 1, "%s", st);
      T(x + 498, y + 38, C_DIM, 12, 0, "Premier tour dans %d sem. · %s", wk < 0 ? 0 : wk, p->investi == 1 ? "candidat(e) investi(e)" : p->incumbent ? "président(e) sortant(e)" : p->investi == 2 ? "dissident(e)" : "indépendant(e)");
      T(x + 498, y + 64, C_DIM, 12, 0, "Parrainages"); bar(x + 600, y + 68, 250, 10, fclampf((float)p->spons * 100.0f / SPONS_NEEDED, 0, 100)); TR(x + 960, y + 62, p->spons >= SPONS_NEEDED ? C_GRN : C_TXT, 13, 1, "%d / %d", p->spons, SPONS_NEEDED);
      T(x + 498, y + 88, C_DIM, 12, 0, "Élan"); bar(x + 600, y + 92, 250, 10, p->momentum); TR(x + 960, y + 86, C_TXT, 13, 1, "%d", (int)p->momentum);
      { long long cap = p->stage == ST_BETWEEN ? 22500000LL : 17000000LL;
        T(x + 498, y + 118, C_DIM, 12, 0, "Compte de campagne"); TR(x + 960, y + 116, p->cfund < 100000 ? C_RED : C_TXT, 13, 1, "%s", eur(p->cfund));
        T(x + 498, y + 140, C_DIM, 12, 0, "Dépensé / plafond légal"); TR(x + 960, y + 138, p->cspent > cap ? C_RED : C_TXT, 13, 1, "%s / %s", eur(p->cspent), eur(cap));
        if (p->cdebt || g.cinema.campaign_balance_due) T(x+498,y+162,C_YEL,12,0,"Dette de campagne : %s",eur(p->cdebt+g.cinema.campaign_balance_due)); }
      if (p->stage == ST_SPONS) T(x + 498, y + 180, C_DIM, 11, 0, "Date limite : %s", datestr(dl)); }
    panel(x + 482, y + 212, 486, 336, "ACTIONS DE CAMPAGNE");
    { int yy = y + 212 + 42;
      if (p->stage == ST_SPONS) {
          if (btn(x + 498, yy, 454, 38, "Tournée des élus : chercher des parrainages (≈ 2 000 €)", C_ACC, 1)) { camp_action(CA_SPONS); say(pn_ok_ ? C_GRN : C_RED, "%s", pn_msg_); }
          T(x + 498, yy + 48, C_DIM, 12, 0, "Gain : environ %d parrainages + bonus d’élan.", (int)spons_gain());
          wrap(x + 498, yy + 74, 450, C_DIM, 12, 0, "Chaque nouveau parrainage augmente l’élan (bonus supplémentaire à 500). La notoriété d’acteur améliore directement les intentions de vote de Ramzy.", 17, 4);
      } else {
          for (int k = CA_MEETING; k <= CA_DIGITAL; k++) {
              if (p->stage == ST_BETWEEN && k == CA_TERRAIN) continue;
              char l[60]; sf(l, 60, "%s", CAN[k]);
              T(x + 498, yy, C_TXT, 13, 1, "%s", CAN[k]); TF(x + 498, yy + 17, 322, C_DIM, 11, 0, "%s", CAD[k]);
              if (btn(x + 850, yy + 1, 100, 30, "Lancer", C_ACC, 1)) { camp_action(k); say(pn_ok_ ? C_GRN : C_RED, "%s", pn_msg_); }
              yy += p->stage == ST_BETWEEN ? 34 : 38;
          }
          if (p->stage == ST_CAMP) {
              T(x + 498, yy, C_TXT, 13, 1, "Débat télévisé"); TF(x + 498, yy + 17, 322, C_DIM, 11, 0, "5 min · %d / %d débats · ±5 points par débat", p->deb_n, DEB_MAXR1);
              if (btn(x + 832, yy + 1, 120, 30, "DÉBAT", C_RED, p->deb_n < DEB_MAXR1)) deb_open(0);
          }
          if (p->stage == ST_BETWEEN) {
              T(x + 498, yy, C_TXT, 13, 1, "Débat d'entre-deux-tours"); TF(x + 498, yy + 17, 322, C_DIM, 11, 0, p->debate_done ? "déjà disputé" : "5 min en direct · enjeu : jusqu'à ±10 pts");
              if (!p->debate_done) { if (btn(x + 832, yy - 1, 120, 32, "DÉBAT", C_RED, 1)) deb_open(1); }
              yy += 36; T(x + 498, yy, C_DIM, 11, 1, "RALLIEMENTS (candidats éliminés)"); yy += 16;
              { int idx[NPARTY + 1], n = 0; sort_desc(p->r1, idx, NPARTY + 1);
                for (int k = 0; k <= NPARTY && n < 3; k++) { int i = idx[k]; if (i == NPARTY || i == p->r2a || i == p->r2b || p->r1[i] < 1.0f) continue;
                    TF(x + 498, yy + 4, 250, p->rallied[i] ? C_GRN : C_TXT, 12, 0, "%s (%s %%)", cname_full(i), dec(p->r1[i], 1));
                    if (p->rallied[i]) T(x + 800, yy + 4, C_GRN, 12, 1, "soutien"); else if (p->ralltry[i]) T(x + 800, yy + 4, C_DIM, 12, 0, "refus");
                    else if (btn(x + 840, yy, 110, 24, "Solliciter", C_PAN2, 1)) { pol_rally(i); say(pn_ok_ ? C_GRN : C_YEL, "%s", pn_msg_); }
                    yy += 26; n++; } }
          }
      }
      { int fy = y + 212 + 336 - 44;
        if (btn(x + 498, fy, 140, 28, "Dons · 100 k€", C_PAN2, 1)) { pol_fund(100000, 0); say(pn_ok_ ? C_GRN : C_RED, "%s", pn_msg_); }
        if (btn(x + 646, fy, 140, 28, "Dons · 500 k€", C_PAN2, 1)) { pol_fund(500000, 0); say(pn_ok_ ? C_GRN : C_RED, "%s", pn_msg_); }
        if (btn(x + 794, fy, 158, 28, "Prêt bancaire 1 M€", C_PAN2, 1)) { pol_fund(1000000, 1); say(pn_ok_ ? C_GRN : C_RED, "%s", pn_msg_); }
        if (btn(x + 826, y + 10, 128, 26, "Me retirer", C_RED, 1)) { pol_withdraw(); say(C_YEL, "Candidature retirée."); } }
    }
    if((primary_open() || g.season.primary_winner) && btn(x+18,y+513,430,30,"Primaire de coalition",C_ACC,1))modal=MD_PRIMARY;
}

/* ---------- Onglet : comparateur ---------- */
static void tab_comp(int x, int y) {
    Pol *p = &g.pol; ensure_cycle();
    panel(x, y, CW, 548, 0);
    T(x + 16, y + 12, C_DIM, 12, 1, "COMPARATEUR DE PROGRAMMES · -2 (gauche / rupture) → +2 (droite / libéral selon le domaine)");
    int c0 = x + 262, cw = 55;
    for (int d = 0; d < NDOM; d++) TC(c0 + d * cw + cw / 2, y + 36, C_DIM, 11, 1, "%s", DOMS[d]);
    static int page;
    page=cinema_pager(x+16,y+500,page,NPARTY+1,18);
    for(int row=0;row<18 && page*18+row<=NPARTY;row++){
        int slot=page*18+row;
        int i=slot?slot-1:NPARTY,ry=y+52+row*24; col pc = i == NPARTY ? C_YEL : PARTY[i].color;
        if (i == NPARTY && !prog_done()) { T(x + 16, ry + 4, C_DIM, 12, 0, "Ramzy (toi) : programme à compléter"); continue; }
        if (i == p->party1 - 1 && p->investi == 1 && is_cand()) { d_rrect(x + 10, ry - 2, CW - 20, 22, 6, 0x232A36u); }
        d_rrect(x + 16, ry + 4, 4, 16, 2, pc);
        TF(x + 28, ry + 4, 226, i == NPARTY ? C_YEL : C_TXT, 12, i == NPARTY, "%s", i<NPARTY && !declared_ticket(i)?PARTY[i].name:cname_full(i));
        for (int d = 0; d < NDOM; d++) {
            if(i==NPARTY && !p->prog[d]){TC(c0+d*cw+cw/2,ry+4,C_DIM,12,0,"—");continue;}
            int v = i == NPARTY ? prog_pos(d) : iround(party_pos(ticket_party(i), d));
            d_rrect(c0 + d * cw + 3, ry + 1, cw - 6, 22, 5, shade(POSCOL[v + 2], -38));
            TC(c0 + d * cw + cw / 2, ry + 4, C_WHT, 12, 1, "%s%d", v > 0 ? "+" : "", v);
        }
    }
    T(x + 535, y + 510, C_DIM, 11, 0, "Positions estimées pour la simulation.");
}

#include "gui_office.inc"
static void pol_page(void) {
    int x = CX, y = CY;
    tabs_bar(x,y,g.season.office?6:5,POLTABS,&pol_tab);
    if(pol_tab>=4){political_office(x,y+45,pol_tab==5);return;}
    if (pol_tab != 0) confirm_leave = 0;
    if (!g.pol.party1 && pol_tab == 0) { /* rien */ }
    switch (pol_tab) { case 0: tab_party(x, y + 44); break; case 1: tab_prog(x, y + 44); break; case 2: tab_camp(x, y + 44); break; default: tab_comp(x, y + 44); break; }
}

/* ---------- Soirée électorale ---------- */
static void modal_elec(void) {
    Pol *p = &g.pol; int x, y, w = 780, h = 600; modal_box(w, h, p->elec_show == 1 ? "Soirée électorale · premier tour" : "Soirée électorale · second tour", &x, &y);
    if (p->elec_show == 1) {
        T(x + 20, y + 58, C_DIM, 12, 0, "Présidentielle %d · participation %d %%", p->vyear, p->part1);
        int idx[NPARTY + 1], n = 0; sort_desc(p->v1, idx, NPARTY + 1); float mxv = p->v1[idx[0]] > 10 ? p->v1[idx[0]] : 10;
        for (int k = 0; k <= NPARTY && n < 13; k++) {
            int i = idx[k]; if (p->v1[i] <= 0.01f) continue; int ry = y + 84 + n * 27, fin = (i == p->va || i == p->vb), me = i == NPARTY;
            if (fin) d_rrect(x + 14, ry - 3, w - 28, 26, 6, 0x1E2A22u);
            d_rrect(x + 22, ry + 3, 4, 14, 2, me ? C_YEL : PARTY[result_party(i)].color);
            TF(x + 34, ry, 290, me ? C_YEL : C_TXT, 13, fin || me, "%s%s", me ? "Ramzy (toi)" : vname(i), me ? "" : "");
            if (i < NPARTY) T(x + 270, ry + 1, C_DIM, 11, 0, "%s", PARTY[result_party(i)].abbr);
            d_rrect(x + 330, ry + 4, 330, 12, 5, 0x0D1117u); { int bw = (int)(330.0f * p->v1[i] / (mxv * 1.05f)); d_rgrad(x + 330, ry + 4, bw < 4 ? 4 : bw, 12, 5, shade(me ? C_YEL : PARTY[result_party(i)].color, 30), shade(me ? C_YEL : PARTY[result_party(i)].color, -30)); }
            TR(x + w - 24, ry, C_TXT, 13, 1, "%s %%", dec(p->v1[i], 1)); n++;
        }
        T(x + 20, y + h - 112, C_GRN, 14, 1, "Qualifiés pour le second tour : %s et %s", p->va == NPARTY ? "Ramzy (toi)" : vname(p->va), p->vb == NPARTY ? "Ramzy (toi)" : vname(p->vb));
        if (p->vme) { int in = p->va == NPARTY || p->vb == NPARTY; T(x + 20, y + h - 88, p->vwin==NPARTY ? C_GRN : in ? C_GRN : C_RED, 14, 1, "%s", p->vwin==NPARTY ? "Tu es élu(e) dès le premier tour avec la majorité absolue !" : in ? "Tu es qualifié(e) ! Prépare le débat et cherche des ralliements." : "Tu es éliminé(e). La démocratie a tranché."); }
    } else {
        int a = p->va, b = p->vb; T(x + 20, y + 58, C_DIM, 12, 0, "Présidentielle %d · participation %d %%", p->vyear, p->part2);
        for (int k = 0; k < 2; k++) {
            int i = k ? b : a; float v = k ? p->vsb : p->vsa; int by = y + 100 + k * 130, win = i == p->vwin; col c = i == NPARTY ? C_YEL : PARTY[result_party(i)].color;
            d_rrect(x + 20, by, w - 40, 112, 10, win ? 0x1E2A22u : 0x1A212Cu); d_rframe(x + 20, by, w - 40, 112, 10, win ? C_GRN : 0x2B3546u);
            T(x + 40, by + 12, C_TXT, 22, 1, "%s", i == NPARTY ? "Ramzy (toi)" : vname(i)); T(x + 40, by + 46, C_DIM, 13, 0, "%s", i == NPARTY ? "Candidat(e) indépendant(e) ou de ton parti" : PARTY[result_party(i)].name);
            d_rrect(x + 40, by + 78, w - 220, 14, 6, 0x0D1117u); d_rgrad(x + 40, by + 78, (int)((float)(w - 220) * v / 100.0f), 14, 6, shade(c, 30), shade(c, -30));
            TR(x + w - 40, by + 14, win ? C_GRN : C_TXT, 34, 1, "%s %%", dec(v, 1)); if (win) TR(x + w - 40, by + 62, C_GRN, 14, 1, "ÉLU(E)");
        }
        T(x + 20, y + 372, C_TXT, 16, 1, "%s est élu(e) Président(e) de la République.", p->vwin == NPARTY ? "Ramzy" : vname(p->vwin));
        if (p->vwin == NPARTY) wrap(x + 20, y + 402, w - 40, C_GRN, 14, 1, "Félicitations ! Le jeu bascule : tu dois maintenant gérer la France (budget, gouvernement, Assemblée, réformes, crises) jusqu'à la fin de ton mandat ou ta démission.", 21, 3);
        else if (g.pres.active) wrap(x + 20, y + 402, w - 40, C_RED, 14, 1, "Tu n'es plus Président. Tu retrouves ta carrière.", 21, 2);
        else if (p->vme) wrap(x + 20, y + 402, w - 40, C_DIM, 14, 0, "Tu as échoué de peu. Tu peux retenter ta chance dans cinq ans : ton influence politique est renforcée.", 21, 2);
        else if (!g.pres.active && g.age < 69) wrap(x + 20, y + 402, w - 40, C_DIM, 13, 0, "Le prochain rendez-vous électoral aura lieu dans cinq ans.", 21, 2);
    }
    if (btn(x + w - 190, y + h - 56, 170, 38, "CONTINUER", C_GRN, 1) || k_enter || k_space || close_x(x, y, w)) { m_click = 0; p->elec_show = 0; modal = MD_NONE; if(dictator_cycle_pending){dictator_cycle_pending=0;finish_cycle();} after_report(); }
}
static void modal_leg(void) {
    Pres *r = &g.pres; int x, y, w = 700, h = 400; modal_box(w, h, "Élections législatives", &x, &y);
    T(x + 20, y + 62, C_DIM, 13, 0, "Les Français ont élu leurs 577 députés.");
    T(x + 20, y + 100, C_TXT, 18, 1, "Ton camp : %d sièges", r->seats);
    d_rrect(x + 20, y + 140, w - 40, 26, 8, 0x0D1117u);
    { int bw = (w - 40) * r->seats / 577; d_rgrad(x + 20, y + 140, bw < 6 ? 6 : bw, 26, 8, r->seats >= 289 ? C_GRN : r->seats >= 200 ? C_YEL : C_RED, shade(r->seats >= 289 ? C_GRN : r->seats >= 200 ? C_YEL : C_RED, -40)); }
    d_rect(x + 20 + (w - 40) * 289 / 577, y + 132, 2, 42, C_WHT); T(x + 20 + (w - 40) * 289 / 577 - 50, y + 176, C_DIM, 11, 0, "majorité : 289");
    if (r->seats >= 289) wrap(x + 20, y + 216, w - 40, C_GRN, 14, 1, "Majorité absolue : tu peux faire voter tes réformes sans difficulté.", 21, 2);
    else if (r->seats >= 200) wrap(x + 20, y + 216, w - 40, C_YEL, 14, 1, "Majorité relative : pour faire passer des réformes, il faudra l'article 49.3 (risque de motion de censure) ou négocier des soutiens.", 21, 3);
    else wrap(x + 20, y + 216, w - 40, C_RED, 14, 1, "Cohabitation : l'opposition domine l'Assemblée. Les réformes sont bloquées, sauf par référendum. Tu peux dissoudre l'Assemblée au bout d'un an.", 21, 3);
    if (btn(x + w - 190, y + h - 56, 170, 38, "CONTINUER", C_GRN, 1) || k_enter || k_space || close_x(x, y, w)) { m_click = 0; r->leg_show = 0; modal = MD_NONE; after_report(); }
}
