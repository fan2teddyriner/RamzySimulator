/* love_types.h - proches de Ramzy (relations familiales) + dating sim "clicker" du dossier Bonus.
 * Tous les champs à 0 = "rien" : un ancien fichier de sauvegarde se charge sans problème (love_migrate complète). */
#ifndef LOVE_TYPES_H
#define LOVE_TYPES_H

#define NKIN 6        /* proches : 0 = conjoint(e), 1-2 = enfants, 3-4 = parents, 5 = frère / sœur */
#define NDATE 192     /* fiches de séduction mémorisées (nom -> étape, affection) */
#define NGEN 8        /* "générateurs" de charme (comme les bâtiments d'un cookie clicker) */
#define NUPG 5
#define NFLOAT 8

typedef struct { int used, rel, seen; char name[28]; } Kin;
typedef struct { char name[28]; int stage, aff; } DEnt;
typedef struct { int x, y, age; long long v; } DFloat;

typedef struct {
    int init, wlow, ndiv, kin_seen;
    Kin k[NKIN];
    /* ----- dating sim ----- */
    long long charm_m, total_m;        /* charme (en millièmes) : actuel / cumulé */
    int gen[NGEN], upg[NUPG];
    int nwed, nent, clicks;
    char spouse[28];                   /* conjoint(e) issu(e) du dating sim ("" = aucun) */
    char target[28];                   /* personne actuellement draguée */
    DEnt e[NDATE];
    int pad[8];
} Love;

#endif
