/* quest.inc - succès permanents. 50 quêtes, la plupart évaluées à partir de
 * l'état du jeu, les événements uniques étant mémorisés dans Game.quest. */
enum {
 Q_INCOME, Q_PRES, Q_DISC, Q_ACCIDENT, Q_FLIRT, Q_CASH, Q_PROJECT,
 Q_FAME, Q_PRESTIGE, Q_ACT, Q_WRITE, Q_DIR, Q_MENTAL, Q_HEALTH,
 Q_FAMILY, Q_AGE, Q_ROSTER, Q_SIGN, Q_DUO, Q_RETIRED, Q_WIN,
 Q_ERADICATE, Q_CLICKS, Q_CHARM, Q_MARRIAGE, Q_DIVORCE, Q_GERARD,
 Q_FIRE, Q_LOTO, Q_POL_INFL, Q_CAND, Q_MOVIES_EARN
};
typedef struct { const char *title; int kind; i64 goal; } QuestD;
static const QuestD QUESTS[50] = {
 {"Gagner 1 000 000 € au cumulé",Q_INCOME,1000000},
 {"Devenir président de la République",Q_PRES,1},
 {"Découvrir 10 molécules inédites",Q_DISC,10},
 {"Voir son conjoint mourir dans un accident",Q_ACCIDENT,1},
 {"Flirter avec Éric dans le Dating Sim",Q_FLIRT,3},
 {"Gagner 10 000 € au cumulé",Q_INCOME,10000},
 {"Gagner 100 000 € au cumulé",Q_INCOME,100000},
 {"Gagner 5 000 000 € au cumulé",Q_INCOME,5000000},
 {"Gagner 10 000 000 € au cumulé",Q_INCOME,10000000},
 {"Gagner 50 000 000 € au cumulé",Q_INCOME,50000000},
 {"Posséder 1 000 000 € en liquide",Q_CASH,1000000},
 {"Posséder 10 000 000 € en liquide",Q_CASH,10000000},
 {"Terminer un nouveau projet",Q_PROJECT,1},
 {"Terminer 5 nouveaux projets",Q_PROJECT,5},
 {"Terminer 10 nouveaux projets",Q_PROJECT,10},
 {"Terminer 25 nouveaux projets",Q_PROJECT,25},
 {"Atteindre 80 en notoriété",Q_FAME,80},
 {"Atteindre 95 en notoriété",Q_FAME,95},
 {"Atteindre 70 en prestige",Q_PRESTIGE,70},
 {"Atteindre 90 en prestige",Q_PRESTIGE,90},
 {"Atteindre 90 en jeu d'acteur",Q_ACT,90},
 {"Atteindre 99 en jeu d'acteur",Q_ACT,99},
 {"Atteindre 80 en écriture",Q_WRITE,80},
 {"Atteindre 75 en réalisation",Q_DIR,75},
 {"Atteindre 90 en bonheur",Q_MENTAL,90},
 {"Atteindre 90 en santé",Q_HEALTH,90},
 {"Atteindre 90 en famille",Q_FAMILY,90},
 {"Fêter ses 60 ans",Q_AGE,60},
 {"Fêter ses 65 ans",Q_AGE,65},
 {"Recruter un talent dans son écurie",Q_ROSTER,1},
 {"Avoir 5 talents dans son écurie",Q_ROSTER,5},
 {"Avoir 15 talents dans son écurie",Q_ROSTER,15},
 {"Signer 10 talents via l'Académie",Q_SIGN,10},
 {"Réaliser un projet en duo",Q_DUO,1},
 {"Réaliser 5 projets en duo",Q_DUO,5},
 {"Voir 3 talents partir à la retraite",Q_RETIRED,3},
 {"Découvrir sa première molécule",Q_DISC,1},
 {"Découvrir 5 molécules inédites",Q_DISC,5},
 {"Découvrir 20 molécules inédites",Q_DISC,20},
 {"Gagner contre les zombies",Q_WIN,1},
 {"Gagner 5 combats contre les zombies",Q_WIN,5},
 {"Éradiquer une épidémie zombie",Q_ERADICATE,1},
 {"Cliquer 100 fois sur le cœur",Q_CLICKS,100},
 {"Cliquer 1 000 fois sur le cœur",Q_CLICKS,1000},
 {"Produire 1 million de charme cumulé",Q_CHARM,1000000},
 {"Se marier",Q_MARRIAGE,1},
 {"Divorcer",Q_DIVORCE,1},
 {"Faire exaucer un vœu par Gérard",Q_GERARD,1},
 {"Survivre à un incendie de maison",Q_FIRE,1},
 {"Remporter le fabuleux euro au loto",Q_LOTO,1}
};
static i64 quest_value(int kind) {
    switch (kind) {
    case Q_INCOME: return g.tot_in;
    case Q_PRES: {
        if (g.pres.active) return 1;
        for (int i=0;i<g.pol.hist_n;i++) if (g.pol.hist_res[i] == RS_WON) return 1;
        return 0;
    }
    case Q_DISC: return g.med.discoveries;
    case Q_ACCIDENT: return g.quest.spouse_accident;
    case Q_FLIRT: { DEnt *e = ent_find("Éric Judor"); return e ? e->stage : 0; }
    case Q_CASH: return g.cash;
    case Q_PROJECT: return g.cinema.archived+g.nf-6;
    case Q_FAME: return (i64)g.fame;
    case Q_PRESTIGE: return (i64)g.prestige;
    case Q_ACT: return (i64)g.act;
    case Q_WRITE: return (i64)g.wri;
    case Q_DIR: return (i64)g.dir;
    case Q_MENTAL: return (i64)g.mental;
    case Q_HEALTH: return (i64)g.health;
    case Q_FAMILY: return (i64)g.family;
    case Q_AGE: return g.age;
    case Q_ROSTER: return roster_n();
    case Q_SIGN: return g.biz.signed_n;
    case Q_DUO: return g.biz.nduo;
    case Q_RETIRED: return g.biz.retired_n;
    case Q_WIN: return g.med.won;
    case Q_ERADICATE: return g.med.eradicated;
    case Q_CLICKS: return LV.clicks;
    case Q_CHARM: return LV.total_m / 1000;
    case Q_MARRIAGE: return LV.nwed;
    case Q_DIVORCE: return LV.ndiv;
    case Q_GERARD: return g.gerard.last_year > 0;
    case Q_FIRE: return g.quest.fire;
    case Q_LOTO: return g.quest.lottery;
    default: return 0;
    }
}
static int quest_count(void) {
    int n=0; for (int i=0; i<50; i++) if (g.quest.bits & (1ULL << i)) n++;
    return n;
}

/* Each row progresses independently. Thresholds of a given kind are ascending. */
static const int quest_tracks[5][13]={
 {5,6,0,7,8,9,10,11,-1},
 {12,13,14,15,16,17,18,19,20,21,22,23,-1},
 {29,30,31,32,33,34,35,27,28,1,-1},
 {36,37,2,38,39,40,41,47,48,49,-1},
 {42,43,44,4,45,46,24,25,26,3,-1}
};
static int active_quest(int lane){
    int saved=g.season.active_challenges[lane]-1;
    if(saved>=0 && saved<50 && !(g.season.quest_paid&(1ULL<<saved)))return saved;
    for(int offset=0;offset<5;offset++){
        const int *track=quest_tracks[(lane+offset)%5];
        for(int k=0;track[k]>=0;k++){
            int id=track[k];
            if(g.season.quest_paid&(1ULL<<id))continue;
            int available=1;
            for(int j=0;j<5;j++)if(g.season.active_challenges[j]==id+1)available=0;
            for(int j=0;j<50;j++)if(QUESTS[j].kind==QUESTS[id].kind && QUESTS[j].goal<QUESTS[id].goal &&
                !(g.season.quest_paid&(1ULL<<j)))available=0;
            if(available){g.season.active_challenges[lane]=id+1;g.season.quest_start[lane]=quest_value(QUESTS[id].kind);return id;}
        }
    }
    return -1;
}
static int quest_reward(int id){
    static const int euros[50]={25000,500000,45000,90000,5000,1000,7500,75000,150000,500000,
    30000,200000,1500,8000,20000,80000,25000,75000,15000,60000,35000,100000,
    24000,20000,15000,15000,15000,50000,125000,2000,15000,65000,50000,5000,25000,65000,
    2500,15000,100000,10000,45000,120000,1000,10000,60000,15000,12000,5000,40000,150000};
    return euros[id];
}

static void quest_activate(void){
    unsigned long long keep=g.season.quest_paid;
    for(int lane=0;lane<5;lane++){
        int id=active_quest(lane);
        if(id<0)continue;
        keep|=1ULL<<id;
        if(!g.season.quest_tracking)g.season.quest_start[lane]=quest_value(QUESTS[id].kind);
    }
    if(!g.season.quest_tracking){g.quest.bits&=keep;g.season.quest_tracking=1;}
}
static void quest_event(int kind){
    for(int lane=0;lane<5;lane++){
        int id=g.season.active_challenges[lane]-1;
        if(id>=0 && QUESTS[id].kind==kind)g.quest.bits|=1ULL<<id;
    }
}
static void quest_eric_flirt(void){quest_event(Q_FLIRT);}
static i64 quest_progress(int lane,int id){
    const QuestD *q=&QUESTS[id];
    i64 value=quest_value(q->kind),start=g.season.quest_start[lane];
    switch(q->kind){
    case Q_ACCIDENT:case Q_FIRE:case Q_LOTO:case Q_PRES:case Q_GERARD:case Q_FLIRT:
        return 0; /* These are recorded when the action happens. */
    case Q_CASH:case Q_FAME:case Q_PRESTIGE:case Q_ACT:case Q_WRITE:case Q_DIR:
    case Q_MENTAL:case Q_HEALTH:case Q_FAMILY:case Q_AGE:case Q_ROSTER:
        if(value<start)g.season.quest_start[lane]=value;
        return value>=q->goal && value<=start?0:value;
    default:{
        i64 prior=0;
        for(int i=0;i<50;i++)if((g.season.quest_paid&(1ULL<<i)) && QUESTS[i].kind==q->kind &&
            QUESTS[i].goal<q->goal && QUESTS[i].goal>prior)prior=QUESTS[i].goal;
        i64 progress=prior+value-start;return progress>0?progress:0;
    }}
}
static int quest_scan(void){
    quest_activate();
    int count=0;
    for(int lane=0;lane<5;lane++){
        int id=g.season.active_challenges[lane]-1;
        if(id<0 || (g.quest.bits&(1ULL<<id)))continue;
        if(quest_progress(lane,id)>=QUESTS[id].goal){g.quest.bits|=1ULL<<id;count++;}
    }
    return count;
}
