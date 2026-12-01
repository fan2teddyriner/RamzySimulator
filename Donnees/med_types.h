/* med_types.h - onglet « Médecine » du dossier Bonus : labo de molécules + épidémie zombie.
 * Tous les champs à 0 = « rien » : une ancienne sauvegarde se charge sans problème (med_init complète). */
#ifndef MED_TYPES_H
#define MED_TYPES_H

#define NMOLDB 112     /* molécules connues du catalogue (cases réservées) */
#define NNOVEL 24      /* molécules inédites mémorisées */

typedef struct { char formula[24]; unsigned long long h; int atoms; } Novel;

typedef struct {
    int init;
    long long fund;                    /* budget du labo (€) */
    int rp;                            /* points de recherche */
    unsigned char known[NMOLDB]; int nknown;
    int nnovel; Novel nov[NNOVEL];
    int synth, fails, discoveries;
    /* ----- épidémie ----- */
    int vir;                           /* 1 = un virus circule */
    int inf10;                         /* infection mondiale en dixièmes de % (0..1000) */
    int strength;                      /* 1..5 : virulence de la souche */
    int vir_weeks, ignore, quarantine; /* ignore = le joueur a choisi de laisser faire */
    int pending;                       /* 1 = choix « combattre / laisser » en attente */
    int fought, won, lost, eradicated;
    char vir_formula[24];
    int pad[8];
} Med;

#endif
