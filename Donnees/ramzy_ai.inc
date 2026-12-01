/* ramzy_ai.inc - Assistant neuronal local, code autonome en C.
 * Aucun appel HTTP, aucune API, aucun service, aucun poids telecharge.
 * Reseau neuronal entraine au demarrage sur un petit corpus integre.
 * Ce modele specialise dans Ramzy Simulator N'EST PAS un grand modele de langage.
 * Il classe des requetes par apprentissage, construit des reponses avec les donnees
 * du jeu et sait enregistrer de nouvelles questions/reponses localement.
 */
#define AI_NAME "Penguilly Tanguy David"
#define AI_FEATURES 8192
#define AI_HIDDEN 64
#define AI_CLASSES 27
#define AI_TOKENS 90
#define AI_LEARNED 40
#define AI_FILE "ramzy_ai.mem"

enum {
    AI_SALUT, AI_IDENTITE, AI_AIDE, AI_BILAN, AI_ARGENT, AI_SOCIETE,
    AI_MORAL, AI_SANTE, AI_FAMILLE, AI_OFFRES, AI_PROJETS, AI_AGENDA,
    AI_ROY, AI_POLITIQUE, AI_VIRUS, AI_CONSEIL, AI_MERCI, AI_BLAGUE,
    AI_AUREVOIR, AI_SUITE, AI_CINEMA, AI_ECRITURE, AI_TECH, AI_CULTURE,
    AI_RELAX, AI_MEMOIRE, AI_INCONNU
};
typedef struct { const char *question; unsigned char topic; } AiTraining;
/* Corpus d'entrainement : chaque phrase est un exemple supervise, pas une instruction if/else.
 * Ajouter des exemples permet d'ameliorer le modele sans retoucher le classifieur. */
static const AiTraining ai_examples[] = {
 {"salut",AI_SALUT},{"bonjour",AI_SALUT},{"coucou",AI_SALUT},{"hello",AI_SALUT},{"bonsoir",AI_SALUT},{"hey tu es la",AI_SALUT},{"yo",AI_SALUT},{"bonne journee",AI_SALUT},
 {"qui es tu",AI_IDENTITE},{"comment tu t appelles",AI_IDENTITE},{"tu es une ia",AI_IDENTITE},{"es tu un robot",AI_IDENTITE},{"comment fonctionnes tu",AI_IDENTITE},{"etes vous une intelligence artificielle",AI_IDENTITE},{"ton nom",AI_IDENTITE},{"tu es un vrai humain",AI_IDENTITE},
 {"comment utiliser le chatbot",AI_AIDE},{"comment peux tu m aider",AI_AIDE},{"aide moi",AI_AIDE},{"que sais tu faire",AI_AIDE},{"a quoi sers tu",AI_AIDE},{"explique tes fonctions",AI_AIDE},{"comment apprendre une reponse",AI_AIDE},{"tes commandes",AI_AIDE},
 {"fais moi un bilan",AI_BILAN},{"comment va ma carriere",AI_BILAN},{"quel est mon niveau",AI_BILAN},{"mes statistiques",AI_BILAN},{"quel est l etat de la partie",AI_BILAN},{"resume ma situation",AI_BILAN},{"comment se passe mon jeu",AI_BILAN},{"un point sur ma situation",AI_BILAN},
 {"combien d argent ai je",AI_ARGENT},{"mes finances",AI_ARGENT},{"je suis ruine",AI_ARGENT},{"mon compte bancaire",AI_ARGENT},{"mes revenus",AI_ARGENT},{"comment gagner de l argent",AI_ARGENT},{"je n ai plus de sous",AI_ARGENT},{"ma tresorerie personnelle",AI_ARGENT},{"quel est mon solde",AI_ARGENT},
 {"comment va ma societe",AI_SOCIETE},{"ma boite de production",AI_SOCIETE},{"mes charges fixes",AI_SOCIETE},{"mon entreprise",AI_SOCIETE},{"ma maison de production",AI_SOCIETE},{"tresorerie de la societe",AI_SOCIETE},{"dois je changer de studio",AI_SOCIETE},
 {"je suis triste",AI_MORAL},{"mon bonheur",AI_MORAL},{"j ai le moral a zero",AI_MORAL},{"je suis deprime",AI_MORAL},{"comment va mon moral",AI_MORAL},{"je suis content",AI_MORAL},{"je me sens seul",AI_MORAL},{"ma motivation baisse",AI_MORAL},{"je ne vais pas bien",AI_MORAL},
 {"comment va ma sante",AI_SANTE},{"je suis malade",AI_SANTE},{"je suis fatigue",AI_SANTE},{"ma sante",AI_SANTE},{"je suis epuise",AI_SANTE},{"que faire pour aller mieux physiquement",AI_SANTE},{"j ai besoin de dormir",AI_SANTE},{"je suis en burn out",AI_SANTE},
 {"ma famille",AI_FAMILLE},{"comment vont mes proches",AI_FAMILLE},{"mon conjoint",AI_FAMILLE},{"ma femme et mes enfants",AI_FAMILLE},{"mes relations familiales",AI_FAMILLE},{"comment passer du temps avec ma famille",AI_FAMILLE},{"je ne vois pas mes enfants",AI_FAMILLE},
 {"quelles propositions",AI_OFFRES},{"mes offres",AI_OFFRES},{"quels contrats disponibles",AI_OFFRES},{"mes propositions",AI_OFFRES},{"accepter un cachet",AI_OFFRES},{"y a t il des offres",AI_OFFRES},{"un nouveau role",AI_OFFRES},{"une proposition de tournage",AI_OFFRES},
 {"ou en sont mes projets",AI_PROJETS},{"mes projets",AI_PROJETS},{"mon film avance",AI_PROJETS},{"mon prochain film",AI_PROJETS},{"quel tournage est en cours",AI_PROJETS},{"je dois produire un film",AI_PROJETS},{"le montage du film",AI_PROJETS},{"mes productions",AI_PROJETS},
 {"mon agenda",AI_AGENDA},{"quel planning pour la semaine",AI_AGENDA},{"ma charge de travail",AI_AGENDA},{"combien de points libres",AI_AGENDA},{"je suis surcharge",AI_AGENDA},{"organiser mes activites",AI_AGENDA},{"mon emploi du temps",AI_AGENDA},{"optimise ma semaine",AI_AGENDA},
 {"quand arrivent les royalties",AI_ROY},{"mes droits d auteur",AI_ROY},{"les royalties",AI_ROY},{"combien rapportent mes films",AI_ROY},{"mes revenus passifs",AI_ROY},{"mes droits des rediffusions",AI_ROY},{"combien gagne un acteur apres la sortie",AI_ROY},
 {"ma campagne presidentielle",AI_POLITIQUE},{"elections",AI_POLITIQUE},{"mon parti politique",AI_POLITIQUE},{"comment obtenir les parrainages",AI_POLITIQUE},{"etre elu president",AI_POLITIQUE},{"mon programme politique",AI_POLITIQUE},{"les sondages",AI_POLITIQUE},
 {"une epidemie",AI_VIRUS},{"mon laboratoire",AI_VIRUS},{"infection virus",AI_VIRUS},{"j ai un virus dans le jeu",AI_VIRUS},{"medecine labo",AI_VIRUS},{"epidemie zombie",AI_VIRUS},
 {"que faire maintenant",AI_CONSEIL},{"donne moi un conseil",AI_CONSEIL},{"quelle priorite",AI_CONSEIL},{"que me conseilles tu",AI_CONSEIL},{"aide moi a choisir",AI_CONSEIL},{"que dois je faire",AI_CONSEIL},{"tu ferais quoi a ma place",AI_CONSEIL},{"conseil strategique",AI_CONSEIL},
 {"merci beaucoup",AI_MERCI},{"merci",AI_MERCI},{"c est gentil",AI_MERCI},{"tu m as aide",AI_MERCI},{"bien joue",AI_MERCI},{"t es genial",AI_MERCI},{"super merci",AI_MERCI},
 {"raconte une blague",AI_BLAGUE},{"fais moi rire",AI_BLAGUE},{"une blague drole",AI_BLAGUE},{"raconte une histoire amusante",AI_BLAGUE},{"un jeu de mots",AI_BLAGUE},{"humour",AI_BLAGUE},
 {"au revoir",AI_AUREVOIR},{"a bientot",AI_AUREVOIR},{"bonne nuit",AI_AUREVOIR},{"bye",AI_AUREVOIR},{"je te laisse",AI_AUREVOIR},{"on se reparle demain",AI_AUREVOIR},
 {"pourquoi",AI_SUITE},{"explique pourquoi",AI_SUITE},{"et apres",AI_SUITE},{"developpe",AI_SUITE},{"peux tu expliquer",AI_SUITE},{"continue",AI_SUITE},{"plus de details",AI_SUITE},{"et ensuite",AI_SUITE},
 {"comment realiser un film",AI_CINEMA},{"parle moi du cinema",AI_CINEMA},{"le cinema francais",AI_CINEMA},{"comment devenir acteur",AI_CINEMA},{"un bon realisateur",AI_CINEMA},{"un producteur de cinema",AI_CINEMA},{"faire un court metrage",AI_CINEMA},{"conseils de mise en scene",AI_CINEMA},
 {"comment ecrire un scenario",AI_ECRITURE},{"trouve moi une idee d histoire",AI_ECRITURE},{"developper un personnage",AI_ECRITURE},{"ecrire une scene",AI_ECRITURE},{"faire un dialogue",AI_ECRITURE},{"structure en trois actes",AI_ECRITURE},{"aide moi a ecrire un film",AI_ECRITURE},
 {"comment marche un ordinateur",AI_TECH},{"apprendre la programmation",AI_TECH},{"qu est ce qu un algorithme",AI_TECH},{"parle moi de l intelligence artificielle",AI_TECH},{"comment coder en c",AI_TECH},{"c est quoi un reseau neuronal",AI_TECH},{"les logiciels et la technologie",AI_TECH},
 {"qui est victor hugo",AI_CULTURE},{"explique la gravite",AI_CULTURE},{"parle moi d histoire",AI_CULTURE},{"qui a invente le cinema",AI_CULTURE},{"c est quoi la philosophie",AI_CULTURE},{"quelle est la capitale de la france",AI_CULTURE},{"j ai une question de culture generale",AI_CULTURE},
 {"je suis stresse",AI_RELAX},{"j ai peur",AI_RELAX},{"je panique",AI_RELAX},{"je suis angoisse",AI_RELAX},{"je suis en colere",AI_RELAX},{"je suis perdu",AI_RELAX},{"je n arrive pas a me concentrer",AI_RELAX},{"je suis inquiet",AI_RELAX},
 {"que sais tu de moi",AI_MEMOIRE},{"te souviens tu de moi",AI_MEMOIRE},{"as tu une memoire",AI_MEMOIRE},{"mes souvenirs",AI_MEMOIRE},{"qu est ce que tu as retenu",AI_MEMOIRE},{"quelles choses tu connais sur moi",AI_MEMOIRE},
 {"salut ramzy ia",AI_SALUT},{"bonjour ramzy ia",AI_SALUT},{"j ai pas trop le moral",AI_MORAL},{"j ai pas le moral",AI_MORAL},{"mes finances",AI_ARGENT},
 {"bonjour comment ca va",AI_SALUT},{"salut comment tu vas",AI_SALUT},{"bon matin",AI_SALUT},{"bonjour mon ami",AI_SALUT},
 {"as tu besoin d internet pour fonctionner",AI_IDENTITE},{"peux tu fonctionner hors ligne",AI_IDENTITE},{"es tu connecte a internet",AI_IDENTITE},{"quel age as tu",AI_IDENTITE},{"quel est ton prenom",AI_IDENTITE},
 {"comment gagner un gros budget pour mon film",AI_ARGENT},{"comment financer un projet",AI_ARGENT},{"il me faut du financement",AI_ARGENT},{"comment trouver des financements",AI_ARGENT},
 {"puis je engager un realisateur",AI_CINEMA},{"comment choisir un acteur",AI_CINEMA},{"j ai regarde un film hier",AI_CINEMA},
 {"comment gerer la formation dans le jeu",AI_AGENDA},{"la formation dans mon agenda",AI_AGENDA},{"comment utiliser la formation",AI_AGENDA},
 {"je suis desespere",AI_RELAX},{"je veux tout arreter",AI_RELAX},{"je suis tres inquiet",AI_RELAX},{"je vais tres mal",AI_RELAX},
 {"quel est mon objectif",AI_BILAN},{"rappelle moi mon objectif",AI_BILAN},{"que dois je faire dans cette partie",AI_CONSEIL},
 {"comment sont les sondages",AI_POLITIQUE},{"que pensent les francais de mon gouvernement",AI_POLITIQUE},{"la prochaine date des elections",AI_POLITIQUE},
 {"parle moi des zombies",AI_VIRUS},{"un zombie arrive",AI_VIRUS},
 {"combien font deux plus deux",AI_INCONNU},{"je veux jouer au tennis",AI_INCONNU},{"je voudrais faire une chanson",AI_INCONNU},
 {"banane quantique",AI_INCONNU},{"invente une langue impossible",AI_INCONNU},{"xyzzy",AI_INCONNU},{"le nuage est une chaussette",AI_INCONNU},{"blablablabla",AI_INCONNU},{"foobar quux",AI_INCONNU},{"truc chose machinchouette",AI_INCONNU},
#include "ramzy_ai_extra.inc"
#include "ramzy_ai_curriculum.inc"
};
#define AI_NEX ((int)(sizeof ai_examples / sizeof ai_examples[0]))

typedef struct { char q[112], a[216]; } AiPair;
typedef struct { unsigned magic; int count, nfacts; AiPair pair[AI_LEARNED]; char facts[10][128]; } AiMemory;
static AiMemory ai_memory;
static int ai_memory_loaded;
static float ai_embed[AI_FEATURES][AI_HIDDEN], ai_out[AI_HIDDEN][AI_CLASSES], ai_bias[AI_CLASSES];
static unsigned ai_rng = 87654321u;
static int ai_initialized, ai_last = -1, ai_repeat, ai_force_train;
static unsigned ai_last_hash;
/* Poids entraines hors ligne et livres avec le jeu. L'apprentissage local
 * reste disponible en secours si le fichier a ete efface. Format C portable
 * entre Linux x86_64 et Windows x64 (IEEE-754 little endian). */
#define AI_PRETRAINED_FILE "ramzy_ai_model.bin"
#define AI_MODEL_MAGIC 0x52414D49u
#define AI_MODEL_VERSION 2u
typedef struct {
    unsigned magic, version, corpus, features, hidden, classes, checksum;
    float embedding[AI_FEATURES][AI_HIDDEN];
    float output[AI_HIDDEN][AI_CLASSES];
    float bias[AI_CLASSES];
} AiModelDisk;
static AiModelDisk ai_disk;
static unsigned ai_corpus_id(void) {
    unsigned h = 2166136261u;
    for (int i = 0; i < AI_NEX; i++) {
        for (const unsigned char *p = (const unsigned char *)ai_examples[i].question; *p; p++)
            h = (h ^ *p) * 16777619u;
        h = (h ^ ai_examples[i].topic) * 16777619u;
    }
    return h;
}
static unsigned ai_model_checksum(void) {
    const unsigned char *ptr = (const unsigned char *)ai_disk.embedding;
    unsigned hash = 2166136261u;
    /* Poids seulement, hors entete. */
    for (unsigned i = 0; i < (unsigned)(sizeof ai_disk.embedding + sizeof ai_disk.output + sizeof ai_disk.bias); i++)
        hash = (hash ^ ptr[i]) * 16777619u;
    return hash;
}
static int ai_load_pretrained(void) {
    if (!p_load(AI_PRETRAINED_FILE, &ai_disk, (int)sizeof ai_disk)) return 0;
    if (ai_disk.magic != AI_MODEL_MAGIC || ai_disk.version != AI_MODEL_VERSION ||
        ai_disk.features != AI_FEATURES || ai_disk.hidden != AI_HIDDEN || ai_disk.classes != AI_CLASSES ||
        ai_disk.corpus != ai_corpus_id() || ai_disk.checksum != ai_model_checksum()) return 0;
    memcpy(ai_embed, ai_disk.embedding, sizeof ai_embed);
    memcpy(ai_out, ai_disk.output, sizeof ai_out);
    memcpy(ai_bias, ai_disk.bias, sizeof ai_bias);
    return 1;
}
static int ai_save_pretrained(void) {
    ai_disk.magic = AI_MODEL_MAGIC;
    ai_disk.version = AI_MODEL_VERSION;
    ai_disk.corpus = ai_corpus_id();
    ai_disk.features = AI_FEATURES; ai_disk.hidden = AI_HIDDEN; ai_disk.classes = AI_CLASSES;
    memcpy(ai_disk.embedding, ai_embed, sizeof ai_embed);
    memcpy(ai_disk.output, ai_out, sizeof ai_out);
    memcpy(ai_disk.bias, ai_bias, sizeof ai_bias);
    ai_disk.checksum = ai_model_checksum();
    return p_save(AI_PRETRAINED_FILE, &ai_disk, (int)sizeof ai_disk);
}

static unsigned ai_rand(void) { ai_rng ^= ai_rng << 13; ai_rng ^= ai_rng >> 17; ai_rng ^= ai_rng << 5; return ai_rng; }
static float ai_abs(float x) { return x < 0 ? -x : x; }
static int ai_len(const char *s) { return slen(s); }
static unsigned ai_hash(const char *s) { unsigned h = 2166136261u; for (; *s; ++s) h = (h ^ (unsigned char)*s) * 16777619u; return h; }
static int ai_eq(const char *a, const char *b) { while (*a && *b && *a == *b) { a++; b++; } return !*a && !*b; }
static int ai_contains(const char *s, const char *sub) {
    int n = ai_len(sub); if (!n) return 1;
    for (; *s; s++) { int k = 0; while (k < n && s[k] == sub[k]) k++; if (k == n) return 1; } return 0;
}
/* Accepte lettres UTF-8 courantes en francais, apostrophes, accents et ponctuation. */
static void ai_normalize(const char *in, char *out, int cap) {
    int n = 0; int space = 1;
    while (*in && n < cap - 3) {
        unsigned char c = (unsigned char)*in++; char v = 0;
        if (c >= 'A' && c <= 'Z') v = c + 32;
        else if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) v = (char)c;
        else if (c == 0xc3 && *in) {
            unsigned char d = (unsigned char)*in++;
            if ((d >= 0xa0 && d <= 0xa5) || (d >= 0x80 && d <= 0x85)) v = 'a';
            else if (d == 0xa7 || d == 0x87) v = 'c';
            else if ((d >= 0xa8 && d <= 0xab) || (d >= 0x88 && d <= 0x8b)) v = 'e';
            else if ((d >= 0xac && d <= 0xaf) || (d >= 0x8c && d <= 0x8f)) v = 'i';
            else if ((d >= 0xb2 && d <= 0xb6) || (d >= 0x92 && d <= 0x96)) v = 'o';
            else if ((d >= 0xb9 && d <= 0xbc) || (d >= 0x99 && d <= 0x9c)) v = 'u';
            else if (d == 0xb1 || d == 0x91) v = 'n';
        } else if (c >= 0xc0) { while (((unsigned char)*in & 0xc0) == 0x80) in++; }
        if (v) { out[n++] = v; space = 0; }
        else if (!space) { out[n++] = ' '; space = 1; }
    }
    if (n && out[n - 1] == ' ') n--; out[n] = 0;
}
/* Bag of hashed subwords + words + context word pairs, sparse 90 dimensions max. */
static int ai_features(const char *s, short ix[AI_TOKENS]) {
    char norm[260], word[36], previous[36] = "";
    int n = 0; ai_normalize(s, norm, sizeof norm);
    const char *p = norm;
    while (*p && n < AI_TOKENS - 6) {
        int z = 0; while (*p == ' ') p++;
        while (*p && *p != ' ') { if (z < 34) word[z++] = *p; p++; }
        word[z] = 0; if (!z) break;
        unsigned h = ai_hash(word) % AI_FEATURES;
        int seen = 0; for (int k = 0; k < n; k++) if (ix[k] == h) seen = 1;
        if (!seen) ix[n++] = (short)h;
        if (z >= 5) {
            for (int a = 0; a < z - 2 && n < AI_TOKENS - 3; a += 1) {
                char tri[5] = {'#',word[a],word[a+1],word[a+2],0};
                h = ai_hash(tri) % AI_FEATURES; seen = 0;
                for (int k = 0; k < n; k++) if (ix[k] == h) seen = 1;
                if (!seen) ix[n++] = (short)h;
            }
        }
        if (previous[0]) {
            char combo[76]; sf(combo, sizeof combo, "%s_%s", previous, word);
            h = ai_hash(combo) % AI_FEATURES; seen = 0;
            for (int k = 0; k < n; k++) if (ix[k] == h) seen = 1;
            if (!seen) ix[n++] = (short)h;
        }
        scpy(previous, word, sizeof previous);
    }
    return n;
}
/* Un perceptron a couche cachee entraine par hinge-loss multiclasses.
 * L'architecture, l'entrainement et l'inference sont tous en C, ici. */
static void ai_forward(const short *ix, int n, float hid[AI_HIDDEN], float logit[AI_CLASSES]) {
    for (int h = 0; h < AI_HIDDEN; h++) {
        float v = 0; for (int k = 0; k < n; k++) v += ai_embed[(int)ix[k]][h];
        v /= (float)(n > 0 ? n : 1);
        hid[h] = v / (1.0f + ai_abs(v));
    }
    for (int c = 0; c < AI_CLASSES; c++) {
        float v = ai_bias[c]; for (int h = 0; h < AI_HIDDEN; h++) v += hid[h] * ai_out[h][c];
        logit[c] = v;
    }
}
static void ai_load_memory(void) {
    if (ai_memory_loaded) return;
    ai_memory_loaded = 1;
    if (!p_load(AI_FILE, &ai_memory, sizeof ai_memory) || ai_memory.magic != 0x52414933u || ai_memory.count < 0 || ai_memory.count > AI_LEARNED || ai_memory.nfacts < 0 || ai_memory.nfacts > 10) {
        memset(&ai_memory, 0, sizeof ai_memory); ai_memory.magic = 0x52414933u;
    }
    for (int i = 0; i < ai_memory.count; i++) { ai_memory.pair[i].q[111] = 0; ai_memory.pair[i].a[215] = 0; }
    for (int i = 0; i < ai_memory.nfacts; i++) ai_memory.facts[i][127] = 0;
}
static void ai_setup(void) {
    if (ai_initialized) return;
    ai_initialized = 1;
    ai_load_memory();
    if (!ai_force_train && ai_load_pretrained()) return;
    for (int f = 0; f < AI_FEATURES; f++) for (int h = 0; h < AI_HIDDEN; h++) ai_embed[f][h] = ((int)(ai_rand() % 2001u) - 1000) / 6000.0f;
    for (int h = 0; h < AI_HIDDEN; h++) for (int c = 0; c < AI_CLASSES; c++) ai_out[h][c] = ((int)(ai_rand() % 2001u) - 1000) / 4500.0f;
    /* Passes d'apprentissage supervises sur les exemples, melanges deterministiquement. */
    for (int ep = 0; ep < 160; ep++) {
        for (int t = 0; t < AI_NEX; t++) {
            int e = (t * 83 + ep * 37) % AI_NEX;
            int desired = ai_examples[e].topic; short ix[AI_TOKENS];
            int n = ai_features(ai_examples[e].question, ix);
            float hid[AI_HIDDEN], lg[AI_CLASSES]; ai_forward(ix, n, hid, lg);
            int other = -1; for (int c = 0; c < AI_CLASSES; c++) if (c != desired && (other < 0 || lg[c] > lg[other])) other = c;
            if (other < 0 || lg[desired] > lg[other] + 0.45f) continue;
            float lr = ep < 20 ? 0.55f : ep < 55 ? 0.32f : 0.18f;
            float dh[AI_HIDDEN];
            for (int h = 0; h < AI_HIDDEN; h++) {
                float d = ai_out[h][desired] - ai_out[h][other];
                dh[h] = d * (1.f - ai_abs(hid[h])) * (1.f - ai_abs(hid[h]));
                ai_out[h][desired] += lr * hid[h]; ai_out[h][other] -= lr * hid[h];
            }
            ai_bias[desired] += lr * 0.35f; ai_bias[other] -= lr * 0.35f;
            for (int k = 0; k < n; k++) for (int h = 0; h < AI_HIDDEN; h++)
                ai_embed[(int)ix[k]][h] += lr * dh[h] / (float)n;
        }
    }
}
static int ai_classify(const char *s, float *confidence) {
    ai_setup(); short ix[AI_TOKENS]; int n = ai_features(s, ix);
    if (!n) { *confidence = 0; return AI_INCONNU; }
    float h[AI_HIDDEN], v[AI_CLASSES]; ai_forward(ix, n, h, v);
    int best = 0, next = 1;
    for (int c = 1; c < AI_CLASSES; c++) if (v[c] > v[best]) best = c;
    next = best == 0 ? 1 : 0;
    for (int c = 0; c < AI_CLASSES; c++) if (c != best && v[c] > v[next]) next = c;
    *confidence = v[best] - v[next];
    return best;
}
/* Approximation de similarite lexicale pour les connaissances apprises par le joueur. */
static int ai_similarity(const char *a, const char *b) {
    short x[AI_TOKENS], y[AI_TOKENS]; int nx = ai_features(a, x), ny = ai_features(b, y), match = 0;
    for (int i = 0; i < nx; i++) for (int j = 0; j < ny; j++) if (x[i] == y[j]) { match++; break; }
    return (nx + ny) ? match * 200 / (nx + ny) : 0;
}
/* Le reseau est la base. Les repères semantiques supervises servent a lever des
 * confusions entre themes proches; le rejet hors domaine evite les fausses
 * promesses. Ils ne fournissent pas de reponses pre-ecrites. */
typedef struct { const char *text; unsigned char topic, weight; } AiCue;
static const AiCue ai_cues[] = {
#include "ramzy_ai_cues.inc"
};
static int ai_cue_match(const char *input, const char *cue) {
    char cleaned[100]; int end_prefix = 0;
    int z = ai_len(cue);
    if (z && cue[z-1] == '*') end_prefix = 1;
    ai_normalize(cue, cleaned, sizeof cleaned);
    int n = ai_len(cleaned);
    if (!n) return 0;
    /* Match a une frontiere de mot: "cash" ne doit pas activer "cachet". */
    for (const char *at = input; *at; at++) {
        if (at != input && at[-1] != ' ') continue;
        int k = 0;
        while (cleaned[k] && at[k] && at[k] == cleaned[k]) k++;
        if (k == n && (end_prefix || !at[k] || at[k] == ' ')) return 1;
    }
    return 0;
}
static int ai_choose_topic(const char *raw) {
    float confidence = 0; int topic = ai_classify(raw, &confidence);
    char norm[280]; ai_normalize(raw, norm, sizeof norm);
    int score[AI_CLASSES] = {0}, specificity[AI_CLASSES] = {0};
    for (int k = 0; k < (int)(sizeof ai_cues / sizeof ai_cues[0]); k++) {
        int t = ai_cues[k].topic, w = ai_cues[k].weight;
        if (ai_cue_match(norm, ai_cues[k].text)) {
            /* À poids égal, une locution de plusieurs mots discrimine mieux
               qu'un mot isolé : "une machine" n'est pas "machine à laver". */
            char cue[100]; ai_normalize(ai_cues[k].text, cue, sizeof cue);
            int terms = 1; for (const char *p = cue; *p; p++) if (*p == ' ') terms++;
            if (terms > 5) terms = 5;
            int sp = w * 10 + terms * 3;
            if (w > score[t]) score[t] = w;
            if (sp > specificity[t]) specificity[t] = sp;
        }
    }
    int winner = 0, runner = 1;
    for (int c = 1; c < AI_CLASSES; c++)
        if (score[c] > score[winner] || (score[c] == score[winner] && specificity[c] > specificity[winner])) winner = c;
    runner = winner == 0 ? 1 : 0;
    for (int c = 0; c < AI_CLASSES; c++) if (c != winner &&
        (score[c] > score[runner] || (score[c] == score[runner] && specificity[c] > specificity[runner]))) runner = c;
    /* Priorité aux indices forts et plus spécifiques en cas de concurrence. */
    if (score[winner] >= 6 && score[winner] >= score[runner] + 2) return winner;
    if (score[winner] >= 7 && score[winner] == score[runner] &&
        specificity[winner] >= specificity[runner] + 9) return winner;
    if (score[winner] >= 4 && score[winner] >= score[runner] + 1 && confidence < 0.35f) return winner;
    if (score[topic] >= 5) return topic;
    int bs = 0, bi = -1;
    if (confidence < 0.42f || score[winner] < 3) {
        for (int k = 0; k < AI_NEX; k++) {
            int v = ai_similarity(raw, ai_examples[k].question);
            if (v > bs) { bs = v; bi = k; }
        }
    }
    if (confidence < 0.25f && bi >= 0 && bs >= 59) return ai_examples[bi].topic;
    if (score[winner] >= 4 && score[winner] > score[runner]) return winner;
    /* Si aucune ancre ni formulation proche : inconnu. */
    /* Généralisation : un réseau sûr de lui avec une phrase proche d'exemples
       supervisés peut être accepté même sans mot-clé exact. Les services
       externes reconnus comme hors domaine gardent priorité. */
    if (score[winner] < 3 && bs < 55) {
        if (topic != AI_INCONNU && score[AI_INCONNU] < 5 && confidence >= 0.34f && bs >= 34)
            return topic;
        return AI_INCONNU;
    }
    if (score[winner] < 3 && confidence < 0.14f && bs < 65) return AI_INCONNU;
    return topic;
}
/* Une phrase peut porter plusieurs demandes. Separation en sous-questions, pas
 * en mots cles : chacune sera classee separement par le reseau neuronal. */
static int ai_split(const char *in, char part[4][160]) {
    int count = 0, n = 0;
    for (int i = 0; in[i] && count < 4; i++) {
        int sep = in[i] == ',' || in[i] == ';' || in[i] == '?' || in[i] == '!';
        if (in[i] == ' ' && in[i + 1] == 'e' && in[i + 2] == 't' && in[i + 3] == ' ') { sep = 1; i += 3; }
        if (sep) {
            while (n && part[count][n - 1] == ' ') n--;
            if (n) { part[count][n] = 0; count++; n = 0; }
            continue;
        }
        if (!n && in[i] == ' ') continue;
        if (n < 158) part[count][n++] = in[i];
    }
    if (n && count < 4) { while (n && part[count][n - 1] == ' ') n--; part[count][n] = 0; if (n) count++; }
    return count;
}
static int ai_learn(const char *question, const char *answer) {
    /* Une nouvelle lecon remplace l'ancienne question au lieu de la doubler. */
    char norm_new[140], norm_old[140]; ai_normalize(question, norm_new, sizeof norm_new);
    for (int k = 0; k < ai_memory.count; k++) {
        ai_normalize(ai_memory.pair[k].q, norm_old, sizeof norm_old);
        if (ai_eq(norm_new, norm_old)) {
            scpy(ai_memory.pair[k].q, question, sizeof ai_memory.pair[k].q);
            scpy(ai_memory.pair[k].a, answer, sizeof ai_memory.pair[k].a);
            return p_save(AI_FILE, &ai_memory, sizeof ai_memory);
        }
    }
    int idx = ai_memory.count;
    if (idx >= AI_LEARNED) { for (int k = 1; k < AI_LEARNED; k++) ai_memory.pair[k - 1] = ai_memory.pair[k]; idx = AI_LEARNED - 1; }
    else ai_memory.count++;
    scpy(ai_memory.pair[idx].q, question, sizeof ai_memory.pair[idx].q);
    scpy(ai_memory.pair[idx].a, answer, sizeof ai_memory.pair[idx].a);
    return p_save(AI_FILE, &ai_memory, sizeof ai_memory);
}
static int ai_search_learned(const char *s, char *reply, int cap) {
    int chosen = -1, score = 0;
    for (int i = 0; i < ai_memory.count; i++) {
        int q = ai_similarity(s, ai_memory.pair[i].q);
        if (q > score) { chosen = i; score = q; }
    }
    if (chosen >= 0 && score >= 68) { scpy(reply, ai_memory.pair[chosen].a, cap); return 1; }
    return 0;
}
static int ai_projects_count(void) { int n = 0; for (int i = 0; i < MAXP; i++) if (g.pr[i].used && g.pr[i].phase < P_DONE) n++; return n; }
static int ai_best_offer(void) { int i0 = -1; for (int i = 0; i < MAXO; i++) if (g.of[i].used && (i0 < 0 || g.of[i].cachet > g.of[i0].cachet)) i0 = i; return i0; }
static const char *ai_joke(void) {
    static const char *s[] = {
        "Un producteur dit : « Je veux un film sans budget. » Le realisateur : « Parfait, sans film aussi ? »",
        "Pourquoi le scenario est-il en retard ? Il attend son troisieme acte.",
        "J'ai propose un film sur les economies. Le studio a coupe le financement avant le tournage.",
        "Mon acteur prefere l'improvisation. Surtout quand il s'agit de negocier son cachet."
    };
    return s[ai_rand() % (sizeof s / sizeof s[0])];
}
static int ai_topic_advice(int topic, char *out, int cap) {
    static const signed char mapping[AI_CLASSES] = {
        -1,-1,-1,PT_TIP,PT_CASH,PT_COFUND,PT_JOY,PT_HEALTH,PT_FAMILY,PT_OFFER,PT_FREE,PT_OVER,
        PT_ROY,PT_POL,PT_VIRUS,PT_TIP,-1,-1,-1,-1,PT_SEASON,-1,-1,-1,PT_JOY,-1,-1
    };
    int t = mapping[topic];
    if (t >= 0 && ph_topic(t, out, cap)) return 1;
    return 0;
}
static void ai_answer(int topic, const char *text, char *reply, int cap) {
    char specific[260];
    switch (topic) {
    case AI_SALUT: sf(reply, cap, "Salut Ramzy. Je suis Penguilly Tanguy David, ton assistant local. Comment va ta partie ?"); break;
    case AI_IDENTITE: {
        char norm[260]; ai_normalize(text, norm, sizeof norm);
        if (ai_contains(norm, "age")) scpy(reply, "Je n'ai pas d'age humain. Mon petit reseau neuronal s'entraine chaque fois que tu lances le jeu.", cap);
        else scpy(reply, "Je suis Penguilly Tanguy David, un petit reseau neuronal entraine localement en C. Je n'utilise ni Internet ni API. Je peux apprendre des questions, mais je ne suis pas un grand modele de langage.", cap);
        break; }
    case AI_AIDE: sf(reply, cap, "Je connais ta partie et peux aider sur projets, finances, moral et agenda. Pour m'enseigner une reponse : Apprends: question => reponse. Pour un souvenir : Retiens que ..."); break;
    case AI_BILAN: {
        char norm[260]; ai_normalize(text, norm, sizeof norm);
        if (ai_contains(norm,"objectif")) scpy(reply, "Dans Ramzy Simulator, fais evoluer ta carriere : developpe des projets, ameliore ta reputation et preserve tes finances, ta sante et tes proches.", cap);
        else sf(reply, cap, "Semaine %d : bonheur %d/100, sante %d/100, famille %d/100, %d projet(s), %d point(s) libre(s).", g.week, (int)g.mental, (int)g.health, (int)g.family, ai_projects_count(), ph_free_pts());
        break; }
    case AI_ARGENT:
        if (ai_topic_advice(topic, specific, sizeof specific)) scpy(reply, specific, cap);
        else sf(reply, cap, "Compte personnel : %s. Societe : %s. Priorite : garder des fonds pour les charges fixes et les projets en cours.", eur(g.cash), eur(g.co)); break;
    case AI_SOCIETE:
        if (ai_topic_advice(topic, specific, sizeof specific)) scpy(reply, specific, cap);
        else sf(reply, cap, "Ta societe %s dispose de %s. Controle tes charges fixes et evite d'engager une production sans marge de securite.", g.co_name, eur(g.co)); break;
    case AI_MORAL:
        sf(reply, cap, "Ton bonheur est a %d/100. %s", (int)g.mental, g.mental < 60 ? "Cela reduit ta capacite de travail. Priorise repos, therapie et moins de projets." : "Tu peux avancer, mais garde du temps pour toi."); break;
    case AI_SANTE:
        sf(reply, cap, "Ta sante dans le jeu est a %d/100. %s", (int)g.health, g.health < 45 ? "Sport ou check-up peuvent aider ; ralentis le rythme." : "Continue a equilibrer sport, sommeil et charge de travail."); break;
    case AI_FAMILLE:
        sf(reply, cap, "Ta jauge famille est a %d/100. %s", (int)g.family, g.family < 45 ? "Prevois du temps en famille des cette semaine." : "Pense a entretenir tes relations dans le jeu."); break;
    case AI_OFFRES: { int k = ai_best_offer(); if (k < 0) scpy(reply, "Pas de proposition disponible pour le moment. Continue tes activites et surveille les prochaines semaines.", cap);
        else sf(reply, cap, "Tu as une proposition pour « %s » (%s), cachet %s. Elle expire dans %d semaine(s).", g.of[k].title, TN[g.of[k].type], eur(g.of[k].cachet), g.of[k].expire); break; }
    case AI_PROJETS: {
        int n = ai_projects_count(), i = -1; for (int k = 0; k < MAXP; k++) if (g.pr[k].used && g.pr[k].phase < P_DONE) { i = k; break; }
        if (i < 0) scpy(reply, "Tu n'as pas de projet en cours. Une nouvelle proposition ou une production maison peut relancer ta carriere.", cap);
        else sf(reply, cap, "Tu as %d projet(s). « %s » est en phase %s. Garde des ressources pour aller jusqu'a la sortie.", n, g.pr[i].title, PN[g.pr[i].phase < 6 ? g.pr[i].phase : 5]); break; }
    case AI_AGENDA: {
        char norm[260]; ai_normalize(text, norm, sizeof norm);
        if (ai_contains(norm,"formation")) scpy(reply, "La Formation dans l'Agenda consomme des points de travail et de l'argent, mais fait progresser durablement tes competences.", cap);
        else sf(reply, cap, "Charge actuelle : %d/%d. Il reste %d point(s) de capacite. %s", total_load(), CAP, ph_free_pts(), ph_free_pts() < 2 ? "Evite les nouvelles obligations cette semaine." : "Reserve des points au repos et aux relations.");
        break; }
    case AI_ROY: if (ai_topic_advice(topic, specific, sizeof specific)) scpy(reply, specific, cap);
        else sf(reply, cap, "Royalties cumulees : %s. Prevision hebdomadaire : %s. Les droits commencent un an apres une sortie.", eur(PHN.roy_total), eur(roy_forecast())); break;
    case AI_POLITIQUE: if (ai_topic_advice(topic, specific, sizeof specific)) scpy(reply, specific, cap);
        else scpy(reply, "Dans l'onglet Politique, commence par etablir un programme coherent puis travaille tes parrainages et ta campagne.", cap); break;
    case AI_VIRUS: if (ai_topic_advice(topic, specific, sizeof specific)) scpy(reply, specific, cap);
        else scpy(reply, "Aucun virus actif dans ta partie. Garde un oeil sur le laboratoire de medecine.", cap); break;
    case AI_CONSEIL: { int t = ph_advice(1, 1, specific, sizeof specific); if (t >= 0) scpy(reply, specific, cap);
        else sf(reply, cap, "Tu as %d point(s) libre(s). Garde de la marge et accepte les offres qui correspondent a tes objectifs.", ph_free_pts()); break; }
    case AI_MERCI: scpy(reply, "Avec plaisir. Si tu as une question precise, je peux essayer d'y repondre.", cap); break;
    case AI_BLAGUE: scpy(reply, ai_joke(), cap); break;
    case AI_AUREVOIR: scpy(reply, "A bientot ! Fais attention a ta sante et a la tresorerie de ta boite.", cap); break;
    case AI_SUITE:
        if (ai_last >= 0 && ai_last != AI_SUITE && ai_last != AI_INCONNU) {
            if (ai_last == AI_ARGENT || ai_last == AI_SOCIETE) scpy(reply, "Le risque vient des charges fixes et du financement. Avant un gros projet, calcule plusieurs semaines de reserve.", cap);
            else if (ai_last == AI_MORAL || ai_last == AI_SANTE || ai_last == AI_AGENDA) scpy(reply, "Dans le simulateur, les jauges influencent tes semaines suivantes. Reduis ta charge et place les bonnes activites dans l'agenda.", cap);
            else if (ai_last == AI_PROJETS && ai_projects_count() == 0) scpy(reply, "Parce qu'aucune production n'est actuellement en cours dans ta partie. Accepte une proposition ou lance un nouveau projet pour progresser.", cap);
            else if (ai_last == AI_OFFRES && ai_best_offer() < 0) scpy(reply, "Je ne vois actuellement aucun contrat disponible dans tes offres. De nouvelles propositions peuvent arriver au fil des semaines.", cap);
            else if (ai_last == AI_PROJETS || ai_last == AI_CINEMA || ai_last == AI_ECRITURE) scpy(reply, "Travaille d'abord la qualite du scenario, puis le calendrier et le financement. Une bonne idee sans execution reste une idee.", cap);
            else scpy(reply, "Je peux preciser un point, mais pose une question plus specifique pour eviter une reponse approximative.", cap);
        } else scpy(reply, "Dis-moi ce que tu voudrais approfondir : argent, projets, ecriture, cinema ou autre chose.", cap);
        break;
    case AI_CINEMA: {
        static const char *s[] = {"Pour produire un film : scenario solide, devis realiste, financement, equipe, tournage, post-production, distribution.",
            "Une mise en scene reussie fait comprendre une emotion par le cadre, le rythme et le jeu avant de l'expliquer dans le dialogue.",
            "Un court-metrage est un bon terrain d'experimentation : une idee claire, peu de lieux et un personnage interessant."};
        scpy(reply, s[ai_rand() % 3], cap); break; }
    case AI_ECRITURE: {
        static const char *s[] = {"Commence par definir le desir du personnage, l'obstacle et ce qu'il risque de perdre. Le conflit donne sa direction a la scene.",
            "Une bonne scene change quelque chose : une relation, une information, une decision ou un rapport de force.",
            "Pour construire ton scenario : situation initiale, evenement declencheur, escalation, crise, choix final. Chaque etape doit avoir une consequence."};
        scpy(reply, s[ai_rand() % 3], cap); break; }
    case AI_TECH: {
        char norm[260]; ai_normalize(text, norm, sizeof norm);
        if (ai_contains(norm, "reseau neuronal") || ai_contains(norm, "intelligence artificielle")) scpy(reply, "Un reseau neuronal apprend des associations en ajustant ses poids sur des exemples. Un grand modele de langage utilise une architecture et un entrainement beaucoup plus complexes que les miens.", cap);
        else if (ai_contains(norm,"cpu") || ai_contains(norm,"processeur")) scpy(reply, "Le CPU est le processeur : il lit les instructions en memoire, les decode puis effectue les calculs et operations demandes par les logiciels.", cap);
        else if (ai_contains(norm,"compilateur") || ai_contains(norm,"compilation")) scpy(reply, "Un compilateur traduit un code source en programme executable. En C, il detecte certaines erreurs et genere des instructions pour le processeur.", cap);
        else if (ai_contains(norm,"ram") || ai_contains(norm,"memoire vive")) scpy(reply, "La RAM est une memoire de travail rapide et volatile. Elle conserve temporairement les donnees des programmes ouverts et se vide a l'extinction.", cap);
        else if (ai_contains(norm,"python")) scpy(reply, "Python est un langage de programmation interprete populaire pour l'automatisation, les scripts et l'analyse de donnees.", cap);
        else if (ai_contains(norm,"ordinateur")) scpy(reply, "Un ordinateur execute des instructions sur des donnees : processeur, memoire, stockage et systeme d'exploitation cooperent pour faire tourner les logiciels.", cap);
        else scpy(reply, "Un algorithme est une suite d'etapes pour resoudre un probleme. Mon moteur utilise un petit reseau neuronal supervise, entraine directement en C.", cap);
        break; }
    case AI_CULTURE: {
        char norm[260]; ai_normalize(text, norm, sizeof norm);
        if (ai_contains(norm,"victor hugo")) scpy(reply, "Victor Hugo est un ecrivain francais du XIXe siecle, auteur notamment des Miserables et de Notre-Dame de Paris.", cap);
        else if (ai_contains(norm,"gravite")) scpy(reply, "La gravite est l'interaction par laquelle les masses s'attirent ; dans la relativite generale, elle est decrite par la courbure de l'espace-temps.", cap);
        else if (ai_contains(norm,"capitale") && ai_contains(norm,"france")) scpy(reply, "La capitale de la France est Paris.", cap);
        else if (ai_contains(norm,"cinema")) scpy(reply, "Les freres Lumiere ont joue un role majeur dans les premieres projections publiques payantes de films, en 1895.", cap);
        else scpy(reply, "Je n'ai pas encore de connaissance fiable sur cette question. Tu peux m'enseigner une reponse avec : Apprends: question => reponse.", cap);
        break; }
    case AI_RELAX: scpy(reply, "Tu sembles traverse par du stress. On peut decouper le probleme : qu'est-ce qui te preoccupe precisement, et sur quoi peux-tu agir maintenant ?", cap); break;
    case AI_MEMOIRE:
        if (ai_memory.nfacts > 1) sf(reply, cap, "Tu m'as confie %d choses. Les dernieres : %s ; %s", ai_memory.nfacts, ai_memory.facts[ai_memory.nfacts - 2], ai_memory.facts[ai_memory.nfacts - 1]);
        else if (ai_memory.nfacts == 1) sf(reply, cap, "Tu m'as demande de retenir : %s", ai_memory.facts[0]);
        else sf(reply, cap, "Je connais l'etat de ta partie et j'ai appris %d question(s)/reponse(s). Tu peux aussi ecrire : Retiens que ...", ai_memory.count);
        break;
    case AI_INCONNU:
    default: scpy(reply, "Je ne sais pas repondre correctement a cette question avec mon petit modele local. Reformule-la, ou apprends-moi une reponse avec : Apprends: question => reponse.", cap); break;
    }
}
/* Reponses filees, comme le chat d'origine. */
typedef struct { char t[256]; unsigned at; } AiQueue;
static AiQueue ai_queue[3]; static int ai_queue_n;
static char ai_extra[2][256]; static int ai_extra_n;
static int pg_busy(void) { return ai_queue_n > 0; }
static void pg_flush_all(void) { for (int i = 0; i < ai_queue_n; i++) ph_push(ai_queue[i].t, 0); ai_queue_n = 0; }
static int pg_tick(unsigned now) {
    int n = 0;
    while (ai_queue_n && (int)(now - ai_queue[0].at) >= 0) {
        ph_push(ai_queue[0].t, 0);
        for (int k = 1; k < ai_queue_n; k++) ai_queue[k - 1] = ai_queue[k];
        ai_queue_n--; n++;
    }
    return n;
}
static void pg_user_say(const char *text, unsigned now) {
    char raw[240], norm[280], answer[256];
    while (*text == ' ') text++;
    scpy(raw, text, sizeof raw); int z = ai_len(raw);
    while (z && raw[z - 1] == ' ') raw[--z] = 0;
    if (!raw[0]) return;
    if (!PHN.init) phone_init();
    ai_setup(); pg_flush_all(); ph_push(raw, 1);
    ai_normalize(raw, norm, sizeof norm);
    ai_extra_n = 0;
    int topic = AI_INCONNU;
    /* Apprentissage actif explicite, sauvegarde sur disque, sans Internet. */
    if (ai_contains(norm, "apprends ") && (raw[0] == 'A' || raw[0] == 'a' || raw[0] == '/')) {
        const char *body = raw; while (*body && *body != ':') body++;
        if (*body == ':') body++;
        while (*body == ' ') body++;
        const char *delim = 0; for (const char *p = body; *p; p++) if (p[0] == '=' && p[1] == '>') { delim = p; break; }
        if (delim && delim > body && delim[2]) {
            char q[112], a[216]; int len = (int)(delim - body);
            if (len > 110) len = 110; for (int i = 0; i < len; i++) q[i] = body[i]; q[len] = 0;
            while (len && q[len - 1] == ' ') q[--len] = 0;
            const char *r = delim + 2; while (*r == ' ') r++; scpy(a, r, sizeof a);
            if (len && a[0]) sf(answer, sizeof answer, "%s", ai_learn(q, a) ? "C'est appris et sauvegarde dans ramzy_ai.mem. Pose-moi cette question pour verifier." : "Je l'ai appris pour cette session, mais la sauvegarde a echoue.");
            else scpy(answer, "Il faut une question et une reponse non vides.", sizeof answer);
        } else scpy(answer, "Syntaxe : Apprends: ta question => ta reponse", sizeof answer);
    } else if (ai_contains(norm, "retiens que ") && (raw[0] == 'R' || raw[0] == 'r')) {
        const char *p = raw; while (*p && *p != ' ') p++; while (*p == ' ') p++; while (*p && *p != ' ') p++; while (*p == ' ') p++;
        if (*p) {
            int pos = ai_memory.nfacts;
            if (pos >= 10) { for (int k = 1; k < 10; k++) scpy(ai_memory.facts[k - 1], ai_memory.facts[k], 128); pos = 9; }
            else ai_memory.nfacts++;
            scpy(ai_memory.facts[pos], p, sizeof ai_memory.facts[pos]);
            int ok = p_save(AI_FILE, &ai_memory, sizeof ai_memory);
            sf(answer, sizeof answer, "%s", ok ? "Je l'ai retenu. Tu peux me demander ce que je sais de toi." : "Je l'ai retenu pour cette session, mais je n'ai pas pu l'enregistrer.");
        } else scpy(answer, "Ecris : Retiens que ...", sizeof answer);
    } else if (ai_contains(norm, "je veux mourir") || ai_contains(norm, "me suicider") || ai_contains(norm, "je vais me tuer") || ai_contains(norm, "me faire du mal")) {
        scpy(answer, "Je prends ce que tu dis au serieux. Si tu risques de te faire du mal, eloigne-toi du danger et contacte immediatement une personne de confiance ou les secours (112 en Europe).", sizeof answer);
    } else if (ai_search_learned(raw, answer, sizeof answer)) {
        /* les nouvelles paires prennent le pas sur le corpus integre */
    } else {
        char part[4][160]; int ns = ai_split(raw, part), valid = 0;
        if (ns > 1) {
            for (int i = 0; i < ns && valid < 3; i++) {
                int t = ai_choose_topic(part[i]);
                if (t == AI_INCONNU || t == AI_SUITE) continue;
                char reply[256]; ai_answer(t, part[i], reply, sizeof reply);
                if (valid == 0) scpy(answer, reply, sizeof answer);
                else scpy(ai_extra[valid - 1], reply, sizeof ai_extra[0]);
                valid++; if (t != AI_SALUT) topic = t;
            }
        }
        if (valid >= 2) ai_extra_n = valid - 1;
        else {
            ai_extra_n = 0;
            topic = ai_choose_topic(raw);
            ai_answer(topic, raw, answer, sizeof answer);
        }
        if (ai_last_hash == ai_hash(norm)) ai_repeat++; else ai_repeat = 0;
        ai_last_hash = ai_hash(norm);
        if (ai_repeat == 1 && topic != AI_INCONNU) { char extra[256]; sf(extra, sizeof extra, "Je reformule : %s", answer); scpy(answer, extra, sizeof answer); }
    }
    if (topic != AI_SUITE && topic != AI_INCONNU) ai_last = topic;
    ai_queue_n = 1 + ai_extra_n;
    unsigned at = now;
    for (int k = 0; k < ai_queue_n; k++) {
        const char *r = k ? ai_extra[k - 1] : answer;
        scpy(ai_queue[k].t, r, sizeof ai_queue[k].t);
        at += 450u + (unsigned)ai_len(r) * 11u;
        ai_queue[k].at = at;
        at += 240u;
    }
    PHN.askn++;
}
