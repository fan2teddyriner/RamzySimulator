/* gui_biz.inc - interface : boîtes de prod, écurie, duo, académie des talents */

/* ---------- Ma société > Boîtes de prod ---------- */
static void co_tab_boites(int x, int y) {
    Biz *b = &g.biz; int emp = b->cotype;
    static int house=-1,page=0;
    if(house>=0){
        panel(x,y,CW,548,house==NCOMP?co_label():COMP[house].name);
        if(btn(x+CW-150,y+10,134,30,"Retour",C_PAN2,1)){house=-1;return;}
        T(x+18,y+62,C_DIM,13,1,"MEMBRE");T(x+382,y+62,C_DIM,13,1,"FIN DU CONTRAT");T(x+675,y+62,C_DIM,13,1,"SALAIRE HEBDOMADAIRE");
        int count=0;
        for(int i=0;i<g.season.count;i++){
            int owner=g.season.owner[i];
            if(!(house<NCOMP && owner==house+1) && !(owner==-1 && (house==NCOMP || (emp && house==b->host))))continue;
            int row=count++-page*9;if(row<0 || row>=9)continue;
            int yy=y+98+row*40;
            T(x+18,yy,C_TXT,15,1,"%s",g.season.people[i].name);
            T(x+382,yy,C_DIM,14,0,"%s",datestr(g.season.expires[i]));
            T(x+675,yy,C_TXT,14,0,"%s",eur(g.season.weekly_pay[i]));
        }
        if(!count)T(x+18,y+106,C_DIM,15,0,"Aucun talent sous contrat.");
        page=cinema_pager(x+18,y+482,page,count,9);return;
    }
    panel(x, y, CW, 134, "MA SITUATION");
    if (emp) {
        const Comp *c = &COMP[b->host];
        T(x + 14, y + 42, C_TXT, 17, 1, "Employé(e) chez %s", c->name);
        T(x + 14, y + 68, C_DIM, 12, 0, "Salaire %s net / an · part de la maison %d %% des recettes", eur((i64)c->salary * 1000), c->share);
        { char tb[200]; sf(tb, 200, "Ta société « %s » reste en sommeil. Tes talents signés te suivent s'ils t'apprécient (relation 55+).", g.co_name); wrap(x + 14, y + 90, 560, C_DIM, 12, 0, tb, 17, 2); }
    } else {
        T(x + 14, y + 42, C_TXT, 17, 1, "Patron(ne) de « %s »", g.co_name);
        T(x + 14, y + 68, C_DIM, 12, 0, "Tu diriges ta société : trésorerie, équipe et recrutements sont à toi.");
        T(x + 14, y + 90, C_DIM, 12, 0, "Tu peux la renommer, ou postuler dans une grande maison (liste ci-dessous).");
    }
    T(x + 600, y + 40, C_DIM, 11, 1, emp ? "NOM DE MA SOCIÉTÉ (quitter la maison et la reprendre / fonder)" : "NOUVEAU NOM (renommer ma société)");
    field(x + 600, y + 58, 354, co_in, 32, g.co_name);
    if (emp) { if (btn(x + 600, y + 96, 354, 30, "Quitter la maison et fonder / reprendre ma société", C_ACC, 1)) { co_refound(co_in); say(bz_ok ? C_GRN : C_RED, "%s", bz_msg); if (bz_ok) co_in[0] = 0; } }
    else if (btn(x + 600, y + 96, 354, 30, "Renommer ma société (5 000 €)", C_ACC, co_in[0] != 0)) { co_refound(co_in); say(bz_ok ? C_GRN : C_RED, "%s", bz_msg); if (bz_ok) co_in[0] = 0; }

    panel(x, y + 146, CW, 402, "MAISONS DE PRODUCTION · POSTULER (profils estimés par le jeu)");
    for (int h = 0; h < NCOMP; h++) {
        const Comp *c = &COMP[h]; int ry = y + 186 + h * 40, here = emp && b->host == h, okf = g.fame >= (float)c->minfame, okp = g.prestige >= (float)c->minprest;
        if (h % 2 == 0) d_rrect(x + 10, ry - 2, CW - 20, 38, 6, 0x1A212Cu);
        T(x + 18, ry + 2, here ? C_GRN : C_TXT, 14, 1, "%s", c->name);
        TF(x + 18, ry + 20, 340, C_DIM, 11, 0, "%s", c->desc);
        T(x + 370, ry + 2, C_DIM, 11, 0, "Financement +%d %% · Qualité +%d · Part maison %d %% · Salaire %d k€/an", c->fin, c->qual, c->share, c->salary);
        T(x + 370, ry + 20, C_DIM, 11, 0, "Dotation %s · exige notoriété", eur((i64)c->grant * 1000));
        T(x + 606, ry + 20, okf ? C_GRN : C_RED, 11, 1, "%d", c->minfame); T(x + 630, ry + 20, C_DIM, 11, 0, "et prestige"); T(x + 696, ry + 20, okp ? C_GRN : C_RED, 11, 1, "%d", c->minprest);
        if(btn(x+724,ry+12,106,23,"Membres",C_PAN2,1)){house=h;page=0;return;}
        char lab[32]; int en = !here && b->join_cd[h] == 0;
        if (here) scpy(lab, "Ta maison", 32); else if (b->join_cd[h]) sf(lab, 32, "Dans %d sem.", b->join_cd[h]); else scpy(lab, "Postuler", 32);
        if (btn(x + CW - 130, ry + 3, 116, 28, lab, C_ACC, en)) { house_join(h); say(bz_ok ? C_GRN : C_RED, "%s", bz_msg); }
    }
}

/* ---------- Ma société > Écurie ---------- */
static void co_tab_ecurie(int x, int y) {
    Biz *b = &g.biz; char t[80]; sf(t, 80, "MON ÉCURIE · %d / %d talents signés", roster_n(), NROS);
    panel(x, y, CW, 548, t);
    int k = 0;
    for (int j = 0; j < NROS; j++) if (b->ros[j].used) {
        Person *q = &b->ros[j]; int col_ = k / 12, row = k % 12, cx = x + 14 + col_ * 478, cy = y + 42 + row * 41; int idx = NC + j;
        d_rrect(cx, cy, 466, 38, 6, k % 2 ? 0x1A212Cu : 0x1F2733u);
        TF(cx + 8, cy + 3, 190, C_TXT, 13, 1, "%s", q->name); if (duo_active() && b->partner == idx) pill(cx + 150, cy + 3, "DUO", C_MAG);
        int mi=market_find(q->name);
        if(mi>=0)TF(cx+8,cy+21,356,C_DIM,11,0,"Fin %s · %s / semaine",datestr(g.season.expires[mi]),eur(g.season.weekly_pay[mi]));
        T(cx + 214, cy + 3, C_DIM, 11, 0, "Notor. %d · Jeu %d · Réal. %d", q->star, q->act, q->dir);
        if (q->age >= q->retire - 2) pill(cx + 340, cy + 2, "RETRAITE", C_YEL);
        int cf = confirm_rel == j + 1;
        if (btn(cx + 378, cy + 8, 82, 24, cf ? "Confirmer" : "Libérer", cf ? C_RED : C_PAN2, 1)) {
            if (cf) { roster_release(j); say(C_YEL, "%s", bz_msg); confirm_rel = 0; } else confirm_rel = j + 1;
        }
        k++;
    }
    if (!k) {
        T(x + 20, y + 60, C_TXT, 15, 1, "Aucun talent signé pour l'instant.");
        wrap(x + 20, y + 90, 700, C_DIM, 13, 0, "Rends-toi à l'Académie des talents : chaque année, 3 signatures (ou suggestions à ton patron si tu es employé). Les talents de ton écurie acceptent toujours tes castings à -40 % de cachet, progressent avec les films et rapportent des commissions.", 20, 4);
    }
    T(x + 14, y + 534 - 14, C_DIM, 11, 0, "Départs en retraite depuis le début : %d · Les talents fidèles (relation 55+) te suivent si tu changes de boîte.", b->retired_n);
}

/* ---------- Réseau : bandeau du duo ---------- */
static void net_duo_strip(int x, int y) {
    Biz *b = &g.biz; panel(x, y, CW, 62, 0);
    T(x + 16, y + 8, C_DIM, 11, 1, "MON DUO");
    if (duo_active()) {
        Person *q = P(b->partner);
        T(x + 16, y + 26, C_MAG, 18, 1, "%s", duo_label());
        T(x + 270, y + 10, C_DIM, 11, 1, "ALCHIMIE"); bar(x + 270, y + 30, 150, 9, (float)q->chem); TR(x + 470, y + 26, C_TXT, 14, 1, "%d", q->chem);
        T(x + 484, y + 12, C_DIM, 11, 0, "%d film(s) en duo", b->nduo); T(x + 484, y + 32, C_DIM, 11, 0, "bonus qualité +%d", duo_bonus());
        if (confirm_brk) {
            T(x + 600, y + 8, C_YEL, 11, 1, "Relation -30, moral et image en baisse. Sûr(e) ?");
            if (btn(x + 600, y + 28, 170, 28, "Oui, rompre", C_RED, 1)) { duo_break(); say(C_YEL, "%s", bz_msg); confirm_brk = 0; }
            if (btn(x + 778, y + 28, 170, 28, "Non", C_PAN2, 1) || k_esc) confirm_brk = 0;
        } else {
            if (btn(x + 600, y + 16, 180, 30, "Changer de partenaire", C_ACC, 1)) { duo_pg = 0; modal = MD_DUO; }
            if (btn(x + 790, y + 16, 160, 30, "Rompre le duo", C_RED, 1)) confirm_brk = 1;
        }
    } else {
        T(x + 16, y + 26, C_TXT, 16, 1, "Solo");
        T(x + 100, y + 29, C_DIM, 12, 0, "Tu avances seul(e) : pas de bonus de duo, mais aucune contrainte.");
        if (b->duo_cool > 0) T(x + 600, y + 22, C_DIM, 12, 0, "Nouveau duo possible dans %d sem.", b->duo_cool);
        else if (btn(x + 780, y + 16, 170, 30, "Former un duo", C_ACC, 1)) { duo_pg = 0; modal = MD_DUO; }
    }
}

/* ---------- Choix du partenaire ---------- */
static void modal_duo(void) {
    int x, y, w = 760, h = 560; modal_box(w, h, "Choisir un partenaire de duo", &x, &y);
    int pool[NC + NROS], n = wz_pool(pool), per = 7, pages = (n + per - 1) / per; if (duo_pg >= pages) duo_pg = pages - 1;
    T(x + 20, y + 56, C_DIM, 12, 0, "L'alchimie (bonus de qualité) se construit film après film. Une rupture récente impose un délai.");
    int r = 0;
    for (int k = duo_pg * per; k < n && r < per; k++, r++) {
        int i = pool[k]; Person *q = P(i); int ry = y + 82 + r * 56, cur = (g.biz.partner == i);
        d_rgrad(x + 20, ry, w - 40, 52, 8, hit(x + 20, ry, w - 40, 52) ? 0x273245u : 0x1D2531u, 0x171E28u); d_rframe(x + 20, ry, w - 40, 52, 8, cur ? C_MAG : 0x2B3546u);
        TF(x + 34, ry + 6, 280, C_TXT, 14, 1, "%s", q->name);
        TF(x + 34, ry + 28, 300, C_DIM, 11, 0, "%s%s · %d ans", i >= NC ? "Mon écurie · " : "", q->job, q->age);
        T(x + 350, ry + 6, C_DIM, 11, 0, "Notoriété %d · Jeu %d · relation %d", q->star, q->act, *RELP(i));
        T(x + 350, ry + 28, C_DIM, 11, 0, "Alchimie %d · chances d'accepter ~%d %%", q->chem, duo_chance(i));
        if (cur) pill(x + w - 150, ry + 16, "PARTENAIRE", C_MAG);
        else if (btn(x + w - 150, ry + 12, 110, 28, "Proposer", C_ACC, !duo_active() && g.biz.duo_cool == 0)) {
            duo_form(i); say(bz_ok ? C_GRN : C_YEL, "%s", bz_msg); if (bz_ok) { modal = MD_NONE; return; }
        }
    }
    if (duo_active()) T(x + 20, y + h - 90, C_YEL, 12, 0, "Tu as déjà un partenaire : romps d'abord le duo (page Réseau).");
    if (pages > 1) {
        if (btn(x + 190, y + h - 54, 120, 34, "« Précédent", C_PAN2, duo_pg > 0)) duo_pg--;
        if (btn(x + 320, y + h - 54, 120, 34, "Suivant »", C_PAN2, duo_pg < pages - 1)) duo_pg++;
        T(x + 454, y + h - 45, C_DIM, 12, 0, "Page %d / %d", duo_pg + 1, pages);
    }
    if (btn(x + 20, y + h - 54, 140, 34, "Fermer", C_PAN2, 1) || close_x(x, y, w)) modal = MD_NONE;
}

/* ---------- Académie des talents ---------- */
static int name_hash(const char *s) { unsigned v = 7; while (*s) v = v * 31 + (unsigned char)*s++; return (int)(v % 3) - 1; }
#include "gui_market.inc"
