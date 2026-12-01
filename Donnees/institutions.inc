static const char *const free_pm[]={"Teddy Riner","Sylvain Durif","Éric Judor","Tibo InShape","Augustin Billetdoux","Gilles Platret"};
#define FREE_PM_COUNT ((int)(sizeof free_pm/sizeof free_pm[0]))
/* Independent electoral tickets share a parliamentary group. */
static int parliamentary_group(int i){return party_joinable(i)?i:NPARTY;}
;
static const char *const optional_min[]={"Culture","Sports","Logement","Numérique","Outre-mer","Jeunesse"};
static int governing_party(void) { if(!g.pres.active)return parliamentary_group(g.season.president_party);return g.pol.party1 ? g.pol.party1-1 : NPARTY; }
static const char *group_name(int i) { return i==NPARTY ? "Indépendants" : PARTY[i].abbr; }
static const char *pm_name(int party,int index) {
    return party==NPARTY ? free_pm[(index>=0?index:0)%FREE_PM_COUNT] : lead_name(party,index);
}
static int shared_cabinet(void) {
    return g.season.appointed && g.season.pm_party!=governing_party() &&
        g.season.pm_party!=NPARTY && g.season.pm_party!=16 && g.season.pm_party!=18;
}
static int pm_group(void){
    if(g.pres.active)return g.season.appointed?parliamentary_group(g.season.pm_party):-1;
    if(g.season.office==1)return g.pol.party1?g.pol.party1-1:NPARTY;
    return parliamentary_group(governing_party());
}
static int government_bloc(int group){
    return group==parliamentary_group(governing_party()) || group==pm_group();
}
static void refresh_support(void){
    if(!g.season.election)return;
    int seats=g.pres.negotiated_support;
    for(int i=0;i<=NPARTY;i++)if(government_bloc(parliamentary_group(i)))seats+=g.season.deputies[i];
    g.pres.seats=(int)fclampf(seats,0,577);g.pres.cohab=g.pres.seats<200;
}
static int portfolio_active(int i){
    return i<NMIN || (g.season.optional & (1<<(i-NMIN)));
}
static int cabinet_conflict(int party,int member,int skip,int limit){
    Season *s=&g.season;
    const char *name=pm_name(party,member);
    char candidate[96];scpy(candidate,name,sizeof candidate);
    if(!g.pres.active && seq(candidate,s->incumbent_name))return 1;
    if(s->office!=1 && s->appointed && seq(candidate,pm_name(s->pm_party,s->pm_index)))return 1;
    for(int j=0;j<limit;j++)if(j!=skip && portfolio_active(j) && s->cabinet_party[j] &&
        seq(candidate,pm_name(s->cabinet_party[j]-1,s->cabinet_person[j])))return 1;
    return 0;
}
static void cabinet_form(void){
    Season *s=&g.season;int n=0;
    if(s->forming_cabinet || (!s->appointed && s->office!=1))return;
    for(int i=0;i<NMIN+6;i++)if(portfolio_active(i)){
        int party=s->cabinet_party[i]-1;
        int own=parliamentary_group(governing_party()),pm=s->office==1?own:parliamentary_group(s->pm_party);
        if(party<0)party=(n%2)?pm:own;
        int start=s->cabinet_person[i],done=0;
        for(int t=0;t<=NPARTY && !done;t++){
            int group=(party+t)%(NPARTY+1);
            if(group!=NPARTY && !party_joinable(group))continue;
            int size=group==NPARTY?FREE_PM_COUNT:party_size(group);
            for(int k=0;k<size;k++){
                int member=(start+k)%size;
                if(cabinet_conflict(group,member,i,i))continue;
                s->cabinet_party[i]=group+1;s->cabinet_person[i]=member;s->cabinet[i]=group;done=1;break;
            }
        }
        n++;
    }
    s->cabinet_count=n;
}
static void dismiss_cabinet(void){
    Season *s=&g.season;s->cabinet_count=s->suggestion=0;
    for(int i=0;i<NMIN+6;i++){s->cabinet_party[i]=0;s->cabinet_person[i]=rnd(0,14);}
    if(g.pres.active)s->appointed=0;
    else if(s->office==1)s->forming_cabinet=1;
    refresh_support();
}
static void answer_invitation(int accept){
    Season *s=&g.season;int offer=s->invitation;
    if(!offer)return;
    if(!accept && offer==1){s->invitation=2;return;}
    s->forming_cabinet=0;s->invitation=0;s->office=accept?offer:0;
    s->pm_party=parliamentary_group(s->president_party);s->pm_index=1;s->appointed=1;
    if(s->pm_party<NPARTY && seq(pm_name(s->pm_party,1),s->incumbent_name))s->pm_index=2;
    cabinet_form();refresh_support();
}
static int appoint_pm(int party,int index) {
    if(!g.pres.active || party<0 || party>NPARTY || index<0 ||
       index>=(party==NPARTY ? FREE_PM_COUNT : party_size(party))) return pn(0,"Candidature indisponible.");
    if(g.season.appointed && g.season.pm_party==party && g.season.pm_index==index) return pn(0,"Déjà en fonction.");
    if(g.season.appointed && g.pres.cap<25) return pn(0,"Il faut 25 points de capital pour changer de Premier ministre.");
    if(g.season.appointed) { g.pres.cap-=25;g.pres.pm_changes++; }
    g.season.pm_party=party;g.season.pm_index=index;g.season.appointed=1;g.season.trust_pm=65;
    for(int i=0;i<NMIN+6;i++){g.season.cabinet_party[i]=0;g.season.cabinet_person[i]=(index+i+1)%10;}
    roll_ministers(50);cabinet_form();refresh_support();
    return pn(1,"%s prend la tête du gouvernement.",pm_name(party,index));
}
static void parliamentary_vote(void) {
    float poll[NPARTY+1];compute_poll(poll,0);
    int own=governing_party();
    float sum=0,current=0;
    for(int i=0;i<=NPARTY;i++){sum+=g.pol.v1[i];current+=poll[i];}
    if(sum>90){
        float by_party[NPARTY+1]={0};
        for(int i=0;i<=NPARTY;i++){
            int group=i<NPARTY && g.season.result_party[i]?g.season.result_party[i]-1:i;
            by_party[group]+=g.pol.v1[i];
        }
        if(g.season.rebel_slot){int slot=g.season.rebel_slot-1;poll[ticket_party(slot)]+=poll[slot];poll[slot]=0;}
        for(int i=0;i<=NPARTY;i++)poll[i]=current>0?.6f*by_party[i]+.4f*poll[i]:by_party[i];
    }
    else if(current==0)for(int i=0;i<NPARTY;i++)poll[i]=reference_poll[i];
    float weight[NPARTY+1],total=0;
    for(int i=0;i<=NPARTY;i++){
        if(party_joinable(i)){
            weight[i]=.50f*PARTY[i].base+.35f*poll[i]+.15f*reference_poll[i];
            if(i==own)weight[i]+=3+.12f*poll[NPARTY];
        }else weight[i]=.08f*poll[i];
        total+=weight[i];
    }
    float remainder[NPARTY+1];int assigned=0;
    for(int i=0;i<=NPARTY;i++){
        float exact=577*weight[i]/total;
        g.season.deputies[i]=(int)exact;assigned+=(int)exact;remainder[i]=exact-(int)exact;
    }
    while(assigned<577){
        int best=0;for(int i=1;i<=NPARTY;i++)if(remainder[i]>remainder[best])best=i;
        g.season.deputies[best]++;remainder[best]=-1;assigned++;
    }
    g.season.election=1;g.pres.negotiated_support=0;refresh_support();
}
