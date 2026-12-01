/* ui.inc - interface console du jeu (incluse par ramzy.c) */

static char ib[256];
static int rl(void) { if (p_readline(ib, (int)sizeof ib) < 0) p_exit(0); return (unsigned char)ib[0]; }
static int num(void) {
    int n = 0; char *c; rl(); c = ib;
    while (*c == ' ') c++;
    if (*c < '0' || *c > '9') return -1;
    while (*c >= '0' && *c <= '9') { n = n * 10 + (*c - '0'); c++; }
    return n;
}
static void pause_(void) { pf(DIM "\n  [Entrée] pour continuer…" RST); rl(); }
#define HR GRY "──────────────────────────────────────────────────────────────────────────────" RST "\n"
static void header(const char *t) {
    pf(CLS BOLD WHT " RAMZY SIMULATOR" RST GRY " │ " RST CYN "%s" RST GRY " │ Semaine %d · %s" RST "\n" HR, t, g.week, datestr(g.day));
}
static void bar(float v) {
    int n = (int)(v / 10 + 0.5f);
    pf("%s", v >= 60 ? GRN : v >= 30 ? YEL : RED);
    for (int i = 0; i < 10; i++) pf("%s", i < n ? "█" : "░");
    pf(RST);
}
static void stat(const char *n, float v) { pf(" %-9s ", n); bar(v); pf(" %3d", (int)v); }
static const char *phname(const Project *p) { return p->type == T_SPECT && p->phase == P_TOUR ? "Tournée" : p->type == T_SPECT && p->phase == P_PREP ? "Répétitions / salles" : PN[p->phase]; }
static int free_slot_p(void) { for (int i = 0; i < MAXP; i++) if (!g.pr[i].used) return i; return -1; }
static int nproj(void) { int n = 0; for (int i = 0; i < MAXP; i++) n += g.pr[i].used; return n; }
static int noffers(void) { int n = 0; for (int i = 0; i < MAXO; i++) n += g.of[i].used; return n; }

/* charge prévisionnelle de Ramzy sur le projet dans k semaines */
static int load_at(const Project *p, int k) {
    Project t = *p; int ph = t.phase, wk = t.wk;
    while (k > 0) {
        if (ph >= 6) return 0;
        int rem = t.dur[ph] - wk;
        if (k < rem) { wk += k; k = 0; break; }
        k -= rem; ph++; while (ph < 6 && t.dur[ph] == 0) ph++;
        wk = 0;
    }
    if (ph >= 6) return 0;
    t.phase = ph; t.wk = wk; return proj_load(&t);
}

/* ---------- Tableau de bord ---------- */
static void dashboard(void) {
    header("Tableau de bord");
    pf(BOLD " Ramzy Bedia" RST ", %d ans · %s · train de vie : %s\n\n", g.age, g.co_name, g.trainvie == 0 ? "modeste" : g.trainvie == 1 ? "normal" : "aisé");
    stat("Santé", g.health); pf("   "); stat("Bonheur", g.mental); pf("   "); stat("Famille", g.family); pf("\n");
    stat("Notoriété", g.fame); pf("   "); stat("Prestige", g.prestige); pf("\n\n");
    pf(" Compte perso : " BOLD "%s" RST "   Société : " BOLD "%s" RST, eur(g.cash), eur(g.co));
    if (g.loan) pf("   Dette : " RED "%s" RST, eur(g.loan));
    pf("\n");
    int load = total_load();
    pf(" Charge de travail : %s%d/%d" RST " (temps libre : %d)", load > CAP ? RED : load >= CAP - 1 ? YEL : GRN, load, CAP, load > CAP ? 0 : CAP - load);
    if (g.burn) pf(MAG "  [BURN-OUT %d sem.]" RST, g.burn);
    if (g.hosp) pf(MAG "  [HOSPITALISÉ %d sem.]" RST, g.hosp);
    pf("\n\n" HR " Projets en cours (%d)\n", nproj());
    for (int i = 0, k = 0; i < MAXP; i++) if (g.pr[i].used) {
        Project *p = &g.pr[i];
        pf("  %d. %-28s %-13s %-20s %s%2d/%d sem." RST " %s\n", ++k, p->title, TN[p->type], phname(p), GRY, p->wk, p->dur[p->phase], p->hired ? "(engagé)" : "(ma prod)");
    }
    if (!nproj()) pf(DIM "  Aucun projet. Regarde les propositions ou lance ta propre production !\n" RST);
    pf(HR);
    if (noffers()) pf(YEL " 📨 %d proposition(s) en attente\n" RST, noffers());
    pf("\n  " BOLD "1" RST " Projets   " BOLD "2" RST " Propositions   " BOLD "3" RST " Ma société   " BOLD "4" RST " Finances   " BOLD "5" RST " Famille & maison\n");
    pf("  " BOLD "6" RST " Santé & bonheur   " BOLD "7" RST " Réseau   " BOLD "8" RST " Magasin   " BOLD "9" RST " Agenda   " BOLD "C" RST " Carrière\n");
    pf("  " BOLD GRN "0 / Entrée = SEMAINE SUIVANTE" RST "   " BOLD "J" RST " Passer le temps (1 jour à 3 mois)   " BOLD "S" RST " Sauvegarder   " BOLD "Q" RST " Quitter\n\n > ");
}

/* ---------- Projets ---------- */
static void project_detail(Project *p) {
    for (;;) {
        header("Fiche projet");
        pf(BOLD " %s" RST "  (%s%s)\n", p->title, TN[p->type], p->hired ? ", engagé" : ", produit par ta société");
        pf(" Phase : %s (%d/%d sem.)   Partenaire : %s\n", phname(p), p->wk, p->dur[p->phase], p->partner[0] ? p->partner : "—");
        if (p->type <= T_SPECT || p->type == T_WEB) pf(" Genre : %s\n", GN[p->genre]);
        pf(" Scénario : %d/100   Réalisation : %d/100   Casting : %d/100", p->script, p->dirSkill, p->castpow);
        if (p->duo) pf("   " MAG "Duo Éric & Ramzy ✔" RST);
        pf("\n");
        if (p->hired) pf(" Cachet brut : %s (net estimé après agent+impôts : %s)\n", eur(p->cachet), eur(estimated_net(p->cachet)));
        else pf(" Budget : %s   Dépensé : %s   Financement : %s%s\n", eur(p->budget), eur(p->spent), eur(p->financing), p->financed ? "" : " (à boucler en fin de préparation)");
        if (p->quality) pf(" Qualité finale : %d   Entrées/vues : %d k   Recettes : %s\n", p->quality, (int)(p->entries_cum / 1000), eur(p->revenue));
        if (p->neglect) pf(YEL " Négligence accumulée : %d (pénalise la qualité)\n" RST, p->neglect);
        pf(HR);
        if (!p->hired && p->type == T_FILM && p->phase <= P_PROMO) pf("  1 Investir en promotion (actuel : +%s)\n", eur(p->pa_extra));
        pf("  2 Abandonner le projet\n  0 Retour\n\n > ");
        int c = num();
        if (c == 0 || c < 0) return;
        if (c == 1 && !p->hired && p->type == T_FILM && p->phase <= P_PROMO) {
            pf("  Montant à investir en milliers d'€ (société : %s), 0 pour annuler : ", eur(g.co)); int m = num();
            if (m > 0 && (i64)m * 1000 <= g.co) { pay_c(-(i64)m * 1000, "Promotion supplémentaire"); p->pa_extra += (i64)m * 1000; pf(GRN "  Budget promo augmenté.\n" RST); }
            else if (m > 0) pf(RED "  Trésorerie société insuffisante.\n" RST);
            pause_();
        } else if (c == 2) {
            pf(RED "  Abandonner « %s » ? (o/N) " RST, p->title);
            if (rl() == 'o') { nrep = 0; abandon(p, "abandonné par toi"); pf("%s\n", rep[0]); pause_(); return; }
        }
    }
}
static void menu_projects(void) {
    for (;;) {
        header("Projets");
        int idx[MAXP], k = 0;
        for (int i = 0; i < MAXP; i++) if (g.pr[i].used) idx[k++] = i;
        if (!k) pf(DIM "  Aucun projet en cours.\n" RST);
        for (int i = 0; i < k; i++) { Project *p = &g.pr[idx[i]]; pf("  %d. %-28s %-13s %-20s %2d/%d sem. %s\n", i + 1, p->title, TN[p->type], phname(p), p->wk, p->dur[p->phase], p->hired ? "(engagé)" : "(ma prod)"); }
        pf(HR "  Numéro pour ouvrir la fiche · 0 retour\n\n > ");
        int c = num();
        if (c <= 0) return;
        if (c <= k) project_detail(&g.pr[idx[c - 1]]);
    }
}

/* ---------- Propositions ---------- */
static void offer_detail(Offer *o) {
    i64 cachet = o->cachet;
    for (;;) {
        header("Proposition");
        pf(BOLD " %s" RST "  (%s)\n De la part de : %s\n", o->title, TN[o->type], o->partner);
        if (o->type <= T_COURT) pf(" Genre : %s · budget estimé %s\n", GN[o->genre], eur(o->budget));
        pf(" Cachet brut : " BOLD "%s" RST "  (net estimé %s)\n", eur(cachet), eur(estimated_net(cachet)));
        if (o->read) pf(" Scénario lu : %d/100 · réalisation %d/100 · casting %d/100\n", o->script, o->dirSkill, o->castpow);
        else pf(DIM " Scénario non lu — qualité inconnue.\n" RST);
        if (o->dirIdx >= 0) pf(" Réalisateur : %s\n", CT[o->dirIdx].name);
        pf(" Expire dans %d semaine(s).\n" HR, o->expire);
        pf("  1 Lire le scénario   2 Accepter   3 Négocier le cachet   4 Refuser   0 Retour\n\n > ");
        int c = num();
        if (c == 1) { o->read = 1; }
        else if (c == 2) {
            if (nproj() >= MAXP || free_slot_p() < 0) { pf(RED "  Trop de projets en cours.\n" RST); pause_(); continue; }
            if(accept_offer(o,cachet)<0){pf("Penguilly refuse : surcharge.\n");pause_();return;} pf(GRN "  Contrat signé ! Ton agent s'occupe du planning (consulte l'Agenda pour la charge).\n" RST); pause_(); return;
        } else if (c == 3) {
            int p = 45 + (int)(g.fame * 0.2f + g.prestige * 0.1f) - (cachet != o->cachet ? 60 : 0);
            if (chance(p)) { cachet = cachet * 115 / 100; pf(GRN "  Ils acceptent : cachet porté à %s.\n" RST, eur(cachet)); }
            else if (chance(30)) { pf(RED "  Ils retirent leur offre !\n" RST); o->used = 0; pause_(); return; }
            else pf(YEL "  Ils maintiennent leur offre initiale.\n" RST);
            pause_();
        } else if (c == 4) { o->used = 0; return; }
        else if (c == 0) return;
    }
}
static void menu_offers(void) {
    for (;;) {
        header("Propositions reçues");
        int idx[MAXO], k = 0;
        for (int i = 0; i < MAXO; i++) if (g.of[i].used) idx[k++] = i;
        if (!k) pf(DIM "  Aucune proposition pour le moment. Soigne ton réseau et ta notoriété.\n" RST);
        for (int i = 0; i < k; i++) { Offer *o = &g.of[idx[i]]; pf("  %d. %-34s %-13s %-14s %12s  exp. %d sem.\n", i + 1, o->title, TN[o->type], o->partner, eur(o->cachet), o->expire); }
        pf(HR "  Numéro pour ouvrir · 0 retour\n\n > ");
        int c = num();
        if (c <= 0) return;
        if (c <= k) offer_detail(&g.of[idx[c - 1]]);
    }
}

/* ---------- Création de projet (ma boîte de prod) ---------- */
static int accepts(int c, i64 budget) {
    int star = CT[c].star, p = 25 + g.rel[c] * 55 / 100 + (int)(g.prestige * 0.15f);
    if (star > g.fame + 15) p -= (int)((star - g.fame) * 0.3f);
    if (budget < 100000 && CT[c].fee > 100) p -= 20;
    return chance(p < 10 ? 10 : p > 95 ? 95 : p);
}
static void wizard(void) {
    int slot = free_slot_p();
    if (slot < 0) { pf(RED "  Trop de projets.\n" RST); pause_(); return; }
    Project *p = &g.pr[slot]; memset(p, 0, sizeof *p);
    static const int types[5] = {T_FILM, T_SERIE, T_COURT, T_SPECT, T_WEB};
    header("Nouveau projet — type");
    for (int i = 0; i < 5; i++) pf("  %d. %-14s budget %s à %s, durée totale ~ %d semaines\n", i + 1, TN[types[i]], eur(TDF[types[i]].bmin), eur(TDF[types[i]].bmax),
        TDF[types[i]].dur[0] + TDF[types[i]].dur[1] + TDF[types[i]].dur[2] + TDF[types[i]].dur[3] + TDF[types[i]].dur[4] + TDF[types[i]].dur[5]);
    pf("  0. Annuler\n\n > ");
    int c = num(); if (c < 1 || c > 5) return;
    p->type = types[c - 1]; for (int k = 0; k < 6; k++) p->dur[k] = TDF[p->type].dur[k];
    if (p->type != T_SPECT && p->type != T_WEB) {
        header("Genre");
        for (int i = 0; i < 5; i++) pf("  %d. %s\n", i + 1, GN[i]);
        pf("\n > "); c = num(); if (c < 1 || c > 5) c = 1; p->genre = c - 1;
    }
    if (p->type == T_SPECT) { p->acts = 1; p->directs = 0; }
    else {
        header("Ton rôle");
        pf("  1. Acteur + producteur\n  2. Producteur seul (tu ne joues pas)\n  3. Acteur + réalisateur + producteur (charge très lourde)\n  4. Réalisateur + producteur\n\n > ");
        c = num(); if (c < 1 || c > 4) c = 1;
        p->acts = (c == 1 || c == 3); p->directs = (c == 3 || c == 4);
    }
    header("Budget");
    for (int i = 1; i <= 5; i++) pf("  %d. %s\n", i, eur(TDF[p->type].bmin + (TDF[p->type].bmax - TDF[p->type].bmin) * (i - 1) / 4));
    pf("\n > "); c = num(); if (c < 1 || c > 5) c = 2;
    p->budget = TDF[p->type].bmin + (TDF[p->type].bmax - TDF[p->type].bmin) * (c - 1) / 4;
    header("Écriture");
    pf("  1. Basique    (%d%% du budget)  scénario ~42\n  2. Professionnelle (%d%%)       scénario ~58\n  3. Scénaristes confirmés (%d%%) scénario ~70\n  Tu pourras l'améliorer avec l'activité « Écriture » dans l'Agenda.\n\n > ", 3, 5, 8);
    c = num(); if (c < 1 || c > 3) c = 2;
    p->devpct = c == 1 ? 3 : c == 2 ? 5 : 8; p->script = (c == 1 ? 42 : c == 2 ? 58 : 70) + (int)((g.wri - 50) * 0.15f);
    p->dirIdx = -1; p->dirSkill = p->directs ? (int)g.dir : 45;
    float scale = p->type == T_FILM ? 1.0f : p->type == T_SERIE ? 0.5f : p->type == T_COURT ? 0.03f : p->type == T_WEB ? 0.01f : 0;
    i64 cost = 0;
    if (!p->directs && p->type != T_SPECT) {
        for (;;) {
            header("Réalisateur");
            pf("  0. Réalisateur inconnu (réalisation ~45)\n");
            for (int i = 0; i < NC; i++) pf("  %d. %-18s réal. %d · relation %d\n", i + 1, CT[i].name, CT[i].dir, g.rel[i]);
            pf("\n > "); c = num();
            if (c <= 0 || c > NC) break;
            if (accepts(c - 1, p->budget)) { p->dirIdx = c - 1; p->dirSkill = CT[c - 1].dir; cost += (i64)(CT[c - 1].fee * 1000.0f * 0.5f * scale); pf(GRN "  %s accepte de réaliser !\n" RST, CT[c - 1].name); pause_(); break; }
            pf(YEL "  %s décline (agenda, projet ou relation insuffisante).\n" RST, CT[c - 1].name); g.rel[c - 1]--; pause_();
        }
    }
    int nc = 0, sum = 0; p->cast[0] = p->cast[1] = -1;
    if (p->type == T_FILM || p->type == T_SERIE || p->type == T_COURT) {
        while (nc < 2) {
            header("Casting");
            pf("  Tu peux inviter jusqu'à 2 têtes d'affiche (%d/2). 0 = terminé\n", nc);
            for (int i = 0; i < NC; i++) pf("  %2d. %-18s notoriété %d · jeu %d · cachet ~%s · relation %d\n", i + 1, CT[i].name, CT[i].star, CT[i].act, eur((i64)(CT[i].fee * 1000.0f * scale)), g.rel[i]);
            pf("\n > "); c = num();
            if (c <= 0 || c > NC) break;
            if (c - 1 == p->cast[0] || c - 1 == p->dirIdx) { pf(YEL "  Déjà dans l'équipe.\n" RST); pause_(); continue; }
            if (accepts(c - 1, p->budget)) { p->cast[nc++] = c - 1; sum += CT[c - 1].star; cost += (i64)(CT[c - 1].fee * 1000.0f * scale); pf(GRN "  %s rejoint le casting !\n" RST, CT[c - 1].name); }
            else { pf(YEL "  %s décline.\n" RST, CT[c - 1].name); g.rel[c - 1]--; }
            pause_();
        }
    }
    p->castpow = (nc + p->acts) ? (sum + (p->acts ? (int)g.fame : 0)) / (nc + p->acts) : 25;
    if (cost * 100 > p->budget * 45) { p->overcast = 1; }
    for (int i = 0; i < 2; i++) if (p->cast[i] == 0 && p->acts && g.rel[0] >= 60) p->duo = 1;
    header("Titre");
    pf("  Titre du projet (Entrée = au hasard) : "); rl();
    if (ib[0]) scpy(p->title, ib, 48); else scpy(p->title, film_title(), 48);
    header("Récapitulatif");
    pf(BOLD " %s" RST " — %s%s\n Budget : %s · écriture : %d%% · scénario ~%d · réalisation %d · casting %d\n", p->title, TN[p->type], p->type <= T_SERIE ? "" : "", eur(p->budget), p->devpct, p->script, p->dirSkill, p->castpow);
    if (p->duo) pf(MAG " Duo Éric & Ramzy : bonus de qualité et de notoriété.\n" RST);
    if (p->overcast) pf(YEL " ⚠ Les cachets pèsent plus de 45%% du budget : le film manquera de moyens (qualité -8).\n" RST);
    pf(" Les phases d'écriture et de préparation sont payées avec ta trésorerie ; le financement (distributeur, TV, CNC, crédit d'impôt)\n est négocié en fin de préparation et peut échouer.\n");
    if (p->type == T_SPECT) pf(" Le spectacle se finance par la billetterie pendant la tournée.\n");
    pf("\n  Lancer ? (o/N) ");
    if (rl() != 'o') return;
    p->used = 1; p->hired = 0; p->phase = P_DEV; p->wk = 0; p->financed = (p->type == T_SPECT);
    scpy(p->partner, "", 24);
    pf(GRN "\n  Projet lancé ! Utilise l'activité « Écriture » pour peaufiner le scénario.\n" RST); pause_();
}

/* ---------- Société ---------- */
static void menu_company(void) {
    for (;;) {
        header("Ma société de production");
        pf(BOLD " %s" RST "   Trésorerie : %s   Dette bancaire : %s\n", g.co_name, eur(g.co), eur(g.loan));
        pf(" Frais fixes : %s / semaine (bureaux, comptable, assurances, salariés)\n", eur(co_fixed()));
        pf(" Équipe :"); for (int i = 0; i < 3; i++) if (g.staff[i]) pf(" [%s]", i == 0 ? "Dir. prod" : i == 1 ? "Assistant" : "Communication");
        if (!g.staff[0] && !g.staff[1] && !g.staff[2]) pf(" (personne)");
        pf("\n" HR);
        pf("  1 Lancer un nouveau projet\n  2 Embaucher / licencier\n  3 Me verser un salaire (net ≈ 55 %% du coût société)\n  4 Me verser des dividendes (flat tax 31,4 %%)\n  5 Apport personnel → société (sans taxe)\n  6 Emprunter / rembourser\n  0 Retour\n\n > ");
        int c = num();
        if (c == 1) wizard();
        else if (c == 2) {
            header("Équipe");
            for (int i = 0; i < 3; i++) pf("  %d. %s %s — %s/mois\n", i + 1, g.staff[i] ? "[embauché]" : "[libre]   ", STAFF_N[i], eur(STAFF_SAL[i]));
            pf("\n  Numéro pour embaucher / licencier · 0 retour\n > "); int s = num();
            if (s >= 1 && s <= 3) g.staff[s - 1] = !g.staff[s - 1];
        } else if (c == 3 || c == 4) {
            pf("  Montant prélevé sur la société (en €) : "); int m = num();
            if (m > 0 && g.co - m >= 10000) { i64 net = c == 3 ? (i64)m * 55 / 100 : (i64)m * 686 / 1000; pay_c(-(i64)m, c == 3 ? "Salaire de Ramzy (coût société)" : "Dividendes versés"); pay_p(net, c == 3 ? "Salaire net" : "Dividendes nets"); g.taxes += m - net; pf(GRN "  Reçu : %s net.\n" RST, eur(net)); }
            else pf(RED "  Impossible (il faut garder 10 000 € de trésorerie).\n" RST);
            pause_();
        } else if (c == 5) {
            pf("  Montant à apporter (en €) : "); int m = num();
            if (m > 0 && g.cash >= m) { pay_p(-(i64)m, "Apport société"); pay_c(m, "Apport de Ramzy"); } else pf(RED "  Fonds insuffisants.\n" RST);
        } else if (c == 6) {
            pf("  1 Emprunter 100 000 €   2 Emprunter 500 000 €   3 Emprunter 1 000 000 €   4 Rembourser 100 000 €\n  (taux 5 %%/an ; accessible selon notoriété/prestige)\n > "); int e = num();
            i64 lim = 200000 + (i64)(g.fame + g.prestige) * 8000 - g.loan;
            if (e >= 1 && e <= 3) { i64 a = e == 1 ? 100000 : e == 2 ? 500000 : 1000000; if (a <= lim) { g.loan += a; pay_c(a, "Emprunt bancaire"); } else pf(RED "  La banque refuse (capacité restante : %s).\n" RST, eur(lim < 0 ? 0 : lim)); pause_(); }
            else if (e == 4 && g.loan >= 100000 && g.co >= 110000) { g.loan -= 100000; pay_c(-100000, "Remboursement prêt"); }
        } else if (c == 0 || c < 0) return;
    }
}

/* ---------- Finances ---------- */
static void menu_finance(void) {
    header("Finances");
    pf(" Compte perso : " BOLD "%s" RST "   Société : " BOLD "%s" RST "   Dette : %s\n", eur(g.cash), eur(g.co), eur(g.loan));
    pf(" Dépenses perso : %s / semaine · société : %s / semaine\n", eur(living()), eur(co_fixed()));
    pf(" Revenus perso cumulés : %s · impôts & cotisations : %s · commissions d'agent : %s\n", eur(g.tot_in), eur(g.taxes), eur(g.fees));
    pf(" Cette semaine : entrées %s / sorties %s\n" HR " Dernières opérations :\n", eur(g.w_in), eur(g.w_out));
    int n = g.nled < NLED ? g.nled : NLED;
    for (int i = 0; i < n; i++) { Led *l = &g.led[(g.nled - 1 - i) % NLED]; pf("  S%-3d %s %-44s %s%14s" RST "\n", l->wk, l->co ? "SOC" : "PER", l->d, l->a >= 0 ? GRN : RED, eur(l->a)); }
    pause_();
}

/* ---------- Famille ---------- */
static void menu_family(void) {
    for (;;) {
        header("Famille & maison");
        pf(" Bonheur familial : "); bar(g.family); pf(" %d\n", (int)g.family);
        pf(" Train de vie : " BOLD "%s" RST " — %s / semaine (logement, assurances, nounou, courses, activités)\n", g.trainvie == 0 ? "Modeste" : g.trainvie == 1 ? "Normal" : "Aisé", eur(living()));
        pf(" Les proches comptent sur toi : sans temps en famille (Agenda), le bonheur baisse.\n" HR);
        pf("  1 Modeste (économique, la famille s'éloigne un peu)\n  2 Normal\n  3 Aisé (confort, meilleures vacances, coût élevé)\n  0 Retour\n\n > ");
        int c = num(); if (c >= 1 && c <= 3) g.trainvie = c - 1; else return;
    }
}

/* ---------- Santé ---------- */
static void menu_health(void) {
    for (;;) {
        header("Santé & bonheur");
        pf(" Santé : "); bar(g.health); pf(" %d    Bonheur : ", (int)g.health); bar(g.mental); pf(" %d\n", (int)g.mental);
        if (g.mental < 35) pf(RED " ⚠ Ton bonheur est dangereusement bas : risque de burn-out.\n" RST);
        if (g.health < 35) pf(RED " ⚠ Ta santé est fragile : risque d'hospitalisation.\n" RST);
        pf(HR "  1 Consultation médecin (150 €)      : santé +5\n  2 Séance de psy (90 €)              : bonheur +8\n  3 Check-up complet (900 €)          : santé +10\n  4 Cure thalasso (3 000 €)           : santé +8, bonheur +10\n  0 Retour\n\n > ");
        int c = num(); i64 pr[5] = {0, 150, 90, 900, 3000};
        if (c < 1 || c > 4) return;
        if (g.cash < pr[c]) { pf(RED "  Fonds insuffisants.\n" RST); pause_(); continue; }
        pay_p(-pr[c], c == 1 ? "Médecin" : c == 2 ? "Psy" : c == 3 ? "Check-up" : "Thalasso");
        float factor=monthly_effect(19+c);g.season.uses[19+c]++;
        if (c == 1) ADJ(g.health, 5*factor); if (c == 2) ADJ(g.mental, 8*factor); if (c == 3) ADJ(g.health, 10*factor); if (c == 4) { ADJ(g.health, 8*factor); ADJ(g.mental, 10*factor); }
    }
}

/* ---------- Réseau (personnalités réelles) ---------- */
static void menu_network(void) {
    for (;;) {
        header("Réseau");
        for (int i = 0; i < 1; i++) { pf("  %2d. %-18s ", i + 1, CT[i].name); bar((float)g.rel[i]); pf(" %3d  %s\n", g.rel[i], CT[i].job); }
        pf(HR " Numéro pour agir sur un contact · 0 retour\n (Les notes/cachets sont des estimations de jeu, pas des données réelles.)\n\n > ");
        int c = num(); if (c < 1 || c > 1) return; c--;
        header(CT[c].name);
        pf(" %s\n Relation : ", CT[c].job); bar((float)g.rel[c]); pf(" %d\n" HR, g.rel[c]);
        pf("  1 L'appeler (gratuit, 1 fois/semaine)\n  2 L'inviter à dîner (250 €)\n  3 Lui demander s'il a un projet pour toi\n  0 Retour\n\n > ");
        int a = num();
        if (a == 1) { if (g.called & (1 << c)) pf(YEL "  Tu l'as déjà eu cette semaine.\n" RST); else { g.called |= 1 << c; g.rel[c] += rnd(2, 4); pf(GRN "  Bon moment au téléphone.\n" RST); ADJ(g.mental, 1); } if (g.rel[c] > 100) g.rel[c] = 100; pause_(); }
        else if (a == 2) { if (g.cash < 250) pf(RED "  Fonds insuffisants.\n" RST); else { pay_p(-250, "Dîner avec un contact"); g.rel[c] += rnd(5, 9); if (g.rel[c] > 100) g.rel[c] = 100; ADJ(g.fame, 0.05f); pf(GRN "  Excellente soirée.\n" RST); } pause_(); }
        else if (a == 3) {
            request_project(P(c),c,g.rel[c]); pf("%s\n",bz_msg);
            pause_();
        }
    }
}

/* ---------- Magasin ---------- */
typedef struct { const char *n; i64 price; float fam, men, hea, fame; int sk; float skv; } Item;
static const Item ITEMS[] = {
    {"Resto en famille", 110, 6, 1, 0, 0, 0, 0}, {"Cinéma + glaces", 55, 3, 1, 0, 0, 0, 0},
    {"Cadeau pour ta compagne", 180, 5, 1, 0, 0, 0, 0}, {"Jouets / console pour les enfants", 400, 4, 0, 0, 0, 0, 0},
    {"Week-end en famille (hôtel)", 900, 14, 6, 0, 0, 0, 0}, {"Vacances d'une semaine", 5200, 25, 15, 5, 0, 0, 0},
    {"Vêtements de créateur", 600, 0, 1, 0, 0.5f, 0, 0}, {"Abonnement salle + coach (1 mois)", 220, 0, 0, 8, 0, 0, 0},
    {"Livres, BD et scénarios", 70, 0, 1, 0, 0, 2, 0.4f}, {"Matériel caméra pro", 3500, 0, 1, 0, 0, 3, 1.5f},
    {"Don à une association", 500, 0, 3, 0, 0.3f, 0, 0}, {"Montre de luxe", 12000, 2, 3, 0, 1.0f, 0, 0},
    {"Voiture neuve", 35000, 5, 2, 0, 0.4f, 0, 0}};
#define NITEMS ((int)(sizeof ITEMS / sizeof ITEMS[0]))
static void menu_shop(void) {
    for (;;) {
        header("Magasin & dépenses familiales");
        pf(" Compte perso : " BOLD "%s" RST "   Famille : ", eur(g.cash)); bar(g.family); pf("\n (Les courses de base sont déjà incluses dans tes dépenses hebdo.)\n" HR);
        for (int i = 0; i < NITEMS; i++) pf("  %2d. %-36s %10s\n", i + 1, ITEMS[i].n, eur(ITEMS[i].price));
        pf(HR "  Numéro pour acheter · 0 retour\n\n > ");
        int c = num(); if (c < 1 || c > NITEMS) return;
        const Item *it = &ITEMS[c - 1];
        if (g.cash < it->price) { pf(RED "  Fonds insuffisants.\n" RST); pause_(); continue; }
        float factor=monthly_effect(c-1);love_item(c-1);g.season.uses[c-1]++;
        pay_p(-it->price, it->n);
        ADJ(g.family, it->fam*factor); ADJ(g.mental, it->men*factor); ADJ(g.health, it->hea*factor); ADJ(g.fame, it->fame*factor);
        if (it->sk == 2) { g.wri += it->skv*factor; if (g.wri > 100) g.wri = 100; }
        if (it->sk == 3) { g.dir += it->skv*factor; if (g.dir > 100) g.dir = 100; }
        pf(GRN "  Achat effectué : %s.\n" RST, it->n); pause_();
    }
}

/* ---------- Agenda ---------- */
static void menu_agenda(void) {
    for (;;) {
        header("Agenda de la semaine");
        int load = total_load(), fr = load > CAP ? 0 : CAP - load, used = 0;
        for (int a = 0; a < NA; a++) used += g.plan[a];
        pf(" Charge projets : %s%d/%d" RST "  → temps libre : %d point(s)   Activités planifiées : %d\n\n", load > CAP ? RED : GRN, load, CAP, fr, used);
        pf(" Prévision de charge (12 prochaines semaines) :\n  ");
        for (int k = 0; k < 12; k++) { int l = 0; for (int i = 0; i < MAXP; i++) if (g.pr[i].used) l += load_at(&g.pr[i], k); pf("%s%d" RST " ", l > CAP ? RED : l >= CAP - 1 ? YEL : GRN, l); }
        pf("\n" HR);
        static const char *eff[NA] = {"bonheur +3, santé +1", "famille +4, bonheur +1,5", "santé +2,5", "relations +, notoriété + (120 €)", "scénario +3 (projet en écriture)", "bonheur +5 (90 €)", "jeu d'acteur +0,3 (150 €)"};
        for (int a = 0; a < NA; a++) pf("  %d. %-20s x%d   %s%s" RST "\n", a + 1, AN[a], g.plan[a], GRY, eff[a]);
        pf(HR "  Numéro = ajouter une unité (0→1→2→3→0) · 0 retour\n  Les points non utilisés sont perdus ; si la charge dépasse %d, tu perds santé, bonheur et famille.\n\n > ", CAP);
        int c = num(); if (c < 1 || c > NA) return;
        g.plan[c - 1] = (g.plan[c - 1] + 1) % 4;
    }
}

/* ---------- Carrière ---------- */
static i64 score(void) { return (g.cash + g.co - g.loan) / 10000 + (i64)(g.fame * 20 + g.prestige * 20 + g.family * 10) + film_count() * 30; }
static void menu_career(void) {
    header("Carrière");
    pf(" Jeu d'acteur %d · écriture %d · réalisation %d\n Meilleur score en salles : %d entrées · patrimoine net : %s · score : %d\n" HR " Filmographie :\n", (int)g.act, (int)g.wri, (int)g.dir, (int)g.best_entries, eur(g.cash + g.co - g.loan), (int)score());
    for(int i=film_count()-1;i>=0;i--) {
        const Filmo *f=film_at(i);
        pf("  %d  %-34s %s\n",f->year,f->t,f->res);
    }
    pause_();
}

/* ---------- Événements aléatoires ---------- */
static int choice2(const char *a, const char *b) { pf("\n  1. %s\n  2. %s\n\n > ", a, b); int c = num(); return c == 2 ? 2 : 1; }
static void random_event(void) {
    int e = rnd(0, 19);
    header("Événement");
    switch (e) {
    case 0:
        pf(BOLD " Invitation sur un plateau télé\n" RST " Une grande émission te propose de venir faire la promo de ta dernière actu.");
        if (choice2("Accepter (notoriété +2, bonheur -2)", "Décliner")== 1) { ADJ(g.fame, 2); ADJ(g.mental, -2); pf(GRN "\n  Passage très drôle, les réseaux adorent.\n" RST); } break;
    case 1:
        pf(BOLD " Souci à l'école\n" RST " L'un de tes enfants a un problème à l'école et ta compagne compte sur toi.");
        if (choice2("Prendre du temps pour lui (famille +8, bonheur -1)", "Laisser ta compagne gérer (famille -6)") == 1) { ADJ(g.family, 8); ADJ(g.mental, -1); } else ADJ(g.family, -6);
        break;
    case 2:
        pf(BOLD " Un ami te demande un prêt\n" RST " Vingt mille euros pour lancer son affaire.");
        if (choice2("Prêter 20 000 € (aucune garantie de remboursement)", "Refuser poliment") == 1 && g.cash >= 20000) { pay_p(-20000, "Prêt à un ami"); ADJ(g.mental, 1); if (chance(40)) { pf(GRN "\n  Il te rembourse plus tard !\n" RST); pay_p(20000, "Remboursement d'un ami"); } } break;
    case 3:
        pf(BOLD " Contrôle fiscal\n" RST " L'administration vérifie ta société.");
        if (choice2("Régler à l'amiable (≈ 15 000 €)", "Prendre un avocat (5 000 €, 50 % de chance de tout éviter)") == 1) pay_p(-15000, "Redressement fiscal");
        else { pay_p(-5000, "Avocat fiscaliste"); if (chance(50)) pf(GRN "\n  Gagné : aucun redressement.\n" RST); else pay_p(-25000, "Redressement fiscal"); } break;
    case 4:
        pf(BOLD " Polémique sur les réseaux\n" RST " Une vieille blague ressort et fait polémique.");
        if (choice2("Publier des excuses (notoriété -1, bonheur -2)", "Ignorer (risque : notoriété -3 ou rien du tout)") == 1) { ADJ(g.fame, -1); ADJ(g.mental, -2); } else if (chance(50)) ADJ(g.fame, -3);
        break;
    case 5:
        pf(BOLD " Grosse grippe\n" RST " Tu es cloué au lit."); ADJ(g.health, -10); ADJ(g.mental, -2); pf("\n\n  Santé -10."); break;
    case 6:
        pf(BOLD " Invitation à un festival\n" RST " Une projection hommage avec tes anciens films.");
        if (choice2("Y aller (3 000 €, notoriété +2, prestige +2)", "Décliner") == 1 && g.cash >= 3000) { pay_p(-3000, "Festival"); ADJ(g.fame, 2); ADJ(g.prestige, 2); g.rel[rnd(0, NC - 1)] += 3; } break;
    case 7:
        pf(BOLD " Anniversaire d'un proche\n" RST " Toute la famille compte sur une belle fête.");
        if (choice2("Organiser une grande fête (1 500 €, famille +10)", "Un simple gâteau (famille +2)") == 1 && g.cash >= 1500) { pay_p(-1500, "Fête de famille"); ADJ(g.family, 10); } else ADJ(g.family, 2);
        break;
    case 8:
        pf(BOLD " Soirée de gala\n" RST " Tout le milieu sera là.");
        if (choice2("Y aller (notoriété +1, réseau +, bonheur -2)", "Rester à la maison (famille +2)") == 1) { ADJ(g.fame, 1); ADJ(g.mental, -2); g.rel[rnd(0, NC - 1)] += 4; } else ADJ(g.family, 2); break;
    case 9:
        pf(BOLD " Bonne surprise fiscale\n" RST " Un trop-perçu d'impôts est remboursé."); pay_p(rnd(2, 8) * 1000, "Remboursement fiscal"); break;
    case 10:
        if (g.rel[0] >= 60) {
            pf(BOLD " Éric Judor t'appelle\n" RST " « On se refait un truc ensemble ? » — il a une idée de film pour le duo.");
            int s = -1; for (int i = 0; i < MAXO; i++) if (!g.of[i].used) { s = i; break; }
            if (s >= 0) { gen_offer(); Offer *o = &g.of[s]; o->type = T_FILM; o->duo = 1; o->dirIdx = 0; o->dirSkill = CT[0].dir; o->script += 8; if (o->script > 95) o->script = 95; o->castpow = 70; o->budget = rnd(25, 70) * 100000LL; o->cachet = (30000 + (i64)g.fame * (i64)g.fame * 40) * 13 / 10; sf(o->title, 48, "Éric & Ramzy : %s", film_title()); scpy(o->partner, "Duo Éric & Ramzy", 28); o->expire = 6; pf(GRN "\n  Une proposition vient d'arriver !\n" RST); }
        } else { pf(BOLD " Journée tranquille\n" RST " Rien de notable cette semaine."); }
        break;
    case 13:
        pf(BOLD " Votre maison a brûlé !\n" RST " Reconstruction : 100 000 €.");
        pay_p(-100000, "Incendie de la maison"); ADJ(g.mental, -12); ADJ(g.family, -8); break;
    case 14:
        if (love_spouse()) { pf(BOLD " Votre femme est morte\n" RST " Un drame frappe la famille."); love_widowed(); }
        else pf(" Aucun conjoint à la maison : rien de particulier."); break;
    case 15:
        pf(BOLD " Vous avez gagné au loto ! Gagnez 1 €\n" RST); pay_p(1, "Gain au loto"); break;
    case 16:
        pf(BOLD " Une marque te contacte\n" RST " On te propose un contrat publicitaire.");
        if (choice2("Accepter (+15 000 €, notoriété +1)", "Refuser") == 1) { pay_p(15000, "Contrat publicitaire"); ADJ(g.fame, 1); } break;
    case 17:
        pf(BOLD " Matériel cassé\n" RST " Une panne coûte 750 € à ta société."); pay_c(-750, "Matériel cassé"); break;
    case 18:
        pf(BOLD " Prix surprise\n" RST " Notoriété +2 et prestige +1."); ADJ(g.fame, 2); ADJ(g.prestige, 1); break;
    case 19:
        pf(BOLD " Le fisc se trompe\n" RST " 5 000 € remboursés."); pay_p(5000, "Trop-perçu fiscal"); break;
    default:
        pf(BOLD " Un fan t'arrête dans la rue\n" RST " Un moment sympa qui remonte le moral."); ADJ(g.mental, 3); break;
    }
    pause_();
}

/* ---------- Fin de partie ---------- */
static void game_over(void) {
    header("Fin de carrière");
    if (g.over == 1) pf(BOLD " Fin de carrière : retraite volontaire ou limite de 100 ans.\n" RST);
    else if (g.over == 2) pf(RED " Ta santé s'est effondrée. Fin de carrière.\n" RST);
    else pf(RED " Faillite personnelle : tes dettes ont eu raison de toi.\n" RST);
    pf("\n Patrimoine net : %s\n Films / projets réalisés : %d\n Notoriété %d · Prestige %d · Famille %d\n " BOLD "Score final : %d" RST "\n", eur(g.cash + g.co - g.loan), film_count(), (int)g.fame, (int)g.prestige, (int)g.family, (int)score());
    pf("\n Merci d'avoir joué !\n"); pause_(); p_exit(0);
}

/* ---------- Rapport hebdomadaire ---------- */
static void weekly_report(void) {
    header("Rapport de la semaine");
    pf(" Entrées perso : " GRN "%s" RST " · dépenses : " RED "%s" RST " · compte : %s · société : %s\n" HR, eur(g.w_in), eur(g.w_out), eur(g.cash), eur(g.co));
    if (!nrep) pf(DIM " Rien de particulier cette semaine.\n" RST);
    for (int i = 0; i < nrep; i++) pf(" %s\n", rep[i]);
    pause_();
}

/* ---------- Démarrage ---------- */
static void title_screen(void) {
    for (;;) {
        pf(CLS BOLD YEL "\n   ██████╗  █████╗ ███╗   ███╗███████╗██╗   ██╗\n   ██╔══██╗██╔══██╗████╗ ████║╚══███╔╝╚██╗ ██╔╝\n   ██████╔╝███████║██╔████╔██║  ███╔╝  ╚████╔╝ \n   ██╔══██╗██╔══██║██║╚██╔╝██║ ███╔╝    ╚██╔╝  \n   ██║  ██║██║  ██║██║ ╚═╝ ██║███████╗   ██║   \n   ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝     ╚═╝╚══════╝   ╚═╝   \n" RST
            BOLD WHT "            S I M U L A T O R\n" RST GRY "   Parodie / fan-game · chiffres = estimations de jeu\n\n" RST);
        pf("   1  Nouvelle partie\n   2  Charger la sauvegarde\n   0  Quitter\n\n > ");
        int c = num();

        if(c==1 || c==2){
            pf("Emplacement (1 à 4, 0 pour revenir) : ");int slot=num();
            if(slot<1 || slot>4)continue;save_slot=slot-1;
            unsigned header;
            if(c==1 && p_load(SAVEFILE,&header,4)){pf("Remplacer la partie de cet emplacement ? 1 Oui / 0 Retour : ");if(num()!=1)continue;}
        }
        if (c == 1) {
            pf("\n   Difficulté :\n   1 Réaliste (patrimoine de départ estimé : 750 000 € perso + 120 000 € société)\n   2 Difficile (peu d'argent, prêt à rembourser)\n   3 Facile (3 M€ perso + 800 k€ société)\n\n > ");
            int d = num(); if (d < 1 || d > 3) d = 1;
            new_game_state(d - 1); pf("Vrais noms ? 1 Oui / 0 Noms parodiques : "); g.season.real_names=num()==1;
            pf("\n   Nom de ta société de production (Entrée = « Ramzy Productions ») : "); rl();
            if (ib[0]) scpy(g.co_name, ib, 32);

            return;
        } else if (c == 2) {
            if(load_save()) {
                g=tmpg; if(!g.biz.init) biz_init(1); market_init();quest_activate();
                love_init(); med_init(); phone_init();
                skip_carry=0; return;
            }
            pf(RED "\n   Aucune sauvegarde valide.\n" RST); pause_();
        } else if (c == 0) p_exit(0);
    }
}

int game_main(void) {
#ifdef _WIN32
    game_directory();
#endif
    p_init();
    rnd_seed(p_seed());
    title_screen();
    for (;;) {
        dashboard();
        if(g.season.tutorial_active)pf("Tutoriel · Fangame parodique non officiel. Ouvre Propositions pour choisir un projet. [T] Passer le tutoriel\n");
        int c = rl();
        if (c == 0 || c == '0') {
            next_week(); weekly_report();
            if (!g.over && chance(30)) random_event();
            if (g.over) game_over();
            save_game();
            continue;
        }
        if (c == 'j' || c == 'J') {   /* passer le temps : de 1 jour à 3 mois */
            pf("\n  Combien de jours passer ? (1 à %d, 7 = une semaine) > ", SKIP_MAX);
            int d = num(); if (d < 1) continue; if (d > SKIP_MAX) d = SKIP_MAX;
            int t = skip_time(d); weekly_report();
            if (!g.over) { int ev = 0; for (int k = 0; k < t; k++) if (chance(30)) ev = 1; if (ev) random_event(); }
            if (g.over) game_over();
            save_game();
            continue;
        }
        switch (c) {
        case 't': case 'T': g.season.tutorial_active=0;save_game();break;
        case '1': menu_projects(); break;
        case '2': menu_offers(); break;
        case '3': menu_company(); break;
        case '4': menu_finance(); break;
        case '5': menu_family(); break;
        case '6': menu_health(); break;
        case '7': menu_network(); break;
        case '8': menu_shop(); break;
        case '9': menu_agenda(); break;
        case 'c': case 'C': menu_career(); break;
        case 's': case 'S': if (save_game()) { pf(GRN "\n  Partie sauvegardée.\n" RST); } else pf(RED "\n  Échec de la sauvegarde.\n" RST); pause_(); break;
        case 'q': case 'Q': save_game(); pf("\n  Sauvegarde automatique effectuée. À bientôt !\n"); p_exit(0); break;
        }
    }
    return 0;
}

#ifdef _WIN32
void mainCRTStartup(void) { ExitProcess((unsigned int)game_main()); }
#else
#ifndef NOMAIN
int main(void) { return game_main(); }
#endif
#endif
