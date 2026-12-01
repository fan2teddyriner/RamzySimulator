/* gui.inc - interface graphique 2D "façon Football Manager" (incluse par ramzy.c si GUI_BUILD).
 * Immediate-mode : ui_frame() redessine tout l'écran et traite les clics au passage.
 * Le moteur (ramzy.c) n'est pas modifié : on appelle directement next_week(), accept_offer(), etc.
 * Backends de dessin : gui_win.inc (Win32/GDI, sans CRT) ou gui_test.inc (rendu de test sous Linux). */

#define SW 1200
#define SH 700
typedef unsigned int col;

/* ---------- Interface backend ---------- */
static int mx = -1, my = -1, m_click, ui_block;
static int k_enter, k_esc, k_space, k_left, k_right, k_up, k_down, k_phone;
static void d_scene(void (*draw)(void));
static void d_scene_region(int x,int y,int w,int h,void (*draw)(void),int slot);
static void d_rect(int x, int y, int w, int h, col c);
static void d_line(int x1, int y1, int x2, int y2, col c);
static void d_oval(int x, int y, int w, int h, col c);
static void d_tri(int x1,int y1,int x2,int y2,int x3,int y3,col c);
static void d_rrect(int x, int y, int w, int h, int r, col c);
static void d_rrect_a(int x, int y, int w, int h, int r, col c, int alpha);
static void d_rgrad(int x, int y, int w, int h, int r, col c1, col c2);
static void d_rframe(int x, int y, int w, int h, int r, col c);
static void d_linew(int x1, int y1, int x2, int y2, col c, int w);
static void d_shadow(int x, int y, int w, int h, int r);
static void p_fullscreen(void);
static int p_isfs(void);
static void d_dim(int x, int y, int w, int h, int alpha);
static void d_text(int x, int y, const char *s, col c, int sz, int bold);
static int d_tw(const char *s, int sz, int bold);
static void dbg_btn(const char *label, int x, int y, int w, int h);
static void ui_frame(void);
static void ui_init(void);
static void ui_char(unsigned cp);
static void ui_key(int k);
static int love_timer(void);
static int m_down, m_press, m_rel, m_rclick;      /* souris : bouton enfoncé / front montant / front descendant / clic droit */
#define NSPR 13
static unsigned *spr_px[NSPR]; static int spr_w[NSPR], spr_h[NSPR];
static void d_img(int id, int x, int y, int w, int h);   /* sprite ARGB pré-multiplié */
static void p_timer(int ms);
static void au_init(void);
static void snd(int id, int prio);
static void snd_flush(void);
static void au_toggle_music(void);
static void au_toggle_sfx(void);
static int med_lvl_on;
static int med_timer(void);
static int br_timer(void);
static int minigame_tick(void);
static void br_key(int key, int down);
static void br_release_input(void);
static int br_active(void);
static int br_player_key(int key);
static int ui_continuous_animation(void);
static int ui_heavy_page(void); /* implemented after page enums; backend calls it */

#ifdef _WIN32
#include "gui_win.inc"
#else
#include "gui_test.inc"
#endif
#include "audio.inc"   /* musique de fond + bruitages (synthèse, sans fichier) */

static void random_event(void) {} /* remplacé par le système d'événements de l'interface */

/* ---------- Palette ---------- */
#define C_BG 0x10141Au
#define C_TOP 0x0A0D12u
#define C_SIDE 0x0E1218u
#define C_PAN 0x1A212Cu
#define C_PAN2 0x252E3Cu
#define C_LINE 0x323E50u
#define C_TXT 0xE8ECF2u
#define C_DIM 0xA9B8CCu
#define C_ACC 0x48ABE8u
#define C_GRN 0x3DBE6Eu
#define C_RED 0xE5534Bu
#define C_YEL 0xE6B440u
#define C_MAG 0xB487F2u
#define C_CYN 0x3CC7D2u
#define C_WHT 0xFFFFFFu

static col shade(col c, int d) {
    int r = (int)((c >> 16) & 255) + d, gg = (int)((c >> 8) & 255) + d, b = (int)(c & 255) + d;
    r = r < 0 ? 0 : r > 255 ? 255 : r; gg = gg < 0 ? 0 : gg > 255 ? 255 : gg; b = b < 0 ? 0 : b > 255 ? 255 : b;
    return ((col)r << 16) | ((col)gg << 8) | (col)b;
}
static col vcol(float v) { return v >= 60 ? C_GRN : v >= 30 ? C_YEL : C_RED; }

/* ---------- Texte ---------- */
static char tb[320];
static void T(int x, int y, col c, int sz, int b, const char *f, ...) {
    va_list ap; va_start(ap, f); vsf(tb, (int)sizeof tb, f, ap); va_end(ap); d_text(x, y, tb, c, sz, b);
}
static void TC(int cx, int y, col c, int sz, int b, const char *f, ...) {
    va_list ap; va_start(ap, f); vsf(tb, (int)sizeof tb, f, ap); va_end(ap); d_text(cx - d_tw(tb, sz, b) / 2, y, tb, c, sz, b);
}
static void TR(int rx, int y, col c, int sz, int b, const char *f, ...) {
    va_list ap; va_start(ap, f); vsf(tb, (int)sizeof tb, f, ap); va_end(ap); d_text(rx - d_tw(tb, sz, b), y, tb, c, sz, b);
}
static void fit(char *s, int mw, int sz, int b) {
    char t[340]; int n = slen(s);
    if (d_tw(s, sz, b) <= mw) return;
    while (n > 0) {
        n--; while (n > 0 && ((unsigned char)s[n] & 0xC0) == 0x80) n--;
        s[n] = 0; scpy(t, s, 340); scat(t, "…", 340);
        if (d_tw(t, sz, b) <= mw) { scpy(s, t, 320); return; }
    }
}
static void TF(int x, int y, int mw, col c, int sz, int b, const char *f, ...) { /* texte tronqué avec « … » */
    va_list ap; va_start(ap, f); vsf(tb, (int)sizeof tb, f, ap); va_end(ap); scpy(tb,parody_text(tb),sizeof tb); fit(tb, mw, sz, b); d_text(x, y, tb, c, sz, b);
}
static int wrap(int x, int y, int mw, col c, int sz, int b, const char *s, int lh, int maxl) {
    char line[260], t[300], w[128]; int lines = 0; char rendered[4096]; parody_into(s,rendered,sizeof rendered); const char *p = rendered; line[0] = 0;
    while (*p) {
        int k = 0; while (*p && *p != ' ' && k < 127) w[k++] = *p++; w[k] = 0; while (*p == ' ') p++;
        scpy(t, line, 300); if (line[0]) scat(t, " ", 300); scat(t, w, 300);
        if (line[0] && d_tw(t, sz, b) > mw) { if (lines < maxl) d_text(x, y + lines * lh, line, c, sz, b); lines++; scpy(line, w, 260); }
        else scpy(line, t, 260);
    }
    if (line[0]) { if (lines < maxl) d_text(x, y + lines * lh, line, c, sz, b); lines++; }
    return lines;
}
/* Nettoie un message du moteur : retire les codes ANSI, les emojis/symboles non affichables ; renvoie la couleur */
static col clean(const char *in, char *out, int cap) {
    col c = C_TXT; int n = 0, set = 0;
    while (*in && n < cap - 5) {
        unsigned char b = (unsigned char)*in;
        if (b == 0x1b) {
            const char *p = in + 1;
            if (*p == '[') {
                int code = 0; p++;
                while (*p >= '0' && *p <= '9') { code = code * 10 + (*p - '0'); p++; }
                if (*p == 'm') p++;
                if (!set) {
                    if (code == 31) { c = C_RED; set = 1; } else if (code == 32) { c = C_GRN; set = 1; }
                    else if (code == 33) { c = C_YEL; set = 1; } else if (code == 35) { c = C_MAG; set = 1; }
                    else if (code == 36) { c = C_CYN; set = 1; } else if (code == 2) { c = C_DIM; set = 1; }
                }
                in = p; continue;
            }
            in++; continue;
        }
        int len = b < 0x80 ? 1 : b < 0xE0 ? 2 : b < 0xF0 ? 3 : 4; unsigned cp;
        if (len == 1) cp = b;
        else if (len == 2) cp = ((unsigned)(b & 0x1F) << 6) | ((unsigned char)in[1] & 0x3F);
        else if (len == 3) cp = ((unsigned)(b & 0x0F) << 12) | (((unsigned char)in[1] & 0x3F) << 6) | ((unsigned char)in[2] & 0x3F);
        else cp = 0x10000;
        if (cp < 0x2300 && !(n == 0 && cp == ' ')) for (int i = 0; i < len && in[i]; i++) out[n++] = in[i];
        for (int i = 0; i < len && *in; i++) in++;
    }
    out[n] = 0; return c;
}

/* ---------- Widgets ---------- */
static int hit(int x, int y, int w, int h) { return !ui_block && mx >= x && mx < x + w && my >= y && my < y + h; }
static int clicked(int x, int y, int w, int h, const char *label) {
    dbg_btn(label, x, y, w, h);
    if (hit(x, y, w, h) && m_click) { m_click = 0; snd(SN_CLICK, 1); return 1; }
    return 0;
}
static void frame_r(int x, int y, int w, int h, col c) { d_rframe(x, y, w, h, 4, c); }
static int btn(int x, int y, int w, int h, const char *label, col bg, int en) {
    int hv = en && hit(x, y, w, h);
    col c = !en ? C_PAN2 : hv ? shade(bg, 26) : bg;
    if (en) d_rrect_a(x+3,y+h-4,w-6,7,4,0x000000u,58);
    d_rgrad(x, y, w, h, 7, shade(c, en ? 16 : 4), shade(c, en ? -16 : -4));
    if (en && hv) d_rframe(x, y, w, h, 7, shade(bg, 70));
    d_text(x + (w - d_tw(label, 13, 1)) / 2, y + (h - 17) / 2, label, en ? C_WHT : C_DIM, 13, 1);
    return en ? clicked(x, y, w, h, label) : 0;
}
static int rowhit(int x, int y, int w, int h, const char *label) { /* ligne cliquable avec survol */
    if (hit(x, y, w, h)) { d_rrect(x, y, w, h, 6, C_PAN2); }
    return clicked(x, y, w, h, label);
}
static void panel(int x, int y, int w, int h, const char *title) {
    d_shadow(x, y, w, h, 9);
    d_rrect(x,y,w,h,9,0x202D43u);
    d_rframe(x,y,w,h,9,0x394B65u);
    if (title) { d_rrect(x + 14, y + 11, 3, 14, 1, C_ACC); T(x + 24, y + 9, C_DIM, 12, 1, "%s", title); d_rect(x + 14, y + 32, w - 28, 1, 0x394B65u); }
}
static void bar(int x, int y, int w, int h, float v) {
    if (v < 0) v = 0; if (v > 100) v = 100;
    d_rrect(x, y, w, h, h / 2 + 1, 0x0D1117u);
    { int fw = (int)((float)w * v / 100.0f); col c = vcol(v); if (fw > 0) d_rgrad(x, y, fw < 3 ? 3 : fw, h, h / 2 + 1, shade(c, 34), shade(c, -22)); }
}
static void barrow(int x, int y, int w, const char *lab, float v) {
    T(x, y - 2, C_DIM, 13, 0, "%s", lab); bar(x + 86, y + 3, w - 86 - 40, 10, v); TR(x + w, y - 2, C_TXT, 13, 1, "%d", (int)v);
}
static int pill(int x, int y, const char *s, col c) {
    int w = d_tw(s, 11, 1) + 16; d_rrect(x, y, w, 19, 9, shade(c, -105)); d_rframe(x, y, w, 19, 9, shade(c, -55)); d_text(x + 8, y + 2, s, c, 11, 1); return w + 6;
}

/* ---------- États ---------- */
enum { SC_TITLE, SC_GAME, SC_OVER };
enum { PG_HOME, PG_PROJ, PG_OFFERS, PG_COMP, PG_FIN, PG_FAM, PG_HEALTH, PG_NET, PG_ACAD, PG_AGENDA, PG_CAREER, PG_POL, PG_LOVE, PG_MED, PG_GERARD, PG_QUEST, PG_PRES, PG_SUDOKU, NPG };   /* PG_POL, PG_LOVE et PG_MED sont rangées dans le dossier « Bonus » */
enum { PP_HOME, PP_BUDGET, PP_GOV, PP_REF, PP_OPIN, PP_ELY, NPP };
enum { MD_NONE, MD_REPORT, MD_EVENT, MD_OFFER, MD_PROJ, MD_WIZ, MD_ELEC, MD_LEG, MD_PEV, MD_REFORM, MD_DUO, MD_SKIP, MD_VIRUS, MD_PHONE, MD_DEBATE, MD_BATTLE, MD_MANOR, MD_INVITE, MD_PRIMARY, MD_TUTORIAL };
static const char *NAV[NPG] = {"Tableau de bord", "Projets", "Propositions", "Ma société", "Finances", "Famille & maison", "Santé & bonheur", "Réseau", "Marché", "Agenda", "Carrière", "Politique", "Dating Sim", "Médecine", "Gérard", "Quêtes", "Président", "Sudoku"};
static const char *NAVP[NPP] = {"Le pays", "Budget & impôts", "Gouvernement", "Réformes", "Opinion", "Élysée"};
static int scr = SC_TITLE, page, modal, title_step, diff_sel, has_save, sel_i, confirm_ab;
static int ui_continuous_animation(void) {
    return scr==SC_GAME && (modal==MD_BATTLE ||
           (modal==MD_NONE && page==PG_MED && med_lvl_on));
}
static int ui_heavy_page(void) { return scr == SC_GAME &&
    (modal == MD_BATTLE || (modal == MD_NONE && (page == PG_LOVE || (page == PG_MED && med_lvl_on)))); }
static char toast[200]; static col toastc = C_DIM;
static char co_in[32];
static int bonus_open, co_tab, confirm_brk, confirm_rel, duo_pg, acad_hint, fam_tab, net_pg, confirm_retire_v9;
static int pres_tab, pres_nav_mode = 2, quest_page_n, quest_origin, quest_history;
/* définis dans gui_biz.inc / gui_pol.inc */
static void tabs_bar(int x, int y, int n, const char **names, int *sel);
static void co_tab_boites(int x, int y);
static void co_tab_ecurie(int x, int y);
static void net_duo_strip(int x, int y);
static void page_academy(void);
static void modal_duo(void);
static void fam_tab_proches(int x, int y);
static void page_love(void);
static void page_med(void);
static void page_gerard(void);
static int manor_test_launch(void);
static void page_quests(void);
static void quest_btn(int x, int y);
static void modal_virus(void);
static void modal_phone(void);
static void modal_debate(void);
static void deb_open(int round);
static void fin_royalties(int x, int y, int w, int h);
static int wz_pool(int *out);
static void field(int x, int y, int w, char *buf, int cap, const char *ph);
static char *tbuf, *tbuf_next; static int tcap, tcap_next;
#define CX 216
#define CY 68
#define CW 968
#define CH 592

static void biz_migrate(void) { love_init(); med_init(); phone_init(); if (g.biz.init) {
        market_init();
        if(g.pres.active && !g.season.election && g.pres.leg_day==0) {
            int support=g.pres.seats; parliamentary_vote();g.pres.seats=support;g.pres.cohab=support<200;g.season.election=2;
        }
        return;
    } biz_init(1); pol_init_leaders(); }   /* ancienne sauvegarde : on complète les nouveautés */
static void say(col c, const char *f, ...) { va_list ap; va_start(ap, f); vsf(toast, (int)sizeof toast, f, ap); va_end(ap); toastc = c;
    if (c == C_GRN) snd(SN_COIN, 3); else if (c == C_YEL) snd(SN_WARN, 3); else if (c == C_RED) snd(SN_ERR, 4); }

/* ---------- Utilitaires repris de la version console ---------- */
static int free_slot_p(void) { for (int i = 0; i < MAXP; i++) if (!g.pr[i].used) return i; return -1; }
static int nproj(void) { int n = 0; for (int i = 0; i < MAXP; i++) n += g.pr[i].used; return n; }
static int noffers(void) { int n = 0; for (int i = 0; i < MAXO; i++) n += g.of[i].used; return n; }
static const char *phname(const Project *p) { return p->type == T_SPECT && p->phase == P_TOUR ? "Tournée" : p->type == T_SPECT && p->phase == P_PREP ? "Répétitions / salles" : PN[p->phase]; }
static int load_at(const Project *p, int k) {
    Project t = *p; int ph = t.phase, wk = t.wk;
    while (k > 0) {
        if (ph >= 6) return 0;
        int rem = t.dur[ph] - wk;
        if (k < rem) { wk += k; k = 0; break; }
        k -= rem; ph++; while (ph < 6 && t.dur[ph] == 0) ph++;
        wk = 0;
    }
    if (ph >= 6) return 0;
    t.phase = ph; t.wk = wk; return proj_load(&t);
}
static int accepts(int c, i64 budget) {
    if (c >= NC) return 1;   /* talent de mon écurie : toujours partant */
    int star = CT[c].star, p = 25 + g.rel[c] * 55 / 100 + (int)(g.prestige * 0.15f);
    if (star > g.fame + 15) p -= (int)((star - g.fame) * 0.3f);
    if (budget < 100000 && CT[c].fee > 100) p -= 20;
    return chance(p < 10 ? 10 : p > 95 ? 95 : p);
}
static i64 score(void) {
    i64 s = (g.cash + g.co - g.loan) / 10000 + (i64)(g.fame * 20 + g.prestige * 20 + g.family * 10) + film_count() * 30;
    for (int i = 0; i < g.pol.hist_n; i++) if (g.pol.hist_res[i] == RS_WON) s += 400;
    s += (i64)roster_n() * 20 + (i64)g.biz.signed_n * 10;
    return s + (i64)(g.pol.infl * 3) + (g.pres.active ? (i64)g.pres.pop * 3 : 0);
}
static int proj_pct(const Project *p) {
    int tot = 0, done = 0; for (int i = 0; i < 6; i++) { tot += p->dur[i]; if (i < p->phase) done += p->dur[i]; }
    done += p->wk; return tot > 0 ? done * 100 / tot : 0;
}
static const col PCOL[6] = {0x6C7A91, 0x3C8FD6, 0xE08A3C, 0x9B6BD6, 0xD8559C, 0x3DBE6E};
static const col TCOL[NT] = {0xE08A3C, 0x3C8FD6, 0x9B6BD6, 0xD8559C, 0x3CC7D2, 0x8D99AAu, 0xE6B440};

typedef struct { const char *n; i64 price; float fam, men, hea, fame; int sk; float skv; } Item;
static const Item ITEMS[] = {
    {"Resto en famille", 110, 6, 1, 0, 0, 0, 0}, {"Cinéma + glaces", 55, 3, 1, 0, 0, 0, 0},
    {"Cadeau pour ta compagne", 180, 5, 1, 0, 0, 0, 0}, {"Jouets / console pour les enfants", 400, 4, 0, 0, 0, 0, 0},
    {"Week-end en famille (hôtel)", 900, 14, 6, 0, 0, 0, 0}, {"Vacances d'une semaine", 5200, 25, 15, 5, 0, 0, 0},
    {"Vêtements de créateur", 600, 0, 1, 0, 0.5f, 0, 0}, {"Abonnement salle + coach (1 mois)", 220, 0, 0, 8, 0, 0, 0},
    {"Livres, BD et scénarios", 70, 0, 1, 0, 0, 2, 0.4f}, {"Matériel caméra pro", 3500, 0, 1, 0, 0, 3, 1.5f},
    {"Don à une association", 500, 0, 3, 0, 0.3f, 0, 0}, {"Montre de luxe", 12000, 2, 3, 0, 1.0f, 0, 0},
    {"Voiture neuve", 35000, 5, 2, 0, 0.4f, 0, 0}};
#define NITEMS ((int)(sizeof ITEMS / sizeof ITEMS[0]))

/* ---------- Boucle de jeu ---------- */
static void ev_start(void);
static const char *tutorial_seen[96], *tutorial_message;
static int tutorial_count;
static void start_new(int d, const char *name) {
    tutorial_count=0;
    new_game_state(d); if (name[0]) scpy(g.co_name, name, 32);
    scr = SC_GAME; page = PG_HOME; modal = MD_NONE; nrep = 0; toast[0] = 0;
    say(C_ACC, "Bienvenue ! Regarde tes propositions ou lance ta propre production, puis passe à la semaine suivante.");
}
static int skip_sel = 7;      /* durée choisie dans la fenêtre « passer le temps » (1..90 jours) */
static int rep_span = 7;      /* jours couverts par le rapport affiché (7 = une semaine normale) */
static int skip_ev_ticks = 1; /* ticks joués : sert à tirer les événements aléatoires */
static void do_week(void) { snd(SN_WEEK, 5); rep_span = 7; skip_ev_ticks = 1; next_week(); if(prize_sound) { snd(SN_PRIZE,7); prize_sound=0; } modal = MD_REPORT; if (!g.over) save_game(); }
static void do_skip(int n) {
    snd(SN_WEEK, 5);
    skip_ev_ticks = skip_time(n); rep_span = skip_days_done;
    if(prize_sound) { snd(SN_PRIZE,7); prize_sound=0; }
    modal = MD_REPORT; if (!g.over) save_game();
}
/* Bouton « SEMAINE SUIVANTE » + petit bouton SKIP à côté (choisir de 1 jour à 3 mois) */
static void next_buttons(void) {
    int en = !med_lvl_on;   /* le temps ne passe pas pendant un combat contre les zombies */
    if (btn(SW - 232, 8, 166, 36, "SEMAINE SUIVANTE  »", C_GRN, en) || (en && k_space && !modal)) { m_click = 0; do_week(); }
    if (btn(SW - 62, 8, 48, 36, "SKIP", C_ACC, en)) { m_click = 0; modal = MD_SKIP; }
}
static void after_report(void);
static void close_report(void) {
    modal = MD_NONE;
    if (g.over) { scr = SC_OVER; return; }
    after_report();
}

/* ---------- Événements aléatoires (mêmes effets que la version console) ---------- */
static int hernie_answer,ev_id, ev_stage; static char ev_res[160];
static const char *EV_T[21] = {"Invitation sur un plateau télé", "Souci à l'école", "Un ami te demande un prêt", "Contrôle fiscal", "Polémique sur les réseaux", "Grosse grippe", "Invitation à un festival", "Anniversaire d'un proche", "Soirée de gala", "Bonne surprise fiscale", "Ton partenaire t'appelle", "Un fan t'arrête dans la rue", "Journée tranquille",
"Votre maison a brûlé", "Votre femme est morte", "Vous avez gagné au loto !", "Publicité inattendue", "Accessoire de tournage cassé", "Prix surprise", "Le fisc se trompe", "Hernie Fiscale"};
static const char *EV_D[21] = {"Une grande émission te propose de venir faire la promo de ta dernière actu.", "L'un de tes enfants a un problème à l'école et ta compagne compte sur toi.", "Vingt mille euros pour lancer son affaire.", "L'administration vérifie ta société.", "Une vieille blague ressort et fait polémique.", "Tu es cloué au lit.", "Une projection hommage avec tes anciens films.", "Toute la famille compte sur une belle fête.", "Tout le milieu sera là.", "Un trop-perçu d'impôts est remboursé.", "« On se refait un truc ensemble ? » — une idée de film pour le duo.", "Un moment sympa qui remonte le moral.", "Rien de notable cette semaine.",
"Incendie catastrophique dans votre résidence. La reconstruction coûte 100 000 €.",
"Un accident tragique vient de se produire. Votre conjointe est décédée.",
"Gros gain au loto ! Vous empochez exactement 1 €.",
"Une marque veut exploiter ton image dans une campagne publicitaire.",
"Un incident technique détruit du matériel pendant le tournage.",
"Une association récompense ta carrière et ton travail.",
"L'administration te reverse un trop-perçu improbable.", "Vous avez écrit dans votre calendrier « Hernie Fiscale », mais vous avez oublié à quoi cela correspond."};
static const char *EV_A[21] = {"Accepter (notoriété +2, bonheur -2)", "Prendre du temps pour lui (famille +8, bonheur -1)", "Prêter 20 000 € (aucune garantie de remboursement)", "Régler à l'amiable (≈ 15 000 €)", "Publier des excuses (notoriété -1, bonheur -2)", 0, "Y aller (3 000 €, notoriété +2, prestige +2)", "Organiser une grande fête (1 500 €, famille +10)", "Y aller (notoriété +1, réseau +, bonheur -2)", 0, 0, 0, 0, 0, 0, 0, "Signer le contrat (15 000 €)", 0, 0, 0, "Envoyer mon avis fiscal au fisc"};
static const char *EV_B[21] = {"Décliner", "Laisser ta compagne gérer (famille -6)", "Refuser poliment", "Prendre un avocat (5 000 €, 50 % de chance de tout éviter)", "Ignorer (risque : notoriété -3 ou rien du tout)", 0, "Décliner", "Un simple gâteau (famille +2)", "Rester à la maison (famille +2)", 0, 0, 0, 0, 0, 0, 0, "Refuser le contrat", 0, 0, 0, "Prendre rendez-vous pour une hernie discale"};
static void relup(int c, int v) { g.rel[c] += v; if (g.rel[c] > 100) g.rel[c] = 100; }
static void ev_start(void) {
    int roll=rnd(1,100);
    if(!g.pres.active && !g.season.office && roll<=3){
        ev_id=roll==1?20:roll==2?13:14;
        if(ev_id==20)hernie_answer=rnd(1,2);
    }else if(!g.pres.active && !g.season.office){ev_id=rnd(0,17);if(ev_id>=13)ev_id+=2;}
    else ev_id=rnd(0,19); ev_stage = 0; ev_res[0] = 0; modal = MD_EVENT;
    switch (ev_id) {
    case 5: ADJ(g.health, -10); ADJ(g.mental, -2); scpy(ev_res, "Santé -10.", 160); ev_stage = 1; break;
    case 9: { i64 a = rnd(2, 8) * 1000; pay_p(a, "Remboursement fiscal"); sf(ev_res, 160, "%s ont été versés sur ton compte.", eur(a)); ev_stage = 1; break; }
    case 10:
        ev_stage = 1;
        if (duo_active() && *RELP(g.biz.partner) >= 60) {
            int s = -1; for (int i = 0; i < MAXO; i++) if (!g.of[i].used) { s = i; break; }
            if (s >= 0) {
                int pi = g.biz.partner;
                gen_offer(); Offer *o = &g.of[s]; o->type = T_FILM; o->duo = 1; o->dirIdx = pi; o->dirSkill = P(pi)->dir > 40 ? P(pi)->dir : 45; o->script += 8; if (o->script > 95) o->script = 95;
                o->castpow = 70; o->budget = rnd(25, 70) * 100000LL; o->cachet = (30000 + (i64)g.fame * (i64)g.fame * 40) * 13 / 10;
                sf(o->title, 48, "%s : %s", duo_label(), film_title()); sf(o->partner, 28, "Duo %s", duo_label()); o->expire = 6;
                scpy(ev_res, "Une proposition vient d'arriver !", 160);
            } else scpy(ev_res, "Ta boîte de propositions est pleine.", 160);
        } else ev_id = 12;
        break;
    case 11: ADJ(g.mental, 3); scpy(ev_res, "Moral +3.", 160); ev_stage = 1; break;
    case 13: g.quest.fire = 1; quest_event(Q_FIRE); pay_p(-100000, "Incendie : reconstruction de la maison"); ADJ(g.mental, -12); ADJ(g.family, -8);
        scpy(ev_res, "Facture : -100 000 €. Bonheur -12 et famille -8.", 160); ev_stage = 1; break;
    case 14: if (!love_spouse()) { ev_id = 12; ev_stage = 1; scpy(ev_res, "Pas de conjoint(e) : événement ignoré.", 160); break; }
        love_widowed(); g.quest.spouse_accident = 1; quest_event(Q_ACCIDENT); scpy(ev_res, "Ton conjoint est décédé. Bonheur -35, famille -25.", 160); ev_stage = 1; break;
    case 15: g.quest.lottery = 1; quest_event(Q_LOTO); pay_p(1, "Loto : fabuleux gain de 1 euro"); scpy(ev_res, "Tu remportes... 1 € !", 160); ev_stage = 1; break;
    case 17: pay_c(-750, "Matériel détruit pendant le tournage"); scpy(ev_res, "Coût des réparations : -750 € pour ta société.", 160); ev_stage = 1; break;
    case 18: ADJ(g.fame, 2); ADJ(g.prestige, 1); scpy(ev_res, "Notoriété +2, prestige +1.", 160); ev_stage = 1; break;
    case 19: pay_p(5000, "Remboursement fiscal inattendu"); scpy(ev_res, "+5 000 € de trop-perçu remboursés !", 160); ev_stage = 1; break;
    default: break;
    }
}
static void pev_open(void) { ev_id = g.pres.ev_pending - 1; ev_stage = 0; ev_res[0] = 0; g.pres.ev_pending = 0; modal = MD_PEV; }
static void after_report(void) {
    if (g.pol.elec_show) { modal = MD_ELEC; return; }
    if (g.pres.active && g.pres.leg_show) { modal = MD_LEG; return; }
    if (g.pres.active && g.pres.ev_pending) { pev_open(); return; }
    { int ev = 0; for (int k = 0; k < skip_ev_ticks; k++) if (chance(30)) ev = 1; skip_ev_ticks = 1; if (ev) ev_start(); }
}
static void ev_choose(int c) {
    ev_res[0] = 0; ev_stage = 1;
    switch (ev_id) {
    case 20:
        if(c==hernie_answer)scpy(ev_res,"C’était bien ça. Le problème est réglé.",160);
        else if(hernie_answer==2){ADJ(g.health,-50);scpy(ev_res,"La hernie a empiré. Santé −50.",160);}
        else {pay_p(-200000,"Pénalité fiscale");scpy(ev_res,"Avis fiscal manquant. Pénalité de 200 000 €.",160);}
        break;
    case 0: if (c == 1) { ADJ(g.fame, 2); ADJ(g.mental, -2); scpy(ev_res, "Passage très drôle, les réseaux adorent.", 160); } break;
    case 1: if (c == 1) { ADJ(g.family, 8); ADJ(g.mental, -1); kin_kids(8); } else { ADJ(g.family, -6); kin_kids(-6); } break;
    case 2: if (c == 1 && g.cash >= 20000) { pay_p(-20000, "Prêt à un ami"); ADJ(g.mental, 1); if (chance(40)) { scpy(ev_res, "Il te rembourse plus tard !", 160); pay_p(20000, "Remboursement d'un ami"); } } break;
    case 3: if (c == 1) pay_p(-15000, "Redressement fiscal"); else { pay_p(-5000, "Avocat fiscaliste"); if (chance(50)) scpy(ev_res, "Gagné : aucun redressement.", 160); else pay_p(-25000, "Redressement fiscal"); } break;
    case 4: if (c == 1) { ADJ(g.fame, -1); ADJ(g.mental, -2); } else if (chance(50)) ADJ(g.fame, -3); break;
    case 6: if (c == 1 && g.cash >= 3000) { pay_p(-3000, "Festival"); ADJ(g.fame, 2); ADJ(g.prestige, 2); relup(rnd(0, NC - 1), 3); } break;
    case 7: if (c == 1 && g.cash >= 1500) { pay_p(-1500, "Fête de famille"); ADJ(g.family, 10); kin_all(8); } else { ADJ(g.family, 2); kin_all(2); } break;
    case 8: if (c == 1) { ADJ(g.fame, 1); ADJ(g.mental, -2); relup(rnd(0, NC - 1), 4); } else ADJ(g.family, 2); break;
    case 16: if (c == 1) { pay_p(15000, "Campagne publicitaire surprise"); ADJ(g.fame, 1); scpy(ev_res, "+15 000 € et notoriété +1.", 160); } else scpy(ev_res, "Contrat refusé.", 160); break;
    }
}

/* ---------- Assistant de création de projet ---------- */
typedef struct { int step, nc, sum, pg; i64 cost; Project p; char msg[120]; col msgc; char ttl[48]; } Wiz;
static Wiz wz;
enum { W_TYPE, W_GENRE, W_ROLE, W_BUDGET, W_WRITE, W_DIR, W_CAST, W_TITLE, W_RECAP };
static const int WTYPES[5] = {T_FILM, T_SERIE, T_COURT, T_SPECT, T_WEB};
static float wz_scale(void) { int t = wz.p.type; return t == T_FILM ? 1.0f : t == T_SERIE ? 0.5f : t == T_COURT ? 0.03f : t == T_WEB ? 0.01f : 0; }
static void wz_open(void) {
    if (free_slot_p() < 0) { say(C_RED, "Trop de projets en cours."); return; }
    memset(&wz, 0, sizeof wz); wz.p.dirIdx = -1; wz.p.cast[0] = wz.p.cast[1] = -1; wz.step = W_TYPE; modal = MD_WIZ;
}
static void wz_finish_cast(void) {
    Project *p = &wz.p;
    p->castpow = (wz.nc + p->acts) ? (wz.sum + (p->acts ? (int)g.fame : 0)) / (wz.nc + p->acts) : 25;
    if (wz.cost * 100 > p->budget * 45) p->overcast = 1;
    for (int i = 0; i < 2; i++) if (duo_active() && p->cast[i] == g.biz.partner && p->acts && *RELP(g.biz.partner) >= 60) p->duo = duo_bonus();
    wz.step = W_TITLE;
}
static void wz_to_cast(void) {
    int t = wz.p.type; wz.pg = 0;
    if (t == T_FILM || t == T_SERIE || t == T_COURT) wz.step = W_CAST; else wz_finish_cast();
}
static void wz_launch(void) {
    int slot = free_slot_p();
    if (slot < 0) { say(C_RED, "Trop de projets."); modal = MD_NONE; return; }
    Project *p = &g.pr[slot]; *p = wz.p;
    if (wz.ttl[0]) scpy(p->title, wz.ttl, 48); else scpy(p->title, film_title(), 48);
    p->used = 1; p->hired = 0; p->phase = P_DEV; p->wk = 0; p->financed = (p->type == T_SPECT); scpy(p->partner, "", 24);
    modal = MD_NONE; page = PG_PROJ; say(C_GRN, "Projet « %s » lancé ! Utilise l'activité « Écriture » dans l'Agenda pour peaufiner le scénario.", p->title);
}

/* ---------- Dessin : éléments partagés ---------- */
static void gantt(int x, int y, int w, int h, const Project *p) {
    int tot = 0, cx = x; for (int i = 0; i < 6; i++) tot += p->dur[i];
    if (tot <= 0) return;
    for (int i = 0; i < 6; i++) {
        if (!p->dur[i]) continue;
        int sw = (w - 12) * p->dur[i] / tot; if (sw < 6) sw = 6;
        col c = PCOL[i];
        if (i < p->phase) d_rect(cx, y, sw, h, shade(c, -60));
        else if (i == p->phase) { d_rect(cx, y, sw, h, C_PAN2); d_rect(cx, y, sw * p->wk / p->dur[i], h, c); frame_r(cx, y, sw, h, c); }
        else { d_rect(cx, y, sw, h, C_PAN2); d_rect(cx, y + h - 3, sw, 3, shade(c, -70)); }
        cx += sw + 2;
    }
}
static void forecast(int x, int y, int w, int h) { /* graphique de charge sur 12 semaines */
    int vals[12], mxv = CAP + 2;
    for (int k = 0; k < 12; k++) { int l = 0; for (int i = 0; i < MAXP; i++) if (g.pr[i].used) l += load_at(&g.pr[i], k); vals[k] = l; if (l > mxv) mxv = l; }
    int bw = w / 12, base = y + h - 18, ch = h - 36;
    for (int k = 0; k < 12; k++) {
        int bh = vals[k] * ch / mxv; col c = vals[k] > CAP ? C_RED : vals[k] >= CAP - 1 ? C_YEL : C_GRN;
        d_rect(x + k * bw + 4, base - bh, bw - 8, bh, c);
        TC(x + k * bw + bw / 2, base - bh - 17, C_TXT, 11, 0, "%d", vals[k]);
        TC(x + k * bw + bw / 2, base + 3, C_DIM, 11, 0, k ? "+%d" : "now", k);
    }
    int ly = base - CAP * ch / mxv; d_rect(x, ly, w, 1, C_ACC); TR(x + w - 2, ly - 15, C_ACC, 11, 0, "capacité %d", CAP);
}

/* ---------- Écran titre ---------- */
static void filmstrip(int y) { d_rect(0, y, SW, 34, 0x06080B); for (int x = 10; x < SW; x += 34) d_rrect(x, y + 8, 18, 18, 4, 0x151B24u); }
static void field(int x, int y, int w, char *buf, int cap, const char *ph) {
    d_rrect(x, y, w, 34, 7, 0x0D1117u); d_rframe(x, y, w, 34, 7, C_ACC);
    if (buf[0]) { T(x + 10, y + 8, C_TXT, 15, 0, "%s|", buf); } else T(x + 10, y + 8, C_DIM, 15, 0, "%s", ph);
    tbuf_next = buf; tcap_next = cap;
}
static void draw_title(void) {
    static int real_names;
    d_rgrad(0, 34, SW, SH - 68, 0, 0x1C2638u, 0x0C1016u);
    filmstrip(0); filmstrip(SH - 34);
    TC(SW / 2, 70, C_YEL, 56, 1, "RAMZY"); TC(SW / 2, 140, C_WHT, 24, 1, "S I M U L A T O R");
    TC(SW / 2, 182, C_DIM, 13, 0, "Jeu de gestion · parodie / fan-game · chiffres = estimations de jeu");
    static int status[4];static char slots[4][120];
    if(title_step==3){
        TC(600,284,C_YEL,19,1,"Remplacer la partie de l’emplacement %d ?",save_slot+1);
        if(btn(364,356,220,44,"Annuler",C_PAN2,1)||k_esc)title_step=0;
        if(btn(616,356,220,44,"Remplacer",C_RED,1))title_step=1;
        return;
    }
    if(title_step==0){
        int bx=SW/2-160;
        if(btn(bx,250,320,52,"NOUVELLE PARTIE",C_ACC,1))title_step=4;
        if(btn(bx,316,320,52,"CHARGER UNE PARTIE",C_PAN2,1))title_step=5;
        if(btn(bx,382,320,52,"QUITTER",C_PAN2,1))p_exit(0);
        if(title_step){
            int previous=save_slot;
            for(int i=0;i<4;i++){unsigned header;save_slot=i;
                status[i]=load_save()?1:p_load(SAVEFILE,&header,4)?2:0;
                if(status[i]==1)sf(slots[i],120,"%d · %s · semaine %d",i+1,tmpg.co_name,tmpg.week);
                else sf(slots[i],120,"%d · %s",i+1,status[i]?"Sauvegarde illisible":"Emplacement libre");
            }
            save_slot=previous;
        }
        return;
    }
    if(title_step==4 || title_step==5){
        TC(600,214,C_TXT,18,1,title_step==4?"Choisis où créer ta partie":"Choisis la partie à reprendre");
        for(int i=0;i<4;i++)if(btn(350,255+58*i,500,46,slots[i],C_PAN2,title_step==4 || status[i]==1)){
            save_slot=i;
            if(title_step==4){real_names=0;title_step=status[i]?3:1;return;}
            if (load_save()) { tutorial_count=0;g = tmpg; biz_migrate();quest_activate();
                if(g.season.appointed && (g.season.pm_party==PARTY_TEDDY || g.season.pm_party==PARTY_DURIF)){
                    g.season.pm_index=g.season.pm_party==PARTY_TEDDY?0:1;g.season.pm_party=NPARTY;
                }
                refresh_support(); if(g.season.election && g.season.deputies[NPARTY]==577)parliamentary_vote(); if(g.season.appointed || g.season.office)cabinet_form(); skip_carry = 0; scr = SC_GAME; page = PG_HOME; modal = MD_NONE; nrep = 0; toast[0] = 0; say(C_GRN, "Sauvegarde chargée."); }
            else has_save = 0;
        }
        if(btn(350,504,160,40,"Retour",C_PAN2,1)||k_esc)title_step=0;
    } else {
        static const char *DN[3] = {"Réaliste", "Difficile", "Facile"};
        static const char *DD[3] = {"750 000 € sur ton compte\n120 000 € dans la société", "140 000 € sur ton compte\n30 000 € dans la société\nPrêt de 150 000 € à rembourser", "3 000 000 € sur ton compte\n800 000 € dans la société"};
        TC(SW / 2, 228, C_TXT, 18, 1, "Choisis ta difficulté");
        for (int i = 0; i < 3; i++) {
            int x = SW / 2 - 345 + i * 235, y = 262, w = 220, h = 130;
            d_rect(x, y, w, h, diff_sel == i ? C_PAN2 : C_PAN); frame_r(x, y, w, h, diff_sel == i ? C_ACC : C_LINE);
            T(x + 16, y + 14, diff_sel == i ? C_ACC : C_TXT, 18, 1, "%s", DN[i]);
            char buf[120]; scpy(buf, DD[i], 120); char *p = buf; int ly = y + 48;
            while (*p) { char *e = p; while (*e && *e != '\n') e++; char sv = *e; *e = 0; T(x + 16, ly, C_DIM, 13, 0, "%s", p); ly += 22; if (!sv) break; p = e + 1; }
            if (clicked(x, y, w, h, DN[i])) diff_sel = i;
        }
        T(SW / 2 - 345, 412, C_DIM, 12, 1, "TA BOÎTE DE PROD");
        d_rrect(SW / 2 - 345, 434, 690, 40, 8, 0x0D1117u); d_rframe(SW / 2 - 345, 434, 690, 40, 8, C_LINE);
        T(SW / 2 - 330, 444, C_TXT, 14, 1, "4 Mecs à Lunettes");
        T(SW / 2 - 160, 446, C_DIM, 12, 0, "la société de production réelle de Ramzy (annuaire Unifrance)");
        T(SW / 2 - 345, 482, C_DIM, 12, 0, "En cours de partie : rejoins une autre boîte de prod, ou crée la tienne (Ma société > Boîtes de prod).");
        if(btn(SW/2+50,506,295,48,real_names?"Vrais noms · OUI":"Vrais noms · NON",real_names?C_ACC:C_PAN2,1))real_names=!real_names;
        if (btn(SW / 2 - 345, 506, 220, 48, "COMMENCER", C_GRN, 1) || k_enter){start_new(diff_sel, "");g.season.real_names=real_names;title_step=0;}
        if (btn(SW / 2 - 110, 506, 140, 48, "Retour", C_PAN2, 1) || k_esc) title_step = 0;
    }
}

/* ---------- Barre du haut, menu latéral, barre d'état ---------- */
static void br_begin(int mode);
static void modal_battle(void);
static void pres_topbar(void);
static void pres_sidebar(void);
static void audio_btns(int x, int y) {   /* petits interrupteurs musique / bruitages (touches M et N) */
    const char *l1 = au_music_on ? "♪ Musique : OUI" : "♪ Musique : NON", *l2 = au_sfx_on ? "Sons : OUI" : "Sons : NON";
    int w1 = d_tw(l1, 11, 1) + 12, w2 = d_tw(l2, 11, 1) + 12;
    if (hit(x - 4, y - 2, w1, 20)) d_rrect(x - 4, y - 2, w1, 20, 5, C_PAN2);
    T(x + 2, y, au_music_on ? C_GRN : C_DIM, 11, 1, "%s", l1);
    if (clicked(x - 4, y - 2, w1, 20, "Musique")) au_toggle_music();
    { int x2 = x + w1 + 4;
      if (hit(x2 - 4, y - 2, w2, 20)) d_rrect(x2 - 4, y - 2, w2, 20, 5, C_PAN2);
      T(x2 + 2, y, au_sfx_on ? C_GRN : C_DIM, 11, 1, "%s", l2);
      if (clicked(x2 - 4, y - 2, w2, 20, "Sons")) au_toggle_sfx(); }
}
static void phone_btn(int x, int y) {   /* icône de téléphone (touche P) avec pastille de messages non lus */
    int hv = hit(x, y, 38, 36);
    d_rrect(x, y, 38, 36, 8, hv ? C_PAN2 : 0x1B2330u); d_rframe(x, y, 38, 36, 8, hv ? C_ACC : C_LINE);
    d_rrect(x + 12, y + 5, 15, 26, 4, 0xC9D3E2u); d_rrect(x + 14, y + 9, 11, 16, 2, 0x16202Fu); d_rrect(x + 17, y + 27, 5, 2, 1, 0x16202Fu);
    if (PHN.unread + PHN.ch_unread > 0) { int n = PHN.unread + PHN.ch_unread; d_rrect(x + 24, y - 2, 18, 17, 8, C_RED); TC(x + 33, y - 1, C_WHT, 11, 1, "%d", n > 9 ? 9 : n); }
    if (clicked(x, y, 38, 36, "Téléphone")) { modal = MD_PHONE; PHN.unread = 0; }
}
/* Bouton médaille : toujours visible en haut à droite, près de la semaine. */
static void quest_btn(int x, int y) {
    int hov = hit(x, y, 44, 36), n = quest_count();
    d_rrect(x, y, 44, 36, 8, hov || page == PG_QUEST ? C_PAN2 : 0x1B2330u);
    d_rframe(x, y, 44, 36, 8, hov ? C_YEL : C_LINE);
    /* Rubans + médaille dessinés en GDI sans nouvelle ressource. */
    d_rect(x + 13, y + 7, 7, 13, 0xB77934u); d_rect(x + 23, y + 7, 7, 13, 0xB77934u);
    d_oval(x + 12, y + 13, 20, 20, C_YEL); d_oval(x + 17, y + 18, 10, 10, 0x9D7021u);
    if (n) { d_rrect(x + 28, y - 2, 17, 15, 7, C_GRN); TC(x + 36, y - 2, C_WHT, 10, 1, "%d", n); }
    if (clicked(x,y,44,36,"Quêtes (médaille)")) { if(page==PG_QUEST)page=quest_origin;else{quest_origin=page;quest_history=0;page=PG_QUEST;} }
}
static void topbar(void) {
    if (page==PG_PRES && (g.pres.active || g.season.office)) { pres_topbar(); return; }
    d_rgrad(0, 0, SW, 52, 0, 0x23334Eu, C_TOP); d_rect(0, 51, SW, 1, C_ACC);
    T(16, 11, C_YEL, 22, 1, "RAMZY"); T(98, 15, C_WHT, 15, 1, "SIMULATOR");
    T(232, 8, C_TXT, 15, 1, "Semaine %d", g.week); T(232, 28, C_DIM, 12, 0, "%s", datestr(g.day));
    T(380, 8, C_DIM, 11, 1, "COMPTE PERSO"); T(380, 25, g.cash < 0 ? C_RED : C_TXT, 15, 1, "%s", eur(g.cash));
    T(560, 8, C_DIM, 11, 1, "SOCIÉTÉ"); T(560, 25, g.co < 0 ? C_RED : C_TXT, 15, 1, "%s", eur(g.co));
    phone_btn(690, 8);
    int px = 740;
    if (g.burn) px += pill(px, 16, "BURN-OUT", C_MAG);
    if (g.hosp) px += pill(px, 16, "HOSPITALISÉ", C_MAG);
    if (total_load() > CAP) px += pill(px, 16, "SURCHARGE", C_RED);
    if (g.pol.party1) px += pill(px, 16, PARTY[g.pol.party1 - 1].abbr, PARTY[g.pol.party1 - 1].color);
    if (is_cand()) px += pill(px, 16, "CANDIDAT(E)", C_YEL);
    quest_btn(916,8);
    next_buttons();
}
static int nav_row(int y, int sel, const char *nm, int indent, int pres) {
    int ex = 8 + indent, w = 184 - indent;
    if (sel) { d_rrect(ex, y, w, 33, 8, C_PAN2); d_rrect(ex, y + 7, 3, 19, 1, pres ? C_YEL : C_ACC); } else if (hit(0, y, 200, 35)) d_rrect(ex, y, w, 33, 8, 0x181F2Au);
    T(ex + 18, y + 8, sel ? C_TXT : C_DIM, 14, sel, "%s", nm);
    return clicked(0, y, 200, 35, nm);
}
#define NP 29   /* pas vertical des lignes du menu (3 sous-menus Bonus doivent tenir au-dessus des boutons de sauvegarde) */
static void sidebar(void) {
    int pres = g.pres.active || g.season.office;
    d_rect(0,52,200,SH-80,0x142036u); d_rect(199, 52, 1, SH - 80, 0x1E2733u);
    if (pres) {
        /* Trois dossiers exclusifs : ils laissent la carrière accessible durant le mandat. */
        int y = 60;
        if (nav_row(y, pres_nav_mode == 2, g.pres.active?(g.v9.regime==2?"▸ Dictateur":"▸ Président"):g.season.office==1?"▸ Premier ministre":"▸ Ministre", 0, 1)) { pres_nav_mode = 2; page = PG_PRES; }
        y += NP;
        if (pres_nav_mode == 2) {
            for (int i=0;i<NPP;i++) {
                if(g.v9.regime==2 && i==PP_GOV)continue;
                if(!g.pres.active && i!=PP_GOV && i!=PP_REF)continue;
                if (nav_row(y, page == PG_PRES && pres_tab == i, !g.pres.active && i==PP_GOV?"Ministres":NAVP[i], 22, 1)) { pres_tab=i; page=PG_PRES; }
                y+=NP;
            }
        }
        if (nav_row(y, pres_nav_mode == 0, "▸ Carrière artistique", 0, 0)) { pres_nav_mode = 0; if (page == PG_PRES) page = PG_HOME; }
        y+=NP;
        if (pres_nav_mode == 0) {
            for (int i=0;i<=PG_CAREER;i++) {
                if (nav_row(y, page==i, NAV[i], 22, 0)) page=i;
                y+=NP;
            }
        }
        if (nav_row(y, pres_nav_mode == 1, "▸ Bonus", 0, 0)) { pres_nav_mode=1; page=PG_LOVE; }
        y+=NP;
        if (pres_nav_mode == 1) {
            const int pages[] = {PG_POL,PG_LOVE,PG_MED,PG_GERARD,PG_SUDOKU};
            for (int i=0;i<5;i++) { int id=pages[i]; if(nav_row(y,page==id,NAV[id],22,0)) page=id; y+=NP; }
        }
        /* L'onglet Quêtes reste accessible en haut même si le dossier est replié. */
    } else {
        int y = 60;
        for (int i = 0; i < NPG; i++) {
            if (i == PG_POL || i == PG_LOVE || i == PG_MED || i == PG_GERARD || i == PG_SUDOKU || i == PG_QUEST || i == PG_PRES) continue;   /* rangés dans le dossier Bonus */
            if (nav_row(y, page == i, NAV[i], 0, 0)) page = i;
            if (i == PG_PROJ && nproj()) { d_rrect(156, y + 7, 28, 19, 9, shade(C_ACC, -105)); TC(170, y + 9, C_ACC, 11, 1, "%d", nproj()); }
            if (i == PG_OFFERS && noffers()) { d_rrect(156, y + 7, 28, 19, 9, shade(C_YEL, -105)); TC(170, y + 9, C_YEL, 11, 1, "%d", noffers()); }
            if (i == PG_ACAD && sign_slots_left() > 0) { d_rrect(160, y + 7, 24, 19, 9, shade(C_GRN, -105)); TC(172, y + 9, C_GRN, 11, 1, "%d", sign_slots_left()); }
            y += NP;
        }
        /* dossier Bonus */
        { int sel = page == PG_POL || page == PG_LOVE || page == PG_MED || page == PG_GERARD, hv = hit(0, y, 200, 35);
          if (hv) d_rrect(8, y, 184, 33, 8, 0x181F2Au);
          d_rrect(20, y + 11, 8, 4, 1, C_YEL); d_rrect(20, y + 14, 20, 13, 3, sel ? C_YEL : shade(C_YEL, -60));   /* icône dossier */
          T(50, y + 8, sel || bonus_open ? C_TXT : C_DIM, 14, 1, "Bonus");
          if (bonus_open) { d_linew(168, y + 14, 174, y + 20, C_DIM, 2); d_linew(174, y + 20, 180, y + 14, C_DIM, 2); }
          else { d_linew(171, y + 12, 177, y + 18, C_DIM, 2); d_linew(177, y + 18, 171, y + 24, C_DIM, 2); }
          if (is_cand() && !bonus_open) { d_rrect(134, y + 7, 22, 19, 9, shade(C_YEL, -105)); TC(145, y + 9, C_YEL, 11, 1, "!"); }
          if (clicked(0, y, 200, 35, "Bonus")) bonus_open = !bonus_open;
          y += NP;
          if (bonus_open) {
              if (nav_row(y, page == PG_POL, NAV[PG_POL], 22, 0)) page = PG_POL;
              d_rect(30, y - 4, 1, 4 * NP - 12, C_LINE); d_rect(30, y + 17, 8, 1, C_LINE); d_rect(30, y + NP + 17, 8, 1, C_LINE); d_rect(30, y + 2 * NP + 17, 8, 1, C_LINE);
              if (is_cand()) { d_rrect(156, y + 7, 22, 19, 9, shade(C_YEL, -105)); TC(167, y + 9, C_YEL, 11, 1, "!"); }
              if (nav_row(y + NP, page == PG_LOVE, NAV[PG_LOVE], 22, 0)) page = PG_LOVE;
              if (g.med.vir) { d_rrect(156, y + 2 * NP + 7, 22, 19, 9, shade(C_RED, -105)); TC(167, y + 2 * NP + 9, C_RED, 11, 1, "!"); }
              if (nav_row(y + 2 * NP, page == PG_MED, NAV[PG_MED], 22, 0)) { if (!med_lvl_on || page != PG_MED) page = PG_MED; }
              d_rect(30, y + 3 * NP + 17, 8, 1, C_LINE);
              if(nav_row(y+4*NP,page==PG_SUDOKU,"Sudoku",22,0))page=PG_SUDOKU;
              if (nav_row(y + 3 * NP, page == PG_GERARD, NAV[PG_GERARD], 22, 0)) page = PG_GERARD;
          } }
    }
    if (btn(14, SH - 28 - 82, 172, 32, "Sauvegarder", C_PAN2, 1)) { int ok = save_game(); say(ok ? C_GRN : C_RED, ok ? "Partie sauvegardée." : "Échec de la sauvegarde."); }
    if (btn(14, SH - 28 - 44, 172, 32, "Sauver & quitter", C_PAN2, 1)) { save_game(); p_exit(0); }
}
static void audio_btns(int x, int y);
static const char *tutorial_hint;
static const char *const page_hint[NPG]={
    "Bienvenue dans ce fangame parodique non officiel. Ouvre Propositions pour choisir ton premier projet.",
    "Ouvre un projet pour suivre ses étapes ou lance ta propre production.",
    "Compare les cachets et la charge de travail avant de signer.",
    "Consulte la trésorerie et organise ton équipe de production.",
    "Compare les deux comptes avant un emprunt ou un versement.",
    "Passe du temps avec tes proches pour entretenir vos relations.",
    "Choisis une consultation selon ta santé et ton moral.",
    "Appelle un contact ou demande-lui un projet une fois par semaine.",
    "Sélectionne une catégorie de talents pour comparer leurs profils.",
    "Repère les semaines surchargées avant de signer un film.",
    "Consulte tes compétences et les résultats de tes films.",
    "Choisis un parti ou construis ta campagne indépendante.",
    "Choisis une personne pour faire connaissance et développer la relation.",
    "Explore le laboratoire, le catalogue et le suivi de l’épidémie.",
    "Choisis ton vœu annuel et vérifie quand il prendra effet.",
    "Consulte les cinq défis actifs et récupère les récompenses gagnées.",
    "Parcours les rubriques du mandat pour gérer le pays.",
    "Clique sur une case libre, puis sur un chiffre. Tu as trois essais."
};
static void statusbar(void) {
    d_rect(0, SH - 28, SW, 28, C_TOP); d_rect(0, SH - 28, SW, 1, 0x1E2733u);
    audio_btns(14, SH - 24);
    if (toast[0]) { char t[200]; scpy(t, toast, 200); fit(t, 640, 13, 0); d_text(214, SH - 22, t, toastc, 13, 0); }
    { const char *fl = p_isfs() ? "Quitter le plein écran (F11)" : "Plein écran (F11)"; int fw = d_tw(fl, 12, 1), fx = SW - 14 - fw;
      if (hit(fx - 8, SH - 28, fw + 16, 28)) d_rect(fx - 8, SH - 28, fw + 16, 28, C_PAN2);
      T(fx, SH - 22, C_ACC, 12, 1, "%s", fl); if (clicked(fx - 8, SH - 28, fw + 16, 28, "Plein écran")) p_fullscreen();
      TR(fx - 22, SH - 22, C_DIM, 12, 0, "Espace = semaine suivante"); }
}

/* ---------- Pages ---------- */
static void proj_row_mini(int x, int y, int w, const Project *p) {
    d_rect(x, y + 3, 4, 26, TCOL[p->type]);
    TF(x + 14, y, w - 200, C_TXT, 14, 1, "%s", p->title);
    TF(x + 14, y + 17, w - 200, C_DIM, 12, 0, "%s · %s · %s", TN[p->type], phname(p), p->hired ? "engagé" : "ma prod");
    int bw = 100; bar(x + w - 190, y + 12, bw, 8, 0); d_rect(x + w - 190, y + 12, bw * proj_pct(p) / 100, 8, C_ACC);
    TR(x + w - 6, y + 6, C_DIM, 12, 0, "%d/%d sem.", p->wk, p->dur[p->phase]);
}
static void page_home(void) {
    int x = CX, y = CY;
    panel(x, y, 300, 166, 0);
    d_rgrad(x + 14, y + 14, 80, 138, 9, 0x3A4A63u, 0x1B2433u);
    d_oval(x + 37, y + 28, 34, 38, 0x8FA0B8u); d_rrect(x + 24, y + 74, 60, 70, 26, 0x2E9BE0u);
    d_rframe(x + 14, y + 14, 80, 138, 9, C_LINE);
    T(x + 108, y + 16, C_TXT, 20, 1, "Ramzy Bedia"); T(x + 108, y + 46, C_DIM, 13, 0, "%d ans", g.age);
    TF(x + 108, y + 66, 184, C_DIM, 13, 0, "%s%s", co_label(), g.biz.cotype ? " (employé)" : "");
    T(x + 108, y + 88, C_DIM, 13, 0, "Train de vie : %s", g.trainvie == 0 ? "modeste" : g.trainvie == 1 ? "normal" : "aisé");
    { int px = x + 108; if (g.burn) px += pill(px, y + 114, "BURN-OUT", C_MAG); if (g.hosp) px += pill(px, y + 114, "HOSPITALISÉ", C_MAG); if (!g.burn && !g.hosp) px += pill(px, y + 114, "EN FORME", C_GRN);
      { int qx = x + 108; if (g.pol.party1) qx += pill(qx, y + 138, PARTY[g.pol.party1 - 1].abbr, PARTY[g.pol.party1 - 1].color); if (duo_active()) pill(qx, y + 138, duo_pill(), C_MAG); else pill(qx, y + 138, "SOLO", C_DIM); } }
    panel(x + 312, y, 330, 166, "FORME & IMAGE");
    barrow(x + 326, y + 42, 304, "Santé", g.health); barrow(x + 326, y + 62, 304, "Bonheur", g.mental); barrow(x + 326, y + 82, 304, "Famille", g.family);
    barrow(x + 326, y + 102, 304, "Notoriété", g.fame); barrow(x + 326, y + 122, 304, "Prestige", g.prestige);
    if (g.pol.party1) barrow(x + 326, y + 142, 304, "Politique", g.pol.infl);
    panel(x + 654, y, 314, 166, "FINANCES & CHARGE");
    T(x + 668, y + 44, C_DIM, 13, 0, "Compte perso"); TR(x + 954, y + 44, C_TXT, 13, 1, "%s", eur(g.cash));
    T(x + 668, y + 68, C_DIM, 13, 0, "Société"); TR(x + 954, y + 68, C_TXT, 13, 1, "%s", eur(g.co));
    T(x + 668, y + 92, C_DIM, 13, 0, "Dette"); TR(x + 954, y + 92, g.loan ? C_RED : C_TXT, 13, 1, "%s", eur(g.loan));
    { int ld = total_load();
      T(x + 668, y + 124, C_DIM, 13, 0, "Charge");
      { int cp = CAP, stp = 172 / (cp + 2); if (stp > 20) stp = 20; if (stp < 10) stp = 10;
        for (int i = 0; i < cp + 2; i++) { int on = i < ld; col c = ld > cp ? C_RED : ld >= cp - 1 ? C_YEL : C_GRN; if (i >= cp && ld <= cp) break; d_rrect(x + 728 + i * stp, y + 126, stp - 3, 14, 4, on ? c : C_PAN2); } }
      TR(x + 954, y + 124, ld > CAP ? C_RED : C_TXT, 13, 1, "%d / %d", ld, CAP); }

    panel(x, y + 178, 600, 238, "PROJETS EN COURS");
    { int ry = y + 216, shown = 0, tot = nproj();
      for (int i = 0; i < MAXP && shown < 5; i++) if (g.pr[i].used) {
          if (rowhit(x + 8, ry - 4, 584, 36, "homeproj")) { sel_i = i; confirm_ab = 0; modal = MD_PROJ; }
          proj_row_mini(x + 14, ry, 572, &g.pr[i]); ry += 36; shown++;
      }
      if (!tot) { TC(x + 300, y + 290, C_DIM, 14, 0, "Aucun projet pour l'instant."); TC(x + 300, y + 314, C_DIM, 12, 0, "Regarde tes propositions ou lance ta propre production."); }
      else if (tot > shown) T(x + 14, y + 398, C_DIM, 12, 0, "+ %d autre(s) projet(s) — voir l'onglet Projets", tot - shown); }
    panel(x + 612, y + 178, 356, 238, "CHARGE PRÉVISIONNELLE · 12 SEMAINES");
    forecast(x + 624, y + 212, 332, 196);

    panel(x, y + 428, 600, 164, "ACTUALITÉS");
    { int ry = y + 466, n = 0; char b[160];
      if (!nrep) T(x + 14, ry, C_DIM, 13, 0, "Rien de particulier. Passe à la semaine suivante pour faire avancer tes projets.");
      for (int i = 0; i < nrep && n < 6; i++) { col c = clean(rep[i], b, 160); if (!b[0]) continue; TF(x + 14, ry + n * 20, 572, c, 13, 0, "%s", b); n++; } }
    panel(x + 612, y + 428, 356, 164, "PROPOSITIONS EN ATTENTE");
    { int ry = y + 466, n = 0;
      for (int i = 0; i < MAXO && n < 3; i++) if (g.of[i].used) {
          Offer *o = &g.of[i];
          if (rowhit(x + 618, ry + n * 40 - 4, 344, 38, "homeoffer")) { sel_i = i; modal = MD_OFFER; }
          TF(x + 628, ry + n * 40, 220, C_TXT, 13, 1, "%s", o->title); TF(x + 628, ry + n * 40 + 17, 220, C_DIM, 12, 0, "%s · %s", TN[o->type], o->partner);
          TR(x + 954, ry + n * 40, C_GRN, 13, 1, "%s", eur(o->cachet)); TR(x + 954, ry + n * 40 + 17, C_DIM, 12, 0, "exp. %d sem.", o->expire); n++; }
      if (!n) T(x + 628, ry, C_DIM, 13, 0, "Aucune proposition pour le moment."); }
}

static void page_projects(void) {
    int x = CX, y = CY;
    panel(x, y, CW, CH, "PROJETS");
    if (btn(x + CW - 214, y + 6, 200, 30, "+ NOUVEAU PROJET", C_GRN, free_slot_p() >= 0)) wz_open();
    T(x + 14, y + 44, C_DIM, 11, 1, "TITRE"); T(x + 400, y + 44, C_DIM, 11, 1, "PHASES"); TR(x + CW - 14, y + 44, C_DIM, 11, 1, "CHARGE · AVANCEMENT");
    int ry = y + 66, n = 0;
    for (int i = 0; i < MAXP; i++) if (g.pr[i].used) {
        Project *p = &g.pr[i];
        if (rowhit(x + 8, ry - 4, CW - 16, 52, "projrow")) { sel_i = i; confirm_ab = 0; modal = MD_PROJ; }
        d_rect(x + 14, ry, 4, 42, TCOL[p->type]);
        TF(x + 28, ry, 340, C_TXT, 15, 1, "%s", p->title);
        TF(x + 28, ry + 21, 340, C_DIM, 12, 0, "%s · %s%s%s", TN[p->type], p->hired ? "engagé" : "ma production", p->partner[0] ? " · " : "", p->partner);
        gantt(x + 400, ry + 6, 360, 16, p);
        T(x + 400, ry + 26, PCOL[p->phase], 12, 1, "%s", phname(p));
        TR(x + CW - 90, ry, proj_load(p) >= 3 ? C_YEL : C_TXT, 14, 1, "%d pt", proj_load(p));
        TR(x + CW - 14, ry, C_TXT, 14, 1, "%d %%", proj_pct(p)); TR(x + CW - 14, ry + 21, C_DIM, 12, 0, "%d/%d sem.", p->wk, p->dur[p->phase]);
        d_rect(x + 14, ry + 49, CW - 28, 1, C_LINE); ry += 52; n++;
    }
    if (!n) { TC(x + CW / 2, y + 230, C_DIM, 16, 0, "Aucun projet en cours."); TC(x + CW / 2, y + 258, C_DIM, 13, 0, "Accepte une proposition ou lance ta propre production avec le bouton ci-dessus."); }
}

static void transfer_inbox(int x,int y);
static void page_offers(void) {
    int x = CX, y = CY, n = 0;
    panel(x, y, CW, CH, 0);
    static int inbox;
    if(btn(x+10,y+3,180,26,"Projets",inbox ? C_PAN2 : C_ACC,1)) inbox=0;
    if(btn(x+198,y+3,200,26,"Rachats de talents",inbox ? C_ACC : C_PAN2,1)) inbox=1;
    tutorial_hint=inbox?"Compare les offres de rachat pour tes talents, puis accepte ou refuse.":"Ouvre une proposition pour négocier le titre et examiner le contrat.";
    if(inbox) { transfer_inbox(x,y+40);return; }
     d_rect(x + 14, y + 30, CW - 28, 1, C_LINE);
    int ry = y + 44;
    for (int i = 0; i < MAXO; i++) if (g.of[i].used) {
        Offer *o = &g.of[i];
        if (rowhit(x + 8, ry - 4, CW - 16, 66, "offerrow")) { sel_i = i; modal = MD_OFFER; }
        d_rect(x + 14, ry, 5, 52, TCOL[o->type]);
        T(x + 30, ry, C_TXT, 16, 1, "%s", o->title);
        TF(x + 30, ry + 24, 500, C_DIM, 13, 0, "%s · de la part de %s%s", TN[o->type], o->partner, o->dirIdx >= 0 ? " · réal. " : "");
        if (o->read) T(x + 30, ry + 42, C_CYN, 11, 1, "SCÉNARIO LU  %d", o->script); else T(x + 30, ry + 42, C_DIM, 11, 0, "Scénario non lu");
        TR(x + CW - 18, ry, C_GRN, 17, 1, "%s", eur(o->cachet)); TR(x + CW - 18, ry + 26, C_DIM, 12, 0, "cachet brut");
        TR(x + CW - 200, ry + 4, o->expire <= 1 ? C_RED : C_YEL, 13, 1, "expire dans %d sem.", o->expire);
        if (o->duo) pill(x + CW - 330, ry + 30, duo_pill(), C_MAG);
        d_rect(x + 14, ry + 62, CW - 28, 1, C_LINE); ry += 70; n++;
    }
    if (!n) { TC(x + CW / 2, y + 230, C_DIM, 16, 0, "Aucune proposition pour le moment."); TC(x + CW / 2, y + 258, C_DIM, 13, 0, "Soigne ton réseau et ta notoriété : les offres arrivent avec le temps."); }
}

static const char *SN[3] = {"Directeur(trice) de production", "Assistant(e) de production", "Responsable communication"};
static const char *SE[3] = {"+4 qualité, moins de dépassements de budget", "+2 qualité sur les projets de ta société", "+10 % d'entrées sur les films produits"};
static void pay_out(int kind, i64 m) {
    if (g.biz.cotype) { say(C_RED, "Trésorerie gérée par la maison."); return; }
    if (kind == 0 || kind == 1) {
        if (m > 0 && g.co - m >= 10000) { i64 net = kind == 0 ? m * 55 / 100 : m * 686 / 1000; pay_c(-m, kind == 0 ? "Salaire de Ramzy (coût société)" : "Dividendes versés"); pay_p(net, kind == 0 ? "Salaire net" : "Dividendes nets"); g.taxes += m - net; say(C_GRN, "Reçu : %s net.", eur(net)); }
        else say(C_RED, "Impossible : il faut garder 10 000 € de trésorerie dans la société.");
    } else if (kind == 2) {
        if (g.cash >= m) { pay_p(-m, "Apport société"); pay_c(m, "Apport de Ramzy"); say(C_GRN, "%s apportés à la société.", eur(m)); } else say(C_RED, "Fonds insuffisants sur ton compte perso.");
    } else if (kind == 3) {
        i64 lim = 200000 + (i64)(g.fame + g.prestige) * 8000 - g.loan;
        if (m <= lim) { g.loan += m; pay_c(m, "Emprunt bancaire"); say(C_GRN, "Prêt de %s accordé.", eur(m)); } else say(C_RED, "La banque refuse (capacité restante : %s).", eur(lim < 0 ? 0 : lim));
    } else {
        if (g.loan >= 100000 && g.co >= 110000) { g.loan -= 100000; pay_c(-100000, "Remboursement prêt"); say(C_GRN, "100 000 € remboursés."); } else say(C_RED, "Remboursement impossible (dette ou trésorerie insuffisante).");
    }
}
static const char *COTABS[3] = {"Société", "Boîtes de prod", "Écurie"};
static void co_tab_main(int x, int y);
static void page_company(void) {
    tabs_bar(CX, CY, 3, COTABS, &co_tab);
    if (co_tab == 1) co_tab_boites(CX, CY + 44); else if (co_tab == 2) co_tab_ecurie(CX, CY + 44); else co_tab_main(CX, CY + 44);
}
static void co_tab_main(int x, int y) {
    int emp = g.biz.cotype;
    panel(x, y, 468, 150, emp ? "MA MAISON DE PRODUCTION" : "MA SOCIÉTÉ");
    T(x + 14, y + 42, C_TXT, 18, 1, "%s", co_label());
    T(x + 14, y + 74, C_DIM, 13, 0, emp ? "Enveloppe de production" : "Trésorerie"); TR(x + 454, y + 74, C_TXT, 13, 1, "%s", eur(g.co));
    T(x + 14, y + 96, C_DIM, 13, 0, "Dette bancaire (5 %%/an)"); TR(x + 454, y + 96, g.loan ? C_RED : C_TXT, 13, 1, "%s", eur(g.loan));
    T(x + 14, y + 118, C_DIM, 13, 0, emp ? "Frais fixes (payés par la maison)" : "Frais fixes (dont écurie)"); TR(x + 454, y + 118, C_TXT, 13, 1, "%s / semaine", eur(co_fixed()));
    panel(x + 480, y, 488, 150, "PRODUCTION");
    wrap(x + 494, y + 42, 460, C_DIM, 13, 0, "Lance un film, une série, un court-métrage, un spectacle ou une web-série. Le financement (distributeur, TV, CNC, crédit d'impôt) est négocié en fin de préparation et peut échouer.", 19, 4);
    if (btn(x + 494, y + 102, 250, 34, "+ LANCER UN NOUVEAU PROJET", C_GRN, free_slot_p() >= 0)) wz_open();
    panel(x, y + 162, CW, 140, emp ? "ÉQUIPE FOURNIE PAR LA MAISON" : "ÉQUIPE");
    for (int i = 0; i < 3; i++) {
        int cx = x + 14 + i * 316, cy = y + 162 + 40, on = emp ? has_s(i) : g.staff[i];
        d_rect(cx, cy, 304, 90, C_PAN2); frame_r(cx, cy, 304, 90, on ? C_GRN : C_LINE);
        T(cx + 12, cy + 8, C_TXT, 14, 1, "%s", SN[i]); wrap(cx + 12, cy + 30, 280, C_DIM, 12, 0, SE[i], 16, 2);
        if (emp) T(cx + 12, cy + 66, on ? C_GRN : C_DIM, 12, 1, on ? "Fourni par la maison" : "Non fourni par la maison");
        else {
            T(cx + 12, cy + 66, C_DIM, 12, 0, "%s / mois", eur(STAFF_SAL[i]));
            if (btn(cx + 190, cy + 58, 104, 26, on ? "Licencier" : "Embaucher", on ? C_RED : C_ACC, 1)) g.staff[i] = !g.staff[i];
        }
    }
    if (emp) {
        const Comp *c = &COMP[g.biz.host];
        panel(x, y + 314, CW, 234, "CONTRAT AVEC LA MAISON");
        T(x + 20, y + 354, C_TXT, 15, 1, "Associé(e) producteur chez %s", c->name);
        T(x + 20, y + 384, C_DIM, 13, 0, "Salaire net"); TR(x + 400, y + 384, C_GRN, 13, 1, "%s / an", eur((i64)c->salary * 1000));
        T(x + 20, y + 408, C_DIM, 13, 0, "Part de la maison sur les recettes"); TR(x + 400, y + 408, C_YEL, 13, 1, "%d %%", c->share);
        T(x + 20, y + 432, C_DIM, 13, 0, "Dotation de production"); TR(x + 400, y + 432, C_TXT, 13, 1, "%s", eur((i64)c->grant * 1000));
        T(x + 20, y + 456, C_DIM, 13, 0, "Bonus de financement / qualité"); TR(x + 400, y + 456, C_TXT, 13, 1, "+%d %% / +%d", c->fin, c->qual);
        T(x + 20, y + 480, C_DIM, 13, 0, "Déjà reversé à la maison"); TR(x + 400, y + 480, C_TXT, 13, 1, "%s", eur((i64)g.biz.cut_total * 100));
        wrap(x + 470, y + 354, 470, C_DIM, 13, 0, "La maison paie les frais fixes et te verse un salaire ; en échange elle garde une part des recettes. Elle renfloue ton enveloppe chaque trimestre. Pour recruter un talent de l'Académie, tu dois convaincre ton patron.", 19, 5);
        if (btn(x + 470, y + 470, 300, 34, "Changer de boîte ou fonder la mienne", C_ACC, 1)) co_tab = 1;
        return;
    }
    panel(x, y + 314, CW, 234, "TRÉSORERIE & FINANCEMENT");
    static const i64 PRE[4] = {10000, 25000, 50000, 100000};
    const char *GT[4] = {"Me verser un salaire", "Me verser des dividendes", "Apport personnel → société", "Emprunter / rembourser"};
    const char *GD[4] = {"Net ≈ 55 % du coût société", "Flat tax 31,4 %", "Sans taxe", "Taux 5 %/an, selon notoriété"};
    for (int k = 0; k < 4; k++) {
        int cx = x + 14 + k * 238, cy = y + 344;
        T(cx, cy, C_TXT, 14, 1, "%s", GT[k]); T(cx, cy + 20, C_DIM, 12, 0, "%s", GD[k]);
        if (k < 3) {
            for (int j = 0; j < 4; j++) if (btn(cx, cy + 50 + j * 38, 222, 32, eur(PRE[j]), C_PAN2, 1)) pay_out(k, PRE[j]);
        } else {
            if (btn(cx, cy + 50, 222, 32, "Emprunter 100 000 €", C_PAN2, 1)) pay_out(3, 100000);
            if (btn(cx, cy + 88, 222, 32, "Emprunter 500 000 €", C_PAN2, 1)) pay_out(3, 500000);
            if (btn(cx, cy + 126, 222, 32, "Emprunter 1 000 000 €", C_PAN2, 1)) pay_out(3, 1000000);
            if (btn(cx, cy + 164, 222, 32, "Rembourser 100 000 €", C_ACC, g.loan >= 100000)) pay_out(4, 0);
        }
    }
}

static void page_finance(void) {
    int x = CX, y = CY; i64 net = g.cash + g.co - g.loan;
    const char *L[4] = {"COMPTE PERSO", "SOCIÉTÉ", "DETTE", "PATRIMOINE NET"}; i64 V[4] = {g.cash, g.co, g.loan, net};
    for (int i = 0; i < 4; i++) {
        int cx = x + i * 244; panel(cx, y, 232, 78, 0);
        T(cx + 14, y + 12, C_DIM, 11, 1, "%s", L[i]); T(cx + 14, y + 34, (i == 2 && V[i]) || V[i] < 0 ? C_RED : C_TXT, 20, 1, "%s", eur(V[i]));
    }
    panel(x, y + 90, CW, 64, 0);
    T(x + 14, y + 100, C_DIM, 12, 0, "Dépenses perso / sem."); T(x + 14, y + 120, C_TXT, 14, 1, "%s", eur(living()));
    T(x + 190, y + 100, C_DIM, 12, 0, "Dépenses société / sem."); T(x + 190, y + 120, C_TXT, 14, 1, "%s", eur(co_fixed()));
    T(x + 370, y + 100, C_DIM, 12, 0, "Cette semaine : entrées"); T(x + 370, y + 120, C_GRN, 14, 1, "%s", eur(g.w_in));
    T(x + 540, y + 100, C_DIM, 12, 0, "sorties"); T(x + 540, y + 120, C_RED, 14, 1, "%s", eur(g.w_out));
    T(x + 650, y + 100, C_DIM, 12, 0, "Impôts & cotisations"); T(x + 650, y + 120, C_TXT, 14, 1, "%s", eur(g.taxes));
    T(x + 810, y + 100, C_DIM, 12, 0, "Commissions agent"); T(x + 810, y + 120, C_TXT, 14, 1, "%s", eur(g.fees));
    panel(x, y + 166, 600, 426, "DERNIÈRES OPÉRATIONS");
    int n = g.nled < NLED ? g.nled : NLED;
    for (int i = 0; i < n; i++) {
        Led *l = &g.led[(g.nled - 1 - i) % NLED]; int ry = y + 40 + i * 24 + 0;
        if (i % 2 == 0) d_rect(x + 8, y + 166 + 28 + i * 24 - 2, 584, 24, 0x1E2631);
        ry = y + 166 + 30 + i * 24;
        T(x + 16, ry, C_DIM, 12, 0, "S%d", l->wk); pill(x + 58, ry, l->co ? "SOC" : "PER", l->co ? C_CYN : C_YEL);
        TF(x + 112, ry, 300, C_TXT, 13, 0, "%s", l->d); TR(x + 588, ry, l->a >= 0 ? C_GRN : C_RED, 13, 1, "%s", eur(l->a));
    }
    if (!n) T(x + 16, y + 206, C_DIM, 13, 0, "Aucune opération pour l'instant.");
    fin_royalties(x + 612, y + 166, 356, 214);
    panel(x + 612, y + 392, 356, 200, "ÉCONOMIE FRANÇAISE (SIMULATION)");
    T(x + 626, y + 427, C_DIM, 13, 0, "Inflation annuelle");
    TR(x + 952, y + 427, g.eco.infl > 4 ? C_RED : g.eco.infl > 2.5f ? C_YEL : C_GRN, 16, 1, "%s %%", dec(g.eco.infl, 2));
    T(x + 626, y + 454, C_DIM, 13, 0, "Dette publique");
    TR(x + 952, y + 454, C_TXT, 15, 1, "%s Md€", dec(g.eco.debt, 0));
    T(x + 626, y + 481, C_DIM, 13, 0, "Dette / PIB");
    TR(x + 952, y + 481, g.eco.debt / g.eco.gdp > 1.2f ? C_RED : C_YEL, 15, 1, "%s %%", dec(g.eco.debt / g.eco.gdp * 100, 1));
    T(x + 626, y + 508, C_DIM, 13, 0, "Déficit / PIB");
    TR(x + 952, y + 508, C_TXT, 15, 1, "%s %%", dec(g.eco.deficit, 1));
    T(x + 626, y + 535, C_DIM, 13, 0, "Croissance annuelle");
    TR(x + 952, y + 535, g.eco.growth < 0 ? C_RED : C_GRN, 15, 1, "%s %%", dec(g.eco.growth, 1));
    T(x + 626, y + 561, C_DIM, 11, 0, "Indice prix : x%s · %s", dec(g.eco.price_index, 2), g.pres.active ? "ton mandat" : "autre gouvernement");
}

static const char *FAMTABS[2] = {"Mes proches", "Maison & achats"};
static void fam_tab_maison(int x, int y);
static void page_family(void) {
    tabs_bar(CX, CY, 2, FAMTABS, &fam_tab);
    if (fam_tab == 1) fam_tab_maison(CX, CY + 44); else fam_tab_proches(CX, CY + 44);
}
static void fam_tab_maison(int x, int y) {
    panel(x, y, 380, 100, "BONHEUR FAMILIAL");
    bar(x + 14, y + 44, 352, 16, g.family); T(x + 14, y + 66, vcol(g.family), 22, 1, "%d", (int)g.family);
    wrap(x + 70, y + 64, 300, C_DIM, 12, 0, "Sans temps en famille (Agenda), le bonheur baisse chaque semaine.", 16, 2);
    panel(x + 392, y, 576, 100, "TRAIN DE VIE");
    static const char *TV[3] = {"Modeste", "Normal", "Aisé"};
    for (int i = 0; i < 3; i++) {
        int cx = x + 404 + i * 188, cy = y + 38, on = g.trainvie == i; i64 sv = g.trainvie; g.trainvie = i; i64 lv = living(); g.trainvie = (int)sv;
        d_rect(cx, cy, 176, 58, on ? C_PAN2 : C_BG); frame_r(cx, cy, 176, 58, on ? C_ACC : C_LINE);
        T(cx + 12, cy + 5, on ? C_ACC : C_TXT, 15, 1, "%s", TV[i]); T(cx + 12, cy + 26, C_DIM, 12, 0, "%s / sem.", eur(lv));
        T(cx + 12, cy + 41, C_DIM, 11, 0, i == 0 ? "la famille s'éloigne" : i == 1 ? "équilibré" : "confort, bonnes vacances");
        if (clicked(cx, cy, 176, 58, TV[i])) g.trainvie = i;
    }
    panel(x, y + 112, CW, 436, "MAGASIN & DÉPENSES FAMILIALES");
    T(x + CW - 14 - d_tw(eur(g.cash), 13, 1), y + 121, C_TXT, 13, 1, "%s", eur(g.cash));
    for (int i = 0; i < NITEMS; i++) {
        float factor=monthly_effect(i);
        const Item *it = &ITEMS[i]; int cx = x + 14 + (i % 4) * 237, cy = y + 156 + (i / 4) * 96, ok = g.cash >= it->price;
        int hv = hit(cx, cy, 227, 88); d_rect(cx, cy, 227, 88, hv ? C_PAN2 : 0x1E2631);
        TF(cx + 12, cy + 7, 203, C_TXT, 13, 1, "%s", it->n);
        T(cx + 12, cy + 27, ok ? C_GRN : C_RED, 16, 1, "%s", eur(it->price));
        char e[100]; e[0] = 0; char t[30];
        if(it->fam) { sf(t,30,"Famille +%s ",dec(it->fam*factor,1));scat(e,t,100); }
        if(it->men) { sf(t,30,"Bonheur +%s ",dec(it->men*factor,1));scat(e,t,100); }
        if(it->hea) { sf(t,30,"Santé +%s ",dec(it->hea*factor,1));scat(e,t,100); }
        if(it->fame) { sf(t,30,"Notoriété +%s ",dec(it->fame*factor,1));scat(e,t,100); }
        if(it->sk) { sf(t,30,"%s +%s",it->sk==2 ? "Écriture" : "Réalisation",dec(it->skv*factor,1));scat(e,t,100); }
        wrap(cx + 12, cy + 52, 203, C_DIM, 12, 0, e, 15, 2);
        if (clicked(cx, cy, 227, 88, it->n)) {
            if (!ok) say(C_RED, "Fonds insuffisants.");
            else {
                pay_p(-it->price, it->n); ADJ(g.family, it->fam*factor); ADJ(g.mental, it->men*factor); ADJ(g.health, it->hea*factor); ADJ(g.fame, it->fame*factor); love_item(i); g.season.uses[i]++;
                if (it->sk == 2) { g.wri += it->skv*factor; if (g.wri > 100) g.wri = 100; }
                if (it->sk == 3) { g.dir += it->skv*factor; if (g.dir > 100) g.dir = 100; }
                say(C_GRN, "Achat effectué : %s.", it->n);
            }
        }
    }
}

static void page_health(void) {
    int x = CX, y = CY;
    panel(x, y, 468, 250, "ÉTAT DE FORME");
    T(x + 14, y + 44, C_DIM, 13, 0, "Santé"); bar(x + 14, y + 66, 440, 20, g.health); T(x + 14, y + 92, vcol(g.health), 24, 1, "%d", (int)g.health);
    T(x + 14, y + 134, C_DIM, 13, 0, "Bonheur"); bar(x + 14, y + 156, 440, 20, g.mental); T(x + 14, y + 182, vcol(g.mental), 24, 1, "%d", (int)g.mental);
    if (g.mental < 35) T(x + 120, y + 190, C_RED, 12, 1, "⚠ risque de burn-out"); 
    if (g.health < 35) T(x + 120, y + 100, C_RED, 12, 1, "⚠ risque d'hospitalisation");
    if (g.burn) T(x + 14, y + 222, C_MAG, 13, 1, "Burn-out : %d semaine(s) de repos forcé", g.burn);
    if (g.hosp) T(x + 14, y + 222, C_MAG, 13, 1, "Hospitalisé : %d semaine(s)", g.hosp);
    panel(x + 480, y, 488, 250, "CONSEILS");
    wrap(x + 494, y + 44, 460, C_DIM, 13, 0, "Chaque projet pèse sur ta semaine. Au-delà de la capacité de travail, santé, bonheur et famille s'effondrent. Planifie du repos, du sport, de la thérapie et du temps en famille dans l'Agenda.", 19, 6);
    static const char *CN[4] = {"Consultation médecin", "Séance de psy", "Check-up complet", "Cure thalasso"};
    static const int health[4]={5,0,10,8}, mood[4]={0,8,0,10};
    static const i64 CP[4] = {150, 90, 900, 3000};
    for (int i = 0; i < 4; i++) {
        int cx = x + (i % 2) * 484, cy = y + 262 + (i / 2) * 110;
        float factor=monthly_effect(20+i);
        char effect[68];
        if(health[i] && mood[i]) sf(effect,68,"Santé +%s · Bonheur +%s",dec(health[i]*factor,1),dec(mood[i]*factor,1));
        else sf(effect,68,"%s +%s",health[i] ? "Santé" : "Bonheur",dec((health[i]+mood[i])*factor,1));
        panel(cx, cy, 484, 100, 0);
        T(cx + 14, cy + 12, C_TXT, 15, 1, "%s", CN[i]); T(cx + 14, cy + 38, C_GRN, 13, 1, "%s", effect); T(cx + 14, cy + 62, C_DIM, 13, 0, "%s", eur(CP[i]));
        if (btn(cx + 340, cy + 30, 130, 38, "Y aller", C_ACC, g.cash >= CP[i])) {
            pay_p(-CP[i], CN[i]); g.season.uses[20+i]++;
            ADJ(g.health,health[i]*factor); ADJ(g.mental,mood[i]*factor);
            say(C_GRN, "%s : effectué.", CN[i]);
        }
    }
}

static int called_get(int i) { return i < NC ? (g.called >> i) & 1 : (g.biz.cmask2 >> (i - NC)) & 1; }
static void called_set(int i) { if (i < NC) g.called |= 1 << i; else g.biz.cmask2 |= 1 << (i - NC); }
static void page_network(void) {
    int x = CX, y = CY;
    net_duo_strip(x, y);
    int pool[NC+NROS], n=wz_pool(pool), per=8;
    int pages=(n+per-1)/per;   /* contacts puis talents de l'écurie */
    if (net_pg >= pages) net_pg = pages - 1; if (net_pg < 0) net_pg = 0;
    for (int r = 0; r < per && net_pg * per + r < n; r++) {
        int i = pool[net_pg * per + r], ec = i >= NC;
        Person *q = P(i);
        int rel = *RELP(i), isp = duo_active() && g.biz.partner == i;
        int cx = x + (r % 2) * 486, cy = y + 70 + (r / 2) * 104;
        panel(cx, cy, 482, 98, 0);
        d_oval(cx + 12, cy + 10, 40, 40, ec ? shade(C_GRN, -90 + (i % 5) * 8) : shade(C_ACC, -50 + i * 8)); TC(cx + 32, cy + 20, C_WHT, 15, 1, "%c%c", q->name[0] == (char)0xC3 ? 'E' : q->name[0], ' ');
        TF(cx + 62, cy + 8, isp ? 190 : 260, C_TXT, 15, 1, "%s", q->name); if (isp) pill(cx + 258, cy + 8, "DUO", C_MAG);
        TF(cx + 62, cy + 28, 262, C_DIM, 12, 0, "%s%s · %d ans", ec ? "Écurie · " : "", q->job, q->age);
        T(cx + 336, cy + 8, C_DIM, 11, 1, "RELATION"); bar(cx + 336, cy + 28, 94, 8, (float)rel); TR(cx + 470, cy + 24, C_TXT, 14, 1, "%d", rel);
        T(cx + 12, cy + 52, C_DIM, 11, 0, "Notoriété %d · Jeu %d · Réal. %d · cachet ~%s", q->star, q->act, q->dir, eur((i64)q->fee * (ec ? 600 : 1000)));
        if (q->age >= q->retire - 2) pill(cx + 356, cy + 48, "RETRAITE PROCHE", C_YEL);
        int called = called_get(i);
        if (btn(cx + 12, cy + 68, 130, 24, called ? "Déjà appelé" : "Appeler", C_PAN2, !called)) { called_set(i); relup_(i, rnd(2, 4)); ADJ(g.mental, 1); say(C_GRN, "Bon moment au téléphone avec %s.", q->name); }
        if (btn(cx + 150, cy + 68, 150, 24, "Dîner (250 €)", C_PAN2, g.cash >= 250)) { pay_p(-250, "Dîner avec un contact"); relup_(i, rnd(5, 9)); ADJ(g.fame, 0.05f); say(C_GRN, "Excellente soirée avec %s.", q->name); }
        int asked=asked_project(q->name);
        if (btn(cx+308,cy+68,162,24,asked ? "Déjà demandé" : "Demander un projet",C_ACC,!asked)) {
            request_project(q,i,rel);
            say(bz_ok ? C_GRN : C_YEL,"%s",bz_msg);
        }
    }
    { int ne = roster_n(); T(x + 4, y + 497, C_DIM, 12, 0, "%d contacts · %d talent(s) de ton écurie (affichés à la suite)", 1, ne); }
    if (btn(x + 520, y + 490, 120, 28, "« Précédent", C_PAN2, net_pg > 0)) net_pg--;
    if (btn(x + 648, y + 490, 120, 28, "Suivant »", C_PAN2, net_pg < pages - 1)) net_pg++;
    T(x + 782, y + 497, C_DIM, 12, 0, "Page %d / %d", net_pg + 1, pages);
}

static void page_agenda(void) {
    int x = CX, y = CY, load = total_load(), fr = load > CAP ? 0 : CAP - load;
    panel(x, y, CW, 178, "SEMAINE EN COURS · POINTS DE TRAVAIL");
    static const col ACOL[NA] = {0x5B8DEF, 0xE08A9C, 0x3DBE6E, 0xE6B440, 0x9B6BD6, 0x3CC7D2, 0xE08A3C};
    int slot = 0, cap = load > CAP ? load : CAP;
    int tw = (CW - 28 - (cap - 1) * 8) / cap; if (tw > 150) tw = 150;
    for (int i = 0; i < MAXP && slot < cap; i++) if (g.pr[i].used) {
        int l = proj_load(&g.pr[i]);
        for (int k = 0; k < l && slot < cap; k++, slot++) { int tx = x + 14 + slot * (tw + 8); d_rect(tx, y + 44, tw, 70, load > CAP ? shade(C_RED, -60) : shade(TCOL[g.pr[i].type], -50)); frame_r(tx, y + 44, tw, 70, load > CAP ? C_RED : TCOL[g.pr[i].type]); if (!k) { TF(tx + 8, y + 52, tw - 12, C_TXT, 12, 1, "%s", g.pr[i].title); TF(tx + 8, y + 72, tw - 12, C_DIM, 11, 0, "%s", phname(&g.pr[i])); } }
    }
    { int pl = pol_load(); for (int k = 0; k < pl && slot < cap; k++, slot++) { int tx = x + 14 + slot * (tw + 8); d_rect(tx, y + 44, tw, 70, shade(0x9C7A3Cu, -60)); frame_r(tx, y + 44, tw, 70, 0x9C7A3Cu); if (!k) TF(tx + 8, y + 52, tw - 12, C_TXT, 12, 1, "Politique"); } }
    int usedact = 0;
    if (!(g.burn > 0 || g.hosp > 0)) for (int a = 0; a < NA; a++) for (int u = 0; u < g.plan[a] && usedact < fr; u++, usedact++, slot++) { int tx = x + 14 + slot * (tw + 8); d_rect(tx, y + 44, tw, 70, shade(ACOL[a], -60)); frame_r(tx, y + 44, tw, 70, ACOL[a]); TF(tx + 8, y + 52, tw - 12, C_TXT, 12, 1, "%s", AN[a]); }
    for (; slot < CAP; slot++) { int tx = x + 14 + slot * (tw + 8); d_rect(tx, y + 44, tw, 70, C_BG); frame_r(tx, y + 44, tw, 70, C_LINE); TC(tx + tw / 2, y + 71, C_DIM, 12, 0, "libre"); }
    T(x + 14, y + 128, load > CAP ? C_RED : C_TXT, 14, 1, "Charge projets : %d / %d", load, CAP);
    T(x + 220, y + 128, C_DIM, 13, 0, "Temps libre : %d point(s) · activités planifiées : %d", fr, usedact);
    if (load > CAP) T(x + 14, y + 150, C_RED, 12, 1, "Surcharge : tu perds santé, bonheur et famille chaque semaine.");
    else T(x + 14, y + 150, C_DIM, 12, 0, "Points non utilisés = perdus. Capacité %d/%d : elle baisse quand ton bonheur passe sous 60 (actuel : %d).", CAP, CAP_BASE, (int)g.mental);
    panel(x, y + 190, 580, 402, "ACTIVITÉS HEBDOMADAIRES");
    static const char *EF[NA] = {"bonheur +3, santé +1", "famille +4, bonheur +1,5", "santé +2,5", "relations +, notoriété + (120 €)", "scénario +3 (projet en écriture)", "bonheur +5 (90 €)", "jeu d'acteur +0,3 (150 €)"};
    for (int a = 0; a < NA; a++) {
        int ry = y + 230 + a * 50;
        d_rect(x + 14, ry, 6, 38, ACOL[a]); T(x + 30, ry + 1, C_TXT, 14, 1, "%s", AN[a]); T(x + 30, ry + 21, C_DIM, 12, 0, "%s", EF[a]);
        if (btn(x + 440, ry + 4, 30, 30, "−", C_PAN2, g.plan[a] > 0)) g.plan[a]--;
        TC(x + 494, ry + 8, C_TXT, 18, 1, "%d", g.plan[a]);
        if (btn(x + 518, ry + 4, 30, 30, "+", C_ACC, g.plan[a] < 3)) g.plan[a]++;
    }
    panel(x + 592, y + 190, 376, 402, "PRÉVISION DE CHARGE · 12 SEMAINES");
    forecast(x + 604, y + 226, 352, 250);
    wrap(x + 606, y + 490, 350, C_DIM, 12, 0, "Anticipe les pics : un film en tournage coûte jusqu'à 7 points par semaine quand tu joues et réalises.", 16, 4);
}

#include "gui_cinema.inc"
static void page_career(void) {
    static int tab;
    int x=CX,y=CY;
    const char *labels[]={"Ma carrière","Historique","Palmarès"};
    for(int i=0;i<3;i++) if(btn(x+i*168,y,160,32,labels[i],tab==i ? C_ACC : C_PAN2,1)) tab=i;
    y+=42;
    tutorial_hint=tab==1?"Parcours les affiches et les résultats de tes anciens films.":tab==2?"Retrouve tes nominations et tes prix par année.":page_hint[PG_CAREER];
    if(tab==1) { cinema_history(x,y); return; }
    if(tab==2) { cinema_prizes(x,y); return; }
    panel(x, y, 400, 250, "COMPÉTENCES");
    barrow(x + 14, y + 44, 372, "Jeu d'acteur", g.act); barrow(x + 14, y + 72, 372, "Écriture", g.wri); barrow(x + 14, y + 100, 372, "Réalisation", g.dir);
    T(x + 14, y + 142, C_DIM, 12, 0, "Meilleur score en salles"); TR(x + 386, y + 142, C_TXT, 13, 1, "%d entrées", (int)g.best_entries);
    T(x + 14, y + 168, C_DIM, 12, 0, "Patrimoine net"); TR(x + 386, y + 168, C_TXT, 13, 1, "%s", eur(g.cash + g.co - g.loan));
    T(x + 14, y + 194, C_DIM, 12, 0, "Projets au compteur"); TR(x + 386, y + 194, C_TXT, 13, 1, "%d", film_count());
    T(x + 14, y + 220, C_YEL, 14, 1, "Score"); TR(x + 386, y + 216, C_YEL, 20, 1, "%d", (int)score());
    x+=416;
    panel(x, y, 400, 330, "RETRAITE & CARRIÈRE");
    T(x + 14, y + 45, C_TXT, 14, 1, "Âge de Ramzy : %d ans · limite : 100 ans", g.age);
    T(x + 14, y + 72, C_DIM, 13, 0, "Âge légal selon les réformes : %d ans", legal_retirement_age());
    wrap(x + 14, y + 107, 372, C_DIM, 13, 0, "La retraite est facultative. Une réforme sur le travail et les retraites peut avancer ou reculer le départ autorisé. Partir termine ta carrière et ta partie.", 19, 5);
    if (g.age >= legal_retirement_age()) {
        if (btn(x + 14, y + 237, 372, 38, "Prendre ma retraite (facultatif)", C_RED, 1)) confirm_retire_v9 = !confirm_retire_v9;
        if (confirm_retire_v9) {
            if (btn(x + 14, y + 280, 174, 32, "Confirmer", C_RED, 1)) { g.v9.retired_early = 1; g.over = 1; scr = SC_OVER; confirm_retire_v9 = 0; }
            if (btn(x + 200, y + 280, 186, 32, "Annuler", C_PAN2, 1)) confirm_retire_v9 = 0;
        }
    } else T(x + 14, y + 248, C_YEL, 13, 1, "Départ possible dans %d an(s).", legal_retirement_age() - g.age);
}

/* ---------- Modales ---------- */
static void modal_box(int w, int h, const char *title, int *ox, int *oy) {
    int x = (SW - w) / 2, y = (SH - h) / 2 - 8;
    d_dim(0, 0, SW, SH, 170);
    d_shadow(x, y, w, h, 12); d_rgrad(x, y, w, h, 12, 0x212A38u, 0x181F2Au); d_rframe(x, y, w, h, 12, 0x34425Au); d_rrect(x + 14, y, w - 28, 3, 1, C_ACC);
    T(x + 20, y + 16, C_TXT, 18, 1, "%s", title); d_rect(x + 20, y + 46, w - 40, 1, C_LINE);
    *ox = x; *oy = y;
}
static int close_x(int x, int y, int w) { return btn(x + w - 44, y + 10, 30, 28, "X", C_PAN2, 1) || k_esc; }

static void modal_report(void) {
    int cnt = 0, w = 780, h, x, y; for (int i = 0; i < nrep; i++) { cnt += 1 + (slen(rep[i]) > 100); }
    h = 250 + cnt * 24; if (h < 330) h = 330; if (h > 560) h = 560;
    { char tt[64]; if (rep_span == 7) scpy(tt, "Rapport de la semaine", 64); else sf(tt, 64, "Rapport de la période (%d jour%s)", rep_span, rep_span > 1 ? "s" : "");
      modal_box(w, h, tt, &x, &y); }
    T(x + w - 270, y + 20, C_DIM, 12, 0, "Semaine %d · %s", g.week, datestr(g.day));
    if (g.pres.active) {
        T(x + 20, y + 58, C_DIM, 12, 0, "Popularité"); T(x + 20, y + 76, C_TXT, 16, 1, "%s %%", dec(g.pres.pop, 1));
        T(x + 210, y + 58, C_DIM, 12, 0, "Chômage"); T(x + 210, y + 76, C_TXT, 16, 1, "%s %%", dec(g.pres.unemp, 1));
        T(x + 400, y + 58, C_DIM, 12, 0, "Déficit"); T(x + 400, y + 76, g.pres.deficit > 5 ? C_YEL : C_TXT, 16, 1, "%s %% PIB", dec(g.pres.deficit, 1));
        T(x + 590, y + 58, C_DIM, 12, 0, "Dette"); T(x + 590, y + 76, C_TXT, 16, 1, "%s %% PIB", dec(g.pres.debt / g.pres.gdp * 100.0f, 0));
    } else {
    T(x + 20, y + 58, C_DIM, 12, 0, rep_span == 7 ? "Entrées perso" : "Entrées perso (total)"); T(x + 20, y + 76, C_GRN, 16, 1, "%s", eur(g.w_in));
    T(x + 210, y + 58, C_DIM, 12, 0, rep_span == 7 ? "Dépenses" : "Dépenses (total)"); T(x + 210, y + 76, C_RED, 16, 1, "%s", eur(g.w_out));
    T(x + 400, y + 58, C_DIM, 12, 0, "Compte perso"); T(x + 400, y + 76, C_TXT, 16, 1, "%s", eur(g.cash));
    T(x + 590, y + 58, C_DIM, 12, 0, "Société"); T(x + 590, y + 76, C_TXT, 16, 1, "%s", eur(g.co)); }
    d_rect(x + 20, y + 108, w - 40, 1, C_LINE);
    int cy = y + 120, shown = 0; char b[160];
    if (!nrep) T(x + 20, cy, C_DIM, 14, 0, rep_span == 7 ? "Rien de particulier cette semaine." : "Rien de particulier sur la période.");
    for (int i = 0; i < nrep; i++) {
        col c = clean(rep[i], b, 160); if (!b[0]) continue;
        if (cy > y + h - 110) break;
        d_rect(x + 20, cy + 3, 3, 14, c);
        cy += wrap(x + 32, cy, w - 64, c, 13, 0, b, 18, 3) * 18 + 6; shown++;
    }
    if (shown < nrep) T(x + 20, y + h - 100, C_DIM, 12, 0, "… et %d autre(s) message(s).", nrep - shown);
    if (btn(x + w - 190, y + h - 56, 170, 38, "CONTINUER", C_GRN, 1) || k_enter || k_space || close_x(x, y, w)) { m_click = 0; close_report(); }
}
static void modal_skip(void) {
    int w = 640, h = 410, x, y;
    modal_box(w, h, "Passer le temps", &x, &y);
    if (k_left) skip_sel--; if (k_right) skip_sel++; if (k_down) skip_sel -= 7; if (k_up) skip_sel += 7;
    if (skip_sel < 1) skip_sel = 1; if (skip_sel > SKIP_MAX) skip_sel = SKIP_MAX;
    T(x + 20, y + 58, C_DIM, 13, 0, "Choisis combien de temps s'écoule, de 1 jour à 3 mois.");
    /* grand compteur */
    { int wk = skip_sel / 7, dd = skip_sel % 7; char sub[80];
      if (skip_sel < 7) scpy(sub, "moins d'une semaine : seul le calendrier avance", 80);
      else if (dd) sf(sub, 80, "soit %d semaine%s et %d jour%s", wk, wk > 1 ? "s" : "", dd, dd > 1 ? "s" : "");
      else sf(sub, 80, "soit %d semaine%s pile", wk, wk > 1 ? "s" : "");
      TC(x + w / 2, y + 88, C_YEL, 40, 1, "%d jour%s", skip_sel, skip_sel > 1 ? "s" : "");
      TC(x + w / 2, y + 136, C_DIM, 13, 0, "%s", sub);
      TC(x + w / 2, y + 158, C_TXT, 14, 1, "Retour le %s", datestr(g.day + skip_sel)); }
    /* −  curseur  + */
    int tx = x + 82, tw = w - 164, ty = y + 206;
    if (btn(x + 20, ty - 14, 44, 34, "-", C_PAN2, skip_sel > 1)) skip_sel--;
    if (btn(x + w - 64, ty - 14, 44, 34, "+", C_PAN2, skip_sel < SKIP_MAX)) skip_sel++;
    d_rrect(tx, ty - 2, tw, 6, 3, C_PAN2);
    { int fw = (skip_sel - 1) * tw / (SKIP_MAX - 1); d_rrect(tx, ty - 2, fw < 6 ? 6 : fw, 6, 3, C_ACC);
      for (int d = 7; d <= SKIP_MAX; d += 7) d_rect(tx + (d - 1) * tw / (SKIP_MAX - 1), ty - 8, 1, 18, C_LINE);
      d_oval(tx + fw - 8, ty - 8, 16, 16, C_YEL); }
    if (clicked(tx - 8, ty - 14, tw + 16, 34, "skipbar")) { int v = 1 + ((mx - tx) * (SKIP_MAX - 1) + tw / 2) / tw; skip_sel = v < 1 ? 1 : v > SKIP_MAX ? SKIP_MAX : v; }
    T(tx-4,ty+22,C_DIM,11,0,"1 j"); TC(tx+tw/3,ty+22,C_DIM,11,0,"1 mois");
    TC(tx+2*tw/3,ty+22,C_DIM,11,0,"2 mois"); TR(tx+tw+4,ty+22,C_DIM,11,0,"3 mois");
    { static const int PV[6]={1,7,14,30,60,90};
      static const char *PL[6]={"1 jour","1 semaine","2 semaines","1 mois","2 mois","3 mois"};
      for (int i = 0; i < 6; i++) if (btn(x + 20 + i * 98, y + 262, 90, 32, PL[i], PV[i] == skip_sel ? C_ACC : C_PAN2, 1)) skip_sel = PV[i]; }
    wrap(x + 20, y + 304, w - 40, C_DIM, 12, 0, "Chaque tranche de 7 jours compte comme une semaine de jeu (frais, projets, santé, offres…). Le skip s'arrête tout seul si un événement important t'attend (élections, crise…).", 16, 3);
    if (btn(x + 20, y + h - 56, 140, 38, "Annuler", C_PAN2, 1) || close_x(x, y, w)) { m_click = 0; modal = MD_NONE; return; }
    { char lb[40]; sf(lb, 40, "PASSER %d JOUR%s", skip_sel, skip_sel > 1 ? "S" : "");
      if (btn(x + w - 230, y + h - 56, 210, 38, lb, C_GRN, 1) || k_enter) { m_click = 0; modal = MD_NONE; do_skip(skip_sel); } }
}
static void modal_event(void) {
    int x, y, w = 640, h = 330; char evt[64]; scpy(evt, EV_T[ev_id], 64);
    if (ev_id == 10 && duo_active()) sf(evt, 64, "%s t'appelle", P(g.biz.partner)->name);
    modal_box(w, h, evt, &x, &y);
    wrap(x + 20, y + 64, w - 40, C_DIM, 14, 0, EV_D[ev_id], 21, 3);
    if (ev_stage == 0) {
        if (btn(x + 20, y + 140, w - 40, 44, EV_A[ev_id], C_ACC, 1)) ev_choose(1);
        if (btn(x + 20, y + 196, w - 40, 44, EV_B[ev_id], C_PAN2, 1)) ev_choose(2);
    } else {
        if (ev_res[0]) wrap(x + 20, y + 150, w - 40, C_GRN, 15, 1, ev_res, 22, 3);
        if (btn(x + w - 170, y + h - 56, 150, 38, "OK", C_GRN, 1) || k_enter || k_space || k_esc) { m_click = 0; modal = MD_NONE; }
    }
}
static char offer_title[48];static int rename_offer;
static void modal_offer(void) {
    Offer *o = &g.of[sel_i]; i64 cachet=o->cachet;
    if (!o->used) { modal = MD_NONE; return; }
    int x, y, w = 720, h = 470; modal_box(w, h, o->title, &x, &y);
    T(x + 20, y + 58, C_DIM, 13, 0, "%s · de la part de %s", TN[o->type], o->partner);
    if (o->type <= T_COURT) T(x + 20, y + 80, C_DIM, 13, 0, "Genre : %s · budget estimé %s", GN[o->genre], eur(o->budget));
    T(x + 20, y + 116, C_DIM, 12, 0, "Cachet brut"); T(x + 20, y + 134, C_GRN, 26, 1, "%s", eur(cachet)); T(x + 20, y + 168, C_DIM, 12, 0, "net estimé après agent + impôts : %s", eur(estimated_net(cachet)));
    if (o->read) { barrow(x + 380, y + 120, 320, "Scénario", (float)o->script); barrow(x + 380, y + 146, 320, "Réalisation", (float)o->dirSkill); barrow(x + 380, y + 172, 320, "Casting", (float)o->castpow); }
    else T(x + 380, y + 130, C_DIM, 13, 0, "Scénario non lu — qualité inconnue.");
    if (o->dirIdx >= 0) T(x + 20, y + 200, C_TXT, 13, 1, "Réalisateur : %s", P(o->dirIdx)->name);
    if (o->duo) T(x + 20, y + 222, C_MAG, 13, 1, "Duo %s : bonus de qualité et de notoriété", duo_label());
    T(x + 20, y + 250, o->expire <= 1 ? C_RED : C_YEL, 13, 1, "Expire dans %d semaine(s).", o->expire);
    if (btn(x + 20, y + 300, 200, 40, "Lire le scénario", C_PAN2, !o->read)) o->read = 1;
    if (btn(x + 232, y + 300, 220, 40, "Négocier le cachet", C_PAN2, 1)) {
        int p = 45 + (int)(g.fame * 0.2f + g.prestige * 0.1f) - (g.cinema.negotiated[sel_i] ? 60 : 0);
        if (chance(p)) { o->cachet=cachet=cachet*115/100; g.cinema.negotiated[sel_i]=1; say(C_GRN, "Ils acceptent : cachet porté à %s.", eur(cachet)); }
        else if (chance(30)) { say(C_RED, "Ils retirent leur offre !"); o->used = 0; modal = MD_NONE; return; }
        else say(C_YEL, "Ils maintiennent leur offre initiale.");
    }
    if (btn(x + 464, y + 300, 236, 40, "Refuser", C_RED, 1)) { o->used = 0; modal = MD_NONE; say(C_DIM, "Proposition refusée."); return; }
    if(rename_offer){field(x+20,y+352,670,offer_title,sizeof offer_title,"Nouveau titre");}
    if(btn(x+362,y+h-62,330,42,rename_offer?"Garder le titre initial":"Condition : changer le titre",C_PAN2,1)){rename_offer=!rename_offer;offer_title[0]=0;}
    if (btn(x + 20, y + h - 62, 330, 42, "ACCEPTER LE CONTRAT", C_GRN, !rename_offer || (offer_title[0] && !seq(offer_title,o->title)))) {
        if (nproj() >= MAXP || free_slot_p() < 0) say(C_RED, "Trop de projets en cours.");
        else { if(rename_offer)scpy(o->title,offer_title,48);if(accept_offer(o,cachet)<0){modal=MD_NONE;say(C_RED,"Penguilly Tanguy David a refusé le contrat : ton agenda est surchargé.");return;} snd(SN_SIGN,5); modal = MD_NONE; page = PG_PROJ; say(C_GRN, "Contrat signé ! Consulte l'Agenda pour surveiller ta charge de travail."); return; }
    }
    if (close_x(x, y, w)) modal = MD_NONE;
}
static void modal_project(void) {
    Project *p = &g.pr[sel_i];
    if (!p->used) { modal = MD_NONE; return; }
    int x, y, w = 780, h = 560; modal_box(w, h, p->title, &x, &y);
    T(x + 20, y + 58, C_DIM, 13, 0, "%s · %s · partenaire : %s", TN[p->type], p->hired ? "engagé" : "produit par ta société", p->partner[0] ? p->partner : "—");
    if (p->type <= T_SPECT || p->type == T_WEB) T(x + 20, y + 78, C_DIM, 13, 0, "Genre : %s", GN[p->genre]);
    gantt(x + 20, y + 108, w - 40, 22, p); T(x + 20, y + 138, PCOL[p->phase], 14, 1, "%s (%d/%d sem.)", phname(p), p->wk, p->dur[p->phase]);
    TR(x + w - 20, y + 138, C_TXT, 14, 1, "%d %% accompli", proj_pct(p));
    barrow(x + 20, y + 176, 340, "Scénario", (float)p->script); barrow(x + 20, y + 202, 340, "Réalisation", (float)p->dirSkill); barrow(x + 20, y + 228, 340, "Casting", (float)p->castpow);
    if (p->duo) T(x + 20, y + 256, C_MAG, 13, 1, "Duo %s ✔ (bonus de qualité +%d)", duo_label(), p->duo == 1 ? 6 : p->duo);
    if (p->hired) { T(x + 410, y + 176, C_DIM, 12, 0, "Cachet brut"); T(x + 410, y + 194, C_GRN, 20, 1, "%s", eur(p->cachet)); T(x + 410, y + 224, C_DIM, 12, 0, "net estimé : %s", eur(estimated_net(p->cachet))); }
    else {
        T(x + 410, y + 176, C_DIM, 12, 0, "Budget"); T(x + 410, y + 194, C_TXT, 16, 1, "%s", eur(p->budget));
        T(x + 410, y + 222, C_DIM, 12, 0, "Dépensé"); T(x + 410, y + 240, C_TXT, 14, 1, "%s", eur(p->spent));
        T(x + 590, y + 222, C_DIM, 12, 0, "Financement"); T(x + 590, y + 240, p->financed ? C_GRN : C_YEL, 14, 1, "%s", p->financed ? eur(p->financing) : "à boucler");
    }
    if (p->quality) T(x + 20, y + 290, C_CYN, 13, 1, "Qualité finale : %d · entrées/vues : %d k · recettes : %s", p->quality, (int)(p->entries_cum / 1000), eur(p->revenue));
    if (p->neglect) T(x + 20, y + 314, C_YEL, 13, 1, "Négligence accumulée : %d (pénalise la qualité)", p->neglect);
    if (!p->hired && p->type == T_FILM && p->phase <= P_PROMO) {
        T(x + 20, y + 350, C_TXT, 14, 1, "Investir en promotion (actuel : +%s)", eur(p->pa_extra));
        static const int PR[3] = {50, 100, 250};
        for (int i = 0; i < 3; i++) {
            char l[30]; sf(l, 30, "+ %d k€", PR[i]);
            if (btn(x + 20 + i * 130, y + 378, 120, 34, l, C_PAN2, 1)) {
                if ((i64)PR[i] * 1000 <= g.co) { pay_c(-(i64)PR[i] * 1000, "Promotion supplémentaire"); p->pa_extra += (i64)PR[i] * 1000; say(C_GRN, "Budget promo augmenté."); }
                else say(C_RED, "Trésorerie société insuffisante.");
            }
        }
    }
    if(p->type==T_FILM || p->type==T_COURT) {
        Filmo f={0}; scpy(f.t,p->title,sizeof f.t);
        film_poster(x+w-250,y+274,&f,0);
    }
    if (!confirm_ab) { if (btn(x + 20, y + h - 58, 220, 38, "Abandonner le projet", C_RED, 1)) confirm_ab = 1; }
    else {
        T(x + 20, y + h - 82, C_RED, 13, 1, "Abandonner « %s » ? Cela coûte en prestige et en bonheur.", p->title);
        if (btn(x + 20, y + h - 58, 200, 38, "Oui, abandonner", C_RED, 1)) { nrep = 0; abandon(p, "abandonné par toi"); char b[160]; clean(rep[0], b, 160); say(C_YEL, "%s", b); modal = MD_NONE; return; }
        if (btn(x + 232, y + h - 58, 140, 38, "Non", C_PAN2, 1)) confirm_ab = 0;
    }
    if (btn(x + w - 170, y + h - 58, 150, 38, "Fermer", C_PAN2, 1) || close_x(x, y, w)) modal = MD_NONE;
}

#define WZ_ROWS 7
static int wz_pool(int *out) { int n = 0; out[n++]=0; for (int j = 0; j < NROS; j++) if (g.biz.ros[j].used) out[n++] = NC + j; return n; }
static i64 cast_fee(int i, float mult) { return (i64)((float)P(i)->fee * 1000.0f * mult * wz_scale() * (i >= NC ? 0.6f : 1.0f)); }
static void wz_pager(int x, int y, int w, int h, int n) {
    int pages = (n + WZ_ROWS - 1) / WZ_ROWS; if (pages < 1) pages = 1; if (wz.pg >= pages) wz.pg = pages - 1;
    if (pages <= 1) return;
    if (btn(x + 180, y + h - 54, 120, 34, "« Précédent", C_PAN2, wz.pg > 0)) wz.pg--;
    if (btn(x + 310, y + h - 54, 120, 34, "Suivant »", C_PAN2, wz.pg < pages - 1)) wz.pg++;
    T(x + 444, y + h - 45, C_DIM, 12, 0, "Page %d / %d · %d talents", wz.pg + 1, pages, n);
}
static int wrow(int x, int y, int w, int h, const char *a, const char *b, const char *r) {
    int c = rowhit(x, y, w, h, a);
    T(x + 12, y + 4, C_TXT, 14, 1, "%s", a); if (b && b[0]) TF(x + 12, y + 22, w - 180, C_DIM, 12, 0, "%s", b); if (r && r[0]) TR(x + w - 12, y + 10, C_GRN, 13, 1, "%s", r);
    d_rect(x + 6, y + h - 1, w - 12, 1, C_LINE); return c;
}
static void modal_wizard(void) {
    int x, y, w = 800, h = 580; modal_box(w, h, "Nouveau projet", &x, &y);
    Project *p = &wz.p; char b1[120], b3[40]; int bx = x + 20, by = y + 62, bw = w - 40;
    static const char *STN[9] = {"Type", "Genre", "Ton rôle", "Budget", "Écriture", "Réalisateur", "Casting", "Titre", "Récapitulatif"};
    T(x + w - 260, y + 20, C_DIM, 12, 1, "ÉTAPE : %s", STN[wz.step]);
    if (wz.msg[0]) T(bx, y + h - 92, wz.msgc, 13, 1, "%s", wz.msg);
    switch (wz.step) {
    case W_TYPE:
        for (int i = 0; i < 5; i++) { int t = WTYPES[i], tot = 0; for (int k = 0; k < 6; k++) tot += TDF[t].dur[k];
            sf(b1, 120, "budget %s à %s · durée totale ~ %d semaines", eur(TDF[t].bmin), eur(TDF[t].bmax), tot);
            if (wrow(bx, by + i * 54, bw, 50, TN[t], b1, "")) { p->type = t; for (int k = 0; k < 6; k++) p->dur[k] = TDF[t].dur[k];
                if (t == T_SPECT) { p->acts = 1; p->directs = 0; wz.step = W_BUDGET; } else if (t == T_WEB) wz.step = W_ROLE; else wz.step = W_GENRE; wz.msg[0] = 0; } }
        break;
    case W_GENRE:
        for (int i = 0; i < 5; i++) { sf(b1, 120, "rendement x%d,%d", (int)(GENRE_M[i]), (int)(GENRE_M[i] * 100) % 100); if (wrow(bx, by + i * 54, bw, 50, GN[i], "", "")) { p->genre = i; wz.step = W_ROLE; } }
        break;
    case W_ROLE: {
        static const char *RN[4] = {"Acteur + producteur", "Producteur seul (tu ne joues pas)", "Acteur + réalisateur + producteur", "Réalisateur + producteur"};
        static const char *RD[4] = {"Charge de travail modérée", "Charge légère, qualité dépendante de ton équipe", "Charge très lourde, tu maîtrises tout", "Tu dirigeras sans jouer"};
        for (int i = 0; i < 4; i++) if (wrow(bx, by + i * 54, bw, 50, RN[i], RD[i], "")) { p->acts = (i == 0 || i == 2); p->directs = (i == 2 || i == 3); wz.step = W_BUDGET; }
        break; }
    case W_BUDGET:
        for (int i = 0; i < 5; i++) { i64 bud = TDF[p->type].bmin + (TDF[p->type].bmax - TDF[p->type].bmin) * i / 4; if (wrow(bx, by + i * 54, bw, 50, eur(bud), i == 0 ? "économique" : i == 4 ? "ambitieux" : "", "")) { p->budget = bud; wz.step = W_WRITE; } }
        break;
    case W_WRITE: {
        static const int PC[3] = {3, 5, 8}, SC[3] = {42, 58, 70}; static const char *WN[3] = {"Basique", "Professionnelle", "Scénaristes confirmés"};
        for (int i = 0; i < 3; i++) { sf(b1, 120, "%d %% du budget · scénario ~%d", PC[i], SC[i]); if (wrow(bx, by + i * 54, bw, 50, WN[i], b1, "")) {
            p->devpct = PC[i]; p->script = SC[i] + (int)((g.wri - 50) * 0.15f); p->dirIdx = -1; p->dirSkill = p->directs ? (int)g.dir : 45;
            if (!p->directs && p->type != T_SPECT) wz.step = W_DIR; else wz_to_cast(); wz.msg[0] = 0; } }
        T(bx, by + 170, C_DIM, 12, 0, "Tu pourras l'améliorer avec l'activité « Écriture » dans l'Agenda.");
        break; }
    case W_DIR: {
        int pool[NC + NROS], n = wz_pool(pool);
        if (wrow(bx, by, bw, 30, "Réalisateur inconnu", "", "réal. ~45")) { wz_to_cast(); wz.msg[0] = 0; }
        for (int r = 0; r < WZ_ROWS; r++) {
            int k = wz.pg * WZ_ROWS + r; if (k >= n) break; int i = pool[k]; Person *q = P(i);
            sf(b1, 120, "%sréal. %d · relation %d", i >= NC ? "Mon écurie · " : "", q->dir, *RELP(i));
            if (wrow(bx, by + 34 + r * 38, bw, 36, q->name, b1, "")) {
                if (accepts(i, p->budget)) { p->dirIdx = i; p->dirSkill = q->dir; wz.cost += cast_fee(i, 0.5f); say(C_GRN, "%s accepte de réaliser !", q->name); wz.msg[0] = 0; wz_to_cast(); break; }
                sf(wz.msg, 120, "%s décline (agenda, projet ou relation insuffisante).", q->name); wz.msgc = C_YEL; relup_(i, -1);
            }
        }
        wz_pager(x, y, w, h, n);
        break; }
    case W_CAST: {
        int pool[NC + NROS], n = wz_pool(pool);
        T(bx, by - 2, C_DIM, 13, 0, "Invite jusqu'à 2 têtes d'affiche (%d/2). Les talents de ton écurie sont toujours partants (cachets -40 %%).", wz.nc);
        for (int r = 0; r < WZ_ROWS; r++) {
            int k = wz.pg * WZ_ROWS + r; if (k >= n) break; int i = pool[k]; Person *q = P(i);
            int in = (p->cast[0] == i || p->cast[1] == i || p->dirIdx == i);
            sf(b1, 120, "%snotoriété %d · jeu %d · relation %d", i >= NC ? "Mon écurie · " : "", q->star, q->act, *RELP(i)); sf(b3, 40, "~%s", eur(cast_fee(i, 1.0f)));
            if (wrow(bx, by + 20 + r * 38, bw, 36, q->name, in ? (p->dirIdx == i ? "déjà réalisateur" : "dans le casting") : b1, in ? "" : b3) && !in) {
                if (accepts(i, p->budget)) { p->cast[wz.nc++] = i; wz.sum += q->star; wz.cost += cast_fee(i, 1.0f); sf(wz.msg, 120, "%s rejoint le casting !", q->name); wz.msgc = C_GRN; if (wz.nc >= 2) { wz_finish_cast(); } break; }
                else { sf(wz.msg, 120, "%s décline.", q->name); wz.msgc = C_YEL; relup_(i, -1); }
            }
        }
        wz_pager(x, y, w, h, n);
        if (btn(x + w - 190, y + h - 56, 170, 38, "TERMINÉ", C_ACC, 1)) { wz_finish_cast(); wz.msg[0] = 0; }
        break; }
    case W_TITLE:
        T(bx, by + 10, C_TXT, 15, 1, "Titre du projet"); T(bx, by + 32, C_DIM, 12, 0, "Entrée = titre au hasard");
        field(bx, by + 62, bw, wz.ttl, 48, "Titre…");
        if (btn(x + w - 190, y + h - 56, 170, 38, "CONTINUER", C_ACC, 1) || k_enter) { if (!wz.ttl[0]) scpy(wz.ttl, film_title(), 48); wz.step = W_RECAP; wz.msg[0] = 0; }
        break;
    case W_RECAP:
        T(bx, by, C_TXT, 20, 1, "%s", wz.ttl); T(bx, by + 30, C_DIM, 13, 0, "%s", TN[p->type]);
        T(bx, by + 62, C_DIM, 12, 0, "Budget"); T(bx, by + 80, C_TXT, 15, 1, "%s", eur(p->budget)); T(bx + 200, by + 62, C_DIM, 12, 0, "Écriture"); T(bx + 200, by + 80, C_TXT, 15, 1, "%d %% du budget", p->devpct);
        barrow(bx, by + 124, 360, "Scénario", (float)p->script); barrow(bx, by + 152, 360, "Réalisation", (float)p->dirSkill); barrow(bx, by + 180, 360, "Casting", (float)p->castpow);
        if (p->duo) T(bx, by + 214, C_MAG, 13, 1, "Duo %s : bonus de qualité et de notoriété.", duo_label());
        if (p->overcast) T(bx, by + 238, C_YEL, 13, 1, "⚠ Les cachets pèsent plus de 45 %% du budget : qualité -8.");
        wrap(bx, by + 268, bw, C_DIM, 13, 0, "Les phases d'écriture et de préparation sont payées avec ta trésorerie ; le financement (distributeur, TV, CNC, crédit d'impôt) est négocié en fin de préparation et peut échouer.", 19, 3);
        if (p->type == T_SPECT) T(bx, by + 330, C_DIM, 13, 0, "Le spectacle se finance par la billetterie pendant la tournée.");
        if (btn(x + w - 250, y + h - 56, 230, 38, "LANCER LE PROJET", C_GRN, 1) || k_enter) { m_click = 0; wz_launch(); return; }
        break;
    }
    if (wz.step < W_TITLE || wz.step == W_RECAP) { /* rien */ }
    if (btn(x + 20, y + h - 56, 140, 38, "Annuler", C_PAN2, 1) || close_x(x, y, w)) { modal = MD_NONE; }
}

#include "gui_pol.inc"
#include "debate.inc"       /* débat télévisé : chatbot adversaire + moteur de combat verbal */
#include "gui_debate.inc"   /* débat télévisé : écran (barres de PV façon Mortal Kombat) */
#include "gui_primary.inc"
#include "gui_pres.inc"
#include "gui_battle.inc"
#include "gui_manor.inc"
static int minigame_tick(void) { if(modal==MD_MANOR || (modal==MD_PRIMARY && g.season.primary_debate==1)) return 1;
    return modal == MD_BATTLE ? br_timer() : love_timer(); }
#include "gui_biz.inc"
#include "gui_love.inc"
#include "gui_med.inc"
#include "gui_phone.inc"
#include "gui_gerard.inc"
#include "gui_quests.inc"

/* ---------- Fin de partie ---------- */
static void draw_over(void) {
    filmstrip(0); filmstrip(SH - 34);
    TC(SW / 2, 70, C_YEL, 44, 1, "FIN DE CARRIÈRE");
    TC(SW / 2, 140, g.over == 1 ? C_TXT : C_RED, 18, 1, g.over == 1 ? "Fin de carrière : retraite volontaire ou limite de 100 ans." : g.over == 4 ? "Apocalypse zombie : le virus du labo a contaminé le monde entier." : g.over == 2 ? "Ta santé s'est effondrée." : "Faillite personnelle : tes dettes ont eu raison de toi.");
    panel(SW / 2 - 280, 200, 560, 292, 0);
    T(SW / 2 - 250, 224, C_DIM, 13, 0, "Patrimoine net"); TR(SW / 2 + 250, 224, C_TXT, 15, 1, "%s", eur(g.cash + g.co - g.loan));
    T(SW / 2 - 250, 254, C_DIM, 13, 0, "Films / projets réalisés"); TR(SW / 2 + 250, 254, C_TXT, 15, 1, "%d", film_count());
    T(SW / 2 - 250, 284, C_DIM, 13, 0, "Notoriété"); TR(SW / 2 + 250, 284, C_TXT, 15, 1, "%d", (int)g.fame);
    T(SW / 2 - 250, 314, C_DIM, 13, 0, "Prestige"); TR(SW / 2 + 250, 314, C_TXT, 15, 1, "%d", (int)g.prestige);
    T(SW / 2 - 250, 344, C_DIM, 13, 0, "Famille"); TR(SW / 2 + 250, 344, C_TXT, 15, 1, "%d", (int)g.family);
    { int w = 0; for (int i = 0; i < g.pol.hist_n; i++) w += g.pol.hist_res[i] == RS_WON; T(SW / 2 - 250, 374, C_DIM, 13, 0, "Mandats présidentiels remportés"); TR(SW / 2 + 250, 374, C_TXT, 15, 1, "%d", w); }
    d_rect(SW / 2 - 250, 414, 500, 1, C_LINE);
    T(SW / 2 - 250, 432, C_YEL, 18, 1, "Score final"); TR(SW / 2 + 250, 428, C_YEL, 30, 1, "%d", (int)score());
    if (btn(SW / 2 - 130, 520, 260, 48, "RETOUR AU MENU", C_ACC, 1) || k_enter) { scr = SC_TITLE; title_step = 0; has_save = load_save(); }
    TC(SW / 2, 590, C_DIM, 13, 0, "Merci d'avoir joué !");
}

/* ---------- Trame principale ---------- */
#include "gui_sudoku.inc"
static void draw_game(void) {
    /* Arène animée : ne pas redessiner l'UI présidentielle derrière le mini-jeu à 120 FPS. */
    if(g.season.invitation && modal==MD_NONE)modal=MD_INVITE;
    if(g.season.manor_pending && modal==MD_NONE){modal=MD_MANOR;au_manor=1;}
    if(modal==MD_MANOR){manor_view();return;}
    if (modal == MD_BATTLE) { modal_battle(); return; }
    ui_block = modal != MD_NONE;
    { static int lastp; int role=g.pres.active?3:g.season.office;if(lastp!=role){lastp=role;page=role?PG_PRES:PG_HOME; pres_nav_mode = 2; pres_tab = g.pres.active?PP_HOME:PP_REF; } }
    if (page == PG_POL || page == PG_LOVE || page == PG_MED || page == PG_GERARD) bonus_open = 1;
    if (g.med.pending && modal == MD_NONE && scr == SC_GAME) modal = MD_VIRUS;
    if (k_phone && modal == MD_NONE) { modal = MD_PHONE; PHN.unread = 0; ph_off = 0; k_phone = 0; }
    if(modal!=MD_OFFER)rename_offer=0;
    topbar(); sidebar(); tutorial_hint=page_hint[page]; statusbar();
    switch (page) {
    case PG_PRES: if(g.pres.active)pres_page();else if(g.season.office)political_office(CX,CY,pres_tab==PP_GOV);else page_home(); break;
    case PG_QUEST: page_quests(); break;
    case PG_SUDOKU: page_sudoku();break;
    case PG_POL: pol_page(); break;
    case PG_LOVE: page_love(); break;
    case PG_MED: page_med(); break;
    case PG_GERARD: page_gerard(); break;
    case PG_HOME: page_home(); break; case PG_PROJ: page_projects(); break; case PG_OFFERS: page_offers(); break;
    case PG_COMP: page_company(); break; case PG_FIN: page_finance(); break; case PG_FAM: page_family(); break;
    case PG_HEALTH: page_health(); break; case PG_NET: page_network(); break; case PG_ACAD: page_academy(); break; case PG_AGENDA: page_agenda(); break; default: page_career(); break;
    }
    if(g.season.tutorial_active && modal==MD_NONE && tutorial_hint && tutorial_count<96){
        int seen=0;
        for(int i=0;i<tutorial_count;i++)if(seq(tutorial_seen[i],tutorial_hint)){seen=1;break;}
        if(!seen){
            tutorial_message=tutorial_seen[tutorial_count++]=tutorial_hint;
            modal=MD_TUTORIAL;m_click=0;k_enter=k_esc=0;
        }
    }
    ui_block = 0;
    switch (modal) {
    case MD_TUTORIAL:{
        int x,y;modal_box(620,220,"Tutoriel",&x,&y);
        tbuf_next=0;
        wrap(x+24,y+66,572,C_TXT,17,0,tutorial_message,25,3);
        if(btn(x+24,y+158,210,40,"Passer le tutoriel",C_PAN2,1)){
            g.season.tutorial_active=0;save_game();modal=MD_NONE;
        }
        if(btn(x+442,y+158,154,40,"Compris",C_ACC,1)||k_enter||k_esc)modal=MD_NONE;
        break;
    }
    case MD_PRIMARY: primary_screen();break;
    case MD_INVITE:{
        int x,y,pm=g.season.invitation==1;modal_box(620,230,"Appel de la présidence",&x,&y);
        T(x+22,y+68,C_TXT,16,1,pm?"Acceptez-vous de devenir Premier ministre ?":"Acceptez-vous le ministère suivant ?");
        T(x+22,y+102,C_DIM,14,0,"%s",pm?g.season.incumbent_name:MN[g.season.portfolio]);
        if(btn(x+22,y+166,265,38,"Accepter",C_GRN,1)){answer_invitation(1);modal=MD_NONE;}
        else if(btn(x+318,y+166,280,38,"Refuser",C_RED,1)){answer_invitation(0);modal=g.season.invitation?MD_INVITE:MD_NONE;}
        break;
    }
    case MD_REPORT: modal_report(); break; case MD_EVENT: modal_event(); break; case MD_OFFER: modal_offer(); break;
    case MD_PROJ: modal_project(); break; case MD_WIZ: modal_wizard(); break;
    case MD_ELEC: modal_elec(); break; case MD_LEG: modal_leg(); break; case MD_PEV: modal_pev(); break; case MD_REFORM: modal_reform(); break; case MD_DUO: modal_duo(); break; case MD_SKIP: modal_skip(); break; case MD_VIRUS: modal_virus(); break; case MD_PHONE: modal_phone(); break; case MD_DEBATE: modal_debate(); break; case MD_BATTLE: modal_battle(); break; default: break;
    }
}
static void ui_backdrop(void) {
    d_rgrad(0,0,SW,SH,0,0x202E47u,0x111929u);
}
static void ui_frame(void) {
    tbuf_next = 0;
    if ((modal!=MD_BATTLE && modal!=MD_MANOR) || scr!=SC_GAME) d_scene(ui_backdrop);
    if (scr == SC_TITLE) draw_title(); else if (scr == SC_OVER) draw_over(); else draw_game();
    if (scr != SC_GAME) audio_btns(14, 42);
    {   /* sons d'ambiance déclenchés par les changements d'état */
        static int l_scr = -1, l_modal, l_page;
        if (scr != l_scr) { if (scr == SC_OVER) snd(SN_OVER, 7); else if (scr == SC_GAME && l_scr == SC_TITLE) snd(SN_FANFARE, 6); l_scr = scr; }
        if (modal != l_modal) {
            if (modal == MD_EVENT || modal == MD_PEV) snd(SN_EVENT, 5);
            else if (modal == MD_VIRUS) snd(SN_ALARM, 6);
            else if (modal == MD_ELEC || modal == MD_LEG) snd(SN_FANFARE, 5);
            else if (modal != MD_NONE) snd(SN_POP, 2);
            l_modal = modal;
        }
        if (page != l_page) { if (modal == MD_NONE) snd(SN_TAB, 2); l_page = page; }
        snd_flush();
    }
    tbuf = tbuf_next; tcap = tcap_next; m_click = 0; m_press = 0; m_rel = 0; m_rclick = 0; k_enter = k_esc = k_space = k_left = k_right = k_up = k_down = k_phone = 0;
}
static void ui_init(void) {
    rnd_seed(p_seed());
    has_save = load_save();
}
static void ui_char(unsigned cp) {
    if (!tbuf || cp < 32 || cp == 127) return;
    int n = slen(tbuf);
    if (cp < 0x80) { if (n < tcap - 1) { tbuf[n] = (char)cp; tbuf[n + 1] = 0; } }
    else if (cp < 0x800) { if (n < tcap - 2) { tbuf[n] = (char)(0xC0 | (cp >> 6)); tbuf[n + 1] = (char)(0x80 | (cp & 63)); tbuf[n + 2] = 0; } }
    else if (cp < 0x10000) { if (n < tcap - 3) { tbuf[n] = (char)(0xE0 | (cp >> 12)); tbuf[n + 1] = (char)(0x80 | ((cp >> 6) & 63)); tbuf[n + 2] = (char)(0x80 | (cp & 63)); tbuf[n + 3] = 0; } }
}
static void ui_key(int k) {
    if(modal==MD_MANOR && au_manor==3)return;
    if (k == 8 && tbuf) { int n = slen(tbuf); if (n > 0) { n--; while (n > 0 && ((unsigned char)tbuf[n] & 0xC0) == 0x80) n--; tbuf[n] = 0; } }
    else if (k == 37) k_left = 1; else if (k == 39) k_right = 1; else if (k == 38) k_up = 1; else if (k == 40) k_down = 1;
    else if (k == 80 && !tbuf) k_phone = 1; else if (k == 77 && !tbuf) au_toggle_music(); else if (k == 78 && !tbuf) au_toggle_sfx();
    else if (k == 13) k_enter = 1; else if (k == 27) k_esc = 1; else if (k == 32 && !tbuf) k_space = 1;
}

#ifndef _WIN32
#include "gui_test_main.inc"
#endif
