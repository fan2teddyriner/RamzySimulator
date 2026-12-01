typedef struct {
    int party1;                 /* 0 = aucun parti, sinon indice+1 */
    int join_week, hours, acts; /* heures d'activité politique de la semaine */
    float infl;                 /* champ "Politique" (influence, 0-100) */
    int cyc, stage, investi, dparty1, spons, tried_inv;
    float momentum;
    int prog[NDOM];             /* 0 = pas choisi ; 1..5 = position -2..+2 */
    int terms, incumbent, lepen;
    int cand[19];
    float base[19], drift[19];
    float poll[19 + 1];     /* sondages ; [19] = joueur */
    float r1[19 + 1];       /* résultats du 1er tour (%) */
    int r2a, r2b, r1_done, r2_done, elec_show, rallied[19], ralltry[19];
    float r2sa, r2sb;           /* résultats du second tour (%) */
    long long cfund, cspent, cdebt;
    int last_res; float last_s1, last_s2;
    int hist_n, hist_year[NHIST], hist_res[NHIST]; float hist_s1[NHIST];
    int debate_done; float debate_bonus;
    int part1, part2;           /* participation (%) */
    int spons_tour;             /* nombre de tournées déjà faites */
    float v1[19 + 1], vsa, vsb;   /* copie des résultats pour l'écran de soirée électorale */
    int vcand[19], va, vb, vwin, vyear, vme;
    int deb_n, deb_mask;        /* débats de la campagne : nombre disputé, adversaires déjà affrontés (bits) */
    float deb_r1;               /* bonus (points bruts) acquis dans les débats du premier tour */
    int deb_wins, buzzp, pad;   /* buzzp : effet cumulé des scandales / coups d'éclat sur Ramzy (centièmes de point) */
} Pol19;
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
    int lead_ret[19][3]; /* année de retraite des figures de parti */
    int succ[19];        /* successeur fictif d'une figure */
    int cut_total, retired_n, signed_n, left_eric, cmask2, pad[6];   /* cmask2 : « appelé cette semaine » des talents de l'écurie */
} Biz19;
typedef struct {
    int initialized, count, window, free_signs, buys, month, uses[32];
    Person people[MARKET_CAP];
    signed char owner[MARKET_CAP]; /* 0 libre, 1..9 société, -1 écurie, -2 retiré */
    struct { char name[32]; int buyer; i64 price; } bid[NROS];
    int pm_party, pm_index, appointed, optional, deputies[19+1], election;
    int cabinet[16], cabinet_count;
    signed char policy[38];
    i64 draft_start; /* début de l’extension, aligné comme la sauvegarde précédente */
    int draft_year, draft_mask, draft_closed, annual[30];
    i64 manor_pending;
    int manor_night;
} Season19;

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
    Pol19 pol;     /* extension politique (en fin de structure : anciennes sauvegardes compatibles) */
    Pres pres;
    Biz19 biz;     /* boîtes de prod, duo, académie, retraites (en fin de structure : anciennes sauvegardes compatibles) */
    Love lv;     /* proches (famille) + dating sim du dossier Bonus (en fin de structure : anciennes sauvegardes compatibles) */
    Med med;     /* labo de médecine + épidémie (en fin de structure : anciennes sauvegardes compatibles) */
    Phn ph;      /* royalties + téléphone (anciennes sauvegardes compatibles) */
    struct { int last_year, due_week, option, target, charm_x2; float polling[19]; } gerard;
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
    Season19 season;
} Game19;
static Game19 old19;

#define LEG_COPY(oldfld, endfld, newfld) memcpy(&tmpg.pol.newfld, &old19.pol.oldfld, (int)((char *)&old19.pol.endfld - (char *)&old19.pol.oldfld))
static void convert19(void) {
    Pol *n = &tmpg.pol; Pol19 *o = &old19.pol;
    /* Toutes les données du jeu hors politique sont inchangées. */
    memcpy(&tmpg, &old19, (int)((char *)&old19.pol - (char *)&old19));
    memcpy(n, o, (int)((char *)&o->cand - (char *)o));
    memcpy(n->cand, o->cand, sizeof o->cand);
    memcpy(n->base, o->base, sizeof o->base);
    memcpy(n->drift, o->drift, sizeof o->drift);
    memcpy(n->poll, o->poll, sizeof o->poll[0] * 19);
    memcpy(n->r1, o->r1, sizeof o->r1[0] * 19);
    n->poll[NPARTY] = o->poll[19]; n->r1[NPARTY] = o->r1[19];
    LEG_COPY(r2a, rallied, r2a);
    memcpy(n->rallied, o->rallied, sizeof o->rallied);
    memcpy(n->ralltry, o->ralltry, sizeof o->ralltry);
    /* Copier les champs un par un : l'alignement du long long diffère
       entre les deux tailles de tableaux Pol (19 vs 19). */
    n->r2sa = o->r2sa; n->r2sb = o->r2sb;
    n->cfund = o->cfund; n->cspent = o->cspent; n->cdebt = o->cdebt;
    n->last_res = o->last_res; n->last_s1 = o->last_s1; n->last_s2 = o->last_s2;
    n->hist_n = o->hist_n;
    memcpy(n->hist_year, o->hist_year, sizeof o->hist_year);
    memcpy(n->hist_res, o->hist_res, sizeof o->hist_res);
    memcpy(n->hist_s1, o->hist_s1, sizeof o->hist_s1);
    n->debate_done = o->debate_done; n->debate_bonus = o->debate_bonus;
    n->part1 = o->part1; n->part2 = o->part2; n->spons_tour = o->spons_tour;
    memcpy(n->v1, o->v1, sizeof o->v1[0] * 19);
    n->v1[NPARTY] = o->v1[19];
    LEG_COPY(vsa, vcand, vsa);
    memcpy(n->vcand, o->vcand, sizeof o->vcand);
    memcpy(&n->va, &o->va, (int)((char *)(o + 1) - (char *)&o->va));
    if (n->r2a == 19) n->r2a = NPARTY;
    if (n->r2b == 19) n->r2b = NPARTY;
    if (n->va == 19) n->va = NPARTY;
    if (n->vb == 19) n->vb = NPARTY;
    if (n->vwin == 19) n->vwin = NPARTY;
    memcpy(&tmpg.pres, &old19.pres, sizeof tmpg.pres);
    memcpy(&tmpg.biz, &old19.biz, (int)((char *)&old19.biz.lead_ret - (char *)&old19.biz));
    memcpy(tmpg.biz.lead_ret, old19.biz.lead_ret, sizeof old19.biz.lead_ret);
    memcpy(tmpg.biz.succ, old19.biz.succ, sizeof old19.biz.succ);
    memcpy(&tmpg.biz.cut_total, &old19.biz.cut_total, (int)((char *)(&old19.biz + 1) - (char *)&old19.biz.cut_total));
    memcpy(&tmpg.lv, &old19.lv, sizeof tmpg.lv);
    memcpy(&tmpg.med, &old19.med, sizeof tmpg.med);
    memcpy(&tmpg.ph, &old19.ph, sizeof tmpg.ph);
    tmpg.gerard.last_year = old19.gerard.last_year;
    tmpg.gerard.due_week = old19.gerard.due_week;
    tmpg.gerard.option = old19.gerard.option;
    tmpg.gerard.target = old19.gerard.target;
    tmpg.gerard.charm_x2 = old19.gerard.charm_x2;
    memcpy(tmpg.gerard.polling, old19.gerard.polling, sizeof old19.gerard.polling);
    tmpg.eco.init = old19.eco.init;
    tmpg.eco.party = old19.eco.party;
    tmpg.eco.weeks = old19.eco.weeks;
    tmpg.eco.gdp = old19.eco.gdp;
    tmpg.eco.debt = old19.eco.debt;
    tmpg.eco.infl = old19.eco.infl;
    tmpg.eco.deficit = old19.eco.deficit;
    tmpg.eco.growth = old19.eco.growth;
    tmpg.eco.price_index = old19.eco.price_index;
    tmpg.eco.shock = old19.eco.shock;
    memcpy(&tmpg.quest, &old19.quest, sizeof tmpg.quest);
    tmpg.magic=MAGIC;
    memcpy(&tmpg.v9,&old19.v9,sizeof tmpg.v9);
    memcpy(&tmpg.cinema,&old19.cinema,sizeof tmpg.cinema);
}

#undef LEG_COPY
