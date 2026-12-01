/* La primaire se clôt sept jours avant le contrôle des parrainages.
   Les valeurs de soutien sont normalisées pour les seuls participants. */
static void confirm_primaries(void){
    Season *s=&g.season;
    if(opening_campaign()){primary_2027();return;}
    if(s->confirmed_primaries || g.day<s->primary_end-30 || g.day>=s->primary_end)return;
    compute_poll(g.pol.poll,0);
    int party=g.pol.party1?g.pol.party1-1:s->primary_host;
    invite_primary(6);invite_primary(22);invite_primary(9);
    if(primary_camp(party)<0){s->members=0;s->primary_host=party;}else propose_primary(party);
    if((!g.pol.party1 || g.pol.investi==2) && !s->members)
        for(int c=0;c<3;c++)if(s->camps[c]){propose_primary(s->camp_host[c]);break;}
    s->confirmed_primaries=1;
}
static int primary_open(void){
    confirm_primaries();
    Season *s=&g.season;
    return s->members && !s->primary_winner && g.day>=s->primary_end-30 && g.day<s->primary_end;
}
static float primary_strength(int i){
    Season *s=&g.season;
    if(i==NPARTY){
        float fit=0;
        for(int j=0;j<NPARTY;j++)if(s->members&(1<<j))fit+=1.0f/(1.0f+dist2(i,j));
        int count=0;for(int j=0;j<NPARTY;j++)if(s->members&(1<<j))count++;
        return 1+35*fit/count*prog_done()/(NDOM+9)+.25f*g.fame+.25f*g.pol.infl+
            (g.pol.party1?15*fclampf((g.week-g.pol.join_week)/52.0f,0,1):0)+s->debate_points[i];
    }
    return 22+fclampf(g.pol.base[i]*1.6f,2,42)+s->debate_points[i];
}
static int primary_unaffiliated(void){return !g.pol.party1 || g.pol.investi==2;}
static int can_join_primary(void){
    return is_cand() && primary_open() && !g.season.primary_join && !(g.pres.active && g.pol.terms>=2) &&
        (primary_unaffiliated() || (g.season.members&(1<<(g.pol.party1-1))));
}
static int primary_join_race(void){
    Season *s=&g.season;Pol *p=&g.pol;
    if(!can_join_primary())return pn(0,"Inscription indisponible.");
    s->primary_join=primary_unaffiliated()?-1:p->party1;
    return pn(1,"Inscription à la primaire enregistrée.");
}
static void spawn_rebel(void){
    Season *s=&g.season;Pol *p=&g.pol;
    if(!s->rebel_draw)return;
    int eligible[NPARTY],count=0,slot=-1;
    for(int i=0;i<NPARTY;i++){
        if((s->retired_tickets&(1<<i)) || (opening_campaign() && !initial_ticket[i] && !declared_ticket(i))){if(slot<0)slot=i;continue;}
        if(!(s->retired_tickets&(1<<i)) && party_joinable(i) && s->nominee[i][0] && !(p->investi==1 && i==p->party1-1))eligible[count++]=i;
    }
    if(slot<0 || !count)return;
    int party=eligible[rnd(0,count-1)],k=rnd(0,party_size(party)-1);
    const char *name=lead_name(party,k);
    if(seq(name,s->nominee[party]))name=lead_name(party,(k+1)%party_size(party));
    scpy(s->rebel_name,name,64);s->rebel_slot=slot+1;s->rebel_party=party+1;
    s->declaration[slot]=s->primary_end;s->signatures[slot]=rnd(500,680);
    msg(YEL "%s présente une candidature dissidente de %s." RST,s->rebel_name,PARTY[party].abbr);
}
static void resolve_primary_result(int elected){
    Season *s=&g.season;Pol *p=&g.pol;
    if((elected<0 && g.day<s->primary_end) || p->r1_done)return;
    float prior[NPARTY+1];compute_poll(prior,0);
    int local=primary_camp(s->primary_host);
    for(int c=0;c<3;c++)if(elected<0 && c!=local && s->camps[c] && !s->camp_win[c]){
        float best=-1,share=0;int winner=-1,sum=0;
        for(int i=0;i<NPARTY;i++)if(s->camps[c]&(1<<i)){
            float score=primary_strength(i)*frnd(.88f,1.12f);
            if(score>best){best=score;winner=i;}
            share+=prior[i];sum+=s->signatures[i];s->signatures[i]=0;
        }
        s->camp_win[c]=winner+1;s->camp_share[c]=.8f*share;
        s->retired_tickets|=s->camps[c]&~(1<<winner);s->signatures[winner]=sum;
        p->base[winner]=s->camp_share[c];
        msg(YEL "Primaire : %s obtient %s %% au niveau national." RST,cand_name(winner),dec(s->camp_share[c],1));
    }
    if(s->primary_winner)return;
    if(!s->members){if(s->primary_day)return;s->primary_day=g.day;spawn_rebel();return;}
    int player=s->primary_join!=0;
    float total=0,best=-1;int winner=-1,sum=player?p->spons:0;
    for(int i=0;i<=NPARTY;i++){
        if(i==NPARTY?!player:!(s->members&(1<<i)))continue;
        if(i<NPARTY)sum+=s->signatures[i];
        float votes=elected<0?primary_strength(i)*frnd(.88f,1.12f):s->hp[i]>0?primary_strength(i):0;
        s->primary_result[i]=votes;total+=votes;
        if(votes>best){best=votes;winner=i;}
    }
    if(elected>=0)winner=elected;
    if(winner<0)return;
    for(int i=0;i<=NPARTY;i++)s->primary_result[i]=100*s->primary_result[i]/total;
    float pooled=0;
    for(int i=0;i<NPARTY;i++)if(s->members&(1<<i))pooled+=prior[i];
    if(player)pooled+=prior[NPARTY];
    s->primary_winner=winner+1;
    s->primary_target=.8f*pooled;s->primary_day=g.day;s->camp_win[local]=winner+1;s->camp_share[local]=s->primary_target;
    s->retired_tickets|=s->members;if(winner<NPARTY){s->retired_tickets&=~(1<<winner);p->base[winner]=s->primary_target;}
    for(int i=0;i<NPARTY;i++)if(s->members&(1<<i))s->signatures[i]=0;
    if(winner==NPARTY){
        p->investi=s->primary_join>0?1:0;p->stage=ST_SPONS;p->tried_inv=1;p->spons=sum;p->momentum=fclampf(p->momentum+12,0,100);
        p->cfund+=(i64)(s->primary_target*120000);
    }else{
        s->signatures[winner]=sum;
        if(player && is_cand()){pol_withdraw();p->spons=0;p->tried_inv=1;}
    }
    msg(YEL "Primaire : %s représente la coalition avec %d parrainages." RST,cand_name(winner),sum);
    spawn_rebel();
}

static void resolve_primary(void){
    Season *s=&g.season;int best=-1,n=0;
    if(s->primary_debate==2 && !s->primary_winner && s->primary_join){
        for(int i=0;i<=NPARTY;i++)if((i==NPARTY || (s->members&(1<<i))) && s->hp[i]>0){
            n++;if(best<0 || primary_strength(i)>primary_strength(best))best=i;
        }
        if(best>=0 && (n==1 || s->debate_turn>=120)){resolve_primary_result(best);refresh_polls();return;}
    }
    resolve_primary_result(-1);
}
