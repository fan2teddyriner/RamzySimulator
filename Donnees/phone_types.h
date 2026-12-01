/* phone_types.h - royalties (droits versés 1 an après la sortie) + téléphone (messages de RAMZY IA).
 * Tous les champs à 0 = "rien" : un ancien fichier de sauvegarde se charge sans problème (phone_init complète). */
#ifndef PHONE_TYPES_H
#define PHONE_TYPES_H
#define MAXROY 40     /* œuvres qui rapportent des royalties */
#define NPHM 40       /* messages gardés dans le téléphone */
#define NPT 16        /* sujets de conseil (cooldowns) */
enum { R_ACT = 1, R_PROD = 2, R_DIR = 4, R_WRI = 8 };   /* casquettes tenues sur l'œuvre */
typedef struct { int used, type, relw, roles, q; long long annual, paid; char title[48]; } Roy;
typedef struct { char t[260]; int week, me; } PhMsg;
typedef struct { int init, unread, nm, lastw, askn; int cool[NPT]; long long roy_total; Roy roy[MAXROY]; PhMsg m[NPHM]; int pad[8]; int ch_n, ch_unread; PhMsg ch_m[24]; } Phn;
#endif
