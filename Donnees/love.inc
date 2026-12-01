/* love.inc - proches de Ramzy (relations familiales, départ du / de la conjoint(e)) + dating sim "clicker" (dossier Bonus).
 * Logique pure, sans interface. Inclus par ramzy.c juste après biz.inc.
 * AVERTISSEMENT : fan-game / parodie. La famille est volontairement GÉNÉRIQUE (rôles, prénoms libres que tu peux renommer) :
 * aucune vraie personne privée n'est nommée. Le dating sim est un gag de jeu : personnalités citées comme personnages
 * de jeu, aucune réplique ni aucun propos ne leur est prêté ; les responsables politiques en sont exclus. */

static int total_load(void);
#define LV (g.lv)

/* ---------- Proches ---------- */
static const char *KROLE[NKIN] = {"Conjoint(e)", "Enfant (aîné)", "Enfant (cadet)", "Mère", "Père", "Frère / sœur"};
static const char *KDEF[NKIN] = {"Ta compagne", "Ton aîné", "Ton cadet", "Ta mère", "Ton père", "Ta fratrie"};
static const int KREL0[NKIN] = {70, 78, 78, 66, 64, 60};

static void love_init(void) {
    if (LV.init) return;
    memset(&LV, 0, sizeof LV); LV.init = 1;
    for (int i = 0; i < NKIN; i++) { LV.k[i].used = 1; LV.k[i].rel = KREL0[i]; scpy(LV.k[i].name, KDEF[i], 28); }
}
static int love_spouse(void) { return LV.k[0].used; }
static void kin_rel(int i, int v) { Kin *k = &LV.k[i]; if (!k->used) return; k->rel += v; if (k->rel > 100) k->rel = 100; if (k->rel < 0) k->rel = 0; }
static void kin_all(int v) { for (int i = 0; i < NKIN; i++) kin_rel(i, v); }
static void kin_kids(int v) { kin_rel(1, v); kin_rel(2, v); }
static int kin_avg(void) { int s = 0, n = 0; for (int i = 0; i < NKIN; i++) if (LV.k[i].used) { s += LV.k[i].rel; n++; } return n ? s / n : 0; }

/* ---------- Fiches de séduction ---------- */
static const char *STG[7] = {"Inconnu(e)", "Connaissance", "Ami(e)", "Flirt", "En couple", "Fiancé(e)", "Marié(e)"};
static const char *STA[6] = {"Se présenter", "Proposer un café", "Dîner en tête-à-tête", "Proposer de sortir ensemble", "Demander en mariage", "Épouser"};
static const int SNEED[6] = {0, 8, 22, 40, 60, 80};                     /* affection minimale pour tenter l'étape */
static const long long SCOST[6] = {50, 400, 2500, 15000, 80000, 400000}; /* charme de base (×difficulté) */
static const char *GIFTN[3] = {"Compliment", "Fleurs", "Surprise"};
static const long long GCOST[3] = {25, 250, 2500};
static const int GAFF[3] = {2, 7, 20};

static DEnt *ent_find(const char *n) { for (int i = 0; i < LV.nent; i++) if (seq(LV.e[i].name, n)) return &LV.e[i]; return 0; }
static DEnt *ent_get(const char *n) {
    DEnt *e = ent_find(n); if (e) return e;
    if (LV.nent >= NDATE) { /* table pleine : on retire une fiche sans importance */
        int v = -1; for (int i = 0; i < LV.nent; i++) if (LV.e[i].stage < 2 && !seq(LV.e[i].name, LV.spouse) && !seq(LV.e[i].name, LV.target)) { v = i; break; }
        if (v < 0) return 0;
        LV.e[v] = LV.e[LV.nent - 1]; LV.nent--;
    }
    e = &LV.e[LV.nent++]; memset(e, 0, sizeof *e); scpy(e->name, n, 28); return e;
}

typedef struct { char name[28], job[44]; int star, age, rel, src; } DP;   /* src : 0 contact · 1 écurie · 2 célébrité · 3 jeune espoir */
#define DPMAX 320
static DP dpool[DPMAX]; static int ndp;
static void dp_add(const char *n, const char *job, int star, int age, int rel, int src) {
    if (ndp >= DPMAX || deceased(n)) return;
    for (int i = 0; i < ndp; i++) if (seq(dpool[i].name, n)) return;
    DP *d = &dpool[ndp++]; scpy(d->name, n, 28); scpy(d->job, job, 44); d->star = star; d->age = age; d->rel = rel; d->src = src;
}
/* Tous les personnages du jeu (hors responsables politiques) : carnet, écurie, académie, célébrités, fiches déjà ouvertes */
static void dp_build(void) {
    ndp = 0;
    for (int i = 0; i < 1; i++) dp_add(g.biz.ct[i].name, g.biz.ct[i].job, g.biz.ct[i].star, g.biz.ct[i].age, g.rel[i], 0);
    for (int j = 0; j < NROS; j++) if (g.biz.ros[j].used && g.biz.ros[j].kind != K_POL) dp_add(g.biz.ros[j].name, g.biz.ros[j].job, g.biz.ros[j].star, g.biz.ros[j].age, g.biz.ros[j].rel, 1);
    for (int i = 0; i < NSTARS; i++) dp_add(STARS[i].name, STARS[i].job, STARS[i].star, STARS[i].age + (cur_year() - 2026), 0, 2);
    for (int k = 0; k < NACAD; k++) { const Person *q = &g.biz.ac[k]; if (q->used && q->kind != K_POL) dp_add(q->name, q->job, q->star, q->age, 0, q->kind == K_YOUNG ? 3 : 2); }
    for (int i = 0; i < NC; i++) dp_add(CT0[i].name, CT0[i].job, CT0[i].star, CT0[i].age + (cur_year() - 2026), 0, 0);
    for (int i = 0; i < LV.nent; i++) dp_add(LV.e[i].name, "Rencontré(e) en chemin", 30, 30, 0, 3);
}
static int dp_find(const char *n) { for (int i = 0; i < ndp; i++) if (seq(dpool[i].name, n)) return i; return -1; }
static int dp_pidx(const char *n) {
    for (int i = 0; i < 1; i++) if (seq(g.biz.ct[i].name, n)) return i;
    for (int j = 0; j < NROS; j++) if (g.biz.ros[j].used && seq(g.biz.ros[j].name, n)) return NC + j;
    return -1;
}
static int dp_diff(const DP *d) { int v = 100 + d->star * 2 - d->rel; return v < 60 ? 60 : v; }   /* en % : plus on est célèbre, plus c'est cher ; les proches font des prix */
static long long dp_cost(const DP *d, long long base) { long long c = base * dp_diff(d) / 100; return c < 1 ? 1 : c; }
static int dp_stage(const DP *d) { DEnt *e = ent_find(d->name); return e ? e->stage : 0; }
static int dp_aff(const DP *d) { DEnt *e = ent_find(d->name); return e ? e->aff : 0; }

/* ---------- Charme : production, clic ---------- */
typedef struct { const char *n, *d; long long base, cps_m; } GenD;
static const GenD GEN[NGEN] = {
    {"Blague douteuse", "+0,1 /s", 15, 100}, {"Bouquet de fleurs", "+0,5 /s", 100, 500}, {"Playlist romantique", "+3 /s", 600, 3000},
    {"Costume sur mesure", "+15 /s", 4000, 15000}, {"Soirée de gala", "+80 /s", 30000, 80000}, {"Cabriolet", "+450 /s", 250000, 450000},
    {"Villa à Saint-Tropez", "+2 800 /s", 2000000, 2800000}, {"Tapis rouge à Cannes", "+17 000 /s", 15000000, 17000000}};
typedef struct { const char *n, *d; long long cost; } UpgD;
static const UpgD UPG[NUPG] = {
    {"Sourire ravageur", "chaque clic +1", 100}, {"Voix de velours", "chaque clic +5", 1000}, {"Humour décapant", "chaque clic +25", 15000},
    {"Charisme de star", "chaque clic +150", 200000}, {"Agent de séduction", "production ×1,5", 1500000}};

static long long gen_cost(int i) { long long c = GEN[i].base; for (int k = 0; k < LV.gen[i]; k++) { long long n = c * 115 / 100; c = n > c ? n : c + 1; } return c; }
static long long love_cps_m(void) {
    long long t = 0; for (int i = 0; i < NGEN; i++) t += GEN[i].cps_m * LV.gen[i];
    if (LV.upg[4]) t = t * 3 / 2;
    if (g.gerard.charm_x2) t *= 2;
    if (LV.spouse[0] && LV.k[0].used) t = t * 5 / 4;     /* être marié(e) : +25 % */
    return t;
}
static long long love_click_pow(void) {
    static const int add[4] = {1, 5, 25, 150}; long long p = 1; for (int k = 0; k < 4; k++) if (LV.upg[k]) p += add[k];
    if (LV.spouse[0] && LV.k[0].used) p = p * 5 / 4;
    return p;
}
static long long love_charm(void) { return LV.charm_m / 1000; }
static DFloat dfl[NFLOAT]; static int dfl_n;
static void love_float(int x, int y, long long v) { DFloat *f = &dfl[dfl_n++ % NFLOAT]; f->x = x; f->y = y; f->age = 1; f->v = v; }
static void love_click(int x, int y) {
    long long p = love_click_pow(); LV.charm_m += p * 1000; LV.total_m += p * 1000; LV.clicks++; love_float(x, y, p);
}
static void love_tick(unsigned now) {   /* appelé ~10 fois par seconde : production passive + animations */
    static unsigned last; unsigned dt = last ? now - last : 0; last = now; if (dt > 2000) dt = 2000;
    /* 300 Hz : garder la fraction de milli-charme entre les ticks (sinon le
     * calcul /1000 tronque le revenu à chaque pas de 3 ms). */
    static long long charm_remainder;
    if (LV.init && dt) {
        long long scaled = love_cps_m() * (long long)dt + charm_remainder;
        long long add = scaled / 1000;
        charm_remainder = scaled % 1000;
        LV.charm_m += add; LV.total_m += add;
    } else if (!LV.init) charm_remainder = 0;
    for (int i = 0; i < NFLOAT; i++) if (dfl[i].age) { dfl[i].age += (int)dt; if (dfl[i].age > 900) dfl[i].age = 0; }
}
static int love_buy_gen(int i) {
    long long c = gen_cost(i);
    if (LV.gen[i] >= 150) return bz(0, "%s : maximum atteint.", GEN[i].n);
    if (love_charm() < c) return bz(0, "Il manque du charme pour « %s ».", GEN[i].n);
    LV.charm_m -= c * 1000; LV.gen[i]++; return bz(1, "« %s » acheté (%d).", GEN[i].n, LV.gen[i]);
}
static int love_buy_upg(int i) {
    if (LV.upg[i]) return bz(0, "Déjà acquis.");
    if (love_charm() < UPG[i].cost) return bz(0, "Il manque du charme pour « %s ».", UPG[i].n);
    LV.charm_m -= UPG[i].cost * 1000; LV.upg[i] = 1; return bz(1, "« %s » acquis : %s.", UPG[i].n, UPG[i].d);
}

/* ---------- Séparations ---------- */
static void love_leave(const char *why) {
    Kin *w = &LV.k[0]; char nm[28]; scpy(nm, w->name, 28);
    i64 pay = g.cash > 0 ? g.cash * 30 / 100 : 0;
    if (pay) pay_p(-pay, "Séparation : partage des biens et pension");
    ADJ(g.family, -30); ADJ(g.mental, -20); kin_kids(-10);
    w->used = 0; w->rel = 0; w->seen = 0; LV.wlow = 0; LV.ndiv++;
    if (LV.spouse[0]) { DEnt *e = ent_find(LV.spouse); if (e) { e->stage = 2; e->aff = 20; } LV.spouse[0] = 0; }
    msg(RED "💔 %s te quitte%s. Partage des biens : −%s · famille −30 · bonheur −20." RST, nm, why, eur(pay));
}
static int love_quit_spouse(void);
static int love_divorce(void) {  /* divorce volontaire d'un(e) conjoint(e) issu(e) du dating sim */
    if (!LV.k[0].used || !LV.spouse[0]) return bz(0, "Tu n'es pas marié(e) via le dating sim.");
    char nm[28]; scpy(nm, LV.k[0].name, 28);
    (void)nm;
    return love_quit_spouse();
}

static int love_quit_spouse(void) {
    Kin *w = &LV.k[0];
    if (!w->used) return bz(0, "Tu n'as pas de conjoint(e) à quitter.");
    char nm[28]; scpy(nm, w->name, 28);
    if (LV.spouse[0]) {
        DEnt *e = ent_find(LV.spouse);
        if (e) { e->stage = 3; e->aff = 30; }
        LV.spouse[0] = 0;
    }
    w->used = 0; w->rel = w->seen = 0; LV.wlow = 0; LV.ndiv++;
    ADJ(g.mental, -50); ADJ(g.family, -12);
    msg(RED "💔 Tu quittes %s. Bonheur −50. Le mariage reste possible avec quelqu'un rencontré dans Dating Sim." RST, nm);
    return bz(1, "Tu quittes %s : bonheur −50. Tu pourras te remarier via Dating Sim dès le rang En couple.", nm);
}
static void love_widowed(void) {
    Kin *w = &LV.k[0]; if (!w->used) return;
    char nm[28]; scpy(nm, w->name, 28);
    const char *identity=LV.spouse[0] ? LV.spouse : nm;
    if(!deceased(identity) && g.cinema.dead_count<NDATE+1)
        scpy(g.cinema.deceased[g.cinema.dead_count++],identity,28);
    for(int i=0;i<NC+NROS;i++) {
        if(!p_ok(i) || !deceased(P(i)->name)) continue;
        if(g.biz.partner==i) { g.biz.partner=-1; cancel_offers_for(i,1); }
        cancel_offers_for(i,0);
        take_pool(P(i));
        for(int j=0;j<MAXP;j++) if(g.pr[j].used) {
            Project *p=&g.pr[j];
            if(p->dirIdx==i) { p->dirIdx=-1; p->duo=0; }
            for(int c=0;c<2;c++) if(p->cast[c]==i) p->cast[c]=-1;
        }
        if(i<NC) { *P(i)=gen_relieve(cur_year()); g.rel[i]=15; }
        else P(i)->used=0;
    }
    for(int i=0;i<NACAD;i++) if(g.biz.ac[i].used && deceased(g.biz.ac[i].name)) g.biz.ac[i].used=0;
    for(int i=0;i<MAXO;i++) if(g.of[i].used && deceased(g.of[i].partner)) g.of[i].used=0;
    if(seq(LV.target,identity)) LV.target[0]=0;
    LV.spouse[0]=0;
    ndp=0;
    w->used = 0; w->rel = w->seen = 0; LV.wlow = 0;
    ADJ(g.mental, -35); ADJ(g.family, -25);
    msg(RED "🖤 %s est décédé(e). Bonheur −35, famille −25." RST, nm);
}
static void love_week(void) {
    if (!LV.init) love_init();
    int over = total_load() > CAP;
    for (int i = 0; i < NKIN; i++) if (LV.k[i].used) {
        Kin *k = &LV.k[i]; k->seen = 0;
        int diff = (int)g.family - k->rel, ad = abs_i(diff), p = ad * 5; if (p > 90) p = 90;
        if (diff != 0 && chance(p)) k->rel += diff > 0 ? 1 : -1;
        if (i == 0 && over) k->rel -= 1;                  /* le / la conjoint(e) supporte mal le surmenage */
        if (k->rel < 0) k->rel = 0; if (k->rel > 100) k->rel = 100;
    }
    LV.kin_seen = 0; g.biz.cmask2 = 0;
    Kin *w = &LV.k[0];
    if (!w->used) { LV.wlow = 0; return; }
    if (LV.spouse[0]) { ADJ(g.mental, 0.5f); }
    if (rnd(1,520)==1) {
        msg(RED "Coup de théâtre : %s te trompe avec Éric Judor !" RST, w->name);
        w->rel = w->rel >= 5 ? w->rel - 5 : 0;
    }
    if (w->rel < 20) {
        LV.wlow++;
        if (LV.wlow == 1) msg(YEL "⚠ %s se sent délaissé(e) (relation %d). Passe du temps avec lui / elle, sinon c'est la rupture." RST, w->name, w->rel);
        else if (LV.wlow == 3) msg(RED "⚠ Ultimatum : %s te laisse une dernière chance avant de partir." RST, w->name);
        if (LV.wlow >= 4) love_leave(" : tu n'étais jamais là");
    } else {
        if (LV.wlow > 0) LV.wlow = 0;
        if (w->rel < 35) msg(YEL "⚠ %s s'éloigne (relation %d)." RST, w->name, w->rel);
    }
}
static void love_crisis(void) {   /* famille au plus bas pendant 6 semaines : tout le monde en souffre */
    kin_all(-6); msg(RED "💔 La famille au plus bas : les relations avec tes proches s'effondrent." RST);
}

/* ---------- Actions avec la famille ---------- */
static int kin_time(int i) {
    Kin *k = &LV.k[i]; if (!k->used) return bz(0, "Personne.");
    if (k->seen) return bz(0, "Tu as déjà passé du temps avec %s cette semaine.", k->name);
    k->seen = 1; kin_rel(i, rnd(3, 6)); ADJ(g.family, 1.0f); ADJ(g.mental, 0.5f);
    return bz(1, "Bon moment avec %s (relation %d).", k->name, k->rel);
}
static int kin_gift(int i) {
    Kin *k = &LV.k[i]; if (!k->used) return bz(0, "Personne.");
    if (g.cash < 80) return bz(0, "Fonds insuffisants (80 €).");
    pay_p(-80, "Cadeau à un proche"); kin_rel(i, rnd(5, 9)); ADJ(g.family, 1.5f);
    return bz(1, "%s est touché(e) par ton attention (relation %d).", k->name, k->rel);
}
static int kin_trip(int i) {
    Kin *k = &LV.k[i]; if (!k->used) return bz(0, "Personne.");
    if (g.cash < 180) return bz(0, "Fonds insuffisants (180 €).");
    pay_p(-180, "Sortie avec un proche"); kin_rel(i, rnd(9, 15)); ADJ(g.family, 2.5f); ADJ(g.mental, 1.0f);
    return bz(1, "Belle sortie avec %s (relation %d).", k->name, k->rel);
}
static void love_famtime(void) {   /* une unité d'activité « Temps en famille » : conjoint(e) + un proche au hasard */
    kin_rel(0, rnd(2, 4)); int j = rnd(1, NKIN - 1); kin_rel(j, rnd(2, 4));
}
static void love_item(int it) {    /* achats de la page « Famille & maison » */
    float factor=monthly_effect(it);
    switch (it) {
    case 0: kin_all((int)(4*factor+0.5f)); break; case 1: kin_all((int)(2*factor+0.5f)); kin_kids((int)(2*factor+0.5f)); break; case 2: kin_rel(0, (int)(10*factor+0.5f)); break;
    case 3: kin_kids((int)(8*factor+0.5f)); break; case 4: kin_all((int)(9*factor+0.5f)); break; case 5: kin_all((int)(14*factor+0.5f)); break; default: break;
    }
}

/* ---------- Dating sim : actions ---------- */
static int love_gift(const DP *d, int k) {
    long long c = dp_cost(d, GCOST[k]);
    if (dp_stage(d) < 1) return bz(0, "Présente-toi d'abord à %s.", d->name);
    if (dp_stage(d) >= 6) return bz(0, "%s est déjà marié(e) avec toi !", d->name);
    DEnt *e = ent_get(d->name); if (!e) return bz(0, "Carnet plein.");
    if (e->aff >= 100) return bz(0, "L'affection de %s est déjà au maximum.", d->name);
    if (love_charm() < c) return bz(0, "Il manque du charme pour « %s ».", GIFTN[k]);
    LV.charm_m -= c * 1000; e->aff += GAFF[k]; if (e->aff > 100) e->aff = 100;
    return bz(1, "« %s » pour %s : affection %d.", GIFTN[k], d->name, e->aff);
}
static int love_marry(const DP *d) {
    DEnt *e = ent_get(d->name); if (!e) return bz(0, "Carnet plein.");
    if (LV.k[0].used) love_leave(" en apprenant que tu en épouses un(e) autre");
    LV.k[0].used = 1; LV.k[0].rel = 65; LV.k[0].seen = 0; scpy(LV.k[0].name, d->name, 28); scpy(LV.spouse, d->name, 28); LV.wlow = 0;
    e->stage = 6; e->aff = 100; LV.nwed++;
    ADJ(g.mental, 6); ADJ(g.family, 8);
    { int pi = dp_pidx(d->name); if (pi >= 0) relup_(pi, 10); }
    return bz(1, "Mariage avec %s ! Production de charme +25 %%, bonheur +.", d->name);
}
static int love_step(const DP *d, int force) {
    int s = dp_stage(d), a = dp_aff(d);
    if (s >= 6) return bz(0, "%s est déjà marié(e) avec toi !", d->name);
    if (s == 5 && LV.k[0].used && !force && !seq(LV.k[0].name, d->name)) return bz(0, "Confirmation requise.");
    if (a < SNEED[s]) return bz(0, "Affection insuffisante (%d requis) : offre des cadeaux à %s.", SNEED[s], d->name);
    long long c = dp_cost(d, SCOST[s]);
    if (love_charm() < c) return bz(0, "Il manque du charme pour « %s ».", STA[s]);
    DEnt *e = ent_get(d->name); if (!e) return bz(0, "Carnet plein.");
    LV.charm_m -= c * 1000;
    if (s == 5) return love_marry(d);
    e->stage = s + 1; if(s>=2 && seq(d->name,"Éric Judor"))quest_eric_flirt(); ADJ(g.mental, 1.0f);
    { int pi = dp_pidx(d->name); if (pi >= 0) relup_(pi, 3); }
    switch (s) {
    case 0: return bz(1, "Tu te présentes à %s : premier contact établi.", d->name);
    case 1: return bz(1, "Un café avec %s : vous sympathisez.", d->name);
    case 2: return bz(1, "Dîner en tête-à-tête avec %s : l'ambiance est au flirt.", d->name);
    case 3: return bz(1, "%s accepte de sortir avec toi : vous êtes en couple !", d->name);
    default: return bz(1, "%s dit oui : vous voilà fiancés !", d->name);
    }
}
