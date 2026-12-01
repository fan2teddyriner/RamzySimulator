/* pol_types.h - types de l'extension politique (partis, présidentielle, mode Président).
 * Tous les champs à 0 = "rien" : un ancien fichier de sauvegarde se charge donc sans problème. */
#ifndef POL_TYPES_H
#define POL_TYPES_H

#define NPARTY 26
#define NDOM 12
#define NBLOC 8
#define NMIN 8
#define NIX 9
#define NHIST 6
#define SPONS_NEEDED 500
#define DEB_CAP 10.0f           /* un débat peut faire bouger les intentions de vote de 10 points maximum par élection */
#define DEB_PER1 5.0f           /* au 1er tour : 5 points maximum par débat (3 débats -> plafond de 10) */
#define DEB_MAXR1 3             /* débats télévisés maximum pendant la campagne du premier tour */

enum { ST_IDLE, ST_SPONS, ST_CAMP, ST_BETWEEN };           /* étapes de la candidature */
enum { RS_NONE, RS_OUT1, RS_LOST2, RS_WON, RS_NOSPONS, RS_ENDED };

typedef struct {
    int party1;                 /* 0 = aucun parti, sinon indice+1 */
    int join_week, hours, acts; /* heures d'activité politique de la semaine */
    float infl;                 /* champ "Politique" (influence, 0-100) */
    int cyc, stage, investi, dparty1, spons, tried_inv;
    float momentum;
    int prog[NDOM];             /* 0 = pas choisi ; 1..5 = position -2..+2 */
    int terms, incumbent, lepen;
    int cand[NPARTY];
    float base[NPARTY], drift[NPARTY];
    float poll[NPARTY + 1];     /* sondages ; [NPARTY] = joueur */
    float r1[NPARTY + 1];       /* résultats du 1er tour (%) */
    int r2a, r2b, r1_done, r2_done, elec_show, rallied[NPARTY], ralltry[NPARTY];
    float r2sa, r2sb;           /* résultats du second tour (%) */
    long long cfund, cspent, cdebt;
    int last_res; float last_s1, last_s2;
    int hist_n, hist_year[NHIST], hist_res[NHIST]; float hist_s1[NHIST];
    int debate_done; float debate_bonus;
    int part1, part2;           /* participation (%) */
    int spons_tour;             /* nombre de tournées déjà faites */
    float v1[NPARTY + 1], vsa, vsb;   /* copie des résultats pour l'écran de soirée électorale */
    int vcand[NPARTY], va, vb, vwin, vyear, vme;
    int deb_n, deb_mask;        /* débats de la campagne : nombre disputé, adversaires déjà affrontés (bits) */
    float deb_r1;               /* bonus (points bruts) acquis dans les débats du premier tour */
    int deb_wins, buzzp, pad;   /* buzzp : effet cumulé des scandales / coups d'éclat sur Ramzy (centièmes de point) */
} Pol;

typedef struct {
    int active, term_no, weeks_in, seats, weeks_leg, leg_day, leg_show, ev_pending, low_weeks, ref_cool;
    float pop, cap;
    float gdp, debt, growth, unemp, infl, spread, gperm;
    float ix[NIX], ixb[NIX], shock[NIX];
    float sh_growth, sh_infl, sh_spread;
    float bpop[NBLOC], rbonus[NBLOC];
    int env[NMIN], tax[4], minc[NMIN];
    int ref_st[NDOM], ref_wk[NDOM], ref_pos[NDOM];
    float refcost, deficit, revenue, spend;
    float hist_pop[52]; int hist_n;
    int kept, broken, pm_changes, cohab;
    float s_pop, s_unemp, s_def, s_debt, s_growth;
    int negotiated_support, suggestion_party, pad[4];
} Pres;

#endif
