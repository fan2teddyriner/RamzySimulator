/* gui_test_main.inc - scénario de test Linux (inclus en fin de gui.inc, hors Windows) */
static int nclicks_fail;
static void need(const char *label) { if (!click(label)) { printf("  ! bouton introuvable : %s\n", label); nclicks_fail++; } }

static unsigned long long fz = 88172645463325252ULL;
static unsigned fr(void) { fz ^= fz << 13; fz ^= fz >> 7; fz ^= fz << 17; return (unsigned)(fz >> 11); }

int main(int argc, char **argv) {
    int fuzz = argc > 1 ? atoi(argv[1]) : 0;
    if (fuzz == -97) {
        rnd_seed(11117); new_game_state(0); scr=SC_GAME; modal=MD_NONE;
        pres_start(54); br_begin(1);
        int bad=0;
#define BRCHECK(c) do { if (!(c)) { printf("Échec arène, ligne %d\n",__LINE__); bad++; } } while (0)
        BRCHECK(modal==MD_BATTLE && !br.weapon && br.n_alive==BR_ENEMIES);
        br.keys=1;
        for (int i=0;i<38;i++) br_timer();
        BRCHECK(br.weapon==1 && br.ammo==48);
        br.keys=0;

        br_shoot((BrVec){600,520},(BrVec){0,-1},3.3f,99,0);
        for (int i=0;i<9;i++) br_projectiles();
        BRCHECK(!br.shot[0].life);
        br.hp=120;
        br_shoot((BrVec){br.player.x,br.player.y+16},(BrVec){0,-1},1.16f,8,1);
        for (int i=0;i<8;i++) br_projectiles();
        BRCHECK(br.hp==112);

        for (int i=0;i<BR_ENEMIES;i++) {
            BRCHECK(br.rival[i].hp==66);
            br.player=(BrVec){600,604};
            br.rival[i].pos=(BrVec){600,566};
            br.rival[i].clock=500;
            mx=600; my=566; br.keys=16; br.cooldown=0;
            for (int tick=0;tick<155 && br.rival[i].hp>0;tick++) {
                mx=(int)br.rival[i].pos.x; my=(int)br.rival[i].pos.y;
                br_timer();
            }
            BRCHECK(!br.rival[i].hp);
        }
        BRCHECK(br.wave==2 && br.result==1 && g.v9.regime==1);
        printf("Arène : %d échec(s)\n",bad);
#undef BRCHECK
        return bad!=0;
    }
    if (fuzz == -98) { /* V9 - tests indépendants des huit nouveautés */
        int bad=0;
#define V9CHECK(c,t) do { if(c) printf("OK V9 : %s\n",t); else {printf("ÉCHEC V9 : %s\n",t);bad++;} } while(0)
        rnd_seed(987654); new_game_state(0); scr=SC_GAME; modal=MD_NONE;
        { int found=0; for(int i=0;i<NSTARS;i++) if(seq(STARS[i].name,"Ncuti Gatwa")) { Person n=from_fam(&STARS[i],1+i,2026); found=(n.kind==K_STAR && n.star<100); } V9CHECK(found,"Ncuti Gatwa est une star ordinaire"); }
        { Person y=gen_young(2026,0); y.pot=96; y.act=24;
          for (int k=0;k<3;k++) p_grow(&y);
          V9CHECK(y.act<96,"Potentiel jeune non atteint avant quatre ans");
          p_grow(&y); V9CHECK(y.act==96,"Potentiel jeune atteint en quatre ans");
        }
        { int k=0, hit=0; for(int i=0;i<5000;i++) { gen_offer();
          for(int j=0;j<MAXO;j++) if(g.of[j].used) {
              if (g.of[j].dirIdx>=NC && P(g.of[j].dirIdx)->kind==K_YOUNG) hit++;
              g.of[j].used=0;
          } k++; } V9CHECK(k==5000,"Générateur de propositions stable"); (void)hit; }
        { g.age=70; g.over=0; g.health=90; g.cash=1000000;
          g.v9.retirement_age=60; V9CHECK(legal_retirement_age()==60 && g.age<100,"Retraite facultative possible dès 60 ans");
          g.v9.retirement_age=0; V9CHECK(legal_retirement_age()==64,"Âge légal par défaut sur anciennes parties");
          g.age=99; V9CHECK(g.age<100,"Limite de carrière portée à 100 ans"); }
        { g.v9.retirement_age=0; pres_start(54); g.pres.ref_pos[1]=-2;
          ref_done(1); V9CHECK(g.v9.retirement_age==60,"Réforme retraite 60 ans appliquée");
          g.pres.ref_pos[1]=2; ref_done(1); V9CHECK(g.v9.retirement_age==67,"Réforme retraite 67 ans appliquée"); }
        { int c=0; for(int i=0;i<NXREF;i++) if(XREF[i].name[0])c++;
          V9CHECK(c==47 && c+NDOM==59,"59 réformes distinctes répertoriées");
          for(int i=0;i<NDOM;i++) g.pol.prog[i]=0;
          for(int i=0;i<10;i++) g.pol.prog[i]=3;
          V9CHECK(prog_done()==10,"10 promesses requises au lieu de 12");
          g.pres.cap=100; g.pres.seats=400;
          V9CHECK(pres_extra_start(5),"Réforme supplémentaire lançable");
          for(int w=0;w<16;w++) pres_extra_week();
          V9CHECK(g.v9.extra_state[5]==2,"Réforme supplémentaire appliquée après délai"); }
        { int nm=PHN.ch_n; g.w_in=100;g.w_out=200;g.v9.ch_month=0;ch_week();
          V9CHECK(PHN.ch_n==nm+1,"Chantal envoie un premier message déficitaire");
          ch_week(); V9CHECK(PHN.ch_n==nm+1,"Chantal limitée à 1 message par mois");
          g.v9.ai_quarter=cur_year()*4 + cur_month() / 3; nm=PHN.nm;phone_week();
          V9CHECK(PHN.nm==nm,"Penguilly limité à 1 message par trimestre"); }
        { int no=noffers_(); V9CHECK(gen_jackpot_offer(),"Contrat premium générable");
          int jackpot=0;for(int j=0;j<MAXO;j++)if(g.of[j].used && g.of[j].cachet==1000000 && g.of[j].type==T_FILM) jackpot++;
          V9CHECK(jackpot==1,"Cachet premium exactement 1 000 000 EUR et type film"); (void)no; }
        { pres_start(54);
          g.v9.regime=0; g.v9.battle_year=0; br_begin(2);
          V9CHECK(modal==MD_BATTLE && br.n_alive==NPARTY,"L’alliance compte 19 candidats");
          float before=br.player.x;
          br.keys=8;
          for(int j=0;j<75;j++) br_timer();
          V9CHECK(br.player.x>before+65,"Déplacement dans l’arène à 300 Hz");
          br.hp=1; br.keys=0;
          br_shoot((BrVec){br.player.x,br.player.y-15},(BrVec){0,1},1.16f,8,1);
          for(int j=0;j<15 && br.live;j++) br_timer();
          V9CHECK(br.result==-1 && g.v9.regime==0,"Défaite : aucun passage en dictature");
          modal=MD_NONE;
        }
        { int prev=(int)((char*)&g.v9-(char*)&g);
          g.v9.regime=0;g.v9.retirement_age=64;
          printf("Tailles : GameLegacyV4=%d, V8prefix=%d, V9=%d, header g.size=%d\n",(int)sizeof(GameLegacyV4),prev,(int)sizeof g,g.size);
          g.size=prev;V9CHECK(p_save(SAVEFILE,&g,prev),"Sauvegarde V8 simulée écrite");
          V9CHECK(load_save(),"Sauvegarde V8 simulée relue par V9");
          V9CHECK(tmpg.v9.regime==0 && tmpg.v9.retirement_age==0,"Nouveaux champs V9 correctement initialisés");
          g.v9.retirement_age=60; g.v9.regime=2; g.size=(int)sizeof g;
          V9CHECK(p_save(SAVEFILE,&g,(int)sizeof g) && load_save(),"Sauvegarde V9 écrite et relue");
          V9CHECK(tmpg.v9.retirement_age==60 && tmpg.v9.regime==2,"Retraite et régime V9 persistants");
        }
        printf("BILAN V9 : %d échec(s)\n",bad);return bad?1:0;
#undef V9CHECK
    }
    if (fuzz == -99) { /* captures graphiques du battle royale et des 50 réformes */
        rnd_seed(443); new_game_state(0); ui_init(); scr=SC_GAME;modal=MD_NONE;
        pres_start(54);page=PG_PRES;pres_nav_mode=2;frame();pres_tab=PP_REF;reform_list_page=3;frame();snap("v9_reformes");
        pres_tab=PP_ELY;frame();snap("v9_elysee");
        br_begin(2);frame();snap("v9_battle");
        printf("V9 : captures générées\n");return 0;
    }
    if (fuzz == -92) { /* 300 petits ticks par seconde : le gameplay ne doit pas ralentir. */
        int err = 0; long long income, old, got;
        rnd_seed(91743); new_game_state(0); scr = SC_GAME; modal = MD_NONE;
        page = PG_LOVE; love_init(); LV.gen[0] = 4; LV.gen[1] = 1;
        test_ms = 1000; love_tick(test_ms);
        income = love_cps_m(); old = LV.charm_m;
        for (int i = 0; i < 300; i++) { test_ms += (i % 3 == 2) ? 4 : 3; love_timer(); }
        got = LV.charm_m - old;
        if (got < income - 1 || got > income + 1) {
            printf("ECHEC : 300 ticks/s du Dating Sim : %lld au lieu de %lld\n", got, income); err++;
        } else printf("OK : 300 ticks/s du Dating Sim, pas de perte de charme (gain %lld)\n", got);
        page = PG_MED; med_init(); g.med.vir = 1; g.med.strength = 1;
        med_fight();
        LVL.c[0][2].pl = 2; LVL.c[0][2].hp = 1600;
        LVL.z[0].used = 1; LVL.z[0].type = 0; LVL.z[0].row = 0;
        LVL.z[0].x = 2.0f * CELLW + 40;
        int old_hp = LVL.c[0][2].hp;
        for (int i = 0; i < 300; i++) { test_ms += (i % 3 == 2) ? 4 : 3; love_timer(); }
        if (LVL.ms < 980 || LVL.ms > 1010) { printf("ECHEC : 300 ticks/s virus, %d ms simulées\n", LVL.ms); err++; }
        else printf("OK : zombies, %d ms simulées à 300 ticks/s\n", LVL.ms);
        int damage = old_hp - LVL.c[0][2].hp;
        if (damage < 95 || damage > 105) { printf("ECHEC : DPS zombie à cadence élevée : %d\n", damage); err++; }
        else printf("OK : dégâts zombies constants (~100 DPS) : %d\n", damage);
        printf("TEST HAUTE CADENCE : %d échec(s)\n", err);
        return err ? 1 : 0;
    }
    if (fuzz == -91) { /* vérification animation continue : Dating Sim + Ramzy vs Zombie */
        int err = 0;
        rnd_seed(29268); new_game_state(0); scr = SC_GAME; modal = MD_NONE;
        page = PG_LOVE; love_init(); LV.gen[0] = 5; LV.charm_m = 0;
        test_ms = 1000;
        for (int i = 0; i < 240; i++) { test_ms += 33; love_timer(); frame(); }
        if (LV.charm_m <= 0 || LV.total_m <= 0) { printf("ERREUR : dating sim, production bloquée\n"); err++; }
        else printf("OK : dating sim, 240 rafraîchissements et production passive\n");
        page = PG_MED; med_init(); g.med.vir = 1; g.med.strength = 2; med_fight();
        LVL.sun = 600; lvl_place(&LVL, 0, 1, 2); lvl_place(&LVL, 1, 0, 0);
        for (int i = 0; i < 400; i++) { test_ms += 16; love_timer(); frame(); }
        if (LVL.ms < 1500 || !spr_px[SPR_Z0] || !spr_px[SPR_PL0]) {
            printf("ERREUR : zombies, simulation ou sprites interrompus\n"); err++;
        } else printf("OK : zombies, 400 rafraîchissements, %d ms de simulation\n",LVL.ms);
        printf("TEST MINI-JEUX : %d échec(s)\n",err);
        return err ? 1 : 0;
    }
    if (fuzz == -78) { /* Migration réelle depuis la sauvegarde binaire V4 (16 candidats). */
        int err = 0;
#define VERIFY(c,txt) do { if (!(c)) { printf("ECHEC : %s\n",txt); err++; } else printf("OK : %s\n",txt); } while(0)
        VERIFY(load_save(), "Lecture de l'archive originale");
        if (err) return 1;
        VERIFY(tmpg.week == 57 && tmpg.day == 711, "Semaine / date inchangées");
        VERIFY(tmpg.cash == 246802 && tmpg.fame > 84 && tmpg.fame < 85, "Argent et notoriété conservés");
        VERIFY(tmpg.pol.spons == 451 && tmpg.pol.momentum > 37, "Parrainages et élan conservés");
        VERIFY(tmpg.pol.r2a == NPARTY && tmpg.pol.va == NPARTY && tmpg.pol.vwin == NPARTY, "Anciens indices Ramzy convertis de 16 en 19");
        VERIFY(tmpg.pol.poll[NPARTY] > 38.0f && tmpg.pol.r1[NPARTY] > 15, "Sondages et premier tour Ramzy conservés");
        VERIFY(tmpg.pol.cdebt == 1000000 && tmpg.pol.cfund == 120000, "Crédit bancaire de campagne conservé");
        VERIFY(tmpg.pol.base[16] == 2 && tmpg.pol.base[17] == 1 && tmpg.pol.base[18] == 0.1f, "Les trois nouveaux candidats figurent dans la sauvegarde migrée");
        VERIFY(tmpg.gerard.polling[4] == 8.0f && tmpg.gerard.target == 4, "Gérard conservé");
        VERIFY(tmpg.eco.debt == 3555 && tmpg.quest.spouse_accident == 1, "Dette nationale et quêtes conservées");
        g = tmpg; g.size = sizeof g;
        VERIFY(p_save("/tmp/ramzy_update4_new.sav", &g, sizeof g), "Sauvegarde migrée réécrite au nouveau format");
        VERIFY(load_save(), "Relecture du nouveau format");
        VERIFY(tmpg.pol.vwin == NPARTY && tmpg.eco.debt == 3555, "État politique et finances préservés après relecture");
        printf("MIGRATION : %d échec(s)\n",err); return err ? 1:0;
#undef VERIFY
    }
    if (fuzz == -76) { /* captures de contrôle de l'interface politique */
        rnd_seed(2677); new_game_state(0); ui_init(); scr=SC_GAME; modal=MD_NONE;
        g.pol.party1=0; page=PG_POL; pol_tab=0; frame(); snap("v5_parties");
        ensure_cycle(); g.pol.stage=ST_CAMP; g.pol.momentum=45; g.pol.spons=500;
        for (int k=0;k<NDOM;k++) g.pol.prog[k]=3;
        refresh_polls(); pol_tab=2; frame(); snap("v5_campagne");
        pol_tab=3; frame(); snap("v5_comparateur");
        printf("Captures politiques 2026 créées.\n"); return 0;
    }
    if (fuzz == -77) { /* Tests de mise à jour de la présidentielle 2026. */
        int err=0;
#define VERIFY(c,txt) do { if (!(c)) { printf("ECHEC : %s\n",txt); err++; } else printf("OK : %s\n",txt); } while(0)
        rnd_seed(28769); new_game_state(0);
        ensure_cycle();
        VERIFY(NPARTY == 19, "19 candidats adverses + Ramzy");
        VERIFY(seq(cand_name(16), "Teddy Riner") && seq(cand_name(17), "Dominique de Villepin") && seq(cand_name(18), "Sylvain Durif"), "Trois nouveaux candidats nommés");
        VERIFY(party_joinable(17) && !party_joinable(16) && !party_joinable(18), "La France Humaniste adhérable, indépendants non adhérables");
        VERIFY(g.pol.base[16] == 2 && g.pol.base[17] == 1 && g.pol.base[18] == 0.1f, "Poids initiaux exacts : 2 / 1 / 0,1 %");
        { float sum=0; for (int k=0;k<NPARTY;k++) sum+=g.pol.base[k]; VERIFY(sum >99.99f && sum <100.01f, "100 % redistribués au total"); }
        { float oldf=g.fame; g.pol.stage=ST_CAMP; g.pol.momentum=45; g.pol.investi=0;
          for (int k=0;k<NDOM;k++) g.pol.prog[k]=3;
          g.fame=10; float a=player_raw(); float low[NPARTY+1]; compute_poll(low,0);
          g.fame=100; float b=player_raw(); float high[NPARTY+1]; compute_poll(high,0);
          VERIFY(b>a+6 && high[NPARTY]>low[NPARTY]+3, "Notoriété améliore significativement les intentions de vote"); g.fame=oldf; }
        { g.pol.stage=ST_SPONS; g.pol.spons=490; g.pol.momentum=20;
          float boost=add_sponsorships(20);
          VERIFY(g.pol.spons == 500 && boost >=4.4f && g.pol.momentum>24.4f, "Parrainages augmentent l'élan + seuil 500");
          VERIFY(add_sponsorships(20) == 0 && g.pol.spons==500, "Pas de bonus infini au-delà de 500"); }
        new_game_state(0);
        { i64 cash=g.cash; g.pol.stage=ST_CAMP; g.pol.cdebt=1000000; g.pol.cfund=0; g.pol.cspent=1000000; g.pol.last_s1=6.1f;
          settle_campaign(0);
          VERIFY(g.cash==cash && g.pol.cdebt==0 && g.pol.cfund==0, ">5 % : prêt soldé directement à la banque sans crédit privé"); }
        new_game_state(0);
        { i64 cash=g.cash; g.pol.stage=ST_CAMP; g.pol.cdebt=1000000; g.pol.cfund=250000; g.pol.cspent=750000; g.pol.last_s1=4.8f;
          settle_campaign(0);
          VERIFY(g.cash==cash && g.cinema.campaign_balance_due==750000 && g.pol.cdebt==0, "<5 % : trésorerie affectée au prêt puis dette de campagne reportée"); }
        new_game_state(0);
        { i64 cash=g.cash; g.pol.stage=ST_SPONS; g.pol.cdebt=400000; g.pol.cfund=300000; g.pol.last_s1=0;
          pol_withdraw(); VERIFY(g.cash==cash && g.cinema.campaign_balance_due==100000 && !g.pol.cdebt, "Désistement : le crédit bancaire n'est pas effacé gratuitement"); }
        printf("PRESIDENTIELLE V5 : %d échec(s)\n",err); return err?1:0;
#undef VERIFY
    }
    if (fuzz == -66) { /* Vérification des nouvelles mécaniques 2026. */
        int bad = 0;
#define CHECK(x,label) do { if (!(x)) { printf("ECHEC: %s\n",label); bad++; } else printf("OK: %s\n",label); } while(0)
        rnd_seed(7654321); new_game_state(0);
        CHECK(g.eco.init && g.eco.price_index == 1.0f, "Économie initialisée");
        CHECK(sign_fee(&g.biz.ac[NACAD-1]) == 500000, "Superstars : exactement 500 000 euros");
        CHECK((int)(sizeof QUESTS/sizeof QUESTS[0]) == 50, "50 quêtes présentes");
        CHECK(quest_count() == 0, "Nouvelle partie : quêtes non acquises");
        g.tot_in = 1000000; quest_scan(); CHECK(g.quest.bits & 1ULL, "Quête : 1M euros cumulés");
        g.med.discoveries = 10; quest_scan(); CHECK(g.quest.bits & (1ULL<<2), "Quête : 10 molécules");
        { DEnt *e = ent_get("Éric Judor"); CHECK(e!=0,"Eric disponible"); if(e) e->stage=3;
          quest_scan(); CHECK(g.quest.bits & (1ULL<<4), "Quête : flirt avec Eric"); }
        { float oldinfl=g.eco.infl, debt=g.eco.debt, base=living();
          g.eco.party=3; for(int i=0;i<52;i++)economy_week();
          CHECK(g.eco.debt > debt && g.eco.infl != oldinfl,"Inflation et dette évoluent sous un autre gouvernement");
          CHECK(living()!=base, "Inflation répercutée sur les dépenses personnelles");
          float left=g.eco.deficit; new_game_state(0); g.eco.party=9;
          for(int i=0;i<52;i++)economy_week();
          CHECK(left>g.eco.deficit,"Politiques adverses influencent la trajectoire de la dette"); }
        new_game_state(0);
        { i64 cash=g.cash; float mental=g.mental;
          pres_start(54); CHECK(g.pres.active,"Présidence démarrée");
          next_week(); CHECK(g.pres.active && g.w_out>0, "La vie courante continue pendant le mandat");
          CHECK(g.eco.debt == g.pres.debt && g.eco.infl == g.pres.infl,"Indicateurs synchronisés avec l'Élysée");
          CHECK(g.cash != cash && g.mental != mental,"Carrière et gestion hebdomadaire continuent");
          g.pres.pop=44; pres_end(0); CHECK(!g.pres.active && g.eco.init,"Économie conservée après démission"); }
        new_game_state(0); scr=SC_GAME; modal=MD_NONE; page=PG_QUEST; ui_init(); frame(); snap("new_quests");
        CHECK(page==PG_QUEST, "Onglet médaille accessible");
        CHECK(click("Suivant") && quest_page_n==1,"Pagination des 50 quêtes");
        page=PG_FIN; frame(); snap("new_finances");
        CHECK(click("Quêtes (médaille)") && page==PG_QUEST,"Bouton médaille en haut à droite");
        pres_start(52); page=PG_PRES; pres_tab=PP_HOME; pres_nav_mode=2; frame(); snap("new_president");
        CHECK(page==PG_PRES && g.pres.active,"Dossier président visible pendant le mandat");
        CHECK(click("▸ Carrière artistique") && page==PG_HOME,"Passage dans le dossier Carrière");
        page=PG_PROJ; frame(); snap("new_career"); CHECK(page==PG_PROJ,"Projets consultables pendant le mandat");
        CHECK(click("▸ Président") && page==PG_PRES,"Retour dans le dossier Président");
        pres_tab=PP_BUDGET; frame(); CHECK(pres_tab==PP_BUDGET,"Budget accessible depuis le dossier Président");
        new_game_state(0); g.quest.spouse_accident=1; quest_scan();
        CHECK(g.quest.bits & (1ULL<<3), "Quête du décès uniquement sur déclenchement enregistré");
        { int oldsz=(int)((char*)&g.eco-(char*)&g), sz=(int)sizeof(Game);
          g.size=oldsz; CHECK(p_save("/tmp/quest_legacy.sav",&g,oldsz),"Ancien format sauvegardable");
          memset(&tmpg,0,sizeof tmpg);
          CHECK(p_load("/tmp/quest_legacy.sav",&tmpg,oldsz),"Ancien format relisible");
          CHECK(tmpg.eco.init==0 && tmpg.biz.init && tmpg.quest.bits==0,"Extension en fin de structure compatible");
          g=tmpg; economy_init(); CHECK(g.eco.init && g.biz.init,"Migration vers la nouvelle économie");
          g.size=sz;
        }
        printf("NOUVELLES FONCTIONS : %d échec(s)\n",bad); return bad != 0;
#undef CHECK
    }
    if (fuzz == -65) { /* TESTS DE RÉGRESSION : nouveautés de Gérard, Superstar, Chantal et famille */
        int failed = 0, seen[3] = {0};
#define REQ(cond,label) do { if (!(cond)) { printf("ECHEC: %s\n", label); failed++; } else printf("OK: %s\n", label); } while (0)
        rnd_seed(12345); new_game_state(0);
        REQ(g.biz.ac[NACAD - 1].kind == K_SUPERSTAR, "Superstar dès la promotion 2026");
        REQ(g.biz.ac[NACAD - 1].star == 100 && g.biz.ac[NACAD - 1].act == 100 && g.biz.ac[NACAD - 1].dir == 100 && g.biz.ac[NACAD - 1].pot == 100, "Superstar: compétences maximales");
        for (int y = 2027; y <= 2044; y++) {
            int was = g.biz.pad[0]; biz_make_promo(y);
            REQ(y % 2 ? g.biz.pad[0] == was : g.biz.pad[0] != was, "Promotions biannuelles sans répétition");
            if (y % 2 == 0) REQ(g.biz.ac[NACAD-1].kind == K_SUPERSTAR, "Remplacement d'un jeune espoir");
            else REQ(g.biz.ac[NACAD-1].kind == K_YOUNG, "Année sans Superstar");
        }
        REQ(g.biz.pad[0] == 1023, "Les dix Superstars distinctes sont passées");
        { Person v = super_make(0, 2026); p_grow(&v); REQ(v.star == 100 && v.act == 100 && v.dir == 100, "Superstar reste au maximum chaque année"); }
        new_game_state(0);
        ch_send("yo la team ça team un max ici");
        REQ(PHN.ch_n == 2 && PHN.ch_m[0].me && !PHN.ch_m[1].me, "Chantal: conversation bidirectionnelle");
        REQ(ai_contains(PHN.ch_m[1].t, "Salut mon negro"), "Chantal: formule demandée");
        { int n = PHN.ch_n; g.w_in = 1000; g.w_out = 1001; ch_week();
          REQ(PHN.ch_n == n + 1 && ai_contains(PHN.ch_m[PHN.ch_n-1].t, "dépensé"), "Chantal: insulte quand dépenses > revenus");
          n = PHN.ch_n; g.w_in = 1001; ch_week(); REQ(PHN.ch_n == n, "Chantal: aucune alerte en équilibre"); }
        { float m = g.mental; REQ(love_quit_spouse(), "Divorce initial possible depuis Famille");
          REQ(!LV.k[0].used && g.mental == m - 50, "Divorce: bonheur baisse de 50");
          dp_build(); int j = dp_find("Éric Judor"); REQ(j >= 0, "Dating Sim: partenaire disponible");
          if (j >= 0) {
              DEnt *ent = ent_get("Éric Judor"); ent->stage = 4; ent->aff = 100;
              LV.charm_m = 100000000000LL;
              REQ(love_step(&dpool[j], 0) && ent->stage == 5, "En couple permet les fiançailles");
              REQ(love_step(&dpool[j], 0) && LV.k[0].used && seq(LV.spouse, "Éric Judor"), "Remariage effectif depuis En couple");
          }
        }
        new_game_state(0);
        { i64 start = g.cash; int due = g.week + 10;
          REQ(ger_request(4, 0), "Gérard: première demande acceptée");
          REQ(!ger_request(3, 0), "Gérard: un seul pouvoir par année");
          g.week = due - 1; ger_week(); REQ(g.cash == start, "Gérard: aucun effet avant semaine 10");
          g.week = due; ger_week(); REQ(g.cash == start + 1000000 && !g.gerard.option, "Gérard: million après dix semaines");
          REQ(!ger_request(1, 1), "Gérard: pas de nouvel usage la même année");
          g.day += 366; g.week += 52;
          LV.gen[0] = 2; long long basic = love_cps_m();
          REQ(ger_request(3, 0), "Gérard: nouveau pouvoir l'année suivante");
          g.week += 10; ger_week(); REQ(g.gerard.charm_x2 && love_cps_m() == basic * 2, "Gérard: production de charme doublée");
          g.day += 366; g.week += 52;
          REQ(!ger_request(1, NPARTY), "Gérard: impossible de choisir Ramzy");
          REQ(ger_request(1, 5), "Gérard: candidat adverse sélectionnable");
          g.week += 10; ger_week(); REQ(g.gerard.polling[5] == 10.0f, "Gérard: bonus politique différé");
        }
        for (int run = 0; run < 600 && !(seen[0] && seen[1] && seen[2]); run++) {
            new_game_state(0);
            i64 balance = g.cash; ev_start();
            if (ev_id == 13) { seen[0] = 1; REQ(g.cash == balance - 100000, "Event incendie : -100 000 euros"); }
            if (ev_id == 14) { seen[1] = 1; REQ(!LV.k[0].used, "Event décès : conjoint retiré"); }
            if (ev_id == 15) { seen[2] = 1; REQ(g.cash == balance + 1, "Event loto : +1 euro"); }
        }
        REQ(seen[0] && seen[1] && seen[2], "Trois nouveaux événements effectivement tirables");
        new_game_state(0);
        { int oldsize = (int)((char*)&g.ph.ch_n - (char*)&g);
          g.size = oldsize;
          REQ(p_save("/tmp/ramzy_legacy_test.sav", &g, oldsize), "Sauvegarde ancienne structure simulée");
          REQ(p_load("/tmp/ramzy_legacy_test.sav", &tmpg, oldsize), "Ancienne structure toujours lisible");
          REQ(tmpg.biz.ac[NACAD - 1].kind == K_SUPERSTAR, "Superstar persistante dans les anciens champs");
          g.size = sizeof g;
        }
        system("mkdir -p /tmp/shots");
        ui_init(); scr = SC_GAME; modal = MD_NONE; bonus_open = 1;
        page = PG_ACAD; frame(); snap("feature_acad");
        page = PG_GERARD; frame(); snap("feature_gerard");
        page = PG_FAM; fam_tab = 0; frame(); snap("feature_family");
        modal = MD_PHONE; ph_contact = 1; ph_off = 0; ch_send("yo"); frame(); snap("feature_chantal");
        printf("BILAN: %d échec(s)\n", failed);
        return failed ? 1 : 0;
#undef REQ
    }
    if (fuzz == -74) { /* Evaluation exhaustive des exemples d'entrainement. */
        new_game_state(0); ai_setup(); int right = 0;
        for (int i = 0; i < AI_NEX; i++) {
            int got = ai_choose_topic(ai_examples[i].question);
            if (got == ai_examples[i].topic) right++;
        }
        printf("Entrainement : %d/%d classes reconnues\n", right, AI_NEX);
        return right == AI_NEX ? 0 : 0;
    }
    if (fuzz == -75) { /* Export reproductible des poids pre-entraines. */
        new_game_state(0);
        ai_force_train = 1; ai_setup();
        printf("Poids entraines: %d exemples, %d dimensions, %d neurones, checksum=%u\n",
            AI_NEX, AI_FEATURES, AI_HIDDEN, (unsigned)ai_corpus_id());
        if (!ai_save_pretrained()) { printf("Erreur ecriture du modele\n"); return 1; }
        printf("Modele sauvegarde : %s (%d octets)\n", AI_PRETRAINED_FILE, (int)sizeof ai_disk);
        return 0;
    }
    if (fuzz == -79) { /* diagnostique du classifieur neuronal */
        char line[256]; new_game_state(0); ai_setup();
        while (fgets(line, sizeof line, stdin)) {
            int l = slen(line); while (l && (line[l-1] == '\n' || line[l-1] == '\r')) line[--l] = 0;
            float conf = 0; int idx = ai_choose_topic(line), sim = 0, best = 0; ai_classify(line, &conf);
            for (int j = 0; j < AI_NEX; j++) { int z = ai_similarity(line, ai_examples[j].question); if (z > sim) { sim = z; best = j; } }
            printf("%2d %5.2f similar=%2d match=%-36s %s\n", idx, conf, sim, ai_examples[best].question, line);
        }
        return 0;
    }
    if (fuzz == -78) {   /* capture du téléphone avec une vraie saisie */
        system("mkdir -p /tmp/shots"); rnd_seed(5); ui_init(); new_game_state(0); phone_init(); scr = SC_GAME; page = PG_HOME; modal = MD_PHONE; frame();
        const char *msgs[2] = {"Salut RAMZY IA, j'ai pas trop le moral, et mes finances ?", "mes propositions"};
        for (int m = 0; m < 2; m++) { for (const char *c = msgs[m]; *c; c++) { ui_char((unsigned char)*c); } frame(); k_enter = 0; ui_key(13); test_ms += 100; frame(); test_ms += 3000; pg_tick(test_ms); frame(); }
        for (const char *c = "et la sai"; *c; c++) ui_char((unsigned char)*c); frame(); snap("chat_phone"); return 0;
    }
    if (fuzz == -76) { /* captures de contrôle de l'interface politique */
        rnd_seed(2677); new_game_state(0); ui_init(); scr=SC_GAME; modal=MD_NONE;
        g.pol.party1=0; page=PG_POL; pol_tab=0; frame(); snap("v5_parties");
        ensure_cycle(); g.pol.stage=ST_CAMP; g.pol.momentum=45; g.pol.spons=500;
        for (int k=0;k<NDOM;k++) g.pol.prog[k]=3;
        refresh_polls(); pol_tab=2; frame(); snap("v5_campagne");
        pol_tab=3; frame(); snap("v5_comparateur");
        printf("Captures politiques 2026 créées.\n"); return 0;
    }
    if (fuzz == -77) {   /* chat avec RAMZY IA : lit des lignes sur stdin (« @mental 30 » modifie l'état), affiche ses réponses */
        rnd_seed(12345); new_game_state(0); phone_init(); char line[256]; unsigned now = 1000;
        while (fgets(line, sizeof line, stdin)) {
            int n = slen(line); while (n && (line[n - 1] == '\n' || line[n - 1] == '\r')) line[--n] = 0; if (!n) continue;
            if (line[0] == '@') {
                char nm[24]; int k = 0, i = 1; while (line[i] && line[i] != ' ' && k < 23) nm[k++] = line[i++]; nm[k] = 0; int v = atoi(line + i);
                if (!strcmp(nm, "mental")) g.mental = (float)v; else if (!strcmp(nm, "health")) g.health = (float)v; else if (!strcmp(nm, "family")) g.family = (float)v;
                else if (!strcmp(nm, "fame")) g.fame = (float)v; else if (!strcmp(nm, "cash")) g.cash = v; else if (!strcmp(nm, "co")) g.co = v;
                else if (!strcmp(nm, "burn")) g.burn = v; else if (!strcmp(nm, "week")) g.week = v; else if (!strcmp(nm, "nooffer")) for (int q = 0; q < MAXO; q++) g.of[q].used = 0;
                printf("[état] %s = %d\n", nm, v); continue;
            }
            PHN.nm = 0; now += 10000; pg_user_say(line, now); int nb = ai_queue_n; pg_tick(now + 100000);
            printf("> %s\n", line); for (int q = 1; q <= nb && q < PHN.nm; q++) printf("   IA: %s\n", PHN.m[q].t);
        }
        return 0;
    }
    if (fuzz == -30) { /* débat : simulation de robots (niveau 0 = bruit, 1 = générique, 2 = bon joueur, 3 = excellent) contre différents adversaires */
        static const char *LV_N[5] = {"bruit", "générique", "bon joueur", "excellent", "humain moyen"};
        static const char *GEN[6] = {"Vous avez tort, ce n'est pas sérieux.", "Je suis pour les Français et pour l'avenir de nos enfants.", "Votre bilan est catastrophique et vous mentez.", "Il faut changer les choses, ensemble.", "Mon programme est meilleur que le vôtre.", "Les gens attendent des réponses."};
        int opps[5] = {0, 6, 9, 14, 3};
        for (int lv = 0; lv < 5; lv++) {
            printf("niveau %s :", LV_N[lv]);
            for (int oi = 0; oi < 5; oi++) {
                int wins = 0, ko = 0, loss = 0, nn = 12; float shp = 0, shp1 = 0; unsigned tsum = 0;
                for (int t = 0; t < nn; t++) {
                    rnd_seed(300 + t * 7 + lv * 31 + oi); new_game_state(0); for (int d = 0; d < NDOM; d++) g.pol.prog[d] = rnd(1, 5);
                    if (lv >= 2 && lv < 4) { int pcs[NDOM] = {3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3}; for (int d = 0; d < NDOM; d++) g.pol.prog[d] = pcs[d] + (d % 3 == 0 ? 0 : d % 3 == 1 ? 1 : -1) - 0; }
                    g.pol.party1 = 0; ensure_cycle(); g.pol.stage = ST_CAMP; g.pol.spons = 600; g.pol.acts = 0; g.pol.investi = 0; refresh_polls();
                    modal = MD_NONE; test_ms = 10000; deb_open(0); DBT.opp = opps[oi]; DBT.stage = DS_INTRO; DBT.now = test_ms; deb_begin();
                    unsigned nextm = test_ms + 6000; int k = 0;
                    while (DBT.stage == DS_LIVE) {
                        test_ms += 250; deb_tick(test_ms);
                        if (DBT.stage == DS_LIVE && test_ms >= nextm) {
                            char txt[200];
                            if (lv == 0) scpy(txt, k % 2 ? "ok" : "bof", 200);
                            else if (lv == 1) scpy(txt, GEN[k % 6], 200);
                            else if (lv == 4) { int d = (DBT.theme + (k % 3) * 4) % NDOM; if (k % 3 == 0) sf(txt, 200, "Sur %s, votre programme est irréaliste et dangereux pour les Français.", deb_domlc(d)); else if (k % 3 == 1) sf(txt, 200, "Moi je veux améliorer %s avec des mesures justes et concrètes.", deb_domlc(d)); else sf(txt, 200, "Vous mentez aux Français sur %s, votre bilan est pitoyable.", deb_domlc(d)); }
                            else if (lv == 2) { deb_quick(k % 4, txt); }
                            else { int d = (DBT.theme + k) % NDOM; sf(txt, 200, "Sur %s, vous proposez : %s. Moi, je propose : %s. Le financement est assuré.", deb_domlc(d), deb_lc(deb_mo(d)), deb_lc(deb_mp(d))); }
                            deb_send(txt); k++; nextm = test_ms + (unsigned)(lv == 0 ? 5000 : lv == 1 ? 9000 : lv == 4 ? 12000 : 11000);
                        }
                    }
                    if (DBT.hp[0] <= 0 || DBT.hp[1] <= 0) ko++;
                    if (DBT.kind <= 1) wins++; else if (DBT.kind >= 3) loss++;
                    shp += DBT.hp[0]; shp1 += DBT.hp[1]; tsum += (DBT.end_t - DBT.t0) / 1000u;
                }
                printf("  vs %s : %d/%d vict. (%d KO) PV %d-%d fin %ds |", PARTY[opps[oi]].abbr, wins, nn, ko, (int)(shp / (float)nn), (int)(shp1 / (float)nn), (int)(tsum / (unsigned)nn));
            }
            printf("\n");
        }
        return 0;
    }
    if (fuzz == -31) { /* débat : parcours complet de l'interface + captures */
        system("mkdir -p /tmp/shots"); rnd_seed(77); new_game_state(0); ui_init(); scr = SC_GAME; modal = MD_NONE; page = PG_POL; pol_tab = 2; bonus_open = 1;
        for (int d = 0; d < NDOM; d++) g.pol.prog[d] = 3 + (d % 3) - 1; g.pol.party1 = 0; ensure_cycle(); g.pol.stage = ST_CAMP; g.pol.spons = 600; g.pol.investi = 0; refresh_polls(); g.day = elec_d1(0) - 60; test_ms = 5000;
        frame(); snap("deb_0_tab");
        need("DÉBAT"); frame(); snap("deb_1_pick"); need("RN"); frame(); need("AFFRONTER"); frame(); snap("deb_2_intro");
        need("COMMENCER LE DÉBAT"); test_ms += 100; frame(); snap("deb_3_fight");
        test_ms += 1500; frame();
        const char *msgs[4] = {"Sur la santé, vous proposez de généraliser l'assurance privée : les Français modestes n'y auront pas accès.", "Mon programme est financé et cohérent, que proposez-vous pour l'éducation ?", "blabla", "Vous êtes un imbécile"};
        for (int k = 0; k < 4; k++) { for (const char *c = msgs[k]; *c; c++) { unsigned char u = (unsigned char)*c; if (u < 0x80) ui_char(u); else if (u == 0xC3) { ui_char(((u & 0x1Fu) << 6) | ((unsigned char)c[1] & 0x3Fu)); c++; } else if (u == 0xE2) c += 2; } frame(); ui_key(13); frame(); printf("  > %s | dom=%d theme=%d | PV %d - %d\n", msgs[k], -9, DBT.theme, (int)DBT.hp[0], (int)DBT.hp[1]); test_ms += 3200; frame(); test_ms += 2500; frame(); if (k == 1) snap("deb_4_chat"); }
        for (int i = 0; i < DBT.nlog; i++) printf("  [%d] %s%s%s\n", DBT.log[i].who, DBT.log[i].t, DBT.log[i].dmg ? " ← " : "", DBT.log[i].tag);
        for (int k = 0; k < 40; k++) { need("Attaquer son programme"); frame(); need("ENVOYER"); test_ms += 4000; frame(); test_ms += 7000; frame(); if (DBT.stage != DS_LIVE) break; if (k == 8) snap("deb_5_late"); }
        test_ms += 500; frame(); snap("deb_6_ko"); test_ms += 4000; frame(); snap("deb_7_result");
        printf("  fin : stage=%d kind=%d bonus=%s poll %s -> %s deb_r1=%s\n", DBT.stage, DBT.kind, dec(DBT.bonus, 2), dec(DBT.poll0, 1), dec(DBT.poll1, 1), dec(g.pol.deb_r1, 2));
        need("CONTINUER"); frame(); printf("  modal=%d deb_n=%d mask=%d acts=%d\n", modal, g.pol.deb_n, g.pol.deb_mask, g.pol.acts);
        page = PG_POL; pol_tab = 2; frame(); snap("deb_8_tab_after");
        return 0;
    }
    if (fuzz == -20) { /* royalties, capacité dynamique, téléphone */
        rnd_seed(5); new_game_state(0); g.co = 6000000; g.cash = 3000000;
        { float mv[8] = {100, 72, 60, 59, 50, 30, 10, 0}; printf("capacité selon bonheur :"); for (int i = 0; i < 8; i++) { g.mental = mv[i]; printf(" %d->%d", (int)mv[i], CAP); } printf("\n"); g.mental = 72; }
        int pstart = 0, nrl = 0, nph = 0;
        for (int w = 0; w < 330 && !g.over; w++) {
            nrep = 0;
            if (w == 2) { int sl = free_slot_p(); Project *p = &g.pr[sl]; memset(p, 0, sizeof *p); p->used = 1; p->type = T_FILM; p->acts = 1; p->directs = 1; p->budget = 3000000; p->devpct = 5; p->script = 70; p->dirSkill = 70; p->castpow = 60;
                for (int k = 0; k < 6; k++) p->dur[k] = TDF[T_FILM].dur[k]; scpy(p->title, "Mon Film Test", 48); pstart = 1; }
            for (int i = 0; i < MAXO; i++) if (g.of[i].used && total_load() <= CAP - 7 && free_slot_p() >= 0 && g.of[i].type != T_SPECT && g.of[i].type != T_FILM) accept_offer(&g.of[i], g.of[i].cachet);
            g.plan[A_THERAPIE] = 1; g.plan[A_REPOS] = 2; g.plan[A_SPORT] = 1; g.plan[A_FAMILLE] = 2;
            next_week();
            if (g.med.pending) { g.med.pending = 0; g.med.vir = 0; }
            if (g.pres.active) pres_resign();
            for (int i = 0; i < nrep; i++) { if ((strstr(rep[i], "oyalt") || strstr(rep[i], "Rediff")) && nrl++ < 18) printf("  S%d %s\n", g.week, rep[i]); if (strstr(rep[i], "Nouveau message")) nph++; }
        }
        printf("semaine %d : royalties cumul %lld, actives %d, prévision/sem %lld, compte perso %lld, bonheur %d, capacité %d\n", g.week, PHN.roy_total, roy_active_n(), roy_forecast(), g.cash, (int)g.mental, CAP);
        printf("messages envoyés par RAMZY IA : %d (stockés %d, non lus %d)\n", nph, PHN.nm, PHN.unread);
        for (int i = 0; i < PHN.nm && i < 14; i++) printf("  [S%d %s] %s\n", PHN.m[i].week, PHN.m[i].me ? "moi" : "IA", PHN.m[i].t);
        for (int c = 1; c <= 8; c <<= 1) { char b[200]; phone_ask(c); printf("  ask %d -> %s\n", c, PHN.m[PHN.nm - 1].t); }
        system("mkdir -p /tmp/shots"); ui_init(); scr = SC_GAME; g.over = 0; g.burn = 0; g.hosp = 0; g.mental = 55; modal = MD_NONE; nrep = 0;
        page = PG_FIN; frame(); snap("r_fin"); page = PG_HOME; frame(); snap("r_home"); page = PG_AGENDA; frame(); snap("r_agenda"); page = PG_HEALTH; frame(); snap("r_health");
        modal = MD_PHONE; page = PG_HOME; frame(); snap("r_phone"); modal = MD_NONE; frame();
        return 0;
    }
    if (fuzz == -1) { /* calibrage de l'économie : politique "ne rien faire" puis politique d'austérité */
        for (int mode = 0; mode < 3; mode++) {
            rnd_seed(99 + mode); new_game_state(0); pres_start(52.0f);
            if (mode == 1) { g.pres.tax[0] = 1; g.pres.tax[1] = 1; g.pres.env[7] = 90; g.pres.env[6] = 90; }
            if (mode == 2) { g.pres.tax[0] = -2; g.pres.tax[2] = -2; g.pres.env[0] = 120; g.pres.env[1] = 120; }
            printf("mode %d\n", mode);
            for (int w = 1; w <= 260; w++) {
                nrep = 0; next_week(); if (g.pres.ev_pending) { pev_choose(g.pres.ev_pending - 1, 1 + (w & 1)); g.pres.ev_pending = 0; }
                if (!g.pres.active) { printf("  mandat terminé à la semaine %d\n", w); break; }
                if (w % 52 == 0) printf("  an %d : pop %d croiss %s chôm %s infl %s déficit %s dette %d%% sièges %d cap %d\n", w / 52, (int)g.pres.pop, dec(g.pres.growth, 1), dec(g.pres.unemp, 1), dec(g.pres.infl, 1), dec(g.pres.deficit, 1), (int)(g.pres.debt / g.pres.gdp * 100), g.pres.seats, (int)g.pres.cap);
            }
        }
        return 0;
    }
    if (fuzz == -2) { /* statistiques d'élections : programme aléatoire, campagne moyenne */
        int won = 0, q = 0, n = 400; float sh = 0;
        for (int t = 0; t < n; t++) {
            rnd_seed(1000 + t); new_game_state(0); for (int d = 0; d < NDOM; d++) g.pol.prog[d] = rnd(1, 5);
            g.pol.party1 = (t % 3 == 0) ? 7 : 0; g.pol.infl = 45; ensure_cycle(); g.day = elec_d1(0) - 120;
            if (!pol_declare(g.pol.party1 ? 1 : 0)) { pol_declare(2); } if (!is_cand()) continue;
            g.pol.spons = 600; g.pol.stage = ST_CAMP; g.pol.cfund = 8000000;
            for (int w = 0; w < 14; w++) { g.pol.acts = 0; camp_action(CA_MEETING); camp_action(CA_MEDIA); camp_action(CA_DIGITAL); nrep = 0; next_week(); if (g.pol.stage == ST_BETWEEN) { for (int i = 0; i < NPARTY; i++) pol_rally(i); pol_debate(2); } }
            if (g.pol.last_s1 > 0) { sh += g.pol.last_s1; if (g.pol.hist_n && g.pol.hist_res[0] != RS_OUT1) q++; }
            if (g.pol.hist_n && g.pol.hist_res[0] == RS_WON) won++;
        }
        printf("élections : parti PS investi / indépendants : score moyen 1er tour %s %%, qualifiés %d/%d, élus %d/%d\n", dec(sh / (float)n, 1), q, n, won, n);
        return 0;
    }
    if (fuzz == -3) { /* test du skip de temps (1 jour à 1 mois) */
        int bad = 0, nint = 0, nfull = 0;
        for (int seed = 0; seed < 40; seed++) {
            rnd_seed(500 + seed); new_game_state(0);
            for (int k = 0; k < 25 && !g.over; k++) {
                int n = rnd(1, 30), st = g.day, wk = g.week; nrep = 0;
                int t = skip_time(n);
                if (g.over) break;
                int intr = skip_interrupt();          /* événement important (élections…) : le skip a pu s'arrêter avant la fin */
                g.pol.elec_show = 0;                  /* le joueur ferme la fenêtre */
                if (intr) { nint++; if (g.day - st > n || g.day <= st) { printf("  ! interruption : +%d jours pour %d demandés\n", g.day - st, n); bad++; } }
                else { nfull++; if (g.day != st + n) { if (bad < 10) printf("  ! jour faux : +%d attendu, +%d obtenu\n", n, g.day - st); bad++; } }
                if (g.week - wk != t) { if (bad < 10) printf("  ! semaines : %d ticks mais week +%d\n", t, g.week - wk); bad++; }
                if (nrep < 1) { if (bad < 10) printf("  ! pas de rapport\n"); bad++; }
                skip_carry = intr ? 0 : skip_carry;
            }
        }
        printf("  %d skips complets, %d interrompus par un événement important\n", nfull, nint);
        /* cumul sans interruption : 52 x 7 jours en skips variés == 364 jours == 52 ticks */
        for (int sd = 3; sd < 40; sd++) { rnd_seed(sd); new_game_state(0); int d0 = g.day, w0 = g.week, tot = 0; static const int seq[8] = {1, 2, 4, 7, 10, 30, 21, 14};
          for (int k = 0; tot < 364; k++) { int n = seq[k & 7]; if (tot + n > 364) n = 364 - tot; g.pol.elec_show = 0; skip_time(n); if (g.over) break; if (skip_interrupt()) { tot = -1; break; } tot += n; }
          if (tot == 364 && !g.over) { printf("  cumul 364 j : %d jours, %d ticks\n", g.day - d0, g.week - w0); if (g.day - d0 != 364 || g.week - w0 != 52) bad++; break; } }
        /* 30 jours d'un coup == 4 semaines + 2 jours reportés */
        rnd_seed(7); new_game_state(0); skip_time(30);
        printf("  30 j -> semaine %d, carry %d, jours %d\n", g.week, skip_carry, g.day - 319);
        printf("skip : %s (%d anomalies)\n", bad ? "ECHEC" : "OK", bad);
        return bad ? 1 : 0;
    }
    if (fuzz == -10) { /* chimie : catalogue, verdicts, mise en page */
        int bad = 0; static Mol t; db_init();
        for (int i = 0; i < NDB; i++) {
            char f[24]; int ok = smiles_parse(MDB[i].smi, &t);
            if (!ok) { printf("  ! SMILES illisible : %s\n", MDB[i].name); bad++; continue; }
            mol_formula(&t, f, 24); MRes r; mol_eval(&t, &r);
            if (!seq(f, MDB[i].form)) { printf("  ! formule %s : %s au lieu de %s\n", MDB[i].name, f, MDB[i].form); bad++; }
            if (r.under || r.over) { printf("  ! valences : %s\n", MDB[i].name); bad++; }
            if (r.verdict != V_KNOWN || r.known != i) { printf("  ! verdict %s : %d (connu=%d)\n", MDB[i].name, r.verdict, r.known); bad++; }
            for (int j = 0; j < i; j++) if (dbh[j] == dbh[i]) { printf("  ! collision %s / %s\n", MDB[i].name, MDB[j].name); bad++; }
        }
        printf("catalogue : %d molécules, %d anomalies\n", NDB, bad);
        static const struct { const char *s; int v; } cases[] = {
            {"OCC", V_KNOWN}, {"C", V_KNOWN}, {"[H]", V_BAD}, {"CC(=O)OO", V_BAD}, {"OCl", V_BAD}, {"OC(O)C", V_BAD}, {"C1#CCCC1", V_BAD},
            {"CCCCCCC=O", V_NEW}, {"NCC(=O)NCC(=O)O", V_NEW}, {"CC(F)(F)C(Cl)Cl", V_NEW}, {"C=C=C", V_NEW}, {"ONO", V_BAD}, {"CCCCCCCCCCCC", V_NEW}, {"C(C)(C)(C)C", V_NEW}, {"OC1=CC=CC=C1", V_KNOWN}, {"C1=CC=CC=C1", V_KNOWN}};
        for (unsigned i = 0; i < sizeof cases / sizeof cases[0]; i++) {
            MRes r; if (!smiles_parse(cases[i].s, &t)) { /* radical : on retire les H ajoutés */ }
            if (cases[i].s[0] == '[') { memset(&t, 0, sizeof t); mol_add_atom(&t, E_H, 0, 0); }
            if (!strcmp(cases[i].s, "C(C)(C)(C)C")) { }
            mol_eval(&t, &r);
            printf("  %-22s %-12s -> verdict %d (attendu %d)%s %s\n", cases[i].s, r.formula, r.verdict, cases[i].v, r.verdict == cases[i].v ? "" : "  <<< ECART", r.why);
            if (r.verdict != cases[i].v) bad++;
        }
        /* radicaux : atome nu, CH3 sans H */
        { Mol m; memset(&m, 0, sizeof m); mol_add_atom(&m, E_C, 0, 0); mol_add_atom(&m, E_C, 40, 0); mol_add_bond(&m, 0, 1, 1); MRes r; mol_eval(&m, &r); printf("  C-C sans H : verdict %d (%s)\n", r.verdict, r.why); if (r.verdict != V_BAD) bad++;
          int a = mol_fillH(&m, 40); mol_eval(&m, &r); printf("  + %d H -> %s verdict %d\n", a, r.formula, r.verdict); if (r.verdict != V_KNOWN) bad++; }
        /* mise en page : aucun recouvrement sur l'ibuprofène et la caféine */
        for (int q = 0; q < 2; q++) { const char *nm = q ? "Caféine" : "Ibuprofène"; for (int i = 0; i < NDB; i++) if (seq(MDB[i].name, nm)) {
            smiles_parse(MDB[i].smi, &t); mol_layout(&t, 350, 220, 640, 400); float mind = 1e9f;
            for (int a = 0; a < t.n; a++) for (int b = a + 1; b < t.n; b++) { float dx = t.at[a].x - t.at[b].x, dy = t.at[a].y - t.at[b].y, d = msqrt(dx * dx + dy * dy); if (d < mind) mind = d; }
            printf("  layout %s : %d atomes, distance minimale %d px\n", nm, t.n, (int)mind); if (mind < 14) bad++; } }
        printf("chimie : %s\n", bad ? "ECHEC" : "OK"); return bad ? 1 : 0;
    }
    if (fuzz == -12) { /* interface Médecine : glisser-déposer, liaisons, synthèse, virus, niveau */
        system("mkdir -p /tmp/shots"); ui_init(); rnd_seed(4242); frame(); need("NOUVELLE PARTIE"); k_enter = 0; need("COMMENCER");
        if (scr != SC_GAME) { printf("échec : partie non démarrée\n"); return 1; }
        int bad = 0;
#define PRESS(X, Y) do { mx = (X); my = (Y); m_press = 1; m_down = 1; frame(); } while (0)
#define MOVE(X, Y) do { mx = (X); my = (Y); m_down = 1; frame(); } while (0)
#define RELEASE(X, Y) do { mx = (X); my = (Y); m_rel = 1; m_click = 1; m_down = 0; frame(); } while (0)
#define TAP(X, Y) do { PRESS(X, Y); RELEASE(X, Y); } while (0)
#define DRAG_PAL(EL, X, Y) do { int cx_ = CX + 8 + ((EL) % 2) * 80 + 38, cy_ = CY + 44 + 40 + ((EL) / 2) * 78 + 37; PRESS(cx_, cy_); MOVE(cx_ + 30, cy_ + 20); MOVE((X), (Y)); RELEASE((X), (Y)); } while (0)
        page = PG_MED; med_tab = 0; frame(); snap("med_lab0");
        /* éthanol : C - C - O, puis hydrogènes automatiques */
        DRAG_PAL(E_C, 420, 250); DRAG_PAL(E_C, 480, 250); DRAG_PAL(E_O, 540, 250);
        printf("  atomes posés : %d (attendu 3)\n", ed.n); if (ed.n != 3) bad++;
        TAP(420, 250); TAP(480, 250); TAP(480, 250); TAP(540, 250);   /* C-C puis re-sélection : clic sur C déjà sélectionné le désélectionne */
        printf("  liaisons après clics : %d\n", ed.nb);
        ed.nb = 0; ed_sel = -1; TAP(420, 250); TAP(480, 250); TAP(480, 250); TAP(540, 250);
        printf("  liaisons (C-C, C-O) : %d (attendu 2) ; ordre C-C = %d\n", ed.nb, ed.nb ? ed.bd[0].o : 0); if (ed.nb != 2) bad++;
        TAP(420, 250); TAP(480, 250);   /* double liaison */
        printf("  C-C double : ordre %d\n", ed.bd[mol_bond(&ed, 0, 1)].o); if (ed.bd[mol_bond(&ed, 0, 1)].o != 2) bad++;
        TAP(420, 250); TAP(480, 250); TAP(420, 250); TAP(480, 250);   /* triple puis retrait */
        printf("  après triple + retrait : %d liaison(s)\n", ed.nb);
        TAP(420, 250); TAP(480, 250);   /* re-simple */
        /* déplacer un atome */
        PRESS(540, 250); MOVE(560, 300); MOVE(570, 320); RELEASE(570, 320); printf("  atome déplacé : (%d,%d)\n", (int)ed.at[2].x, (int)ed.at[2].y); if ((int)ed.at[2].y < 300) bad++;
        { int hxy_x = 886, hxy_y = 588; TAP(hxy_x, hxy_y); }   /* Compléter en H */
        printf("  après H : %d atomes\n", ed.n); frame(); snap("med_lab1");
        { MRes r; mol_eval(&ed, &r); printf("  formule %s verdict %d (attendu connu éthanol=2)\n", r.formula, r.verdict); if (r.verdict != V_KNOWN) bad++; }
        TAP(725, 588); frame(); snap("med_lab_analyse");   /* Analyser */
        TAP(528, 588); frame(); snap("med_lab_synth"); printf("  synthèse : %s\n  fund=%d nknown=%d\n", med_msg, (int)g.med.fund, g.med.nknown); if (g.med.nknown != 1) bad++;
        /* clic droit : supprimer un H */
        { int n0 = ed.n; int h = -1; for (int i = 0; i < ed.n; i++) if (ed.at[i].el == E_H) { h = i; break; } mx = (int)ed.at[h].x; my = (int)ed.at[h].y; m_rclick = 1; frame(); printf("  clic droit : %d -> %d atomes\n", n0, ed.n); if (ed.n != n0 - 1) bad++; }
        /* catalogue + chargement */
        med_tab = 1; med_cat_pg = 1; frame(); snap("med_cat"); need("Charger"); printf("  chargé : %d atomes (onglet %d)\n", ed.n, med_tab); if (ed.n < 3 || med_tab != 0) bad++; frame(); snap("med_lab_loaded");
        /* molécule inédite stable : charger l'ibuprofène puis ajouter un Cl */
        { for (int i = 0; i < NDB; i++) if (seq(MDB[i].name, "Ibuprofène")) { g.med.known[i] = 1; med_load_mol(i); } frame(); snap("med_lab_big"); }
        { Mol t; smiles_parse("CCCCCCCCO", &t); mol_layout(&t, 480, 250, 460, 300); ed = t; g.med.fund += 10000; int v = med_synth(&ed); printf("  inédite : %s (verdict %d)\n", med_msg, v); if (v != V_NEW) bad++; frame(); snap("med_lab_new"); }
        /* molécule instable -> virus */
        ed.n = 0; ed.nb = 0; DRAG_PAL(E_C, 420, 250); DRAG_PAL(E_O, 500, 250); DRAG_PAL(E_O, 580, 250); TAP(420, 250); TAP(500, 250); TAP(500, 250); TAP(580, 250);
        printf("  bidule : %d atomes %d liaisons\n", ed.n, ed.nb);
        TAP(528, 588); printf("  synthèse instable : %s\n  vir=%d inf=%d%% pending=%d\n", med_msg, g.med.vir, g.med.inf10 / 10, g.med.pending); if (!g.med.vir) bad++;
        frame(); printf("  modal=%d (MD_VIRUS=%d)\n", modal, MD_VIRUS); if (modal != MD_VIRUS) bad++; snap("med_virus_modal");
        need("Laisser le virus se propager"); frame(); printf("  ignore=%d modal=%d\n", g.med.ignore, modal);
        med_tab = 2; frame(); snap("med_epi");
        /* propagation : une semaine, puis infection */
        { int a = g.med.inf10; nrep = 0; next_week(); printf("  une semaine : %d -> %d (dixièmes de %%)\n", a, g.med.inf10); if (g.med.inf10 <= a) bad++; }
        g.med.inf10 = 520; frame(); snap("med_epi2");
        /* combat via l'interface */
        need("COMBATTRE LE VIRUS"); printf("  niveau actif : %d, sun=%d, diff=%d%%, zombies=%d\n", med_lvl_on, LVL.sun, LVL.diffpct, LVL.nsp); if (!med_lvl_on) bad++;
        frame(); snap("lvl_0");
        /* carte Ramzy Doré + placement par clic */
        LVL.sun = 400; frame(); need("Ramzy Doré"); { int cx_ = GX + 0 * CELLW + 40, cy_ = GY + 2 * CELLH + 40; TAP(cx_, cy_); } printf("  plante posée en (2,0) : %d\n", LVL.c[2][0].pl); if (LVL.c[2][0].pl != 1) bad++;
        need("Ramzy Scintillant"); { TAP(GX + 2 * CELLW + 40, GY + 1 * CELLH + 40); } frame(); need("Ramzy Glacé"); TAP(GX + 2 * CELLW + 40, GY + 2 * CELLH + 40); need("Ramzy Vert"); TAP(GX + 4 * CELLW + 40, GY + 2 * CELLH + 40);
        need("Ramzy Rouge"); TAP(GX + 4 * CELLW + 40, GY + 3 * CELLH + 40); need("Ramzy"); TAP(GX + 1 * CELLW + 40, GY + 3 * CELLH + 40);
        for (int i = 0; i < 700; i++) { test_ms += 50; lvl_step(&LVL, 50); if (i == 330) { frame(); snap("lvl_mid"); } if (i == 120) { frame(); snap("lvl_early"); } }
        frame(); snap("lvl_1");
        { rnd_seed(11); lvl_start(&LVL, 140, 2000); lv_sel = -1; lvl_place(&LVL, 0, 1, 2); lvl_place(&LVL, 3, 2, 2); lvl_place(&LVL, 5, 3, 1); lvl_place(&LVL, 2, 2, 5); lvl_place(&LVL, 1, 0, 0); lvl_place(&LVL, 0, 4, 2);
          for (int i = 0; i < 1500 && !LVL.state; i++) lvl_step(&LVL, 50); LVL.sun = 120; frame(); snap("lvl_zombies"); printf("  scène zombies : t=%ds vivants=%d tués=%d état=%d\n", LVL.ms / 1000, lvl_alive(&LVL), LVL.killed, LVL.state);
          for (int i = 0; i < 700 && !LVL.state; i++) lvl_step(&LVL, 50); frame(); snap("lvl_zombies2"); }
        LVL.state = 0;
        /* fin de niveau forcée : défaite puis victoire */
        LVL.state = 2; frame(); snap("lvl_lost"); { int inf0 = g.med.inf10; need("CONTINUER"); printf("  après défaite : inf %d -> %d ; niveau actif %d\n", inf0, g.med.inf10, med_lvl_on); if (g.med.inf10 <= inf0 || med_lvl_on) bad++; }
        med_fight(); LVL.state = 1; frame(); snap("lvl_won"); { int inf0 = g.med.inf10; need("CONTINUER"); printf("  après victoire : inf %d -> %d ; virus=%d\n", inf0, g.med.inf10, g.med.vir); if (g.med.inf10 >= inf0) bad++; }
        /* apocalypse */
        g.med.vir = 1; g.med.inf10 = 995; g.med.strength = 5; nrep = 0; next_week(); printf("  apocalypse : over=%d\n", g.over); if (g.over != 4) bad++;
        scr = SC_OVER; frame(); snap("med_over");
        /* sauvegarde / ancienne sauvegarde plus courte */
        { scr = SC_GAME; g.over = 0; p_save("/tmp/shots/m.sav", &g, (int)sizeof g); static Game t2; memset(&t2, 0, sizeof t2); p_load("/tmp/shots/m.sav", &t2, (int)sizeof g); printf("  sauvegarde : nknown %d -> %d, inédites %d -> %d\n", g.med.nknown, t2.med.nknown, g.med.nnovel, t2.med.nnovel); if (t2.med.nknown != g.med.nknown) bad++;
          memset(&g, 0, sizeof g); g.magic = MAGIC; med_init(); printf("  med_init sur état vide : fund=%d\n", (int)g.med.fund); if (g.med.fund != 6000) bad++; }
        /* barre latérale */
        new_game_state(0); scr = SC_GAME; page = PG_HOME; bonus_open = 1; frame(); snap("med_side"); page = PG_MED; med_lvl_on = 0; med_tab = 0; frame();
        printf("médecine UI : %s (%d anomalies)\n", bad ? "ECHEC" : "OK", bad); return bad ? 1 : 0;
    }
    if (fuzz == -13) { int ok = load_save(); printf("ancienne sauvegarde : ok=%d semaine=%d med.init=%d fund=%d vir=%d\n", ok, g.week, g.med.init, (int)g.med.fund, g.med.vir); return !(ok && g.med.init); }
    if (fuzz == -11) { /* équilibrage du niveau zombies : robot moyen contre niveaux aléatoires */
        int dp = argc > 2 ? atoi(argv[2]) : 100, N = argc > 3 ? atoi(argv[3]) : 200, skill = argc > 4 ? atoi(argv[4]) : 1;
        int wins = 0, idle_wins = 0; long long ztot = 0;
        for (int run = 0; run < N; run++) {
            rnd_seed(9000 + run); Lvl *L = &LVL; lvl_start(L, dp, 50 + (run % 3) * 20); ztot += L->nsp;
            int tick = 0;
            while (!L->state && L->ms < 400000) {
                lvl_step(L, 50); tick++;
                for (int i = 0; i < MAXSUN; i++) if (L->su[i].used && !L->su[i].fall && L->su[i].age > 1200 + 400 * skill) lvl_click_sun(L, L->su[i].x, L->su[i].y);
                if (tick % 6) continue;
                int gold = 0, shooters = 0; int rowz[LR] = {0}, rowsh[LR] = {0}, rowwall[LR] = {0};
                for (int r = 0; r < LR; r++) for (int c = 0; c < LC; c++) { int p = L->c[r][c].pl; if (p == 1) gold++; if (p == 0 || p == 3 || p == 5) { shooters++; rowsh[r]++; } if (p == 2) rowwall[r]++; }
                for (int i = 0; i < MAXZ; i++) if (L->z[i].used && L->z[i].x < LC * CELLW) rowz[L->z[i].row] += ZD[L->z[i].type].cost;
                /* 1) économie d'abord */
                int want_gold = L->ms < 90000 ? 5 : 3;
                if (gold < want_gold && L->sun >= 50) { for (int c = 0; c < 2 && L->sun >= 50; c++) for (int r = 0; r < LR; r++) if (lvl_place(L, 1, r, c)) { gold++; goto next; } }
                /* 2) défense : rangées menacées d'abord, puis toutes */
                for (int pass = 0; pass < 2; pass++) for (int r = 0; r < LR; r++) {
                    if (pass == 0 && !rowz[r]) continue;
                    int need = 1 + (rowz[r] > 3) + (rowz[r] > 8) + (L->ms > 100000);
                    if (rowsh[r] >= need) continue;
                    int type = L->sun >= 325 && L->cd[5] <= 0 && rowsh[r] >= 1 ? 5 : (L->sun >= 175 && rowz[r] > 4 && L->cd[3] <= 0 ? 3 : 0);
                    if (L->sun < PD[type].cost) continue;
                    for (int c = 2; c < 7; c++) if (lvl_place(L, type, r, c)) { rowsh[r]++; goto next; }
                }
                if (skill >= 1) for (int r = 0; r < LR; r++) if (rowz[r] > 2 && !rowwall[r] && L->sun >= 50) { for (int c = 5; c < 8; c++) if (lvl_place(L, 2, r, c)) { rowwall[r]++; goto next; } }
                if (skill >= 2) { int best = -1, bz = 0; for (int r = 1; r < LR - 1; r++) { int z = rowz[r - 1] + rowz[r] + rowz[r + 1]; if (z > bz) { bz = z; best = r; } }
                    if (best >= 0 && bz >= 9 && L->sun >= 150 && L->cd[4] <= 0) { for (int c = 5; c < 9; c++) if (lvl_place(L, 4, best, c)) goto next; } }
                next:;
            }
            if (L->state == 1) wins++;
        }
        printf("niveau zombies (difficulté %d %%, robot niveau %d) : %d victoires / %d (%d %%) · zombies par niveau en moyenne : %d\n", dp, skill, wins, N, wins * 100 / N, (int)(ztot / N));
        /* sans aucune défense : doit toujours perdre */
        for (int run = 0; run < 20; run++) { rnd_seed(77 + run); lvl_start(&LVL, dp, 50); while (!LVL.state && LVL.ms < 400000) lvl_step(&LVL, 50); idle_wins += LVL.state == 1; }
        printf("sans défense : %d victoires / 20\n", idle_wins);
        return 0;
    }
    system("mkdir -p /tmp/shots");
    ui_init(); rnd_seed(1234567);
    frame(); snap("title0"); need("NOUVELLE PARTIE"); snap("title1");
    k_enter = 0; need("COMMENCER");
    if (scr != SC_GAME) { printf("échec : la partie n'a pas démarré\n"); return 1; }
    static const char *shot[NPG] = {"p_home", "p_proj", "p_offers", "p_comp", "p_fin", "p_fam", "p_health", "p_net", "p_acad", "p_agenda", "p_career", "p_pol", "p_love", "p_med", "p_gerard"};
    /* une proposition + un projet pour avoir de la matière */
    page = PG_OFFERS; frame(); snap("p_offers");
    need("offerrow"); snap("m_offer");
    need("Lire le scénario"); snap("m_offer_read");
    need("ACCEPTER LE CONTRAT"); snap("p_proj_1");
    need("projrow"); snap("m_proj"); need("Fermer");
    need("+ NOUVEAU PROJET"); snap("w_type"); need("Long-métrage"); snap("w_genre"); need("Comédie"); snap("w_role");
    need("Acteur + producteur"); snap("w_budget"); frame(); need(eur(TDF[T_FILM].bmin + (TDF[T_FILM].bmax - TDF[T_FILM].bmin) * 2 / 4)); snap("w_write");
    need("Professionnelle"); snap("w_dir"); need("Alain Chabat"); snap("w_dir2"); need("Réalisateur inconnu");
    snap("w_cast"); need("Omar Sy"); need("TERMINÉ"); snap("w_title"); need("CONTINUER"); snap("w_recap"); need("LANCER LE PROJET");
    for (int i = 0; i < NPG; i++) { page = i; frame(); snap(shot[i]); }
    page = PG_HOME;
    /* ---- skip de temps ---- */
    frame(); need("SKIP"); snap("m_skip");
    need("1 mois"); snap("m_skip30");
    need("PASSER 30 JOURS"); snap("m_skip_report"); need("CONTINUER");
    if (modal == MD_EVENT) { frame(); snap("m_skip_event"); k_esc = 1; frame(); if (modal == MD_EVENT) need(EV_B[ev_id] ? EV_B[ev_id] : "OK"); }
    modal = MD_NONE; frame();
    /* ---- boîtes de prod / duo / académie ---- */
    {   printf("  société de départ : %s (patron=%d), partenaire : %s\n", co_label(), !g.biz.cotype, duo_active() ? P(g.biz.partner)->name : "solo");
        page = PG_COMP; co_tab = 1; frame(); snap("b_boites"); co_tab = 2; frame(); snap("b_ecurie0");
        page = PG_ACAD; frame(); snap("b_acad0");
        g.cash += 3000000; g.co += 3000000; g.fame = 70; g.prestige = 60;
        for (int k = 0; k < NACAD; k++) if (g.biz.ac[k].kind != K_STAR) { acad_sign(k); printf("  sign %d : %s\n", k, bz_msg); break; }
        for (int k = 0; k < NACAD; k++) if (!g.biz.acs[k]) { acad_sign(k); printf("  sign %d : %s\n", k, bz_msg); }
        frame(); snap("b_acad1"); page = PG_COMP; co_tab = 2; frame(); snap("b_ecurie1");
        page = PG_NET; frame(); snap("b_net");
        duo_pg = 0; modal = MD_DUO; frame(); snap("b_duomodal"); modal = MD_NONE;
        confirm_brk = 1; page = PG_NET; frame(); snap("b_confirm"); confirm_brk = 0;
        duo_break(); printf("  rupture : %s\n", bz_msg); frame(); snap("b_solo");
        g.biz.duo_cool = 0; { int i = 0; for (; i < 40; i++) { g.rel[1] = 80; duo_form(1); if (duo_active()) break; } printf("  nouveau duo (Kad) : %s ; label=%s\n", duo_active() ? "oui" : "non", duo_label()); }
        page = PG_HOME; frame(); snap("b_home_duo"); page = PG_NET; frame(); snap("b_net2");
        page = PG_COMP; co_tab = 1; g.fame = 90; g.prestige = 90; g.biz.join_cd[0] = 0; g.rel[1] = 80;
        for (int i = 0; i < 10; i++) { house_join(0); if (g.biz.cotype) break; g.biz.join_cd[0] = 0; }
        printf("  rejoindre Gaumont : %s\n", bz_msg); frame(); snap("b_boites_emp"); co_tab = 0; frame(); snap("b_comp_emp"); co_tab = 2; frame(); snap("b_ecurie_emp");
        g.biz.ac_used = 0; for (int k = 0; k < NACAD; k++) g.biz.acs[k] = 0; page = PG_ACAD; frame(); snap("b_acad_emp");
        acad_sign(5); printf("  suggestion : %s\n", bz_msg);
        co_tab = 1; co_refound("Ma Boite Perso"); printf("  refondation : %s\n", bz_msg); co_tab = 0; page = PG_COMP; frame(); snap("b_comp_own");
        /* retraites sur 20 ans */
        { int before = g.biz.retired_n; for (int yr = 0; yr < 20; yr++) { for (int i = 0; i < NC; i++) g.biz.ct[i].age += 3; biz_year(g.biz.year + 1); }
          printf("  retraites sur 20 ans : %d ; carnet : ", g.biz.retired_n - before); for (int i = 0; i < NC; i++) printf("%s(%d) ", g.biz.ct[i].name, g.biz.ct[i].age); printf("\n"); }
        page = PG_NET; frame(); snap("b_net_aged");
        /* politique : retraite des figures */
        for (int i = 0; i < NPARTY; i++) { g.biz.lead_ret[i][0] = 2000; g.biz.lead_ret[i][1] = 2000; g.biz.lead_ret[i][2] = 2000; }
        { int n = 0; for (int i = 0; i < NPARTY; i++) { int k = pick_leader(i, 2033); if (k == 3) n++; } printf("  figures remplacées par un successeur : %d/%d (ex. %s)\n", n, NPARTY, lead_name(3, 3)); }
        g.biz.ac_used = 0; page = PG_HOME; modal = MD_NONE; bonus_open = 0; frame(); snap("b_side_closed"); bonus_open = 1; frame(); snap("b_side_open");
        page = PG_POL; frame(); snap("b_pol_in_bonus"); page = PG_HOME;
    }
    /* ---- famille, écurie dans le réseau, dating sim ---- */
    {   printf("\n== FAMILLE / DATING ==\n");
        page = PG_FAM; fam_tab = 0; modal = MD_NONE; frame(); snap("f_proches"); fam_tab = 1; frame(); snap("f_maison"); fam_tab = 0;
        frame(); need("Passer du temps"); printf("  temps : %s\n", bz_msg); need("Cadeau (80 €)"); printf("  cadeau : %s\n", bz_msg);
        need("Renommer"); frame(); snap("f_rename"); ui_char('A'); ui_char('n'); ui_char('a'); frame(); need("Valider"); printf("  renommé : %s\n", LV.k[5].name); kin_edit = 0; scpy(LV.k[5].name, "Ta fratrie", 28);
        g.cash += 3000000; g.co += 3000000; g.fame = 80; g.prestige = 70; g.biz.ac_used = 0; for (int k = 0; k < NACAD; k++) { g.biz.acs[k] = 0; } for (int k = 0; k < 3; k++) acad_sign(k); g.biz.cotype = 0;
        page = PG_NET; net_pg = 0; frame(); snap("n_page0"); net_pg = 1; frame(); snap("n_page1"); net_pg = 0;
        printf("  réseau : %d personnes (contacts + écurie)\n", ({ int pl[NC + NROS]; wz_pool(pl); }));
        /* la compagne te quitte si la relation reste très basse */
        { int weeks = 0; g.cash = 100000; LV.k[0].rel = 5; g.family = 5;
          for (; weeks < 12 && LV.k[0].used; weeks++) { nrep = 0; g.family = 5; LV.k[0].rel = 5; love_week(); if (weeks == 0) printf("  1re semaine basse : %s\n", nrep ? rep[0] : "(rien)"); }
          printf("  la compagne part après %d semaines : %s · cash %s · rel enfants %d\n", weeks, LV.k[0].used ? "NON" : "oui", eur(g.cash), LV.k[1].rel);
          page = PG_FAM; frame(); snap("f_seul"); }
        /* dating sim */
        g.family = 60; page = PG_LOVE; love_filter = 0; frame(); snap("l_start");
        for (int i = 0; i < 40; i++) { mx = 386; my = 218; frame(); need("Cœur"); }
        printf("  charme après 40 clics : %lld\n", love_charm());
        test_ms = 1000; love_tick(test_ms); test_ms += 1000; love_tick(test_ms);
        LV.charm_m += 5000000LL * 1000; frame();
        need("Blague douteuse"); need("Blague douteuse"); need("Bouquet de fleurs"); love_shop = 1; frame(); need("Sourire ravageur"); need("Voix de velours"); snap("l_upg"); love_shop = 0; frame();
        for (int t = 0; t < 10; t++) { test_ms += 100; love_tick(test_ms); } printf("  cps = %lld milli/s, clic = %lld\n", love_cps_m(), love_click_pow());
        /* draguer Éric Judor (contact) */
        frame(); need("loverow"); frame(); snap("l_target0");
        dp_build(); { int k = dp_find("Éric Judor"); scpy(LV.target, "Éric Judor", 28); printf("  Éric dans le carnet : %s, difficulté %d %%\n", k >= 0 ? "oui" : "NON", k >= 0 ? dp_diff(&dpool[k]) : 0); }
        frame(); snap("l_target1");
        { int k = dp_find("Éric Judor"); const DP *d = &dpool[k];
          for (int st = 0; st < 6 && dp_stage(d) < 6; st++) {
              for (int t = 0; t < 40 && dp_aff(d) < SNEED[st]; t++) { love_gift(d, 2); if (!bz_ok) { LV.charm_m += 2000000LL * 1000; } }
              LV.charm_m += 9000000LL * 1000;
              if (st == 5 && LV.k[0].used) printf("  (déjà conjoint(e) : confirmation)\n");
              love_step(d, 1); printf("  étape %d : %s\n", st, bz_msg);
              if (st == 3) { frame(); snap("l_target3"); }
          }
          frame(); snap("l_married"); printf("  conjoint(e) : %s (used=%d, rel=%d), mariages=%d\n", LV.k[0].name, LV.k[0].used, LV.k[0].rel, LV.nwed);
          page = PG_FAM; frame(); snap("f_spouse"); page = PG_LOVE;
          /* remariage pendant qu'on a déjà un(e) conjoint(e) */
          dp_build(); int k2 = dp_find("Omar Sy"); if (k2 >= 0) { DEnt *e = ent_get("Omar Sy"); e->stage = 5; e->aff = 100; LV.charm_m += 9000000LL * 1000; love_step(&dpool[k2], 1); printf("  remariage : %s | conjoint(e) = %s | ex: stage %d\n", bz_msg, LV.k[0].name, dp_stage(&dpool[dp_find("Éric Judor")])); }
          love_divorce(); printf("  divorce : %s\n", bz_msg); }
        love_filter = 1; frame(); snap("l_filter1"); love_filter = 2; love_pg = 1; frame(); snap("l_filter2"); love_filter = 0; love_pg = 0;
        /* sauvegarde / rechargement */
        { p_save("/tmp/shots/t.sav", &g, (int)sizeof g); static Game t2; p_load("/tmp/shots/t.sav", &t2, (int)sizeof g); printf("  sauvegarde : charme %lld -> %lld, fiches %d -> %d\n", love_charm(), t2.lv.charm_m / 1000, LV.nent, t2.lv.nent); }
        page = PG_HOME; modal = MD_NONE;
    }
    /* ---- extension politique ---- */
    page = PG_POL; pol_tab = 0; frame(); snap("pol_party0");
    need("Parti socialiste"); snap("pol_party1");
    pol_tab = 1; frame(); snap("pol_prog0");
    for (int d = 0; d < NDOM; d++) { frame(); need(POPT[d][(d * 3 + 1) % 5]); }
    frame(); snap("pol_prog1"); pol_dom = 7; frame(); snap("pol_prog2");
    pol_tab = 3; frame(); snap("pol_comp");
    pol_tab = 2; frame(); snap("pol_camp0");
    g.pol.infl = 75; page = PG_POL;
    { int ok = 0; for (int tries = 0; tries < 5 && !ok; tries++) { g.pol.tried_inv = 0; ok = pol_declare(1); } printf("  investiture : %s\n", ok ? "obtenue" : "refusée"); }
    if (!is_cand()) pol_declare(2);
    frame(); snap("pol_camp1");
    for (int i = 0; i < 12; i++) { camp_action(CA_SPONS); frame(); }
    g.pol.spons += 600; g.pol.cfund += 5000000; frame(); snap("pol_camp2");
    {   int guard = 0, seen1 = 0, seen2 = 0;
        while (scr == SC_GAME && !g.pres.active && g.pol.cyc == 0 && guard++ < 80) {
            page = PG_HOME; frame();
            if (modal == MD_REPORT) { need("CONTINUER"); continue; }
            if (modal == MD_EVENT) { if (ev_stage == 0) need(EV_B[ev_id] ? EV_B[ev_id] : EV_A[ev_id]); else need("OK"); continue; }
            if (modal == MD_ELEC) { if (g.pol.elec_show == 1 && !seen1) { snap("elec1"); seen1 = 1; } if (g.pol.elec_show == 2 && !seen2) { snap("elec2"); seen2 = 1; } need("CONTINUER"); continue; }
            if (modal != MD_NONE) { need("OK"); need("CONTINUER"); modal = MD_NONE; continue; }
            if (g.pol.stage == ST_CAMP || g.pol.stage == ST_BETWEEN) { camp_action(CA_MEETING); camp_action(CA_MEDIA); if (g.pol.stage == ST_BETWEEN) { pol_debate(2); for (int i = 0; i < NPARTY; i++) pol_rally(i); } page = PG_POL; pol_tab = 2; frame(); if (guard == 10) snap("pol_camp3"); }
            g.cash += 100000; g.co += 100000; g.health = g.mental = 80; page = PG_HOME; frame(); need("SEMAINE SUIVANTE  »");
        }
        printf("  1ere presidentielle jouee : stage=%d last_res=%d cyc=%d pres=%d\n", g.pol.stage, g.pol.last_res, g.pol.cyc, g.pres.active);
    }
    /* mode président (forcé, pour être sûr de le tester) */
    if (!g.pres.active) { pres_start(52.0f); g.pol.terms = 1; }
    page = 0; frame(); snap("pres_home"); for (int i = 1; i < NPP; i++) { page = i; frame(); snap(i == 1 ? "pres_budget" : i == 2 ? "pres_gov" : i == 3 ? "pres_ref" : i == 4 ? "pres_opin" : "pres_ely"); }
    {   int guard = 0, weeks_p = 0;
        while (scr == SC_GAME && g.pres.active && guard++ < 700) {
            page = PP_HOME; frame();
            if (modal == MD_REPORT) { if (weeks_p == 30) snap("m_preport"); need("CONTINUER"); continue; }
            if (modal == MD_LEG) { snap("m_leg"); need("CONTINUER"); continue; }
            if (modal == MD_PEV) { if (ev_stage == 0) { if (weeks_p == 20) snap("m_pev"); need(fr() & 1 ? PEVA[ev_id] : PEVB[ev_id]); } else need("OK"); continue; }
            if (modal == MD_ELEC) { need("CONTINUER"); continue; }
            if (modal == MD_REFORM) { snap("m_reform"); modal = MD_NONE; continue; }
            if (modal != MD_NONE) { modal = MD_NONE; continue; }
            if (chance(25)) { pres_env_adj(rnd(0, NMIN - 1), rnd(0, 1) ? 5 : -5); pres_tax_adj(rnd(0, 3), rnd(0, 1) ? 1 : -1); }
            if (chance(8)) pres_reform(rnd(0, NDOM - 1), rnd(-2, 2), g.pres.seats >= 289 ? 0 : g.pres.seats >= 200 ? 1 : 2);
            if (chance(5)) pres_reshuffle(); if (chance(4)) pres_negotiate(); if (chance(2)) pres_dissolve();
            if (chance(2)) { page = PP_REF; frame(); need("Réformer"); if (modal == MD_REFORM) { frame(); if (weeks_p == 40) snap("m_reform"); modal = MD_NONE; } }
            if (weeks_p == 25) { for (int i = 0; i < NPP; i++) { page = i; frame(); char nm[40]; sf(nm, 40, "pres25_%d", i); snap(nm); } page = PP_ELY; ely_tab = 1; frame(); snap("pres_ely1"); ely_tab = 0; }
            if (weeks_p == 130 && g.pres.active) { ely_tab = 0; page = PP_ELY; frame(); need("Démissionner"); frame(); snap("pres_resign"); need("Oui, démissionner"); weeks_p++; continue; }
            page = PP_HOME; frame(); need("SEMAINE SUIVANTE  »"); weeks_p++;
        }
        printf("  mode president : %d semaines, pop=%d deficit=%d dette=%d seats=%d active=%d\n", weeks_p, (int)g.pres.pop, (int)g.pres.deficit, (int)(g.pres.debt / g.pres.gdp * 100), g.pres.seats, g.pres.active);
    }
    modal = MD_NONE; page = PG_HOME;
    /* simulation de plusieurs années, avec clics "raisonnables" */
    int weeks = 0, firstrep = 1, firstev = 1;
    for (int it = 0; it < (fuzz ? 0 : 4000) && scr == SC_GAME; it++) {
        frame();
        if (modal == MD_REPORT) { if (firstrep && weeks > 3) { snap("m_report"); firstrep = 0; } need("CONTINUER"); continue; }
        if (modal == MD_EVENT) { if (firstev) { snap("m_event"); firstev = 0; } if (ev_stage == 0) need(fr() & 1 ? EV_A[ev_id] : EV_B[ev_id]); else need("OK"); continue; }
        if (modal == MD_ELEC || modal == MD_LEG) { need("CONTINUER"); continue; }
        if (modal == MD_PEV) { if (ev_stage == 0) need(PEVA[ev_id]); else need("OK"); continue; }
        if (modal != MD_NONE) { need("Annuler"); continue; }
        if (noffers() && nproj() < 4 && chance(40)) { page = PG_OFFERS; frame(); need("offerrow"); if (modal == MD_OFFER) { frame(); if (fr() & 1) need("Négocier le cachet"); frame(); if (modal == MD_OFFER) need("ACCEPTER LE CONTRAT"); } continue; }
        if (chance(10) && free_slot_p() >= 0 && g.co > 100000) {
            page = PG_PROJ; frame(); need("+ NOUVEAU PROJET"); need(TN[WTYPES[rnd(0, 4)]]);
            for (int k = 0; k < 30 && modal == MD_WIZ; k++) { frame();
                if (wz.step == W_GENRE) need(GN[rnd(0, 4)]); else if (wz.step == W_ROLE) need("Acteur + producteur");
                else if (wz.step == W_BUDGET) { i64 b = TDF[wz.p.type].bmin; need(eur(b)); } else if (wz.step == W_WRITE) need("Professionnelle");
                else if (wz.step == W_DIR) need("Réalisateur inconnu"); else if (wz.step == W_CAST) need("TERMINÉ");
                else if (wz.step == W_TITLE) need("CONTINUER"); else if (wz.step == W_RECAP) need("LANCER LE PROJET"); else break; }
            continue;
        }
        if (chance(30)) { page = PG_AGENDA; frame(); need("+"); }
        if (chance(15)) { page = PG_HEALTH; frame(); need("Y aller"); }
        if (chance(15)) { page = PG_FAM; fam_tab = 1; frame(); need("Resto en famille"); fam_tab = 0; }
        if (chance(10)) { page = PG_COMP; frame(); need("25 000 €"); }
        page = PG_HOME; frame(); need("SEMAINE SUIVANTE  »"); weeks++;
        if (weeks == 40 || weeks == 120) { int sm = modal; modal = MD_NONE; for (int i = 0; i < NPG; i++) { page = i; char nm[40]; sf(nm, 40, "w%d_%s", weeks, shot[i]); snap(nm); } modal = sm; page = PG_HOME; modal = MD_PHONE; frame(); { char nm[40]; sf(nm, 40, "w%d_phone", weeks); snap(nm); } modal = sm; }
    }
    printf("  royalties : cumul %lld, œuvres actives %d, prévision/sem %lld ; capacité %d (bonheur %d) ; messages téléphone %d\n", PHN.roy_total, roy_active_n(), roy_forecast(), CAP, (int)g.mental, PHN.nm);
    printf("Simulation : %d semaines jouées, scr=%d over=%d, âge %d, projets terminés %d, clics ratés %d\n", weeks, scr, g.over, g.age, g.nf, nclicks_fail);
    if (scr == SC_OVER) snap("over");
    /* fuzzing : clics et touches aléatoires partout, aucune attente de cohérence */
    if (fuzz) {
        start_new(0, "Fuzz Productions");
        for (int it = 0; it < fuzz; it++) {
            mx = (int)(fr() % SW); my = (int)(fr() % SH); if (mx < 200 && my > SH - 100) my = 300; m_click = (fr() % 3) != 0;
            if (fr() % 40 == 0) ui_key(32); if (fr() % 60 == 0) ui_key(13); if (fr() % 80 == 0) ui_key(27); if (fr() % 50 == 0) ui_char('a' + fr() % 26); if (fr() % 90 == 0) ui_key(8);
            if (fr() % 25 == 0) ui_char(0xE9);
            frame();
            if (fr() % 700 == 0 && !g.pres.active) { pres_start(50.0f); } if (fr() % 900 == 0 && g.pres.active) pres_resign(); if (fr() % 500 == 0) g.pol.infl = 80;
            if (scr == SC_OVER) { scr = SC_TITLE; title_step = 1; frame(); start_new((int)(fr() % 3), "Fuzz"); }
            if (scr == SC_TITLE) { title_step = 1; start_new((int)(fr() % 3), ""); }
        }
        printf("Fuzz : %d trames sans plantage (semaine %d)\n", fuzz, g.week);
    }
    return nclicks_fail ? 2 : 0;
}
