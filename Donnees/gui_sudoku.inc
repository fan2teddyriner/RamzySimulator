static void sudoku_start(int tries,int result){
    Season *s=&g.season;int digits[9],order[81];
    for(int i=0;i<9;i++)digits[i]=i+1;
    for(int i=8;i>0;i--){int j=rnd(0,i),v=digits[j];digits[j]=digits[i];digits[i]=v;}
    for(int i=0;i<81;i++){int row=i/9,col=i%9;order[i]=i;
        s->solution[i]=s->puzzle[i]=digits[(row*3+row/3+col)%9];}
    for(int i=80;i>0;i--){int j=rnd(0,i),v=order[j];order[j]=order[i];order[i]=v;}
    /* Retirer une case seulement si sa valeur reste forcée. La séquence
       inverse restitue la solution et garantit son unicité. */
    for(int k=0;k<81;k++){
        int i=order[k],r=i/9,c=i%9;unsigned mask=0;
        for(int j=0;j<9;j++){
            int peers[]={r*9+j,j*9+c,(r/3*3+j/3)*9+c/3*3+j%3};
            for(int p=0;p<3;p++)if(peers[p]!=i && s->puzzle[peers[p]])mask|=1u<<(s->puzzle[peers[p]]-1);
        }
        if((mask|(1u<<(s->solution[i]-1)))==0x1ffu)s->puzzle[i]=0;
    }
    memcpy(s->entries,s->puzzle,81);memset(s->errors,0,81);
    s->sudoku_year=cur_year();s->solution[81]=0;s->sudoku_tries=tries;s->sudoku_result=result;save_game();
}
static void sudoku_check(void){
    Season *s=&g.season;if(s->sudoku_year!=cur_year() || s->sudoku_result || !s->sudoku_tries)return;
    int bad=0;for(int i=0;i<81;i++){s->errors[i]=s->entries[i]!=s->solution[i];bad+=s->errors[i];}
    s->sudoku_tries--;
    if(!bad){s->sudoku_result=1;ADJ(g.prestige,10);}
    else if(!s->sudoku_tries){s->sudoku_result=-1;ADJ(g.prestige,-30);}
    save_game();
}
static void page_sudoku(void){
    Season *s=&g.season;static int selected=-1;int x=CX,y=CY;
    T(x,y,C_TXT,20,1,"Sudoku annuel · 9 × 9");
    if(s->sudoku_year!=cur_year()){
        if(btn(x,y+64,390,40,"Commencer la grille de cette année",C_ACC,1)){sudoku_start(3,0);selected=-1;}return;
    }
    if(s->solution[81]){sudoku_start(s->sudoku_tries,s->sudoku_result);selected=-1;}
    for(int i=0;i<81;i++){
        int r=i/9,c=i%9,xx=x+c*56,yy=y+34+r*56;
        d_rect(xx,yy,55,55,i==selected?C_ACC:s->errors[i]?C_RED:s->puzzle[i]?C_PAN2:0x101825);
        if(c%3==0)d_rect(xx,yy,2,56,C_YEL);if(r%3==0)d_rect(xx,yy,56,2,C_YEL);
        if(s->entries[i])TC(xx+28,yy+13,s->puzzle[i]?C_DIM:C_TXT,22,1,"%d",s->entries[i]);
        if(!s->puzzle[i] && !s->sudoku_result && clicked(xx,yy,56,56,"Case"))selected=i;
    }
    T(x+565,y+38,C_TXT,16,1,"Essais restants · %d",s->sudoku_tries);
    wrap(x+565,y+80,360,C_DIM,14,0,"Place les nombres de 1 à 9 une seule fois par ligne, colonne et bloc de 3 × 3.",20,4);
    for(int k=1;k<=9;k++){
        char label[8];sf(label,8,"%d",k);
        if(btn(x+565+(k-1)%3*70,y+170+(k-1)/3*55,50,37,label,C_PAN2,selected>=0 && !s->puzzle[selected] && !s->sudoku_result)){s->entries[selected]=k;s->errors[selected]=0;}
    }
    if(btn(x+565,y+411,320,40,"Valider la grille",C_ACC,!s->sudoku_result))sudoku_check();
    if(s->sudoku_result)T(x+565,y+474,C_TXT,16,1,"%s",s->sudoku_result>0?"Réussi · +10 prestige":"Échec · −30 prestige");
    else T(x+565,y+474,C_DIM,13,0,"Réussite +10 prestige · troisième échec −30");
}
