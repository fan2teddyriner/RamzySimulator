static void page_quests(void){
    quest_scan();
    int x=CX,y=CY;
    panel(x,y,CW,592,"DÉFIS");
    if(btn(x+CW-205,y+7,188,30,quest_history?"Défis en cours":"Historique",C_PAN2,1)){
        quest_history=!quest_history;quest_page_n=0;
    }
    if(quest_history){
        int ids[50],n=0;
        for(int i=0;i<50;i++)if(g.quest.bits&(1ULL<<i))ids[n++]=i;
        T(x+18,y+52,C_YEL,17,1,"%d défis réalisés",n);
        quest_page_n=cinema_pager(x+18,y+530,quest_page_n,n,9);
        for(int k=0;k<9 && 9*quest_page_n+k<n;k++){
            int i=ids[9*quest_page_n+k];
            T(x+22,y+100+44*k,C_TXT,15,1,"%s",QUESTS[i].title);
            TR(x+CW-26,y+100+44*k,C_DIM,13,0,"%s",g.season.quest_paid&(1ULL<<i)?"Prime collectée":"Accompli");
        }
        return;
    }
    for(int lane=0;lane<5;lane++){
        int i=active_quest(lane),yy=y+52+lane*100;
        d_rrect(x+14,yy,CW-28,86,7,C_PAN2);
        if(i<0){T(x+32,yy+30,C_GRN,15,1,"Série terminée");continue;}
        const QuestD *q=&QUESTS[i];int done=(g.quest.bits&(1ULL<<i))!=0;
        T(x+32,yy+10,C_TXT,16,1,"%s",q->title);
        i64 current=done?q->goal:quest_progress(lane,i);
        T(x+32,yy+37,C_DIM,13,0,"%s / %s",numf(current),numf(q->goal));
        bar(x+32,yy+64,600,6,fclampf(100.f*(float)current/q->goal,0,100));
        char label[80];sf(label,sizeof label,"%s %s",done?"Collecter":"Prime",eur(quest_reward(i)));
        if(btn(x+CW-260,yy+23,228,38,label,C_GRN,done)){
            g.season.quest_paid|=1ULL<<i;pay_p(quest_reward(i),"Prime de défi");quest_activate();save_game();
        }
    }
}
