static void transfer_inbox(int x,int y) {
    market_clock();static int page;int ids[NROS],count=0;
    for(int j=0;j<NROS;j++) if(g.season.bid[j].buyer && g.biz.ros[j].used &&
        seq(g.season.bid[j].name,g.biz.ros[j].name)) ids[count++]=j;
    if(page*7>=count) page=count ? (count-1)/7 : 0;
    if(!count) T(x+16,y+26,C_DIM,15,0,"Aucune offre de rachat. Les maisons proposent des transferts en mai et septembre.");
    for(int k=0;k<7 && page*7+k<count;k++) {
        int j=ids[page*7+k],ry=y+12+k*64;
        TF(x+16,ry,320,C_TXT,15,1,"%s",g.biz.ros[j].name);
        TF(x+16,ry+24,340,C_DIM,12,0,"%s",COMP[g.season.bid[j].buyer-1].name);
        T(x+368,ry+8,C_GRN,16,1,"%s",eur(g.season.bid[j].price));
        if(btn(x+570,ry,164,36,"Accepter la vente",C_GRN,1)) {market_sell(j);say(bz_ok ? C_GRN : C_RED,"%s",bz_msg);}
        if(btn(x+746,ry,146,36,"Refuser",C_PAN2,1)) g.season.bid[j].buyer=0;
    }
    page=cinema_pager(x+16,y+486,page,count,7);
}
static int market_matches(const char *name,const char *query) {
    if(!*query) return 1; name=parody_text(name);
    for(;*name;name++) {
        int i=0;
        while(query[i] && name[i]) {
            unsigned a=(unsigned char)name[i], b=(unsigned char)query[i];
            if(a>='A' && a<='Z') a+=32;
            if(b>='A' && b<='Z') b+=32;
            if(a!=b) break;
            i++;
        }
        if(!query[i]) return 1;
    }
    return 0;
}
static void page_academy(void) {
    static int category,origin,page,negotiating=-1,years,pct;
    static const char *cats[]={"Talents","Acteurs confirmés","Stars","Superstars"};
    static const int kinds[]={K_YOUNG,K_ACTOR,K_STAR,K_SUPERSTAR};
    int x=CX,y=CY;market_init();market_clock();
    T(x,y+2,C_TXT,22,1,"Marché des talents");
    tutorial_hint=negotiating>=0?"Ajuste la durée et le salaire hebdomadaire, puis propose ton contrat.":origin==2?"Les agents libres peuvent signer toute l’année. Clique sur Négocier.":origin==1?"En mai et septembre, propose un transfert pour recruter un talent sous contrat.":"En janvier, signe un talent de chaque catégorie de la sélection annuelle.";
    if(negotiating>=0){
        int i=negotiating,base=salary_base(i),salary=base*pct/100;
        Person *p=&g.season.people[i];
        panel(x,y+48,CW,350,"NÉGOCIATION DU CONTRAT");
        T(x+20,y+94,C_TXT,18,1,"%s",p->name);
        T(x+20,y+134,C_DIM,14,0,"Indemnité à la signature · %s",eur(market_price(p,g.season.owner[i])));
        T(x+20,y+180,C_TXT,16,1,"Durée · %d an(s)",years);
        if(btn(x+370,y+174,56,30,"−",C_PAN2,years>1))years--;
        if(btn(x+438,y+174,56,30,"+",C_PAN2,years<5))years++;
        T(x+20,y+226,C_TXT,16,1,"Salaire · %s / semaine",eur(salary));
        if(btn(x+370,y+220,56,30,"−",C_PAN2,pct>50))pct-=5;
        if(btn(x+438,y+220,56,30,"+",C_PAN2,pct<200))pct+=5;
        if(btn(x+20,y+296,250,38,"Proposer le contrat",C_ACC,1)){
            market_contract(i,years,base*pct/100);say(bz_ok?C_GRN:C_YEL,"%s",bz_msg);
            if(bz_ok)negotiating=-1;
        }
        if(btn(x+294,y+296,160,38,"Retour",C_PAN2,1))negotiating=-1;
        return;
    }
    if(cur_month()==0) TR(x+CW,y+8,C_GRN,13,1,"Janvier · une signature par catégorie · %d/3",g.season.free_signs);
    else if(transfers_open()) TR(x+CW,y+8,C_GRN,13,1,"Transferts · offres conclues %d/2",g.season.buys);
    else TR(x+CW,y+8,C_DIM,13,1,"Sélection en janvier · transferts en mai et septembre");
    for(int k=0;k<4;k++) if(btn(x+k*176,y+42,165,30,cats[k],category==k ? C_ACC : C_PAN2,1)) {category=k;page=0;}
    const char *filters[]={"Sélection annuelle","Sous contrat","Agents libres"};
    for(int k=0;k<3;k++) if(btn(x+k*150,y+82,145,26,filters[k],origin==k ? C_ACC : C_PAN2,1)) {origin=k;page=0;}
    static char query[32],previous[32];
    static int searching;
    if(searching) {
        field(x+466,y+77,240,query,32,"Nom du talent");
        if(btn(x+720,y+81,80,27,"Fermer",C_PAN2,1) || k_esc) { searching=0;query[0]=0;tbuf_next=0; }
    } else if(btn(x+466,y+82,170,26,"Rechercher",C_PAN2,1)) searching=1;
    if(!seq(query,previous)) {page=0;scpy(previous,query,32);}
    int ids[MARKET_CAP],count=0;
    for(int i=0;i<g.season.count;i++) {
        const Person *p=&g.season.people[i];int owner=g.season.owner[i];
        if((owner<=-2 && owner!=FREE_AGENT) || p->kind!=kinds[category] || deceased(p->name) || !market_matches(p->name,query)) continue;
        if(origin==2 && owner!=FREE_AGENT)continue;
        if(origin==0 && (owner==FREE_AGENT || annual_slot(i)<0)) continue;
        if(origin==1 && owner<=0) continue;
        ids[count++]=i;
    }
    TR(x+CW,y+88,C_DIM,13,0,"%d profils",count);
    page=cinema_pager(x,y+541,page,count,8);
    for(int k=0;k<8 && page*8+k<count;k++) {
        int i=ids[page*8+k],owner=g.season.owner[i],ry=y+125+k*50;
        Person *p=&g.season.people[i];i64 price=market_price(p,owner);
        d_rect(x,ry,CW,46,k%2 ? C_PAN : C_PAN2);
        TF(x+10,ry+3,252,C_TXT,15,1,"%s",p->name);
        TF(x+10,ry+24,250,C_DIM,12,0,"%s",p->job);
        TF(x+273,ry+5,215,C_CYN,13,1,"%s",owner>0 ? COMP[owner-1].name : owner==-1 ? "Ton écurie" : "Libre");
        T(x+273,ry+24,C_DIM,12,0,"Jeu %d · Notoriété %d",p->act,p->star);
        T(x+506,ry+5,C_TXT,13,0,"Cachet %s",eur((i64)p->fee*1000));
        if(owner>=0) T(x+506,ry+24,C_YEL,12,0,"%s %s",owner ? "Rachat" : "Prime",eur(price));
        int available=market_eligible(i) && g.co>=price && roster_n()<NROS;
        if(btn(x+772,ry+6,185,32,owner==-1 ? "Dans ton écurie" : "Négocier",C_ACC,available)) {
            negotiating=i;years=3;pct=100;
        }
    }
}
