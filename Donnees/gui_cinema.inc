/* Affiches sérigraphiées. L'identité visuelle dépend du titre et de l'année.
   Dessiner une affiche ne consomme aucun tirage aléatoire du jeu. */
static void film_poster(int x,int y,const Filmo *f,int large) {
    unsigned h=2166136261u;
    for(const unsigned char *p=(const unsigned char*)f->t;*p;p++) h=(h^*p)*16777619u;

    static const col ink[]={0x142535u,0x402436u,0x1A3534u,0x342E50u,0x34291Eu,0x202D4Au};
    static const col paper[]={0xF5B977u,0xFF9A8Eu,0xBCD9ACu,0xE5B6E0u,0xF1D39Au,0x9ED6E8u};
    int palette=h%6,scene=(h>>7)%5;
    col a=ink[palette],b=paper[palette],light=0xFFF2D0u;
    d_rect(x,y,224,large ? 318 : 188,a);
    if(large) {
        int sz=25;
        for(const char *p=f->t;*p;) {
            char word[48]; int n=0;
            while(*p && *p!=' ' && n<47) word[n++]=*p++;
            word[n]=0;
            while(*p==' ') p++;
            while(sz>13 && d_tw(word,sz,1)>198) sz--;
        }
        d_rect(x+13,y+16,32,3,b);
        wrap(x+13,y+30,198,light,sz,1,f->t,sz+2,4);
        y+=140;
    }
    d_rgrad(x+5,y+5,214,115,0,b,shade(b,-44));
    int sun=x+22+(h>>14)%115;
    d_oval(sun,y+16,42,42,light);
    if(scene==0) { /* Train de nuit */
        for(int j=0;j<9;j++) {
            int ht=18+(int)((h>>(j*3))%40);
            d_rect(x+5+j*24,y+116-ht,22,ht,a);
            d_rect(x+9+j*24,y+120-ht,3,5,b);
        }
        d_linew(x+6,y+110,x+214,y+79,light,3);
    } else if(scene==1) { /* Cols et lac */
        for(int j=0;j<3;j++) {
            int peak=x+42+j*65,top=y+27+(int)((h>>(j*5))%28);
            d_tri(peak-35,y+104,peak,top,peak+42,y+104,a);
            d_tri(peak-8,top+16,peak,top,peak+11,top+17,light);
        }
        for(int j=0;j<4;j++) d_rect(x+26+j*31,y+109+(j%2)*4,32,1,a);
    } else if(scene==2) { /* Projecteur de cinéma */
        d_tri(x+47,y+85,x+205,y+16,x+201,y+109,light);
        d_oval(x+19,y+66,36,36,a); d_oval(x+25,y+72,24,24,b);
        d_linew(x+38,y+96,x+24,y+118,a,4); d_linew(x+39,y+96,x+51,y+118,a,4);
    } else if(scene==3) { /* Route vers l'horizon */
        d_tri(x+19,y+120,x+123,y+59,x+164,y+120,a);
        d_linew(x+121,y+67,x+90,y+117,light,2);
        for(int j=0;j<5;j++) {
            int xx=x+12+j*15,yy=y+99-j*7;
            d_rect(xx,yy-21,2,23,a); d_rect(xx-4,yy-18,10,2,a);
        }
    } else { /* Phare et côte */
        d_tri(x+6,y+119,x+65,y+85,x+137,y+119,a);
        d_rect(x+51,y+48,12,46,a); d_rect(x+47,y+45,20,5,a);
        d_tri(x+45,y+44,x+58,y+31,x+70,y+44,a);
        d_tri(x+64,y+48,x+204,y+33,x+206,y+58,light);
        d_line(x+130,y+102,x+207,y+102,a);
    }
    if(large) d_rect(x+11,y+131,202,1,b);
    if(f->year) T(x+10,y+(large ? 144 : 126),b,large ? 15 : 10,1,"%d",f->year);
    else T(x+10,y+126,b,10,1,"EN PRODUCTION");
    if(!large) wrap(x+10,y+144,204,light,15,1,f->t,18,2);
}
static int cinema_pager(int x,int y,int page,int total,int per) {
    int pages=total ? (total+per-1)/per : 1;
    if(page>=pages) page=pages-1;
    if(btn(x,y,126,30,"Précédent",C_PAN2,page>0)) page--;
    if(btn(x+138,y,126,30,"Suivant",C_PAN2,page+1<pages)) page++;
    T(x+285,y+7,C_DIM,13,0,"Page %d / %d",page+1,pages);
    return page;
}
static void cinema_history(int x,int y) {
    static int page;
    int count=film_count();
    page=cinema_pager(x,y+496,page,count,4);
    T(x,y+6,C_TXT,20,1,"Filmographie");
    TR(x+CW-5,y+10,C_DIM,13,0,"%d projets",count);
    for(int k=0;k<4;k++) {
        int i=count-1-page*4-k;
        if(i<0) break;
        int px=x+k*242,py=y+48;
        const Filmo *f=film_at(i);
        film_poster(px,py,f,1);
        TF(px+2,py+330,222,C_DIM,12,0,"%s",f->res);
    }
}
static void cinema_prizes(int x,int y) {
    static int page;
    int count=0;
    for(int i=0;i<film_count();i++) for(int j=0;j<4;j++)
        if((g.cinema.awards[i]>>(2*j))&3) count++;
    panel(x,y,CW,475,"FESTIVALS ET CONCOURS");
    T(x+20,y+48,C_DIM,12,1,"ANNÉE");
    T(x+104,y+48,C_DIM,12,1,"FILM");
    T(x+562,y+48,C_DIM,12,1,"CÉRÉMONIE");
    T(x+816,y+48,C_DIM,12,1,"RÉSULTAT");
    int special=g.season.ballon_year?2:0;count+=special;
    page=cinema_pager(x,y+496,page,count,10);
    if(!page && special)for(int j=0;j<2;j++){
        int yy=y+80+j*38;T(x+20,yy,C_DIM,13,0,"%d",g.season.ballon_year);
        T(x+104,yy,C_TXT,14,1,"Ramzy");T(x+562,yy,C_TXT,13,0,"%s",j?"Oscars":"Ballon d’Or");
        T(x+816,yy,C_YEL,13,1,"%s",j?"Nommé":"Lauréat");
    }
    int n=special;
    for(int i=film_count()-1;i>=0 && n<(page+1)*10;i--) for(int j=0;j<4;j++) {
        int award=(g.cinema.awards[i]>>(2*j))&3;
        if(!award) continue;
        int row=n++-page*10;
        if(row<0 || row>=10) continue;
        const Filmo *f=film_at(i);
        int yy=y+80+row*38;
        d_rect(x+16,yy-6,CW-32,1,C_LINE);
        T(x+20,yy,C_DIM,13,0,"%d",f->year);
        TF(x+104,yy,440,C_TXT,14,1,"%s",f->t);
        T(x+562,yy,C_TXT,13,0,"%s",prizes[j]);
        T(x+816,yy,award==2 ? C_YEL : C_CYN,13,1,award==2 ? "Lauréat" : "Nommé");
    }
    if(!count) T(x+20,y+95,C_DIM,14,0,"Les prochaines nominations et récompenses de tes films apparaîtront ici.");
}
