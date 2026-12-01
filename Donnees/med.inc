/* med.inc - onglet « Médecine » (dossier Bonus) : logique pure, sans interface.
 *  1. Chimie : atomes, valences, molécules (graphe), formule brute, empreinte, catalogue de molécules réelles,
 *     règles de stabilité (verdict : connue / inédite stable / INSTABLE = virus), mise en page automatique.
 *  2. Épidémie : un virus apparaît si tu synthétises une molécule inexistante ET instable ; il se propage chaque semaine.
 *  3. Niveau « zombies » (type Plants vs Zombies) : grille 5 x 9, soleils, Ramzy en 6 variantes, vagues aléatoires.
 * AVERTISSEMENT : jeu de fiction. Les règles de stabilité sont des heuristiques de jeu, pas de la vraie chimie. */

/* maths sans libm (version sans CRT) */
static float msqrt(float x) { if (x <= 0) return 0; float r = x > 1 ? x : 1; for (int i = 0; i < 22; i++) r = 0.5f * (r + x / r); return r; }
static float msin(float a) {
    const float TP = 6.2831853f; while (a > 3.1415927f) a -= TP; while (a < -3.1415927f) a += TP;
    float a2 = a * a; return a * (1.0f - a2 / 6.0f * (1.0f - a2 / 20.0f * (1.0f - a2 / 42.0f * (1.0f - a2 / 72.0f * (1.0f - a2 / 110.0f * (1.0f - a2 / 156.0f))))));
}
static float mcos(float a) { return msin(a + 1.5707963f); }

#define MAXA 40
#define MAXB 64
enum { E_H, E_C, E_N, E_O, E_F, E_CL, E_S, E_P, NEL };
static const char *ELS[NEL] = {"H", "C", "N", "O", "F", "Cl", "S", "P"};
static const char *ELN[NEL] = {"Hydrogène", "Carbone", "Azote", "Oxygène", "Fluor", "Chlore", "Soufre", "Phosphore"};
static const int EVAL[NEL][3] = {{1, 0, 0}, {4, 0, 0}, {3, 0, 0}, {2, 0, 0}, {1, 0, 0}, {1, 0, 0}, {2, 4, 6}, {3, 5, 0}};
static const int ECOST[NEL] = {4, 12, 16, 14, 22, 22, 26, 34};   /* prix d'un atome (€) */
static const unsigned ECOL[NEL] = {0xDDE3EAu, 0x4A5568u, 0x3C6FD8u, 0xE5534Bu, 0x5BC25Bu, 0x35C78Au, 0xE6B440u, 0xE08A3Cu};

typedef struct { int el; float x, y; } MAt;
typedef struct { int a, b, o; } MBd;
typedef struct { int n, nb; MAt at[MAXA]; MBd bd[MAXB]; } Mol;

static int vmax(int el) { int m = 0; for (int i = 0; i < 3; i++) if (EVAL[el][i] > m) m = EVAL[el][i]; return m; }
static int vsum(const Mol *m, int i) { int s = 0; for (int k = 0; k < m->nb; k++) if (m->bd[k].a == i || m->bd[k].b == i) s += m->bd[k].o; return s; }
static int vstate(int el, int s) {   /* 0 = valence satisfaite, -1 = liaisons manquantes, 1 = trop de liaisons */
    for (int i = 0; i < 3; i++) if (EVAL[el][i] > 0 && EVAL[el][i] == s) return 0;
    return s > vmax(el) ? 1 : -1;
}
static int mol_bond(const Mol *m, int a, int b) { for (int k = 0; k < m->nb; k++) if ((m->bd[k].a == a && m->bd[k].b == b) || (m->bd[k].a == b && m->bd[k].b == a)) return k; return -1; }
static int mol_add_atom(Mol *m, int el, float x, float y) { if (m->n >= MAXA) return -1; m->at[m->n].el = el; m->at[m->n].x = x; m->at[m->n].y = y; return m->n++; }
static int mol_add_bond(Mol *m, int a, int b, int o) {
    int k = mol_bond(m, a, b);
    if (k >= 0) { m->bd[k].o = o; return k; }
    if (m->nb >= MAXB || a == b) return -1;
    m->bd[m->nb].a = a; m->bd[m->nb].b = b; m->bd[m->nb].o = o; return m->nb++;
}
static void mol_del_atom(Mol *m, int i) {
    int nb = 0;
    for (int k = 0; k < m->nb; k++) { MBd b = m->bd[k]; if (b.a == i || b.b == i) continue; if (b.a > i) b.a--; if (b.b > i) b.b--; m->bd[nb++] = b; }
    m->nb = nb;
    for (int j = i; j < m->n - 1; j++) m->at[j] = m->at[j + 1];
    m->n--;
}
static void mol_del_bond(Mol *m, int k) { for (int j = k; j < m->nb - 1; j++) m->bd[j] = m->bd[j + 1]; m->nb--; }
/* ajoute au besoin le nombre d'hydrogènes qui complète les valences (valence la plus basse >= liaisons existantes) */
static int mol_fillH(Mol *m, int max_new) {
    int n0 = m->n, added = 0;
    for (int i = 0; i < n0; i++) {
        int s = vsum(m, i), tgt = 0;
        for (int k = 0; k < 3; k++) if (EVAL[m->at[i].el][k] >= s && EVAL[m->at[i].el][k] > 0) { tgt = EVAL[m->at[i].el][k]; break; }
        if (!tgt || m->at[i].el == E_H) continue;
        /* angle libre : on s'éloigne des voisins existants */
        for (int t = s; t < tgt; t++) {
            if (m->n >= MAXA || m->nb >= MAXB || added >= max_new) return added;
            float best = 0, bx = 1, by = 0;
            for (int a = 0; a < 16; a++) {
                float ang = 6.2831853f * (float)a / 16.0f, dmin = 1e9f;
                float px = m->at[i].x + 38.0f * mcos(ang), py = m->at[i].y + 38.0f * msin(ang);
                for (int j = 0; j < m->n; j++) { if (j == i) continue; float dx = m->at[j].x - px, dy = m->at[j].y - py; float d = dx * dx + dy * dy; if (d < dmin) dmin = d; }
                if (dmin > best) { best = dmin; bx = px; by = py; }
            }
            int h = mol_add_atom(m, E_H, bx, by); mol_add_bond(m, i, h, 1); added++;
        }
    }
    return added;
}

/* ---------- Formule brute (système de Hill) ---------- */
static void mol_formula(const Mol *m, char *out, int cap) {
    int c[NEL] = {0}; out[0] = 0;
    for (int i = 0; i < m->n; i++) c[m->at[i].el]++;
    static const int order[NEL] = {E_C, E_H, E_CL, E_F, E_N, E_O, E_P, E_S};
    int hasC = c[E_C] > 0;
    for (int q = 0; q < NEL; q++) {
        int e = hasC ? order[q] : (int[NEL]){E_CL, E_F, E_H, E_N, E_O, E_P, E_S, E_C}[q];
        if (!c[e]) continue;
        char t[16]; if (c[e] > 1) sf(t, 16, "%s%d", ELS[e], c[e]); else scpy(t, ELS[e], 16);
        scat(out, t, cap);
    }
}

/* ---------- Empreinte de graphe (raffinement de couleurs) : deux molécules identiques donnent la même ---------- */
typedef unsigned long long u64;
static u64 hmix(u64 a, u64 b) { a ^= b + 0x9e3779b97f4a7c15ULL + (a << 6) + (a >> 2); a *= 0xff51afd7ed558ccdULL; a ^= a >> 33; a *= 0xc4ceb9fe1a85ec53ULL; a ^= a >> 29; return a; }
static void usort(u64 *v, int n) { for (int i = 1; i < n; i++) { u64 x = v[i]; int j = i - 1; while (j >= 0 && v[j] > x) { v[j + 1] = v[j]; j--; } v[j + 1] = x; } }
static u64 mol_hash(const Mol *m) {
    u64 col[MAXA], nc[MAXA], nb_[MAXB];
    for (int i = 0; i < m->n; i++) col[i] = (u64)(m->at[i].el + 1) * 1315423911ULL;
    for (int r = 0; r < 8; r++) {
        for (int i = 0; i < m->n; i++) {
            int k2 = 0;
            for (int k = 0; k < m->nb; k++) {
                if (m->bd[k].a == i) nb_[k2++] = hmix(col[m->bd[k].b], (u64)m->bd[k].o * 7919ULL);
                else if (m->bd[k].b == i) nb_[k2++] = hmix(col[m->bd[k].a], (u64)m->bd[k].o * 7919ULL);
            }
            usort(nb_, k2); u64 h = hmix(col[i], 17);
            for (int q = 0; q < k2; q++) h = hmix(h, nb_[q]);
            nc[i] = h;
        }
        for (int i = 0; i < m->n; i++) col[i] = nc[i];
    }
    u64 all[MAXA]; for (int i = 0; i < m->n; i++) all[i] = col[i];
    usort(all, m->n); u64 h = hmix((u64)m->n, (u64)m->nb);
    for (int i = 0; i < m->n; i++) h = hmix(h, all[i]);
    return h;
}

/* ---------- Mini-analyseur SMILES (catalogue) : atomes C N O S P F Cl, [H], liaisons = #, branches, cycles ---------- */
static int smiles_parse(const char *s, Mol *m) {
    int stack[16], sp = 0, prev = -1, bo = 1, ringa[10], ringo[10]; int explicit_[MAXA] = {0};
    memset(m, 0, sizeof *m); for (int i = 0; i < 10; i++) ringa[i] = -1;
    for (; *s; s++) {
        char c = *s; int el = -1, br = 0;
        if (c == '(') { if (sp < 16) stack[sp++] = prev; continue; }
        if (c == ')') { if (sp) prev = stack[--sp]; continue; }
        if (c == '=') { bo = 2; continue; }
        if (c == '#') { bo = 3; continue; }
        if (c >= '1' && c <= '9') {
            int d = c - '0';
            if (ringa[d] < 0) { ringa[d] = prev; ringo[d] = bo; bo = 1; }
            else { int o = ringo[d] > bo ? ringo[d] : bo; if (mol_add_bond(m, prev, ringa[d], o) < 0) return 0; ringa[d] = -1; bo = 1; }
            continue;
        }
        if (c == '[' && s[1] == 'H' && s[2] == ']') { el = E_H; br = 1; s += 2; }
        else if (c == 'C' && s[1] == 'l') { el = E_CL; s++; }
        else if (c == 'C') el = E_C; else if (c == 'N') el = E_N; else if (c == 'O') el = E_O;
        else if (c == 'S') el = E_S; else if (c == 'P') el = E_P; else if (c == 'F') el = E_F;
        else return 0;
        int a = mol_add_atom(m, el, 0, 0); if (a < 0) return 0;
        explicit_[a] = br;
        if (prev >= 0 && mol_add_bond(m, prev, a, bo) < 0) return 0;
        bo = 1; prev = a;
    }
    int n0 = m->n;
    for (int i = 0; i < n0; i++) {
        if (explicit_[i]) continue;
        int sm = vsum(m, i), tgt = -1;
        for (int k = 0; k < 3; k++) if (EVAL[m->at[i].el][k] >= sm && EVAL[m->at[i].el][k] > 0) { tgt = EVAL[m->at[i].el][k]; break; }
        if (tgt < 0) return 0;
        for (int t = sm; t < tgt; t++) { int h = mol_add_atom(m, E_H, 0, 0); if (h < 0 || mol_add_bond(m, i, h, 1) < 0) return 0; }
    }
    return 1;
}

typedef struct { const char *name, *smi, *form; } DB;
static const DB MDB[] = {
    {"Dihydrogène", "[H][H]", "H2"}, {"Dioxygène", "O=O", "O2"}, {"Diazote", "N#N", "N2"}, {"Eau", "O", "H2O"},
    {"Eau oxygénée", "OO", "H2O2"}, {"Dioxyde de carbone", "O=C=O", "CO2"}, {"Méthane", "C", "CH4"}, {"Éthane", "CC", "C2H6"},
    {"Propane", "CCC", "C3H8"}, {"Butane", "CCCC", "C4H10"}, {"Isobutane", "CC(C)C", "C4H10"}, {"Éthène", "C=C", "C2H4"},
    {"Propène", "CC=C", "C3H6"}, {"Acétylène", "C#C", "C2H2"}, {"Benzène", "C1=CC=CC=C1", "C6H6"}, {"Cyclohexane", "C1CCCCC1", "C6H12"},
    {"Toluène", "CC1=CC=CC=C1", "C7H8"}, {"Ammoniac", "N", "H3N"}, {"Hydrazine", "NN", "H4N2"}, {"Méthanol", "CO", "CH4O"},
    {"Éthanol", "CCO", "C2H6O"}, {"Éther diméthylique", "COC", "C2H6O"}, {"Propan-2-ol", "CC(C)O", "C3H8O"}, {"Glycérol", "OCC(O)CO", "C3H8O3"},
    {"Éthylène glycol", "OCCO", "C2H6O2"}, {"Formaldéhyde", "C=O", "CH2O"}, {"Acétaldéhyde", "CC=O", "C2H4O"}, {"Acétone", "CC(=O)C", "C3H6O"},
    {"Acide formique", "C(=O)O", "CH2O2"}, {"Acide acétique", "CC(=O)O", "C2H4O2"}, {"Méthylamine", "CN", "CH5N"}, {"Urée", "NC(N)=O", "CH4N2O"},
    {"Glycine", "NCC(=O)O", "C2H5NO2"}, {"Alanine", "CC(N)C(=O)O", "C3H7NO2"}, {"Cyanure d'hydrogène", "C#N", "CHN"}, {"Sulfure d'hydrogène", "S", "H2S"},
    {"Dioxyde de soufre", "O=S=O", "O2S"}, {"Acide sulfurique", "OS(=O)(=O)O", "H2O4S"}, {"Chlorure d'hydrogène", "Cl", "ClH"}, {"Fluorure d'hydrogène", "F", "FH"},
    {"Dichlore", "ClCl", "Cl2"}, {"Difluor", "FF", "F2"}, {"Chloroforme", "ClC(Cl)Cl", "CHCl3"}, {"Tétrachlorométhane", "ClC(Cl)(Cl)Cl", "CCl4"},
    {"Chlorométhane", "CCl", "CH3Cl"}, {"Phosphine", "P", "H3P"}, {"Acide phosphorique", "OP(=O)(O)O", "H3O4P"}, {"Acétonitrile", "CC#N", "C2H3N"},
    {"Éthylamine", "CCN", "C2H7N"}, {"Pyridine", "C1=CC=NC=C1", "C5H5N"}, {"Phénol", "OC1=CC=CC=C1", "C6H6O"}, {"Aniline", "NC1=CC=CC=C1", "C6H7N"},
    {"Glucose (chaîne ouverte)", "OCC(O)C(O)C(O)C(O)C=O", "C6H12O6"}, {"Glucose (cycle)", "OCC1OC(O)C(O)C(O)C1O", "C6H12O6"},
    {"Paracétamol", "CC(=O)NC1=CC=C(O)C=C1", "C8H9NO2"}, {"Aspirine", "CC(=O)OC1=CC=CC=C1C(=O)O", "C9H8O4"},
    {"Caféine", "CN1C=NC2=C1C(=O)N(C(=O)N2C)C", "C8H10N4O2"}, {"Ibuprofène", "CC(C)CC1=CC=C(C=C1)C(C)C(=O)O", "C13H18O2"},
    {"Acide lactique", "CC(O)C(=O)O", "C3H6O3"}, {"Acide citrique", "OC(=O)CC(O)(CC(=O)O)C(=O)O", "C6H8O7"},
    {"Nicotine", "CN1CCCC1C1=CN=CC=C1", "C10H14N2"}, {"Menthol", "CC(C)C1CCC(C)CC1O", "C10H20O"},
    {"Vanilline", "COC1=CC(C=O)=CC=C1O", "C8H8O3"}, {"Dopamine", "NCCC1=CC(O)=C(O)C=C1", "C8H11NO2"},
    {"Cyclopropane", "C1CC1", "C3H6"}, {"Butadiène", "C=CC=C", "C4H6"}, {"Isoprène", "CC(=C)C=C", "C5H8"},
    {"Styrène", "C=CC1=CC=CC=C1", "C8H8"}, {"Naphtalène", "C1=CC2=CC=CC=C2C=C1", "C10H8"}, {"Oxyde d'éthylène", "C1CO1", "C2H4O"},
    {"Acide benzoïque", "OC(=O)C1=CC=CC=C1", "C7H6O2"}, {"Dichlorométhane", "ClCCl", "CH2Cl2"}, {"Méthanethiol", "CS", "CH4S"},
    {"Diméthylamine", "CNC", "C2H7N"}, {"Triméthylamine", "CN(C)C", "C3H9N"}, {"Acétamide", "CC(N)=O", "C2H5NO"},
    {"Éthanol-amine", "NCCO", "C2H7NO"}, {"Acide oxalique", "OC(=O)C(=O)O", "C2H2O4"}, {"Méthanal-oxime", "C=NO", "CH3NO"},
    {"Propyne", "CC#C", "C3H4"}, {"Cyclohexène", "C1=CCCCC1", "C6H10"}, {"Acide glycolique", "OCC(=O)O", "C2H4O3"},
};
#define NDB ((int)(sizeof MDB / sizeof MDB[0]))
static u64 dbh[NDB]; static int dbi_ok;
static void db_init(void) {
    if (dbi_ok) return;
    static Mol t;
    for (int i = 0; i < NDB; i++) { dbh[i] = smiles_parse(MDB[i].smi, &t) ? mol_hash(&t) : 0; }
    dbi_ok = 1;
}
static int db_find(u64 h) { db_init(); for (int i = 0; i < NDB; i++) if (dbh[i] == h && h) return i; return -1; }

/* ---------- Analyse : verdict de stabilité ---------- */
enum { V_EMPTY, V_DISC, V_KNOWN, V_NEW, V_BAD };
typedef struct { int verdict, known, nat, nheavy, under, over; char formula[24], why[96]; u64 h; } MRes;

static int mol_connected(const Mol *m) {
    int seen[MAXA] = {0}, q[MAXA], qh = 0, qt = 0, cnt = 0; if (m->n == 0) return 1;
    q[qt++] = 0; seen[0] = 1;
    while (qh < qt) { int u = q[qh++]; cnt++; for (int k = 0; k < m->nb; k++) { int v = m->bd[k].a == u ? m->bd[k].b : m->bd[k].b == u ? m->bd[k].a : -1; if (v >= 0 && !seen[v]) { seen[v] = 1; q[qt++] = v; } } }
    return cnt == m->n;
}
static int ring_size(const Mol *m, int k) {   /* taille du plus petit cycle contenant la liaison k (0 = aucun) */
    int a = m->bd[k].a, b = m->bd[k].b, dist[MAXA], q[MAXA], qh = 0, qt = 0;
    for (int i = 0; i < m->n; i++) dist[i] = -1;
    dist[a] = 0; q[qt++] = a;
    while (qh < qt) { int u = q[qh++]; for (int j = 0; j < m->nb; j++) { if (j == k) continue; int v = m->bd[j].a == u ? m->bd[j].b : m->bd[j].b == u ? m->bd[j].a : -1; if (v >= 0 && dist[v] < 0) { dist[v] = dist[u] + 1; q[qt++] = v; } } }
    return dist[b] < 0 ? 0 : dist[b] + 1;
}
static int is_het(int el) { return el == E_N || el == E_O; }
static int is_hal(int el) { return el == E_F || el == E_CL; }
static const char *instab_reason(const Mol *m) {   /* NULL = rien d'inquiétant */
    for (int k = 0; k < m->nb; k++) {
        int ea = m->at[m->bd[k].a].el, eb = m->at[m->bd[k].b].el, o = m->bd[k].o;
        if ((is_hal(ea) && (is_het(eb) || is_hal(eb))) || (is_hal(eb) && (is_het(ea) || is_hal(ea)))) return "liaison halogène–O/N/halogène : explosive";
        if (ea == E_O && eb == E_O) return "pont peroxyde O–O : se décompose";
        if (o == 3) { int r = ring_size(m, k); if (r && r <= 7) return "triple liaison dans un petit cycle : impossible"; }
    }
    for (int i = 0; i < m->n; i++) {
        int e = m->at[i].el, hn = 0, dbl = 0, dbl_ring = 0, oh = 0;
        for (int k = 0; k < m->nb; k++) {
            int j = m->bd[k].a == i ? m->bd[k].b : m->bd[k].b == i ? m->bd[k].a : -1; if (j < 0) continue;
            if (is_het(m->at[j].el) && is_het(e)) hn++;
            if (m->bd[k].o == 2) { dbl++; int r = ring_size(m, k); if (r && r <= 6) dbl_ring++; }
            if (e == E_C && m->at[j].el == E_O && m->bd[k].o == 1 && vsum(m, j) == 2) { for (int q = 0; q < m->nb; q++) { int h2 = m->bd[q].a == j ? m->bd[q].b : m->bd[q].b == j ? m->bd[q].a : -1; if (h2 >= 0 && h2 != i && m->at[h2].el == E_H) { oh++; break; } } }
        }
        if (hn >= 2) return "chaîne d'au moins trois N/O : très instable";
        if (dbl_ring >= 2) return "deux doubles liaisons cumulées dans un cycle";
        if (oh >= 2) return "diol géminal : perd de l'eau aussitôt";
    }
    return 0;
}
static void mol_eval(const Mol *m, MRes *r) {
    memset(r, 0, sizeof *r); mol_formula(m, r->formula, 24); r->nat = m->n;
    for (int i = 0; i < m->n; i++) { if (m->at[i].el != E_H) r->nheavy++; int s = vstate(m->at[i].el, vsum(m, i)); if (s < 0) r->under++; else if (s > 0) r->over++; }
    if (m->n == 0) { r->verdict = V_EMPTY; return; }
    if (!mol_connected(m)) { r->verdict = V_DISC; scpy(r->why, "plusieurs fragments séparés : relie-les ou retire-en", 96); return; }
    r->h = mol_hash(m);
    if (!r->under && !r->over) { int k = db_find(r->h); if (k >= 0) { r->verdict = V_KNOWN; r->known = k; return; } }
    if (r->over) { r->verdict = V_BAD; scpy(r->why, "valence dépassée : structure impossible", 96); return; }
    if (r->under) { r->verdict = V_BAD; scpy(r->why, "valences non satisfaites : radical libre, structure inexistante et instable", 96); return; }
    { const char *w = instab_reason(m); if (w) { r->verdict = V_BAD; scpy(r->why, w, 96); return; } }
    r->verdict = V_NEW; scpy(r->why, "structure cohérente et stable : molécule inédite", 96);
}

/* ---------- Mise en page automatique (forces) ---------- */
static void mol_layout(Mol *m, float cx, float cy, float w, float h) {
    int n = m->n; if (n == 0) return;
    if (n == 1) { m->at[0].x = cx; m->at[0].y = cy; return; }
    /* départ : BFS en couronnes */
    int seen[MAXA] = {0}, q[MAXA], qh = 0, qt = 0, lvl[MAXA]; q[qt++] = 0; seen[0] = 1; lvl[0] = 0; int cnt[MAXA] = {0}, idx[MAXA] = {0};
    while (qh < qt) { int u = q[qh++]; cnt[lvl[u]]++; for (int k = 0; k < m->nb; k++) { int v = m->bd[k].a == u ? m->bd[k].b : m->bd[k].b == u ? m->bd[k].a : -1; if (v >= 0 && !seen[v]) { seen[v] = 1; lvl[v] = lvl[u] + 1; q[qt++] = v; } } }
    for (int i = 0; i < n; i++) if (!seen[i]) { lvl[i] = 1; cnt[1]++; }
    for (int i = 0; i < n; i++) { float ang = 6.2831853f * (float)(idx[lvl[i]]++) / (float)(cnt[lvl[i]] > 0 ? cnt[lvl[i]] : 1) + 0.7f * (float)lvl[i]; m->at[i].x = 30.0f * (float)lvl[i] * mcos(ang); m->at[i].y = 30.0f * (float)lvl[i] * msin(ang); }
    for (int it = 0; it < 400; it++) {
        float fx[MAXA] = {0}, fy[MAXA] = {0};
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            float dx = m->at[i].x - m->at[j].x, dy = m->at[i].y - m->at[j].y, d2 = dx * dx + dy * dy + 0.01f, d = msqrt(d2), f = 2600.0f / d2;
            fx[i] += f * dx / d; fy[i] += f * dy / d; fx[j] -= f * dx / d; fy[j] -= f * dy / d;
        }
        for (int k = 0; k < m->nb; k++) {
            int a = m->bd[k].a, b = m->bd[k].b; float dx = m->at[b].x - m->at[a].x, dy = m->at[b].y - m->at[a].y, d = msqrt(dx * dx + dy * dy + 0.01f), f = 0.35f * (d - 46.0f);
            fx[a] += f * dx / d; fy[a] += f * dy / d; fx[b] -= f * dx / d; fy[b] -= f * dy / d;
        }
        for (int i = 0; i < n; i++) { float f = msqrt(fx[i] * fx[i] + fy[i] * fy[i]); float lim = 6.0f; if (f > lim) { fx[i] *= lim / f; fy[i] *= lim / f; } m->at[i].x += fx[i] * 0.6f; m->at[i].y += fy[i] * 0.6f; }
    }
    float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
    for (int i = 0; i < n; i++) { if (m->at[i].x < x0) x0 = m->at[i].x; if (m->at[i].x > x1) x1 = m->at[i].x; if (m->at[i].y < y0) y0 = m->at[i].y; if (m->at[i].y > y1) y1 = m->at[i].y; }
    float sx = (x1 - x0) > 1 ? w / (x1 - x0) : 1, sy = (y1 - y0) > 1 ? h / (y1 - y0) : 1, s = sx < sy ? sx : sy; if (s > 1.4f) s = 1.4f;
    for (int i = 0; i < n; i++) { m->at[i].x = cx + (m->at[i].x - (x0 + x1) / 2) * s; m->at[i].y = cy + (m->at[i].y - (y0 + y1) / 2) * s; }
}

/* ---------- Gestion : labo, récompenses, virus ---------- */
static void med_init(void) {
    if (g.med.init) return;
    memset(&g.med, 0, sizeof g.med); g.med.init = 1; g.med.fund = 6000;
}
static int mol_cost(const Mol *m) { int c = 0; for (int i = 0; i < m->n; i++) c += ECOST[m->at[i].el]; return c; }
static char med_msg[200]; static int med_ok;
static void med_create_virus(const MRes *r) {
    Med *d = &g.med; int st = 1 + r->nheavy / 3 + (r->over ? 1 : 0) + (r->under > 2 ? 1 : 0); if (st > 5) st = 5;
    if (d->vir) { if (st > d->strength) d->strength = st; d->inf10 += 100; if (d->inf10 > 1000) d->inf10 = 1000; }
    else { d->vir = 1; d->strength = st; d->inf10 = 20 + 10 * st; d->vir_weeks = 0; d->ignore = 0; d->quarantine = 0; }
    scpy(d->vir_formula, r->formula, 24); d->pending = 1;
}
/* Synthèse : renvoie le verdict ; med_msg décrit le résultat. */
static int med_synth(const Mol *m) {
    Med *d = &g.med; MRes r; mol_eval(m, &r); int cost = mol_cost(m);
    med_ok = 0;
    if (r.verdict == V_EMPTY) { scpy(med_msg, "La paillasse est vide.", 200); return r.verdict; }
    if (r.verdict == V_DISC) { sf(med_msg, 200, "Synthèse impossible : %s.", r.why); return r.verdict; }
    if (d->fund < cost) { sf(med_msg, 200, "Budget du labo insuffisant (%d € nécessaires).", cost); return -1; }
    d->fund -= cost; d->synth++;
    if (r.verdict == V_KNOWN) {
        int k = r.known;
        if (d->known[k]) { sf(med_msg, 200, "%s (%s) : déjà au catalogue. Aucune prime.", MDB[k].name, r.formula); }
        else { int rew = 500 + 140 * r.nheavy; d->known[k] = 1; d->nknown++; d->fund += rew; d->rp += 1 + r.nheavy / 3; sf(med_msg, 200, "%s (%s) ajouté au catalogue : +%d € de subvention, +%d pt de recherche.", MDB[k].name, r.formula, rew, 1 + r.nheavy / 3); }
        med_ok = 1; return r.verdict;
    }
    if (r.verdict == V_NEW) {
        for (int i = 0; i < d->nnovel; i++) if (d->nov[i].h == r.h) { sf(med_msg, 200, "Tu as déjà inventé cette molécule (%s).", r.formula); med_ok = 1; return r.verdict; }
        int rew = 3000 + 900 * r.nheavy, rp = 3 + r.nheavy / 2;
        if (d->nnovel < NNOVEL) { scpy(d->nov[d->nnovel].formula, r.formula, 24); d->nov[d->nnovel].h = r.h; d->nov[d->nnovel].atoms = r.nat; d->nnovel++; }
        d->discoveries++; d->fund += rew; d->rp += rp; ADJ(g.prestige, 0.4f);
        sf(med_msg, 200, "MOLÉCULE INÉDITE %s ! Brevet déposé : +%d € et +%d points de recherche.", r.formula, rew, rp); med_ok = 1; return r.verdict;
    }
    /* V_BAD : inexistante ET instable */
    d->fails++; med_create_virus(&r);
    sf(med_msg, 200, "CATASTROPHE : la structure %s est instable (%s). Un virus s'échappe du labo !", r.formula, r.why); return r.verdict;
}

/* ---------- Épidémie : tick hebdomadaire ---------- */
static void med_week(void) {
    Med *d = &g.med; if (!d->init || !d->vir) return;
    d->vir_weeks++;
    int gr = 15 + 10 * d->strength;                        /* dixièmes de % par semaine */
    if (d->ignore) gr = gr * 12 / 10;
    if (d->quarantine > 0) { gr = gr / 2; d->quarantine--; }
    int before = d->inf10; d->inf10 += gr; if (d->inf10 > 1000) d->inf10 = 1000;
    ADJ(g.health, -(float)d->inf10 / 250.0f); ADJ(g.mental, -(float)d->inf10 / 180.0f); ADJ(g.fame, -(float)d->inf10 / 900.0f);
    { i64 c = (i64)d->inf10 * 40; g.cash -= c; g.w_out += c; }
    if (before < 250 && d->inf10 >= 250) msg(RED "☣ Les premiers zombies sont signalés : 25 %% du monde est contaminé." RST);
    if (before < 500 && d->inf10 >= 500) msg(RED "☣ Un humain sur deux est infecté. Les cinémas ferment." RST);
    if (before < 750 && d->inf10 >= 750) msg(RED "☣ Les zombies sont partout. Il est presque trop tard." RST);
    if (d->inf10 >= 1000) { g.over = 4; msg(RED "☣ Le monde est tombé : tout le monde est un zombie." RST); }
}
static void med_level_result(int win) {
    Med *d = &g.med; d->fought++;
    if (win) {
        d->won++; d->inf10 -= 300 + 30 * (6 - d->strength); d->quarantine = 6; d->ignore = 0; d->fund += 2000; d->rp += 2; ADJ(g.prestige, 0.5f);
        if (d->inf10 <= 0) { d->inf10 = 0; d->vir = 0; d->eradicated++; d->strength = 0; d->quarantine = 0; }
    } else { d->lost++; d->inf10 += 150; if (d->inf10 >= 1000) { d->inf10 = 1000; g.over = 4; } }
}
static void med_ignore(void) { g.med.ignore = 1; g.med.pending = 0; }

/* =====================================================================================
 *   NIVEAU « ZOMBIES »  -  logique pure (le dessin est dans gui_med.inc)
 * ===================================================================================== */
#define LR 5
#define LC 9
#define CELLW 88
#define CELLH 88
#define NPL 6
#define NZT 5
#define MAXZ 80
#define MAXPR 96
#define MAXSUN 24
#define MAXSP 200
#define MAXFX 24

typedef struct { const char *name, *desc; int cost, hp, cd; } PDef;
static const PDef PD[NPL] = {
    {"Ramzy", "Tire des éclats de rire (20 dégâts, toutes les 1,4 s).", 100, 300, 4500},
    {"Ramzy Doré", "Producteur : crée 25 soleils toutes les 7 s.", 50, 300, 4500},
    {"Ramzy Vert", "Mur : encaisse les morsures (1 600 PV).", 50, 1600, 20000},
    {"Ramzy Glacé", "Tire des glaçons (20) qui ralentissent les zombies.", 175, 300, 6000},
    {"Ramzy Rouge", "Explose après 0,7 s : détruit tout dans un carré 3 x 3.", 150, 80, 32000},
    {"Ramzy Scintillant", "Étoiles perforantes (45 dégâts, touche 3 zombies).", 325, 300, 9000}};
typedef struct { const char *name; int hp, dps, cost; float speed; } ZDef;     /* vitesse en px/ms */
static const ZDef ZD[NZT] = {
    {"Zombie", 200, 100, 1, 0.0200f}, {"Zombie à cône", 560, 100, 2, 0.0200f}, {"Zombie sprinter", 190, 90, 2, 0.0400f},
    {"Zombie à seau", 1300, 100, 4, 0.0190f}, {"Zombie colosse", 2400, 170, 8, 0.0150f}};

typedef struct { int pl, hp, t, flash; } LCell;
typedef struct { int used, row, type, hp, slow, flash, anim, bite_remainder; float x; } LZ;
typedef struct { int used, row, kind, dmg, pierce, lasthit; float x; } LP;
typedef struct { int used, val, age, fall; float x, y, ty; } LSun;
typedef struct { int t, row, type; } LSp;
typedef struct { int age, kind; float x, y; } LFx;
typedef struct {
    int state;                 /* 0 en cours, 1 gagné, 2 perdu */
    int sun, sun_t, ms, dur, cd[NPL], nsp, spi, killed, total, diffpct, startsun, wavet[8], nwave;
    LCell c[LR][LC]; LZ z[MAXZ]; LP p[MAXPR]; LSun su[MAXSUN]; LFx fx[MAXFX]; LSp sp[MAXSP];
    int mow[LR]; float mowx[LR];
} Lvl;
static Lvl LVL;

static int zcost_unit(int t) { return ZD[t].cost; }
static void lvl_fx(Lvl *L, int kind, float x, float y) { for (int i = 0; i < MAXFX; i++) if (!L->fx[i].age) { L->fx[i].age = 1; L->fx[i].kind = kind; L->fx[i].x = x; L->fx[i].y = y; return; } }
/* diffpct : 100 = normal. Le niveau est aléatoire : vagues, types, lignes et horaires tirés au sort. */
static void lvl_start(Lvl *L, int diffpct, int startsun) {
    memset(L, 0, sizeof *L);
    for (int r = 0; r < LR; r++) for (int c = 0; c < LC; c++) L->c[r][c].pl = -1;
    L->diffpct = diffpct; L->sun = startsun; L->startsun = startsun; L->sun_t = 5000 + rnd(0, 3000);
    int nw = 5 + rnd(0, 2); L->nwave = nw + 1; L->dur = 135000 + nw * 9000 + rnd(0, 20000);
    int t0 = 26000 + rnd(0, 6000), nsp = 0;
    for (int w = 0; w <= nw; w++) {
        int fin = (w == nw);
        int tw = fin ? L->dur : t0 + w * (L->dur - t0) / (nw + 1) + rnd(-3000, 3000);
        L->wavet[w] = tw;
        float bud = (2.5f + 2.3f * (float)w) * (float)diffpct / 100.0f * (fin ? 2.6f : 1.0f) + (float)rnd(0, 2);
        int win = fin ? 9000 : (L->dur - t0) / (nw + 1) * 7 / 10, used = 0;
        while ((float)used < bud && nsp < MAXSP - 1) {
            int t, tries = 0;
            for (;;) { t = rnd(0, 100); t = (t < 52 || w < 1) ? 0 : t < 74 ? 1 : t < 86 ? 2 : t < 95 ? 3 : 4; if (t == 4 && w < 3) t = 3; if (t == 3 && w < 2) t = 1; if (t == 2 && w < 1) t = 0; if ((float)(used + ZD[t].cost) <= bud + 1.0f || ++tries > 4) break; }
            L->sp[nsp].t = tw + (fin ? rnd(-5000, 3500) : rnd(0, win)); L->sp[nsp].row = rnd(0, LR - 1); L->sp[nsp].type = t; used += ZD[t].cost; nsp++;
        }
    }
    for (int i = 1; i < nsp; i++) { LSp x = L->sp[i]; int j = i - 1; while (j >= 0 && L->sp[j].t > x.t) { L->sp[j + 1] = L->sp[j]; j--; } L->sp[j + 1] = x; }
    L->nsp = nsp; L->total = nsp;
}
static int lvl_place(Lvl *L, int type, int r, int c) {
    if (L->state || type < 0 || type >= NPL || r < 0 || r >= LR || c < 0 || c >= LC) return 0;
    LCell *k = &L->c[r][c];
    if (k->pl >= 0 || L->sun < PD[type].cost || L->cd[type] > 0) return 0;
    L->sun -= PD[type].cost; L->cd[type] = PD[type].cd; k->pl = type; k->hp = PD[type].hp; k->flash = 0;
    k->t = type == 1 ? 3500 : type == 4 ? 700 : 900; lvl_fx(L, 2, (float)(c * CELLW + CELLW / 2), (float)(r * CELLH + CELLH / 2)); return 1;
}
static int lvl_dig(Lvl *L, int r, int c) { if (L->state || r < 0 || r >= LR || c < 0 || c >= LC || L->c[r][c].pl < 0) return 0; L->c[r][c].pl = -1; return 1; }
static int lvl_click_sun(Lvl *L, float x, float y) {
    for (int i = MAXSUN - 1; i >= 0; i--) { LSun *s = &L->su[i]; if (s->used && (s->x - x) * (s->x - x) + (s->y - y) * (s->y - y) < 34.0f * 34.0f) { s->used = 0; L->sun += s->val; return 1; } }
    return 0;
}
static void lvl_sun(Lvl *L, float x, float y, float ty, int val, int fall) {
    for (int i = 0; i < MAXSUN; i++) if (!L->su[i].used) { LSun *s = &L->su[i]; s->used = 1; s->x = x; s->y = y; s->ty = ty; s->val = val; s->age = 0; s->fall = fall; return; }
}
static int lvl_zombie_ahead(const Lvl *L, int r, float x) { for (int i = 0; i < MAXZ; i++) if (L->z[i].used && L->z[i].row == r && L->z[i].x > x - 6.0f && L->z[i].x < LC * CELLW + 60) return 1; return 0; }
static void lvl_shoot(Lvl *L, int r, float x, int kind, int dmg, int pierce) {
    for (int i = 0; i < MAXPR; i++) if (!L->p[i].used) { LP *p = &L->p[i]; p->used = 1; p->row = r; p->x = x; p->kind = kind; p->dmg = dmg; p->pierce = pierce; p->lasthit = -1; return; }
}
static void lvl_hit(Lvl *L, LZ *z, int dmg) { z->hp -= dmg; z->flash = 90; }
static void lvl_kill_check(Lvl *L, LZ *z) { if (z->hp <= 0 && z->used) { z->used = 0; L->killed++; lvl_fx(L, 1, z->x, (float)(z->row * CELLH + CELLH / 2)); } }
static int lvl_alive(const Lvl *L) { int n = 0; for (int i = 0; i < MAXZ; i++) n += L->z[i].used; return n; }

static void lvl_step(Lvl *L, int dt) {
    if (L->state) return;
    L->ms += dt;
    for (int i = 0; i < NPL; i++) if (L->cd[i] > 0) L->cd[i] -= dt;
    for (int i = 0; i < MAXFX; i++) if (L->fx[i].age) { L->fx[i].age += dt; if (L->fx[i].age > 600) L->fx[i].age = 0; }
    /* apparition des zombies */
    while (L->spi < L->nsp && L->sp[L->spi].t <= L->ms) {
        for (int i = 0; i < MAXZ; i++) if (!L->z[i].used) { LZ *z = &L->z[i]; memset(z, 0, sizeof *z); z->used = 1; z->row = L->sp[L->spi].row; z->type = L->sp[L->spi].type; z->hp = ZD[z->type].hp; z->x = (float)(LC * CELLW + 30 + rnd(0, 40)); z->anim = rnd(0, 1000); break; }
        L->spi++;
    }
    /* soleil du ciel */
    L->sun_t -= dt;
    if (L->sun_t <= 0) { L->sun_t = 8500 + rnd(0, 2500); float x = (float)rnd(30, LC * CELLW - 30); lvl_sun(L, x, -30, (float)rnd(60, LR * CELLH - 50), 25, 1); }
    for (int i = 0; i < MAXSUN; i++) { LSun *s = &L->su[i]; if (!s->used) continue; if (s->fall && s->y < s->ty) { s->y += 0.05f * (float)dt; if (s->y >= s->ty) { s->y = s->ty; s->fall = 0; } } else { s->age += dt; if (s->age > 9000) s->used = 0; } }
    /* plantes */
    for (int r = 0; r < LR; r++) for (int c = 0; c < LC; c++) {
        LCell *k = &L->c[r][c]; if (k->pl < 0) continue;
        if (k->flash > 0) k->flash -= dt;
        k->t -= dt; if (k->t > 0) continue;
        float cx = (float)(c * CELLW + CELLW / 2);
        switch (k->pl) {
        case 0: if (lvl_zombie_ahead(L, r, cx)) { lvl_shoot(L, r, cx + 30, 0, 20, 1); k->t = 1400; } else k->t = 200; break;
        case 1: lvl_sun(L, cx + (float)rnd(-12, 12), (float)(r * CELLH + 30), (float)(r * CELLH + CELLH - 24), 25, 0); k->t = 7000; break;
        case 2: k->t = 1000; break;
        case 3: if (lvl_zombie_ahead(L, r, cx)) { lvl_shoot(L, r, cx + 30, 1, 20, 1); k->t = 1400; } else k->t = 200; break;
        case 4:
            for (int i = 0; i < MAXZ; i++) { LZ *z = &L->z[i]; if (!z->used) continue; float dx = z->x - cx; if (dx < 0) dx = -dx; int dr = z->row - r; if (dr < 0) dr = -dr; if (dx < CELLW * 1.6f && dr <= 1) { lvl_hit(L, z, 1800); lvl_kill_check(L, z); } }
            lvl_fx(L, 3, cx, (float)(r * CELLH + CELLH / 2)); k->pl = -1; break;
        case 5: if (lvl_zombie_ahead(L, r, cx)) { lvl_shoot(L, r, cx + 30, 2, 45, 3); k->t = 1050; } else k->t = 200; break;
        }
    }
    /* projectiles */
    for (int i = 0; i < MAXPR; i++) {
        LP *p = &L->p[i]; if (!p->used) continue;
        float nx = p->x + 0.36f * (float)dt;
        for (int j = 0; j < MAXZ && p->used; j++) {
            LZ *z = &L->z[j]; if (!z->used || z->row != p->row || j == p->lasthit) continue;
            if (z->x > p->x - 4 && z->x - 26 < nx) {
                lvl_hit(L, z, p->dmg); if (p->kind == 1) z->slow = 3500; p->lasthit = j; p->pierce--; lvl_kill_check(L, z);
                lvl_fx(L, 0, z->x - 20, (float)(z->row * CELLH + CELLH / 2 - 10)); if (p->pierce <= 0) p->used = 0;
            }
        }
        p->x = nx; if (p->x > LC * CELLW + 80) p->used = 0;
    }
    /* tondeuses */
    for (int r = 0; r < LR; r++) if (L->mow[r] == 1) {
        L->mowx[r] += 0.5f * (float)dt;
        for (int j = 0; j < MAXZ; j++) { LZ *z = &L->z[j]; if (z->used && z->row == r && z->x < L->mowx[r] + 40 && z->x > L->mowx[r] - 60) { z->hp = 0; lvl_kill_check(L, z); } }
        if (L->mowx[r] > LC * CELLW + 120) L->mow[r] = 2;
    }
    /* zombies */
    for (int i = 0; i < MAXZ; i++) {
        LZ *z = &L->z[i]; if (!z->used) continue;
        if (z->flash > 0) z->flash -= dt;
        z->anim += dt;
        int col = (int)((z->x - 26.0f) / CELLW); if (z->x - 26.0f < 0) col = -1;
        if (col >= 0 && col < LC && L->c[z->row][col].pl >= 0) {
            LCell *k = &L->c[z->row][col]; z->bite_remainder += ZD[z->type].dps * dt; k->hp -= z->bite_remainder / 1000; z->bite_remainder %= 1000; k->flash = 80;
            if (k->hp <= 0) k->pl = -1;
            continue;
        }
        float sp = ZD[z->type].speed; if (z->slow > 0) { z->slow -= dt; sp *= 0.5f; }
        z->x -= sp * (float)dt;
        if (z->x < -4) {
            if (L->mow[z->row] == 0) { L->mow[z->row] = 1; L->mowx[z->row] = -50; }
            else if (L->mow[z->row] == 2 || z->x < -70) { L->state = 2; return; }
        }
    }
    if (L->spi >= L->nsp && lvl_alive(L) == 0) L->state = 1;
}
