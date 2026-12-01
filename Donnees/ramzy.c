/* RAMZY SIMULATOR - jeu de gestion façon Football Manager, en C pur.
 * Partie 1 : données + moteur (économie, projets, boucle hebdomadaire).
 * Partie 2 : interface (ui.inc).
 * AVERTISSEMENT : parodie/fan-game. Les valeurs chiffrées (fortune, cachets, notes) sont
 * des ESTIMATIONS DE JEU, pas des données réelles ni vérifiées. */
#include "platform.h"
#include "pol_types.h"
#include "biz_types.h"
#include "love_types.h"
#include "season.h"
#include "med_types.h"
#include "phone_types.h"

#define CAP_BASE 10    /* capacité de travail maximale (points / semaine) : elle baisse quand le bonheur baisse */
#define CAP cap_now()
#define MAXP 10
#define MAXO 6
#define MAXF 48
#define FILM_ARCHIVE_MAX 25000
#define NLED 16
#define MAXREP 48
static int save_slot;
static const char *const save_names[]={"ramzy.sav","ramzy2.sav","ramzy3.sav","ramzy4.sav"};
#define SAVEFILE save_names[save_slot]
static const char *const guide_title[]={"Bienvenue dans Ramzy Simulator","Ton premier projet","Gérer ta semaine","Développer ta société","Explorer les bonus"};
static const char *const guide_body[]={
    "Ramzy Simulator est un fangame parodique non officiel. Tu incarnes une version fictive de Ramzy. Les événements, les relations et les montants sont imaginés pour le jeu.",
    "Ouvre Propositions et compare le cachet et la charge de travail. Accepte un premier projet, puis retrouve ses étapes dans Projets. Dans Réseau, tu peux aussi demander un projet à Éric.",
    "Consulte ton Agenda avant de passer à la semaine suivante. Plusieurs tournages en même temps peuvent te surcharger. Réserve du temps à ta famille et surveille ta santé.",
    "Tes dépenses personnelles et celles de ta société utilisent deux comptes distincts. Dans Marché, négocie avec les talents. Leur salaire est payé chaque semaine par ta société.",
    "Dans Bonus, tu peux découvrir la politique, la médecine ou le Sudoku. Sauvegarder enregistre ta progression dans l’emplacement choisi au début. Tu peux reprendre les autres carrières depuis le menu principal."
};
#define MAGIC 0x52414D5C

enum { T_FILM, T_SERIE, T_COURT, T_SPECT, T_WEB, T_PUB, T_VOIX, NT };
enum { P_DEV, P_PREP, P_TOUR, P_POST, P_PROMO, P_EXPL, P_DONE };
enum { A_REPOS, A_FAMILLE, A_SPORT, A_RESEAU, A_ECRIRE, A_THERAPIE, A_FORMATION, NA };

static const char *TN[NT] = {"Long-métrage", "Série TV", "Court-métrage", "Spectacle", "Web-série", "Publicité", "Voix/Doublage"};
static const char *PN[6] = {"Écriture / attente", "Préparation", "Tournage", "Post-production", "Promotion", "Exploitation"};
static const char *GN[5] = {"Comédie", "Comédie d'aventure", "Comédie noire / policier", "Drame", "Famille / animation"};
static const float GENRE_M[5] = {1.00f, 1.12f, 0.90f, 0.70f, 1.15f};
static const char *AN[NA] = {"Repos", "Temps en famille", "Sport", "Réseau / soirées", "Écriture", "Thérapie", "Formation / cours"};
static const char *MOIS[12] = {"janvier", "février", "mars", "avril", "mai", "juin", "juillet", "août", "septembre", "octobre", "novembre", "décembre"};
static const float SEASON[12] = {0.95f, 1.05f, 1.0f, 1.05f, 0.9f, 0.85f, 0.85f, 0.8f, 1.0f, 1.1f, 1.05f, 1.2f};

typedef struct { int dur[6]; i64 bmin, bmax; } TD;
static const TD TDF[NT] = {
    {{20, 14, 9, 22, 4, 12}, 2000000, 12000000},
    {{16, 10, 12, 14, 3, 8}, 800000, 3000000},
    {{6, 4, 2, 6, 2, 6}, 20000, 200000},
    {{20, 6, 24, 0, 0, 0}, 150000, 900000},
    {{4, 2, 3, 3, 1, 8}, 5000, 80000},
    {{3, 1, 1, 2, 0, 0}, 0, 0},
    {{2, 0, 1, 1, 0, 0}, 0, 0}};

/* Contacts réels (personnalités publiques). Notes/cachets = valeurs de jeu estimées. */
typedef struct { const char *name, *job; int star, act, dir, fee, age; } Ct; /* fee en k€ pour un long-métrage ; âge en 2026 (estimation) */
static const Ct CT0[NC] = {
    {"Éric Judor", "Ton alter ego, acteur et réalisateur", 85, 88, 82, 300, 58},
    {"Kad Merad", "Acteur, humoriste", 84, 86, 60, 350, 62},
    {"Omar Sy", "Acteur à rayonnement international", 95, 88, 50, 1000, 48},
    {"Jamel Debbouze", "Humoriste, acteur, producteur", 90, 85, 55, 500, 51},
    {"Franck Gastambide", "Acteur, réalisateur, producteur", 72, 72, 80, 200, 48},
    {"Alain Chabat", "Acteur, réalisateur", 88, 85, 90, 600, 68},
    {"Dany Boon", "Acteur, réalisateur", 92, 84, 85, 900, 60},
    {"Audrey Lamy", "Actrice, humoriste", 76, 80, 35, 150, 55},
    {"Blanche Gardin", "Humoriste, autrice", 70, 70, 40, 100, 49},
    {"Édouard Baer", "Acteur, animateur", 75, 80, 70, 200, 60}};
static const int REL0[NC] = {90, 60, 50, 55, 50, 45, 40, 40, 35, 45};

static const char *DISTRIB[] = {"Gaumont", "Pathé", "UGC", "StudioCanal", "SND", "Le Pacte"};
static const char *DIFFUS[] = {"Netflix", "Prime Video", "Canal+", "Disney+", "France Télévisions", "M6", "TF1", "Arte"};
static const char *CLIENTS[] = {"marque d'assurance", "opérateur télécom", "constructeur automobile", "enseigne de distribution", "marque de boissons", "banque"};
static const char *VOIXP[] = {"long-métrage d'animation", "série animée jeunesse", "jeu vidéo", "documentaire animalier"};
static const char *TITLES[] = {"La Combine du Touquet", "Les Tontons Fauchés", "Colo Panique", "Le Braquage du Siècle", "Mariage à l'Arrache",
    "Opération Kermesse", "Les Cousins Zinzins", "Nounou Express", "Karaoké Total", "Le Grand Détour", "Planque en Folie",
    "Les Voisins du Dessus", "Tournée Générale", "Arnaque à Marseille", "Super Papa", "Mission Pétanque", "Le Dernier Fiacre",
    "Zone Libre", "Les Frangins", "Bouchon sur le Périph", "L'Héritage de Tonton", "Tous en Terrasse", "Allô Maman Bobo", "Le Voyage de Papi"};

typedef struct {
    int used, type, genre, hired, acts, directs, phase, wk, stall, finfail, financed;
    int dur[6];
    char title[48], partner[24];
    i64 budget, spent, financing, credit, cachet, pa, pa_extra, mg, prodnet, anc, entries, entries_cum, revenue;
    int devpct, script, dirIdx, dirSkill, cast[2], castpow, overcast, duo, neglect, quality, season2;
    char res[40];
} Project;

typedef struct {
    int used, type, genre, expire, script, dirIdx, dirSkill, castpow, duo, read, season2;
    i64 cachet, budget;
    char title[48], partner[28];
} Offer;

typedef struct { char t[48]; int year; char res[40]; } Filmo;
typedef struct { char d[44]; i64 a; int wk, co; } Led;

typedef struct {
    int magic, size, week, day, age, over;
    char co_name[32];
    i64 cash, co, loan, tot_in, taxes, fees, best_entries;
    float health, mental, fame, prestige, family, act, wri, dir;
    int trainvie, agent, staff[3], rel[NC], plan[NA];
    int burn, hosp, crise, lowfam, negweeks;
    Project pr[MAXP];
    Offer of[MAXO];
    Filmo fl[MAXF]; int nf;
    Led led[NLED]; int nled;
    i64 w_in, w_out;
    int diff, called, nhosp;
    Pol pol;     /* extension politique (en fin de structure : anciennes sauvegardes compatibles) */
    Pres pres;
    Biz biz;     /* boîtes de prod, duo, académie, retraites (en fin de structure : anciennes sauvegardes compatibles) */
    Love lv;     /* proches (famille) + dating sim du dossier Bonus (en fin de structure : anciennes sauvegardes compatibles) */
    Med med;     /* labo de médecine + épidémie (en fin de structure : anciennes sauvegardes compatibles) */
    Phn ph;      /* royalties + téléphone (anciennes sauvegardes compatibles) */
    struct { int last_year, due_week, option, target, charm_x2; float polling[NPARTY]; } gerard;
    /* Économie du pays, sauvegardée même hors mandat. Ajout en fin de structure pour compatibilité. */
    struct { int init, party, weeks; float gdp, debt, infl, deficit, growth, price_index, shock; } eco;
    struct { unsigned long long bits; int spouse_accident, fire, lottery; } quest;
    /* V9 - append-only : ne jamais déplacer les champs des sauvegardes V8. */
    struct {
        int retirement_age, retired_early, ch_month, ai_quarter, offer_month;
        int regime, battle_year, battle_wins;
        unsigned char extra_state[38];   /* 0 libre, 1 en cours, 2 appliquée */
        unsigned char extra_weeks[38];
    } v9;
    /* Extension alignée après la fin du format V9. Dix projets par semaine
       pendant toute la carrière tiennent dans ces archives. */
    struct {
        i64 campaign_balance_due;
        int collection_week, asked_count, dead_count, archived;
        char asked[96][32], deceased[NDATE+1][28];
        unsigned char awards[FILM_ARCHIVE_MAX+MAXF];
        unsigned char negotiated[MAXO];
        Filmo older[FILM_ARCHIVE_MAX];
    } cinema;
    Season season;
} Game;

#include "save_legacy.inc"    /* version antérieure du format de sauvegarde */
static Game g;
#include "parody.inc"
#include "save_game.inc"
static void economy_init(void);
static int legal_retirement_age(void) { return g.v9.retirement_age >= 55 && g.v9.retirement_age <= 75 ? g.v9.retirement_age : 64; }
static void economy_week(void);
static void economy_sync(void);
static int quest_scan(void);
static char rep[MAXREP][120];
static int nrep;

static float clampf(float v) { return v < 0 ? 0 : v > 100 ? 100 : v; }
#define ADJ(x, d) do { (x) = clampf((x) + (float)(d)); } while (0)

/* Capacité de travail : 10 points tant que le bonheur est bon (60+), puis elle baisse dynamiquement avec lui (mini 4). */
static int cap_now(void) {
    int c = CAP_BASE;
    if (g.mental < 60.0f) c -= (int)((60.0f - g.mental) / 10.0f + 0.999f);
    return c < 4 ? 4 : c;
}

static void msg(const char *f, ...) {
    va_list ap; if (nrep >= MAXREP) return;
    va_start(ap, f); vsf(rep[nrep++], 120, f, ap); va_end(ap);
}

/* ---------- Dates & argent ---------- */
static void date_of(int day, int *y, int *m, int *d) {
    static const int ml[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int yy = 2026, ly;
    for (;;) { ly = (yy % 4 == 0 && (yy % 100 != 0 || yy % 400 == 0)); int dy = 365 + ly; if (day < dy) break; day -= dy; yy++; }
    int mm = 0;
    for (;;) { int l = ml[mm] + (mm == 1 && ly); if (day < l) break; day -= l; mm++; }
    *y = yy; *m = mm; *d = day + 1;
}
static int day_of(int y, int m, int d) { /* m : 0-11 ; renvoie le jour depuis le 1er janvier 2026 */
    static const int ml[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int day = 0, ly = (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0));
    for (int yy = 2026; yy < y; yy++) day += 365 + (yy % 4 == 0 && (yy % 100 != 0 || yy % 400 == 0));
    for (int i = 0; i < m; i++) day += ml[i] + (i == 1 && ly);
    return day + d - 1;
}
static char dbuf[4][40]; static int di;
static const char *datestr(int day) { int y, m, d; char *o = dbuf[di++ & 3]; date_of(day, &y, &m, &d); sf(o, 40, "%d %s %d", d, MOIS[m], y); return o; }
static int cur_year(void) { int y, m, d; date_of(g.day, &y, &m, &d); return y; }
static int cur_month(void) { int y, m, d; date_of(g.day, &y, &m, &d); return m; }
static float monthly_effect(int id) {
    int key=cur_year()*12+cur_month();
    if(g.season.month!=key) { memset(g.season.uses,0,sizeof g.season.uses);g.season.month=key; }
    return 1.0f/(1.0f+0.5f*g.season.uses[id]);
}


static char mb[8][40]; static int mi;
static const char *eur(i64 v) {
    char *o = mb[mi++ & 7], t[40]; int k = 0, n = 0, cnt = 0;
    unsigned long long u = v < 0 ? (unsigned long long)(-(v + 1)) + 1ULL : (unsigned long long)v;
    do { if (cnt && cnt % 3 == 0) t[k++] = ' '; t[k++] = (char)('0' + (int)(u % 10)); u /= 10; cnt++; } while (u);
    if (v < 0) o[n++] = '-';
    while (k) o[n++] = t[--k];
    o[n] = 0; scat(o, " €", 40); return o;
}

static void ledger(int co, const char *d, i64 a) {
    Led *l = &g.led[g.nled % NLED]; g.nled++;
    scpy(l->d, d, 44); l->a = a; l->wk = g.week; l->co = co;
}
static void pay_p(i64 a, const char *d) { g.cash += a; ledger(0, d, a); if (a > 0) { g.w_in += a; g.tot_in += a; } else g.w_out -= a; }
static void pay_c(i64 a, const char *d) { g.co += a; ledger(1, d, a); }
/* Cachet brut -> net : commission agent 10 %, cotisations + impôt estimés 40 %. */
static i64 estimated_net(i64 gross) {
    i64 taxable=gross-(g.agent ? gross/10 : 0);
    return taxable-taxable*40/100;
}
static i64 net_cachet(i64 gross, const char *what) {
    i64 ag = g.agent ? gross / 10 : 0, tax = (gross - ag) * 40 / 100, net = gross - ag - tax;
    g.fees += ag; g.taxes += tax; pay_p(net, what); return net;
}

static i64 living(void) { /* par semaine */
    static const i64 base[3] = {2300, 3000, 4400}; /* logement, assurances, énergie, nounou, activités... */
    static const i64 food[3] = {140, 230, 400};
    i64 v = base[g.trainvie] + food[g.trainvie] + 150; return (i64)((float)v * (g.eco.init ? g.eco.price_index : 1.0f));
}
#include "biz.inc"
static void quest_eric_flirt(void);
#include "love.inc"   /* proches de Ramzy + dating sim (logique) */
#include "med.inc"    /* labo de médecine : molécules, épidémie, niveau « zombies » (logique) */
#include "quest.inc"  /* 50 objectifs, progression et sauvegarde */
#include "economy.inc" /* économie nationale persistante */
static const i64 STAFF_SAL[3] = {6500, 3500, 4500}; /* par mois, chargé */
static const char *STAFF_N[3] = {"Directeur(trice) de production (+4 qualité, moins de dépassements)", "Assistant(e) de production (+2 qualité)", "Responsable communication (+10 % entrées)"};
static i64 co_fixed(void) { /* par semaine */
    i64 m = 3200 + 1300 + 600; /* bureaux, expert-comptable, assurances */
    if (g.biz.cotype) return 0;                      /* employé(e) : la maison paie les frais fixes */
    for (int i = 0; i < 3; i++) if (g.staff[i]) m += STAFF_SAL[i];
    return (i64)((float)(m * 12 / 52) * (g.eco.init ? g.eco.price_index : 1.0f)) + roster_upkeep();
}

/* ---------- Qualité, entrées ---------- */
static float qmult(float q) {
    static const float X[7] = {0, 30, 45, 60, 75, 90, 100}, Y[7] = {0.10f, 0.25f, 0.55f, 1.0f, 1.7f, 2.6f, 3.2f};
    for (int i = 0; i < 6; i++) if (q <= X[i + 1]) return Y[i] + (Y[i + 1] - Y[i]) * (q - X[i]) / (X[i + 1] - X[i]);
    return Y[6];
}
static int calc_quality(Project *p) {
    float q;
    if (p->type == T_SPECT) q = 18 + p->script * 0.45f + g.act * 0.18f + g.wri * 0.20f;
    else if (p->hired) q = 20 + p->script * 0.35f + p->dirSkill * 0.25f + p->castpow * 0.15f + g.act * 0.15f;
    else {
        q = 20 + p->script * 0.30f + p->dirSkill * 0.22f + p->castpow * 0.12f + (p->acts ? g.act * 0.08f : 0);
        if (has_s(0)) q += 4;
        if (has_s(1)) q += 2;
        q += house_q();
        if (p->overcast) q -= 8;
        if (TDF[p->type].bmax > TDF[p->type].bmin) q += 16.0f * ((float)(p->budget - TDF[p->type].bmin) / (float)(TDF[p->type].bmax - TDF[p->type].bmin) - 0.4f);
    }
    if (p->duo) q += (p->duo == 1 ? 6 : p->duo);   /* 1 = ancien format (+6) ; sinon bonus selon l'alchimie du duo */
    q -= p->neglect * 1.5f;
    q += (float)rnd(-6, 6);
    if (q < 5) q = 5;
    if (q > 97) q = 97;
    return (int)q;
}

static int film_count(void) { return g.cinema.archived+g.nf; }
static const Filmo *film_at(int i) {
    return i<g.cinema.archived ? &g.cinema.older[i] : &g.fl[i-g.cinema.archived];
}
static const char *const prizes[]={"César","Oscars","Festival de Cannes","Clermont-Ferrand"};
static int prize_sound;
static unsigned film_awards(const Project *p) {
    unsigned result=0;
    for(int i=0;i<4;i++) {
        if (p->type!=(i==3 ? T_COURT : T_FILM)) continue;
        int threshold=i==1 ? 88 : i==2 ? 83 : 78;
        if(p->quality<threshold || !chance(25)) continue;
        int won=chance(30);
        result|=(unsigned)(won ? 2 : 1)<<(2*i);
        ADJ(g.prestige,won ? 8 : 3);
        if(won) { ADJ(g.fame,3); prize_sound=1; }
        msg(YEL "%s · %s pour « %s »." RST,prizes[i],won ? "Prix remporté" : "Nomination",p->title);
    }
    return result;
}
static void add_filmo(Project *p) {
    if(film_count()>=FILM_ARCHIVE_MAX+MAXF) return;
    g.cinema.awards[film_count()]=(unsigned char)film_awards(p);
    if (g.nf >= MAXF) { g.cinema.older[g.cinema.archived++]=g.fl[0]; for (int i = 1; i < MAXF; i++) g.fl[i - 1] = g.fl[i]; g.nf = MAXF - 1; }
    Filmo *f = &g.fl[g.nf++]; scpy(f->t, p->title, 48); f->year = cur_year(); scpy(f->res, p->res, 40);
}
static void free_project(Project *p) { p->used = 0; }

static void abandon(Project *p, const char *why) {
    msg(RED "✖ Projet « %s » arrêté : %s." RST, p->title, why);
    if (!p->hired) { ADJ(g.prestige, -2); ADJ(g.mental, -6); } else { ADJ(g.prestige, -3); ADJ(g.fame, -1); }
    free_project(p);
}

/* ---------- Financement (projets produits par la société) ---------- */
static int try_financing(Project *p) {
    float prob;
    switch (p->type) {
    case T_FILM: prob = 28 + g.fame * 0.35f + g.prestige * 0.2f + p->script * 0.35f + p->castpow * 0.1f + (has_s(0) ? 5 : 0); break;
    case T_SERIE: prob = 20 + g.fame * 0.3f + g.prestige * 0.15f + p->script * 0.4f; break;
    case T_COURT: prob = 80; break;
    default: prob = 95; break;
    }
    if (p->type == T_FILM || p->type == T_SERIE) prob += (float)house_fin();
    if (prob < 15) prob = 15;
    if (prob > 94) prob = 94;
    if (!chance((int)prob)) return 0;
    i64 b = p->budget;
    if (p->type == T_FILM) {
        const char *d = DISTRIB[rnd(0, 5)]; scpy(p->partner, d, 24);
        p->mg = b * rnd(6, 12) / 100 * (70 + (int)g.fame) / 100;
        i64 tv = b * rnd(5, 10) / 100, cnc = g.prestige >= 25 || chance(40) ? (b * 5 / 100 < 500000 ? b * 5 / 100 : 500000) : 0;
        i64 sof = b * rnd(0, 6) / 100, reg = b * rnd(0, 3) / 100;
        p->financing = p->mg + tv + cnc + sof + reg;
        p->credit = b * 24 / 100;
        msg(GRN "✔ Financement bouclé : MG %s %s · préachat Canal+ %s · CNC %s · SOFICA/régions %s · crédit d'impôt futur %s." RST,
            d, eur(p->mg), eur(tv), eur(cnc), eur(sof + reg), eur(p->credit));
    } else if (p->type == T_SERIE) {
        const char *d = DIFFUS[rnd(0, 7)]; scpy(p->partner, d, 24);
        p->financing = b * (104 + rnd(0, 14)) / 100; p->credit = 0;
        msg(GRN "✔ %s achète la série : %s (coût + marge producteur)." RST, d, eur(p->financing));
    } else if (p->type == T_COURT) {
        p->financing = (g.prestige >= 15) ? b * rnd(15, 45) / 100 : b * rnd(0, 15) / 100;
        msg(GRN "✔ Court-métrage : aides et préachats %s ; le reste est financé par la société." RST, eur(p->financing));
    } else p->financing = 0;
    p->financed = 1; return 1;
}

/* ---------- Phases ---------- */
static void roy_register(const Project *p);
static int noffers_(void);
static void release(Project *p) {
    p->quality = calc_quality(p);
    int q = p->quality;
    float rn = (float)rnd(70, 140) / 100.0f, ro = p->hired ? 0.6f : p->acts ? 1.0f : 0.35f;
    if (p->type == T_FILM) {
        p->pa = p->budget * 14 / 100 + (i64)(g.fame * 5000) + p->pa_extra + (has_s(2) && !p->hired ? p->budget * 3 / 100 : 0);
        float base = 80000 + g.fame * 7000 + p->castpow * 1500 + (float)p->pa / 4.5f;
        float e = base * qmult((float)q) * SEASON[cur_month()] * GENRE_M[p->genre] * (has_s(2) && !p->hired ? 1.1f : 1.0f) * rn;
        p->entries = (i64)e;
        i64 gross = p->entries * 71 / 10, ht = gross * 1000 / 1055, rest = ht / 2, dist = rest * 25 / 100;
        i64 share = rest - dist - p->pa - p->mg; if (share < 0) share = 0;
        p->prodnet = share;
        p->anc = (i64)((float)p->budget * qmult((float)q) * 0.07f);
        sf(p->res, 40, "%d k entrées · note %d", (int)(p->entries / 1000), q);
        if (p->entries > g.best_entries) g.best_entries = p->entries;
        if(q<30) g.season.manor_pending++;
        biz_cast_result(p, q);
        ADJ(g.fame, ((q - 48) * 0.12f + (float)p->entries / 400000.0f) * ro);
        ADJ(g.prestige, (q - 55) * 0.10f * (p->genre == 3 ? 1.6f : 1.0f) * ro);
        msg(CYN "🎬 SORTIE : « %s » — %d entrées en France (qualité %d)." RST, p->title, (int)p->entries, q);
        if (!p->hired) msg(CYN "   Recettes producteur estimées sur 12 semaines : %s (+ ventes TV/VOD %s)." RST, eur(p->prodnet), eur(p->anc));
    } else if (p->type == T_SERIE) {
        float v = (500 + g.fame * 30 + p->castpow * 20) * qmult((float)q) * rn;
        p->entries = (i64)v; /* milliers de vues */
        sf(p->res, 40, "%d k vues · note %d", (int)v, q);
        ADJ(g.fame, ((q - 50) * 0.10f + v / 3000.0f) * ro);
        ADJ(g.prestige, (q - 55) * 0.08f * ro);
        msg(CYN "📺 MISE EN LIGNE : « %s » — %d k vues (qualité %d)." RST, p->title, (int)v, q);
        if (q >= 58 && chance(50)) p->season2 = 1;
    } else if (p->type == T_COURT) {
        sf(p->res, 40, "festivals · note %d", q);
        ADJ(g.prestige, (q - 45) * 0.15f); ADJ(g.fame, (q - 55) * 0.03f);
        p->anc = (i64)(p->budget * qmult((float)q) * 0.08f);
        msg(CYN "🏆 Le court « %s » tourne en festivals (qualité %d)." RST, p->title, q);
        if (q >= 72 && chance(35)) { ADJ(g.prestige, 4); msg(GRN "   Prix du jury ! Prestige en hausse." RST); }
    } else if (p->type == T_WEB) {
        p->anc = (i64)(p->budget * qmult((float)q) * 0.35f * rn);
        sf(p->res, 40, "web · note %d", q);
        ADJ(g.fame, (q - 50) * 0.05f);
        msg(CYN "▶ Web-série « %s » en ligne (qualité %d)." RST, p->title, q);
    }
    roy_register(p);   /* royalties : début 1 an après la sortie */
}

static void enter_phase(Project *p, int ph) {
    if (ph == P_TOUR) {
        if (p->type == T_SPECT) { p->quality = calc_quality(p); msg(CYN "🎤 Début de la tournée « %s » (qualité du spectacle : %d)." RST, p->title, p->quality); }
        if (!p->hired) {
            if (p->financing) { pay_c(p->financing, "Financements reçus"); }
            if (p->credit) { i64 adv = p->credit * 70 / 100; pay_c(adv * 97 / 100, "Préfinancement bancaire du crédit d'impôt"); p->financing += adv * 97 / 100; p->credit -= adv; }
            if (p->type == T_FILM || p->type == T_SERIE) { i64 pf = p->budget * 6 / 100; pay_c(pf, "Frais de production (producer fee)"); p->spent -= pf; }
            if ((p->type == T_FILM || p->type == T_SERIE) && chance(has_s(0) ? 8 : 22)) {
                i64 add = p->budget * rnd(4, 12) / 100; p->budget += add;
                msg(YEL "⚠ Dépassement de budget sur « %s » : +%s." RST, p->title, eur(add));
            }
        }
        msg(CYN "🎥 « %s » : début de %s." RST, p->title, p->type == T_SPECT ? "la tournée" : "tournage");
    } else if (ph == P_EXPL) release(p);
}

static void finish_project(Project *p) {
    if (p->type == T_PUB || p->type == T_VOIX) { sf(p->res, 40, "contrat honoré"); ADJ(g.fame, p->type == T_PUB ? 0.3f : 0.1f); }
    if (p->type == T_SPECT) { sf(p->res, 40, "tournée · note %d", p->quality); ADJ(g.fame, (p->quality - 45) * 0.10f); ADJ(g.prestige, (p->quality - 50) * 0.06f); }
    if (p->type == T_SPECT) roy_register(p);
    if (p->duo && duo_active()) { Person *pa = P(g.biz.partner); pa->chem += 8; if (pa->chem > 100) pa->chem = 100; g.biz.nduo++; msg(MAG "Le duo %s sort renforcé de ce projet (alchimie %d)." RST, duo_label(), pa->chem); }
    if (p->acts || p->hired) g.act += 0.25f;
    if (p->directs) g.dir += 0.4f;
    if (g.act > 100) g.act = 100;
    if (g.dir > 100) g.dir = 100;
    msg(GRN "✔ Projet terminé : « %s » (%s)." RST, p->title, p->res);
    if (p->season2) {
        for (int i = 0; i < MAXO; i++) if (!g.of[i].used) {
            Offer *o = &g.of[i]; g.cinema.negotiated[i]=0; memset(o, 0, sizeof *o);
            o->used = 1; o->type = T_SERIE; o->expire = 8; o->script = p->quality; o->dirSkill = p->dirSkill + 5; o->castpow = p->castpow; o->read = 1; o->season2 = 1;
            o->cachet = (30000 + (i64)g.fame * (i64)g.fame * 40) * 6 / 10 * 125 / 100; o->budget = p->budget * 11 / 10;
            sf(o->title, 48, "%s — Saison 2", p->title); scpy(o->partner, p->partner[0] ? p->partner : "Netflix", 28);
            msg(YEL "📨 Une saison 2 de « %s » vous est proposée !" RST, p->title); break;
        }
    }
#ifdef DEBUG_FIN
    if (!p->hired && p->type == T_FILM) fprintf(stderr, "FILM q=%d entries=%dk budget=%lld financing=%lld credit=%lld revenue(incl credit)=%lld spent=%lld PL=%lld\n", p->quality, (int)(p->entries / 1000), p->budget, p->financing, p->credit, p->revenue, p->spent, p->revenue + p->financing - p->spent);
#endif
    add_filmo(p);
    free_project(p);
}

static void advance(Project *p) {
    int ph = p->phase;
    if (ph == P_PREP && !p->hired && !p->financed && (p->type == T_FILM || p->type == T_SERIE || p->type == T_COURT || p->type == T_WEB)) {
        if (!try_financing(p)) {
            p->finfail++;
            if (p->finfail >= 3) { abandon(p, "financement introuvable après trois tentatives"); return; }
            p->dur[P_PREP] = p->wk + 4;
            msg(YEL "… Financement de « %s » refusé : nouvelle tentative dans 4 semaines (%d/3)." RST, p->title, p->finfail);
            return;
        }
    }
    for (ph++; ph < 6 && p->dur[ph] == 0; ph++) {}
    if (ph >= 6) { finish_project(p); return; }
    p->phase = ph; p->wk = 0; enter_phase(p, ph);
}

/* Charge hebdomadaire de Ramzy sur le projet */
static int proj_load(const Project *p) {
    int ph = p->phase;
    if (p->hired) {
        if (p->type == T_PUB || p->type == T_VOIX) return ph == P_TOUR ? 3 : 0;
        return ph == P_PREP ? 1 : ph == P_TOUR ? 5 : ph == P_PROMO ? 2 : 0;
    }
    if (p->type == T_SPECT) return ph == P_DEV ? 2 : ph == P_PREP ? 3 : ph == P_TOUR ? 5 : 0;
    switch (ph) {
    case P_DEV: return 1;
    case P_PREP: return 2;
    case P_TOUR: return 1 + (p->acts ? 4 : 0) + (p->directs ? 2 : 0);
    case P_POST: return 1 + (p->directs ? 2 : 0);
    case P_PROMO: return 2;
    default: return 0;
    }
}
static i64 phase_cost(const Project *p, int ph) {
    static const int w[6] = {0, 7, 58, 17, 5, 5};
    if (p->dur[ph] == 0) return 0;
    if (ph == P_DEV) return p->budget * p->devpct / 100 / p->dur[0];
    return p->budget * (100 - p->devpct) / 100 * w[ph] / 92 / p->dur[ph];
}
static int fund(Project *p, i64 c) {
    if (c <= 0) return 1;
    if (g.co < c) {
        i64 need = c - g.co + 5000;
        if (g.cash - need >= 15000) { pay_p(-need, "Apport en compte courant → société"); pay_c(need, "Apport de Ramzy"); }
        else return 0;
    }
    pay_c(-c, p->title); p->spent += c; return 1;
}

static const float WEEKW[12] = {35, 22, 14, 10, 7, 5, 3, 2, 1, 1, 0, 0};
static void step_project(Project *p) {
    int ph = p->phase;
    if ((g.burn > 0 || g.hosp > 0) && proj_load(p) >= 3) {
        p->stall++; p->neglect++;
        msg(YEL "⏸ « %s » est à l'arrêt : tu es indisponible." RST, p->title);
        if (p->hired && p->stall >= 4) { abandon(p, "tu as été remplacé suite à tes absences"); }
        return;
    }
    if (!p->hired && ph != P_EXPL) {
        if (!fund(p, phase_cost(p, ph))) {
            p->stall++;
            msg(RED "⏸ « %s » : trésorerie insuffisante, projet en pause (%d/8)." RST, p->title, p->stall);
            if (p->stall >= 8) abandon(p, "faute de trésorerie");
            return;
        }
    }
    if (p->hired && ph == P_TOUR && p->cachet > 0) {
        char d[44]; sf(d, 44, "Cachet : %s", p->title);
        int weeks=p->dur[P_TOUR];
        i64 before=p->cachet*p->wk/weeks, after=p->cachet*(p->wk+1)/weeks;
        i64 fee=g.agent ? after/10-before/10 : 0;
        i64 net=estimated_net(after)-estimated_net(before);
        g.fees+=fee; g.taxes+=after-before-fee-net;
        pay_p(net,d);
    }
    if (p->type == T_SPECT && ph == P_TOUR) {
        int seats = 300 + (int)(g.fame * 45), fill = 30 + (int)(p->quality * 0.55f + g.fame * 0.15f);
        if (fill > 100) fill = 100;
        i64 rev = (i64)3 * seats * fill / 100 * 42;
        pay_rev(rev, "Billetterie spectacle"); p->revenue += rev;
        ADJ(g.fame, 0.05f);
    }
    if (ph == P_EXPL) {
        if (p->type == T_FILM) {
            int i = p->wk < 12 ? p->wk : 11;
            i64 e = (i64)((float)p->entries * WEEKW[i] / 100.0f);
            p->entries_cum += e;
            if (!p->hired) {
                i64 r = (i64)((float)p->prodnet * WEEKW[i] / 100.0f);
                if (r > 0) { pay_rev(r, "Recettes salles"); p->revenue += r; }
                if (p->wk == 5 && p->credit) { pay_c(p->credit, "Crédit d'impôt cinéma"); p->revenue += p->credit; }
                if (p->wk == p->dur[5] - 1) { pay_rev(p->anc, "Ventes TV / VOD / export"); p->revenue += p->anc; }
            }
        } else if (!p->hired && p->anc > 0 && p->dur[5] > 0) {
            pay_rev(p->anc / p->dur[5], "Recettes d'exploitation"); p->revenue += p->anc / p->dur[5];
        }
    }
    p->wk++;
    if (p->wk >= p->dur[ph]) advance(p);
}

/* ---------- Offres reçues ---------- */
static const char *film_title(void) {
    static const char *first[]={"Dernier métro","La cavale","Un été","Le faussaire","Les intrus","Un gage","Le bal","Rendez-vous","Le casse","Les disparus","Le pacte","La doublure","Deux tickets","Le fantôme","Les noces","Panique","La fugue","Un alibi","Le manuscrit","Les oubliés","La relève","Le banquet","Les cousins","Le pari","Une lettre","La course","Les témoins","La planque","Les adieux","L'escale","Le tournage","Un dimanche"};
    static const char *last[]={"à Belleville","sous la neige","en sous-sol","chez Lulu","avant minuit","au terminus","sur la digue","du côté nord","à crédit","sans témoin","en plein vol","dans le brouillard","au palace","à huis clos","au bout du quai","avant la crue","en cavale","sur la corniche","à Montreuil","au camping","sous les néons","au dernier étage","en première classe","au petit matin","à contretemps","sur la côte","au dancing","en eaux troubles","en août","à la frontière","à Pigalle","au bout du monde"};
    static char title[48];
    for(int attempt=0;attempt<32;attempt++) {
        if(chance(5)) scpy(title,TITLES[rnd(0,23)],48);
        else sf(title,48,"%s %s",first[rnd(0,31)],last[rnd(0,31)]);
        int duplicate=0;
        for(int i=0;i<g.nf;i++) duplicate|=seq(title,g.fl[i].t);
        for(int i=0;i<MAXP;i++) if(g.pr[i].used) duplicate|=seq(title,g.pr[i].title);
        for(int i=0;i<MAXO;i++) if(g.of[i].used) duplicate|=seq(title,g.of[i].title);
        if(!duplicate) break;
    }
    return title;
}
static void gen_offer(void) {
    int slot = -1, r = rnd(1, 100);
    for (int i = 0; i < MAXO; i++) if (!g.of[i].used) { slot = i; break; }
    if (slot < 0) return;
    Offer *o = &g.of[slot]; g.cinema.negotiated[slot]=0; memset(o, 0, sizeof *o);
    int f = (int)g.fame;
    o->used = 1; o->expire = rnd(3, 6); o->genre = rnd(0, 4); o->dirIdx = -1;
    o->type = r <= 34 ? T_FILM : r <= 52 ? T_SERIE : r <= 72 ? T_PUB : r <= 84 ? T_VOIX : T_COURT;
    o->script = rnd(30, 80); o->dirSkill = rnd(35, 80); o->castpow = rnd(20, 70);
    scpy(o->title, film_title(), 48);
    switch (o->type) {
    case T_FILM: o->cachet = 30000 + (i64)f * f * 40; o->budget = rnd(15, 90) * 100000LL; scpy(o->partner, DISTRIB[rnd(0, 5)], 28); break;
    case T_SERIE: o->cachet = (30000 + (i64)f * f * 40) * 6 / 10; o->budget = rnd(10, 40) * 100000LL; scpy(o->partner, DIFFUS[rnd(0, 7)], 28); break;
    case T_COURT: o->cachet = 2000 + f * 50; o->budget = rnd(3, 15) * 10000LL; scpy(o->partner, "Boîte de prod indépendante", 28); break;
    case T_PUB: o->cachet = 20000 + (i64)f * 1800; scpy(o->partner, CLIENTS[rnd(0, 5)], 28); sf(o->title, 48, "Spot TV — %s", o->partner); break;
    default: o->cachet = 8000 + (i64)f * 400; scpy(o->partner, VOIXP[rnd(0, 3)], 28); sf(o->title, 48, "Voix — %s", o->partner); break;
    }
    o->cachet = o->cachet * rnd(85, 115) / 100;
    if ((o->type == T_FILM || o->type == T_SERIE)) {
        /* Acteurs confirmés : 20 % de sollicitation. Jeunes : 10 % (50 % de moins).
         * L'auteur d'un projet signe sa proposition dans le nom du partenaire. */
        int best = -1;
        if (chance(20)) for (int i = 0; i < NC + NROS; i++)
            if (p_ok(i) && P(i)->kind != K_YOUNG && *RELP(i) >= 55 && P(i)->dir >= 45 &&
                (best < 0 || *RELP(i) > *RELP(best))) best = i;
        if (best < 0 && chance(10)) {
            int pool[NROS], n = 0;
            for (int j = 0; j < NROS; j++) if (g.biz.ros[j].used && g.biz.ros[j].kind == K_YOUNG && g.biz.ros[j].rel >= 40) pool[n++] = NC + j;
            if (n) best = pool[rnd(0, n - 1)];
        }
        if (best >= 0) { o->dirIdx = best; o->dirSkill = P(best)->dir; o->script += 8; scpy(o->partner, P(best)->name, 28); }
    }
    if (o->type == T_FILM && duo_active() && *RELP(g.biz.partner) >= 60 && chance(10)) {
        int pi = g.biz.partner; o->duo = 1; o->dirIdx = pi; o->dirSkill = P(pi)->dir > 40 ? P(pi)->dir : 45; o->script += 6; o->castpow = 70; o->cachet = o->cachet * 13 / 10;
        sf(o->title, 48, "%s : %s", duo_label(), film_title()); sf(o->partner, 28, "Duo %s", duo_label());
    }
    if (o->script > 95) o->script = 95;
}

/* Une proposition d'un million brut, tirée une seule fois par mois (1 %). */
static int gen_jackpot_offer(void) {
    int free = -1;
    for (int i = 0; i < MAXO; i++) if (!g.of[i].used) { free = i; break; }
    if (free < 0) return 0;
    gen_offer();
    Offer *o = &g.of[free]; if (!o->used) return 0;
    o->type = T_FILM; o->cachet = 1000000; o->budget = 20000000;
    o->expire = 8; o->script = rnd(65, 96); o->dirSkill = rnd(70, 95);
    o->castpow = rnd(70, 98); o->dirIdx = -1; o->duo = 0;
    scpy(o->partner, "Contrat film premium", 28);
    sf(o->title, 48, "Grand film : %s", film_title());
    msg(GRN "OFFRE EXCEPTIONNELLE : contrat de cinéma avec cachet de 1 000 000 € !" RST);
    return 1;
}

static int asked_project(const char *name) {
    for(int i=0;i<g.cinema.asked_count;i++) if(seq(name,g.cinema.asked[i])) return 1;
    return 0;
}
static int request_project(Person *q,int director,int relation) {
    if(asked_project(q->name)) return bz(0,"Tu as déjà demandé un projet à %s cette semaine.",q->name);
    int slot=0;
    while(slot<MAXO && g.of[slot].used) slot++;
    if(slot==MAXO) return bz(0,"Tes propositions en attente sont complètes.");
    if(g.cinema.asked_count>=96) return bz(0,"Carnet de demandes complet cette semaine.");
    scpy(g.cinema.asked[g.cinema.asked_count++],q->name,32);
    if((q->kind!=K_YOUNG && q->dir<50) || !chance(10+relation*7/10))
        return bz(0,"%s n’a rien à proposer cette semaine.",q->name);
    gen_offer();
    Offer *o=&g.of[slot];
    if(o->type!=T_SERIE) o->type=T_FILM;
    scpy(o->title,film_title(),48);
    o->budget=rnd(15,60)*100000LL;
    o->cachet=(30000+(i64)g.fame*(i64)g.fame*40)*rnd(85,115)/100;
    o->duo=0; o->season2=0; o->dirIdx=director; o->dirSkill=q->dir;
    scpy(o->partner,q->name,sizeof o->partner); o->expire=6;
    return bz(1,"%s te propose « %s ».",q->name,o->title);
}
static int total_load(void);
static int accept_offer(Offer *o, i64 cachet) {
    for (int i = 0; i < MAXP; i++) if (!g.pr[i].used) {
        int overload=total_load()-CAP;
        if(overload>0 && chance((overload>=12?95:8*overload))){o->used=0;return -1;}
        Project *p = &g.pr[i]; memset(p, 0, sizeof *p);
        p->used = 1; p->hired = 1; p->acts = 1; p->type = o->type; p->genre = o->genre;
        scpy(p->title, o->title, 48); scpy(p->partner, o->partner, 24);
        for (int k = 0; k < 6; k++) p->dur[k] = TDF[o->type].dur[k];
        if (o->type == T_FILM) { p->dur[0] = rnd(4, 20); p->dur[1] = rnd(4, 8); p->dur[2] = rnd(7, 11); }
        else if (o->type == T_SERIE) { p->dur[0] = rnd(4, 16); p->dur[1] = rnd(3, 6); p->dur[2] = rnd(8, 12); }
        else if (o->type == T_COURT) { p->dur[0] = rnd(2, 10); p->dur[1] = 2; }
        else if (o->type == T_PUB) p->dur[0] = rnd(1, 6);
        else p->dur[0] = rnd(1, 4);
        p->budget = o->budget; p->cachet = cachet; p->script = o->script; p->dirIdx = o->dirIdx;
        p->dirSkill = o->dirSkill; p->castpow = o->castpow; p->duo = o->duo ? duo_bonus() : 0; p->season2 = 0;
        p->phase = P_DEV; p->wk = 0;
        o->used = 0; return 1;
    }
    return 0;
}

/* ---------- Boucle hebdomadaire ---------- */
static void random_event(void);
#ifdef GUI_BUILD
static void pol_init_leaders(void);
static int pol_load(void);
static void pol_week(void);
static void pres_week(void);
static void government_week(void);
static void ger_week(void);
#endif
static int total_load(void) {
    int t = 0;
#ifdef GUI_BUILD
    if (g.pres.active) return 0;
    t += pol_load();
#endif
    for (int i = 0; i < MAXP; i++) if (g.pr[i].used) t += proj_load(&g.pr[i]);
    return t;
}

#include "phone.inc"  /* royalties + téléphone de Penguilly Tanguy David (logique) */
static int skip_carry;        /* skip : jours écoulés depuis le dernier tick du moteur (0..6), non sauvegardé */
static void new_game_state(int diff) {
    memset(&g, 0, sizeof g); g.season.tutorial_active=1; skip_carry = 0;
    g.magic = MAGIC; g.size = (int)sizeof g; g.day = 319; g.week = 1; g.age = 54; g.diff = diff;
    scpy(g.co_name, "4 Mecs à Lunettes", 32);   /* société de production réelle de Ramzy (annuaire Unifrance) */
    /* Estimations de départ (aucune donnée publique fiable : valeurs de jeu) */
    if (diff == 0) { g.cash = 750000; g.co = 120000; g.loan = 0; }
    else if (diff == 1) { g.cash = 140000; g.co = 30000; g.loan = 150000; }
    else { g.cash = 3000000; g.co = 800000; }
    g.health = 78; g.mental = 72; g.family = 70; g.fame = 72; g.prestige = 55;
    g.act = 82; g.wri = 62; g.dir = 45; g.trainvie = 1; g.agent = 1;
    biz_init(0);
    love_init(); med_init(); phone_init(); economy_init();
#ifdef GUI_BUILD
    pol_init_leaders();
#endif
    g.plan[A_FAMILLE] = 2; g.plan[A_REPOS] = 1; g.plan[A_SPORT] = 1; g.plan[A_RESEAU] = 1;
    static const char *hist[][2] = {{"H (série)", "1998"}, {"La Tour Montparnasse infernale", "2001"}, {"Double Zéro", "2004"}, {"Steak", "2007"}, {"Seuls Two", "2008"}, {"Platane (série)", "2011"}};
    for (int i = 0; i < 6; i++) { scpy(g.fl[i].t, hist[i][0], 48); g.fl[i].year = (hist[i][1][0] - '0') * 1000 + (hist[i][1][1] - '0') * 100 + (hist[i][1][2] - '0') * 10 + (hist[i][1][3] - '0'); scpy(g.fl[i].res, "carrière passée", 40); }
    g.nf = 6; quest_activate();
    gen_offer(); gen_offer();
}

static int tick_days = 7;   /* jours ajoutés au calendrier par un tick du moteur (7 en jeu normal ; ajusté par le skip) */
static void next_week(void) {
    static const i64 cost_unit[NA] = {0, 0, 0, 120, 0, 90, 150};
    nrep = 0; g.w_in = g.w_out = 0; g.called = 0; g.biz.cmask2 = 0; g.cinema.asked_count=0;
    g.day += tick_days; g.week++;
    if (g.week % 52 == 1) { g.age++; msg(YEL "🎂 Joyeux anniversaire Ramzy ! Tu as maintenant %d ans." RST, g.age); }
#ifdef GUI_BUILD
    /* Même élu Président, tu conserves projets, revenus, Dating Sim et carrière. */
#endif

    pay_p(-living(), "Vie courante (logement, courses, assurances)");
    if (co_fixed()) pay_c(-co_fixed(), "Frais fixes de la société");
    if (g.loan > 0) { if (g.biz.cotype) pay_p(-(g.loan * 5 / 100 / 52), "Intérêts du prêt"); else pay_c(-(g.loan * 5 / 100 / 52), "Intérêts du prêt"); }
    if (g.co < 0 && g.cash > 20000 - g.co) { i64 need = -g.co + 2000; pay_p(-need, "Renflouement société"); pay_c(need, "Apport de Ramzy"); msg(YEL "La société était à découvert : tu as renfloué %s." RST, eur(need)); }

    int load = total_load(), over = load > CAP ? load - CAP : 0;
    int free_ = CAP - load; if (free_ < 0) free_ = 0;
    if (g.burn > 0 || g.hosp > 0) {
        if (g.burn > 0) { g.burn--; ADJ(g.mental, 5); ADJ(g.health, 2); msg(MAG "🛋 Burn-out : repos forcé (%d sem. restantes)." RST, g.burn); }
        if (g.hosp > 0) { g.hosp--; ADJ(g.health, 6); ADJ(g.mental, 1); pay_p(-1500, "Clinique / soins"); msg(MAG "🏥 Hospitalisé (%d sem. restantes)." RST, g.hosp); }
        free_ = 0;
    } else {
        int used = 0; int firstdev = -1;
        for (int i = 0; i < MAXP; i++) if (g.pr[i].used && !g.pr[i].hired && g.pr[i].phase == P_DEV && g.pr[i].type != T_PUB) { firstdev = i; break; }
        for (int a = 0; a < NA; a++) for (int u = 0; u < g.plan[a] && used < free_; u++) {
            if (cost_unit[a] && g.cash < cost_unit[a]) continue;
            used++; if (cost_unit[a]) pay_p(-cost_unit[a], AN[a]);
            switch (a) {
            case A_REPOS: ADJ(g.mental, 3); ADJ(g.health, 1); break;
            case A_FAMILLE: ADJ(g.family, 4); ADJ(g.mental, 1.5f); love_famtime(); break;
            case A_SPORT: ADJ(g.health, 2.5f); ADJ(g.mental, 0.8f); break;
            case A_RESEAU: { int pool[NC + NROS], np = 0; for (int q = 0; q < NC + NROS; q++) if (p_ok(q)) pool[np++] = q;   /* contacts + talents de l'écurie */
                relup_(pool[rnd(0, np - 1)], rnd(2, 5)); ADJ(g.fame, 0.12f); ADJ(g.family, -1); break; }
            case A_ECRIRE: ADJ(g.mental, -0.2f); g.wri += 0.2f; if (g.wri > 100) g.wri = 100;
                if (firstdev >= 0 && g.pr[firstdev].script < 92) g.pr[firstdev].script += 3; break;
            case A_THERAPIE: ADJ(g.mental, 5); break;
            case A_FORMATION: g.act += 0.3f; if (g.act > 100) g.act = 100; ADJ(g.mental, 0.5f); break;
            }
        }
    }
    /* dérive naturelle */
    if (!(g.burn > 0 || g.hosp > 0)) {
        ADJ(g.mental, -(1.0f + 0.4f * (float)load));
        ADJ(g.health, -(0.6f + (g.age > 50 ? (g.age - 50) * 0.03f : 0) + 0.2f * (float)load));
        ADJ(g.family, -(0.8f + 0.25f * (float)load) + (g.trainvie == 0 ? -0.5f : g.trainvie == 2 ? 0.5f : 0));
    }
    if (over) {
        ADJ(g.health, -1.5f * (float)over); ADJ(g.mental, -2.5f * (float)over); ADJ(g.family, -2.0f * (float)over);
        msg(RED "⚠ Surcharge de travail (%d/%d) : santé, bonheur et famille en souffrent." RST, load, CAP);
        for (int i = 0; i < MAXP; i++) if (g.pr[i].used && proj_load(&g.pr[i]) > 0 && over >= 2) g.pr[i].neglect++;
    }
    /* projets */
    for (int i = 0; i < MAXP; i++) if (g.pr[i].used) step_project(&g.pr[i]);
    /* notoriété si inactif */
    ADJ(g.fame, load == 0 ? -0.15f : -0.07f); ADJ(g.prestige, -0.03f);
    for (int i = 0; i < NC; i++) if (g.rel[i] > 25 && chance(22)) g.rel[i]--;

    /* seuils */
    if (g.mental <= 5 && g.burn == 0) { g.burn = rnd(5, 8); msg(RED "💥 BURN-OUT ! Médecin : arrêt complet de %d semaines." RST, g.burn); ADJ(g.mental, 10); }
    if (g.health < 25 && g.hosp == 0 && chance(12)) { g.hosp = rnd(3, 6); msg(RED "🚑 Malaise : hospitalisation de %d semaines." RST, g.hosp); }
    if (g.health <= 0) {
        g.nhosp++; g.hosp = 8; g.health = 20;
        if (g.nhosp >= 3) g.over = 2;
        else msg(RED "🚑 Ton corps lâche : hospitalisation de 8 semaines (alerte %d/3)." RST, g.nhosp);
    }
    roy_week();    /* royalties des œuvres sorties il y a plus d'un an */
    med_week();    /* épidémie zombie (onglet Médecine) */
    love_week();   /* relations avec les proches ; le / la conjoint(e) peut te quitter si la relation reste très basse */
    if (g.family < 15) g.lowfam++; else g.lowfam = 0;
    if (g.lowfam >= 6) { g.lowfam = 0; ADJ(g.mental, -10); love_crisis(); }
    if (g.cash < -30000) g.negweeks++; else g.negweeks = 0;
    if (g.negweeks >= 6) g.over = 3;
    if (g.age >= 100) g.over = 1;
#ifdef GUI_BUILD
    if (g.pres.active) pres_week(); else pol_week();
    government_week();
    economy_week();
    /* La limite absolue de 100 ans s'applique aussi au président en exercice. */
#endif

    if(g.season.annual_roll!=cur_year()){
        g.season.annual_roll=cur_year();
        if(chance(1)){g.season.ballon_year=cur_year();msg(YEL "Ton nom a atterri au Ballon d’Or au lieu des Oscars. Le public te fait sacrer Ballon d’Or, même sans carrière de football !" RST);msg(GRN "Ta nomination aux Oscars est confirmée." RST);}
    }
    phone_week();  /* messages de Penguilly et de Chantal */
#ifdef GUI_BUILD
    ger_week();    /* applique les voeux arrivés à échéance */
#endif
    biz_week(1);   /* année, retraites, académie, salaire / dotation de la maison, commissions d'écurie */

    /* Chaque nouveau mois : un seul tirage de 1 % pour un film à 1 M€ brut. */
    { int month_id = cur_year() * 12 + cur_month();
      if (!g.v9.offer_month) g.v9.offer_month = month_id;
      else if (month_id != g.v9.offer_month) {
          g.v9.offer_month = month_id;
          if (chance(1)) gen_jackpot_offer();
      }
    }
    /* offres */
    for (int i = 0; i < MAXO; i++) if (g.of[i].used && --g.of[i].expire <= 0) { msg(DIM "L'offre « %s » a expiré." RST, g.of[i].title); g.of[i].used = 0; }
    int po = 22 + (int)(g.fame / 4) + (g.agent ? 10 : 0); if (po > 55) po = 55;
    if (chance(po)) { gen_offer(); msg(YEL "📨 Ton agent a reçu une nouvelle proposition." RST); }
    if (g.week % 4 == 0 && g.cash > 0 && g.cash < 10000 && g.co > 20000) msg(YEL "💡 Ton compte perso est bas : pense à te verser un salaire depuis la société." RST);
    { int done = quest_scan(); if (done) msg(GRN "🏅 %d nouvelle(s) quête(s) accomplie(s) ! Voir la médaille en haut à droite." RST, done); }
}

/* ---------- Passer le temps : de 1 jour à 1 mois ----------
 * Le moteur simule par « semaines » : chaque tranche de 7 jours écoulés déclenche un tick complet (frais, projets,
 * santé, offres…). Le reste (moins de 7 jours) est reporté (skip_carry) : le calendrier avance quand même, au jour près.
 * Le skip s'arrête tout seul si la partie se termine ou si un événement qui demande une décision t'attend. */
#define SKIP_MAX 90
static int skip_ticks;        /* ticks réellement joués par le dernier skip */
static int skip_days_done;    /* jours réellement écoulés lors du dernier skip */
static char skip_acc[MAXREP][120];

static int skip_interrupt(void) {
    if (g.over) return 1;
#ifdef GUI_BUILD
    if (g.pol.elec_show) return 1;
    if (g.pres.active && (g.pres.leg_show || g.pres.ev_pending)) return 1;
#endif
    return 0;
}
static int skip_time(int n) {
    if (n < 1) n = 1;
    if (n > SKIP_MAX) n = SKIP_MAX;
    int c = skip_carry, T = (c + n) / 7, start = g.day, el = 0, na = 0, broke = 0;
    i64 win = 0, wout = 0;
    skip_ticks = 0;
    nrep = 0; g.w_in = g.w_out = 0;
    if (T == 0) {                       /* moins d'une semaine de jeu : seul le calendrier avance */
        g.day += n; if(g.biz.init && g.biz.year!=cur_year()) biz_year(cur_year()); skip_carry = c + n; skip_days_done = n;
        msg(CYN "⏩ %d jour%s passe%s (du %s au %s). Rien de notable : le temps file." RST, n, n > 1 ? "s" : "", n > 1 ? "nt" : "", datestr(start), datestr(g.day));
        return 0;
    }
    for (int t = 0; t < T; t++) {
        int step = (t == T - 1) ? n - 7 * (T - 1) : 7;
        int notified=g.season.clear_notice,prev_day=g.day;
        tick_days = step;
        next_week();
        tick_days = 7;
        el += step; skip_ticks++;
        win += g.w_in; wout += g.w_out;
        for (int i = 0; i < nrep && na < MAXREP - 1; i++) scpy(skip_acc[na++], rep[i], 120);
        if (g.season.invitation || (prev_day<g.season.primary_end-30 && g.day>=g.season.primary_end-30 && g.day<g.season.primary_end && !g.season.primary_join && g.pol.party1) || skip_interrupt() || (!notified && g.season.clear_notice)) { broke = (t < T - 1); break; }
    }
    skip_carry = broke ? 0 : (c + n) % 7;
    skip_days_done = el;
    g.w_in = win; g.w_out = wout;
    nrep = 0;
    if (broke) msg(YEL "⏸ Skip interrompu après %d jour%s (du %s au %s) : un événement important t'attend." RST, el, el > 1 ? "s" : "", datestr(start), datestr(g.day));
    else msg(CYN "⏩ %d jour%s écoulé%s (du %s au %s) : %d semaine%s de jeu simulée%s." RST, el, el > 1 ? "s" : "", el > 1 ? "s" : "", datestr(start), datestr(g.day), skip_ticks, skip_ticks > 1 ? "s" : "", skip_ticks > 1 ? "s" : "");
    for (int i = 0; i < na && nrep < MAXREP; i++) scpy(rep[nrep++], skip_acc[i], 120);
    return skip_ticks;
}

#ifdef GUI_BUILD
#include "pol.inc"   /* partis, présidentielles, gestion du pays */
#include "gerard.inc" /* voeux annuels de Gérard */
#include "gui.inc"   /* interface graphique 2D (Win32/GDI) */
#else
#include "ui.inc"    /* interface console d'origine */
#endif
