#include "hemicycle.inc"
static void pp_gov(void) {
    if(g.season.election && g.season.deputies[NPARTY]==577)parliamentary_vote();
    if(gov_picker){choose_minister(CX,CY);return;}
    static int tab,group,group_page;
    int x=CX,y=CY;
    const char *labels[]={"Cabinet","Nommer le Premier ministre","Assemblée nationale"};
    for(int i=0;i<3;i++) if(btn(x+i*310,y,300,34,labels[i],i==tab ? C_ACC : C_PAN2,1)) tab=i;
    y+=50;
    if(tab==1) {
        for(int j=0;j<10;j++) {
            int groups[NPARTY+1],count=0;
            for(int p=0;p<NPARTY;p++)if(party_joinable(p))groups[count++]=p;
            groups[count++]=NPARTY;int slot=group_page*10+j;if(slot>=count)break;
            int i=groups[slot],ry=y+j*39;
            if(i>NPARTY)break;
            if(btn(x,ry,405,34,i==NPARTY ? "Indépendants" : PARTY[i].name,group==i ? C_ACC : C_PAN2,1)) group=i;
        }
        if(btn(x,y+406,190,33,"Précédent",C_PAN2,group_page>0)) group_page--;
        if(btn(x+202,y+406,190,33,"Suivant",C_PAN2,group_page<NPARTY/10)) group_page++;
        T(x+437,y+8,C_TXT,18,1,"%s",group_name(group));
        for(int k=0;k<(group==NPARTY ? FREE_PM_COUNT : party_size(group));k++) {
            int line=y+42+k*27;
            T(x+437,line,C_TXT,15,1,"%s",pm_name(group,k));
            if(btn(x+755,line-5,195,27,"Nommer",C_ACC,1)) {
                appoint_pm(group,k);say(pn_ok_ ? C_GRN : C_RED,"%s",pn_msg_);if(pn_ok_) tab=0;
            }
        }
        wrap(x+437,y+478,510,C_DIM,14,0,"Première nomination gratuite. Un changement coûte 25 points de capital. Un Premier ministre de l’opposition partage les portefeuilles avec le camp présidentiel.",21,4);
        return;
    }
    if(tab==2) {
        if(!g.season.election) {
            T(x,y+20,C_TXT,18,1,"En attente des prochaines législatives");
            T(x,y+64,C_DIM,13,0,"Soutien parlementaire actuel : %d sièges.",g.pres.seats);
        } else {
            T(x,y,C_TXT,21,1,"577 sièges · majorité absolue à 289");
            if(g.season.election==2) TR(x+CW,y+4,C_DIM,12,0,"Hémicycle reconstitué pour cet ancien mandat");
            int seat=0;
            for(int k=0;k<=NPARTY;k++){
                int i=party_order[k];col c=i==NPARTY?C_YEL:PARTY[i].color;
                for(int n=0;n<g.season.deputies[i] && seat<577;n++,seat++)
                    d_oval(x+seats_xy[seat][0],y+65+seats_xy[seat][1],6,6,c);
                int xx=x+510+(k/14)*210,yy=y+45+(k%14)*25;
                d_oval(xx,yy+4,9,9,c);T(xx+16,yy,C_TXT,13,1,"%s   %d",group_name(i),g.season.deputies[i]);
            }
        }
        T(x,y+411,C_DIM,14,0,"Soutien du gouvernement : %d députés · le parti du ministre porteur soutient aussi son texte",g.pres.seats);
        if(btn(x,y+450,360,36,"Négocier des soutiens · 10 PC",C_ACC,g.pres.cap>=10)) {pres_negotiate();say(pn_ok_ ? C_GRN : C_RED,"%s",pn_msg_);}
        if(btn(x+390,y+450,380,36,"Dissoudre l’Assemblée · 20 PC",C_RED,g.pres.cap>=20 && g.pres.weeks_leg>=52)) {pres_dissolve();say(pn_ok_ ? C_GRN : C_RED,"%s",pn_msg_);}
        return;
    }
    if(!g.season.appointed){
        T(x,y+8,C_TXT,18,1,"Le poste de Premier ministre est vacant.");
        if(btn(x,y+54,380,40,"Choisir un Premier ministre",C_ACC,1))tab=1;
        return;
    }
    if(btn(x+615,y+366,326,34,"Renvoyer le gouvernement",C_RED,1)){
        dismiss_cabinet();tab=1;return;
    }
    cabinet_form();
    T(x,y+4,C_TXT,18,1,"Premier ministre · %s",g.season.appointed ? pm_name(g.season.pm_party,g.season.pm_index) : "À nommer");
    T(x+570,y+10,C_YEL,14,1,"Confiance du Premier ministre : %d/100",g.season.trust_pm);
    bar(x+570,y+32,285,6,g.season.trust_pm);
    int row=0;
    for(int i=0;i<NMIN+6;i++) if(i<NMIN || (g.season.optional&(1<<(i-NMIN)))) {
        int yy=y+47+row*28;
        T(x,yy,C_TXT,13,1,"%s",i<NMIN ? MN[i] : optional_min[i-NMIN]);
        int group=g.season.cabinet_party[i]-1;
        TF(x+252,yy,239,C_CYN,13,0,"%s · %s",pm_name(group,g.season.cabinet_person[i]),group_name(group));
        if(head_reserved(i) && btn(x+495,yy-4,104,25,"Nommer",C_PAN2,1)){gov_port=i;gov_picker=1;}
        row++;
    }
    T(x+615,y+48,C_TXT,15,1,"Portefeuilles facultatifs");
    for(int j=0;j<6;j++) {
        int on=g.season.optional&(1<<j);
        char name[66];sf(name,66,"%s  %s",on ? "Retirer" : "Ajouter",optional_min[j]);
        if(btn(x+615,y+83+j*43,326,36,name,on ? C_ACC : C_PAN2,1)) g.season.optional^=1<<j;
    }

}
