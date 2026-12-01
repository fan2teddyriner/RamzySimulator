/* Gérard : un seul voeu par année civile, application 10 semaines plus tard. */
static const char *GER_OPTS[4] = {"+10 points de vote à un politicien", "-10 points de vote à un politicien", "Production de charme ×2", "+1 000 000 €"};
static int ger_available(void) { return g.gerard.last_year != cur_year(); }
static int ger_request(int type, int who) {
    if (type < 1 || type > 4) return bz(0, "Choix invalide.");
    if (!ger_available()) return bz(0, "Gérard : tu as déjà utilisé ton voeu pour %d.", cur_year());
    if (g.gerard.option) return bz(0, "Un voeu est encore en attente.");
    if (type <= 2 && (who < 0 || who >= NPARTY)) return bz(0, "Choisis un autre politicien (pas toi).");
    /* En cas de candidature de Ramzy, son indice NPARTY n'est jamais proposé. */
    g.gerard.option = type; g.gerard.target = who;
    g.gerard.due_week = g.week + 10; g.gerard.last_year = cur_year();
    return bz(1, "Gérard valide : %s. Effet dans 10 semaines (semaine %d).", GER_OPTS[type - 1], g.gerard.due_week);
}
static void ger_week(void) {
    int op = g.gerard.option;
    if (!op || g.week < g.gerard.due_week) return;
    quest_event(Q_GERARD);
    int who = g.gerard.target;
    if (op <= 2 && who >= 0 && who < NPARTY) {
        float v = op == 1 ? 10.0f : -10.0f;
        g.gerard.polling[who] = fclampf(g.gerard.polling[who] + v, -80.0f, 80.0f);
        msg(MAG "🎩 Gérard : %s (%s) reçoit %s%d points de soutien dans la simulation électorale." RST, cand_name(who), PARTY[who].abbr, v > 0 ? "+" : "", (int)v);
        refresh_polls();
    } else if (op == 3) {
        g.gerard.charm_x2 = 1;
        msg(MAG "🎩 Gérard : ta production passive de charme est désormais doublée !" RST);
    } else if (op == 4) {
        pay_p(1000000, "Cadeau de Gérard : 1 000 000 €");
        msg(MAG "🎩 Gérard : 1 000 000 € viennent d'arriver sur ton compte !" RST);
    }
    g.gerard.option = 0; g.gerard.due_week = 0;
}
