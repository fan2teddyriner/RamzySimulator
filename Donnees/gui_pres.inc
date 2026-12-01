/* gui_pres.inc - interface du mode Président : gestion de la France. */

static int rf_dom, rf_how, ely_tab, confirm_res;
static const char *ELYTABS[2] = {"Mandat", "Réélection"};
static const char *TAXLV[5] = {"Baisse forte", "Baisse", "Inchangé", "Hausse", "Hausse forte"};

static void pres_topbar(void) {
    Pres *r = &g.pres; float gdp=g.pres.active?r->gdp:g.eco.gdp;float debtp=gdp>0?(g.pres.active?r->debt:g.eco.debt)*100/gdp:0;
    d_rgrad(0, 0, SW, 52, 0, 0x2B2511u, 0x0F0D07u); d_rect(0, 51, SW, 1, C_YEL);
    T(16, 8, C_YEL, 16, 1, "%s",g.pres.active?(g.v9.regime==2?"DICTATEUR":"PRÉSIDENT"):g.season.office==1?"PREMIER MINISTRE":"MINISTRE"); T(16, 29, C_DIM, 11, 0, "%s",g.pres.active?"de la République":g.season.office==1?"Matignon":MN[g.season.portfolio]);
    T(150, 8, C_TXT, 15, 1, "Semaine %d", g.week); T(150, 28, C_DIM, 12, 0, "%s", datestr(g.day));
    T(300,8,C_DIM,11,1,"PIB");T(300,25,C_TXT,15,1,"%d Md€",(int)gdp);
    if(!g.pres.active){
        T(450,8,C_DIM,11,1,"CONFIANCE DU PRÉSIDENT");T(450,25,C_TXT,15,1,"%d / 100",g.season.trust_pres);
        T(665,8,C_DIM,11,1,"DETTE");T(665,25,C_TXT,15,1,"%s %%",dec(debtp,0));
    }else{
    T(410, 8, C_DIM, 11, 1, "CAPITAL POLITIQUE"); T(410, 25, C_TXT, 15, 1, "%d", (int)r->cap);
    T(560, 8, C_DIM, 11, 1, "DÉFICIT"); T(560, 25, r->deficit > 5.0f ? C_YEL : C_TXT, 15, 1, "%s %%", dec(r->deficit, 1));
    T(660, 8, C_DIM, 11, 1, "DETTE"); T(660, 25, debtp > 120.0f ? C_YEL : C_TXT, 15, 1, "%s %%", dec(debtp, 0));
    if(g.v9.regime!=2){T(760, 8, C_DIM, 11, 1, "SIÈGES"); T(760, 25, r->seats >= 289 ? C_GRN : r->seats >= 200 ? C_YEL : C_RED, 15, 1, "%d", r->seats);}
    }
    phone_btn(866,8); quest_btn(916,8);
    next_buttons();
}
static void line_chart(int x, int y, int w, int h, const float *v, int n, float lo, float hi, col c) {
    for (int i = 0; i <= 4; i++) d_rect(x, y + h * i / 4, w, 1, 0x232C3Au);
    for (int i = 0; i < 5; i++) T(x + 4, y + h - h * i / 4 - 14, C_DIM, 10, 0, "%d", (int)(lo + (hi - lo) * (float)i / 4.0f));
    if (n < 2) return;
    for (int i = 1; i < n; i++) {
        int x0 = x + (i - 1) * w / (n - 1), x1 = x + i * w / (n - 1);
        int y0 = y + h - (int)(fclampf((v[i - 1] - lo) / (hi - lo), 0, 1) * (float)h), y1 = y + h - (int)(fclampf((v[i] - lo) / (hi - lo), 0, 1) * (float)h);
        d_linew(x0, y0, x1, y1, c, 2);
    }
    d_oval(x + w - 4, y + h - (int)(fclampf((v[n - 1] - lo) / (hi - lo), 0, 1) * (float)h) - 4, 8, 8, c);
}
static void tile(int x, int y, int w, int h, const char *lab, col vc, const char *sub, col sc, const char *f, ...) {
    char b[60]; va_list ap; va_start(ap, f); vsf(b, 60, f, ap); va_end(ap);
    panel(x, y, w, h, 0); T(x + 14, y + 10, C_DIM, 11, 1, "%s", lab); T(x + 14, y + 28, vc, 22, 1, "%s", b); if (sub) T(x + 14, y + 58, sc, 11, 0, "%s", sub);
}

static void pp_home(void) {
    Pres *r = &g.pres; int x = CX, y = CY; float gdp=g.pres.active?r->gdp:g.eco.gdp;float debtp=gdp>0?(g.pres.active?r->debt:g.eco.debt)*100/gdp:0; char sb[40];
    sf(sb, 40, "%s%s pt cette sem.", r->pop - r->s_pop >= 0 ? "+" : "", dec(r->pop - r->s_pop, 1));
    tile(x, y, 152, 80, "POPULARITÉ", vcol(r->pop), sb, r->pop >= r->s_pop ? C_GRN : C_RED, "%s %%", dec(r->pop, 0));
    tile(x + 163, y, 152, 80, "CROISSANCE", r->growth >= 1.0f ? C_GRN : r->growth >= 0 ? C_YEL : C_RED, "PIB sur un an", C_DIM, "%s %%", dec(r->growth, 1));
    tile(x + 326, y, 152, 80, "CHÔMAGE", r->unemp < 7.5f ? C_GRN : r->unemp < 9 ? C_YEL : C_RED, "population active", C_DIM, "%s %%", dec(r->unemp, 1));
    tile(x + 489, y, 152, 80, "INFLATION", r->infl < 2.5f ? C_GRN : r->infl < 4 ? C_YEL : C_RED, "sur un an", C_DIM, "%s %%", dec(r->infl, 1));
    tile(x + 652, y, 152, 80, "DÉFICIT", r->deficit < 3.5f ? C_GRN : r->deficit < 5.5f ? C_YEL : C_RED, "du PIB", C_DIM, "%s %%", dec(r->deficit, 1));
    tile(x + 815, y, 153, 80, "DETTE", debtp < 100 ? C_GRN : debtp < 120 ? C_YEL : C_RED, "du PIB", C_DIM, "%s %%", dec(debtp, 0));
    panel(x, y + 92, 480, 270, "ÉTAT DU PAYS");
    for (int i = 0; i < NIX; i++) barrow(x + 16, y + 134 + i * 24, 448, IXN[i], r->ix[i]);
    panel(x + 492, y + 92, 476, 270, "POPULARITÉ · 52 DERNIÈRES SEMAINES");
    line_chart(x + 520, y + 142, 424, 190, r->hist_pop, r->hist_n, 0, 100, C_YEL);
    panel(x, y + 374, 480, 218, "ACTUALITÉS");
    { int n = 0; char b[160]; for (int i = 0; i < nrep && n < 7; i++) { col c = clean(rep[i], b, 160); if (!b[0]) continue; TF(x + 16, y + 414 + n * 24, 450, c, 13, 0, "%s", b); n++; }
      if (!n) T(x + 16, y + 414, C_DIM, 13, 0, "Rien à signaler. Passe à la semaine suivante."); }
    panel(x + 492, y + 374, 476, 218, "MANDAT");
    { int d1 = elec_d1(g.pol.cyc), wk = (d1 - g.day) / 7;
      T(x + 508, y + 414, C_DIM, 13, 0, "Mandat n° %d · semaine %d", r->term_no, r->weeks_in); TR(x + 952, y + 414, C_TXT, 13, 1, "PIB : %s Md€", eur((i64)r->gdp) + 0);
      T(x + 508, y + 440, C_DIM, 13, 0, "Prochaine présidentielle"); TR(x + 952, y + 440, C_TXT, 13, 1, "%s (dans %d sem.)", datestr(d1), wk < 0 ? 0 : wk);
      barrow(x + 508, y + 470, 444, "Capital pol.", r->cap);
      if(g.v9.regime==2)T(x+508,y+498,C_YEL,13,1,"Lois adoptées par décret");
      else {T(x + 508, y + 498, C_DIM, 13, 0, "Assemblée"); TR(x + 952, y + 498, r->seats >= 289 ? C_GRN : r->seats >= 200 ? C_YEL : C_RED, 13, 1, "%d sièges · %s", r->seats, r->seats >= 289 ? "majorité" : r->seats >= 200 ? "majorité relative" : "cohabitation");}
      T(x + 508, y + 524, C_DIM, 13, 0, "Promesses"); TR(x + 952, y + 524, C_TXT, 13, 1, "%d tenues · %d non tenues", r->kept, r->broken);
      T(x + 508, y + 550, C_DIM, 12, 0, "Le capital politique se régénère chaque semaine ; il sert aux réformes, remaniements et dissolutions."); }
}

static void pp_budget(void) {
    Pres *r = &g.pres; int x = CX, y = CY; float sc = r->gdp / 3000.0f;
    panel(x, y, 480, 270, "FISCALITÉ");
    for (int k = 0; k < 4; k++) {
        int ry = y + 44 + k * 55; float rv = (float)r->tax[k] * (float)TXR[k] * sc;
        T(x + 16, ry, C_TXT, 14, 1, "%s", TXN[k]); T(x + 16, ry + 22, r->tax[k] > 0 ? C_YEL : r->tax[k] < 0 ? C_ACC : C_DIM, 12, 1, "%s", TAXLV[r->tax[k] + 2]);
        T(x + 130, ry + 22, C_DIM, 12, 0, "recettes %s%s Md€/an", rv > 0 ? "+" : "", dec(rv, 0));
        if (btn(x + 340, ry + 4, 56, 34, "-", C_PAN2, r->tax[k] > -2)) pres_tax_adj(k, -1);
        if (btn(x + 406, ry + 4, 56, 34, "+", C_ACC, r->tax[k] < 2)) pres_tax_adj(k, 1);
    }
    panel(x + 492, y, 476, 270, "COMPTES PUBLICS (PAR AN)");
    { float debtp = r->debt / r->gdp * 100.0f, interest = r->debt * (0.019f + r->spread);
      const char *lab[9] = {"Recettes", "Dépenses totales", "dont charge de la dette", "dont réformes engagées", "Solde", "Déficit", "Dette publique", "Taux d'emprunt", "PIB"};
      char val[9][40];
      sf(val[0], 40, "%s Md€", dec(r->revenue, 0)); sf(val[1], 40, "%s Md€", dec(r->spend, 0)); sf(val[2], 40, "%s Md€", dec(interest, 0)); sf(val[3], 40, "%s%s Md€", r->refcost > 0 ? "+" : "", dec(r->refcost, 0));
      sf(val[4], 40, "%s%s Md€", r->revenue - r->spend >= 0 ? "+" : "", dec(r->revenue - r->spend, 0)); sf(val[5], 40, "%s %% du PIB", dec(r->deficit, 1)); sf(val[6], 40, "%s Md€ (%s %%)", dec(r->debt, 0), dec(debtp, 0));
      sf(val[7], 40, "%s %%", dec((0.019f + r->spread) * 100.0f, 2)); sf(val[8], 40, "%s Md€", dec(r->gdp, 0));
      for (int i = 0; i < 9; i++) { int ry = y + 44 + i * 24; T(x + 508, ry, C_DIM, 13, 0, "%s", lab[i]); TR(x + 952, ry, i == 4 ? (r->revenue < r->spend ? C_RED : C_GRN) : i == 5 ? (r->deficit > 5.5f ? C_RED : r->deficit > 3.5f ? C_YEL : C_GRN) : C_TXT, 13, 1, "%s", val[i]); } }
    panel(x, y + 282, CW, 310, "DÉPENSES PAR MISSION");
    T(x + 16, y + 316, C_DIM, 11, 1, "MISSION"); TR(x + 610, y + 316, C_DIM, 11, 1, "MD€ / AN"); TR(x + 700, y + 316, C_DIM, 11, 1, "NIVEAU");
    for (int i = 0; i < NMIN; i++) {
        int ry = y + 336 + i * 30;
        TF(x + 16, ry + 4, 250, C_TXT, 13, 1, "%s", MIS[i]);
        d_rrect(x + 280, ry + 8, 230, 10, 5, 0x0D1117u); { int bw = 230 * (r->env[i] - 60) / 90; d_rgrad(x + 280, ry + 8, bw < 4 ? 4 : bw, 10, 5, shade(C_ACC, 30), shade(C_ACC, -30)); }
        TR(x + 610, ry + 4, C_TXT, 13, 1, "%s", dec(pres_env_md(i), 0)); TR(x + 700, ry + 4, r->env[i] > 100 ? C_GRN : r->env[i] < 100 ? C_YEL : C_DIM, 13, 1, "%d %%", r->env[i]);
        if (btn(x + 800, ry, 70, 26, "-5 %", C_PAN2, r->env[i] > 60)) pres_env_adj(i, -5);
        if (btn(x + 880, ry, 70, 26, "+5 %", C_ACC, r->env[i] < 150)) pres_env_adj(i, 5);
    }
}

#include "gui_institutions.inc"
static int reform_list_page;
static void pp_ref(void) {
    int x=CX,y=CY;
    if(g.v9.regime==2){
        static int pg,law;pg=cinema_pager(x,y+484,pg,59,10);
        for(int j=0;j<10 && pg*10+j<59;j++){int d=pg*10+j;if(btn(x,y+40+j*42,390,36,laws[d].name,d==law?C_ACC:C_PAN2,1))law=d;}
        T(x,y,C_TXT,20,1,"Réformes par décret");
        for(int k=0;k<5;k++){int yy=y+40+k*79;const char *v=law_option(law,k);
            int open=law<NDOM?!g.pres.ref_st[law]:!LAW_STATE(law-NDOM);
            d_rrect(x+408,yy,540,70,6,open?C_PAN2:C_DIM);T(x+421,yy+6,C_YEL,12,1,"%s",law_camps[k]);
            wrap(x+421,yy+26,514,C_TXT,13,1,v,16,2);
            if(open && clicked(x+408,yy,540,70,v)){ref_begin(law,k-2);LAW_ADOPT(law)=k+1;say(C_GRN,"Décret signé · %s",laws[law].name);}
        }return;
    }
    T(x,y,C_TXT,21,1,"Textes adoptés par le Parlement");
    int rows=0;
    for(int d=0;d<59;d++)if(LAW_VOTE(d))rows++;
    int pg=cinema_pager(x,y+520,reform_list_page,rows,6);reform_list_page=pg;
    if(!rows)T(x,y+65,C_DIM,15,0,"Aucun texte en attente de promulgation.");
    for(int d=0,j=0;d<59;d++)if(LAW_VOTE(d)){
        int row=j++-pg*6;if(row<0 || row>=6)continue;
        int yy=y+45+row*76,k=LAW_VOTE(d)-1;
        T(x,yy,C_TXT,15,1,"%s · %s",laws[d].name,law_camps[k]);
        TF(x,yy+25,610,C_DIM,13,0,"%s",law_option(d,k));
        if(btn(x+630,yy,145,35,"Promulguer",C_GRN,1)){
            ref_begin(d,k-2);LAW_ADOPT(d)=k+1;LAW_VOTE(d)=0;
            if(g.season.trust_pm<100)g.season.trust_pm++;
        }
        if(btn(x+786,yy,150,35,"Refuser",C_RED,1)){
            LAW_VOTE(d)=0;popall(-3);g.pres.pop=pres_total_pop();g.season.trust_pm-=12;trust_check();if(g.pres.pop<20)government_week();
        }
    }

}

static void pp_opin(void) {
    Pres *r = &g.pres; int x = CX, y = CY;
    panel(x, y, 480, 330, "OPINION PAR CATÉGORIE");
    for (int b = 0; b < NBLOC; b++) { int ry = y + 46 + b * 34; TF(x + 16, ry, 190, C_TXT, 12, 0, "%s", BN[b]); bar(x + 214, ry + 4, 190, 10, r->bpop[b]); TR(x + 464, ry, vcol(r->bpop[b]), 13, 1, "%d %%", (int)r->bpop[b]); T(x + 16, ry + 17, C_DIM, 10, 0, "%d %% de l'électorat", BW[b]); }
    panel(x + 492, y, 476, 330, "POPULARITÉ GÉNÉRALE · 52 SEMAINES");
    line_chart(x + 520, y + 50, 424, 250, r->hist_pop, r->hist_n, 0, 100, C_YEL);
    panel(x, y + 342, CW, 250, "BILAN");
    { int best = 0, worst = 0; for (int b = 1; b < NBLOC; b++) { if (r->bpop[b] > r->bpop[best]) best = b; if (r->bpop[b] < r->bpop[worst]) worst = b; }
      T(x + 16, y + 386, C_DIM, 13, 0, "Popularité actuelle"); TR(x + CW - 16, y + 386, vcol(r->pop), 15, 1, "%s %%", dec(r->pop, 1));
      T(x + 16, y + 414, C_DIM, 13, 0, "Soutien le plus fort"); TR(x + CW - 16, y + 414, C_GRN, 13, 1, "%s (%d %%)", BN[best], (int)r->bpop[best]);
      T(x + 16, y + 442, C_DIM, 13, 0, "Soutien le plus faible"); TR(x + CW - 16, y + 442, C_RED, 13, 1, "%s (%d %%)", BN[worst], (int)r->bpop[worst]);
      T(x + 16, y + 470, C_DIM, 13, 0, "Promesses tenues / non tenues"); TR(x + CW - 16, y + 470, C_TXT, 13, 1, "%d / %d", r->kept, r->broken);
      wrap(x + 16, y + 506, CW - 32, C_DIM, 13, 0, "L'opinion réagit à l'état du pays (pouvoir d'achat, emploi, sécurité, santé…), aux impôts, aux réformes que tu lances et aux promesses tenues. Après un état de grâce, l'usure du pouvoir s'installe.", 19, 3); }
}

static void pp_ely(void) {
    Pres *r = &g.pres; int x = CX, y = CY;
    tabs_bar(x, y, 2, ELYTABS, &ely_tab);
    if (g.v9.regime && ely_tab == 1) ely_tab = 0;
    if (ely_tab == 1) { tab_camp(x, y + 44); return; }
    panel(x, y + 44, CW, 230, "MANDAT PRÉSIDENTIEL");
    { int d1 = elec_d1(g.pol.cyc), wk = (d1 - g.day) / 7;
      T(x + 20, y + 90, C_TXT, 18, 1, "Mandat n° %d", r->term_no);
      T(x + 20, y + 122, C_DIM, 13, 0, "Depuis %d semaines (%d ans et %d mois)", r->weeks_in, r->weeks_in / 52, (r->weeks_in % 52) / 4);
      if (g.v9.regime) {
          T(x + 20, y + 146, C_YEL, 13, 1, "%s : aucune élection de fin de mandat.", g.v9.regime == 2 ? "Dictature" : "Présidence à vie");
          T(x + 20, y + 170, C_DIM, 13, 0, "50 réformes disponibles · tu conserves tes activités d'acteur.");
          T(x + 20, y + 194, C_GRN, 13, 1, "Régime en place jusqu'à ta démission ou la fin de ta partie.");
      } else {
          T(x + 20, y + 146, C_DIM, 13, 0, "Prochaine élection présidentielle : %s (dans %d semaines)", datestr(d1), wk < 0 ? 0 : wk);
          T(x + 20, y + 170, C_DIM, 13, 0, "Mandats consécutifs : %d / 2 · 50 réformes disponibles, 10 engagements minimum.", g.pol.terms);
          T(x + 20, y + 194, g.pol.terms >= 2 ? C_RED : C_GRN, 13, 1, "%s", g.pol.terms >= 2 ? "Tu ne peux plus te représenter (limite de deux mandats)." : "Tu peux te représenter : onglet « Réélection »." );
      }
      T(x + 20, y + 226, C_DIM, 12, 0, "Traitement présidentiel : 3 000 € par semaine versés sur ton compte (%s)", eur(g.cash)); }
    panel(x, y + 286, CW, 262, "DÉMISSION ET POUVOIR EXCEPTIONNEL");
    if (g.v9.regime) {
        T(x + 490, y + 332, C_YEL, 16, 1, "%s", g.v9.regime == 2 ? "DICTATURE (VICTOIRE BATTLE ROYALE)" : "PRÉSIDENCE À VIE");
    } else {
        if (btn(x + 495, y + 352, 210, 41, "Présidence à vie", C_YEL, g.v9.battle_year != cur_year())) { br_begin(1); }
        if (btn(x + 716, y + 352, 225, 41, "Dictature : battle royale", C_RED, g.v9.battle_year != cur_year())) { br_begin(2); }
        T(x + 502, y + 405, C_DIM, 11, 0, "Battle royale · 24 adversaires · 1 essai par année civile.");
    }
    wrap(x + 20, y + 330, 450, C_DIM, 13, 0, g.v9.regime ?
        "Tu peux démissionner à tout moment. Tu conserves tes activités artistiques pendant ton règne ; la démission met fin au régime spécial." :
        "Tu peux démissionner à tout moment : tu retrouves ta carrière d'acteur-producteur, avec un gain de notoriété et de prestige lié à ton passage à l'Élysée. Sinon, ton mandat s'achève à la prochaine élection présidentielle.", 19, 4);
    if (!confirm_res) { if (btn(x + 20, y + 430, 260, 42, "Démissionner", C_RED, 1)) confirm_res = 1; }
    else {
        T(x + 20, y + 412, C_RED, 14, 1, "Quitter l'Élysée définitivement ?");
        if (btn(x + 20, y + 436, 200, 42, "Oui, démissionner", C_RED, 1)) { pres_resign(); say(C_YEL, "Tu as quitté l'Élysée."); confirm_res = 0; modal = MD_NONE; nrep = 0; { char b[1]; (void)b; } }
        if (btn(x + 232, y + 436, 120, 42, "Non", C_PAN2, 1)) confirm_res = 0;
    }
}

static void pres_page(void) {
    if (pres_tab != PP_ELY) confirm_res = 0;
    switch (pres_tab) { case PP_HOME: pp_home(); break; case PP_BUDGET: pp_budget(); break; case PP_GOV: if(g.v9.regime==2)pp_ref();else pp_gov(); break; case PP_REF: pp_ref(); break; case PP_OPIN: pp_opin(); break; default: pp_ely(); break; }
}

/* ---------- Modales : crise & réforme ---------- */
static void modal_pev(void) {
    int x, y, w = 700, h = 380; modal_box(w, h, PEVT[ev_id], &x, &y);
    wrap(x + 20, y + 64, w - 40, C_DIM, 14, 0, PEVD[ev_id], 21, 3);
    if (ev_stage == 0) {
        if (btn(x + 20, y + 140, w - 40, 50, PEVA[ev_id], C_ACC, 1)) { pev_choose(ev_id, 1); scpy(ev_res, pn_msg_, 160); ev_stage = 1; }
        if (btn(x + 20, y + 202, w - 40, 50, PEVB[ev_id], C_PAN2, 1)) { pev_choose(ev_id, 2); scpy(ev_res, pn_msg_, 160); ev_stage = 1; }
    } else {
        wrap(x + 20, y + 150, w - 40, C_GRN, 15, 1, ev_res, 22, 3);
        if (btn(x + w - 170, y + h - 56, 150, 38, "OK", C_GRN, 1) || k_enter || k_space || k_esc) { m_click = 0; modal = MD_NONE; after_report(); }
    }
}
static void modal_reform(void) {
    Pres *r = &g.pres; int x, y, w = 820, h = 600; int extra=rf_dom>=NDOM, domain=extra ? XREF[rf_dom-NDOM].domain : rf_dom;
    modal_box(w, h, laws[rf_dom].name, &x, &y);
    T(x + 20, y + 56, C_DIM, 12, 0, "Choisis la réforme à engager (elle ne s'applique qu'après un délai) :");
    for (int k = 0; k < 5; k++) {
        int ry = y + 80 + k * 68, pos = k - 2, hv = hit(x + 20, ry, w - 40, 62), prom = !extra && g.pol.prog[domain] == k + 1;
        d_rgrad(x + 20, ry, w - 40, 62, 8, hv ? 0x273245u : 0x1D2531u, 0x171E28u); d_rframe(x + 20, ry, w - 40, 62, 8, prom ? C_YEL : hv ? POSCOL[k] : 0x2B3546u); d_rrect(x + 20, ry + 8, 5, 46, 2, POSCOL[k]);
        const char *proposal=law_option(rf_dom,k);
        
        T(x+38,ry+7,POSCOL[k],12,1,"%s",law_camps[k]);
        wrap(x + 175, ry + 7, 432, C_TXT, 13, 1, proposal, 18, 2);
        { int c=extra ? XREF[rf_dom-NDOM].cost-pos : PCOST[domain][k]; TR(x + w - 36, ry + 8, c > 0 ? C_YEL : c < 0 ? C_GRN : C_DIM, 13, 1, "%s%d Md€/an", c > 0 ? "+" : "", c); }
        T(x + 38, ry + 42, C_DIM, 11, 0, "capital : %d PC · délai : %d sem. · soutien estimé : %d %%", ref_total_cost(pos, rf_how), ref_weeks(pos), (int)(ref_align(domain, pos) * 100));
        if (prom) pill(x + w - 150, ry + 36, "PROMESSE", C_YEL);
        if (clicked(x + 20, ry, w - 40, 62, proposal)) { pres_reform(rf_dom, pos, rf_how); say(pn_ok_ ? C_GRN : C_RED, "%s", pn_msg_); if (pn_ok_ || rf_how == 2 || r->seats >= 200) modal = MD_NONE; }
    }
    T(x + 20, y + h - 92, C_DIM, 12, 1, "VOIE D'ADOPTION");
    if (btn(x + 20, y + h - 68, 190, 34, "Majorité", rf_how == 0 ? C_ACC : C_PAN2, r->seats >= 289)) rf_how = 0;
    if (btn(x + 222, y + h - 68, 190, 34, "Article 49.3", rf_how == 1 ? C_ACC : C_PAN2, r->seats >= 200)) rf_how = 1;
    if (btn(x + 424, y + h - 68, 190, 34, "Référendum", rf_how == 2 ? C_ACC : C_PAN2, 1)) rf_how = 2;
    if (btn(x + w - 170, y + h - 68, 150, 34, "Fermer", C_PAN2, 1) || close_x(x, y, w)) modal = MD_NONE;
}
