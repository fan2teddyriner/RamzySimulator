/* economy.inc - macroéconomie fictive persistante : prix, dette, croissance.
 * Simulation simplifiée. Les chiffres ne prétendent pas prédire l'économie réelle. */
static float eco_clip(float v, float lo, float hi) { return v<lo?lo:v>hi?hi:v; }
static void economy_init(void) {
    if (g.eco.init) return;
    g.eco.init = 1;
    g.eco.party = 7;       /* majorité centriste par défaut dans la fiction */
    g.eco.gdp = 3000.0f;  /* Md€ */
    g.eco.debt = 3420.0f; /* Md€ */
    g.eco.infl = 2.1f;    /* variation des prix annualisée, % */
    g.eco.deficit = 5.2f; /* % PIB */
    g.eco.growth = 1.1f;  /* croissance réelle annualisée, % */
    g.eco.price_index = 1.0f;
    /* Lors de la lecture d'une sauvegarde ancienne, reprendre les chiffres du mandat
       ou le dernier parti vainqueur au lieu de réinitialiser l'histoire politique. */
    if (g.pol.vyear > 0 && g.pol.vwin >= 0 && g.pol.vwin < NPARTY) g.eco.party = g.pol.vwin;
    if (g.pres.active && g.pres.gdp > 0) {
        g.eco.gdp = g.pres.gdp; g.eco.debt = g.pres.debt;
        g.eco.infl = g.pres.infl; g.eco.deficit = g.pres.deficit;
        g.eco.growth = g.pres.growth;
    }
}
static void economy_sync(void) {
    if (!g.eco.init) economy_init();
    if (!g.pres.active) return;
    g.eco.gdp = g.pres.gdp;
    g.eco.debt = g.pres.debt;
    g.eco.infl = g.pres.infl;
    g.eco.deficit = g.pres.deficit;
    g.eco.growth = g.pres.growth;
}
static void economy_week(void) {
    if (!g.eco.init) economy_init();
    if (g.pres.active) economy_sync();
    else {
        /* Chaque victoire présidentielle adverse modifie la direction du budget.
         * Moyennes de jeu, PAS des estimations de dirigeants ou partis réels. */
        static const signed char fiscal[NPARTY] = {3,3,2,3,1,2,1,0,-1,-2,-2,0,1,0,0,1,0,0,0};
        int party = g.eco.party;
        if (party < 0 || party >= NPARTY) party = 7;
        float f = (float)fiscal[party];
        float target_def = 4.5f + 0.7f * f + 0.025f * (g.eco.debt / g.eco.gdp * 100.0f - 110.0f);
        target_def += g.eco.shock * 0.30f;
        g.eco.deficit = eco_clip(g.eco.deficit * 0.985f + target_def * 0.015f, -1.0f, 14.0f);
        float target_growth = 1.3f + 0.13f * f - 0.13f * (g.eco.deficit - 5.0f) - 0.015f * (g.eco.debt / g.eco.gdp * 100.0f - 110.0f);
        g.eco.growth = eco_clip(g.eco.growth * 0.982f + target_growth * 0.018f, -4.0f, 5.0f);
        float target_infl = 1.8f + 0.14f * f + 0.19f * (g.eco.deficit - 4.5f) + g.eco.shock;
        g.eco.infl = eco_clip(g.eco.infl * 0.97f + target_infl * 0.03f, -1.0f, 12.0f);
        if (chance(2)) g.eco.shock += ((float)rnd(-35, 42) / 100.0f);
        g.eco.shock *= 0.982f;
        /* Md€ : déficit annuel réparti par semaine ; PIB nominal corrigé de l'inflation. */
        g.eco.debt += g.eco.gdp * g.eco.deficit / 5200.0f;
        g.eco.gdp *= 1.0f + (g.eco.growth + g.eco.infl) / 5200.0f;
        if (g.eco.debt < 0) g.eco.debt = 0;
    }
    /* Prix courants : l'inflation influence aussi les frais de vie et de société. */
    g.eco.price_index *= 1.0f + g.eco.infl / 5200.0f;
    g.eco.price_index = eco_clip(g.eco.price_index, 0.4f, 12.0f);
    g.eco.weeks++;
}
