static int head_reserved(int i){return i==1 || i==5 || i==6;}
static int ministry_of(int d){
    static const int sectors[12]={0,7,7,3,2,1,1,4,6,5,7,1};
    return sectors[d<NDOM?d:XREF[d-NDOM].domain];
}
static int eligible_law(int d){
    if(d<0 || d>=59 || LAW_VOTE(d) || LAW_ADOPT(d))return 0;
    if(g.season.office==2 && ministry_of(d)!=g.season.portfolio)return 0;
    return d<NDOM ? !g.pres.ref_st[d] : !LAW_STATE(d-NDOM);
}
static void new_ballot(void){
    g.season.ballot_cycle=g.pol.cyc;g.season.ballot_day=g.day+100;
    g.pol.base[0]=0;ensure_cycle();
    msg(YEL "Présidentielle anticipée : premier tour dans 100 jours." RST);
}
static int bill_author(int d){
    if(g.season.office==2 && g.season.portfolio==ministry_of(d))return g.pol.party1?g.pol.party1-1:NPARTY;
    int party=g.season.cabinet_party[ministry_of(d)];
    return party?party-1:parliamentary_group(governing_party());
}
static int vote_bill(int d,int pos,int author){
    if(!eligible_law(d) || pos< -2 || pos>2)return pn(0,"Texte indisponible.");
    int yes=0;
    for(int i=0;i<=NPARTY;i++){
        int group=parliamentary_group(i);
        if(government_bloc(group) || group==author){yes+=g.season.deputies[i];continue;}
        int axis=i==NPARTY?0:PARTY[i].ax[0];
        float backing=fclampf(.82f-.16f*abs_i(axis-pos)+frnd(-.13f,.13f),.04f,.98f);
        yes+=iround(g.season.deputies[i]*backing);
    }
    yes=(int)fclampf(yes+g.pres.negotiated_support,0,577);
    if(yes<289)return pn(0,"Rejet du Parlement : %d voix pour.",yes);
    if(g.pres.active)LAW_VOTE(d)=pos+3;
    else {LAW_ADOPT(d)=pos+3;ref_begin(d,pos);}
    return pn(1,"Adopté par %d députés sur 577.",yes);
}
static void trust_check(void){
    Season *s=&g.season;
    if(g.pres.active && s->appointed && s->trust_pm<25){
        dismiss_cabinet();s->trust_pm=60;
        msg(RED "Le gouvernement démissionne. Nomme un Premier ministre." RST);
    }else if(s->office && (s->trust_pres<25 || (s->office==2 && s->trust_pm<25))){
        s->office=0;s->suggestion=0;msg(RED "Tu es relevé de tes fonctions gouvernementales." RST);
    }
}
static void government_week(void){
    Season *s=&g.season;
    if(g.v9.regime==2 || (!g.pres.active && !s->office))return;
    if(!g.pres.active){
        for(int d=0;d<NDOM;d++)if(g.pres.ref_st[d]==1 && --g.pres.ref_wk[d]<=0)ref_done(d);
        pres_extra_week();
    }
    if(g.pres.active && g.pres.pop<20){msg(RED "Coup d’État : la présidence prend fin." RST);pres_end(3);new_ballot();return;}
    int month=cur_year()*12+cur_month();if(s->month_gov==month)return;s->month_gov=month;
    if(g.pres.active && g.pres.pop<=30){
        int risk=10+(int)((30-g.pres.pop)*2);
        if(chance(risk)){msg(RED "La motion de destitution est adoptée." RST);pres_end(3);new_ballot();return;}
        msg(YEL "La motion de destitution échoue." RST);
    }
    if(s->office==1 && g.pol.party1==s->president_party+1){int opposition=0,posts=0;
        for(int i=0;i<NMIN+6;i++)if(!head_reserved(i) && (i<NMIN || (s->optional&(1<<(i-NMIN))))){
            posts++;int app=s->cabinet_party[i]-1, own=s->president_party;
            if(app>=0 && app<NPARTY && app!=own && (abs_i(PARTY[app].ax[0]-PARTY[own].ax[0])+abs_i(PARTY[app].ax[1]-PARTY[own].ax[1])>=2))opposition++;
        }
        if(opposition*2>posts)s->trust_pres-=8;
    }
    if(s->suggestion && s->office){if(s->office==1)s->trust_pres-=3;else s->trust_pm-=3;}
    trust_check();
    if(s->forming_cabinet)return;
    if(!s->office && !(g.pres.active && s->appointed && s->election))return;
    cabinet_form();
    int start=rnd(0,58),fallback=-1,chosen=-1;
    for(int k=0;k<59;k++){
        int d=(start+k)%59;if(!eligible_law(d))continue;
        if(fallback<0)fallback=d;
        if(bill_author(d)==laws[d].party){chosen=d;break;}
    }
    int d=chosen>=0?chosen:fallback;
    if(d>=0){
        int author=bill_author(d);
        int pos=author==laws[d].party?laws[d].preferred-2:author<NPARTY?PARTY[author].ax[0]:rnd(-2,2);
        if(g.pres.active){vote_bill(d,pos,author);msg(CYN "%s · %s : %s" RST,group_name(author),laws[d].name,pn_msg_);}
        else {g.pres.suggestion_party=author+1;s->suggestion=d+1;s->suggestion_pos=pos;msg(CYN "Un ministre te soumet un texte dans Politique > Ministres." RST);}
    }
}
