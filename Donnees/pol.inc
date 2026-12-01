/* pol.inc - système politique : partis réels, adhésion, programme présidentiel, campagne, élection.
 * AVERTISSEMENT : fan-game / parodie. Partis et personnalités sont cités à titre de personnages de jeu ;
 * poids électoraux, positions et résultats sont des ESTIMATIONS DE JEU simplifiées (aucune prédiction,
 * aucune prise de position, aucun propos prêté à qui que ce soit). Aucune affiliation réelle n'est suggérée. */

/* ---------- Petites fonctions maths (pas de libm : programme sans CRT) ---------- */
static float fab(float v) { return v < 0 ? -v : v; }
static float fclampf(float v, float a, float b) { return v < a ? a : v > b ? b : v; }
static float fexp(float x) {
    if (x < -18.0f) return 0.0f;
    if (x > 18.0f) x = 18.0f;
    int k = (int)(x * 1.4426950f + (x >= 0 ? 0.5f : -0.5f)); float r = x - (float)k * 0.6931472f;
    float p = 1.0f + r * (1.0f + r * (0.5f + r * (0.16666667f + r * (0.041666668f + r * 0.008333334f))));
    while (k > 0) { p *= 2.0f; k--; }
    while (k < 0) { p *= 0.5f; k++; }
    return p;
}
static float frnd(float a, float b) { return a + (b - a) * (float)(rnd32() % 10000u) / 10000.0f; }
static int iround(float v) { return (int)(v + (v >= 0 ? 0.5f : -0.5f)); }
static char dbf_[8][24]; static int dbi_;
static const char *dec(float v, int nd) { /* nombre décimal à la française : 12,3 */
    char *o = dbf_[dbi_++ & 7]; int neg = v < 0, mul = nd == 0 ? 1 : nd == 1 ? 10 : 100, n = 0;
    if (neg) v = -v;
    i64 iv = (i64)(v * (float)mul + 0.5f), ip = iv / mul, fp = iv % mul;
    if (neg && iv) o[n++] = '-';
    sf(o + n, 24 - n, "%ld", ip); n = slen(o);
    if (nd) { o[n++] = ','; sf(o + n, 24 - n, nd == 1 ? "%d" : "%02d", (int)fp); }
    return o;
}


/* ---------- Données : partis ---------- */
typedef struct { const char *name, *abbr, *lead[15]; int nlead; signed char ax[5]; float base; unsigned color; const char *tag; } PartyD;
/* axes : Économie (-2 redistribution … +2 libéral) · Sécurité/identité (-2 libertaire … +2 autoritaire)
 *        Écologie (-2 écologie forte … +2 productiviste) · Europe (-2 rupture … +2 fédéral) · Institutions (-2 refondation … +2 statu quo) */
static const PartyD PARTY[NPARTY] = {
    {"Lutte ouvrière", "LO", {"Nathalie Arthaud","Jean-Pierre Mercier","Claire Rocher","Jean-Marie Nomertin","Louise Fève","Éric Pecqueur","Josefa Torres","Michel Piot","Pascale Advenard","Kévin Gardeau","Renée Potchtovik","Guillaume Perchet","Isabelle Bonnet","Salah Keltoumi","Aurélie Jochaud"},15, {-2, -2, -1, -1, -2}, 0.7f, 0xD12A2Au, "Gauche radicale"},
    {"NPA-Révolutionnaires", "NPA-R", {"Selma Labib","Gaël Quirante","Armelle Pertus","Damien Scali","Juliette Coleou","Ken Armède","Clémence Boutarin","Pierre Fabre","Mina Khalil","Clément Soubise","Blandine Chauvel","Gaël Diaferia","Stéphanie Le Guen","Xavier Chiarelli","Raphaëlle Mizony"},15, {-2, -2, -2, -1, -2}, 0.4f, 0xB5173Cu, "Gauche radicale"},
    {"Parti communiste français", "PCF", {"Fabien Roussel","Ian Brossat","André Chassaigne","Hélène Bidard","Pierre Laurent","Éliane Assassi","Sébastien Jumel","Stéphane Peu","Elsa Faucillon","Léon Deffontaines","Sigrid Gérardin","Emmanuel Maurel","Samia Jaber","Fabien Gâche","Fatima Khallouk"},15, {-2, -1, -1, -1, -1}, 3.0f, 0xE0463Fu, "Gauche"},
    {"La France insoumise", "LFI", {"Jean-Luc Mélenchon","Manuel Bompard","Mathilde Panot","Manon Aubry","Younous Omarjee","Marina Mesure","Anthony Smith","Leïla Chaibi","Arash Saeidi","Rima Hassan","Damien Careme","Emma Fourreau","Aurélien Le Coq","Carine Sandon","Daniel Ibanez"},15, {-2, -1, -2, -1, -2}, 11.0f, 0xD6336Cu, "Gauche radicale"},
    {"Debout !", "Debout!", {"François Ruffin","Sophie Taillé-Polian","Juliette Polya-Somogyi","Isabelle Larée","Philippe Pascal","Rémy Seillier","Pierrick Colpin","Thibault Cusin","Christelle Caruana","Zélie Geneix","Maxime Dumargne","Vincent Burnand","Louisa Hareb","Damien Maudet","Barbara Pompili"},15, {-1, -1, -1, 0, -1}, 2.0f, 0xF08A24u, "Gauche"},
    {"Les Écologistes", "EELV", {"Marine Tondelier","Yannick Jadot","Marie Toussaint","David Cormand","Mélissa Camara","Mounir Satouri","Majdouline Sbai","Benoît Biteau","Caroline Roose","Abdoulaye Diarra","Priscillia Ludosky","Amine Kessaci","Flora Ghebali","Claude Gruffat","Stéphanie Dembak-dijoux"},15, {-1, -2, -2, 1, -1}, 4.0f, 0x3DBE6Eu, "Gauche écologiste"},
    {"Parti socialiste", "PS", {"François Hollande","Olivier Faure","Boris Vallaud","Johanna Rolland","Nicolas Mayer-Rossignol","Carole Delga","Patrick Kanner","Valérie Rabault","Laurence Rossignol","Philippe Brun","Nora Mebarek","Pierre Jouvet","Anne Hidalgo","Christophe Clergeau","Murielle Laurent"},15, {-1, -1, -1, 1, 0}, 8.0f, 0xEE6A8Au, "Gauche"},
    {"Renaissance", "RE", {"Gabriel Attal","Gérald Darmanin","Stéphane Séjourné","Élisabeth Borne","Sylvain Maillard","Aurore Bergé","Yaël Braun-Pivet","Roland Lescure","Olivia Grégoire","Pieyre-Alexandre Anglade","Valérie Hayer","Bernard Guetta","Marie-Pierre Vedrenne","Pascal Canfin","Nathalie Loiseau"},15, {1, 1, 0, 2, 1}, 9.0f, 0xF2B33Au, "Centre"},
    {"Horizons", "HOR", {"Édouard Philippe","Laurent Marcangeli","Christophe Béchu","Nathalie Delattre","Christian Estrosi","Agnès Firmin Le Bodo","Frédéric Valletoux","Louis Vogel","Philippe Pradal","Thomas Mesnier","Vincent Jeanbrun","Pierre-Yves Bournazel","Xavier Iacovelli","François Jolivet","Henri Alfandari"},15, {1, 1, 1, 1, 1}, 14.0f, 0x2D9CDBu, "Centre droit"},
    {"Les Républicains", "LR", {"Bruno Retailleau","Laurent Wauquiez","Xavier Bertrand","François-Xavier Bellamy","Céline Imart","Christophe Gomart","Isabelle Le Callennec","Rachida Dati","Nadine Morano","Brice Hortefeux","Valérie Pécresse","Nathalie Colin-oesterlé","Guilhem Carayon","Anne Sander","Geoffroy Didier"},15, {2, 2, 1, 1, 1}, 8.0f, 0x3B6FE0u, "Droite"},
    {"Nouvelle Énergie", "NE", {"David Lisnard","Geoffroy Boulard","Alexandra Borchio-Fontimp","Jean-Marc Délia","Christophe Ulivieri","Gilles Cima","Guillaume Guérin","Hervé Novelli","Grégory Dorte","Séréna Zouaghi","Jean-Christophe Gruvel","Florent Grau","Guillaume Rosenberg","Marie Pourreyron","Jean-Pierre Savarino"},15, {2, 2, 1, 1, 0}, 1.0f, 0x4AA3A2u, "Droite"},
    {"Debout la France", "DLF", {"Nicolas Dupont-Aignan","Cécile Bayle de Jessé","Lionel Mazurié","Nadine Nicolas","Gerbert Rambaud","Pierre-Jean Robinot","Véronique Rogez","Frédéric Guyard","Gaël Bourdeau","Steven Mafiodo","Yamina Amzal","Benjamin-Victor Boucher","Patrick Bucourt","Maël Camerlynck","Erick Damaisin"},15, {1, 2, 1, -2, -1}, 1.3f, 0x4D63B8u, "Droite souverainiste"},
    {"Les Patriotes", "PAT", {"Florian Philippot","Myriam Palomba","Jean-Frédéric Poisson","Valérie Laupies","Pierre-Yves Rougeyron","Marie De Blic","Marc Doyer","Brigitte Dujardin","Marc Bonnet","Ubah Waberi","Eric Richermoz","Élisabeth Durengue","Pierre Tixier","Corinne Bobard-de Miranda","Dominique Bourse-provence"},15, {0, 2, 1, -2, -1}, 1.0f, 0x6E7FA3u, "Souverainiste"},
    {"Union populaire républicaine", "UPR", {"François Asselineau","Séverine Rasson","Henri Roure","Eva Szustakiewicz","François-Xavier Grison","Nelly Paté","Nicolas Terver","Estelle Boniface","Gérard Garnier","Anne Limoge","Patrice Cali","Marie-Line Ruis","Florian Binet","Laurence Djerroud","Paul Remaud"},15, {0, 1, 0, -2, -1}, 0.6f, 0x8A8F99u, "Souverainiste"},
    {"Rassemblement national", "RN", {"Marine Le Pen","Jordan Bardella","Malika Sorel","Fabrice Leggeri","Mathilde Androuët","Jean-Paul Garraud","Mélanie Disdier","Matthieu Valet","Anne-Sophie Frigout","Thierry Mariani","Pascale Piera","Philippe Olivier","Marie-Luce Brasier-clain","Alexandre Varaut","Catherine Griset"},15, {0, 2, 2, -1, -1}, 33.0f, 0x2F4FA8u, "Droite nationale"},
    {"Reconquête", "REC", {"Éric Zemmour","Sarah Knafo","Gilbert Payet","Samuel Lafont","Thomas Culerrier","Hilaire Bouyé","Éléonore Lhéritier","Dominique Esposito","Tony Gomes","Philippe Chanzy","Philippe Cuignache","Rémy Longetti","James Bégué","Xavier Bourin","Isabelle Lamarque"},15, {1, 2, 2, -1, 0}, 4.0f, 0x9C7A3Cu, "Droite identitaire"},
    {"Candidature indépendante · Teddy Riner", "IND-R", {"Teddy Riner", 0, 0}, 1, {0, 0, 0, 0, 0}, 2.0f, 0xA47CE0u, "Indépendant (personnage de jeu)"},
    {"La France Humaniste", "LFH", {"Dominique de Villepin","Sylvain Arenal","Benoît Jimenez","Tom Féraud","Kader Dali","Aurèle Denis","Kira Bacar Adacolo","Alain Picasso","Florian Patry","Leïla Dagdad","Jean-Pierre Grand","Brigitte Girardin","Laurent Tessler","Hervé Mariton","Dominique Perben"},15, {0, 0, 0, 1, 0}, 1.0f, 0x4DBBAEu, "Parti du jeu"},
    {"Candidature indépendante · Sylvain Durif", "IND-D", {"Sylvain Durif", 0, 0}, 1, {0, 0, 0, 0, 0}, 0.1f, 0xA68862u, "Indépendant (personnage de jeu)"},
    {"Parti Pirate","PIR",{"Caroline Zorn","Pierre Beyssac","Marie-Jeanne Jouveau","François Tabuteau","Tarja Fauvet","Baptiste Teissier","Emilia Sinsoilliez","Sébastien Peugnet","Carole Santamaria","Lionel Vest","Anne Grieu","Vincent Sénétaire","Anna Sinsoilliez","Christophe Hugon","Maud Sicard"},15,{-1,-1,-1,1,-2},0.3f,0x965BC1,"Libertés numériques"},
    {"Équinoxe","EQ",{"Marine Cholley","Alexia de Montgolfier","Benjamin Lallemand","Myriam Tonelotto","Vincent Brémaud","Hélène Clément","Charles La Clavière","Anouk Briane","Gaspard Chameroy","Audrey Thiébaut Laffitte","Jacques Dehouck","Camille Blin-Oudard","Samir Bouziani","Julien Quevy","Fanny Mittou"},15,{0,0,-2,1,-1},0.3f,0x58AB99,"Écologie"},
    {"Parti radical de gauche","PRG",{"Guillaume Lacroix","Jean-Bernard Bros","Hadrien Laurent","Maryse Carrère","Franck Guéguéniat","Vincent Garel","Jean-François Auzal","Catherine Senand-Arramy","Patrick Molinoz","Frédéric Naud","Lydie Massard","Juliette Meadel","Philippe Meynier","Cécile Caillou-robert","Sven Franck"},15,{-1,0,0,1,0},0.4f,0xE6AE54,"Centre gauche"},
    {"Mouvement démocrate","MoDem",{"François Bayrou","Marc Fesneau","Maud Gatel","Geneviève Darrieussecq","Patrick Mignola","Sarah El Haïry","Jean-Noël Barrot","Laurence Farreng","Philippe Vigier","Jean-Louis Bourlanges","Bruno Fuchs","Jean-Paul Mattei","Erwan Balanant","Richard Ramos","Perrine Goulet"},15,{0,0,0,2,1},1.5f,0xF19434,"Centre"},
    {"Résistons !","RES",{"Jean Lassalle","Michel Guiral","Gérard Lenfant","Jérôme Piques","Sylvie Bonnemaison","Angélique Eymond","Baptiste Marquié","Antoine Da Cruz","Florian Barthe","Jean-Marie Daures","Franck Bonhomme","Jean-Noël Fleury","Sophie de Brosses","Julien Lassalle","Anne-Isabelle Brivary"},15,{0,0,0,-1,-1},0.7f,0xBD9851,"Territoires"},
    {"Place publique","PP",{"Raphaël Glucksmann","Aurore Lalucq","Yaniss Lassal","Sarah Pigeaud","Aurélien Rousseau","Jérôme Auslender","Sandrine Hernandez","Théa Fourdrinier","Elias Benouali","Thomas Pellerin-Carlin","Agnès Langevine","Victor Lachenait","Vanessa Cros","Bruno Marty","Marie-Laure Cuvelier"},15,{-1,-1,-1,1,0},4.0f,0xD85672,"Gauche pro-européenne"},
    {"Partitu di a Nazione Corsa","PNC",{"Pascal Zagnoli","Jean-Christophe Angelini","Saveriu Luciani","Léon Giacomoni","Pierre Poli","Mattea Casalta","Jeanne Stromboni","François Bernardi","Julia Tiberi","Jean-François Casalta","Pascal Carlotti","Joseph Pucci","Paul Miniconi","Anne Tomasi","Sinucellu Garoby"},15,{0,0,-1,0,-1},0.2f,0x67944A,"Autonomisme corse"}};
/* Trois candidats supplémentaires : indices stables (anciens = 0..15). */
#define PARTY_TEDDY 16
#define PARTY_VILLEPIN 17
#define PARTY_DURIF 18
/* Ordre de lecture commun aux cartes, à l’annuaire et à l’hémicycle. */
static const int party_order[NPARTY+1]={1,0,3,2,4,5,6,24,21,19,20,25,17,23,16,18,NPARTY,22,7,8,9,10,13,11,12,14,15};
static int party_joinable(int i) { return i >= 0 && i < NPARTY && i != PARTY_TEDDY && i != PARTY_DURIF; }

/* ---------- Données : programme (12 domaines x 5 positions, de -2 à +2) ---------- */
static const char *DOMN[NDOM] = {"Fiscalité", "Travail & retraites", "Pouvoir d'achat & social", "Santé", "Éducation", "Sécurité & justice",
    "Immigration", "Écologie & énergie", "Europe", "Défense & international", "Logement", "Institutions"};
static const char *const POPT[NDOM][5] = {
    {"Rétablir un ISF progressif incluant les actifs financiers", "Taxer les très grands patrimoines selon leur empreinte carbone", "Maintenir un impôt ciblé sur la fortune immobilière", "Exonérer les biens locatifs sous conditions", "Supprimer l’impôt sur la fortune immobilière"},
    {"Ouvrir le taux plein à 60 ans", "Ouvrir le taux plein à 62 ans", "Maintenir le départ à 64 ans", "Relever progressivement le départ à 65 ans", "Porter le départ à 67 ans pour financer les pensions"},
    {"Indexer tous les salaires sur les prix", "Indexer les minima de branche et relever le SMIC", "Déclencher une négociation salariale en cas d’inflation", "Défiscaliser les primes négociées en entreprise", "Réduire les cotisations sur les bas salaires produits en France"},
    {"Rembourser tous les soins prescrits à 100 % par la Sécu", "Étendre le remboursement intégral aux soins essentiels", "Plafonner le reste à charge selon les revenus", "Élargir le rôle des complémentaires", "Réserver la couverture complémentaire publique aux foyers modestes"},
    {"Plafonner toutes les classes à vingt élèves", "Dédoubler les classes des quartiers et territoires défavorisés", "Répartir les postes selon les effectifs locaux", "Laisser les directions répartir leur dotation", "Concentrer les classes réduites sur la lecture et le calcul"},
    {"Développer les peines de substitution avec suivi social", "Financer les services de probation", "Renforcer le suivi individuel après la sortie", "Rétablir des peines planchers pour les récidivistes", "Étendre les peines minimales aux violences contre les agents publics"},
    {"Accorder la nationalité dès la naissance sur le territoire", "Faciliter l’acquisition pour les jeunes scolarisés en France", "Garder l’acquisition à la majorité sous condition de résidence", "Exiger une demande expresse à la majorité", "Supprimer l’acquisition de la nationalité par le droit du sol"},
    {"Planifier publiquement l’arrêt des centrales fossiles", "Programmer une sortie des fossiles par la sobriété et les renouvelables", "Décarboner avec un mix nucléaire et renouvelable", "Privilégier le nucléaire pour remplacer les centrales à gaz", "Maintenir une réserve thermique nationale de sécurité"},
    {"Renégocier les traités pour lever les contraintes budgétaires", "Inscrire des droits sociaux contraignants dans les traités", "Renforcer les décisions communes au Parlement européen", "Rapatrier certaines compétences aux États", "Engager une sortie de l’Union européenne par l’article 50"},
    {"Donner la priorité à la médiation civile internationale", "Financer une initiative multilatérale de paix", "Mandater une conférence diplomatique sous l’égide de l’ONU", "Renforcer le réseau diplomatique français dans les zones de crise", "Subordonner les engagements extérieurs à un mandat national"},
    {"Plafonner les loyers dans toutes les zones tendues", "Étendre l’encadrement aux communes volontaires", "Expérimenter des plafonds locaux révisables", "Remplacer les plafonds par des avantages aux bailleurs conventionnés", "Lever les plafonds et simplifier les permis de construire"},
    {"Élire tous les députés à la proportionnelle intégrale", "Attribuer la majorité des sièges à la proportionnelle régionale", "Introduire une part de proportionnelle aux législatives", "Conserver les circonscriptions avec quelques sièges compensatoires", "Maintenir le scrutin majoritaire à deux tours"},
};
/* coût net annuel du programme en Md€ (positif = dépense, négatif = recette / économie) */
static const int PCOST[NDOM][5] = {{-35, -15, -3, 20, 45}, {35, 15, 0, -12, -28}, {40, 18, 4, -8, -22}, {30, 14, 2, -8, -20}, {20, 9, 1, -3, -8},
    {4, 8, 5, 12, 20}, {6, 2, 0, -2, -6}, {40, 22, 8, 5, -4}, {15, 6, 0, 3, 8}, {-15, -6, 0, 30, 45}, {20, 10, 0, 4, -3}, {0, 0, 0, -1, 0}};

/* ---------- Données : électorat (8 blocs) ---------- */
static const char *BN[NBLOC] = {"Jeunes urbains", "Employés & ouvriers", "Cadres & classes moyennes", "Retraités aisés", "Retraités modestes", "Indépendants & entrepreneurs", "Ruraux & périurbains", "Fonctionnaires"};
static const int BW[NBLOC] = {18, 22, 17, 10, 11, 8, 8, 6};
static const signed char BID[NBLOC][NDOM] = {
    {-1, -1, -1, -1, -1, 0, -1, -2, 1, 0, -2, -1}, {-1, -1, -2, -1, 0, 1, 1, 0, -1, 0, -1, -1}, {0, 0, 0, 0, 0, 0, 0, -1, 1, 1, 0, 0}, {1, 1, 1, 0, 0, 2, 1, 1, 1, 1, 1, 1},
    {0, -1, -1, -1, 0, 1, 1, 0, 0, 0, 0, 0}, {2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {0, 0, -1, -1, 0, 2, 2, 1, -1, 0, 0, -1}, {-1, -1, -1, -2, -2, 0, -1, -1, 0, 0, -1, 0}};
static const signed char BSAL[NBLOC][NDOM] = {
    {2, 2, 2, 1, 3, 1, 2, 3, 1, 1, 3, 1}, {2, 3, 3, 2, 1, 2, 2, 1, 1, 0, 2, 1}, {3, 2, 1, 2, 2, 2, 1, 2, 2, 1, 2, 1}, {3, 3, 1, 3, 0, 3, 2, 0, 1, 1, 1, 1},
    {2, 3, 3, 3, 0, 2, 1, 0, 0, 0, 0, 0}, {3, 3, 2, 1, 1, 2, 1, 1, 1, 0, 1, 1}, {2, 1, 2, 3, 1, 3, 3, 2, 2, 1, 1, 1}, {2, 2, 2, 3, 3, 1, 1, 2, 0, 0, 1, 1}};

/* ---------- Programme du joueur ---------- */
static int prog_pos(int d) { return g.pol.prog[d] - 3; }
static int prog_done(void) { int n = 0; for (int d = 0; d < NDOM; d++) n += g.pol.prog[d] != 0;for(int i=0;i<9;i++)n+=g.season.platform[i]!=0; return n; }
static const int platform_domain[9]={4,4,3,2,5,11,11,5,9};
static int prog_cost(void) { int s = 0; for (int d = 0; d < NDOM; d++) if (g.pol.prog[d]) s += PCOST[d][g.pol.prog[d] - 1]; for(int i=0;i<9;i++)if(g.season.platform[i])s+=PCOST[platform_domain[i]][g.season.platform[i]-1]; return s; }
static float prog_axis(int a) { /* axes du programme du joueur, -2..+2 */
    const Pol *p = &g.pol; float v = 0; int n = 0;
#define PP(d) ((float)(p->prog[d] ? p->prog[d] - 3 : 0))
    switch (a) {
    case 0: v = (PP(0) + PP(1) + PP(2) + PP(3) + PP(10)) / 5.0f; break;
    case 1: v = (PP(5) + PP(6)) / 2.0f; break;
    case 2: v = PP(7); break;
    case 3: v = PP(8); break;
    default: v = PP(11); break;
    }
#undef PP
    (void)n; return v;
}
static float prog_appeal(void) { /* adéquation du programme avec les attentes de l'électorat, 0..1 */
    float tot = 0;
    for (int b = 0; b < NBLOC; b++) {
        float num = 0, den = 0;
        for (int d = 0; d < NDOM; d++) { float s = (float)BSAL[b][d], pos = (float)(g.pol.prog[d] ? g.pol.prog[d] - 3 : 0); num += s * (1.0f - fab(pos - (float)BID[b][d]) / 4.0f); den += s; }
    for(int i=0;i<9;i++)if(g.season.platform[i]){int d=platform_domain[i];float w=BSAL[b][d];num+=w*(1-fab(g.season.platform[i]-3-BID[b][d])/4);den+=w;}
        tot += (float)BW[b] * (den > 0 ? num / den : 0.5f);
    }
    return tot / 100.0f;
}
static float bloc_appeal(int b) {
    float num = 0, den = 0;
    for (int d = 0; d < NDOM; d++) { float s = (float)BSAL[b][d], pos = (float)(g.pol.prog[d] ? g.pol.prog[d] - 3 : 0); num += s * (1.0f - fab(pos - (float)BID[b][d]) / 4.0f); den += s; }
    for(int i=0;i<9;i++)if(g.season.platform[i]){int d=platform_domain[i];float w=BSAL[b][d];num+=w*(1-fab(g.season.platform[i]-3-BID[b][d])/4);den+=w;}
    return den > 0 ? num / den : 0.5f;
}
static float prog_incoh(void) { /* incohérence économique / sécuritaire : 0 = programme cohérent */
    int mn = 9, mx = -9; static const int E[5] = {0, 1, 2, 3, 10};
    for (int i = 0; i < 5; i++) { int d = E[i]; if (!g.pol.prog[d]) continue; int v = prog_pos(d); if (v < mn) mn = v; if (v > mx) mx = v; }
    float inc = mx >= mn ? (float)(mx - mn) - 2.0f : 0; if (inc < 0) inc = 0;
    if (g.pol.prog[5] && g.pol.prog[6]) { float s = (float)(fab((float)(prog_pos(5) - prog_pos(6)))) - 2.0f; if (s > 0) inc += s; }
    return inc;
}
static float prog_cost_pen(void) { float c = (float)prog_cost(); return c > 70 ? fclampf((c - 70) / 18.0f, 0, 5) : 0; }

/* ---------- Retraite des figures de parti ---------- */
/* années de naissance approximatives (valeurs de jeu) ; la retraite politique est tirée au hasard entre 66 et 80 ans */
static const short LBY[NPARTY][3] = {{1970, 0, 0}, {1981, 0, 0}, {1969, 1980, 0}, {1951, 1972, 1989}, {1975, 0, 0}, {1986, 1967, 0}, {1979, 1968, 0}, {1989, 1982, 0},
    {1970, 0, 0}, {1960, 1975, 1965}, {1969, 0, 0}, {1961, 0, 0}, {1981, 0, 0}, {1958, 0, 0}, {1968, 1995, 0}, {1958, 1993, 0}, {1989, 0, 0}, {1953, 0, 0}, {1979, 0, 0}};
static const char *SUCC[] = {"Camille Rousseau", "Hélène Marchand", "Thomas Vidal", "Sophie Lemaire", "Karim Haddad", "Julien Perrin", "Léa Fontaine", "Mathieu Garnier",
    "Nadia Benali", "Antoine Roche", "Claire Dubreuil", "Samuel Lefèvre", "Inès Moreau", "Olivier Brun", "Aurélie Charpentier", "Yann Le Goff", "Mélanie Cassard",
    "Hugo Delorme", "Séverine Aubry", "Pascal Mercier"};   /* successeurs fictifs */
#define NSUCC ((int)(sizeof SUCC / sizeof SUCC[0]))
static const char *const initial_ticket[NPARTY]={
    "Nathalie Arthaud","Selma Labib","Fabien Roussel","Jean-Luc Mélenchon",0,"Marine Tondelier",
    0,"Gabriel Attal","Édouard Philippe","Bruno Retailleau","David Lisnard",
    "Nicolas Dupont-Aignan","Florian Philippot","François Asselineau","Marine Le Pen","Éric Zemmour",
    "Teddy Riner","Dominique de Villepin","Sylvain Durif",0,"Antoine Mikolajczak",0,0,"Jean Lassalle","Raphaël Glucksmann",0
};

#include "political_births.inc"
static int party_size(int i){return party_joinable(i)?15+(initial_ticket[i]!=0):1;}
static const char *original_member(int i,int slot){return slot==15?additional_member[i]:PARTY[i].lead[slot];}
typedef struct {int age,generation,entered,estimated;} PoliticalMember;
static PoliticalMember member_on(int i,int slot,int year,int md){
    int birth=member_birth[i][slot],estimated=!birth || birth%10000==0;
    if(birth && birth%10000==0)birth+=101;
    if(!birth)birth=(1970+(i*17+slot*7)%29)*10000+101;
    int by=birth/10000,birthday=birth%10000;
    PoliticalMember m={year-by-(md<birthday),0,0,estimated};
    if(m.age<70)return m;
    int departure=(by+70)*10000+birthday;
    /* Les candidatures du scénario initial vont jusqu'au dernier tour. */
    if(initial_ticket[i] && seq(initial_ticket[i],original_member(i,slot)) && departure<20270426)departure=20270426;
    if(year*10000+md<departure)return m;
    if(departure<20261116)departure=20261116;
    int generation=0;
    do{
        generation++;int start_age=28+(i*11+slot*7+generation*3)%17;
        m.entered=departure;m.generation=generation;m.estimated=0;
        by=departure/10000-start_age;birthday=departure%10000;
        m.age=year-by-(md<birthday);departure=(by+70)*10000+birthday;
    }while(m.age>=70);
    return m;
}
static int current_md(void){int y,m,d;date_of(g.day,&y,&m,&d);return (m+1)*100+d;}
static const char *lead_at(int i,int k,int year){
    if(i<0 || i>=NPARTY)return "Indépendant";
    if(k<0 || k>=party_size(i))k=0;
    PoliticalMember member=member_on(i,k,year,year==cur_year()?current_md():411);
    if(!member.generation)return original_member(i,k);
    static char buf[32][64];static unsigned cursor;
    unsigned serial=i*16+k+416*(member.generation-1);
    char *name=buf[cursor++%32];sf(name,64,"%s %s",YFIRST[serial%NYF],YLAST[(serial/NYF+serial*7)%(sizeof YLAST/sizeof YLAST[0])]);return name;
}
static int senior_slot(int i,int year){
    int best=0,joined=2147483647;
    for(int k=0;k<party_size(i);k++){int entry=member_on(i,k,year,year==cur_year()?current_md():411).entered;
        if(entry<joined){best=k;joined=entry;}}
    return best;
}
static void pol_init_leaders(void){}
static int pick_leader(int i,int year){return senior_slot(i,year);}
static void pol_year(int y){(void)y;} /* Les départs sont vérifiés chaque semaine, à la date anniversaire. */
static int dictator_pending,dictator_cycle_pending;
static int presidential_cheat(void){
    if(g.pol.stage!=ST_CAMP)return 0;
    dictator_pending=1;
    return 1;
}
/* ---------- Partis & candidats ---------- */
static int opening_campaign(void){return !g.pol.cyc && !g.season.ballot_day;}
static int ticket_party(int i){return i>=0 && i<NPARTY && g.season.rebel_slot==i+1 ? g.season.rebel_party-1:i;}
static const char *lead_name(int i,int k){
    return lead_at(i,k,cur_year());
}
static const char *party_head(int i){
    if(i==24 && !member_on(i,0,cur_year(),current_md()).generation && !member_on(i,1,cur_year(),current_md()).generation)return "R. Glucksmann et A. Lalucq";
    if(i==1 || i==19)return "Direction collective";
    int slot=(i==3 || i==6 || i==14 || i==20)?1:i==17?2:0;
    if(member_on(i,slot,cur_year(),current_md()).generation)slot=senior_slot(i,cur_year());
    return lead_name(i,slot);
}
static const char *cand_name(int i) {
    if (i == NPARTY) return "Ramzy";
    if(g.season.rebel_slot==i+1)return g.season.rebel_name;
    if(g.season.nominee[i][0])return g.season.nominee[i];
    if(opening_campaign())return initial_ticket[i]?initial_ticket[i]:"Aucune candidature";
    int year,m,d;date_of(g.season.declaration[i],&year,&m,&d);return lead_at(i,g.pol.cand[i],g.season.declaration[i]?year:cur_year());
}
/* dérive des sondages : large amplitude, pour qu'un petit candidat puisse exploser (ou un favori s'effondrer) */
static float drift_clamp(int i, float v) { float b = g.pol.base[i]; return fclampf(v, -b * 0.92f, 26.0f + b * 0.4f); }
static float stature(void) { return g.fame * 0.45f + g.prestige * 0.20f + g.pol.infl * 0.35f; }
/* Notoriété 0..100 -> 0..8 points bruts au premier tour :
   le calcul des sondages normalise ensuite par rapport aux adversaires. */
static float fame_electoral_bonus(void) { return fclampf(g.fame, 0, 100) * 0.08f; }
static int pol_rank(void) { float v = g.pol.infl; return v < 15 ? 0 : v < 35 ? 1 : v < 60 ? 2 : 3; }
static const char *RANKN[4] = {"Militant", "Cadre local", "Cadre national", "Dirigeant"};
static int elec_year(int c) { int y,m,d;if(g.season.ballot_day){date_of(g.season.ballot_day,&y,&m,&d);return y+5*(c-g.season.ballot_cycle);}return 2027+5*c; }
static int elec_d1(int c) { if(g.season.ballot_day)return g.season.ballot_day+day_of(elec_year(c),3,11)-day_of(elec_year(g.season.ballot_cycle),3,11);return day_of(elec_year(c),3,11); }
static int spons_deadline(int c) { return elec_d1(c) - 38; }
static int is_cand(void) { return g.pol.stage >= ST_SPONS && g.pol.stage <= ST_BETWEEN; }
static const char *pn_msg_; static int pn_ok_; static char pn_buf_[200];
static int pn(int ok, const char *f, ...) { va_list ap; va_start(ap, f); vsf(pn_buf_, (int)sizeof pn_buf_, f, ap); va_end(ap); pn_msg_ = pn_buf_; pn_ok_ = ok; return ok; }

static const float reference_poll[NPARTY]={1,0,1,18,0,1,0,4,9,4,11,1,0,0,31,3,4,1,0,0,0,0,0,0,11,0};
static int primary_camp(int i){
    static const int camp[NPARTY]={-2,-2,0,0,0,0,0,1,1,2,2,2,-2,2,-2,-2,-1,1,-1,0,0,0,1,1,0,1};
    return party_joinable(i)?camp[i]:-1;
}
static int declared_ticket(int i);
static void invite_primary(int host){
    Season *s=&g.season;s->members=0;s->primary_host=host;

    int camp=primary_camp(host);if(camp<0)return;
    float pressure=0;
    for(int j=0;j<NPARTY;j++)if(primary_camp(j)==-2 && g.pol.poll[j]>pressure)pressure=g.pol.poll[j];
    for(int i=0;i<NPARTY;i++){
        if(!declared_ticket(i) || primary_camp(i)!=primary_camp(host))continue;
        int better=0;for(int j=0;j<=NPARTY;j++)if(g.pol.poll[j]>g.pol.poll[i])better++;
        if(g.pol.poll[i]>0 && better<3){
            if(chance(1)){s->members=0;s->camps[camp]=0;msg(YEL "%s obtient l’annulation de la primaire." RST,s->nominee[i]);return;}
            if(!chance(10)){msg(YEL "%s refuse la primaire et appelle au rassemblement." RST,s->nominee[i]);continue;}
        }else if(!chance((int)fclampf(50+pressure,50,95)))continue;
        s->members|=1<<i;
        if(!s->nominee[i][0])scpy(s->nominee[i],lead_at(i,0,cur_year()),64);
    }
    if(!(s->members&(s->members-1)))s->members=0;
    s->camps[camp]=s->members;s->camp_host[camp]=host;
}
static void primary_2027(void){
    Season *s=&g.season;
    if(s->confirmed_primaries==2027 || s->primary_day)return;
    int mask=(1<<7)|(1<<9)|(1<<10);
    if(chance(10))mask|=1<<8;
    if(chance(40))mask|=1<<15;
    s->camps[0]=s->camps[1]=0;s->members=s->camps[2]=mask;
    s->primary_host=s->camp_host[2]=9;s->confirmed_primaries=2027;
    if(s->primary_join>0 && !(mask&(1<<(s->primary_join-1))))s->primary_join=s->primary_debate=0;
}
static void propose_primary(int host){
    if(opening_campaign()){primary_2027();return;}
    int camp=primary_camp(host);if(camp<0)return;
    g.season.members=g.season.camps[camp];g.season.primary_host=g.season.camp_host[camp];
}
static void prepare_tickets(void){
    Season *s=&g.season;Pol *p=&g.pol;
    i64 key=1+(i64)elec_d1(p->cyc);
    if(s->ticket_key==key)return;
    int first=opening_campaign(), prior=s->ticket_key!=0;
    memset(s->primary_result,0,sizeof s->primary_result);s->ticket_key=key;s->members=0;s->primary_winner=s->primary_join=s->primary_debate=0;
    s->confirmed_primaries=0;s->primary_day=0;s->rebel_party=s->rebel_slot=0;s->rebel_draw=chance(10);
    s->debate_ms=s->debate_turn=s->debate_answer=0;memset(s->debate_points,0,sizeof s->debate_points);
    for(int i=0;i<NPARTY;i++){
        if(first){if(initial_ticket[i])scpy(s->nominee[i],initial_ticket[i],64);else s->nominee[i][0]=0;continue;}
        if(!party_joinable(i)){scpy(s->nominee[i],lead_at(i,0,elec_year(p->cyc)),64);continue;}
        int incumbent=prior && s->nominee[i][0] && seq(s->nominee[i],s->incumbent_name);
        int keep=incumbent?(s->incumbent_terms<2 && chance(80)):chance(85);
        int active=0;for(int k=0;k<party_size(i);k++)if(seq(s->nominee[i],lead_at(i,k,elec_year(p->cyc))))active=1;
        if(!active || !keep){
            int j=rnd(0,party_size(i)-1);const char *name=lead_at(i,j,elec_year(p->cyc));
            if(seq(name,s->nominee[i]))name=lead_at(i,(j+1)%party_size(i),elec_year(p->cyc));
            scpy(s->nominee[i],name,64);
        }
    }
    int host=p->party1 && party_joinable(p->party1-1)?p->party1-1:rnd(0,NPARTY-1);
    if(primary_camp(host)<0)host=6;
    memset(s->camp_win,0,sizeof s->camp_win);s->retired_tickets=0;
    memset(s->camps,0,sizeof s->camps);s->camp_host[0]=6;s->camp_host[1]=22;s->camp_host[2]=9;
    for(int i=0;i<NPARTY;i++){
        int c=primary_camp(i);if(c<0)continue;s->camps[c]|=1<<i;
    }
    propose_primary(host);
    s->primary_end=spons_deadline(p->cyc)-7;
    if(!prior && g.day>=s->primary_end)s->members=0;
}
static void ensure_cycle(void) { /* prépare les adversaires du cycle présidentiel en cours */
    prepare_tickets(); Pol *p = &g.pol; if (p->cand[0] >= 0 && p->hist_n >= 0 && p->base[0] > 0.0f) {
        if(!g.season.declaration[0])for(int i=0;i<NPARTY;i++){
            if(!p->cyc && !p->r1_done){p->base[i]=reference_poll[i];if(i==14)p->cand[i]=0;}
            g.season.declaration[i]=g.season.ballot_day && p->cyc==g.season.ballot_cycle ?
                g.season.ballot_day-rnd(68,100) : elec_d1(p->cyc)-rnd(68,365);
            g.season.signatures[i]=rnd(200,800)+(int)p->base[i]*42;
            if(p->r1_done && p->r1[i]>0)g.season.signatures[i]+=500;
        }
        return;
    }
    float tot = 0;
    if (p->cyc == 0 && !p->lepen) p->lepen = chance(50) ? 1 : 2;
    for (int i = 0; i < NPARTY; i++) {
        float b = PARTY[i].base;
        if (p->cyc > 0) b *= 0.55f + (float)rnd(0, 95) / 100.0f;
        p->base[i] = b; tot += b;
        p->cand[i] = (p->cyc == 0) ? 0 : pick_leader(i, elec_year(p->cyc));
        p->drift[i] = 0;
    }
    if (p->cyc == 0) p->cand[14] = p->lepen == 2 ? 1 : 0;
    /* Les trois nouvelles têtes sont créditées respectivement de 2 %, 1 % et 0,1 %.
       On redistribue les 96,9 % restants entre les 16 listes historiques. */
    if(!p->cyc){

        for(int i=0;i<NPARTY;i++)p->base[i]=reference_poll[i];
        p->cand[14]=0;
    }
    g.season.endorsements=g.season.clear_notice=0;
    for(int i=0;i<NPARTY;i++){
        g.season.declaration[i]=g.season.ballot_day && p->cyc==g.season.ballot_cycle ?
                g.season.ballot_day-rnd(68,100) : elec_d1(p->cyc)-rnd(68,365);
        g.season.signatures[i]=rnd(190,800)+(int)p->base[i]*42;
    }
    p->stage = ST_IDLE; p->investi = 0; p->dparty1 = 0; p->spons = 0; p->tried_inv = 0; p->momentum = 0;
    p->r1_done = p->r2_done = 0; p->debate_done = 0; p->debate_bonus = 0; p->spons_tour = 0;
    p->cfund = p->cspent = p->cdebt = 0; p->incumbent = 0; p->deb_n = p->deb_mask = p->deb_wins = 0; p->deb_r1 = 0; p->buzzp = 0;
    for (int i = 0; i < NPARTY; i++) { p->rallied[i] = p->ralltry[i] = 0; p->poll[i] = p->r1[i] = 0; }
    p->poll[NPARTY] = p->r1[NPARTY] = 0;
}

/* ---------- Vote ---------- */
static void axes_of(int i, float *o) {
    if (i == NPARTY) { for (int a = 0; a < 5; a++) o[a] = prog_axis(a); }
    else for (int a = 0; a < 5; a++) o[a] = (float)PARTY[ticket_party(i)].ax[a];
}
static float dist2(int i, int j) { float a[5], b[5], s = 0; axes_of(i, a); axes_of(j, b); for (int k = 0; k < 5; k++) s += (a[k] - b[k]) * (a[k] - b[k]); return s / 5.0f; }
static float extremity(int i) { float a[5], s = 0; axes_of(i, a); for (int k = 0; k < 5; k++) s += fab(a[k]); return s / 5.0f; }

static float player_raw(void) { /* score brut du joueur au premier tour (points de pourcentage avant normalisation) */
    Pol *p = &g.pol; float inherit = 0, raw;
    int pi = p->investi == 1 ? p->party1 - 1 : p->investi == 2 ? p->dparty1 - 1 : -1;
    if (pi >= 0) inherit = p->base[pi] * (p->investi == 1 ? 0.78f : 0.10f);
    float P = prog_appeal();
    if (p->incumbent) {
        raw = 9.0f + (g.pres.pop - 25.0f) * 0.55f + inherit * 0.4f + (P - 0.55f) * 9.0f + p->momentum * 0.08f + (float)(g.pres.kept - g.pres.broken) * 0.25f;
    } else {
        raw = inherit + (stature() - 35.0f) * 0.075f + (P - 0.55f) * 16.0f + p->momentum * 0.10f - 1.0f;
        if (pi < 0 || p->investi == 2) raw += (g.fame - 50.0f) * 0.04f;
    }
    raw += fame_electoral_bonus();
    raw -= prog_cost_pen() + prog_incoh() * 1.1f;
    raw += p->deb_r1;   /* effet des débats télévisés du premier tour */
    raw += (float)p->buzzp / 100.0f;   /* scandales, bad buzz, coups d'éclat */
    return fclampf(raw, 0.3f, 42.0f);
}
static int declared_ticket(int i){
    Season *s=&g.season;
    if(s->rebel_slot==i+1)return 1;
    if(s->retired_tickets&(1<<i))return 0;
    for(int c=0;c<3;c++)if(s->camp_win[c]==i+1)return 1;
    if(s->primary_winner && (s->members&(1<<i)))return s->primary_winner==i+1;
    return opening_campaign()?initial_ticket[i]!=0:g.day>=s->declaration[i];
}
static void compute_poll(float *out, float noise) { /* parts du 1er tour (%), noise = amplitude du bruit */
    Pol *p = &g.pol; float raw[NPARTY + 1], tot = 0, pr = 0;
    int pi = p->investi == 1 ? p->party1 - 1 : -1;
    if (is_cand()) pr = player_raw();
    for (int i = 0; i < NPARTY; i++) {
        raw[i] = p->base[i] + p->drift[i] + g.gerard.polling[i] + (noise > 0 ? frnd(-noise, noise) : 0);
        if (raw[i] < 0.2f) raw[i] = 0.2f;
        if(g.season.endorsements==i+1)raw[i]+=1+g.fame*.025f;
        if(!declared_ticket(i) || i==pi || (g.day>=spons_deadline(p->cyc) && g.season.signatures[i]<500))raw[i]=0;
        
    }
    if(g.season.rebel_slot){
        int slot=g.season.rebel_slot-1,party=g.season.rebel_party-1;
        float share=raw[party]*.18f;
        if(g.day<spons_deadline(p->cyc) || g.season.signatures[slot]>=500){raw[slot]=share;raw[party]-=share;}
    }
    if (is_cand()) {
        float k = fclampf(pr / 20.0f, 0, 1.2f);
        for (int i = 0; i < NPARTY; i++) if (raw[i] > 0) raw[i] *= 1.0f - 0.30f * fexp(-dist2(i, NPARTY) * 0.35f) * k;
    }
    raw[NPARTY] = pr + (is_cand() && noise > 0 ? frnd(-noise, noise) : 0);
    if (raw[NPARTY] < 0 || !is_cand()) raw[NPARTY] = 0;
    for (int i = 0; i <= NPARTY; i++) tot += raw[i];
    for (int i = 0; i <= NPARTY; i++) out[i] = tot > 0 ? raw[i] * 100.0f / tot : 0;
    if(g.season.primary_day && g.day>=g.season.primary_day){
        float retain=fclampf(1-(g.day-g.season.primary_day)/75.0f,0,1);float target[3]={0};
        float reserved=0,free_raw=100;int fixed=0;
        for(int c=0;c<3;c++)if(g.season.camp_win[c]){
            int win=g.season.camp_win[c]-1;free_raw-=out[win];target[c]=out[win]+retain*(g.season.camp_share[c]-out[win]);reserved+=target[c];fixed|=1<<win;
        }
        if(free_raw>.001f)for(int i=0;i<=NPARTY;i++)if(!(fixed&(1<<i)))out[i]*=(100-reserved)/free_raw;
        for(int c=0;c<3;c++)if(g.season.camp_win[c])out[g.season.camp_win[c]-1]=target[c];
    }
}
static void refresh_polls(void) { compute_poll(g.pol.poll, 1.8f); }
static void top2(const float *s, int *a, int *b) {
    *a = *b = -1;
    for (int i = 0; i <= NPARTY; i++) if (s[i] > 0 && (*a < 0 || s[i] > s[*a])) *a = i;
    for (int i = 0; i <= NPARTY; i++) if (i != *a && s[i] > 0 && (*b < 0 || s[i] > s[*b])) *b = i;
}
static float round2(int a, int b, const float *s1, int final_) { /* score (%) de a au second tour */
    Pol *p = &g.pol; float fa = s1[a], fb = s1[b];
    for (int e = 0; e <= NPARTY; e++) {
        if (e == a || e == b || s1[e] <= 0) continue;
        float wa = fexp(-1.1f * dist2(e, a)) * (1.0f - 0.05f * extremity(a)), wb = fexp(-1.1f * dist2(e, b)) * (1.0f - 0.05f * extremity(b));
        if (e < NPARTY && p->rallied[e]) { if (a == NPARTY) wa *= 3.0f; else if (b == NPARTY) wb *= 3.0f; }
        { float dm = dist2(e, a) < dist2(e, b) ? dist2(e, a) : dist2(e, b), ab = 0.15f + 0.15f * fclampf(dm / 2.5f, 0, 1), tr = s1[e] * (1.0f - ab); fa += tr * wa / (wa + wb + 0.0001f); fb += tr * wb / (wa + wb + 0.0001f); }
    }
    float r = fa * 100.0f / (fa + fb + 0.0001f);
    if (final_) {
        if (a == NPARTY) r += p->debate_bonus + (p->momentum - 40.0f) * 0.02f;
        if (b == NPARTY) r -= p->debate_bonus + (p->momentum - 40.0f) * 0.02f;
        r += frnd(-4.0f, 4.0f);
    }
    return fclampf(r, 3.0f, 97.0f);
}

/* ---------- Adhésion & activité de parti ---------- */
static int pol_join(int i) {
    if (!party_joinable(i)) return pn(0, "Ce personnage se présente comme candidat indépendant, sans parti à rejoindre.");
    Pol *p = &g.pol; if (p->party1) return pn(0, "Tu es déjà membre d'un parti.");
    if (g.cash < 120) return pn(0, "Fonds insuffisants pour la cotisation (120 €).");
    pay_p(-120, "Cotisation de parti"); p->party1 = i + 1; p->join_week = g.week; if (p->infl < 6) p->infl = 6 + g.fame * 0.08f;
    p->tried_inv = 0; ensure_cycle();
    if(primary_camp(i)>=0 && g.day<g.season.primary_end-30)propose_primary(i);
    return pn(1, "Tu as adhéré à %s. Ton champ « Politique » apparaît désormais dans tes statistiques.", PARTY[i].name);
}
static int pol_leave(void) {
    Pol *p = &g.pol; if (!p->party1) return pn(0, "Tu n'es membre d'aucun parti.");
    if (p->investi == 1 && is_cand()) { p->investi = 2; p->dparty1 = p->party1; ADJ(g.mental, -4); }
    p->party1 = 0; p->infl *= 0.6f; p->tried_inv = 0;
    return pn(1, "Tu as quitté ton parti.");
}
enum { PA_MILITER, PA_MEDIAS, PA_CONGRES, PA_DONS, NPA_ };
static const char *PAN[NPA_] = {"Militer sur le terrain", "Intervenir dans les médias", "Participer au congrès", "Faire un don au parti"};
static const char *PAD[NPA_] = {"1 point de charge · influence +", "1 point de charge · influence + · notoriété +", "1 point de charge · 500 € · influence ++", "5 000 € · influence +"};
static int pol_party_action(int k) {
    Pol *p = &g.pol;
    if (!p->party1) return pn(0, "Rejoins d'abord un parti.");
    if (k == PA_DONS) { if (g.cash < 5000) return pn(0, "Fonds insuffisants."); pay_p(-5000, "Don à ton parti"); p->infl = fclampf(p->infl + 1.2f, 0, 100); return pn(1, "Don de 5 000 € : tes camarades apprécient (+1 politique)."); }
    if (p->acts >= 3) return pn(0, "Tu as déjà donné trois créneaux à la politique cette semaine.");
    if (k == PA_CONGRES) { if (g.cash < 500) return pn(0, "Fonds insuffisants."); pay_p(-500, "Congrès du parti"); }
    p->acts++; p->hours++;
    switch (k) {
    case PA_MILITER: p->infl = fclampf(p->infl + 1.3f + (float)rnd(0, 6) / 10.0f, 0, 100); ADJ(g.mental, -0.3f); return pn(1, "Journée de terrain : tracts, réunions publiques (+politique).");
    case PA_MEDIAS: p->infl = fclampf(p->infl + 0.9f, 0, 100); ADJ(g.fame, 0.2f);
        if (chance(15)) { ADJ(g.fame, -0.8f); ADJ(g.mental, -1.5f); return pn(1, "Passage télé mitigé : la presse n'a retenu qu'une phrase."); }
        return pn(1, "Bon passage dans les médias : ta voix porte (+politique, notoriété).");
    default: p->infl = fclampf(p->infl + 2.2f, 0, 100); ADJ(g.mental, 0.5f); return pn(1, "Le congrès te donne de la visibilité chez les cadres du parti (+politique).");
    }
}

/* ---------- Programme ---------- */
static void pol_set_prog(int d, int pos) { if (d >= 0 && d < NDOM && pos >= -2 && pos <= 2) g.pol.prog[d] = pos + 3; }

/* ---------- Candidature ---------- */
static int pol_load(void) { return g.pol.hours + ((g.pol.stage >= ST_SPONS && g.pol.stage <= ST_BETWEEN) ? 2 : 0); }
static int pol_window(void) { return g.pol.stage == ST_IDLE && g.day >= elec_d1(g.pol.cyc) - 365 && g.day <= spons_deadline(g.pol.cyc)-30 && !g.over; }
static float invest_chance(void) {
    const Pol *p = &g.pol; if (!p->party1) return 0;
    return fclampf(p->infl * 1.1f - p->base[p->party1 - 1] * 0.9f + g.fame * 0.15f, 3, 85);
}
static int pol_declare(int mode) { /* 0 indépendant · 1 investiture · 2 dissident */
    Pol *p = &g.pol; ensure_cycle();
    if(mode==1 && g.season.primary_winner && p->party1 && (g.season.members&(1<<(p->party1-1))))return pn(0,"La coalition a déjà investi son candidat.");
    if (p->stage != ST_IDLE) return pn(0, "Ta candidature est déjà en cours.");
    if (g.day > spons_deadline(p->cyc)-30) return pn(0, "Les déclarations ferment un mois avant les parrainages.");
    if (g.day < elec_d1(p->cyc) - 365) return pn(0, "Trop tôt : la campagne s'ouvre quelques mois avant le scrutin.");
    if (prog_done() < 10) return pn(0, "Ton programme requiert au moins 10 domaines renseignés (%d/10).", prog_done());
    if (g.pres.active && p->terms >= 2) return pn(0, "La Constitution interdit plus de deux mandats consécutifs.");
    p->incumbent = g.pres.active; p->last_s1 = 0.0f;
    if (mode == 1) {
        if (!p->party1) return pn(0, "Il faut être membre d'un parti pour demander son investiture.");
        if (p->tried_inv && !p->incumbent) return pn(0, "Ton parti t'a déjà refusé l'investiture pour cette élection.");
        if (p->incumbent || chance((int)invest_chance())) {
            p->investi = 1; p->tried_inv = 1; p->cfund += (long long)(p->base[p->party1 - 1] * 120000.0f); p->infl = fclampf(p->infl + 4.0f, 0, 100);
        } else {
            p->tried_inv = 1; p->infl = fclampf(p->infl - 4.0f, 0, 100); ADJ(g.mental, -4); p->incumbent = 0;
            return pn(0, "Le parti a choisi son propre candidat (%s). Tu peux te présenter en dissident ou renoncer.", cand_name(p->party1 - 1));
        }
    } else if (mode == 2) {
        if (!p->party1 && !p->incumbent) return pn(0, "Pas de parti à quitter : choisis « indépendant ».");
        if (p->party1) { p->dparty1 = p->party1; p->party1 = 0; p->infl *= 0.5f; }
        p->investi = 2;
    } else {
        if (p->party1) return pn(0, "Tu es membre d'un parti : demande l'investiture ou présente-toi en dissident.");
        p->investi = 0;
    }
    if (p->incumbent) { p->spons = SPONS_NEEDED + 40; p->stage = ST_CAMP; p->momentum = 30; }
    else { p->stage = ST_SPONS; p->momentum = 15; }
    ADJ(g.fame, 0.8f); refresh_polls();
    return pn(1, "Candidature déclarée ! %s", p->incumbent ? "Président sortant, tu es dispensé de parrainages." : "Il te faut maintenant 500 parrainages d'élus avant la date limite.");
}
static void settle_campaign(int reached_r2);
static void pol_withdraw(void) { Pol *p = &g.pol; if (!is_cand()) return;
    if(!g.season.primary_winner){g.season.primary_join=0;g.season.primary_debate=0;}
    /* Un désistement avant le vote ne permet pas d'effacer les prêts. */
    /* Avant le premier tour aucun score n'est acquis ; après le premier tour
       la règle des 5 % continue à s'appliquer même en cas de désistement. */
    if (p->stage != ST_BETWEEN) p->last_s1 = 0;
    settle_campaign(p->stage == ST_BETWEEN);
    p->stage = ST_IDLE; p->investi = 0; p->momentum = 0; p->incumbent = 0; ADJ(g.mental, -3); ADJ(g.fame, -1.0f); pn(1, "Tu retires ta candidature."); }

enum { CA_MEETING, CA_MEDIA, CA_TERRAIN, CA_DIGITAL, CA_SPONS, NCA };
static const char *CAN[NCA] = {"Grand meeting", "Plateaux télé & radio", "Porte-à-porte avec les militants", "Campagne numérique & affichage", "Tournée des élus (parrainages)"};
static const long long CACOST[NCA] = {150000, 0, 20000, 600000, 2000};
static const char *CAD[NCA] = {"150 000 € · 1 point · élan +", "gratuit · 1 point · élan +, notoriété +", "20 000 € · 1 point · élan +", "600 000 € · élan ++", "2 000 € · 1 point · parrainages + élan"};
/* Chaque nouveau parrainage compte, y compris les soutiens automatiques.
   Jamais de bonus sur les signatures au-delà des 500 nécessaires. */
static float add_sponsorships(int n) {
    Pol *p = &g.pol; if (n <= 0 || p->spons >= SPONS_NEEDED) return 0;
    int old = p->spons; p->spons += n;
    if (p->spons > SPONS_NEEDED) p->spons = SPONS_NEEDED;
    float gain = (float)(p->spons - old) * 0.045f;
    if (old < SPONS_NEEDED && p->spons >= SPONS_NEEDED) gain += 4.0f;
    p->momentum = fclampf(p->momentum + gain, 0, 100);
    return gain;
}
static float spons_gain(void) {
    const Pol *p = &g.pol; float v = 8.0f + g.fame * 0.20f + g.pol.infl * 0.25f;
    if (p->investi == 1) v += p->base[p->party1 - 1] * 2.2f * 0.9f;
    if (p->incumbent) v += 80;
    return v;
}
static int camp_action(int k) {
    Pol *p = &g.pol;
    if (!is_cand()) return pn(0, "Tu n'es pas candidat.");
    if (k == CA_SPONS && p->stage != ST_SPONS) return pn(0, "Les parrainages sont déjà validés.");
    if (k != CA_SPONS && p->stage == ST_SPONS) return pn(0, "Valide d'abord tes 500 parrainages.");
    int onehour=k!=CA_DIGITAL;
    if(onehour && p->acts>=4) return pn(0,"Quatre actions de terrain déjà effectuées cette semaine.");
    if(p->cfund<CACOST[k]) return pn(0,"Fonds insuffisants sur le compte de campagne.");
    p->cfund-=CACOST[k]; p->cspent+=CACOST[k];
    if(onehour) { p->acts++; p->hours++; }
    float act = g.act * 0.006f + 0.7f; /* le jeu d'acteur sert à la scène */
    switch (k) {
    case CA_MEETING: { float gain = (3.0f + frnd(0, 3) * act) * 1.0f; p->momentum = fclampf(p->momentum + gain, 0, 100); ADJ(g.fame, 0.15f); ADJ(g.mental, -0.5f); return pn(1, "Meeting réussi : %d personnes, élan +%s.", 1500 + rnd(0, 6000), dec(gain, 1)); }
    case CA_MEDIA: { float gain = 1.5f + frnd(0, 2.5f) * act; ADJ(g.fame, 0.4f);
        if (chance(18)) { gain = -2; ADJ(g.mental, -2); p->momentum = fclampf(p->momentum + gain, 0, 100); return pn(1, "Interview difficile : une petite phrase te coûte des points (élan -2)."); }
        p->momentum = fclampf(p->momentum + gain, 0, 100); return pn(1, "Bon passage télé : élan +%s.", dec(gain, 1)); }
    case CA_TERRAIN: p->momentum = fclampf(p->momentum + 1.6f + frnd(0, 1.2f), 0, 100); p->infl = fclampf(p->infl + 0.4f, 0, 100); return pn(1, "Porte-à-porte : les militants sont galvanisés (élan +).");
    case CA_DIGITAL: p->momentum = fclampf(p->momentum + 4.5f + frnd(0, 2), 0, 100); return pn(1, "Campagne numérique et affiches : élan ++.");
    default: { int n = (int)(spons_gain() * frnd(0.7f, 1.35f));
        int before = p->spons; float boost = add_sponsorships(n);
        p->spons_tour++; ADJ(g.mental, -0.3f);
        return pn(1, "Tournée des élus : +%d parrainages (%d/%d), élan +%s.", p->spons - before, p->spons, SPONS_NEEDED, dec(boost, 1)); }
    }
}
static int pol_fund(long long amt, int loan) { /* alimente le compte de campagne */
    Pol *p = &g.pol; if (!is_cand()) return pn(0, "Pas de campagne en cours.");
    long long cap = p->stage == ST_BETWEEN ? 22500000LL : 17000000LL;
    if (p->cfund + amt > cap) return pn(0, "Le compte de campagne ne peut pas dépasser le plafond légal (%s).", eur(cap));
    if (loan) { p->cfund += amt; p->cdebt += amt; return pn(1, "Emprunt de campagne de %s obtenu (prêt remboursé directement à la banque en cas de score >= 5 %% et compte valide).", eur(amt)); }
    if(g.cinema.collection_week==g.week) return pn(0,"La collecte de cette semaine a déjà eu lieu.");
    g.cinema.collection_week=g.week;
    p->cfund+=amt;
    return pn(1,"%s de dons reçus sur le compte de campagne.",eur(amt));
}
static int pol_rally(int e) { /* sollicite le soutien d'un candidat éliminé */
    Pol *p = &g.pol; if (p->stage != ST_BETWEEN || e < 0 || e >= NPARTY) return pn(0, "Non disponible.");
    if (p->ralltry[e]) return pn(0, "Tu as déjà sollicité %s.", cand_name(e));
    if (e == p->r2a || e == p->r2b || p->r1[e] <= 0) return pn(0, "Ce candidat n'est pas éliminé.");
    p->ralltry[e] = 1; p->hours++;
    float pc = 18.0f + 55.0f * fexp(-dist2(e, NPARTY) * 0.8f) + p->momentum * 0.15f - 12.0f; pc = fclampf(pc, 5, 85);
    if (rnd(1, 100) <= (int)pc) { p->rallied[e] = 1; return pn(1, "%s (%s) appelle à voter pour toi !", cand_name(e), PARTY[e].abbr); }
    return pn(1, "%s (%s) ne donne pas de consigne de vote.", cand_name(e), PARTY[e].abbr);
}
static int pol_debate(int style) { /* 0 offensif · 1 posé · 2 chiffres & programme */
    Pol *p = &g.pol; if (p->stage != ST_BETWEEN || p->debate_done) return pn(0, "Pas de débat disponible.");
    int opp = p->r2a == NPARTY ? p->r2b : p->r2a; float sc = g.act * 0.35f + stature() * 0.15f + prog_appeal() * 25.0f + frnd(-18, 18), need = 40.0f + frnd(0, 20);
    if (style == 0) sc += frnd(-12, 14); else if (style == 2) sc += (prog_incoh() < 1 && prog_cost() < 60) ? 8.0f : -4.0f; else sc += 3.0f;
    p->debate_done = 1; p->hours++;
    p->debate_bonus = fclampf((sc - need) * 0.25f, -DEB_CAP, DEB_CAP); p->momentum = fclampf(p->momentum + p->debate_bonus * 2.0f, 0, 100);
    if (p->debate_bonus > 0.6f) return pn(1, "Débat face à %s : tu l'emportes ! (+%s pts au second tour)", cand_name(opp), dec(p->debate_bonus, 1));
    if (p->debate_bonus < -0.6f) return pn(1, "Débat face à %s : tu es mis en difficulté (%s pts).", cand_name(opp), dec(p->debate_bonus, 1));
    return pn(1, "Débat face à %s : match nul, chacun reste sur ses positions.", cand_name(opp));
}

/* ---------- Résultats ---------- */
static void hist_push(int res, float s1) {
    Pol *p = &g.pol; if (p->hist_n >= NHIST) { for (int i = 1; i < NHIST; i++) { p->hist_year[i - 1] = p->hist_year[i]; p->hist_res[i - 1] = p->hist_res[i]; p->hist_s1[i - 1] = p->hist_s1[i]; } p->hist_n = NHIST - 1; }
    p->hist_year[p->hist_n] = elec_year(p->cyc); p->hist_res[p->hist_n] = res; p->hist_s1[p->hist_n] = s1; p->hist_n++;
}
static void settle_campaign(int reached_r2) {
    Pol *p = &g.pol;
    long long cap = reached_r2 ? 22500000LL : 17000000LL;
    int eligible = p->last_s1 >= 5.0f && p->cspent <= cap;
    long long loan = p->cdebt+g.cinema.campaign_balance_due;
    g.cinema.campaign_balance_due=0;
    /* D'abord affecter les fonds de campagne non utilisés au prêt.
       Ces fonds ne peuvent JAMAIS être transférés sur le compte privé. */
    long long from_campaign = loan < p->cfund ? loan : p->cfund;
    if (from_campaign > 0) { loan -= from_campaign; p->cfund -= from_campaign; }
    if (eligible) {
        /* Simplification volontaire du jeu : l'État solde directement le reste
           du crédit auprès de la banque après 5 % des suffrages.
           Aucun remboursement ne passe par le compte personnel. */
        if (loan > 0) msg(GRN "💶 L'État solde %s d'emprunts de campagne DIRECTEMENT auprès de la banque (score >= 5 %%)." RST, eur(loan));
        else msg(GRN "💶 Emprunts de campagne déjà réglés depuis la trésorerie de campagne (score >= 5 %%)." RST);
    } else {
        if (p->cspent > cap) msg(RED "⚠ Compte de campagne rejeté (plafond dépassé) : aucun remboursement." RST);
        else msg(YEL "⚠ Score inférieur à 5 %% : aucune prise en charge publique des emprunts." RST);
        if (loan > 0) { g.cinema.campaign_balance_due+=loan; msg(YEL "Dette de campagne reportée : %s." RST,eur(loan)); }
    }
    if (from_campaign > 0) msg(DIM "Trésorerie de campagne utilisée pour rembourser %s du prêt." RST, eur(from_campaign));
    p->cfund = 0; p->cdebt = 0;
}
static void pres_start(float share2);
static void pres_end(int reason);
static void finish_cycle(void) {
    Pol *p = &g.pol; p->cyc++; p->base[0] = 0; /* force la préparation du cycle suivant */
    ensure_cycle();
}
static void run_round1(void) {
    Pol *p = &g.pol; float s[NPARTY + 1]; int a, b; ensure_cycle();
    compute_poll(s, 2.6f);
    if(dictator_pending && is_cand()){
        float total=0;for(int i=0;i<NPARTY;i++)if(i!= (p->investi==1?p->party1-1:-1))total+=s[i];
        for(int i=0;i<NPARTY;i++)s[i]=i==(p->investi==1?p->party1-1:-1)?0:total>0?s[i]*30.0f/total:0;
        s[NPARTY]=70.0f;dictator_pending=0;
    }
    for (int i = 0; i <= NPARTY; i++) p->r1[i] = s[i];
    top2(s, &a, &b); if(b<0){g.season.ballot_cycle=p->cyc;g.season.ballot_day=g.day+100;p->base[0]=0;ensure_cycle();msg(YEL "Moins de deux candidatures validées. Nouveau scrutin dans 100 jours." RST);return;} p->r2a = a; p->r2b = b; p->r1_done = 1; p->elec_show = 1;
    for (int i = 0; i <= NPARTY; i++) p->v1[i] = s[i];
    for (int i = 0; i < NPARTY; i++){p->vcand[i]=p->cand[i];scpy(g.season.results_name[i],cand_name(i),64);g.season.result_party[i]=ticket_party(i)+1;}
    p->va = a; p->vb = b; p->vyear = elec_year(p->cyc); p->vme = is_cand();
    p->part1 = rnd(72, 77);
    if(p->vme && s[NPARTY]>=50.0f){
        p->last_s1=s[NPARTY];p->last_s2=0;p->last_res=RS_WON;hist_push(RS_WON,s[NPARTY]);p->terms++;
        p->vwin=NPARTY;p->vsa=s[NPARTY];p->vsb=100.0f-s[NPARTY];p->r2_done=1;p->stage=ST_IDLE;settle_campaign(1);pres_start(s[NPARTY]);dictator_cycle_pending=1;
        msg(GRN "🏛 Élu dès le premier tour avec %s %% !" RST,dec(s[NPARTY],1));
    }
    if (is_cand()) {
        p->last_s1 = s[NPARTY];
        if (a == NPARTY || b == NPARTY) { p->stage = ST_BETWEEN; p->momentum = fclampf(p->momentum + 8, 0, 100); p->last_res = RS_NONE; msg(CYN "🗳 Premier tour : tu es qualifié(e) pour le second tour avec %s %%." RST, dec(s[NPARTY], 1)); }
        else { p->stage = ST_IDLE; p->last_res = RS_OUT1; hist_push(RS_OUT1, s[NPARTY]); ADJ(g.mental, -8); ADJ(g.fame, 1.5f); p->infl = fclampf(p->infl + (s[NPARTY] >= 10 ? 4.0f : 1.0f), 0, 100); settle_campaign(0); msg(RED "🗳 Premier tour : tu es éliminé(e) avec %s %%." RST, dec(s[NPARTY], 1)); }
    }
}
static void parliamentary_vote(void);
static void answer_invitation(int accept);
static void run_round2(void) {
    Pol *p = &g.pol; int a = p->r2a, b = p->r2b; float s[NPARTY + 1];
    for (int i = 0; i <= NPARTY; i++) s[i] = p->r1[i];
    if (a < 0 || b < 0) { p->r2_done = 1; finish_cycle(); return; }
    p->r2sa = round2(a, b, s, 1); p->r2sb = 100.0f - p->r2sa; p->r2_done = 1; p->elec_show = 2; p->part2 = rnd(69, 74);
    int winner = p->r2sa >= p->r2sb ? a : b; float wsc = winner == a ? p->r2sa : p->r2sb;
    p->vsa = p->r2sa; p->vsb = p->r2sb; p->vwin = winner;
    int me = (a == NPARTY || b == NPARTY);
    if (winner >= 0 && winner < NPARTY) g.eco.party = ticket_party(winner);
    if (me && p->stage == ST_BETWEEN) {
        float mine = a == NPARTY ? p->r2sa : p->r2sb; p->last_s2 = mine; settle_campaign(1);
        if (winner == NPARTY) { p->last_res = RS_WON; hist_push(RS_WON, p->last_s1); p->terms++; msg(GRN "🏛 TU ES ÉLU(E) PRÉSIDENT(E) DE LA RÉPUBLIQUE avec %s %% !" RST, dec(mine, 1)); pres_start(mine); }
        else { p->last_res = RS_LOST2; hist_push(RS_LOST2, p->last_s1); ADJ(g.mental, -6); ADJ(g.fame, 3); p->infl = fclampf(p->infl + 6, 0, 100); msg(RED "🗳 Second tour : battu(e) avec %s %%, %s est élu(e)." RST, dec(mine, 1), cand_name(winner)); if (g.pres.active) pres_end(1); p->terms = 0; }
        p->stage = ST_IDLE;
    } else {
        if (g.pres.active) { p->last_res = RS_ENDED; hist_push(RS_ENDED, 0); p->terms = 0; pres_end(1); msg(YEL "🏛 Fin de ton mandat : %s est élu(e) Président(e) avec %s %%." RST, cand_name(winner), dec(wsc, 1)); }
        else msg(DIM "🏛 %s est élu(e) Président(e) de la République (%s %%)." RST, cand_name(winner), dec(wsc, 1));
        if (p->stage != ST_IDLE) p->stage = ST_IDLE;
    }
    if(winner<NPARTY){
        const char *name=cand_name(winner);g.season.incumbent_terms=seq(name,g.season.incumbent_name)?g.season.incumbent_terms+1:1;
        scpy(g.season.incumbent_name,name,64);
        if(ticket_party(winner)!=winner)scpy(g.season.nominee[ticket_party(winner)],name,64);
    }else {g.season.incumbent_name[0]=0;g.season.incumbent_terms=0;}
    winner=ticket_party(winner);
    g.season.office=0;g.season.invitation=winner<NPARTY && winner+1==p->party1;
    g.season.president_party=winner;g.season.trust_pres=g.season.trust_pm=65;
    g.season.portfolio=rnd(0,7);g.season.suggestion=0;memset(g.season.voted,0,sizeof g.season.voted);memset(g.season.extra_vote,0,sizeof g.season.extra_vote);
    if(winner<NPARTY){
        g.season.appointed=0;g.season.cabinet_count=0;memset(g.season.cabinet_party,0,sizeof g.season.cabinet_party);
        if(!g.season.invitation){g.season.invitation=2;answer_invitation(0);}
        parliamentary_vote();
    }
    finish_cycle();
}

/* ---------- Scandales, bad buzz & coups d'éclat : la dérive des sondages ---------- */
/* sev < 0 : mauvais buzz · sev > 0 : bon buzz · |sev| 1 léger · 2 net · 3 séisme (rare). Valable pour tous les politiciens, Ramzy compris. */
typedef struct { const char *t; signed char sev; } BzEv;
static const BzEv BZ[] = {
    {"Affaire : le parquet ouvre une enquête sur des emplois fictifs dans l'entourage de %s.", -3},
    {"Révélations de la presse sur le patrimoine de %s : soupçons de conflit d'intérêts.", -3},
    {"Un proche collaborateur de %s est mis en examen, les cadres du parti prennent leurs distances.", -3},
    {"Vidéo accablante : %s tient des propos choquants, enregistrés à son insu.", -3},
    {"Petite phrase jugée méprisante : la polémique enfle sur les réseaux autour de %s.", -2},
    {"Gaffe en direct : %s s'embrouille sur un chiffre clé de son programme.", -2},
    {"Défections en série : plusieurs cadres quittent l'équipe de %s en pleine campagne.", -2},
    {"Un ancien message exhumé embarrasse %s, qui peine à s'expliquer.", -2},
    {"Des économistes jugent le programme de %s irréaliste : le chiffrage est démonté en direct.", -2},
    {"Meeting à moitié vide pour %s : les images tournent en boucle sur les chaînes d'info.", -1},
    {"Interview ratée : %s perd ses moyens face à un journaliste coriace.", -1},
    {"Polémique sur un déplacement de %s : le coût fait grincer des dents.", -1},
    {"Fuite d'une note interne : le camp de %s se déchire sur la stratégie.", -1},
    {"Séquence virale : le discours de %s dépasse les trois millions de vues.", 1},
    {"Bonne prestation télé de %s, saluée par les éditorialistes.", 1},
    {"Une personnalité très populaire apporte publiquement son soutien à %s.", 1},
    {"Meeting réussi : %s remplit une grande salle et galvanise ses troupes.", 1},
    {"Le plan de %s pour le pouvoir d'achat séduit : la mesure phare est reprise partout.", 2},
    {"Visite de terrain remarquée : %s apparaît comme le candidat du concret.", 2},
    {"Tribune largement relayée : %s s'impose comme la voix du renouveau.", 2},
    {"Ralliement de plusieurs élus locaux de poids à %s.", 2},
    {"Attaque au couteau lors d'un déplacement : %s s'interpose, protège la foule et est salué(e) dans tout le pays.", 3},
    {"Catastrophe naturelle : %s, sur place dès les premières heures, est loué(e) pour son sang-froid.", 3},
    {"Au lendemain d'un drame national, la prise de parole de %s incarne l'unité du pays.", 3},
    {"Vague d'adhésion spectaculaire : %s devient la surprise de la campagne, les sondages s'affolent.", 3}};
#define NBZ ((int)(sizeof BZ / sizeof BZ[0]))
static void pol_buzz_one(void) {
    Pol *p = &g.pol; int pi = p->investi == 1 ? p->party1 - 1 : -1, me = is_cand() && chance(14), i = NPARTY, tries = 0;
    if (!me) { do i = rnd(0, NPARTY - 1); while (i == pi && ++tries < 20); if (i == pi) return; }
    if(!me && (!declared_ticket(i) || (g.day>=spons_deadline(p->cyc) && g.season.signatures[i]<500)))return;
    float base = me ? 12.0f : p->base[i];
    int neg = chance(45 + (int)(base * 0.5f)), r = rnd(1, 100), cls = r <= 55 ? 1 : r <= 88 ? 2 : 3, sev = neg ? -cls : cls, n = 0, pick = -1;
    for (int k = 0; k < NBZ; k++) if (BZ[k].sev == sev) n++;
    n = rnd(0, n - 1); for (int k = 0; k < NBZ; k++) if (BZ[k].sev == sev) { if (n-- == 0) { pick = k; break; } }
    if (pick < 0) return;
    float m = cls == 1 ? frnd(1.2f, 3.0f) : cls == 2 ? frnd(3.0f, 6.5f) : frnd(7.0f, 12.0f), d;
    char who[90], line[260];
    if (me) {
        d = neg ? -m * 0.8f : m * 0.9f; p->buzzp = (int)fclampf((float)p->buzzp + d * 100.0f, -1400.0f, 1400.0f);
        p->momentum = fclampf(p->momentum + d * 1.5f, 0, 100); ADJ(g.fame, neg ? -0.12f * m : 0.15f * m); ADJ(g.mental, neg ? -0.4f * (float)cls : 0.4f * (float)cls);
        sf(who, 90, "Ramzy");
    } else {
        d = neg ? -m * (0.35f + fclampf(base / 28.0f, 0, 1.0f)) : m * (1.0f + fexp(-base / 6.0f));   /* un outsider gagne plus (et perd moins) qu'un favori */
        p->drift[i] = drift_clamp(i, p->drift[i] + d);
        sf(who, 90, "%s (%s)", cand_name(i), PARTY[ticket_party(i)].abbr);
    }
    sf(line, 260, BZ[pick].t, who);
    static const char *IMP[7] = {"chute libre", "forte baisse", "baisse", "", "hausse", "forte hausse", "bond spectaculaire"};
    if (neg) msg(RED "📰 %s Sondages : %s." RST, line, IMP[3 + sev]); else msg(GRN "📰 %s Sondages : %s." RST, line, IMP[3 + sev]);
}

/* ---------- Semaine politique ---------- */
#include "primary.inc"
static void pol_week(void) {
    int previous_year,month,day;date_of(g.day>=7?g.day-7:0,&previous_year,&month,&day);
    int previous_md=(month+1)*100+day;
    for(int i=0;i<NPARTY;i++)for(int k=0;k<party_size(i);k++){
        PoliticalMember previous=member_on(i,k,previous_year,previous_md);
        PoliticalMember now=member_on(i,k,cur_year(),current_md());
        if(now.generation!=previous.generation)
            msg(CYN "Retraite · %s : %s rejoint l’effectif." RST,PARTY[i].abbr,lead_name(i,k));
    }
    /* Un ticket déjà déclaré peut atteindre l'âge limite en cours de campagne. */
    if(!opening_campaign() && !g.pol.r1_done){
        for(int i=0;i<NPARTY;i++){
            for(int k=0;k<party_size(i);k++){
                if(!seq(g.season.nominee[i],original_member(i,k)))continue;
                if(member_on(i,k,cur_year(),current_md()).generation)
                    scpy(g.season.nominee[i],lead_name(i,senior_slot(i,cur_year())),64);
                break;
            }
        }
    }

    Pol *p = &g.pol; p->hours = 0; p->acts = 0; ensure_cycle();confirm_primaries();resolve_primary();
    for (int i = 0; i < NPARTY; i++) { float a = 0.5f + 0.02f * p->base[i]; p->drift[i] = drift_clamp(i, p->drift[i] * 0.94f + frnd(-a, a)); }
    p->buzzp = (int)((float)p->buzzp * 0.94f);
    { int d1_ = elec_d1(p->cyc), pre = g.day >= d1_ - 365;   /* l'année avant le scrutin, l'actualité s'emballe */
      if (!p->r1_done) { int n = chance(pre ? 85 : 55) + chance(pre ? 60 : 30) + chance(pre ? 35 : 10); for (int k = 0; k < n; k++) pol_buzz_one(); refresh_polls(); } }
    if (p->party1) { p->infl = fclampf(p->infl - 0.10f, 0, 100); }
    else if (p->infl > 0) p->infl = fclampf(p->infl - 0.15f, 0, 100);
    int d1 = elec_d1(p->cyc), d2 = d1 + 14;
    if (g.pres.active && p->stage == ST_IDLE && g.day == d1 - 52 * 7) msg(YEL "🏛 L'élection présidentielle approche : tu peux te représenter (onglet Politique)." RST);
    if (is_cand()) {
        p->momentum = fclampf(p->momentum * 0.97f - 0.15f, 0, 100); p->deb_r1 *= 0.985f;
        long long staff = 60000; if (p->cfund >= staff) { p->cfund -= staff; p->cspent += staff; } else { p->momentum = fclampf(p->momentum - 2, 0, 100); msg(YEL "💸 Compte de campagne à sec : l'équipe n'est plus payée (élan -2)." RST); }
        p->cfund += (long long)((p->momentum * 90.0f + stature() * 80.0f) * (p->investi == 1 ? 1.3f : 1.0f));
        if (p->stage == ST_SPONS) {
            if (g.day >= spons_deadline(p->cyc)) {
                if (p->spons >= SPONS_NEEDED) { p->stage = ST_CAMP; msg(GRN "✔ Tes %d parrainages sont validés par le Conseil constitutionnel : tu es candidat(e) !" RST, p->spons); }
                else { p->stage = ST_IDLE; p->last_res = RS_NOSPONS; hist_push(RS_NOSPONS, 0); settle_campaign(0); ADJ(g.mental, -6); msg(RED "✖ Candidature invalidée : %d parrainages sur 500." RST, p->spons); }
            } else { int pas = p->investi == 1 ? rnd(4, 14) : rnd(0, 3); add_sponsorships(pas); }
        }
        if (p->stage == ST_CAMP && p->investi != 1 && chance(4)) msg(DIM "Les sondages bougent : consulte l'onglet Campagne." RST);
        if (is_cand()) refresh_polls();
    }
    if (p->stage == ST_CAMP && p->incumbent) p->investi = p->investi ? p->investi : 0;
    if(!is_cand() && !p->r1_done && g.day>=spons_deadline(p->cyc) && !g.season.clear_notice){
        g.season.clear_notice=1;msg(YEL "Parrainages validés. Choisis ton soutien dans Politique > Institutions." RST);
    }
    if (g.day >= d1 && !p->r1_done) run_round1();
    else if (p->r1_done && !p->r2_done && g.day >= d2) run_round2();
    else if (p->r1_done && !p->r2_done && p->stage == ST_BETWEEN) { p->hours += 0; }
}
#include "pres.inc"
