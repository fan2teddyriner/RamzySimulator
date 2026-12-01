/* Arène de Montparnasse. Coordonnées du monde en unités de l'interface. */
#define BR_ENEMIES NPARTY
#define BR_SHOTS 128
#define BR_TOP 245
#define BR_BOTTOM 626
typedef struct { float x, y; } BrVec;
typedef struct { int x, y, w, h; } BrCover;
typedef struct { BrVec pos, vel; int life, damage, hostile; } BrShot;
typedef struct { BrVec pos; int hp, clock; } BrRival;
static const BrCover br_cover[] = {
    {145,329,137,25}, {511,325,178,28}, {916,329,137,25},
    {324,440,92,30}, {783,440,92,30}, {110,529,129,28},
    {536,481,128,24}, {963,529,129,28}
};
static const BrVec br_pickup[] = {
    {600,558},{259,481},{941,481},{360,361},{840,361},{600,278},
    {151,598},{1049,598},{62,404},{1138,404},{455,594},{745,594}
};
#define BR_PICKUPS ((int)(sizeof br_pickup / sizeof br_pickup[0]))
static const struct { const char *name; int power, interval, ammo, pellets; col color; } br_arms[] = {
    {"À mains nues",0,0,0,0,C_DIM},
    {"Pistolet",34,62,48,1,0xFFCC77u},
    {"Mitraillette",21,27,90,1,0x70E2F5u},
    {"Fusil à pompe",23,106,26,5,0xFF9E9Eu}
};
static struct {
    BrVec player, facing;
    BrRival rival[BR_ENEMIES];
    BrShot shot[BR_SHOTS];
    int mode, hp, live, result, ticks, keys, cooldown, hurt, n_alive;
    int wave, weapon, ammo, pickup_at[BR_PICKUPS], pulse, tap;
} br;

static float br_dist2(BrVec a, BrVec b) {
    float x = a.x-b.x, y = a.y-b.y;
    return x*x + y*y;
}
static BrVec br_unit(float x, float y) {
    float len2 = x*x + y*y;
    if (len2 < 0.0001f) return (BrVec){0,0};
    float len = msqrt(len2);
    return (BrVec){x/len,y/len};
}
static int br_solid(BrVec p, int radius) {
    for (unsigned i=0; i<sizeof br_cover / sizeof br_cover[0]; i++) {
        BrCover r = br_cover[i];
        if (p.x > r.x-radius && p.x < r.x+r.w+radius &&
            p.y > r.y-radius && p.y < r.y+r.h+radius) return 1;
    }
    return 0;
}
static void br_move(BrVec *p, BrVec d, float speed) {
    BrVec q = {fclampf(p->x+d.x*speed,24,SW-24),p->y};
    if (!br_solid(q,11)) p->x=q.x;
    q=(BrVec){p->x,fclampf(p->y+d.y*speed,BR_TOP+11,BR_BOTTOM-11)};
    if (!br_solid(q,11)) p->y=q.y;
}
static int br_active(void) { return modal==MD_BATTLE; }
static void br_release_input(void) { br.keys=br.tap=0; }
static int br_player_key(int key) {
    if (key=='W' || key=='Z' || key==38) return 1;
    if (key=='S' || key==40) return 2;
    if (key=='A' || key=='Q' || key==37) return 4;
    if (key=='D' || key==39) return 8;
    return key==32 ? 16 : 0;
}
static void br_key(int key,int down) {
    int mask=br_player_key(key);
    if (down) br.keys|=mask; else br.keys&=~mask;
}
static void br_spawn(void) {
    int first=br.wave*6;
    int count=br.wave==2 ? BR_ENEMIES-first : 6;
    for (int i=0;i<count;i++) {
        BrVec pos={95.0f+(i%6)*150.0f,268+(i/6)*48};
        if (i%2) pos.x=SW-pos.x;
        br.rival[first+i]=(BrRival){pos,66,250+i*99};
    }
}
static void br_begin(int mode) {
    if (!g.pres.active || g.v9.regime || g.v9.battle_year==cur_year()) return;
    memset(&br,0,sizeof br);
    br.mode=mode;
    br.hp=120;
    br.live=1;
    br.n_alive=BR_ENEMIES;
    br.player=(BrVec){600,603};
    br.facing=(BrVec){0,-1};
    br_spawn();
    g.v9.battle_year=cur_year();
    modal=MD_BATTLE;
}
static void br_finish(int win) {
    if (br.result) return;
    br.live=0;
    br.result=win ? 1 : -1;
    br.keys=0;
    if (win) {
        g.v9.regime=br.mode;
        if(br.mode==2){g.season.appointed=g.season.election=g.season.cabinet_count=g.season.suggestion=0;
            g.pres.leg_day=g.pres.leg_show=g.pres.seats=0;memset(g.season.cabinet_party,0,sizeof g.season.cabinet_party);
            memset(g.season.deputies,0,sizeof g.season.deputies);memset(g.season.voted,0,sizeof g.season.voted);memset(g.season.extra_vote,0,sizeof g.season.extra_vote);}

        g.v9.battle_wins++;
        g.pol.stage=ST_IDLE;
        popall(br.mode==2 ? -18.0f : -10.0f);
        g.pres.pop=pres_total_pop();
        msg(YEL "Battle royale remporté : %s !" RST,
            br.mode==2 ? "dictature" : "présidence à vie");
    } else {
        ADJ(g.mental,-12);
        msg(RED "Battle royale perdu. Nouvelle tentative possible l'année prochaine." RST);
    }
    save_game();
}
static void br_shoot(BrVec pos, BrVec aim, float speed, int damage, int hostile) {
    for (int i=0;i<BR_SHOTS;i++) if (!br.shot[i].life) {
        br.shot[i]=(BrShot){pos,{aim.x*speed,aim.y*speed},hostile ? 480 : 290,damage,hostile};
        return;
    }
}
static int br_arena_mouse(void) {
    return mx>=0 && mx<SW && my>=BR_TOP && my<BR_BOTTOM;
}
static void br_player(void) {
    BrVec move=br_unit(((br.keys&8)!=0)-((br.keys&4)!=0),
                       ((br.keys&2)!=0)-((br.keys&1)!=0));
    br_move(&br.player,move,0.94f);
    if (br_arena_mouse()) {
        BrVec aim=br_unit(mx-br.player.x,my-br.player.y);
        if (aim.x || aim.y) br.facing=aim;
    } else if (move.x || move.y) br.facing=move;

    for (int i=0;i<BR_PICKUPS;i++) {
        int weapon=1+i%3;
        if (br.ticks>=br.pickup_at[i] && (br.weapon!=weapon || br.ammo<=br_arms[weapon].ammo/2) &&
            br_dist2(br.player,br_pickup[i])<22*22) {
            br.weapon=weapon;
            br.ammo=br_arms[weapon].ammo;
            br.pickup_at[i]=br.ticks+1800;
            br.cooldown=0;
            br.pulse=90;
            snd(SN_COIN,3);
            break;
        }
    }
    if (br.cooldown) br.cooldown--;
    if (br.pulse) br.pulse--;
    if (br.hurt) br.hurt--;
    int fire=(br.keys&16) || (br_arena_mouse() && (m_down || br.tap));
    br.tap=0;
    if (br.cooldown || !br.ammo || !fire) return;
    int w=br.weapon;
    for (int i=0;i<br_arms[w].pellets;i++) {
        float spread=w==3 ? (i-2)*0.11f : 0;
        BrVec aim={br.facing.x-br.facing.y*spread,br.facing.y+br.facing.x*spread};
        br_shoot(br.player,aim,3.3f,br_arms[w].power,0);
    }
    br.ammo--;
    snd(SN_PLOP,2);
    br.cooldown=br_arms[w].interval;
}
static void br_rivals(void) {
    for (int i=0;i<BR_ENEMIES;i++) {
        BrRival *r=&br.rival[i];
        if (!r->hp) continue;
        float dx=br.player.x-r->pos.x, dy=br.player.y-r->pos.y;
        float dist=dx*dx+dy*dy;
        int flank=i%2 ? -1 : 1;
        BrVec aim=br_unit(dx,dy);
        float side=(float)flank*(i%3==0 ? 0.25f : 0.85f);
        float advance=dist>190.0f*190.0f ? 1.0f : dist<110.0f*110.0f ? -0.5f : 0.0f;
        BrVec move=br_unit(aim.x*advance-aim.y*side,aim.y*advance+aim.x*side);
        for (int j=0;j<BR_ENEMIES;j++) if (j!=i && br.rival[j].hp && br_dist2(r->pos,br.rival[j].pos)<30*30) {
            BrVec avoid=br_unit(r->pos.x-br.rival[j].pos.x,r->pos.y-br.rival[j].pos.y);
            move=br_unit(move.x+avoid.x,move.y+avoid.y);
        }
        float speed=0.62f+br.wave*0.065f;
        BrVec old=r->pos;
        br_move(&r->pos,move,speed);
        if (br_dist2(old,r->pos)<0.02f) {
            BrVec around={-move.y*flank,move.x*flank};
            br_move(&r->pos,around,speed);
        }
        if (r->clock>0) r->clock--;
        if (!r->clock && dist<550.0f*550.0f && dist>1) {
            br_shoot(r->pos,aim,1.48f,10,1);
            r->clock=370+(i%4)*52-br.wave*38;
        }
    }
}
static void br_projectiles(void) {
    for (int i=0;i<BR_SHOTS;i++) {
        BrShot *s=&br.shot[i];
        if (!s->life) continue;
        s->life--;
        s->pos.x+=s->vel.x;
        s->pos.y+=s->vel.y;
        if (s->pos.x<0 || s->pos.x>=SW || s->pos.y<BR_TOP || s->pos.y>=BR_BOTTOM || br_solid(s->pos,0)) {
            s->life=0;
            continue;
        }
        if (s->hostile) {
            if (br_dist2(s->pos,br.player)<12*12) {
                if (!br.hurt) {
                    br.hp-=s->damage;
                    br.hurt=45;
                    snd(SN_HIT,5);
                }
                s->life=0;
            }
        } else {
            for (int j=0;j<BR_ENEMIES;j++) {
                BrRival *r=&br.rival[j];
                if (r->hp && br_dist2(s->pos,r->pos)<14*14) {
                    r->hp-=s->damage;
                    if (r->hp<=0) { r->hp=0; br.n_alive--; }
                    s->life=0;
                    break;
                }
            }
        }
    }
}
static int br_timer(void) {
    if (modal!=MD_BATTLE || !br.live) return 0;
    br.ticks++;
    br_player();
    br_rivals();
    br_projectiles();
    if (br.hp<=0) br_finish(0);
    else if (!br.n_alive) br_finish(1);
    else if (br.wave<2 && br.n_alive==BR_ENEMIES-(br.wave+1)*6) {
        br.wave++;
        br.hp=(int)fclampf(br.hp+20,0,120);
        br_spawn();
        snd(SN_FIGHT,5);
    }
    return 1;
}
static void br_scenery(void) {
    d_rgrad(0,0,SW,BR_TOP,0,0x141F3Bu,0x523D59u);
    d_oval(851,74,72,72,0xEAA676u);
    for (int i=0;i<24;i++) {
        int x=i*51, h=22+(i*73)%76;
        d_rect(x,BR_TOP-h,48,h,0x29354Bu);
        for (int y=BR_TOP-h+10;y<BR_TOP-8;y+=17)
            d_rect(x+9,y,5,4,0x856779u);
    }
    d_rect(493,70,213,BR_TOP-70,0x111C32u);
    d_rect(503,71,164,BR_TOP-71,0x203347u);
    d_rect(667,71,39,BR_TOP-71,0x172439u);
    d_rrect(486,64,225,11,5,0x354C63u);
    d_rect(578,54,3,10,0xEAAC87u);
    for (int row=0;row<13;row++) for (int j=0;j<19;j++) {
        int x=508+j*10, y=82+row*12;
        col c=(row*7+j*13)%11<3 ? 0xF5B271u : j<16 ? 0x3A5670u : 0x2B4056u;
        d_rect(x,y,7,6,c);
    }
    d_rect(481,230,240,15,0x101B30u);
    TC(601,231,0xFFE0A9u,10,1,"TOUR MONTPARNASSE INFERNALE");
    d_rgrad(0,BR_TOP,SW,BR_BOTTOM-BR_TOP,0,0x303B4Bu,0x1E293Au);
    for (int y=272;y<BR_BOTTOM;y+=35) d_line(0,y,SW,y,0x394555u);
    for (int x=20;x<SW;x+=75) d_line(x,BR_TOP,x,BR_BOTTOM,0x394555u);
    for (unsigned i=0;i<sizeof br_cover / sizeof br_cover[0];i++) {
        BrCover r=br_cover[i];
        d_rrect(r.x+5,r.y+4,r.w+4,r.h+7,7,0x121C2Cu);
        d_rgrad(r.x,r.y,r.w,r.h,6,0x606C81u,0x303E53u);
        d_rect(r.x+8,r.y+5,r.w-16,2,0x8793A4u);
        d_rect(r.x+8,r.y+r.h-6,r.w-16,3,0xD89D56u);
    }
    d_rect(0,BR_BOTTOM,SW,SH-BR_BOTTOM,0x111B2Cu);
    d_rect(0,BR_BOTTOM,SW,1,0x61758Cu);
}
static void br_actor(BrVec pos,col jacket,BrVec aim) {
    int x=(int)pos.x, y=(int)pos.y;
    d_oval(x-14,y+4,30,14,0x141C2Au);
    d_oval(x-12,y-11,24,26,jacket);
    d_linew(x+(int)(aim.x*7),y+(int)(aim.y*7),
            x+(int)(aim.x*20),y+(int)(aim.y*20),0x0D1628u,5);
    d_oval(x-6,y-12,12,13,0xFFD2ACu);
}
static void modal_battle(void) {
    ui_block=0;
    d_scene(br_scenery);
    if (br.live && m_press && br_arena_mouse()) br.tap=1;
    T(24,13,C_TXT,23,1,"Battle royale");
    T(25,39,0xB9C8DDu,13,0,"L’alliance des candidats fictifs · Vague %d / 3",br.wave+1);
    T(490,15,0xE7F4FFu,15,1,"Ramzy   %d / 120 PV",br.hp>0 ? br.hp : 0);
    d_rrect(490,40,218,8,4,0x39495Eu);
    if (br.hp>0) d_rrect(490,40,218*br.hp/120,8,4,br.hp<35 ? C_RED : C_CYN);
    TR(1174,19,C_TXT,18,1,"%d candidats restants",br.n_alive);

    for (int i=0;i<BR_PICKUPS;i++) if (br.ticks>=br.pickup_at[i]) {
        int x=(int)br_pickup[i].x, y=(int)br_pickup[i].y, w=1+i%3;
        col c=br_arms[w].color;
        d_oval(x-17,y-11,34,22,0x121D2Du);
        d_rrect(x-13,y-8,26,16,4,c);
        d_linew(x-7,y,x+7,y,0x17253Bu,3);
        d_linew(x-3,y,x-5,y+4,0x17253Bu,3);
        if (br_dist2(br.player,br_pickup[i])<85*85)
            TC(x,y-27,c,12,1,"%s",br_arms[w].name);
    }
    for (int i=0;i<BR_ENEMIES;i++) {
        BrRival *r=&br.rival[i];
        if (!r->hp) continue;
        BrVec aim=br_unit(br.player.x-r->pos.x,br.player.y-r->pos.y);
        br_actor(r->pos,r->clock<65 ? 0xFF9D7Bu : 0xCB5669u,aim);
        int x=(int)r->pos.x, y=(int)r->pos.y;
        d_rect(x-13,y-16,26,3,0x412335u);
        d_rect(x-13,y-16,26*r->hp/66,3,0xFFAD9Du);
        if (br_dist2(br.player,r->pos)<115*115)
            TC(x,y-32,C_TXT,10,1,"%s",SUCC[i%NSUCC]);
    }
    br_actor(br.player,br.hurt ? 0xFFE7C5u : 0x54C5F0u,br.facing);
    for (int i=0;i<BR_SHOTS;i++) if (br.shot[i].life) {
        BrShot *s=&br.shot[i];
        int x=(int)s->pos.x, y=(int)s->pos.y;
        d_linew(x-(int)(s->vel.x*5),y-(int)(s->vel.y*5),x,y,
                s->hostile ? 0xFF795Bu : 0xFFE09Eu, s->hostile ? 3 : 2);
    }
    if (br.live && br_arena_mouse()) {
        d_line(mx-9,my,mx-3,my,C_TXT);
        d_line(mx+3,my,mx+9,my,C_TXT);
        d_line(mx,my-9,mx,my-3,C_TXT);
        d_line(mx,my+3,mx,my+9,C_TXT);
    }
    T(24,638,br_arms[br.weapon].color,18,1,"%s   %d",br_arms[br.weapon].name,br.ammo);
    T(24,669,0xB9C8DDu,13,0,"Traverse une caisse pour t’équiper ou reprendre des munitions.");
    T(555,640,C_TXT,15,1,"ZQSD / WASD / Flèches · Souris pour viser");
    T(555,665,0xB9C8DDu,13,0,"Clic maintenu ou espace pour tirer");
    if (br.pulse) T(315,642,C_CYN,14,1,"Arme ramassée");
    if (br.live) {
        if (btn(1044,639,130,43,"Abandonner",C_PAN2,1) || k_esc) br_finish(0);
    } else {
        d_dim(0,0,SW,SH,115);
        panel(326,203,548,226,br.result==1 ? "VICTOIRE" : "DÉFAITE");
        TC(600,264,br.result==1 ? C_GRN : C_RED,27,1,
           br.result==1 ? (br.mode==2 ? "DICTATURE ÉTABLIE" : "PRÉSIDENCE À VIE") : "L’ALLIANCE L’EMPORTE");
        TC(600,310,C_TXT,14,0,
           br.result==1 ? "Les élections de fin de mandat sont suspendues." : "Nouvelle tentative possible l’année prochaine.");
        if (btn(465,352,270,48,"Retourner à l’Élysée",C_ACC,1) || k_enter || k_esc) modal=MD_NONE;
    }
    ui_block=1;
}
