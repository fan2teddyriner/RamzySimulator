/* biz.inc - boîtes de production, duo, académie des talents, retraites (logique, sans interface).
 * Inclus par ramzy.c juste après les fonctions d'argent. Utilisé par les deux interfaces (console / graphique).
 * AVERTISSEMENT : fan-game / parodie. Personnalités citées à titre de personnages de jeu ; notoriété, âges et
 * profils sont des ESTIMATIONS DE JEU (aucun jugement, aucune prise de position, aucun propos prêté à qui que ce soit).
 * Les "jeunes espoirs" sont des personnages fictifs générés au hasard. */

#define CT (g.biz.ct)
static Person *P(int i) { return i < NC ? &g.biz.ct[i] : &g.biz.ros[i - NC]; }
static int *RELP(int i) { return i < NC ? &g.rel[i] : &g.biz.ros[i - NC].rel; }
static int p_ok(int i) { return i >= 0 && i < NC + NROS && (i==0 || (i>=NC && g.biz.ros[i-NC].used)); }
static int abs_i(int v) { return v < 0 ? -v : v; }
static int fee_of(int star, int act) { return star * star / 9 + act / 2; }
static void relup_(int i, int v) { int *r = RELP(i); *r += v; if (*r > 100) *r = 100; if (*r < 0) *r = 0; }

static const char *KINDN[5] = {"Acteur confirmé", "Personnalité", "Politique", "Jeune espoir", "SUPERSTAR"};

/* ---------- Maisons de production (profil de jeu estimé) ---------- */
typedef struct { const char *name, *desc; int fin, qual, share, grant, salary, minfame, minprest, mask, open; } Comp;
/* fin : bonus de probabilité de financement · qual : bonus de qualité · share : part de la maison sur les recettes (%)
 * grant : dotation de production (k€) · salary : salaire annuel net (k€) · mask : équipe fournie (1 direction, 2 assistant, 4 communication)
 * open : chances de base que le patron accepte une suggestion de recrutement (%) */
static const Comp COMP[NCOMP] = {
    {"Gaumont", "Major historique : gros moyens, réseau mondial, patron exigeant", 14, 3, 35, 3000, 220, 62, 50, 7, 40},
    {"Pathé", "Major du cinéma populaire, très présente en comédies", 14, 3, 35, 3000, 220, 62, 50, 7, 40},
    {"StudioCanal", "Filiale cinéma de Canal+ : préachats, films et séries", 12, 3, 33, 2500, 200, 58, 48, 7, 40},
    {"UGC", "Producteur-distributeur adossé à un réseau de salles", 10, 2, 30, 2000, 180, 55, 45, 3, 45},
    {"Mandarin Production", "Producteur indépendant de comédies et de séries", 8, 3, 28, 1200, 150, 48, 40, 3, 50},
    {"Quad Productions", "Producteur de comédies grand public", 8, 3, 28, 1200, 150, 48, 40, 3, 50},
    {"Fidélité Films", "Producteur indépendant, du film d'auteur à la comédie", 7, 2, 26, 1000, 130, 42, 38, 3, 55},
    {"Chi-Fou-Mi Productions", "Petite maison à taille humaine : liberté, peu de moyens", 5, 2, 22, 600, 100, 30, 25, 1, 65},
    {"Marathon", "Groupe spécialisé dans les séries télé", 6, 2, 22, 700, 110, 35, 28, 1, 60}};

static int has_s(int i) { return g.biz.cotype ? (COMP[g.biz.host].mask >> i) & 1 : g.staff[i]; }
static int house_q(void) { return g.biz.cotype ? COMP[g.biz.host].qual : 0; }
static int house_fin(void) { return g.biz.cotype ? COMP[g.biz.host].fin : 0; }
static const char *co_label(void) { return g.biz.cotype ? COMP[g.biz.host].name : g.co_name; }
/* Recettes d'exploitation : en tant qu'employé(e), la maison prélève sa part */
static void pay_rev(i64 a, const char *d) {
    if (g.biz.cotype && a > 0) { i64 cut = a * COMP[g.biz.host].share / 100; g.biz.cut_total += (int)(cut / 100); a -= cut; }
    pay_c(a, d);
}
static i64 roster_upkeep(void) { /* par semaine, à la charge du / de la patron(ne) */
    i64 t = 0; if (g.biz.cotype) return 0;
    for (int j = 0; j < NROS; j++) if (g.biz.ros[j].used) t += 60 + g.biz.ros[j].star * 6;
    return t;
}

/* ---------- Messages d'action (même principe que pn() de la politique) ---------- */
static const char *bz_msg; static int bz_ok; static char bz_buf[220];
static int bz(int ok, const char *f, ...) { va_list ap; va_start(ap, f); vsf(bz_buf, (int)sizeof bz_buf, f, ap); va_end(ap); bz_msg = bz_buf; bz_ok = ok; return ok; }

/* ---------- Personnes ---------- */
typedef struct { const char *name, *job; int star, age, cat; } Fam; /* cat : 0 sport · 1 musique · 2 web · 3 télé */
static const Fam STARS[] = {
    {"Paul Pogba", "Footballeur international", 84, 33, 0}, {"Nicolas Jackson", "Footballeur international", 70, 25, 0},
    {"Kylian Mbappé", "Footballeur international", 95, 27, 0}, {"Antoine Griezmann", "Footballeur international", 86, 35, 0},
    {"N'Golo Kanté", "Footballeur international", 78, 35, 0}, {"Karim Benzema", "Footballeur international", 88, 38, 0},
    {"Olivier Giroud", "Footballeur international", 76, 40, 0}, {"Patrice Evra", "Ex-footballeur international", 70, 45, 0},
    {"Thierry Henry", "Ex-footballeur international", 85, 49, 0}, {"Zinédine Zidane", "Ex-footballeur, entraîneur", 95, 54, 0},
    {"Teddy Riner", "Judoka, champion olympique", 80, 37, 0}, {"Antoine Dupont", "Rugbyman international", 82, 30, 0},
    {"Tony Parker", "Ex-basketteur", 80, 44, 0}, {"Marie-José Pérec", "Ex-athlète, championne olympique", 72, 58, 0},
    {"Léon Marchand", "Nageur, champion olympique", 80, 24, 0}, {"Florent Manaudou", "Nageur, champion olympique", 68, 36, 0},
    {"Aya Nakamura", "Chanteuse", 88, 31, 1}, {"Stromae", "Chanteur", 88, 41, 1}, {"Gims", "Chanteur", 80, 40, 1},
    {"Soprano", "Rappeur", 74, 47, 1}, {"Orelsan", "Rappeur", 78, 44, 1}, {"Angèle", "Chanteuse", 78, 31, 1},
    {"Jul", "Rappeur", 72, 38, 1}, {"Vitaa", "Chanteuse", 68, 42, 1}, {"Zaz", "Chanteuse", 66, 46, 1}, {"Christophe Maé", "Chanteur", 64, 51, 1},
    {"Squeezie", "Youtubeur", 85, 30, 2}, {"Inoxtag", "Youtubeur", 78, 24, 2}, {"Cyprien", "Youtubeur", 80, 37, 2},
    {"Norman", "Youtubeur", 75, 37, 2}, {"Léna Situations", "Créatrice de contenus", 75, 30, 2}, {"Tibo InShape", "Youtubeur", 80, 34, 2},
    {"Ncuti Gatwa", "Acteur", 78, 34, 3}, {"Michou", "Youtubeur", 70, 28, 2}, {"Nagui", "Animateur télé", 78, 64, 3}, {"Karine Le Marchand", "Animatrice télé", 75, 58, 3},
    {"Laurent Ruquier", "Animateur télé", 70, 63, 3}, {"Stéphane Bern", "Animateur télé", 68, 63, 3}};
#define NSTARS ((int)(sizeof STARS / sizeof STARS[0]))
/* Personnages superstars : profils parodiques / fictifs du simulateur, sans lien avec une performance réelle.
 * 10 profils uniques ; une arrivée une année sur deux, à la place d'un jeune espoir.
 * g.biz.pad[0] : masque persistant des 10 profils déjà apparus. */
static const Fam SUPERSTARS[10] = {
    {"Valérie Pécresse", "Présidente de la région Île-de-France", 100, 59, 4},
    {"Albert Wesker", "Employé de Umbrella Corp", 100, 46, 3},
    {"Crazy Frog", "Un monstre grenouille", 100, 20, 3},
    {"Charlie Chaplin", "Acteur muet", 100, 36, 3},
    {"Jean Reno", "Acteur", 100, 78, 3},
    {"Joseph Staline", "Dictateur de l'URSS", 100, 60, 4},
    {"Hatsune Miku", "Vocaloid", 100, 19, 1},
    {"Magdelena Franczyzek", "Sorcière polonaise", 100, 25, 3},
    {"Jules César", "Le gars de la Rome Antique", 100, 55, 4},
    {"Franck Leboeuf", "Ancien footballeur", 100, 58, 0}
};
static Person super_make(int idx, int year) {
    Person r; const Fam *f = &SUPERSTARS[idx]; memset(&r, 0, sizeof r);
    r.used = 1; r.kind = K_SUPERSTAR; scpy(r.name, f->name, 32); scpy(r.job, f->job, 44);
    r.age = f->age + year - 2026; r.star = r.act = r.dir = r.pot = r.chem = r.rel = 100;
    r.fee = fee_of(100, 100); r.retire = 999; return r;
}

static const Fam POLS[] = {
    {"Nicolas Sarkozy", "Ancien président de la République", 90, 71, 4}, {"François Hollande", "Ancien président de la République", 78, 72, 4},
    {"Ségolène Royal", "Ancienne ministre, ex-candidate à la présidentielle", 66, 73, 4}, {"Manuel Valls", "Ancien Premier ministre", 60, 64, 4},
    {"Dominique de Villepin", "Ancien Premier ministre", 66, 72, 4}, {"Jean-Pierre Raffarin", "Ancien Premier ministre", 56, 78, 4},
    {"Christiane Taubira", "Ancienne ministre de la Justice", 66, 74, 4}, {"Roselyne Bachelot", "Ancienne ministre, chroniqueuse", 64, 80, 4}};
#define NPOLS ((int)(sizeof POLS / sizeof POLS[0]))

static const char *YFIRST[] = {"Inès", "Yanis", "Chloé", "Mehdi", "Lina", "Théo", "Sarah", "Nolan", "Manon", "Rayan", "Jade", "Eliott", "Anaïs", "Samy", "Maëlys", "Lucas",
    "Camille", "Ilyes", "Louna", "Gaspard", "Yasmine", "Tom", "Zoé", "Amine", "Clara", "Noé", "Salomé", "Bilal", "Léonie", "Malo", "Nour", "Axel", "Océane", "Karim", "Mila", "Ethan", "Sofia", "Adem", "Élise", "Mathis"};
static const char *YLAST[] = {"Marchetti", "Benali", "Lefèvre", "Diallo", "Moreau", "Haddad", "Fontaine", "Traoré", "Garnier", "Ouali", "Perrin", "Kone", "Rousseau", "Mansouri", "Vidal", "Nguyen",
    "Lemaire", "Cissé", "Delorme", "Amrani", "Brun", "Sylla", "Aubry", "Khelifi", "Mercier", "Bouzid", "Charpentier", "Fofana", "Lacroix", "Belkacem", "Roche", "Mbaye", "Girard", "Zerrouki", "Dupuis", "Camara", "Collet", "Bensaïd", "Noël", "Toure"};
static const char *YJOB[] = {"Stand-up (scènes ouvertes)", "Sortie du Conservatoire d'art dramatique", "Vidéos humoristiques en ligne", "Troupe d'improvisation", "Court-métrage remarqué en festival",
    "École de cinéma", "Chronique radio humoristique", "Série web virale", "Théâtre de rue et cabaret", "Révélation d'un festival d'humour"};
#define NYF ((int)(sizeof YFIRST / sizeof YFIRST[0]))
#define NYJ ((int)(sizeof YJOB / sizeof YJOB[0]))

static int seq(const char *a, const char *b) { while (*a && *a == *b) { a++; b++; } return *a == *b; }   /* égalité de chaînes (pas de CRT) */
static int deceased(const char *name) {
    char key[28]; scpy(key,name,sizeof key);
    for(int i=0;i<g.cinema.dead_count;i++) if(seq(key,g.cinema.deceased[i])) return 1;
    return 0;
}
static int name_taken(const char *n) {
    if(deceased(n)) return 1;
    for (int i = 0; i < NC; i++) if (seq(g.biz.ct[i].name, n)) return 1;
    for (int i = 0; i < NROS; i++) if (g.biz.ros[i].used && seq(g.biz.ros[i].name, n)) return 1;
    for (int i = 0; i < NACAD; i++) if (g.biz.ac[i].used && seq(g.biz.ac[i].name, n)) return 1;
    return 0;
}
static Person gen_young(int year, int relieve) {
    Person p; memset(&p, 0, sizeof p); p.used = 1; p.kind = relieve ? K_ACTOR : K_YOUNG;
    for (int t = 0; t < 40; t++) { sf(p.name, 32, "%s %s", YFIRST[rnd(0, NYF - 1)], YLAST[rnd(0, NYF - 1)]); if (!name_taken(p.name)) break; }
    (void)year;
    if (relieve) {
        p.age = rnd(29, 42); p.star = rnd(24, 48); p.act = rnd(52, 80); p.dir = rnd(20, 62); p.pot = p.act + rnd(0, 8);
        scpy(p.job, "Comédien(ne) de la nouvelle génération", 44); p.retire = rnd(68, 80);
    } else {
        p.age = rnd(19, 32); p.star = rnd(3, 22); p.act = rnd(25, 60); p.dir = rnd(5, 45); p.pot = rnd(45, 96);
        scpy(p.job, YJOB[rnd(0, NYJ - 1)], 44); p.retire = rnd(68, 80);
    }
    p.fee = fee_of(p.star, p.act); if (p.fee < 2) p.fee = 2;
    return p;
}
static Person from_fam(const Fam *f, int pool, int year) {
    Person p; memset(&p, 0, sizeof p); p.used = 1; p.pool = pool;
    scpy(p.name, f->name, 32); scpy(p.job, f->job, 44);
    p.age = f->age + (year - 2026); p.star = f->star + rnd(-3, 3); if (p.star > 98) p.star = 98;
    if (f->cat == 4) { p.kind = K_POL; p.act = rnd(26, 40); p.dir = rnd(8, 20); p.retire = p.age + rnd(2, 9); }
    else {
        p.kind = K_STAR;
        switch (f->cat) {
        case 0: p.act = rnd(22, 36); p.dir = rnd(6, 16); break;
        case 1: p.act = rnd(30, 46); p.dir = rnd(12, 26); break;
        case 2: p.act = rnd(32, 46); p.dir = rnd(25, 50); break;
        default: p.act = rnd(42, 58); p.dir = rnd(28, 48); break;
        }
        p.retire = p.age + rnd(12, 28);
    }
    p.pot = p.act + rnd(0, 6); p.fee = fee_of(p.star, p.act);
    return p;
}
static int pick_untaken(int pol, unsigned long long inpromo) {
    int n = pol ? NPOLS : NSTARS, cand[64], k = 0; unsigned long long tk = pol ? g.biz.taken_p : g.biz.taken_s;
    for (int i = 0; i < n; i++) if (!((tk >> i) & 1ULL) && !((inpromo >> i) & 1ULL) && !name_taken(pol ? POLS[i].name : STARS[i].name)) cand[k++] = i;
    return k ? cand[rnd(0, k - 1)] : -1;
}
static void take_pool(const Person *p) {
    if (p->pool >= 101) g.biz.taken_p |= 1ULL << (p->pool - 101); else if (p->pool >= 1) g.biz.taken_s |= 1ULL << (p->pool - 1);
}

static void biz_make_promo(int year) {
    Biz *b = &g.biz; unsigned long long is = 0, ip = 0; int n = 0;
    memset(b->ac, 0, sizeof b->ac); memset(b->acs, 0, sizeof b->acs); b->ac_used = 0;
    for (int k = 0; k < 3; k++) { int i = pick_untaken(0, is); if (i < 0) break; is |= 1ULL << i; b->ac[n++] = from_fam(&STARS[i], 1 + i, year); }
    for (int k = 0; k < 2; k++) { int i = pick_untaken(1, ip); if (i < 0) break; ip |= 1ULL << i; b->ac[n++] = from_fam(&POLS[i], 101 + i, year); }
    while (n < NACAD) b->ac[n++] = gen_young(year, 0);
    if (year >= 2026 && (year - 2026) % 2 == 0) {
        int candidates[10], cnt = 0;
        for (int i = 0; i < 10; i++) if (!(b->pad[0] & (1 << i)) && !name_taken(SUPERSTARS[i].name)) candidates[cnt++] = i;
        if (cnt > 0) {
            int pick = candidates[rnd(0, cnt - 1)];
            /* La 12e place est celle d'un jeune espoir : la superstar la lui prend. */
            b->ac[NACAD - 1] = super_make(pick, year);
            b->pad[0] |= 1 << pick;
            msg(MAG "★ SUPERSTAR : %s rejoint la promotion de l'Académie %d à la place d'un jeune espoir !" RST, SUPERSTARS[pick].name, year);
        }
    }
}

static Person gen_relieve(int year) { /* successeur d'un contact parti à la retraite */
    if (chance(45)) {
        int i = pick_untaken(0, 0);
        if (i >= 0) { Person p = from_fam(&STARS[i], 1 + i, year); take_pool(&p); p.kind = K_STAR; return p; }
    }
    return gen_young(year, 1);
}

static void p_grow(Person *p) { /* évolution annuelle */
    if (p->kind == K_SUPERSTAR) { p->star = p->act = p->dir = p->pot = p->chem = 100; return; }
    if (p->kind == K_YOUNG && p->act < p->pot) {
        /* Un jeune talent atteint son potentiel en quatre ans maximum.
         * pool < 0 enregistre les années restant avant la cible : compatible V8. */
        int left = p->pool < 0 ? -p->pool : 4;
        p->act += (p->pot - p->act + left - 1) / left;
        if (p->act > p->pot) p->act = p->pot;
        p->pool = left > 1 ? -(left - 1) : 0;
        p->star += rnd(1, 4);
        if (p->dir < 70) p->dir += rnd(1, 4);
    } else if (p->age < 34 && p->pot > p->act) {
        p->act += (p->pot - p->act) / 4 + rnd(0, 2); if (p->act > p->pot + 3) p->act = p->pot + 3;
        p->star += rnd(0, 3);
        if (p->dir < 70) p->dir += rnd(0, 3);
    } else {
        if (p->age > 55 && chance(50)) p->act--;
        p->star += rnd(-1, 1);
    }
    if (p->star < 1) p->star = 1; if (p->star > 99) p->star = 99; if (p->act > 99) p->act = 99; if (p->act < 5) p->act = 5; if (p->dir > 99) p->dir = 99;
    p->fee = fee_of(p->star, p->act); if (p->fee < 2) p->fee = 2;
}

/* ---------- Duo ---------- */
static int duo_active(void) { return p_ok(g.biz.partner); }
static const char *fname_of(const Person *p) { static char b[4][24]; static int k; char *o = b[k++ & 3]; int n = 0; while (p->name[n] && p->name[n] != ' ' && n < 23) { o[n] = p->name[n]; n++; } o[n] = 0; return o; }
static const char *duo_label(void) { /* "Éric et Ramzy" / "Ramzy et Kad" */
    static char b[2][56]; static int k; char *o = b[k++ & 1];
    if (!duo_active()) { scpy(o, "Solo", 56); return o; }
    sf(o,56,"%s & Ramzy",fname_of(P(g.biz.partner)));
    return o;
}
static const char *duo_pill(void) { static char b[64]; sf(b,64,"DUO %s",duo_label()); return b; }
static int duo_bonus(void) { int v = duo_active() ? 1 + P(g.biz.partner)->chem / 20 : 0; return v < 2 ? 2 : v; }
static void cancel_offers_for(int idx, int duo_only) {
    for (int i = 0; i < MAXO; i++) if (g.of[i].used && ((g.of[i].dirIdx == idx && !duo_only) || (g.of[i].duo && (duo_only || g.of[i].dirIdx == idx)))) {
        msg(DIM "La proposition « %s » est annulée." RST, g.of[i].title); g.of[i].used = 0;
    }
}
static int duo_chance(int idx) {
    const Person *p = P(idx); int c = *RELP(idx) * 6 / 10 + 12 - abs_i(p->star - (int)g.fame) * 3 / 10 + (int)(g.prestige * 0.1f);
    return c < 5 ? 5 : c > 92 ? 92 : c;
}
static int duo_break(void) {
    Biz *b = &g.biz;
    if (!duo_active()) return bz(0, "Tu es déjà en solo.");
    int i = b->partner; Person *p = P(i); char nm[40]; scpy(nm, p->name, 40);
    int eric = (i == 0);
    relup_(i, eric ? -40 : -30); ADJ(g.mental, eric ? -8 : -5); ADJ(g.fame, eric ? -2.0f : -1.0f); ADJ(g.prestige, eric ? -2.0f : -1.0f);
    b->partner = -1; b->duo_cool = 10; if (eric) b->left_eric = 1;
    cancel_offers_for(i, 1);
    return bz(1, "Tu as rompu le duo avec %s. Les médias s'enflamment ; ta relation en prend un coup. Tu es désormais en solo.", nm);
}
static int duo_form(int idx) {
    Biz *b = &g.biz;
    if (duo_active()) return bz(0, "Rompre d'abord le duo actuel.");
    if (b->duo_cool > 0) return bz(0, "Trop tôt après une rupture : attends %d semaine(s).", b->duo_cool);
    if (!p_ok(idx)) return bz(0, "Personne introuvable.");
    Person *p = P(idx);
    if (*RELP(idx) < 35 && idx < NC) return bz(0, "%s ne te connaît pas assez bien pour envisager un duo (relation 35 minimum).", p->name);
    if (chance(duo_chance(idx))) {
        b->partner = idx; if (p->chem < 15) p->chem = 15; ADJ(g.mental, 3); ADJ(g.fame, 0.6f); relup_(idx, 6);
        return bz(1, "Duo formé avec %s ! L'alchimie est à construire : chaque film réalisé ensemble la renforce.", p->name);
    }
    relup_(idx, -2); return bz(0, "%s préfère garder sa liberté pour l'instant (relation -2).", p->name);
}

/* ---------- Maisons de production : rejoindre, quitter, refonder ---------- */
enum { FREE_AGENT=-4 };
static int market_put(Person p,int owner);
static int market_find(const char *name);
static void roster_follow(const char *from) {
    int stay = 0, gone = 0;
    for (int j = 0; j < NROS; j++) if (g.biz.ros[j].used) {
        if (g.biz.ros[j].rel >= 55) stay++;
        else { market_put(g.biz.ros[j],g.biz.cotype ? 1+g.biz.host : FREE_AGENT); int idx = NC + j; if (g.biz.partner == idx) g.biz.partner = -1; cancel_offers_for(idx, 0); g.biz.ros[j].used = 0; gone++; }
    }
    if (stay || gone) msg(YEL "Écurie : %d talent(s) te suivent, %d reste(nt) chez %s." RST, stay, gone, from);
}
static void staff_reset(void) { g.staff[0] = g.staff[1] = g.staff[2] = 0; }
static int house_join(int h) {
    Biz *b = &g.biz; const Comp *c = &COMP[h];
    if (b->cotype && b->host == h) return bz(0, "Tu travailles déjà chez %s.", c->name);
    if (b->join_cd[h] > 0) return bz(0, "%s a décliné récemment : repasse dans %d semaine(s).", c->name, b->join_cd[h]);
    if (g.fame < (float)c->minfame || g.prestige < (float)c->minprest) {
        b->join_cd[h] = 12; return bz(0, "%s juge ton dossier encore léger (notoriété %d et prestige %d souhaités).", c->name, c->minfame, c->minprest);
    }
    int pr = 55 + (int)(g.fame - (float)c->minfame) + (int)(g.prestige - (float)c->minprest) / 2; if (pr < 25) pr = 25; if (pr > 95) pr = 95;
    if (!chance(pr)) { b->join_cd[h] = 10; return bz(0, "%s ne donne pas suite à ta candidature (réessaie dans 10 semaines).", c->name); }
    const char *oldname = b->cotype ? COMP[b->host].name : g.co_name;
    if (!b->cotype) { /* cession de ma société */
        if (g.loan > 0 && g.co > 0) { i64 r = g.loan < g.co ? g.loan : g.co; g.loan -= r; pay_c(-r, "Remboursement du prêt (cession)"); }
        if (g.co > 0) { i64 liq = g.co, net = liq * 686 / 1000; pay_c(-liq, "Cession de la société"); pay_p(net, "Cession de ma société (nette de flat tax)"); g.taxes += liq - net; }
        staff_reset();
    } else if (g.co > 0) pay_c(-g.co, "Enveloppe restituée à l'ancienne maison");
    pay_c((i64)c->grant * 1000, "Dotation de production de la maison");
    roster_follow(oldname);
    b->cotype = 1; b->host = h;
    return bz(1, "Bienvenue chez %s ! Dotation de production : %s · part de la maison sur les recettes : %d %%. Tes projets en cours te suivent.", c->name, eur((i64)c->grant * 1000), c->share);
}
static int co_refound(const char *name) { /* quitter la maison ou refonder sa société ; name vide = garder le nom */
    Biz *b = &g.biz; char nm[32];
    if (name && name[0]) scpy(nm, name, 32); else scpy(nm, g.co_name, 32);
    if (!b->cotype) { /* simple changement de nom */
        if (seq(nm, g.co_name)) return bz(0, "Saisis un nouveau nom pour ta société.");
        if (g.co < 5000) return bz(0, "Il faut 5 000 € de trésorerie pour les formalités.");
        pay_c(-5000, "Formalités : changement de nom"); scpy(g.co_name, nm, 32);
        return bz(1, "Ta société s'appelle désormais « %s ».", nm);
    }
    if (g.cash < 25000) return bz(0, "Il faut au moins 25 000 € sur ton compte perso (formalités + capital minimum).");
    const char *oldname = COMP[b->host].name;
    i64 cap = g.cash - 20000 - 15000; if (cap > 100000) cap = 100000; if (cap < 5000) cap = 5000;
    if (g.co > 0) pay_c(-g.co, "Enveloppe restituée à la maison");
    pay_p(-20000, "Création de société : formalités"); pay_p(-cap, "Apport en capital"); pay_c(cap, "Capital de départ");
    scpy(g.co_name, nm, 32); roster_follow(oldname);
    b->cotype = 0; staff_reset();
    return bz(1, "« %s » est ta société (capital %s). Tu es de nouveau patron(ne) : tes projets en cours te suivent.", nm, eur(cap));
}

/* ---------- Académie des talents ---------- */
static i64 sign_fee(const Person *p) { if (p->kind == K_SUPERSTAR) return 500000; i64 v = (i64)p->fee * 1000 / 4; return v < 2000 ? 2000 : v; }
static int talent_accepts(const Person *p) { /* les grands noms jugent ta boîte */
    if (p->kind == K_SUPERSTAR) return 100;
    if (p->kind == K_YOUNG) return 96;
    int c = 45 + (int)(g.prestige * 0.35f) + (int)(g.fame * 0.25f) - p->star * 3 / 10; return c < 15 ? 15 : c > 95 ? 95 : c;
}
static int window_open(void);
static void market_clock(void);
static int sign_slots_left(void) { market_clock(); return cur_month()==0 && !g.season.draft_closed ? 3-g.season.free_signs : 0; }
static int roster_n(void) { int n = 0; for (int j = 0; j < NROS; j++) n += g.biz.ros[j].used; return n; }
static int roster_add(const Person *p) {
    for (int j = 0; j < NROS; j++) if (!g.biz.ros[j].used) { g.biz.ros[j] = *p; g.biz.ros[j].used = 1; g.biz.ros[j].rel = 50; g.biz.ros[j].chem = 0; return NC + j; }
    return -1;
}
static int roster_release(int j) {
    if (j < 0 || j >= NROS || !g.biz.ros[j].used) return bz(0, "Talent introuvable.");
    int listing=market_find(g.biz.ros[j].name);
    if(listing<0 || g.season.owner[listing]==-1) market_put(g.biz.ros[j],FREE_AGENT);
    g.season.bid[j].buyer=0;
    int idx = NC + j; char nm[32]; scpy(nm, g.biz.ros[j].name, 32);
    if (g.biz.partner == idx) g.biz.partner = -1;
    cancel_offers_for(idx, 0); g.biz.ros[j].used = 0;
    return bz(1, "%s quitte ton écurie.", nm);
}

#include "market.inc"
static int acad_sign(int k) {
    if(k<0 || k>=NACAD || !g.biz.ac[k].used || g.biz.acs[k]) return bz(0,"Indisponible.");
    return market_buy(market_find(g.biz.ac[k].name));
}
/* ---------- Retraites & changement d'année ---------- */
#ifdef GUI_BUILD
static void pol_year(int y);          /* retraites des figures de parti (pol.inc) */
#endif
static void retire_carnet(int i, int year) {
    Biz *b = &g.biz; Person *p = &b->ct[i]; char old[32]; scpy(old, p->name, 32);
    take_pool(p);
    if (b->partner == i) { b->partner = -1; b->duo_cool = 0; msg(MAG "%s prend sa retraite : ton duo prend fin." RST, old); cancel_offers_for(i, 1); }
    cancel_offers_for(i, 0);
    Person n = gen_relieve(year); *p = n; g.rel[i] = rnd(12, 24); g.called &= ~(1 << i); b->retired_n++;
    msg(CYN "🎩 %s part à la retraite. %s (%s) rejoint ton carnet d'adresses." RST, old, n.name, n.job);
}
static void biz_year(int y) {
    Biz *b = &g.biz; b->year = y;
    for (int i = 0; i < 1; i++) { Person *p = &b->ct[i]; p->age++; p_grow(p); if (p->age >= p->retire) retire_carnet(i, y); }
    for (int j = 0; j < NROS; j++) if (b->ros[j].used) {
        Person *p = &b->ros[j]; p->age++; p_grow(p);
        if (p->age >= p->retire) {
            int idx = NC + j; msg(CYN "🎩 %s (écurie) prend sa retraite : sa place est libre pour un nouveau talent." RST, p->name);
            take_pool(p); if (b->partner == idx) { b->partner = -1; msg(MAG "Ton duo prend fin avec son départ." RST); cancel_offers_for(idx, 1); }
            market_put(*p,-2);g.season.bid[j].buyer=0;cancel_offers_for(idx, 0); p->used = 0; b->retired_n++;
        }
    }
    market_clock();
    msg(YEL "🎓 Marché %d : priorité en janvier, transferts en mai et septembre." RST, y);
#ifdef GUI_BUILD
    pol_year(y);
#endif
}

static void biz_init(int keep_rel) {
    Biz *b = &g.biz; memset(b, 0, sizeof *b);
    for (int i = 0; i < NC; i++) {
        Person *p = &b->ct[i]; p->used = 1; p->kind = K_ACTOR; scpy(p->name, CT0[i].name, 32); scpy(p->job, CT0[i].job, 44);
        p->star = CT0[i].star; p->act = CT0[i].act; p->dir = CT0[i].dir; p->fee = CT0[i].fee; p->age = CT0[i].age; p->pot = p->act;
        p->retire = p->age + rnd(8, 20);
        if (!keep_rel) g.rel[i] = REL0[i];
    }
    scpy(b->ct[0].job, "Acteur et réalisateur, ton complice de toujours", 44); b->ct[0].chem = 100;
    b->partner = 0; b->year = cur_year(); b->init = 1;
    for(int k=0;k<NACAD;k++) b->ac[k]=gen_young(b->year,0);
    market_init();
}
static void biz_cast_result(const Project *p, int q) { /* les talents du casting progressent (ou pas) selon le succès */
    if (p->hired) return;
    for (int i = 0; i < 2; i++) { int idx = p->cast[i]; if (!p_ok(idx)) continue;
        Person *a = P(idx); if (a->kind == K_SUPERSTAR) continue; a->star += (q - 55) / 22 + (q >= 72 ? 1 : 0); if (a->star > 99) a->star = 99; if (a->star < 1) a->star = 1;
        a->fee = fee_of(a->star, a->act); relup_(idx, 3); }
}
static void biz_week(int career) {
    Biz *b = &g.biz; int y = cur_year();
    if (!b->init) return;
    market_init();
    if (b->year != y) biz_year(y);
    market_week();
    if (b->duo_cool > 0) b->duo_cool--;
    for (int h = 0; h < NCOMP; h++) if (b->join_cd[h] > 0) b->join_cd[h]--;
    if (!career) return;
    if (b->cotype) {
        const Comp *c = &COMP[b->host];
        pay_p((i64)c->salary * 1000 / 52, "Salaire de producteur (maison)");
        if (g.week % 13 == 0 && g.co < (i64)c->grant * 500) { i64 top = ((i64)c->grant * 1000 - g.co) / 2; pay_c(top, "Dotation trimestrielle de la maison"); msg(CYN "%s renfloue ton enveloppe de production : +%s." RST, c->name, eur(top)); }
    }
    for (int j = 0; j < NROS; j++) if (b->ros[j].used) {
        Person *p = &b->ros[j];
        if (chance(12) && p->rel < 90) p->rel++;
        if (chance(1 + p->star / 30)) {
            i64 com = (i64)p->fee * 1000 * 6 / 100 * rnd(80, 120) / 100; if (com < 300) com = 300;
            char d[44]; sf(d, 44, "Commission d'écurie : %s", p->name); pay_rev(com, d);
            msg(GRN "🎬 %s tourne chez un tiers : commission d'écurie %s." RST, p->name, eur(com));
        }
    }
}
