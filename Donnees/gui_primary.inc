static void primary_line(int actor,int target,const char *argument,int damage){
    const char *name=cand_name(target),*display=parody_text(name),*surname=display;
    while(*surname && *surname!=' ')surname++;
    if(*surname)surname++;else surname=display;
    const char *women[]={"Rachida","Valérie","Marine","Nathalie","Selma","Caroline","Ségolène","Sarah","Aurore","Sophie","Claire","Inès","Anne","Marie","Clémence","Manon","Mathilde","Sandrine","Marion","Élisabeth","Clara","Cécile","Nadine","Yaël"};
    int female=0;
    for(int i=0;i<sizeof(women)/sizeof(women[0]);i++){int n=slen(women[i]),j=0;while(j<n && name[j]==women[i][j])j++;if(j==n && name[j]==' ')female=1;}
    char line[250];sf(line,sizeof line,"%s %s, %s",female?"Madame":"Monsieur",surname,argument);
    deb_log(actor==NPARTY?0:3+actor,line,damage,"");
}
static int debate_speaker(int turn){
    int ids[NPARTY],count=0;
    for(int i=0;i<NPARTY;i++)if(g.season.members&(1<<i))ids[count++]=i;
    return ids[turn%count];
}
static void primary_screen(void){
    static unsigned last;confirm_primaries();
    Season *s=&g.season;int x,y;
    modal_box(850,585,"Primaire de coalition",&x,&y);
    if(s->primary_debate==1){
        unsigned now=GetTickCount();
        if(last){unsigned delta=now-last;s->debate_ms+=(int)(delta>600000?600000:delta);}
        last=now;
        int ids[NPARTY+1],n=0;
        for(int i=0;i<NPARTY;i++)if(s->members&(1<<i))ids[n++]=i;
        ids[n++]=NPARTY;
        while(s->debate_turn<120 && s->debate_ms>=(s->debate_turn+1)*5000){
            int actor=ids[s->debate_turn%n],targets[NPARTY],nt=0;
            for(int j=1;j<n;j++){
                int rival=ids[(s->debate_turn%n+j)%n];
                if(s->hp[rival]>0)targets[nt++]=rival;
            }
            if(!nt && s->hp[actor])break;
            if(actor!=NPARTY && s->hp[actor]>0 && nt){
                int round=s->debate_turn/n;
                int target=targets[round%nt];
                int before=s->hp[target];s->hp[target]=(int)fclampf(s->hp[target]-(6+(int)fclampf(primary_strength(actor)/12,0,6)),0,100);
                s->debate_points[actor]+=1;
                int d=((s->debate_ms/50000)*5+cur_year())%(NDOM+9);
                primary_line(actor,target,topic_option(d,PARTY[actor].ax[0]+2),before-s->hp[target]);
            }
            s->debate_turn++;s->debate_answer=0;
        }
        int live=0,best=-1;
        for(int j=0;j<n;j++)if(s->hp[ids[j]]>0){live++;if(best<0 || primary_strength(ids[j])>primary_strength(best))best=ids[j];}
        if(live<=1 || s->debate_turn>=120){
            s->primary_debate=2;last=0;if(best>=0){resolve_primary_result(best);refresh_polls();}save_game();say(C_GRN,"Fin du débat · %s",best>=0?cand_name(best):"égalité");return;
        }
        int actor=ids[s->debate_turn%n];
        if(s->arena_target<0 || !s->hp[s->arena_target])for(int j=0;j<n-1;j++)if(s->hp[ids[j]]){s->arena_target=ids[j];break;}
        DBT.opp=s->arena_target>=0?s->arena_target:ids[0];DBT.now=now;DBT.theme=((s->debate_ms/50000)*5+cur_year())%(NDOM+9);
        int left=600-s->debate_ms/1000;col oc=PARTY[DBT.opp].color;
        d_rect(0,0,SW,SH,0x0A0D14u);d_rgrad(0,0,SW,106,0,0x151B28u,0x0A0D14u);
        deb_bar(46,478,0,s->hp[NPARTY],s->hp[NPARTY],C_YEL);deb_bar(676,478,1,s->hp[DBT.opp],s->hp[DBT.opp],oc);
        TC(600,12,C_YEL,34,1,"%d:%02d",left/60,left%60);TC(600,52,C_DIM,10,1,"DÉBAT EN DIRECT");
        T(48,56,C_YEL,18,1,"RAMZY · %d PV",s->hp[NPARTY]);TR(1152,56,oc,18,1,"%s · %d PV",cand_name(DBT.opp),s->hp[DBT.opp]);
        d_rgrad(0,106,SW,200,0,0x1B2640u,0x0F1522u);
        TC(600,110,C_TXT,15,1,"THÈME · %s     Tour de %s",topic_name(DBT.theme),cand_name(actor));
        static int pg;int pages=(n+5)/6;if(pg>=pages)pg=0;
        int visible=n-pg*6;if(visible>6)visible=6;
        for(int j=0;j<visible;j++){
            int i=ids[pg*6+j],cx=(2*j+1)*SW/(2*visible);
            col color=s->hp[i]?(i==NPARTY?0x2E9BE0u:PARTY[i].color):C_DIM;
            deb_fighter(cx,i!=NPARTY,color,i==NPARTY?0x8FA0B8u:0xC9A58Au,0,0);
            TC(cx,276,i==s->arena_target?C_YEL:C_TXT,12,1,"%s · %d",cand_name(i),s->hp[i]);
            if(i!=NPARTY && s->hp[i] && clicked(cx-84,144,168,160,cand_name(i)))s->arena_target=i;
        }
        if(pages>1 && btn(20,315,200,30,"Autres pupitres",C_PAN2,1))pg=(pg+1)%pages;
        deb_chat(24,350,1152,206);deb_field(24,566,1000);
        int ready=actor==NPARTY && s->hp[NPARTY] && !s->debate_answer && s->hp[DBT.opp];
        if((btn(1034,566,142,38,"ENVOYER",C_ACC,ready && DBT.input[0]) || (ready && k_enter && DBT.input[0]))){
            char clean[260];DPr parsed;deb_parse(DBT.input,&parsed,clean);
            int penalty=parsed.ins?6:seq(DBT.input,DBT.quick)?0:deb_blunder(&parsed,clean);if(penalty)s->hp[NPARTY]=(int)fclampf(s->hp[NPARTY]-penalty,0,100);
            int dmg=penalty?0:(int)fclampf(8*parsed.power*(parsed.dom==DBT.theme?1.2f:1),1,24);
            s->hp[DBT.opp]=(int)fclampf(s->hp[DBT.opp]-dmg,0,100);s->debate_points[NPARTY]+=dmg*.16f;
            primary_line(NPARTY,DBT.opp,DBT.input,dmg);DBT.input[0]=0;s->debate_answer=1;
        }
        static const char *labels[]={"Attaquer son programme","Défendre le mien","Citer des chiffres","Parler aux Français"};
        for(int k=0;k<4;k++)if(btn(24+k*288,614,276,30,labels[k],C_PAN2,1)){deb_quick(k,DBT.input);scpy(DBT.quick,DBT.input,sizeof(DBT.quick));}
        T(24,655,C_DIM,12,0,"Clique sur un pupitre pour cibler un adversaire. Prépare ta phrase et envoie-la pendant ton tour.");
        if(btn(1034,654,142,30,"Abandonner",C_RED,1)){s->primary_debate=2;last=0;}
        return;
    }
    T(x+25,y+55,C_DIM,14,0,"Initiative de %s · du %s au %s",party_joinable(s->primary_host)?party_head(s->primary_host):"la coalition",datestr(s->primary_end-30),datestr(s->primary_end));
    if(s->primary_winner)T(x+25,y+84,C_GRN,16,1,"Investiture commune · %s",s->primary_winner==NPARTY+1?"Ramzy":s->nominee[s->primary_winner-1]);
    else if(g.pol.party1 && pol_rank()==3 && g.day<s->primary_end-30 && btn(x+500,y+78,320,32,"Proposer une primaire de mon camp",C_ACC,1))propose_primary(g.pol.party1-1);
    else T(x+25,y+84,C_TXT,14,1,"Intentions de vote dans la primaire");
    float total=0;
    for(int i=0;i<=NPARTY;i++)if(i==NPARTY?s->primary_join!=0:(s->members&(1<<i)))total+=primary_strength(i);
    int n=0;
    for(int i=0;i<=NPARTY;i++)if(i==NPARTY?s->primary_join!=0:(s->members&(1<<i))){
        T(x+25,y+126+26*n++,C_TXT,14,0,"%s · %s     %s %%",i==NPARTY?"Ramzy":s->nominee[i],i==NPARTY?"Toi":PARTY[i].abbr,dec(s->primary_winner?s->primary_result[i]:primary_strength(i)*100/total,1));
    }
    if(primary_unaffiliated() && !s->primary_join && !s->primary_winner && !opening_campaign()){
        static const char *names[]={"Gauche","Centre","Droite"};
        for(int c=0;c<3;c++)if(btn(x+25+c*270,y+382,250,32,names[c],C_PAN2,s->camps[c]!=0))propose_primary(s->camp_host[c]);
    }
    if(btn(x+25,y+465,360,40,"Participer à la primaire",C_ACC,can_join_primary())){primary_join_race();say(pn_ok_?C_GRN:C_RED,"%s",pn_msg_);}
    if(btn(x+402,y+465,417,40,"Grand débat · 10 minutes",C_ACC,primary_open() && s->primary_join && !s->primary_debate)){for(int i=0;i<=NPARTY;i++)s->hp[i]=100;s->arena_target=-1;memset(&DBT,0,sizeof DBT);deb_tables();deb_log(2,"Modérateur : bienvenue au grand débat de la primaire.",0,"");s->primary_debate=1;last=GetTickCount();}
    for(int c=0;c<3;c++){
        static const char *const labels[]={"Gauche","Centre","Droite"};
        int winning=s->camp_win[c];TF(x+25+c*270,y+422,258,C_DIM,12,1,"%s · %s",labels[c],winning?cand_name(winning-1):s->camps[c]?"primaire prévue":"sans primaire");
    }
    if(btn(x+25,y+535,180,32,"Fermer",C_PAN2,1))modal=MD_NONE;
}
