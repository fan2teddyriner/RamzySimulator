static int gov_picker,gov_port;
static void choose_minister(int x,int y){
    static int party,who;
    if(btn(x,y,180,32,"Retour",C_PAN2,1))gov_picker=0;
    T(x+200,y+6,C_TXT,16,1,"Nomination · %s",gov_port<NMIN?MN[gov_port]:optional_min[gov_port-NMIN]);
    for(int i=0;i<NPARTY;i++){
        if(!party_joinable(i))continue;
        if(btn(x+(i%4)*110,y+48+(i/4)*40,104,32,PARTY[i].abbr,party==i?C_ACC:C_PAN2,1))party=i;
    }
    for(int j=0;j<party_size(party);j++)if(btn(x+480,y+43+j*26,390,26,lead_name(party,j),j==who?C_ACC:C_PAN2,1))who=j;
    if(who>=party_size(party))who=0;
    if(btn(x+480,y+477,390,36,"Confirmer la nomination",C_GRN,g.pres.active?head_reserved(gov_port):g.season.office==1 && !head_reserved(gov_port))){
        if(cabinet_conflict(party,who,gov_port,NMIN+6)){say(C_YEL,"Cette personne siège déjà au gouvernement.");return;}
        g.season.cabinet_party[gov_port]=party+1;g.season.cabinet_person[gov_port]=who;gov_picker=0;
    }
}
static void political_office(int x,int y,int ministers){
    Season *s=&g.season;static int list,selected,position=2;
    if(gov_picker){choose_minister(x,y);return;}
    if(!s->office || (page!=PG_PRES && !ministers && !is_cand() && !s->endorsements && !g.pol.r1_done && g.day>=spons_deadline(g.pol.cyc))){
        static int info,party;
        if(btn(x+540,y,187,30,info==1?"Candidatures":"Annuaire des partis",C_PAN2,1))info=info==1?0:1;
        if(info==1){
            T(x,y,C_TXT,18,1,"Annuaire · %s · %d membres",PARTY[party].abbr,party_size(party));
            T(x,y+330,C_DIM,12,0,"Équipes de jeu : élus, candidats et alliés historiques.");
            for(int k=0,row=0;k<=NPARTY;k++){
                int i=party_order[k];if(!party_joinable(i))continue;
                if(btn(x+(row%4)*112,y+55+row/4*43,105,35,PARTY[i].abbr,i==party?C_ACC:C_PAN2,1))party=i;
                row++;
            }
            int candidate_slot=-1;
            for(int k=0;k<party_size(party);k++)if(initial_ticket[party] && seq(original_member(party,k),initial_ticket[party]))candidate_slot=k;
            for(int row=0;row<party_size(party);row++){
                int j=row;
                if(candidate_slot>=0 && row>=candidate_slot)j=row==party_size(party)-1?candidate_slot:row+1;
                PoliticalMember m=member_on(party,j,cur_year(),current_md());
                const char *name=lead_name(party,j);
                T(x+500,y+48+row*26,C_TXT,14,0,"%s · %d ans%s%s",name,m.age,m.generation?" · fictif":m.estimated?" · âge simulé":"",
                    !m.generation && initial_ticket[party] && seq(name,initial_ticket[party])?" · candidat 2027":"");
            }
            return;
        }
        T(x,y,C_TXT,17,1,"Présidentielle · déclarations et parrainages");
        ensure_cycle();int limit=spons_deadline(g.pol.cyc);
        T(x,y+30,C_DIM,13,0,"Clôture le %s · soutien : %s",datestr(limit),s->endorsements>0?cand_name(s->endorsements-1):"aucun");
        if(s->office && btn(x,y+472,400,32,"Continuer sans soutenir de candidat",C_PAN2,1))s->endorsements=-1;
        for(int i=0;i<NPARTY;i++){
            int xx=x+(i/13)*475,yy=y+70+(i%13)*31;
            int declared=declared_ticket(i),verified=g.day>=limit,ok=s->signatures[i]>=500;
            char label[120];int collected=declared?(int)(s->signatures[i]*fclampf((float)(g.day-s->declaration[i]+1)/(limit-s->declaration[i]+1),0,1)):0;
            sf(label,120,"%s · %s · %d signatures",PARTY[ticket_party(i)].abbr,declared?cand_name(i):"non déclaré",collected);
            if(btn(xx,yy,456,30,label,s->endorsements==i+1?C_ACC:C_PAN2,declared && verified && ok && !g.pol.r1_done && !is_cand() && !s->endorsements)){
                s->endorsements=i+1;refresh_polls();say(C_GRN,"Soutien public à %s.",cand_name(i));
            }
        }
        return;
    }
    T(x,y,C_TXT,17,1,"%s · confiance présidentielle %d/100",s->office==1?"Premier ministre":MN[s->portfolio],s->trust_pres);
    if(s->office==2)T(x+585,y,C_YEL,15,1,"Premier ministre : %d/100",s->trust_pm);
    bar(x,y+23,350,6,s->trust_pres);if(s->office==2)bar(x+585,y+23,263,6,s->trust_pm);
    if(ministers){
        if(s->forming_cabinet){
            T(x,y+65,C_DIM,15,0,"Les ministres ont quitté leurs fonctions.");
            if(btn(x,y+115,360,38,"Former un nouveau gouvernement",C_ACC,1)){s->forming_cabinet=0;cabinet_form();}
            return;
        }
        if(s->office==1 && btn(x+610,y+80,285,32,"Renvoyer les ministres",C_RED,1)){dismiss_cabinet();return;}
        cabinet_form();
        if(s->suggestion){
            int d=s->suggestion-1,k=s->suggestion_pos+2;
            TF(x,y+47,900,C_TXT,15,1,"%s · %s",laws[d].name,law_option(d,k));
            if(btn(x,y+82,270,33,"Présenter au Parlement",C_ACC,1)){vote_bill(d,k-2,g.pres.suggestion_party?g.pres.suggestion_party-1:bill_author(d));say(pn_ok_?C_GRN:C_YEL,"%s",pn_msg_);s->suggestion=0;s->trust_pm=(int)fclampf(s->trust_pm+4,0,100);}
            if(btn(x+285,y+82,170,33,"Écarter",C_RED,1)){s->suggestion=0;s->trust_pm-=8;s->trust_pres-=4;trust_check();}
        }else T(x,y+54,C_DIM,14,0,"En attente des propositions du mois.");
        static int cabinet_page;
        int active[NMIN+6],count=0;for(int i=0;i<NMIN+6;i++)if(i<NMIN || (s->optional&(1<<(i-NMIN))))active[count++]=i;
        cabinet_page=cinema_pager(x,y+481,cabinet_page,count,8);
        for(int j=0;j<8 && cabinet_page*8+j<count;j++){int i=active[cabinet_page*8+j];
            int yy=y+140+j*41;int party=s->cabinet_party[i]?s->cabinet_party[i]-1:s->president_party;
            T(x,yy,C_TXT,14,1,"%s",i<NMIN?MN[i]:optional_min[i-NMIN]);T(x+252,yy,C_DIM,14,0,"%s · %s",s->office==2 && i==s->portfolio?"Ramzy":pm_name(party,s->cabinet_person[i]),group_name(party));
            if(btn(x+650,yy-4,190,30,"Choisir le ministre",C_PAN2,s->office==1 && !head_reserved(i))){gov_port=i;gov_picker=1;}
        }
        return;
    }
    int ids[59],n=0;for(int d=0;d<59;d++)if(s->office==1 || ministry_of(d)==s->portfolio)ids[n++]=d;
    list=cinema_pager(x,y+486,list,n,9);
    for(int j=0;j<9 && list*9+j<n;j++){
        int d=ids[list*9+j];if(btn(x,y+45+j*45,370,38,laws[d].name,d==selected?C_ACC:C_PAN2,1))selected=d;
    }
    if(s->office==2 && ministry_of(selected)!=s->portfolio && n)selected=ids[0];
    T(x+390,y+27,C_DIM,13,1,"Inspiration · %s",PARTY[laws[selected].party].name);
    for(int k=0;k<5;k++){
        const char *v=law_option(selected,k);
        int yy=y+55+k*65;d_rrect(x+390,yy,540,55,5,k==position?C_ACC:C_PAN2);
        T(x+402,yy+3,C_TXT,11,1,"%s%s",law_camps[k],k==laws[selected].preferred?" · mesure phare":"");
        wrap(x+402,yy+19,516,C_TXT,13,1,v,15,2);if(clicked(x+390,yy,540,55,v))position=k;
    }
    if(btn(x+390,y+403,540,38,"Soumettre au vote des députés",C_GRN,eligible_law(selected))){
        vote_bill(selected,position-2,g.pol.party1?g.pol.party1-1:NPARTY);say(pn_ok_?C_GRN:C_YEL,"%s",pn_msg_);
        s->trust_pres=(int)fclampf(s->trust_pres+(pn_ok_?2:-5),0,100);trust_check();
    }
}
