/* Structure exacte des sauvegardes antérieures (16 adversaires).
   NE PAS MODIFIER les champs/tailles : migration binaire des anciennes parties. */
typedef struct {
    int party1;                 /* 0 = aucun parti, sinon indice+1 */
    int join_week, hours, acts; /* heures d'activité politique de la semaine */
    float infl;                 /* champ "Politique" (influence, 0-100) */
    int cyc, stage, investi, dparty1, spons, tried_inv;
    float momentum;
    int prog[NDOM];             /* 0 = pas choisi ; 1..5 = position -2..+2 */
    int terms, incumbent, lepen;
    int cand[16];
    float base[16], drift[16];
    float poll[16 + 1];     /* sondages ; [16] = joueur */
    float r1[16 + 1];       /* résultats du 1er tour (%) */
    int r2a, r2b, r1_done, r2_done, elec_show, rallied[16], ralltry[16];
    float r2sa, r2sb;           /* résultats du second tour (%) */
    long long cfund, cspent, cdebt;
    int last_res; float last_s1, last_s2;
    int hist_n, hist_year[NHIST], hist_res[NHIST]; float hist_s1[NHIST];
    int debate_done; float debate_bonus;
    int part1, part2;           /* participation (%) */
    int spons_tour;             /* nombre de tournées déjà faites */
    float v1[16 + 1], vsa, vsb;   /* copie des résultats pour l'écran de soirée électorale */
    int vcand[16], va, vb, vwin, vyear, vme;
    int deb_n, deb_mask;        /* débats de la campagne : nombre disputé, adversaires déjà affrontés (bits) */
    float deb_r1;               /* bonus (points bruts) acquis dans les débats du premier tour */
    int deb_wins, buzzp, pad;   /* buzzp : effet cumulé des scandales / coups d'éclat sur Ramzy (centièmes de point) */
} PolLegacyV4;
typedef struct {
    int init, year;
    Person ct[NC];          /* carnet d'adresses (la relation reste dans Game.rel[]) */
    Person ros[NROS];       /* écurie */
    Person ac[NACAD];       /* promotion de l'année */
    int acs[NACAD];         /* 0 libre · 1 signé · 2 suggéré et accepté · 3 refusé */
    int ac_used;            /* signatures / suggestions déjà utilisées cette année */
    int partner;            /* indice fusionné (0..NC-1 carnet, NC.. écurie) ; -1 = solo */
    int duo_cool, nduo;     /* délai avant de pouvoir refaire un duo ; nombre de projets en duo (compteur) */
    int cotype;             /* 0 = patron(ne) de ma société · 1 = employé(e) d'une maison */
    int host;               /* indice de la maison si cotype = 1 */
    int join_cd[NCOMP];     /* délai avant de pouvoir recandidater */
    unsigned long long taken_s, taken_p;   /* personnalités déjà passées par le jeu */
    int lead_ret[16][3];    /* année de retraite des figures de parti (NPARTY = 16) */
    int succ[16];           /* successeur fictif d'une figure (indice dans une liste de noms) */
    int cut_total, retired_n, signed_n, left_eric, cmask2, pad[6];   /* cmask2 : « appelé cette semaine » des talents de l'écurie */
} BizLegacyV4;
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
    PolLegacyV4 pol;     /* extension politique (en fin de structure : anciennes sauvegardes compatibles) */
    Pres pres;
    BizLegacyV4 biz;     /* boîtes de prod, duo, académie, retraites (en fin de structure : anciennes sauvegardes compatibles) */
    Love lv;     /* proches (famille) + dating sim du dossier Bonus (en fin de structure : anciennes sauvegardes compatibles) */
    Med med;     /* labo de médecine + épidémie (en fin de structure : anciennes sauvegardes compatibles) */
    Phn ph;      /* royalties + téléphone (anciennes sauvegardes compatibles) */
    struct { int last_year, due_week, option, target, charm_x2; float polling[16]; } gerard;
    /* Économie du pays, sauvegardée même hors mandat. Ajout en fin de structure pour compatibilité. */
    struct { int init, party, weeks; float gdp, debt, infl, deficit, growth, price_index, shock; } eco;
    struct { unsigned long long bits; int spouse_accident, fire, lottery; } quest;
} GameLegacyV4;
