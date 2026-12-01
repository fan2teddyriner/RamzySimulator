static Game tmpg;
/* Conversion intégrale des parties enregistrées avec 16 candidats.
   Le pointeur Ramzy passe de l'indice 16 à 19, sans perdre les choix et campagnes. */
static GameLegacyV4 legacy_g;
#define LEG_COPY(oldfld, endfld, newfld) memcpy(&tmpg.pol.newfld, &legacy_g.pol.oldfld, (int)((char *)&legacy_g.pol.endfld - (char *)&legacy_g.pol.oldfld))
static void restore_save_v4(void) {
    Pol *n = &tmpg.pol; PolLegacyV4 *o = &legacy_g.pol;
    /* Toutes les données du jeu hors politique sont inchangées. */
    memcpy(&tmpg, &legacy_g, (int)((char *)&legacy_g.pol - (char *)&legacy_g));
    memcpy(n, o, (int)((char *)&o->cand - (char *)o));
    memcpy(n->cand, o->cand, sizeof o->cand);
    memcpy(n->base, o->base, sizeof o->base);
    memcpy(n->drift, o->drift, sizeof o->drift);
    memcpy(n->poll, o->poll, sizeof o->poll[0] * 16);
    memcpy(n->r1, o->r1, sizeof o->r1[0] * 16);
    n->poll[NPARTY] = o->poll[16]; n->r1[NPARTY] = o->r1[16];
    LEG_COPY(r2a, rallied, r2a);
    memcpy(n->rallied, o->rallied, sizeof o->rallied);
    memcpy(n->ralltry, o->ralltry, sizeof o->ralltry);
    /* Copier les champs un par un : l'alignement du long long diffère
       entre les deux tailles de tableaux Pol (16 vs 19). */
    n->r2sa = o->r2sa; n->r2sb = o->r2sb;
    n->cfund = o->cfund; n->cspent = o->cspent; n->cdebt = o->cdebt;
    n->last_res = o->last_res; n->last_s1 = o->last_s1; n->last_s2 = o->last_s2;
    n->hist_n = o->hist_n;
    memcpy(n->hist_year, o->hist_year, sizeof o->hist_year);
    memcpy(n->hist_res, o->hist_res, sizeof o->hist_res);
    memcpy(n->hist_s1, o->hist_s1, sizeof o->hist_s1);
    n->debate_done = o->debate_done; n->debate_bonus = o->debate_bonus;
    n->part1 = o->part1; n->part2 = o->part2; n->spons_tour = o->spons_tour;
    memcpy(n->v1, o->v1, sizeof o->v1[0] * 16);
    n->v1[NPARTY] = o->v1[16];
    LEG_COPY(vsa, vcand, vsa);
    memcpy(n->vcand, o->vcand, sizeof o->vcand);
    memcpy(&n->va, &o->va, (int)((char *)(o + 1) - (char *)&o->va));
    if (n->r2a == 16) n->r2a = NPARTY;
    if (n->r2b == 16) n->r2b = NPARTY;
    if (n->va == 16) n->va = NPARTY;
    if (n->vb == 16) n->vb = NPARTY;
    if (n->vwin == 16) n->vwin = NPARTY;
    /* Les candidats existants gardent leurs proportions ; les 3 nouveaux
       reçoivent précisément 2 %, 1 %, 0,1 % en début de cycle. */
    if (n->base[0] > 0.0f) for (int k = 0; k < 16; k++) n->base[k] *= 0.969f;
    n->base[16] = 2.0f; n->base[17] = 1.0f; n->base[18] = 0.1f;
    memcpy(&tmpg.pres, &legacy_g.pres, sizeof tmpg.pres);
    memcpy(&tmpg.biz, &legacy_g.biz, (int)((char *)&legacy_g.biz.lead_ret - (char *)&legacy_g.biz));
    memcpy(tmpg.biz.lead_ret, legacy_g.biz.lead_ret, sizeof legacy_g.biz.lead_ret);
    memcpy(tmpg.biz.succ, legacy_g.biz.succ, sizeof legacy_g.biz.succ);
    memcpy(&tmpg.biz.cut_total, &legacy_g.biz.cut_total, (int)((char *)(&legacy_g.biz + 1) - (char *)&legacy_g.biz.cut_total));
    memcpy(&tmpg.lv, &legacy_g.lv, sizeof tmpg.lv);
    memcpy(&tmpg.med, &legacy_g.med, sizeof tmpg.med);
    memcpy(&tmpg.ph, &legacy_g.ph, sizeof tmpg.ph);
    tmpg.gerard.last_year = legacy_g.gerard.last_year;
    tmpg.gerard.due_week = legacy_g.gerard.due_week;
    tmpg.gerard.option = legacy_g.gerard.option;
    tmpg.gerard.target = legacy_g.gerard.target;
    tmpg.gerard.charm_x2 = legacy_g.gerard.charm_x2;
    memcpy(tmpg.gerard.polling, legacy_g.gerard.polling, sizeof legacy_g.gerard.polling);
    tmpg.eco.init = legacy_g.eco.init;
    tmpg.eco.party = legacy_g.eco.party;
    tmpg.eco.weeks = legacy_g.eco.weeks;
    tmpg.eco.gdp = legacy_g.eco.gdp;
    tmpg.eco.debt = legacy_g.eco.debt;
    tmpg.eco.infl = legacy_g.eco.infl;
    tmpg.eco.deficit = legacy_g.eco.deficit;
    tmpg.eco.growth = legacy_g.eco.growth;
    tmpg.eco.price_index = legacy_g.eco.price_index;
    tmpg.eco.shock = legacy_g.eco.shock;
    memcpy(&tmpg.quest, &legacy_g.quest, sizeof tmpg.quest);
}
#undef LEG_COPY
#include "save19.inc"
#include "save24.inc"
/* L'extension suit les films réellement archivés sur disque. */
static unsigned char save_buffer[sizeof(Game)+8];
static const unsigned season_tag=0x3154434Du;
static int cinema_bytes(const Game *state) {
    return (int)((const char*)&state->cinema.older[state->cinema.archived]-(const char*)state);
}
static int seq(const char *,const char *);
static void restore_market_job(char *job) {
    if(seq(job,"\x49\x6e\x74\x65\x72\x70\x72\xc3\x83\xc2\xa8\x74\x65\x20\x64\x65\x20\x63\x69\x6e\xc3\x83\xc2\xa9\x6d\x61")) scpy(job,"Interprète de cinéma",44);
    if(seq(job,"\x54\xc3\x83\xc2\xaa\x74\x65\x20\x64\xc3\xa2\xe2\x82\xac\xe2\x84\xa2\x61\x66\x66\x69\x63\x68\x65")) scpy(job,"Tête d’affiche",44);
    if(seq(job,"\x56\x69\x64\xc3\x83\xc2\xa9\x61\x73\x74\x65")) scpy(job,"Vidéaste",44);
}
static int load_save(void) {
    int hdr[2];
    if (!p_load(SAVEFILE, hdr, 8) || (hdr[0] != MAGIC && hdr[0]!=0x52414D5A && hdr[0]!=0x52414D5B) || hdr[1] <= 64 || hdr[1] > (int)sizeof(save_buffer)) return 0;
    memset(&tmpg, 0, sizeof tmpg);
    if (hdr[1] <= (int)sizeof(GameLegacyV4)) {
        memset(&legacy_g, 0, sizeof legacy_g);
        if (!p_load(SAVEFILE, &legacy_g, hdr[1])) return 0;
        restore_save_v4();
    } else if(hdr[0]==0x52414D5B){
        if(!p_load(SAVEFILE,save_buffer,hdr[1]))return 0;
        memset(&old24,0,sizeof old24);
        int prefix=(int)((char*)old24.cinema.older-(char*)&old24);
        memcpy(&old24,save_buffer,hdr[1]<prefix?hdr[1]:prefix);
        if(old24.cinema.archived<0 || old24.cinema.archived>FILM_ARCHIVE_MAX)return 0;
        int used=prefix+old24.cinema.archived*sizeof(Filmo);
        if(old24.cinema.archived && hdr[1]<used)return 0;
        if(old24.cinema.archived)memcpy(old24.cinema.older,save_buffer+prefix,used-prefix);
        convert24();
        if(hdr[1]>=used+4){
            unsigned tag;memcpy(&tag,save_buffer+used,4);int n=hdr[1]-used-4;
            if(tag!=season_tag || n>(int)sizeof(Season24))return 0;
            memcpy(&old24.season,save_buffer+used+4,n);
            Season24 *o=&old24.season;Season *s=&tmpg.season;
            memcpy(s,o,(char*)o->deputies-(char*)o);memcpy(s->deputies,o->deputies,24*sizeof(int));
            s->deputies[NPARTY]=o->deputies[24];s->election=o->election;
            memcpy(s->cabinet,o->cabinet,sizeof o->cabinet);s->cabinet_count=o->cabinet_count;
            memcpy(s->policy,o->policy,sizeof o->policy);s->draft_start=o->draft_start;
            s->draft_year=o->draft_year;s->draft_mask=o->draft_mask;s->draft_closed=o->draft_closed;
            memcpy(s->annual,o->annual,sizeof o->annual);s->manor_pending=o->manor_pending;s->manor_night=o->manor_night;
            s->ballot_day=o->ballot_day;s->ballot_cycle=o->ballot_cycle;s->endorsements=o->endorsements;
            memcpy(s->declaration,o->declaration,sizeof o->declaration);
            memcpy(s->signatures,o->signatures,sizeof o->signatures);
            memcpy(&s->clear_notice,&o->clear_notice,(char*)(o->cabinet_party+14)-(char*)&o->clear_notice);
            memcpy(&s->quest_paid,&o->quest_paid,sizeof *o-((char*)&o->quest_paid-(char*)o));
            if(s->president_party==24)s->president_party=NPARTY;
            if(tmpg.pres.suggestion_party==25)tmpg.pres.suggestion_party=NPARTY+1;
            for(int j=0;j<14;j++){
                if(s->cabinet[j]==24)s->cabinet[j]=NPARTY;
                if(s->cabinet_party[j]==25)s->cabinet_party[j]=NPARTY+1;
            }
            for(int j=24;j<NPARTY;j++){
                s->declaration[j]=o->declaration[23];
                s->signatures[j]=o->signatures[23];
            }
            if(!tmpg.pol.cyc && !s->ballot_day && !tmpg.pol.r1_done){
                tmpg.pol.base[24]=tmpg.pol.base[6];tmpg.pol.base[6]=0;
                tmpg.pol.poll[24]=tmpg.pol.poll[6];tmpg.pol.poll[6]=0;
                s->declaration[24]=o->declaration[6];s->signatures[24]=o->signatures[6];
                if(s->endorsements==7)s->endorsements=25;
            }
            if(s->pm_party==24)s->pm_party=NPARTY;
            if(s->count<0 || s->count>MARKET_CAP)return 0;
        }
    } else if(hdr[0]!=MAGIC){
        if(!p_load(SAVEFILE,save_buffer,hdr[1]))return 0;
        memset(&old19,0,sizeof old19);
        int prefix=(int)((char*)old19.cinema.older-(char*)&old19);
        memcpy(&old19,save_buffer,hdr[1]<prefix?hdr[1]:prefix);
        if(old19.cinema.archived<0 || old19.cinema.archived>FILM_ARCHIVE_MAX)return 0;
        int used=prefix+old19.cinema.archived*sizeof(Filmo);
        if(old19.cinema.archived && hdr[1]<used)return 0;
        if(old19.cinema.archived)memcpy(old19.cinema.older,save_buffer+prefix,used-prefix);
        convert19();
        if(hdr[1]>=used+4){
            unsigned tag;memcpy(&tag,save_buffer+used,4);int n=hdr[1]-used-4;
            if(tag!=season_tag || n>(int)sizeof(Season19))return 0;
            memcpy(&old19.season,save_buffer+used+4,n);
            Season19 *o=&old19.season;Season *s=&tmpg.season;
            memcpy(s,o,(char*)o->deputies-(char*)o);memcpy(s->deputies,o->deputies,19*sizeof(int));
            s->deputies[NPARTY]=o->deputies[19];s->election=o->election;
            memcpy(s->cabinet,o->cabinet,sizeof o->cabinet);s->cabinet_count=o->cabinet_count;
            memcpy(s->policy,o->policy,sizeof o->policy);s->draft_start=o->draft_start;
            s->draft_year=o->draft_year;s->draft_mask=o->draft_mask;s->draft_closed=o->draft_closed;
            memcpy(s->annual,o->annual,sizeof o->annual);s->manor_pending=o->manor_pending;s->manor_night=o->manor_night;
            s->trust_pres=s->trust_pm=65;
            if(s->pm_party==19)s->pm_party=NPARTY;
            if(s->count<0 || s->count>MARKET_CAP)return 0;
        }
    } else {
        if(!p_load(SAVEFILE,save_buffer,hdr[1])) return 0;
        int prefix=(int)((char*)tmpg.cinema.older-(char*)&tmpg);
        int first=hdr[1]<prefix ? hdr[1] : prefix;
        memcpy(&tmpg,save_buffer,first);
        if(tmpg.cinema.archived<0 || tmpg.cinema.archived>FILM_ARCHIVE_MAX) return 0;
        int used=cinema_bytes(&tmpg);
        if(tmpg.cinema.archived) {
            if(hdr[1]<used) return 0;
            memcpy(tmpg.cinema.older,save_buffer+prefix,used-prefix);
        }
        int old_season=(int)((char*)&tmpg.season.draft_start-(char*)&tmpg.season);
        int extension=hdr[1]-used-4;
        int previous=(int)((char*)&tmpg.season.manor_pending-(char*)&tmpg.season);
        if(extension==(int)((char*)&tmpg.season.real_names-(char*)&tmpg.season) || extension==(int)((char*)&tmpg.season.tutorial_active-(char*)&tmpg.season) || extension==(int)((char*)&tmpg.season.contract_version-(char*)&tmpg.season) || extension==(int)((char*)&tmpg.season.annual_roll-(char*)&tmpg.season) || extension==(int)((char*)&tmpg.season.ticket_key-(char*)&tmpg.season) || extension==(int)((char*)&tmpg.season.quest_start-(char*)&tmpg.season) || extension==(int)((char*)&tmpg.season.quest_paid-(char*)&tmpg.season) || extension==previous || extension==old_season || extension==(int)sizeof(Season)) {
            unsigned tag;memcpy(&tag,save_buffer+used,4);
            if(tag!=season_tag) return 0;
            memcpy(&tmpg.season,save_buffer+used+4,extension);
            if(tmpg.season.count<0 || tmpg.season.count>MARKET_CAP) return 0;
        }
    }
    if(tmpg.nf<0 || tmpg.nf>MAXF || tmpg.cinema.archived<0 ||
       tmpg.cinema.archived>FILM_ARCHIVE_MAX || tmpg.cinema.asked_count<0 ||
       tmpg.cinema.asked_count>96 || tmpg.cinema.dead_count<0 || tmpg.cinema.dead_count>NDATE+1)
        return 0;
    if(hdr[0]==MAGIC && tmpg.cinema.archived && hdr[1]<(int)((char*)&tmpg.cinema.older[tmpg.cinema.archived]-(char*)&tmpg))
        return 0;
    for(int i=0;i<tmpg.season.count;i++) restore_market_job(tmpg.season.people[i].job);
    for(int i=0;i<NROS;i++) if(tmpg.biz.ros[i].used) restore_market_job(tmpg.biz.ros[i].job);
    for(int i=0;i<NLED;i++) if(seq(tmpg.led[i].d,"\x53\x69\x67\x6e\x61\x74\x75\x72\x65\x20\x61\x75\x20\x6d\x61\x72\x63\x68\xc3\x83\xc2\xa9")) scpy(tmpg.led[i].d,"Signature au marché",44);
    tmpg.magic=MAGIC;tmpg.size = (int)sizeof(Game); return 1;
}
static int save_game(void) {
    int used=cinema_bytes(&g);
    int size=used+4+(int)sizeof(Season);
    memcpy(save_buffer,&g,used);
    memcpy(save_buffer+sizeof(int),&size,sizeof size);
    memcpy(save_buffer+used,&season_tag,4);
    memcpy(save_buffer+used+4,&g.season,sizeof(Season));
    return p_save(SAVEFILE,save_buffer,size);
}
