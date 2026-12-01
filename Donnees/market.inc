#include "market_names.inc"
static int window_open(void) { return cur_month()%4==0; }
static int market_key(void) { return cur_year()*12+cur_month(); }
static int market_find(const char *name) {
    for(int i=0;i<g.season.count;i++) if(seq(g.season.people[i].name,name)) return i;
    return -1;
}
static int salary_base(int i){return 150+g.season.people[i].fee*6;}
static void contract_set(int i,int years,int salary){
    int y,m,d;date_of(g.day,&y,&m,&d);y+=years;
    if(m==1 && d==29 && (y%4 || (!(y%100) && y%400)))d=28;
    g.season.expires[i]=day_of(y,m,d);g.season.weekly_pay[i]=salary;
}
static int market_put(Person p,int owner) {
    int i=market_find(p.name);
    if(i<0) {
        if(g.season.count>=MARKET_CAP) return -1;
        i=g.season.count++;
    }
    if(owner==FREE_AGENT || owner==-2){g.season.expires[i]=0;g.season.weekly_pay[i]=0;}
    g.season.people[i]=p; g.season.owner[i]=(signed char)owner;
    return i;
}
enum { RESERVE=-3 };
static int market_group(int kind) { return kind==K_ACTOR ? 1 : kind==K_STAR ? 2 : 0; }
static int annual_slot(int i) {
    for(int k=0;k<30;k++) if(g.season.annual[k]==i) return k;
    return -1;
}
static int transfers_open(void) { return cur_month()==4 || cur_month()==8; }
static void draft_close(void) {
    if(g.season.draft_closed) return;
    int totals[NCOMP]={0};
    for(int i=0;i<g.season.count;i++) if(g.season.owner[i]>0) totals[g.season.owner[i]-1]++;
    for(int k=0;k<30;k++) {
        int i=g.season.annual[k]; if(i<0 || g.season.owner[i]!=0) continue;
        int best=-1,start=rnd(0,NCOMP-1);
        for(int j=0;j<NCOMP;j++) {
            int h=(start+j)%NCOMP;
            if(g.biz.cotype && h==g.biz.host) continue;
            if(best<0 || totals[h]<totals[best]) best=h;
        }
        g.season.owner[i]=1+best;totals[best]++;contract_set(i,rnd(1,5),salary_base(i));
    }
    g.season.draft_closed=1;
}
static void draft_draw(int year) {
    Season *s=&g.season;
    s->draft_year=year;s->draft_closed=0;s->draft_mask=0;s->free_signs=0;
    for(int k=0;k<30;k++) {
        int kind=k<10 ? K_YOUNG : k<20 ? K_ACTOR : K_STAR;
        if(k==9 && (year-s->draft_start)%2==1) kind=K_SUPERSTAR;
        int ids[MARKET_CAP],n=0;
        for(int i=0;i<s->count;i++) if(s->owner[i]==RESERVE && s->people[i].kind==kind && !deceased(s->people[i].name)) ids[n++]=i;
        if(!n && kind==K_SUPERSTAR) {
            for(int i=0;i<s->count;i++) if(s->owner[i]==RESERVE && s->people[i].kind==K_YOUNG && !deceased(s->people[i].name)) ids[n++]=i;
        }
        int pick=n ? ids[rnd(0,n-1)] : -1;
        s->annual[k]=pick;if(pick>=0) s->owner[pick]=0;
    }
}
static void market_clock(void) {
    Season *s=&g.season;if(!s->draft_start) return;
    if(!s->contract_version){
        for(int i=0;i<s->count;i++){
            int owner=s->owner[i];
            if(owner>0 || owner==-1)contract_set(i,rnd(1,5),salary_base(i));
            else if(owner==0 && annual_slot(i)<0)s->owner[i]=FREE_AGENT;
        }
        s->contract_version=1;
    }
    if(s->window!=market_key()) {
        s->window=market_key();s->buys=0;memset(s->bid,0,sizeof s->bid);
    }
    if(cur_year()>s->draft_year) { draft_close();draft_draw(cur_year()); }
    if(cur_year()==s->draft_year && cur_month()>0) draft_close();
}
static void draft_setup(void) {
    Season *s=&g.season;
    for(int i=0;i<s->count;i++) if(s->owner[i]>=0) s->owner[i]=RESERVE;
    int youth=0;
    for(int i=0;i<s->count;i++) if(s->people[i].kind==K_YOUNG) youth++;
    while(youth<500 && s->count<MARKET_CAP) {
        Person p=gen_young(cur_year(),0);
        if(market_find(p.name)<0) {market_put(p,RESERVE);youth++;}
    }
    memset(s->bid,0,sizeof s->bid);
    s->draft_start=cur_year()+(cur_month()!=0);
    draft_draw((int)s->draft_start);
}
static void market_init(void) {
    if(g.season.initialized) { if(!g.season.draft_start) draft_setup();market_clock();return; }
    g.season.initialized=1;
    for(int i=0;i<1010;i++) {
        Person p={0}; p.used=1; p.kind=i<500 ? K_ACTOR : K_STAR;
        if(i<500) scpy(p.name,screen_names[i],32);
        else if(i>=501+NC+NSTARS && i<1000) scpy(p.name,stage_names[i-(501+NC+NSTARS)],32);
        scpy(p.job,i<500 ? "Interprète de cinéma" : "Tête d’affiche",44);
        p.age=24+i*7%32; p.star=(i<500 ? 42 : 73)+i%23;
        p.act=50+i*7%45;p.dir=32+i*3%54;p.pot=p.act;p.rel=40;
        if(i==500 || i==501) {
            scpy(p.name,i==500 ? "Lasalle" : "Furious Jumper",32); scpy(p.job,"Vidéaste",44);
        } else if(i>=502 && i<502+NC-1) {
            int k=i-501;scpy(p.name,CT0[k].name,32);scpy(p.job,CT0[k].job,44);p.act=CT0[k].act;p.star=CT0[k].star;
        } else if(i>=501+NC && i<501+NC+NSTARS) {
            const Fam *f=&STARS[i-501-NC];scpy(p.name,f->name,32);scpy(p.job,f->job,44);p.star=f->star;
        }
        p.retire=p.age+24;p.fee=fee_of(p.star,p.act);
        if(i>=1000) p=super_make(i-1000,cur_year());
        market_put(p,RESERVE);
    }
    for(int k=0;k<NACAD;k++) if(g.biz.ac[k].used && !g.biz.acs[k]) {
        Person p=g.biz.ac[k]; if(p.kind==K_POL) p.kind=K_STAR;
        market_put(p,0);
    }
    for(int j=0;j<NROS;j++) if(g.biz.ros[j].used) market_put(g.biz.ros[j],-1);
    if(g.biz.partner>0 && g.biz.partner<NC) {
        cancel_offers_for(g.biz.partner,1);g.biz.partner=-1;
    }
    draft_setup();market_clock();
}
static i64 market_price(const Person *p,int owner) {
    return owner==FREE_AGENT ? 0 : owner>0 ? (i64)p->fee*2000 : market_group(p->kind)==0 ? 500 : market_group(p->kind)==1 ? 1000 : 2000;
}
static int market_eligible(int i) {
    int owner=g.season.owner[i];
    if(owner==FREE_AGENT)return 1;
    if(owner>0) return transfers_open() && g.season.buys<2 && !(g.biz.cotype && owner==1+g.biz.host);
    return owner==0 && cur_month()==0 && !g.season.draft_closed && annual_slot(i)>=0 &&
        !(g.season.draft_mask & (1<<market_group(g.season.people[i].kind)));
}
static int market_contract(int i,int years,int salary) {
    market_clock();
    if(i<0 || i>=g.season.count) return bz(0,"Mercato fermé.");
    Person *p=&g.season.people[i];int owner=g.season.owner[i];
    if(!market_eligible(i) || deceased(p->name)) return bz(0,"Signature indisponible pour cette catégorie ou cette période.");
    if(years<1 || years>5)return bz(0,"Durée de contrat invalide.");
    int minimum=salary_base(i)*(85+5*years)/100;
    if(salary<minimum)return bz(0,"%s demande au moins %s par semaine pour cette durée.",p->name,eur(minimum));
    i64 price=market_price(p,owner);
    if(g.co<price || roster_n()>=NROS) return bz(0,"Trésorerie ou place en écurie insuffisante.");
    if(roster_add(p)<0) return bz(0,"Écurie complète.");
    pay_c(-price,owner ? "Rachat de contrat" : "Signature au marché");
    g.season.owner[i]=-1;g.biz.signed_n++;
    contract_set(i,years,salary);
    if(owner>0) g.season.buys++; else if(owner==0){g.season.draft_mask|=1<<market_group(p->kind);if(++g.season.free_signs==3) draft_close();}
    for(int k=0;k<NACAD;k++) if(seq(p->name,g.biz.ac[k].name)) g.biz.acs[k]=1;
    return bz(1,"%s rejoint ton écurie.",p->name);
}
static int market_buy(int i){return i>=0 && i<g.season.count?market_contract(i,3,salary_base(i)):bz(0,"Talent introuvable.");}
static void contracts_week(void){
    Season *s=&g.season;int candidate=-1,available=0;i64 payroll=0;
    for(int i=0;i<s->count;i++){
        int owner=s->owner[i];
        if(owner==FREE_AGENT){
            if(!deceased(s->people[i].name) && rnd(1,++available)==1)candidate=i;
            continue;
        }
        if(owner!=-1 && owner<=0)continue;
        if(!s->expires[i])contract_set(i,3,salary_base(i));
        if(g.day>=s->expires[i]){
            if(owner==-1)for(int j=0;j<NROS;j++)if(g.biz.ros[j].used && seq(g.biz.ros[j].name,s->people[i].name)){
                msg(YEL "Fin du contrat de %s." RST,s->people[i].name);roster_release(j);break;
            }
            s->owner[i]=FREE_AGENT;s->weekly_pay[i]=s->expires[i]=0;
        }else if(owner==-1)payroll+=s->weekly_pay[i];
    }
    if(payroll)pay_c(-payroll,"Salaires des talents");
    if(candidate>=0 && chance(35)){
        int house=rnd(0,NCOMP-1);
        if(g.biz.cotype && house==g.biz.host)house=(house+1)%NCOMP;
        s->owner[candidate]=house+1;contract_set(candidate,rnd(1,5),salary_base(candidate));
    }
}
static void market_week(void) {
    market_clock();contracts_week();
    for(int j=0;j<NROS;j++) {
        Person *p=&g.biz.ros[j];
        if(!p->used || !seq(g.season.bid[j].name,p->name)) g.season.bid[j].buyer=0;
        if(!transfers_open() || !p->used || g.season.bid[j].buyer || !chance(35)) continue;
        int buyer=1+rnd(0,NCOMP-1);
        if(g.biz.cotype && buyer==1+g.biz.host) buyer=buyer%NCOMP+1;
        scpy(g.season.bid[j].name,p->name,32);g.season.bid[j].buyer=buyer;
        g.season.bid[j].price=(i64)p->fee*rnd(1650,2450);
    }
}
static int market_sell(int j) {
    market_clock();
    if(j<0 || j>=NROS || !transfers_open() || !g.season.bid[j].buyer) return bz(0,"Offre expirée.");
    Person p=g.biz.ros[j];
    if(!p.used || !seq(p.name,g.season.bid[j].name)) return bz(0,"Contrat indisponible.");
    market_put(p,g.season.bid[j].buyer);pay_c(g.season.bid[j].price,"Vente de contrat");
    g.season.bid[j].buyer=0;roster_release(j);
    return bz(1,"Transfert de %s conclu.",p.name);
}
