/* debate.inc - débat télévisé : moteur de combat verbal + chatbot adversaire écrit de zéro (aucune API, aucun modèle externe).
 *
 * Le chatbot fonctionne en 4 étapes, toutes locales :
 *   1. NLU  : le texte tapé est normalisé (minuscules, accents retirés) puis analysé avec des lexiques (12 domaines du programme,
 *             intentions : attaque, proposition, chiffres, émotion, question, insulte), et comparé aux mesures du programme
 *             du joueur et de l'adversaire (recouvrement de mots) ;
 *   2. SCORE: la force de l'argument dépend de sa longueur, de sa pertinence, du thème imposé, de l'écart entre le programme
 *             adverse et les attentes de l'électorat, de la cohérence / du chiffrage du programme du joueur, de la fatigue (répétitions) ;
 *   3. RÉPLIQUE : l'adversaire répond avec des gabarits à trous remplis par SES positions (données du jeu) et par les points faibles
 *             réels du programme du joueur (coût, incohérence, mesure impopulaire, bilan si sortant), avec mémoire anti-répétition ;
 *   4. PV   : chaque réplique inflige des dégâts ; parades, combos et coups critiques ; K.O. ou victoire aux points après 5 minutes.
 * AVERTISSEMENT : fan-game / parodie. L'adversaire est présenté par son PARTI et ne parle qu'avec les positions simplifiées du jeu :
 * aucune réplique n'est prêtée à une personnalité réelle. */

#define DEB_DUR 300000u
enum { DS_NONE, DS_PICK, DS_INTRO, DS_LIVE, DS_KO, DS_RESULT };
typedef struct { signed char who; int dmg; char t[250]; char tag[20]; } DLine;
typedef struct { int on, x, y; unsigned t0; int v; col c; int big; } DFx;
typedef struct { int dom, atk, dfn, num, emo, ins, qst, words, cown, copp, dup; float power; } DPr;

static struct {
    int stage, round, opp, sel;
    unsigned t0, now, last_msg, end_t, ai_next, last_ai_atk;
    float hp[2], lag[2]; unsigned lag_t[2], last_tick;
    int theme, nthemes, themes_used, warned;
    DLine log[40]; int nlog;
    int pend; unsigned pa_at, pb_at; char pa[250], pb[250]; float pb_dmg; int pb_dom;
    int parry_open, atk_dom; float atk_dmg; int combo; unsigned combo_t;
    int hist_dom[3]; unsigned hist_h[3]; int last_ad[2];
    unsigned used[24];
    float dealt, taken; int parries, bestcombo, nmsg, ncrit;
    float skill; int tribun;
    unsigned knock_t[2], flash_t[2];
    DFx fx[10];
    char banner[28]; unsigned banner_t; col banner_c;
    char input[200], quick[200]; int confirm_quit, forfeit;
    int kind; float eff, bonus, poll0, poll1;
    float ideal[NDOM+9], sal[NDOM+9]; int inited;
} DBT;

/* ---------- Outils texte ---------- */
static const char *deb_find(const char *h, const char *n) {
    int ln = slen(n); if (!ln) return h;
    for (; *h; h++) { int k = 0; while (k < ln && h[k] == n[k]) k++; if (k == ln) return h; }
    return 0;
}
static void deb_fold(const char *s, char *o, int cap) {   /* minuscules, sans accents, tout ce qui n'est pas lettre/chiffre -> espace */
    int n = 0; o[n++] = ' ';
    while (*s && n < cap - 8) {
        unsigned char c = (unsigned char)*s; char r = 0; int adv = 1;
        if (c < 0x80) { if (c >= 'A' && c <= 'Z') c = (unsigned char)(c + 32);
            if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '%' || c == '?' || c == '!') r = (char)c; }
        else if (c == 0xC3 && s[1]) { unsigned char d = (unsigned char)s[1]; adv = 2;
            if (d >= 0xA0 && d <= 0xA5) r = 'a'; else if (d == 0xA7) r = 'c'; else if (d >= 0xA8 && d <= 0xAB) r = 'e'; else if (d >= 0xAC && d <= 0xAF) r = 'i';
            else if (d >= 0xB2 && d <= 0xB6) r = 'o'; else if (d >= 0xB9 && d <= 0xBC) r = 'u'; else if (d == 0xBF) r = 'y';
            else if (d >= 0x80 && d <= 0x85) r = 'a'; else if (d == 0x87) r = 'c'; else if (d >= 0x88 && d <= 0x8B) r = 'e'; else if (d >= 0x8C && d <= 0x8F) r = 'i';
            else if (d >= 0x92 && d <= 0x96) r = 'o'; else if (d >= 0x99 && d <= 0x9C) r = 'u'; }
        else if (c == 0xC5 && s[1] == (char)0x93) { adv = 2; o[n++] = 'o'; r = 'e'; }
        else if (c == 0xE2 && s[1] == (char)0x82 && s[2] == (char)0xAC) { adv = 3; o[n++] = ' '; o[n++] = 'e'; o[n++] = 'u'; o[n++] = 'r'; o[n++] = 'o'; r = ' '; }
        else adv = c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4;
        for (int i = 0; i < adv && *s; i++) s++;
        if (r) o[n++] = r; else if (o[n - 1] != ' ') o[n++] = ' ';
    }
    if (o[n - 1] != ' ') o[n++] = ' ';
    o[n] = 0;
}
static const char *deb_lc(const char *s) {   /* passe la 1re lettre en minuscule (sauf sigle : « VIe », « UE ») */
    static char b[6][160]; static int k; char *o = b[k++ % 6]; scpy(o, s, 160);
    unsigned char c0 = (unsigned char)o[0], c1 = (unsigned char)o[1];
    if (c0 >= 'A' && c0 <= 'Z' && !(c1 >= 'A' && c1 <= 'Z') && !(c0 == 'V' && c1 == 'e' && o[2] == ' ')) o[0] = (char)(c0 + 32);
    else if (c0 == 0xC3 && c1 == 0x89) o[1] = (char)0xA9;
    return o;
}
static const char *const DOMP[NDOM] = {"la fiscalité", "le travail et les retraites", "le pouvoir d'achat", "la santé", "l'éducation", "la sécurité et la justice", "l'immigration",
    "l'écologie et l'énergie", "l'Europe", "la défense et l'international", "le logement", "les institutions"};
static const char *deb_domlc(int d) { return d<NDOM?DOMP[d]:topic_name(d); }   /* « la santé », « l'Europe »... (avec l'article) */
static unsigned deb_hash(const char *s) { unsigned h = 5381u; for (; *s; s++) h = h * 33u + (unsigned char)*s; return h; }
#define DNP(a) ((int)(sizeof(a) / sizeof((a)[0])))
static const char *deb_pick(int cat, const char *const *pool, int n) {   /* gabarit au hasard, sans répéter tant qu'il en reste */
    unsigned all = n >= 32 ? 0xFFFFFFFFu : ((1u << n) - 1u), *u = &DBT.used[cat]; int k, t = 0;
    if ((*u & all) == all) *u = 0;
    do { k = rnd(0, n - 1); } while (((*u >> k) & 1u) && ++t < 60);
    *u |= 1u << k; return pool[k];
}

/* ---------- Données de l'électorat et des positions ---------- */
static void deb_tables(void) {
    if (DBT.inited) return;
    for (int d = 0; d < NDOM+9; d++) {
        float num = 0, den = 0;
        for (int b = 0; b < NBLOC; b++) { float w = (float)BW[b] * (float)BSAL[b][topic_domain(d)]; num += w * (float)BID[b][topic_domain(d)]; den += w; }
        DBT.ideal[d] = den > 0 ? num / den : 0; DBT.sal[d] = den / 300.0f;
    }
    DBT.inited = 1;
}
static float deb_pp(int d) { return (*topic_choice(d)) ? (float)((*topic_choice(d)) - 3) : 0.0f; }
static float deb_po(int d) { return party_pos(DBT.opp, d); }
static float deb_align_p(int d) { return 1.0f - fab(deb_pp(d) - DBT.ideal[d]) / 4.0f; }   /* 1 = proche des attentes des Français */
static float deb_align_o(int d) { return 1.0f - fab(deb_po(d) - DBT.ideal[d]) / 4.0f; }
static const char *deb_mp(int d) { int k = (*topic_choice(d)) ? (*topic_choice(d)) - 1 : 2; return topic_option(d,k); }
static const char *deb_mo(int d) { int k = iround(deb_po(d)) + 2; k = k < 0 ? 0 : k > 4 ? 4 : k; return topic_option(d,k); }
static int deb_gapn(int opp) { int n = 0; int sv = DBT.opp; DBT.opp = opp; for (int d = 0; d < NDOM+9; d++) if (fab(deb_pp(d) - deb_po(d)) >= 3.0f) n++; DBT.opp = sv; return n; }

/* ---------- NLU : lexiques ---------- */
static const char *const LEX[NDOM+9][16] = {
    {" impot", " fiscal", " taxe", " taxer", " isf", " fortune", " riches", " flat tax", " cotisation", " tranche", " evasion", " bouclier", 0},
    {" retraite", " travail", " chomage", " emploi", " 35 heures", " heures", " salarie", " licenci", " cdi", " penibilit", " 62 ans", " 64 ans", " 65 ans", 0},
    {" smic", " salaire", " pouvoir d achat", " prix", " inflation", " rsa", " allocation", " prime", " social", " minima", " carburant", " courses", " factures", 0},
    {" sante", " hopita", " medecin", " soignant", " infirmi", " secu", " urgences", " deserts medicaux", " mutuelle", " malade", " medicament", 0},
    {" ecole", " educat", " enseignant", " prof ", " profs", " eleve", " college", " lycee", " universit", " etudiant", " scolaire", 0},
    {" securite", " police", " policier", " gendarm", " justice", " prison", " delinquan", " crime", " violence", " peine", " insecurite", " narco", " drogue", " terroris", 0},
    {" immigr", " migrant", " frontiere", " regularis", " expuls", " oqtf", " asile", " etranger", " droit du sol", " naturalis", " clandestin", 0},
    {" ecolog", " climat", " nucleaire", " renouvelable", " eolien", " solaire", " energie", " carbone", " pollution", " transition", " environnement", " zfe", " petrole", 0},
    {" europe", " ue ", " bruxelles", " euro ", " traite", " schengen", " souverain", " frexit", " otan europe", 0},
    {" defense", " armee", " otan", " ukraine", " guerre", " militaire", " russie", " diplomatie", " service national", " conscription", 0},
    {" logement", " loyer", " hlm", " proprietaire", " locataire", " immobilier", " sru", " construction", " hebergement", 0},
    {" institution", " constitution", " republique", " referendum", " proportionnelle", " parlement", " depute", " senat", " 49 3", " cumul", " constituante", " democratie", " mandat", 0},
{" cinema"," film"," tournage",0},{" culture"," spectacle"," musee",0},{" sport"," club"," stade",0},{" association"," benevol",0},{" bandit"," mafia"," trafic",0},{" cheveu"," chevelure"," coiffure",0},{" corruption"," pot de vin",0},{" racisme"," raciste"," discrimination",0},{" guerre"," conflit arme"," cessez",0}};
static const char *const L_ATK[] = {" mensonge", " menti", " menteur", " faux", " irresponsable", " incompetent", " echec", " bilan", " catastroph", " dangereu", " hypocri", " scandale", " honte",
    " vous avez", " votre programme", " votre projet", " vous proposez", " vous voulez", " vous etes", " pas finance", " irrealiste", " utopi", " demagog", " promesses", " naif", " ruine", " cout", " qui paie", " qui va payer", " contradict", " incoherent", " critique", " attaque", 0};
static const char *const L_DFN[] = {" je propose", " je ferai", " je veux", " nous allons", " mon programme", " mon projet", " ma proposition", " je m engage", " mon plan", " je vais", " je souhaite", " notre projet", " je creerai", " je baisserai", " j augmenterai", " je supprimerai", " je rendrai", " mes mesures", " ma mesure", 0};
static const char *const L_NUM[] = {" milliard", " million", " %", " pour cent", " euros", " md ", " chiffr", " finance", " budget", " deficit", " dette", " pib", " statistique", " etude", 0};
static const char *const L_EMO[] = {" francais", " famille", " enfant", " colere", " espoir", " dignite", " souffr", " peur", " avenir", " jeunesse", " respect", " courage", " ensemble", " fierte", " nation", " patrie", " solidarite", " humain", " vie quotidienne", " quotidien", 0};
static const char *const L_INS[] = {" idiot", " imbecile", " connard", " debile", " ferme la", " ta gueule", " merde", " salaud", " pourri", " ordure", " minable", " taisez vous", " cretin", " abruti", 0};
static int deb_any(const char *f, const char *const *lex) { for (int k = 0; lex[k]; k++) if (deb_find(f, lex[k])) return 1; return 0; }
static int deb_overlap(const char *f, const char *measure) {   /* mots (>= 5 lettres) de la mesure retrouvés dans le texte */
    char mf[260], pat[40]; int n = 0; deb_fold(measure, mf, 260);
    for (const char *p = mf; *p; ) {
        while (*p == ' ') p++;
        int k = 0; while (p[k] && p[k] != ' ') k++;
        if (k >= 5 && k < 36) { pat[0] = ' '; for (int i = 0; i < k - 1 && i < 6; i++) pat[1 + i] = p[i]; pat[1 + (k - 1 < 6 ? k - 1 : 6)] = 0; if (deb_find(f, pat)) n++; }   /* radical de 6 lettres : tolère pluriels et conjugaisons */
        p += k;
    }
    return n;
}
static void deb_parse(const char *txt, DPr *o, char *f) {
    memset(o, 0, sizeof *o); deb_fold(txt, f, 260); o->dom = -1;
    int best = 0;
    for (int d = 0; d < NDOM+9; d++) { int s = 0; for (int k = 0; LEX[d][k]; k++) if (deb_find(f, LEX[d][k])) s++; if (!s) continue; s = s * 2 + (d == DBT.theme); if (s > best) { best = s; o->dom = d; } }
    o->atk = deb_any(f, L_ATK); o->dfn = deb_any(f, L_DFN); o->emo = deb_any(f, L_EMO); o->ins = deb_any(f, L_INS); o->qst = deb_find(txt, "?") != 0;
    o->num = deb_any(f, L_NUM); for (const char *p = f; *p; p++) if (*p >= '0' && *p <= '9') { o->num = 1; break; }
    { int w = 0, in = 0; for (const char *p = f; *p; p++) { if (*p != ' ' && !in) { w++; in = 1; } else if (*p == ' ') in = 0; } o->words = w; }
    if (o->dom >= 0) { o->cown = deb_overlap(f, deb_mp(o->dom)) >= 2; o->copp = deb_overlap(f, deb_mo(o->dom)) >= 2; }
    /* force brute de l'argument (0..1,1) */
    float lenf = o->words < 2 ? 0.10f : o->words < 4 ? 0.28f : o->words < 7 ? 0.50f : o->words < 12 ? 0.68f : o->words <= 35 ? 0.80f : 0.72f, p = lenf;
    if (o->dom >= 0) { p += 0.10f; if (o->dom == DBT.theme) p += 0.08f; if (o->atk) p += 0.06f; if (o->dfn) p += 0.05f; } else p -= 0.12f;
    if (o->cown) p += 0.12f; if (o->copp) p += 0.10f;
    if (o->num && (o->dom >= 0 || deb_find(f, " budget") || deb_find(f, " finance"))) p += prog_cost_pen() > 0.5f ? 0.0f : 0.09f;
    if (o->emo) p += o->dom >= 0 ? 0.05f : 0.0f;
    if (o->qst) p *= 0.88f;
    o->power = o->ins ? 0.0f : fclampf(p, 0.0f, 1.15f);
}

static int deb_blunder(DPr *p,const char *f){
    int absurd=deb_find(f," amour") || deb_find(f," aime ton") || deb_find(f," epouse") || deb_find(f," amoureux") || deb_find(f," licorne");
    return (absurd || (p->dom<0 && !p->atk && !p->dfn && !p->num && !p->emo)) && !chance(15)?(absurd?9:5):0;
}
/* ---------- Journal, effets ---------- */
static void deb_log(int who, const char *t, int dmg, const char *tag) {
    if (DBT.nlog >= 40) { for (int i = 1; i < 40; i++) DBT.log[i - 1] = DBT.log[i]; DBT.nlog = 39; }
    DLine *l = &DBT.log[DBT.nlog++]; l->who = (signed char)who; l->dmg = dmg; scpy(l->t, t, 250); scpy(l->tag, tag ? tag : "", 20);
}
static void deb_banner(const char *s, col c) { scpy(DBT.banner, s, 28); DBT.banner_t = DBT.now; DBT.banner_c = c; }
static void deb_fx(int x, int y, int v, col c, int big) {
    int k = 0; for (int i = 0; i < 10; i++) if (!DBT.fx[i].on || DBT.now - DBT.fx[i].t0 > 1200) { k = i; break; }
    DBT.fx[k].on = 1; DBT.fx[k].x = x; DBT.fx[k].y = y; DBT.fx[k].t0 = DBT.now; DBT.fx[k].v = v; DBT.fx[k].c = c; DBT.fx[k].big = big;
}
static void deb_hit(int who, float dmg, int big) {   /* who : 0 = joueur touché, 1 = adversaire touché */
    if (dmg <= 0) return;
    DBT.hp[who] -= dmg; if (DBT.hp[who] < 0) DBT.hp[who] = 0;
    DBT.lag_t[who] = DBT.now; DBT.knock_t[who] = DBT.now; DBT.flash_t[who] = DBT.now;
    if (who) DBT.dealt += dmg; else DBT.taken += dmg;
    deb_fx(who ? 880 : 320, 150, iround(dmg), who ? C_GRN : C_RED, big);
    snd(SN_HIT, 4);
}

/* ---------- Chatbot : attaques de l'adversaire ---------- */
static const char *const P_POS[] = {"Sur %s, vous proposez : %s. Les %s n'y trouveront pas leur compte.", "Votre ligne sur %s : %s. Cela ne passera pas auprès des %s.",
    "Regardons %s : %s. Les %s méritent mieux.", "Sur %s, « %s » : êtes-vous sûr que les %s vous suivent ?"};
static const char *const P_COST[] = {"Votre programme coûte %d milliards d'euros par an. Qui paie ?", "%d milliards de dépenses par an : où est le financement ?", "Vos promesses coûtent %d Md€ par an : impôts, dette, ou les deux ?"};
static const char *const P_SAVE[] = {"Vous annoncez %d milliards d'économies par an : sur le dos de qui ?", "%d Md€ d'économies par an : quels services allez-vous sacrifier ?"};
static const char *const P_INC[] = {"Votre programme se contredit : on ne peut pas tout promettre à la fois.", "Cohérence ? Vos propres mesures se heurtent les unes aux autres.", "Vous cumulez des promesses incompatibles entre elles."};
static const char *const P_EXP[] = {"Diriger le pays n'est pas un rôle de composition : quelle est votre expérience ?", "Gouverner s'apprend. Où avez-vous fait vos preuves ?", "La politique n'est pas un plateau de tournage.", "Vous n'avez jamais exercé de responsabilité d'État : est-ce le moment d'apprendre ?"};
static const char *const P_REC[] = {"Votre bilan parle de lui-même : chômage à %s %%, dette à %d %% du PIB.", "Après votre mandat : %s %% de chômage et une dette à %d %% du PIB. Que répondez-vous ?"};
static const char *const P_THM[] = {"Sur %s, que proposez-vous concrètement ?", "Revenons à %s : où sont vos mesures ?", "Les Français attendent des réponses sur %s. Les vôtres ?"};
static const char *const P_IDLE[] = {"Vous ne dites rien ? ", "Le silence est un aveu. ", "Je vois que vous cherchez vos mots. ", "Je vous laisse un instant pour réfléchir. "};
static float deb_attack(char *B, int *odom, int pdom) {   /* choisit la meilleure attaque contre le programme du joueur ; renvoie la gravité (0.2..1.2) */
    float bs = -1, sev = 0.35f; int kind = -1, kd = 0; const Pol *p = &g.pol; float cost = (float)prog_cost();
    for (int d = 0; d < NDOM+9; d++) {
        float s = 0.30f + 0.90f * (fab(deb_pp(d) - DBT.ideal[d]) / 4.0f) * (0.5f + DBT.sal[d]) + 0.15f * deb_align_o(d), w = s;
        if (d == DBT.theme) w *= 1.4f; if (d == DBT.last_ad[0] || d == DBT.last_ad[1]) w *= 0.5f; if (d == pdom) w *= 1.15f;
        w *= frnd(.98f,1.02f); if (w > bs) { bs = w; sev = s; kind = 0; kd = d; }
    }
    { float s, w;
      if (cost > 35) { s = 0.45f + fclampf((cost - 35) / 120.0f, 0, 0.6f) + 0.12f * prog_cost_pen(); w = s * frnd(0.8f, 1.2f); if (w > bs) { bs = w; sev = s; kind = 1; } }
      else if (cost < -35) { s = 0.40f + fclampf((-cost - 35) / 140.0f, 0, 0.4f); w = s * frnd(0.8f, 1.2f); if (w > bs) { bs = w; sev = s; kind = 2; } }
      if (prog_incoh() > 0.5f) { s = 0.50f + 0.1f * fclampf(prog_incoh(), 0, 3); w = s * frnd(0.8f, 1.2f); if (w > bs) { bs = w; sev = s; kind = 3; } }
      if (!p->incumbent && stature() < 50.0f) { s = 0.40f + (50.0f - stature()) / 120.0f; w = s * frnd(0.8f, 1.2f); if (w > bs) { bs = w; sev = s; kind = 4; } }
      if (p->incumbent) { float ratio = g.pres.gdp > 0 ? g.pres.debt / g.pres.gdp : 1.0f;
          s = 0.35f + fclampf((g.pres.unemp - 7.0f) / 8.0f, 0, 0.4f) + fclampf(ratio - 1.0f, 0, 0.3f) + (g.pres.growth < 1.0f ? 0.15f : 0) + (g.pres.broken > g.pres.kept ? 0.2f : 0);
          w = s * frnd(0.9f, 1.3f); if (w > bs) { bs = w; sev = s; kind = 5; } } }
    *odom = DBT.theme; B[0] = 0;
    switch (kind) {
    case 1: sf(B, 250, deb_pick(6, P_COST, DNP(P_COST)), (int)cost); break;
    case 2: sf(B, 250, deb_pick(7, P_SAVE, DNP(P_SAVE)), (int)-cost); break;
    case 3: scpy(B, deb_pick(8, P_INC, DNP(P_INC)), 250); break;
    case 4: scpy(B, deb_pick(9, P_EXP, DNP(P_EXP)), 250); break;
    case 5: sf(B, 250, deb_pick(10, P_REC, DNP(P_REC)), dec(g.pres.unemp, 1), (int)(g.pres.gdp > 0 ? g.pres.debt / g.pres.gdp * 100.0f : 100.0f)); break;
    case 0: { int wb = 0; float wv = -1; for (int b = 0; b < NBLOC; b++) { float v = (float)BSAL[b][topic_domain(kd)] * fab(deb_pp(kd) - (float)BID[b][topic_domain(kd)]); if (v > wv) { wv = v; wb = b; } }
        sf(B, 250, deb_pick(5, P_POS, DNP(P_POS)), deb_domlc(kd), deb_lc(deb_mp(kd)), deb_lc(BN[wb])); *odom = kd; DBT.last_ad[1] = DBT.last_ad[0]; DBT.last_ad[0] = kd; break; }
    default: sf(B, 250, deb_pick(11, P_THM, DNP(P_THM)), deb_domlc(DBT.theme)); sev = 0.35f; break;
    }
    if (kind > 0) *odom = DBT.theme;
    return fclampf(sev, 0.2f, 1.2f);
}

/* ---------- Chatbot : réaction à la phrase du joueur ---------- */
static const char *const P_INS[] = {"Restons dignes : les Français nous regardent.", "Les insultes ne remplacent pas les arguments.", "Cela en dit long sur votre sang-froid."};
static const char *const P_OP_S[] = {"Argument entendu, mais ", "Vous marquez un point, cependant ", "Belle attaque. Pourtant ", "Je reconnais la force du propos, mais "};
static const char *const P_OP_M[] = {"Je vous réponds : ", "Permettez-moi de corriger. ", "Vous faites erreur. ", "Ce n'est pas si simple. "};
static const char *const P_OP_W[] = {"C'est tout ce que vous avez ? ", "Vous restez dans les généralités. ", "Je m'attendais à mieux. ", "Les Français attendent plus de précision. "};
static const char *const P_OP_T[] = {"Les Français ne sont pas dupes. ", "On ne gouverne pas avec des slogans. ", "Je vais vous dire les choses telles qu'elles sont. "};
static const char *const P_STANCE[] = {"Sur %s, ma ligne est claire : %s.", "Concrètement, sur %s : %s.", "Mon projet sur %s ? %s.", "Pour %s, je m'engage à ceci : %s."};
static const char *const P_EMO[] = {"Les grandes envolées ne font pas un programme. ", "Je partage l'émotion, mais l'émotion ne finance rien. ", "Beau discours : et les mesures concrètes ? "};
static const char *const P_NUM[] = {"Ces chiffres, d'où sortent-ils ? ", "Vous jonglez avec les milliards : lesquels, au juste ? ", "Les chiffres, parlons-en. "};
static const char *const P_OFF[] = {"Vous éludez. Le thème du moment, c'est %s.", "Revenons au sujet : %s. Qu'avez-vous à dire ?", "Vous ne répondez pas à la question posée : %s."};
static const char *const P_DUP[] = {"Vous vous répétez. ", "Je crois que vous tournez en rond. "};
static const char *const P_QST[] = {"Je réponds sans détour. ", "Bonne question, voici ma réponse. "};
static void deb_cat3(char *out, const char *op, const char *st, const char *gp) {   /* ouverture + position (+ conclusion) ; minuscule si la phrase continue */
    int n = slen(op); char c = n >= 2 ? op[n - 2] : '.'; if (c == '.' || c == '?' || c == '!' || c == ':') sf(out, 250, "%s%s%s%s", op, st, gp[0] ? " " : "", gp);
    else sf(out, 250, "%s%s%s%s", op, deb_lc(st), gp[0] ? " " : "", gp);
}
static void deb_compose(const DPr *pp, int idle) {
    char *A = DBT.pa, *B = DBT.pb; A[0] = B[0] = 0; DBT.pb_dmg = 0; int d = pp ? pp->dom : -1; char tmp[250];
    if (idle) scpy(A, deb_pick(12, P_IDLE, DNP(P_IDLE)), 250);
    else if (pp->ins) { scpy(A, deb_pick(0, P_INS, DNP(P_INS)), 250); return; }
    else {
        const char *op = pp->power >= 0.62f ? deb_pick(1, P_OP_S, DNP(P_OP_S)) : pp->power >= 0.35f ? deb_pick(2, P_OP_M, DNP(P_OP_M)) : deb_pick(3, P_OP_W, DNP(P_OP_W));
        if (pp->power >= 0.62f && DBT.tribun && chance(40)) op = deb_pick(13, P_OP_T, DNP(P_OP_T));
        if (pp->dup) scpy(A, deb_pick(14, P_DUP, DNP(P_DUP)), 250);
        else if (d < 0) { sf(A, 250, deb_pick(15, P_OFF, DNP(P_OFF)), deb_domlc(DBT.theme)); if (pp->emo) { scpy(tmp, deb_pick(16, P_EMO, DNP(P_EMO)), 250); scat(tmp, A, 250); scpy(A, tmp, 250); } }
        else {
            int gap = (int)(fab(deb_pp(d) - deb_po(d)) + 0.5f); char st[250], gp[200];
            sf(st, 250, deb_pick(4, P_STANCE, DNP(P_STANCE)), deb_domlc(d), deb_lc(deb_mo(d)));
            if (gap <= 0) scpy(gp, "Sur le fond, nous nous rejoignons : seuls les moyens nous séparent.", 200);
            else if (gap == 1) scpy(gp, "Nos approches diffèrent, sans être irréconciliables.", 200);
            else if (gap == 2) scpy(gp, "Nos visions s'opposent nettement.", 200);
            else sf(gp, 200, "Nous sommes aux antipodes : vous défendez « %s ».", deb_mp(d));
            if (pp->dfn && !pp->atk) { sf(A, 250, "Votre proposition sur %s ? « %s ». %s", deb_domlc(d), deb_mp(d), deb_align_p(d) < 0.62f ? "Elle est loin des attentes des Français." : "Séduisante sur le papier. Mais qui paie ?"); }
            else if (pp->qst) { deb_cat3(A, deb_pick(17, P_QST, DNP(P_QST)), st, ""); }
            else if (pp->num && !pp->atk) { sf(A, 250, "%s%s", deb_pick(18, P_NUM, DNP(P_NUM)), prog_cost() > 35 ? "Votre propre programme est chiffré à plus de 35 milliards par an." : st); }
            else if (pp->emo && !pp->atk && pp->words < 12) { deb_cat3(A, deb_pick(16, P_EMO, DNP(P_EMO)), st, ""); }
            else { deb_cat3(A, op, st, gp); if (slen(A) > 235) deb_cat3(A, op, st, ""); }
        }
    }
    { int bd = 0; float sev = deb_attack(B, &bd, d), stg = idle ? 0.0f : fclampf(pp->power, 0, 1);
      float theme = bd == DBT.theme ? 1.15f : 1.0f, shield = 1.0f - fclampf(g.act * 0.0012f + (g.mental - 50.0f) * 0.0015f, -0.12f, 0.18f), dmg;
      dmg = 6.6f * DBT.skill * sev * theme * shield * (1.0f - 0.45f * stg) * 1.0f;
      if (idle) dmg *= 1.15f; else if (pp->dup) dmg *= 1.2f;
      DBT.pb_dmg = fclampf(dmg, 1.0f, 20.0f); DBT.pb_dom = bd; }
}

/* ---------- Thèmes imposés par le modérateur ---------- */
static void deb_next_theme(void) {
    float tot = 0, w[NDOM+9]; for (int d = 0; d < NDOM+9; d++) { w[d] = (DBT.themes_used >> d & 1) ? 0.0f : DBT.sal[d] + 0.25f * fab(deb_pp(d) - deb_po(d)); tot += w[d]; }
    if (tot <= 0) { DBT.themes_used = 0; for (int d = 0; d < NDOM+9; d++) { w[d] = DBT.sal[d]; tot += w[d]; } }
    float r = frnd(0, tot); int pick = 0; for (int d = 0; d < NDOM+9; d++) { r -= w[d]; if (r <= 0) { pick = d; break; } pick = d; }
    DBT.theme = pick; DBT.themes_used |= 1 << pick; DBT.nthemes++;
    char t[120]; sf(t, 120, "Modérateur : nouveau thème, « %s ».", topic_name(pick)); deb_log(2, t, 0, "");
}

/* ---------- Envoi d'un message du joueur ---------- */
static void deb_send(const char *txt) {
    if (DBT.stage != DS_LIVE || !txt[0]) return;
    char f[260]; DPr pp; deb_parse(txt, &pp, f); unsigned now = DBT.now; char tag[20]; tag[0] = 0; int big = 0;
    if (DBT.quick[0]) { int same = 1, n = slen(txt); if (n != slen(DBT.quick)) same = 0; else for (int i = 0; i < n; i++) if (txt[i] != DBT.quick[i]) same = 0; if (same) pp.power *= 0.72f; }
    int preset=DBT.quick[0] && seq(txt,DBT.quick); DBT.quick[0] = 0;
    if (DBT.last_msg && now - DBT.last_msg < 2500u) pp.power *= 0.5f;
    DBT.last_msg = now; DBT.nmsg++;
    { unsigned h = deb_hash(f); for (int k = 0; k < 3; k++) { if (DBT.hist_h[k] == h) { pp.dup = 1; pp.power *= 0.15f; } if (pp.dom >= 0 && DBT.hist_dom[k] == pp.dom) pp.power *= 0.72f; }
      for (int k = 2; k > 0; k--) { DBT.hist_h[k] = DBT.hist_h[k - 1]; DBT.hist_dom[k] = DBT.hist_dom[k - 1]; } DBT.hist_h[0] = h; DBT.hist_dom[0] = pp.dom; }
    float dmg = 0;
    int blunder=preset?0:deb_blunder(&pp,f);
    if(blunder){deb_hit(0,blunder,0);scpy(tag,"HORS SUJET",20);DBT.combo=0;}
    else if (pp.ins) { deb_hit(0, 6.0f, 0); ADJ(g.fame, -0.05f); scpy(tag, "INSULTE -6 PV", 20); DBT.combo = 0; }
    else {
        int d = pp.dom; float mult, themeM, cred = fclampf(1.0f - 0.05f * prog_incoh() - 0.06f * prog_cost_pen(), 0.6f, 1.0f);
        if (d < 0) mult = 0.6f;
        else { float ma = 0.7f + 0.8f * (1.0f - deb_align_o(d)) + 0.3f * DBT.sal[d], md = 0.7f + 0.9f * deb_align_p(d) + 0.2f * DBT.sal[d];
               mult = pp.atk ? ma : pp.dfn ? md : 0.5f * (ma + md); }
        themeM = d == DBT.theme ? 1.2f : d >= 0 ? 0.9f : 0.8f;
        float cm = DBT.combo >= 2 ? fclampf(1.0f + 0.06f * (float)(DBT.combo - 1), 1.0f, 1.3f) : 1.0f;
        dmg = 5.6f * pp.power * mult * themeM * cred * cm * 1.0f * (1.0f - 0.12f * DBT.skill);
        if (pp.power >= 0.85f && pp.cown && (pp.atk || pp.dfn)) { dmg *= 1.3f; scpy(tag, "COUP CRITIQUE", 20); DBT.ncrit++; big = 1; }
        dmg = fclampf(dmg, 0.0f, 24.0f);
        if (DBT.parry_open && d >= 0 && d == DBT.atk_dom && pp.power >= 0.2f) {
            float heal = 0.45f * DBT.atk_dmg * fclampf(pp.power + 0.25f, 0, 1); DBT.hp[0] = fclampf(DBT.hp[0] + heal, 0, 100); DBT.lag[0] = DBT.hp[0] > DBT.lag[0] ? DBT.hp[0] : DBT.lag[0];
            DBT.parries++; sf(tag, 20, "PARADE +%d PV", iround(heal)); deb_banner("PARADE !", C_CYN); snd(SN_PARRY, 4); deb_fx(320, 150, iround(heal), C_CYN, 0);
        }
        DBT.parry_open = 0;
        if (dmg >= 6.5f) { DBT.combo = (now - DBT.combo_t < 28000u && DBT.combo) ? DBT.combo + 1 : 1; DBT.combo_t = now; if (DBT.combo > DBT.bestcombo) DBT.bestcombo = DBT.combo;
            if (DBT.combo >= 3) { char b[28]; sf(b, 28, "COMBO x%d", DBT.combo); deb_banner(b, C_YEL); } } else if (dmg < 3.0f) DBT.combo = 0;
        if (dmg >= 1.0f) deb_hit(1, dmg, big);
    }
    deb_log(0, txt, iround(dmg), tag);
    /* l'adversaire prépare sa réplique */
    { int was = DBT.pend; deb_compose(&pp, 0);
      if (!was) { DBT.pa_at = now + (unsigned)rnd(1300, 2600); DBT.pb_at = DBT.pa_at + (DBT.pa[0] ? (unsigned)rnd(1500, 2300) : 0u); DBT.pend = 1; }
      else if (was == 2) DBT.pa[0] = 0;
      if (DBT.pb_at < DBT.pa_at) DBT.pb_at = DBT.pa_at; }
    if (DBT.ai_next < now + 12000u) DBT.ai_next = now + 12000u;
}

/* ---------- Fin du débat et effets sur la présidentielle ---------- */
static void deb_finish(void) {
    Pol *p = &g.pol; float m = (DBT.hp[0] - DBT.hp[1]) / 100.0f, am = fab(m), eff; int ko_w = DBT.hp[1] <= 0.0f, ko_l = DBT.hp[0] <= 0.0f;
    float s[NPARTY + 1];
    if (DBT.round == 0) { compute_poll(s, 0); DBT.poll0 = s[NPARTY]; }
    if (am < 0.005f && !ko_w && !ko_l) { DBT.kind = 2; eff = 0; m = 0; }   /* égalité parfaite aux PV : seul cas sans vainqueur */
    else {
        eff = fclampf(0.45f + am * 1.1f, 0, 0.85f);   /* personne K.O. : celui qui a le plus de PV gagne aux points, avec un vrai gain dans les sondages */
        if (ko_w) { eff = 0.85f + 0.15f * DBT.hp[0] / 100.0f; m = 1; DBT.kind = 0; } else if (ko_l) { eff = 0.85f + 0.15f * DBT.hp[1] / 100.0f; m = -1; DBT.kind = 4; } else DBT.kind = m > 0 ? 1 : 3;
        if (m > 0 && DBT.taken < 0.5f) eff = fclampf(eff + 0.05f, 0, 1);
    }
    float sg = m > 0 ? 1.0f : m < 0 ? -1.0f : 0.0f; DBT.eff = eff;
    if (DBT.round == 1) { DBT.bonus = sg * eff * DEB_CAP; p->debate_bonus = DBT.bonus; p->momentum = fclampf(p->momentum + DBT.bonus * 2.0f, 0, 100); }
    else {
        DBT.bonus = sg * eff * DEB_PER1; p->deb_r1 = fclampf(p->deb_r1 + DBT.bonus, -DEB_CAP, DEB_CAP);
        p->drift[DBT.opp] = drift_clamp(DBT.opp, p->drift[DBT.opp] - sg * eff * 4.0f);
        p->momentum = fclampf(p->momentum + sg * eff * 7.0f, 0, 100); if (m > 0) p->deb_wins++;
        compute_poll(s, 0); DBT.poll1 = s[NPARTY]; refresh_polls();
    }
    if (m > 0) { ADJ(g.fame, 0.3f + 0.4f * eff); ADJ(g.mental, 1.5f); } else if (m < 0) { ADJ(g.fame, -0.2f); ADJ(g.mental, -2.0f); }
}
static void deb_end(void) {
    if (DBT.stage != DS_LIVE) return;
    DBT.stage = DS_KO; DBT.end_t = DBT.now; DBT.pend = 0;
    if (DBT.hp[0] < 0) DBT.hp[0] = 0; if (DBT.hp[1] < 0) DBT.hp[1] = 0;
    if (DBT.hp[0] <= 0 || DBT.hp[1] <= 0) { deb_banner(DBT.forfeit ? "FORFAIT" : "K.O. !", C_RED); snd(SN_KO, 7); }
    else { deb_banner("TEMPS ÉCOULÉ", C_YEL); snd(SN_FANFARE, 6); deb_log(2, "Modérateur : temps écoulé, le débat est terminé.", 0, ""); }
    deb_finish();
}

/* ---------- Horloge du débat (appelée à chaque image) ---------- */
static void deb_tick(unsigned now) {
    DBT.now = now;
    if (DBT.last_tick == 0 || now < DBT.last_tick) DBT.last_tick = now;
    unsigned dt = now - DBT.last_tick; DBT.last_tick = now;
    for (int i = 0; i < 2; i++) { if (DBT.lag[i] < DBT.hp[i]) DBT.lag[i] = DBT.hp[i]; else if (now - DBT.lag_t[i] > 450u) { DBT.lag[i] -= (float)dt * 0.03f; if (DBT.lag[i] < DBT.hp[i]) DBT.lag[i] = DBT.hp[i]; } }
    if (DBT.stage == DS_KO) { if (now - DBT.end_t > 2800u) { DBT.stage = DS_RESULT; p_timer(100); } return; }
    if (DBT.stage != DS_LIVE) return;
    unsigned el = now - DBT.t0;
    if (DBT.pend == 1 && now >= DBT.pa_at) { if (DBT.pa[0]) deb_log(1, DBT.pa, 0, ""); DBT.pend = 2; }
    if (DBT.pend == 2 && now >= DBT.pb_at) {
        if (DBT.pb[0] && now - DBT.last_ai_atk < 8000u && DBT.last_ai_atk) DBT.pb[0] = 0;   /* un orateur ne peut pas enchaîner les attaques : 8 s minimum */
        if (DBT.pb[0]) { DBT.last_ai_atk = now; deb_log(1, DBT.pb, iround(DBT.pb_dmg), ""); deb_hit(0, DBT.pb_dmg, DBT.pb_dmg >= 10.0f); DBT.parry_open = 1; DBT.atk_dom = DBT.pb_dom; DBT.atk_dmg = DBT.pb_dmg; if (DBT.pb_dmg >= 6.5f) DBT.combo = 0; }
        DBT.pend = 0; DBT.ai_next = now + (unsigned)((float)rnd(15000, 22000) / (0.6f + DBT.skill * 0.5f));
    }
    if (!DBT.pend && now >= DBT.ai_next && el < DEB_DUR - 4000u) { deb_compose(0, 1); DBT.pa_at = now + 500u; DBT.pb_at = DBT.pa_at + 1600u; DBT.pend = 1; }
    if (el >= DEB_DUR - 60000u && DBT.warned < 1) { DBT.warned = 1; deb_log(2, "Modérateur : il reste une minute.", 0, ""); }
    if (el >= DEB_DUR - 30000u && DBT.warned < 2) { DBT.warned = 2; deb_log(2, "Modérateur : trente secondes !", 0, ""); }
    if ((unsigned)DBT.nthemes * 50000u <= el && DBT.nthemes < 6) deb_next_theme();
    if (DBT.hp[0] <= 0 || DBT.hp[1] <= 0 || el >= DEB_DUR) deb_end();
}

/* ---------- Ouverture, démarrage ---------- */
static void deb_begin(void) {
    Pol *p = &g.pol; deb_tables(); DBT.skill = fclampf((0.62f + fclampf(p->base[DBT.opp] / 30.0f, 0, 0.35f)) * (g.diff == 1 ? 1.15f : g.diff == 2 ? 0.85f : 1.0f), 0.4f, 1.15f);
    DBT.tribun = extremity(DBT.opp) > 1.35f;
    DBT.stage = DS_LIVE; DBT.t0 = DBT.now; DBT.last_tick = DBT.now; DBT.hp[0] = DBT.hp[1] = DBT.lag[0] = DBT.lag[1] = 100.0f; DBT.nlog = 0; DBT.theme = -1; DBT.nthemes = 0; DBT.themes_used = 0;
    DBT.pend = 0; DBT.ai_next = DBT.now + 16000u; DBT.input[0] = 0; DBT.quick[0] = 0; DBT.confirm_quit = 0; DBT.forfeit = 0; DBT.last_msg = 0;
    { char t[160]; sf(t, 160, "Modérateur : bonsoir ! Débat de %s : %s face à vous. Cinq minutes, le sujet change toutes les cinquante secondes.", DBT.round ? "l'entre-deux-tours" : "campagne", PARTY[DBT.opp].abbr); deb_log(2, t, 0, ""); }
    deb_next_theme(); deb_banner("FIGHT !", C_YEL); snd(SN_FIGHT, 6); p_timer(40);
    if (DBT.round == 0) { p->acts++; p->hours++; p->deb_n++; p->deb_mask |= 1 << DBT.opp; } else { p->hours++; p->debate_done = 1; }
    save_game();
}
static void deb_open(int round) {
    Pol *p = &g.pol; ensure_cycle();
    if (round == 0) {
        if (p->stage != ST_CAMP) { say(C_RED, "Les débats s'ouvrent une fois tes parrainages validés."); return; }
        if (p->deb_n >= DEB_MAXR1) { say(C_RED, "Tu as déjà disputé %d débats pendant cette campagne.", DEB_MAXR1); return; }
        if (p->acts >= 4) { say(C_RED, "Tu ne peux pas faire plus de 4 actions de terrain par semaine."); return; }
    } else if (p->stage != ST_BETWEEN || p->debate_done) { say(C_RED, "Pas de débat disponible."); return; }
    memset(&DBT, 0, sizeof DBT); deb_tables(); DBT.round = round; DBT.sel = -1; DBT.now = p_ms(); DBT.opp = -1;
    if (round) { DBT.opp = p->r2a == NPARTY ? p->r2b : p->r2a; DBT.stage = DS_INTRO; } else DBT.stage = DS_PICK;
    modal = MD_DEBATE;
}
