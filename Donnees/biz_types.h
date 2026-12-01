/* biz_types.h - boîtes de production, duo, académie des talents, retraites.
 * Tous les champs à 0 = "rien" : un ancien fichier de sauvegarde se charge sans problème
 * (biz_migrate() complète alors les données manquantes). */
#ifndef BIZ_TYPES_H
#define BIZ_TYPES_H

#define NC 10        /* carnet d'adresses : contacts "historiques" (peuvent partir en retraite et être remplacés) */
#define NROS 24      /* écurie : talents signés dans ma boîte */
#define NACAD 12     /* candidats de l'académie des talents (une promotion par an) */
#define NCOMP 9      /* boîtes de production (maisons) que l'on peut rejoindre */
#define ACAD_QUOTA 3 /* signatures / suggestions par an */

enum { K_ACTOR, K_STAR, K_POL, K_YOUNG, K_SUPERSTAR };   /* acteur confirmé, ex-star / sportif / créateur, politique, jeune espoir */

typedef struct {
    char name[32], job[44];
    int used, kind, star, act, dir, fee;   /* fee : k€ pour un long-métrage (comme avant) */
    int age, retire, rel, chem, pot, pool; /* pool : provenance (liste de personnalités) pour ne pas la réutiliser */
} Person;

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
    int lead_ret[NPARTY][3]; /* année de retraite des figures de parti */
    int succ[NPARTY];        /* successeur fictif d'une figure */
    int cut_total, retired_n, signed_n, left_eric, cmask2, pad[6];   /* cmask2 : « appelé cette semaine » des talents de l'écurie */
} Biz;

#endif
