/* phone.inc - ROYALTIES (droits versés à partir d'1 an après la sortie, dynamiques) + TÉLÉPHONE (assistant neuronal Penguilly Tanguy David).
 * Personnage de jeu fictif : ses conseils sont calculés à partir de l'état de ta partie. */
#ifdef GUI_BUILD
static int is_cand(void);
#define PH_CAND() is_cand()
#else
#define PH_CAND() 0     /* version console : pas de politique */
#endif
#define PH_NAME "Penguilly Tanguy David"
#define PHN (g.ph)

/* ================= ROYALTIES ================= */
/* Un an (52 semaines) après la sortie, l'œuvre verse des droits chaque semaine, 5 ans durant (100 % / 70 / 50 / 35 / 25 %).
 * Montant : proportionnel aux entrées (vues, recettes) ET au nombre de casquettes tenues (acteur, producteur, réalisateur, scénariste),
 * modulé chaque semaine par les rediffusions / la VOD (aléa) et par ta notoriété du moment. */
static int roy_weight(int roles, int hired) {   /* en dixièmes : acteur 1,0 (0,5 si simple engagé), producteur 1,5, réalisateur 1,2, scénariste 0,8 */
    int w = 0;
    if (roles & R_ACT) w += hired ? 5 : 10;
    if (roles & R_PROD) w += 15;
    if (roles & R_DIR) w += 12;
    if (roles & R_WRI) w += 8;
    return w;
}
static void roy_register(const Project *p) {
    if (p->type == T_PUB || p->type == T_VOIX) return;
    long long base;
    switch (p->type) {
    case T_FILM: base = p->entries * 8 / 100; break;               /* 0,08 € par entrée et par casquette */
    case T_SERIE: base = p->entries * 15; break;                    /* entries = milliers de vues */
    case T_COURT: base = 300 + p->quality * 25; break;
    case T_SPECT: base = p->revenue * 15 / 1000; break;
    default: base = p->anc * 15 / 100; break;
    }
    int roles = 0;
    if (p->acts || p->hired) roles |= R_ACT;
    if (!p->hired) { roles |= R_PROD; if (g.wri >= 65.0f) roles |= R_WRI; }
    if (p->directs) roles |= R_DIR;
    long long annual = base * roy_weight(roles, p->hired) / 10;
    if (annual < 200) annual = 200;
    int slot = -1, mn = 0;
    for (int i = 0; i < MAXROY; i++) { if (!PHN.roy[i].used) { slot = i; break; } if (slot < 0 || PHN.roy[i].annual < PHN.roy[mn].annual) mn = i; }
    if (slot < 0) slot = mn;   /* liste pleine : on remplace la plus faible */
    Roy *r = &PHN.roy[slot]; memset(r, 0, sizeof *r);
    r->used = 1; r->type = p->type; r->relw = g.week; r->roles = roles; r->q = p->quality; r->annual = annual; scpy(r->title, p->title, 48);
    msg(CYN "   💸 Royalties : dès la semaine %d (dans 1 an), jusqu'à ~%s / an brut." RST, g.week + 52, eur(annual));
}
static int roy_yearpct(int yr) { static const int D[5] = {100, 70, 50, 35, 25}; return yr >= 0 && yr < 5 ? D[yr] : 0; }
static long long roy_expected(const Roy *r) {   /* versement hebdomadaire brut attendu aujourd'hui (sans aléa) */
    int k = g.week - r->relw - 52; if (k < 0 || k >= 260) return 0;
    return r->annual * roy_yearpct(k / 52) / 100 / 52 * (100 + (int)g.fame) / 150;
}
static long long roy_forecast(void) { long long t = 0; for (int i = 0; i < MAXROY; i++) if (PHN.roy[i].used) t += roy_expected(&PHN.roy[i]); return t; }
static int roy_active_n(void) { int n = 0; for (int i = 0; i < MAXROY; i++) if (PHN.roy[i].used && g.week - PHN.roy[i].relw - 52 >= 0) n++; return n; }
static void roy_week(void) {
    long long gross = 0; int n = 0;
    for (int i = 0; i < MAXROY; i++) {
        Roy *r = &PHN.roy[i]; if (!r->used) continue;
        int k = g.week - r->relw - 52;
        if (k < 0) continue;
        if (k >= 260) { r->used = 0; msg(DIM "Les royalties de « %s » sont épuisées (5 ans)." RST, r->title); continue; }
        if (k == 0) msg(GRN "💸 Un an après sa sortie, « %s » commence à te verser des royalties !" RST, r->title);
        long long w = r->annual * roy_yearpct(k / 52) / 100 / 52;
        w = w * rnd(80, 125) / 100;                 /* rediffusions, VOD, ventes à l'étranger : ça varie */
        w = w * (100 + (int)g.fame) / 150;          /* plus tu es célèbre, plus ton nom fait vendre */
        if (chance(3)) { long long b = r->annual * 10 / 100; w += b; msg(YEL "📺 Rediffusion TV de « %s » : bonus de droits %s." RST, r->title, eur(b)); }
        r->paid += w; gross += w; n++;
    }
    if (gross > 0) {
        long long net = net_cachet(gross, "Royalties (droits, rediffusions, VOD)");
        PHN.roy_total += gross;
        msg(GRN "💸 Royalties : +%s net (%s brut) · %d œuvre%s." RST, eur(net), eur(gross), n, n > 1 ? "s" : "");
    }
}

/* ================= TÉLÉPHONE ================= */
enum { PT_BURN, PT_JOY, PT_OVER, PT_VIRUS, PT_CASH, PT_COFUND, PT_HEALTH, PT_FAMILY, PT_OFFER, PT_FREE, PT_IDLE, PT_SEASON, PT_ROY, PT_POL, PT_TIP, PT_COUNT };
/* catégories de questions : 1 = tout, 2 = argent, 4 = santé & bonheur, 8 = projets */
static const int PT_CAT[PT_COUNT] = {4, 4, 4 | 8, 4, 2, 2 | 8, 4, 4, 8, 4 | 8, 8, 8, 2 | 8, 8, 1};
static const int PT_CD[PT_COUNT] = {3, 5, 2, 6, 6, 8, 8, 8, 3, 3, 8, 12, 20, 12, 8};

static void ph_push(const char *t, int me) {
    if (PHN.nm >= NPHM) { for (int i = 1; i < NPHM; i++) PHN.m[i - 1] = PHN.m[i]; PHN.nm = NPHM - 1; }
    PhMsg *m = &PHN.m[PHN.nm++]; scpy(m->t, t, 260); m->week = g.week; m->me = me;
    if (!me) PHN.unread++;
}
static void phone_init(void) {
    if (PHN.init) return;
    memset(&PHN, 0, sizeof PHN); PHN.init = 1;
    ph_push("Salut Ramzy ! Je suis Penguilly Tanguy David, ton assistant neuronal local. Je peux repondre sur ta partie et apprendre de nouvelles questions, sans connexion Internet. Ecris Aide pour commencer.", 0);
}
static int ph_free_pts(void) { int l = total_load(); return l > CAP ? 0 : CAP - l; }
static int ph_plan_sum(void) { int s = 0; for (int a = 0; a < NA; a++) s += g.plan[a]; return s; }
static int ph_month_at(int weeks) { int y, m, d; date_of(g.day + weeks * 7, &y, &m, &d); return m; }
static int ph_pct(float s) { return (int)(s * 100.0f + 0.5f) - 100; }
static void ph_pctstr(char *o, int n, int p) { sf(o, n, p >= 0 ? "+%d %%" : "−%d %%", p >= 0 ? p : -p); }

/* Écrit le conseil du sujet t dans o ; renvoie 1 si le sujet s'applique à la situation actuelle. */
static int ph_topic(int t, char *o, int n) {
    switch (t) {
    case PT_BURN:
        if (!(g.burn > 0 || g.hosp > 0)) return 0;
        sf(o, n, "Ramzy, tu es à l'arrêt (%d sem.). Zéro projet, zéro stress : je m'occupe d'appeler les gens. Repose-toi, ton bonheur remontera plus vite.", g.burn > g.hosp ? g.burn : g.hosp); return 1;
    case PT_JOY:
        if (g.mental >= 60.0f || g.burn > 0 || g.hosp > 0) return 0;
        sf(o, n, "Ton bonheur est à %d : ta capacité de travail est tombée à %d points (au lieu de %d). Mets de la Thérapie (+5) et du Repos (+3) dans l'Agenda avant d'accepter quoi que ce soit.", (int)g.mental, CAP, CAP_BASE); return 1;
    case PT_OVER:
        if (total_load() <= CAP || g.burn > 0 || g.hosp > 0) return 0;
        sf(o, n, "Attention : %d points de charge pour une capacité de %d. Tu perds santé, bonheur et famille chaque semaine. Ne prends rien de nouveau tant que ça ne redescend pas.", total_load(), CAP); return 1;
    case PT_VIRUS:
        if (!g.med.vir) return 0;
        sf(o, n, "Un virus circule (infection à %d,%d %%). Va dans Bonus > Médecine et combats-le avant que ça dégénère : ça pèse sur ta santé, ton bonheur et ta trésorerie.", g.med.inf10 / 10, g.med.inf10 % 10); return 1;
    case PT_CASH:
        if (g.cash >= 25000) return 0;
        if (g.co > 60000) sf(o, n, "Ton compte perso est à %s. Verse-toi un salaire depuis la société (Ma société), sinon la vie courante va t'avaler.", eur(g.cash));
        else sf(o, n, "Ton compte perso est à %s et la société n'a pas de marge. Accepte un cachet (Propositions) avant de lancer une nouvelle production.", eur(g.cash));
        return 1;
    case PT_COFUND: {
        long long need = co_fixed() * 8;
        for (int i = 0; i < MAXP; i++) { Project *p = &g.pr[i]; if (p->used && !p->hired && p->phase != P_EXPL) need += phase_cost(p, p->phase) * 8; }
        if (need <= 0 || g.co >= need || g.cash - (need - g.co) >= 15000) return 0;
        sf(o, n, "La trésorerie de la société (%s) ne couvrira pas les 8 prochaines semaines (~%s). Fais un apport ou attends un financement avant de lancer autre chose.", eur(g.co), eur(need)); return 1; }
    case PT_HEALTH:
        if (g.health >= 45.0f || g.burn > 0 || g.hosp > 0) return 0;
        sf(o, n, "Ta santé est à %d. Du Sport (+2,5 par point) ou un check-up complet (900 €, +10) avant que ton corps lâche : l'hôpital, ça coûte plus cher que la salle.", (int)g.health); return 1;
    case PT_FAMILY:
        if (g.family >= 40.0f && !(LV.init && LV.k[0].used && LV.k[0].rel < 30)) return 0;
        if (LV.init && LV.k[0].used && LV.k[0].rel < 30) sf(o, n, "Ta relation avec %s est à %d : sous 20 longtemps, il / elle te quitte. Passe du temps ensemble (Famille & maison) ou fais un cadeau.", LV.k[0].name, LV.k[0].rel);
        else sf(o, n, "Ta famille est à %d. Prévois du Temps en famille dans l'Agenda (+4 par point) ; un resto ou un week-end aide aussi.", (int)g.family);
        return 1;
    case PT_OFFER: {
        int best = -1;
        for (int i = 0; i < MAXO; i++) if (g.of[i].used && (best < 0 || g.of[i].expire < g.of[best].expire || (g.of[i].expire == g.of[best].expire && g.of[i].cachet > g.of[best].cachet))) best = i;
        if (best < 0) return 0;
        Offer *of = &g.of[best]; int fr = ph_free_pts();
        if (of->expire > 2 && g.week % 2) return 0;
        sf(o, n, "« %s » (%s, %s) expire dans %d sem. : cachet %s. %s", of->title, TN[of->type], of->partner, of->expire, eur(of->cachet),
           fr >= 3 ? "Tu as la place pour lui, je dirais oui si le script te plaît." : fr >= 1 ? "Tu n'as qu'un peu de marge : accepte seulement si ça se joue en phase légère." : "Tu es déjà à fond : laisse passer.");
        return 1; }
    case PT_FREE: {
        int fr = ph_free_pts(), un = fr - ph_plan_sum();
        if (un < 2 || g.burn > 0 || g.hosp > 0) return 0;
        const char *what = g.mental <= g.health && g.mental <= g.family ? "du Repos ou de la Thérapie" : g.health <= g.family ? "du Sport" : "du Temps en famille";
        sf(o, n, "Il te reste %d points non planifiés cette semaine : ils sont perdus. Mets-les dans l'Agenda, par exemple %s.", un, what); return 1; }
    case PT_IDLE: {
        int fr = ph_free_pts(); if (fr < CAP - 2 || g.burn > 0 || g.hosp > 0) return 0;
        if (noffers_()) sf(o, n, "Ta semaine est presque vide (%d points libres) : l'inactivité ronge ta notoriété. Tu as %d proposition%s en attente : regarde-%s, ou lance ta propre production.", fr, noffers_(), noffers_() > 1 ? "s" : "", noffers_() > 1 ? "les" : "la");
        else sf(o, n, "Ta semaine est presque vide (%d points libres) : l'inactivité ronge ta notoriété. Aucune proposition pour le moment : lance ta propre production (Projets).", fr);
        return 1; }
    case PT_SEASON: {
        char ps[24];
        for (int i = 0; i < MAXP; i++) { Project *p = &g.pr[i]; if (!p->used || p->hired || p->type != T_FILM || p->phase >= P_PROMO) continue;
            int w = p->dur[p->phase] - p->wk; for (int ph = p->phase + 1; ph < P_EXPL; ph++) w += p->dur[ph];
            int m = ph_month_at(w), pc = ph_pct(SEASON[m]);
            if (pc <= -10) { ph_pctstr(ps, 24, pc); sf(o, n, "« %s » sortira en %s : saison creuse (%s d'entrées). Mise tout sur la qualité et la promo.", p->title, MOIS[m], ps); return 1; } }
        for (int i = 0; i < MAXP; i++) if (g.pr[i].used && !g.pr[i].hired && g.pr[i].type == T_FILM && g.pr[i].phase < P_PROMO) return 0;
        if (ph_free_pts() < 4) return 0;
        int wt = 0; for (int k = 0; k < 5; k++) wt += TDF[T_FILM].dur[k];
        int bw = 0; float bs = 0;
        for (int w = 0; w < 52; w++) { float s = SEASON[ph_month_at(w + wt)]; if (s > bs + 0.001f) { bs = s; bw = w; } }
        ph_pctstr(ps, 24, ph_pct(bs));
        sf(o, n, "Un long-métrage lancé dans %d semaine%s sortirait en %s, la meilleure saison (%s d'entrées). Évite de sortir en été : le public est en vacances.", bw, bw > 1 ? "s" : "", MOIS[ph_month_at(bw + wt)], ps); return 1; }
    case PT_ROY: {
        int pend = -1, pk = 0;
        for (int i = 0; i < MAXROY; i++) if (PHN.roy[i].used) { int k = g.week - PHN.roy[i].relw - 52; if (k < 0 && k >= -10 && (pend < 0 || k > pk)) { pend = i; pk = k; } }
        if (pend >= 0) { sf(o, n, "Bonne nouvelle : les royalties de « %s » démarrent dans %d semaine%s. Compte dessus pour ta trésorerie.", PHN.roy[pend].title, -pk, -pk > 1 ? "s" : ""); return 1; }
        if (roy_active_n()) { sf(o, n, "Tes œuvres te rapportent ~%s brut par semaine en royalties (cumul %s). Plus il y a d'entrées et de casquettes (producteur, acteur, réalisateur, scénariste), plus tu touches.", eur(roy_forecast()), eur(PHN.roy_total)); return 1; }
        sf(o, n, "Astuce : un an après leur sortie, tes films, séries et spectacles te versent des royalties. Plus ils font d'entrées et plus tu tiens de rôles dessus (producteur + acteur + réalisateur…), plus c'est gros."); return 1; }
    case PT_POL:
        if (!PH_CAND()) return 0;
        sf(o, n, "Tu es candidat(e) : parrainages, meetings, médias… ça prend du temps. Libère ta charge avant de t'engager sur un tournage."); return 1;
    case PT_TIP: {
        static const char *TIP[] = {
            "Garde 1 ou 2 points libres chaque semaine : il y a toujours un imprévu.",
            "Les propositions expirent vite : jette un œil à l'onglet Propositions chaque semaine.",
            "Un duo avec un partenaire fiable donne un bonus de qualité à tes films.",
            "Un film avec une bonne note fait monter prestige et notoriété, donc tes cachets suivants.",
            "Signer des talents à l'Académie baisse leurs cachets et fait grandir ton écurie.",
            "L'Écriture et la Formation sont lentes mais elles paient sur la durée.",
            "Ton bonheur fixe ta capacité de travail : en dessous de 60, tu perds des points chaque semaine." };
        sf(o, n, "%s", TIP[(g.week / 3 + PHN.askn) % 7]); return 1; }
    }
    return 0;
}
static int noffers_(void) { int c = 0; for (int i = 0; i < MAXO; i++) c += g.of[i].used; return c; }

/* Cherche le conseil le plus urgent de la catégorie cat (1 = tout). forced = ignorer les temps de repos entre deux messages. */
static int ph_advice(int cat, int forced, char *o, int n) {
    for (int t = 0; t < PT_COUNT; t++) {
        if (cat != 1 && !(PT_CAT[t] & cat)) continue;
        if (t == PT_TIP && !forced) continue;
        if (!forced && PHN.cool[t] && g.week - PHN.cool[t] < PT_CD[t]) continue;
        if (ph_topic(t, o, n)) { PHN.cool[t] = g.week; return t; }
    }
    return -1;
}
static void phone_ask(int cat) {   /* le joueur demande conseil : question + réponse immédiates */
    static const char *Q[16] = {0, "Qu'est-ce que je fais maintenant ?", "Où en sont mes finances ?", 0, "Comment je vais ?", 0, 0, 0, "Et mes projets ?"};
    char b[260]; PHN.askn++;
    ph_push(Q[cat] ? Q[cat] : "Un conseil ?", 1);
    int t = ph_advice(cat, 1, b, 260);
    if (t < 0) { if (cat == 4) sf(b, 260, "Franchement, tu vas bien (bonheur %d, santé %d, famille %d). Continue comme ça, et garde un peu de marge dans ta semaine.", (int)g.mental, (int)g.health, (int)g.family);
                 else if (cat == 2) sf(b, 260, "Côté finances, rien d'urgent : perso %s, société %s. Pense à lancer des projets qui te rapporteront des royalties dans un an.", eur(g.cash), eur(g.co));
                 else sf(b, 260, "Rien d'urgent. Profite : garde 1 ou 2 points libres et surveille les propositions."); }
    ph_push(b, 0); PHN.unread = 0;   /* le joueur regarde déjà l'écran */
}
#include "ramzy_ai.inc" /* reseau neuronal et memoire locale, sans API */
/* Chantal Ladessus est un personnage PARODIQUE FICTIF. Ses réactions portent sur les finances du jeu.
 * L'accroche est fournie textuellement par le joueur ; pas de propos attribués à la vraie Chantal Ladesou. */
#define CH_NAME "Chantal Ladessus"
#define CH_N 24
static void ch_push(const char *s, int me) {
    if (PHN.ch_n >= CH_N) { for (int i = 1; i < CH_N; i++) PHN.ch_m[i - 1] = PHN.ch_m[i]; PHN.ch_n = CH_N - 1; }
    PhMsg *m = &PHN.ch_m[PHN.ch_n++]; scpy(m->t, s, 260); m->week = g.week; m->me = me;
    if (!me) PHN.ch_unread++;
}
static void ch_reply(const char *input) {
    char b[260];
    if (ai_contains(input, "argent") || ai_contains(input, "perdu") || ai_contains(input, "financ") || ai_contains(input, "euros"))
        sf(b, 260, "Salut mon ami ... %s dans ta poche, et tu viens me demander des conseils ? Va bosser au lieu de brûler ton budget !", eur(g.cash));
    else if (ai_contains(input, "bonjour") || ai_contains(input, "salut") || ai_contains(input, "yo") || ai_contains(input, "coucou"))
        scpy(b, "Salut mon ami ... tu débarques comme une star, mais ton compte en banque fait moins le malin !", 260);
    else if (ai_contains(input, "famille") || ai_contains(input, "femme") || ai_contains(input, "amour"))
        scpy(b, "Salut mon ami ... va voir ta famille au lieu de discuter avec moi, grand guignol !", 260);
    else if (ai_contains(input, "merci") || ai_contains(input, "mdr"))
        scpy(b, "Salut mon ami ... ah tu rigoles ! Essaie de faire rire ton banquier, maintenant !", 260);
    else
        scpy(b, "Salut mon ami ... tu me racontes quoi encore, espèce de clown ? Surveille donc tes dépenses !", 260);
    ch_push(b, 0);
}
static void ch_send(const char *s) { if (!s || !s[0]) return; ch_push(s, 1); ch_reply(s); PHN.ch_unread = 0; }
static void ch_week(void) {
    if (!PHN.init) phone_init();
    int month_id = cur_year() * 12 + cur_month();
    if (g.w_out <= g.w_in || g.v9.ch_month == month_id) return;
    g.v9.ch_month = month_id;
    char b[260]; int i = g.week % 5;
    const char *barb[5] = {
        "ton compte fond comme une glace en plein soleil !",
        "t'as inventé le métier de dépensier professionnel, génie !",
        "même mon grille-pain ferait mieux ta comptabilité !",
        "ton banquier va demander une prime de risque pour te parler !",
        "à ce rythme, même tes tickets de caisse demandent le divorce !"
    };
    sf(b, 260, "Salut mon ami ... cette semaine tu as dépensé %s contre %s encaissés : %s", eur(g.w_out), eur(g.w_in), barb[i]);
    ch_push(b, 0);
    msg(YEL "📱 Chantal Ladessus : elle a vu ton déficit hebdomadaire !" RST);
}

static void phone_week(void) {
    ch_week();
    if (!PHN.init) phone_init();
    pg_flush_all();
    char b[260];
    /* Conseils spontanés trimestriels : 1 message par trimestre civil maximum. */
    int quarter = cur_year() * 4 + cur_month() / 3;
    if (g.v9.ai_quarter == quarter) return;
    int t = ph_advice(1, 0, b, 260);
    if (t < 0) { t = ph_advice(1, 1, b, 260); if (t < 0) return; }
    g.v9.ai_quarter = quarter;
    ph_push(b, 0); PHN.lastw = g.week; ai_last = AI_CONSEIL;
    msg(CYN "📱 Nouveau message de " PH_NAME "." RST);
}
