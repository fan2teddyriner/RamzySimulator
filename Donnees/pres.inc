/* pres.inc - mode Président : gestion du pays (budget, fiscalité, gouvernement, Assemblée, réformes, événements).
 * Tous les chiffres sont des ESTIMATIONS DE JEU (ordres de grandeur de la France des années 2020), pas des données officielles. */

static const char *MIS[NMIN] = {"Retraites & solidarités", "Santé", "Éducation & recherche", "Sécurité & justice", "Armées & diplomatie", "Écologie, énergie & transports", "Économie, emploi & logement", "Collectivités & autres"};
static const float MISB[NMIN] = {520, 280, 160, 70, 70, 70, 140, 330};
static const char *MN[NMIN] = {"Économie et Finances", "Intérieur", "Éducation nationale", "Santé", "Transition écologique", "Armées", "Affaires étrangères", "Travail et Solidarités"};
static const char *IXN[NIX] = {"Pouvoir d'achat", "Sécurité", "Santé", "Éducation", "Écologie", "Défense", "Rayonnement", "Logement", "Cohésion sociale"};
static const char *TXN[4] = {"Impôt sur le revenu", "TVA", "Impôt sur les sociétés", "Impôt sur la fortune"};
static const float TXR[4] = {14, 18, 10, 4};                     /* Md€ par cran */
static const int IX_ENV[NIX] = {0, 3, 1, 2, 5, 4, 4, 6, 0};      /* mission qui finance l'indicateur */
static const int IX_MIN[NIX] = {7, 1, 3, 2, 4, 5, 6, 0, 7};      /* ministre responsable */
static const int DSEC[NDOM] = {0, 8, 0, 2, 3, 1, 8, 4, 6, 5, 7, 8};
static const float DG[NDOM] = {0.12f, 0.10f, -0.02f, 0, 0.02f, 0, 0.03f, 0.04f, 0, 0, 0.03f, 0};
static const float DPW[NDOM] = {-1.5f, -2.0f, -2.5f, -1.0f, 0, 0, 0, 0, 0, 0, -1.5f, 0};
static const float BIX[NBLOC][NIX + 1] = {
    {2, 1, 1, 2, 3, 0, 1, 3, 1, 3}, {3, 2, 2, 1, 1, 0, 0, 2, 2, 3}, {2, 2, 2, 2, 2, 1, 2, 2, 1, 2}, {2, 3, 3, 0, 1, 1, 1, 1, 1, 1},
    {3, 2, 3, 0, 1, 0, 0, 1, 2, 1}, {2, 2, 1, 1, 1, 1, 1, 1, 0, 3}, {3, 3, 3, 1, 1, 1, 0, 1, 1, 2}, {2, 1, 3, 3, 2, 0, 1, 1, 3, 2}};
static const float TXP[NBLOC][4] = {{0.5f, 1.0f, 0, 0}, {1.0f, 1.5f, 0, 0}, {1.5f, 1.0f, 0.3f, 0.2f}, {1.0f, 0.8f, 0, 1.5f}, {0.5f, 1.2f, 0, 0.3f}, {1.5f, 1.0f, 2.0f, 1.0f}, {0.8f, 1.4f, 0, 0.2f}, {0.8f, 1.0f, 0, 0}};

#define NPEV 14
static const char *PEVT[NPEV] = {"Grève générale", "Violences urbaines", "Canicule et inondations", "Défiance des marchés", "Scandale ministériel", "Crise internationale", "Épidémie", "Colère sur les prix", "Sommet européen", "Alerte de la Cour des comptes", "Grande usine à saisir", "Flambée du gaz", "Voyage d'État", "Mobilisation étudiante"};
static const char *PEVD[NPEV] = {"Les syndicats appellent à la grève générale contre ta politique.", "Une nuit de violences secoue plusieurs villes : l'opinion attend ta réponse.", "Une vague de chaleur puis des crues dévastent plusieurs régions.", "Les taux d'emprunt de la France s'envolent : les investisseurs doutent.", "Un ministre est mis en cause dans une affaire.", "Un conflit éclate aux portes de l'Union européenne.", "Un virus circule rapidement et sature les hôpitaux.", "Des ronds-points se remplissent : le coût de la vie met les Français en colère.", "Les 27 se réunissent pour décider d'un grand projet commun.", "La Cour des comptes juge la trajectoire des finances publiques insoutenable.", "Un groupe industriel étranger hésite à implanter une immense usine en France.", "Les prix de l'énergie bondissent avant l'hiver.", "Un voyage d'État pourrait rapporter de gros contrats.", "Les universités se mobilisent contre tes choix éducatifs."};
static const char *PEVA[NPEV] = {"Tenir bon (popularité -3, cohésion -)", "État d'urgence et renforts (sécurité +, cohésion -)", "Plan d'urgence de 3 Md€", "Plan d'économies de 8 Md€ (popularité -2)", "Limoger le ministre (capital -3)", "Engager la France (5 Md€, rayonnement +)", "Mesures sanitaires strictes (croissance -)", "Prime exceptionnelle (6 Md€)", "Proposer un pacte ambitieux (capital -5)", "Plan de redressement (-6 Md€, capital +4)", "Subvention de 2 Md€", "Bouclier tarifaire (7 Md€)", "Partir signer des contrats", "Faire des concessions (3 Md€)"};
static const char *PEVB[NPEV] = {"Ouvrir des négociations (4 Md€)", "Appel à l'unité et prévention", "Se contenter des moyens existants (popularité -)", "Rassurer sans réformer (risque sur les taux)", "Le soutenir (popularité -4)", "Miser sur la diplomatie", "Laisser faire (santé -)", "Maintenir la ligne (popularité -)", "Rester en retrait", "Ignorer l'alerte (taux +)", "Laisser faire", "Laisser jouer les prix (inflation +)", "Annuler le voyage", "Rester ferme (popularité -)"};
static const char *PEVR[NPEV][2] = {
    {"Le mouvement s'essouffle mais laisse des traces.", "Accord trouvé : le calme revient, la facture est de 4 Md€."}, {"L'ordre est rétabli, au prix de tensions durables.", "L'appel à l'unité est entendu."},
    {"Les secours sont déployés rapidement.", "Les sinistrés se sentent abandonnés."}, {"Les taux se détendent, mais l'austérité fait grincer.", "Les marchés restent nerveux."},
    {"Réaction jugée salutaire.", "Les Français n'aiment pas ça du tout."}, {"La France est au premier rang. Cela coûte cher.", "Choix prudent, la France se fait discrète."},
    {"Les hôpitaux tiennent, l'économie souffre.", "L'épidémie frappe plus fort que prévu."}, {"Les ronds-points se vident.", "Le mécontentement s'enracine."},
    {"Ton pacte fait date à Bruxelles.", "Tu laisses les autres mener la danse."}, {"Une trajectoire crédible rassure.", "Le message n'est pas passé : les taux montent."},
    {"L'usine s'installe en France : des milliers d'emplois.", "L'usine part chez nos voisins."}, {"Les ménages respirent.", "Les factures grimpent."},
    {"Beaux contrats signés, image renforcée.", "Tu reste à Paris."}, {"Les universités reprennent les cours.", "La fermeté coûte en popularité."}};

static float pres_mult(void) { return g.pres.gdp / 3000.0f; }
static float pres_env_md(int i) { const Pres *r = &g.pres; float aging = i < 2 ? 1.0f + 0.015f * ((float)r->weeks_in / 52.0f) : 1.0f; return MISB[i] * (float)r->env[i] / 100.0f * pres_mult() * aging; }
static void pres_calc(float *rev, float *spd, float *interest) {
    const Pres *r = &g.pres; float rv = 1545.0f * pres_mult(), sp = 0;
    for (int k = 0; k < 4; k++) rv += (float)r->tax[k] * TXR[k] * pres_mult() * (r->tax[k] > 0 ? 0.85f : 0.9f);
    for (int i = 0; i < NMIN; i++) sp += pres_env_md(i);
    float rate = 0.019f + r->spread + r->sh_spread;
    *interest = r->debt * rate; *rev = rv; *spd = sp + *interest + r->refcost;
}
static float pres_total_pop(void) { float s = 0; for (int b = 0; b < NBLOC; b++) s += g.pres.bpop[b] * (float)BW[b]; return s / 100.0f; }
static void popall(float d) { for (int b = 0; b < NBLOC; b++) g.pres.bpop[b] = fclampf(g.pres.bpop[b] + d, 2, 95); }
static void roll_ministers(int lo) { for (int i = 0; i < NMIN; i++) g.pres.minc[i] = rnd(lo, 85); }
#include "institutions.inc"
static void leg_election(void) {
    Pres *r=&g.pres;parliamentary_vote();r->weeks_leg=0;r->leg_show=1;
    msg(CYN "🏛 Élections législatives : ton camp obtient %d sièges sur 577 (majorité à 289)." RST, r->seats);
}
static void pres_start(float share2) {
    quest_event(Q_PRES);
    Pres *r = &g.pres;g.season.forming_cabinet=0;g.season.appointed=g.season.cabinet_count=g.season.invitation=g.season.office=0;g.season.trust_pm=65;memset(g.season.cabinet_party,0,sizeof g.season.cabinet_party);
    if (r->active) { r->term_no++; r->leg_day=g.day+49; r->weeks_in = 0; r->pop = fclampf(r->pop + 6, 0, 100); r->cap = fclampf(r->cap + 30, 0, 100); r->kept = r->broken = 0; for (int d = 0; d < NDOM; d++) r->ref_st[d] = 0; msg(GRN "Un nouveau mandat commence." RST); return; }
    g.season.appointed=g.season.optional=g.season.election=0;
    memset(r, 0, sizeof *r); r->active = 1; r->term_no = 1;
    if (!g.eco.init) economy_init();
    r->gdp = g.eco.gdp; r->debt = g.eco.debt; r->growth = g.eco.growth;
    r->unemp = frnd(7.0f, 8.2f); r->infl = g.eco.infl; r->spread = 0;
    for (int i = 0; i < NMIN; i++) r->env[i] = 100;
    for (int k = 0; k < NIX; k++) r->ix[k] = 55.0f + frnd(-6, 6);
    for (int b = 0; b < NBLOC; b++) r->bpop[b] = fclampf(46.0f + (bloc_appeal(b) - 0.55f) * 50.0f + (share2 - 50.0f) * 0.3f, 18, 75);
    r->pop = pres_total_pop(); r->cap = 60; r->seats = 289; r->leg_day = g.day + 49; r->weeks_leg = 0;
    { float rv, sp, it; pres_calc(&rv, &sp, &it); r->revenue = rv; r->spend = sp; r->deficit = (sp - rv) / r->gdp * 100.0f; }
    r->s_pop = r->pop; r->s_unemp = r->unemp; r->s_def = r->deficit; r->s_debt = r->debt / r->gdp * 100.0f; r->s_growth = r->growth;
    for (int i = 0; i < 52; i++) r->hist_pop[i] = r->pop; r->hist_n = 1;
    g.pol.incumbent = 1;
    msg(YEL "🏛 Passation de pouvoir : tu emménages à l'Élysée. Tu peux poursuivre ta carrière artistique pendant ton mandat." RST);
}
static void pres_end(int reason) {
    Pres *r = &g.pres; if (!r->active) return;
    float bilan = r->pop; economy_sync(); g.v9.regime = 0; r->active = 0; r->leg_show = 0; r->ev_pending = 0;
    ADJ(g.fame, 6 + (bilan - 30) * 0.12f); ADJ(g.prestige, 6 + (bilan - 30) * 0.10f); g.pol.infl = fclampf(g.pol.infl + 12, 0, 100); g.pol.incumbent = 0;
    ADJ(g.mental, reason == 0 ? 8 : -4);
    if (reason == 2) { ADJ(g.health, 10); }
    if (g.pol.stage != ST_IDLE) g.pol.stage = ST_IDLE;
    msg(YEL "🏛 Fin de mandat (%s) : popularité %d %%. Tu retrouves ta vie d'avant." RST, reason == 0 ? "démission" : reason == 2 ? "raisons de santé" : "fin du mandat", (int)bilan);
    if (reason == 0) g.pol.terms = 0;
}
static void new_ballot(void);
static int pres_resign(void) { pres_end(0);new_ballot(); return pn(1, "Tu as démissionné de la présidence."); }

/* ---------- Actions du Président ---------- */
static int pres_env_adj(int i, int d) { Pres *r = &g.pres; int v = r->env[i] + d; if (v < 60 || v > 150) return pn(0, "Limite atteinte (60 % à 150 % du budget de référence)."); r->env[i] = v; return pn(1, "%s : %d %% du budget de référence.", MIS[i], v); }
static int pres_tax_adj(int k, int d) { Pres *r = &g.pres; int v = r->tax[k] + d; if (v < -2 || v > 2) return pn(0, "Limite atteinte."); r->tax[k] = v; return pn(1, "%s : niveau %d.", TXN[k], v); }
static int pres_reshuffle(void) { Pres *r = &g.pres; if (r->cap < 15) return pn(0, "Capital politique insuffisant (15)."); r->cap -= 15; roll_ministers(48); popall(-1.5f); return pn(1, "Remaniement : nouveaux ministres (compétence redistribuée)."); }
static int pres_new_pm(void) { Pres *r = &g.pres; if (r->cap < 25) return pn(0, "Capital politique insuffisant (25)."); r->cap -= 25; roll_ministers(50); popall(-2); r->seats = (int)fclampf((float)(r->seats + rnd(-12, 18)), 40, 420); r->pm_changes++; r->cohab = r->seats < 200; return pn(1, "Nouveau Premier ministre nommé : %d sièges de soutien.", r->seats); }
static int pres_negotiate(void) { Pres *r = &g.pres; if (r->cap < 10) return pn(0, "Capital politique insuffisant (10)."); if (r->seats >= 330) return pn(0, "Ta majorité est déjà très large."); r->cap -= 10; int g_ = rnd(8, 20); r->negotiated_support += g_; refresh_support(); return pn(1, "Négociations avec des députés : +%d sièges.", g_); }
static int pres_dissolve(void) {
    Pres *r = &g.pres; if (r->weeks_leg < 52) return pn(0, "Dissolution impossible moins d'un an après les dernières législatives (%d semaines).", r->weeks_leg);
    if (r->cap < 20) return pn(0, "Capital politique insuffisant (20).");
    r->cap -= 20; popall(-2); leg_election(); return pn(1, "Assemblée dissoute : nouvelles élections, ton camp obtient %d sièges.", r->seats);
}
static float ref_align(int d, int o) { float a = 0; for (int b = 0; b < NBLOC; b++) { float v = 1.0f - fab((float)(o - BID[b][d])) / 2.0f; a += (float)BW[b] * v * (float)BSAL[b][d] / 3.0f; } return a / 100.0f; }
#include "reform_options.inc"
static int ref_cap_cost(int o) { return 8 + 5 * (o < 0 ? -o : o); }
static int ref_weeks(int o) { return 8 + 3 * (o < 0 ? -o : o); }
static void ref_begin(int d, int o) { Pres *r = &g.pres;
    if(d>=NDOM) { int i=d-NDOM;LAW_STATE(i)=1;LAW_WEEKS(i)=ref_weeks(o);LAW_POLICY(i)=o;return; }
    r->ref_st[d] = 1; r->ref_pos[d] = o; r->ref_wk[d] = ref_weeks(o); }
static int ref_total_cost(int o, int how) { return how == 2 ? 25 : how == 1 ? ref_cap_cost(o) + 10 : ref_cap_cost(o); }
static int pres_reform(int d, int o, int how) { /* how : 0 majorité · 1 article 49.3 · 2 référendum */
    Pres *r = &g.pres; int cost = ref_total_cost(o, how);
    if (!r->active || o < -2 || o > 2 || d < 0 || d >= NDOM+NXREF || (d<NDOM ? r->ref_st[d]==1 : LAW_STATE(d-NDOM)!=0)) return pn(0, "Cette réforme est déjà en cours.");
    if (r->cap < cost) return pn(0, "Capital politique insuffisant (%d).", cost);
    if (how == 2) {
        r->cap -= cost; float py = fclampf(15.0f + r->pop * 0.55f + 25.0f * ref_align(d<NDOM ? d : XREF[d-NDOM].domain, o), 5, 90);
        if (rnd(1, 100) <= (int)py) { ref_begin(d, o); return pn(1, "Référendum : le OUI l'emporte (%d %% estimés) ! Réforme lancée.", (int)py); }
        popall(-8); r->cap = fclampf(r->cap - 10, 0, 100); return pn(0, "Référendum : le NON l'emporte (popularité -8).");
    }
    if (how == 0 && r->seats < 289) return pn(0, "Il te manque une majorité absolue : utilise le 49.3 ou le référendum.");
    if (r->seats < 200) return pn(0, "Cohabitation : l'Assemblée bloque tes réformes. Dissous ou passe par référendum.");
    r->cap -= cost;
    if (how == 1 && r->seats < 289 && rnd(1, 100) <= (int)fclampf((289.0f - (float)r->seats) * 0.4f, 4, 40)) {
        roll_ministers(50); popall(-5); r->pm_changes++; r->seats = (int)fclampf((float)(r->seats + rnd(-15, 10)), 40, 420); r->cohab = r->seats < 200;
        return pn(0, "Motion de censure adoptée ! Le gouvernement tombe, la réforme est enterrée.");
    }
    ref_begin(d, o); return pn(1, "Réforme lancée%s : mise en œuvre en %d semaines.", how == 1 ? " par 49.3" : "", ref_weeks(o));
}
static void ref_done(int d) {
    Pres *r = &g.pres; int o = r->ref_pos[d]; r->ref_st[d] = 2;
    if (d == 1) {
        static const int ages[5] = {60, 62, 64, 65, 67};
        g.v9.retirement_age = ages[o + 2];
        msg(YEL "Réforme des retraites : départ volontaire autorisé dès %d ans." RST, g.v9.retirement_age);
    }
    int kept = g.pol.prog[d] ? (g.pol.prog[d] - 3 == o) : 0; if (kept) r->kept++; else r->broken++;
    r->ixb[DSEC[d]] += 4.0f; r->gperm += DG[d] * (float)o; r->ixb[0] += DPW[d] * (float)o * 0.5f; r->refcost += (float)PCOST[d][o + 2];
    for (int b = 0; b < NBLOC; b++) r->rbonus[b] += (float)BSAL[b][d] * (1.0f - fab((float)(o - BID[b][d])) / 2.0f) * 1.6f + (kept ? 0.6f : -1.2f);
    msg(GRN "✔ Réforme « %s » entrée en vigueur (%s)." RST, laws[d].name, kept ? "promesse tenue" : "hors programme");
}
#include "pres_extra.inc"
#include "government.inc"
static int pev_choose(int id, int c) { /* c = 1 ou 2 ; renvoie un message */
    Pres *r = &g.pres;
    switch (id) {
    case 0: if (c == 1) { popall(-3); r->shock[8] -= 6; } else { r->debt += 4; popall(1.5f); r->shock[8] += 3; } break;
    case 1: if (c == 1) { r->shock[1] += 8; popall(2); r->shock[8] -= 4; } else { popall(1); r->shock[1] += 3; r->shock[8] += 2; } break;
    case 2: if (c == 1) { r->debt += 3; r->shock[4] += 5; popall(1.5f); } else { popall(-2.5f); r->shock[4] -= 4; } break;
    case 3: if (c == 1) { r->debt -= 8; r->sh_spread = r->sh_spread > 0.004f ? r->sh_spread - 0.004f : 0; popall(-2); r->shock[8] -= 3; } else { r->sh_spread += 0.004f; r->cap = fclampf(r->cap + 3, 0, 100); } break;
    case 4: if (c == 1) { popall(1); r->cap = fclampf(r->cap - 3, 0, 100); } else popall(-4); break;
    case 5: if (c == 1) { r->debt += 5; r->shock[5] += 4; r->shock[6] += 6; popall(1); } else { r->shock[6] -= 3; popall(-1); } break;
    case 6: if (c == 1) { r->shock[2] += 6; r->sh_growth -= 0.5f; popall(0.5f); } else { r->shock[2] -= 8; popall(-2); } break;
    case 7: if (c == 1) { r->debt += 6; r->shock[0] += 6; popall(2); } else { r->shock[0] -= 5; popall(-2); } break;
    case 8: if (c == 1) { r->cap = fclampf(r->cap - 5, 0, 100); r->shock[6] += 6; popall(0.5f); } else r->cap = fclampf(r->cap + 2, 0, 100); break;
    case 9: if (c == 1) { r->debt -= 6; popall(-1.5f); r->cap = fclampf(r->cap + 4, 0, 100); } else { popall(-1); r->sh_spread += 0.002f; } break;
    case 10: if (c == 1) { r->debt += 2; r->gperm += 0.05f; popall(1); } else popall(-0.5f); break;
    case 11: if (c == 1) { r->debt += 7; r->shock[0] += 4; popall(1.5f); } else { r->sh_infl += 0.6f; r->shock[0] -= 5; popall(-1); } break;
    case 12: if (c == 1) { r->shock[6] += 5; r->gperm += 0.02f; popall(0.5f); } else r->cap = fclampf(r->cap + 2, 0, 100); break;
    default: if (c == 1) { r->debt += 3; r->shock[3] += 4; popall(1); } else { r->shock[3] -= 3; popall(-1.5f); r->shock[8] -= 2; } break;
    }
    return pn(1, "%s", PEVR[id][c - 1]);
}

/* ---------- Semaine présidentielle ---------- */
static void pres_week(void) {
    if(g.pres.pop<20){government_week();return;}
    Pres *r = &g.pres; Pol *p = &g.pol;
    if (!g.v9.regime) pol_week();  /* victoire du Battle Royale : mandat sans élection de fin */
    if (!r->active) return;
    r->s_pop = r->pop; r->s_unemp = r->unemp; r->s_def = r->deficit; r->s_debt = r->debt / r->gdp * 100.0f; r->s_growth = r->growth;
    r->weeks_in++; r->weeks_leg++;
    float years = (float)r->weeks_in / 52.0f;
    pay_p(3000, "Traitement présidentiel");
    /* économie */
    float defp = r->deficit, debtp = r->debt / r->gdp * 100.0f;
    float tg = 1.0f + r->gperm + 0.012f * (r->ix[3] - 55.0f) - 0.10f * (float)r->tax[0] - 0.05f * (float)r->tax[1] - 0.15f * (float)r->tax[2] - 0.04f * (float)r->tax[3]
        + 0.04f * (defp - 5.0f) - (r->spread + r->sh_spread) * 25.0f + (r->pop - 40.0f) * 0.004f + r->sh_growth + frnd(-0.12f, 0.12f);
    r->growth += (tg - r->growth) * 0.04f; r->growth = fclampf(r->growth, -4, 5);
    float tu = 7.6f - 0.9f * (r->growth - 1.0f) - (r->ix[8] - 55.0f) * 0.01f; r->unemp += (tu - r->unemp) * 0.02f; r->unemp = fclampf(r->unemp, 3, 15);
    float ti = 1.6f + 0.2f * (float)r->tax[1] + 0.04f * (defp - 5.0f) + r->sh_infl; r->infl += (ti - r->infl) * 0.05f; r->infl = fclampf(r->infl, -1, 12);
    r->spread = fclampf(0.0002f * (debtp > 110 ? debtp - 110 : 0) + 0.00015f * (defp > 5 ? defp - 5 : 0), 0, 0.06f);
    float rev, spd, intr; pres_calc(&rev, &spd, &intr); r->revenue = rev; r->spend = spd; float D = spd - rev; r->deficit = D / r->gdp * 100.0f;
    r->debt += D / 52.0f; r->gdp *= 1.0f + (r->growth + r->infl) / 5200.0f; if (r->debt < 0) r->debt = 0;
    /* indicateurs sectoriels */
    for (int k = 0; k < NIX; k++) {
        int e = IX_ENV[k]; float need = e < 2 ? 1.0f + 0.015f * years : 1.0f, adeq = ((float)r->env[e] / 100.0f) / need;
        float t = 55.0f + 60.0f * (adeq - 1.0f) + ((float)r->minc[IX_MIN[k]] - 60.0f) * 0.30f + r->ixb[k] + r->shock[k];
        if (k == 0) t += -5.0f * (r->infl - 1.6f) - 1.2f * (float)r->tax[1] - 0.8f * (float)r->tax[0] + 3.0f * (r->growth - 1.0f);
        if (k == 8) t += -(r->unemp - 7.6f) * 2.0f;
        if (k == 6) t += (r->pop - 40.0f) * 0.1f;
        r->ix[k] += (fclampf(t, 5, 95) - r->ix[k]) * 0.05f; r->shock[k] *= 0.985f;
    }
    r->sh_growth *= 0.97f; r->sh_infl *= 0.97f; r->sh_spread *= 0.97f;
    /* popularité par bloc */
    float honey = r->weeks_in * 0.12f; honey = 14.0f - honey; if (honey < 0) honey = 0; float weary = r->weeks_in * 0.03f; if (weary > 10) weary = 10;
    float emp = fclampf(100.0f - (r->unemp - 4.0f) * 12.0f, 5, 95);
    for (int b = 0; b < NBLOC; b++) {
        float num = 0, den = 0;
        for (int k = 0; k < NIX; k++) { num += BIX[b][k] * (r->ix[k] - 55.0f); den += BIX[b][k]; }
        num += BIX[b][NIX] * (emp - 55.0f); den += BIX[b][NIX];
        float pain = 0; for (int k = 0; k < 4; k++) pain += (float)r->tax[k] * TXP[b][k];
        float tgt = 50.0f + num / den * 0.9f + r->rbonus[b] + honey - weary - 2.2f * pain;
        if (r->seats < 200) tgt -= 3;
        r->bpop[b] += (fclampf(tgt, 5, 90) - r->bpop[b]) * 0.06f; r->rbonus[b] *= 0.995f;
    }
    r->pop = pres_total_pop(); r->cap = fclampf(r->cap + 1.0f + 0.012f * r->pop, 0, 100);
    for (int i = 51; i > 0; i--) r->hist_pop[i] = r->hist_pop[i - 1]; r->hist_pop[0] = r->pop; if (r->hist_n < 52) r->hist_n++;
    /* réformes */
    for (int d = 0; d < NDOM; d++) if (r->ref_st[d] == 1 && --r->ref_wk[d] <= 0) ref_done(d);
    pres_extra_week();
    /* législatives, Assemblée */
    if (g.v9.regime!=2 && r->leg_day > 0 && g.day >= r->leg_day) { r->leg_day = 0; leg_election(); }
    refresh_support();
    /* événements */
    if (!r->ev_pending && chance(13)) r->ev_pending = rnd(0, NPEV - 1) + 1;
    if (r->pop < 20) r->low_weeks++; else r->low_weeks = 0;
    if (r->low_weeks == 12) msg(RED "📉 Les appels à la démission se multiplient (popularité sous 20 %% depuis 12 semaines)." RST);
    /* santé / moral */
    ADJ(g.mental, r->pop < 30 ? -0.6f : r->pop > 50 ? 0.3f : -0.1f); ADJ(g.health, -0.12f); ADJ(g.fame, 0.03f);
    if (g.health <= 0) { g.health = 25; pres_end(2); return; }
    msg(CYN "Popularité %d %% (%s%d) · chômage %s %% · déficit %s %% du PIB · dette %d %%." RST, (int)r->pop, r->pop >= r->s_pop ? "+" : "", (int)(r->pop - r->s_pop), dec(r->unemp, 1), dec(r->deficit, 1), (int)(r->debt / r->gdp * 100.0f));
    (void)p;
}
