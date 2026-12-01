/* Fixed viewpoints inside a perspective-projected, cel-shaded manor. */
static struct {int state,room,camera,shutter,charge,seconds,enemy,next,alert,clues,digits,code,unlocked,offset;unsigned last;} manor;
static const char *wings[]={"Vestibule","Bibliothèque","Orangerie","Salon de musique"};
static const char *relics[]={"Sceau de la porte","Atlas des ombres","Rose de verre","Boîte à musique"};
static int manor_night(void){return g.season.manor_night+1;}
static int digit_at(int room){return 1+(manor.offset+room*(1+manor_night()%2))%3;}
static int first_room(void){return 1+(manor_night()-1)%3;}
static void manor_begin(void){
    memset(&manor,0,sizeof manor);manor.state=1;manor.charge=15;manor.enemy=2;
    manor.offset=rnd(0,2);manor.next=8;manor.last=GetTickCount();au_manor=1;
}
static void manor_second(void){
    if(manor.state!=1)return;
    manor.seconds++;
    if(manor.shutter){if(--manor.charge<=0){manor.charge=0;manor.shutter=0;}}
    else if(manor.seconds%3==0 && manor.charge<15)manor.charge++;
    if(manor.alert && --manor.alert==0 && manor.enemy==manor.room){
        if(!manor.shutter){manor.state=2;au_manor=1;snd(SN_ERR,6);return;}
        manor.enemy=(manor.room+2)%4;manor.next=manor.seconds+5;
    }
    if(manor.seconds>=manor.next){
        manor.enemy=(manor.enemy+1)%4;manor.next=manor.seconds+8-manor_night()/2;
        if(manor.enemy==manor.room){manor.alert=4;snd(SN_WARN,6);}
    }
    au_manor=manor.alert ? 2 : 1;
    if(manor.seconds>=48 && manor.unlocked && manor.room==0){
        manor.state=3;au_manor=1;g.season.manor_night++;save_game();
    }
}
static int man_x(float x,float z){return SW/2+(int)((x-(mx-SW/2)*0.00032f)*690/z);}
static int man_y(float y,float z){return 310-(int)((y-1.6f)*690/z);}
static void man_face(float x,float y,float z,float X,float Y,float Z,col c){
    int a=man_x(x,z),b=man_y(y,z),e=man_x(X,Z),f=man_y(Y,Z);
    int h=man_x(X,Z),j=man_y(y,Z),k=man_x(x,z),l=man_y(Y,z);
    d_tri(a,b,h,j,e,f,c);d_tri(a,b,e,f,k,l,c);
}
static void man_box(float x,float y,float z,float w,float h,float depth,col c){
    man_face(x,y,z+depth,x,y+h,z,shade(c,-18));
    man_face(x+w,y,z,x+w,y+h,z+depth,shade(c,-30));
    int a=man_x(x,z),b=man_x(x+w,z),c1=man_x(x+w,z+depth),d=man_x(x,z+depth);
    int e=man_y(y+h,z),f=man_y(y+h,z+depth);
    d_tri(a,e,b,e,c1,f,shade(c,20));d_tri(a,e,c1,f,d,f,shade(c,20));
    man_face(x,y,z,x+w,y+h,z,c);
}
static void man_lady(int x,int y,int u){
    static unsigned pixels[427*640];static int loaded;
    if(!loaded){
        loaded=p_load("chantal.sprite",pixels,sizeof pixels) ? 1 : -1;
        if(loaded==1){spr_px[12]=pixels;spr_w[12]=427;spr_h[12]=640;}
    }
    if(loaded==1){d_img(12,x-u*5,y-3*u,u*10,u*15);return;}
    col gold=0xE9C98B,skin=0xEAC6BC,ink=0x292035;
    d_tri(x,y+2*u,x-4*u,y+11*u,x+4*u,y+11*u,ink);
    d_tri(x-u,y+3*u,x-u,y+10*u,x+3*u,y+10*u,0x493858);
    d_oval(x-2*u,y-3*u,4*u,6*u,gold);d_oval(x-u*3/2,y-2*u,3*u,4*u,skin);
    d_tri(x-2*u,y,x-u,y-3*u,x+2*u,y-2*u,0xFBE4AD);
    d_tri(x+u,y-2*u,x+2*u,y-2*u,x+2*u,y+3*u,0xC39C70);
    for(int i=-1;i<=1;i+=2){int a=x+i*u*3/4;d_linew(a-u/3,y,a+u/3,y-u/6,ink,2);d_oval(a-u/5,y,u/2,u/3,0xA7CAAA);}
    d_line(x-u/3,y+u,x+u/3,y+u,0x9A5864);
    d_linew(x-u,y+2*u,x,y+3*u,gold,2);d_linew(x,y+3*u,x+u,y+2*u,gold,2);
}
static void manor_scene(int room){
    static const col tint[]={0x393249,0x4C3544,0x244754,0x383451};
    d_rgrad(0,0,SW,SH,0,0x100F22,0x403947);
    man_face(-5,0,12,5,5,12,tint[room]);
    for(int z=11;z>=2;z--){
        for(int x=-5;x<5;x++){
            int a=man_x(x,z),b=man_x(x+1,z),c=man_x(x+1,z+1),d=man_x(x,z+1),e=man_y(0,z),f=man_y(0,z+1);
            col tile=(x+z)%2 ? 0x352E41 : 0x615366;
            d_tri(a,e,b,e,c,f,tile);d_tri(a,e,c,f,d,f,tile);
        }
        for(int s=-1;s<=1;s+=2){
            man_face(s*5,0,z,s*5,5,z+1,shade(tint[room],z%3 ? -5 : 9));
            if(z%3==0)man_box(s*4.65f-.12f,0,z,.24f,4.7f,.3f,0x948070);
        }
    }
    for(int i=-1;i<=1;i++){
        float x=i*2.8f;man_box(x-.93f,.6f,11.25f,1.86f,3.6f,.25f,0xB29A80);
        man_face(x-.82f,.72f,11.2f,x+.82f,4.1f,11.2f,0x586B97);
        man_box(x-.045f,.7f,11.1f,.09f,3.45f,.1f,0x27253E);
        man_box(x-.82f,2.6f,11.1f,1.64f,.08f,.1f,0x27253E);
    }
    if(room==1){for(int side=-1;side<=1;side+=2){float x=side*2.9f-1;man_box(x,0,6,2,3,.6f,0x503B3B);
        for(int j=0;j<3;j++)for(int i=0;i<9;i++)man_box(x+.1f+i*.2f,.12f+j*.9f,5.96f,.14f,.55f+.08f*(i%3),.05f,i%2 ? 0x8D6679:0x60737C);}}
    else if(room==2){for(int i=0;i<6;i++){float z=9-i*.7f,x=(i%2 ? 1:-1)*3;man_box(x-.3f,0,z,.6f,.6f,.5f,0x86625C);
        for(int j=-2;j<=2;j++) d_tri(man_x(x,z),man_y(.5f,z),man_x(x+j*.33f,z),man_y(2.4f-j*j*.18f,z),man_x(x+.18f,z),man_y(1,z),j%2 ? 0x54897B:0x385C64);}}
    else if(room==3){man_box(-2,0,6,.22f,1,.3f,0x3D293C);man_box(.7f,0,6,.22f,1,.3f,0x3D293C);man_box(-2.2f,.9f,5.8f,3.4f,.5f,1.4f,0x503747);
        for(int k=0;k<20;k++)man_box(-2.13f+k*.16f,1.25f,5.7f,.14f,.1f,.22f,0xE1D6BF);}
    else {man_box(-1.2f,0,8,2.4f,3.2f,.4f,0xA88864);man_box(-1.05f,0,7.94f,2.1f,3.04f,.05f,0x422D40);
        man_box(-.06f,.85f,7.8f,.12f,.4f,.1f,0xDEBA77);}
    if(manor.enemy==room)man_lady(SW/2+120,263,manor.camera ? 13 : 19);
}
static void manor_finish(void){
    if(g.season.manor_pending>0)g.season.manor_pending--;
    g.season.manor_night=0;manor.state=0;au_manor=0;modal=MD_NONE;save_game();
}
#ifdef _WIN32
DLL int CreateProcessW(const W16*,W16*,void*,void*,int,unsigned,void*,const W16*,void*,void*);
DLL int GetExitCodeProcess(void*,unsigned*);
static void *manor_process;
static int manor_testing;
static int manor_test_launch(void){
    if(manor_process)return 2;
    struct {unsigned cb;unsigned char rest[100];} startup={104};
    struct {void *process,*thread;unsigned pid,tid;} child={0};
    W16 cmd[]=u"Manoir/Godot.exe --path Manoir";
    if(!CreateProcessW((const W16*)u"Manoir\\Godot.exe",cmd,0,0,0,0,0,0,&startup,&child))return 0;
    CloseHandle(child.thread);manor_process=child.process;manor_testing=1;modal=MD_MANOR;au_manor=3;tbuf=tbuf_next=0;return 1;
}
static int manor_external(void){
    static int fallback;
    if(fallback && !manor_process)return 0;
    if(!manor_process){
        if(g.season.manor_night>=5){manor_finish();return 1;}
        struct {unsigned cb;unsigned char rest[100];} startup={104};
        struct {void *process,*thread;unsigned pid,tid;} child={0};
        W16 cmd[160];char line[160];
        sf(line,160,"Manoir/Godot.exe --path Manoir -- night=%d",manor_night());
        to_w(line,cmd,160);
        if(!CreateProcessW((const W16*)u"Manoir\\Godot.exe",cmd,0,0,0,0,0,0,&startup,&child)){fallback=1;return 0;}
        CloseHandle(child.thread);manor_process=child.process;au_manor=3;
    }
    unsigned status=259;
    GetExitCodeProcess(manor_process,&status);
    if(status!=259){
        CloseHandle(manor_process);manor_process=0;
        if(status==43){
            i64 personal=g.cash>0 ? g.cash/20 : 0;
            i64 company=g.co>0 ? g.co/20 : 0;
            if(personal)pay_p(-personal,"Vol de Chantal");
            if(company)pay_c(-company,"Vol de Chantal");
            say(C_RED,"Chantal t’a dérobé %s.",eur(personal+company));
        }
        if(manor_testing){manor_testing=0;au_manor=0;modal=MD_NONE;if(status==43)save_game();}
        else if(status==43)manor_finish();
        else if(status==41){g.season.manor_night++;if(g.season.manor_night>=5)manor_finish();else save_game();}
        else if(status==42)manor_finish();
        else if(status!=0){fallback=1;return 0;}
        else manor_finish();
    }
    d_rect(0,0,SW,SH,0x191426);TC(SW/2,300,C_TXT,24,1,"Veuillez finir le mini-jeu pour continuer.");
    return 1;
}
#endif
static void manor_view(void){
#ifdef _WIN32
    if(manor_external())return;
#endif
    ui_block=0;
    if(!manor.state && g.season.manor_night>=5)manor.state=3;
    if(manor.state==1){
        unsigned now=GetTickCount();while(now-manor.last>=1000 && manor.state==1){manor.last+=1000;manor_second();}
    }
    int view=manor.camera ? manor.camera-1 : manor.room;
    manor_scene(view);
    if(manor.state!=1){
        d_dim(0,0,SW,SH,158);d_rrect(190,156,820,380,16,0x231C30);
        man_lady(145,247,32);TC(SW/2,192,0xEBCA91,15,1,"LE MANOIR DE CHANTAL LADESSUS");
        int escaped=g.season.manor_night>=5;
        TC(SW/2,230,C_TXT,34,1,manor.state==2 ? "Elle t’a retrouvé." : escaped ? "Le manoir te rend ta liberté." : manor.state==3 ? "Tu as vu l’aube." : "Les cinq nuits");
        TC(SW/2,302,C_TXT,16,0,"Explore les trois ailes. Chaque relique révèle un chiffre du sceau.");
        TC(SW/2,336,C_TXT,16,0,"Surveille Chantal sur les caméras. Au bruit de ses pas, fuis ou ferme le volet.");
        TC(SW/2,370,C_TXT,16,0,"Ouvre le sceau dans le vestibule et rejoins-le à six heures.");
        if(btn(396,431,408,46,escaped ? "Revenir à la carrière" : manor.state==2 ? "Rejouer cette nuit" : "Entrer dans la nuit",C_ACC,1)){
            if(escaped)manor_finish();else manor_begin();
        }
        if(!escaped && btn(485,487,230,32,"Quitter le manoir",C_PAN2,1))manor_finish();
        return;
    }
    d_rect(0,0,SW,68,0x191526);
    T(24,10,0xF3D7A3,22,1,"%s",wings[view]);
    T(25,40,C_DIM,14,0,"%s",manor.camera ? "Surveillance à distance" : "Dans la pièce");
    TR(SW-25,18,C_TXT,18,1,"Nuit %d/5    %02d h    Volet %d s",manor_night(),manor.seconds>=48 ? 6 : manor.seconds/8,manor.charge);
    if(manor.shutter && !manor.camera){for(int i=0;i<9;i++)d_rect(0,72+i*45,SW,40,0x242033);}
    if(manor.alert)TC(SW/2,86,0xFFD6A0,19,1,"Des pas derrière la porte…");
    d_rect(0,488,SW,SH-488,0x1D1929);
    if(btn(21,505,175,36,manor.camera ? "Quitter les caméras" : "Caméras",C_PAN2,1))manor.camera=manor.camera ? 0 : 1;
    for(int i=0;i<4;i++)if(btn(208+i*201,505,193,36,wings[i],view==i ? C_ACC:C_PAN2,1)){
        if(manor.camera)manor.camera=i+1;
        else if(!manor.shutter && manor.room!=i){manor.room=i;manor.alert=i==manor.enemy ? 4 : 0;}
    }
    if(btn(1016,505,160,36,manor.shutter ? "Lever le volet":"Fermer le volet",C_PAN2,manor.charge>0))manor.shutter=!manor.shutter;
    if(manor.camera){T(24,570,C_CYN,18,1,"CAM %02d   %s",view+1,view==manor.enemy ? "Silhouette repérée" : "Pièce vide");return;}
    if(manor.room){
        if(btn(25,563,266,42,relics[manor.room],C_ACC,1))manor.clues|=1<<manor.room;
        if(manor.clues&(1<<manor.room))T(320,575,0xF1CA88,18,1,"Le chiffre gravé est %d.",digit_at(manor.room));
    }else{
        int r=first_room();T(24,553,C_TXT,15,1,"Ordre du sceau : %s   /   %s   /   %s",relics[r],relics[r%3+1],relics[(r+1)%3+1]);
        for(int i=1;i<=3;i++){char label[8];sf(label,8,"%d",i);
            if(btn(25+(i-1)*64,583,56,38,label,C_ACC,!manor.unlocked)){
                manor.code=manor.code*10+i;
                if(++manor.digits==3){int target=100*digit_at(r)+10*digit_at(r%3+1)+digit_at((r+1)%3+1);
                    manor.unlocked=manor.code==target;snd(manor.unlocked ? SN_COIN:SN_ERR,5);manor.code=manor.digits=0;}
            }}
        T(240,590,C_TXT,16,1,manor.unlocked ? "Sceau ouvert. Tiens jusqu’à l’aube." : "Saisie : %d",manor.code);
    }
    T(24,647,C_DIM,14,0,"Carnet");
    for(int i=1;i<=3;i++)if(manor.clues&(1<<i))T(111+(i-1)*265,647,C_TXT,14,0,"%s · %d",relics[i],digit_at(i));
}
