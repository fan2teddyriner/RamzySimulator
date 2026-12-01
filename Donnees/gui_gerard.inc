/* Bonus > Gérard : voeu annuel, sélection ciblée et exécution différée. */
static int ger_ui_type = 1, ger_ui_target = 0, ger_ui_pg;
static void page_gerard(void) {
    int x = CX, y = CY; int en = ger_available() && !g.gerard.option;
    static int terminal;
    static char command[48],response[96];
    panel(x, y, CW, 592, terminal ? "GÉRARD · TERMINAL" : "GÉRARD · UN SEUL VOEU PAR AN");
    if(btn(x+CW-144,y+5,130,29,terminal ? "Retour aux vœux" : "Cheat code",terminal ? C_ACC : C_PAN2,1)){
        terminal=!terminal;command[0]=0;response[0]=0;
    }
    if(terminal)tutorial_hint="Saisis ton cheat code et valide avec Entrée.";
    if(terminal){
        d_rrect(x+20,y+56,CW-40,190,8,0x111917);
        T(x+40,y+80,C_GRN,16,1,"Gérard >");
        T(x+40,y+119,C_DIM,14,0,"%s",response[0] ? response : "Saisis un code et appuie sur Entrée.");
        if(!ui_block){
            field(x+40,y+163,CW-220,command,sizeof command,"Commande");
            if(btn(x+CW-164,y+163,123,34,"Exécuter",C_PAN2,1) || k_enter){
                if(seq(command,"chantal")){
                    int result=manor_test_launch();
                    scpy(response,result==1 ? "Manoir lancé." : result==2 ? "Le manoir est déjà ouvert." : "Lancement impossible. Vérifie le dossier Manoir.",sizeof response);
                }else if(seq(command,"dictateur")){
                    scpy(response,presidential_cheat() ? "Code activé pour le prochain premier tour." : "Ce code fonctionne pendant ta campagne présidentielle.",sizeof response);
                }else scpy(response,"Commande inconnue.",sizeof response);
                command[0]=0;
            }
        }
        return;
    }
    T(x + 20, y + 48, C_TXT, 21, 1, "Le coup de pouce de Gérard");
    T(x + 20, y + 77, C_DIM, 13, 0, "1 seul choix par année civile · tous les effets arrivent 10 semaines après la demande.");
    if (g.gerard.option) {
        T(x + 20, y + 111, C_YEL, 15, 1, "Voeu en attente : %s", GER_OPTS[g.gerard.option - 1]);
        T(x + 20, y + 139, C_DIM, 14, 0, "Semaine d'effet : %d · dans %d semaine(s)", g.gerard.due_week,
            g.gerard.due_week > g.week ? g.gerard.due_week - g.week : 0);
    } else if (!en) {
        T(x + 20, y + 111, C_YEL, 15, 1, "Choix déjà utilisé en %d. Reviens l'année suivante !", g.gerard.last_year);
    } else T(x + 20, y + 111, C_GRN, 15, 1, "Gérard attend ton choix pour %d.", cur_year());
    T(x + 20, y + 177, C_DIM, 12, 1, "CHOISIS UN POUVOIR");
    for (int i = 0; i < 4; i++) {
        int ry = y + 207 + i * 67;
        if (btn(x + 20, ry, 425, 51, GER_OPTS[i], ger_ui_type == i + 1 ? C_ACC : C_PAN2, 1)) ger_ui_type = i + 1;
        T(x + 30, ry + 55, C_DIM, 10, 0, i < 2 ? "Cible : autre candidat de la simulation (jamais Ramzy)" : i == 2 ? "Production passive du Dating Sim : bonus permanent ×2" : "Ajout de 1 000 000 € au compte personnel");
    }
    panel(x + 463, y + 174, CW - 484, 362, ger_ui_type <= 2 ? "CHOISIR UN CANDIDAT" : "EFFET CHOISI");
    if (ger_ui_type <= 2) {
        for (int r = 0; r < 8; r++) {
            int idx = ger_ui_pg * 8 + r; if (idx >= NPARTY) break;
            int ry = y + 212 + r * 34;
            char label[120]; sf(label, 120, "%s · %s", cand_name(idx), PARTY[idx].abbr);
            if (btn(x + 475, ry, 452, 29, label, ger_ui_target == idx ? C_ACC : C_PAN2, 1)) ger_ui_target = idx;
        }
        if (btn(x + 490, y + 493, 100, 28, "Précédents", C_PAN2, ger_ui_pg > 0)) ger_ui_pg--;
        if (btn(x + 603, y + 493, 100, 28, "Suivants", C_PAN2, ger_ui_pg < (NPARTY - 1) / 8)) ger_ui_pg++;
        T(x + 746, y + 497, C_DIM, 12, 0, "Page %d / %d", ger_ui_pg + 1, (NPARTY + 7) / 8);
    } else {
        T(x + 483, y + 232, C_TXT, 16, 1, "%s", ger_ui_type == 3 ? "Charme doublé" : "Million d'euros");
        wrap(x + 483, y + 270, 420, C_DIM, 13, 0,
            ger_ui_type == 3 ? "Tu multiplieras par deux ta production automatique de charme. Les clics manuels ne changent pas." : "Le compte personnel reçoit 1 000 000 € exactement au terme des 10 semaines.", 18, 5);
    }
    if (btn(x + 20, y + 547, 450, 33, "VALIDER MON UNIQUE VOEU DE L'ANNÉE", C_GRN, en)) {
        ger_request(ger_ui_type, ger_ui_target);
        say(bz_ok ? C_GRN : C_YEL, "%s", bz_msg);
    }
    T(x + 492, y + 559, C_DIM, 11, 0, "Effets calculés uniquement dans cette partie.");
}
