static int pres_extra_start(int i) { return pres_reform(NDOM+i,0,0); }
static void pres_extra_week(void) {
    for (int i = 0; i < NXREF; i++) if (LAW_STATE(i) == 1) {
        if (LAW_WEEKS(i) > 0) --LAW_WEEKS(i);
        if (!LAW_WEEKS(i)) {
            int d = XREF[i].domain;
            LAW_STATE(i) = 2;
            g.pres.ixb[DSEC[d]] += XREF[i].benefit * (0.8f-0.12f*LAW_POLICY(i));
            g.pres.refcost += (float)(XREF[i].cost-LAW_POLICY(i));
            for(int b=0;b<NBLOC;b++) g.pres.rbonus[b]+=1.2f-0.6f*abs_i(BID[b][d]-LAW_POLICY(i));
            g.pres.gperm += XREF[i].benefit * 0.008f;
            g.pres.kept++;  /* promesse additionnelle mise en œuvre */
            msg(GRN "Réforme complémentaire en vigueur : %s." RST, XREF[i].name);
        }
    }
}
