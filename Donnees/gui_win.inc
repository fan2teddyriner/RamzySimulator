/* gui_win.inc - backend Windows HD : GDI (texte ClearType) + GDI+ (formes anti-crénelées), sans CRT.
 * DLL utilisées : kernel32, user32, gdi32, gdiplus (voir le dossier build).
 * L'interface est dessinée dans un repère logique SW x SH (1200 x 700) puis mise à l'échelle sur la
 * résolution RÉELLE de la fenêtre (1080p, 1440p, 4K...) : textes et formes sont rendus nativement,
 * jamais étirés. F11 / Alt+Entrée : plein écran. Si GDI+ est indisponible, repli sur GDI pur. */

typedef unsigned long long UPTR;
typedef long long SPTR;
typedef unsigned short W16;
typedef struct { int left, top, right, bottom; } RECT_;
typedef struct { int cx, cy; } SIZE_;
typedef struct { unsigned cbSize, style; SPTR (*proc)(void *, unsigned, UPTR, SPTR); int cbCls, cbWnd; void *inst, *icon, *cursor, *brush; const W16 *menu, *cls; void *iconSm; } WNDCLASSEXW_;
typedef struct { void *hwnd; unsigned message; UPTR wp; SPTR lp; unsigned time; int px, py; unsigned priv; } MSG_;
typedef struct { void *hdc; int erase; RECT_ rc; int restore, inc; unsigned char rsv[32]; } PAINT_;
typedef struct { unsigned cbSize; RECT_ mon, work; unsigned flags; } MONINFO_;

DLL void *GetModuleHandleW(const W16 *);
DLL int MultiByteToWideChar(unsigned, unsigned, const char *, int, W16 *, int);
DLL unsigned short RegisterClassExW(const WNDCLASSEXW_ *);
DLL void *CreateWindowExW(unsigned, const W16 *, const W16 *, unsigned, int, int, int, int, void *, void *, void *, void *);
DLL int GetMessageW(MSG_ *, void *, unsigned, unsigned);
DLL int PeekMessageW(MSG_ *, void *, unsigned, unsigned, unsigned);
DLL int TranslateMessage(const MSG_ *);
DLL SPTR DispatchMessageW(const MSG_ *);
DLL SPTR DefWindowProcW(void *, unsigned, UPTR, SPTR);
DLL void PostQuitMessage(int);
DLL void *BeginPaint(void *, PAINT_ *);
DLL int EndPaint(void *, const PAINT_ *);
DLL int InvalidateRect(void *, const RECT_ *, int);
DLL int UpdateWindow(void *);
DLL UPTR SetTimer(void *, UPTR, unsigned, void *);
DLL int QueryPerformanceCounter(long long *);
DLL int QueryPerformanceFrequency(long long *);
DLL void Sleep(unsigned);
DLL void *LoadCursorW(void *, const W16 *);
DLL int GetSystemMetrics(int);
DLL int FillRect(void *, const RECT_ *, void *);
DLL int SetProcessDPIAware(void);
DLL int ShowWindow(void *, int);
DLL int GetClientRect(void *, RECT_ *);
DLL int GetWindowRect(void *, RECT_ *);
DLL SPTR GetWindowLongPtrW(void *, int);
DLL SPTR SetWindowLongPtrW(void *, int, SPTR);
DLL int SetWindowPos(void *, void *, int, int, int, int, unsigned);
DLL void *MonitorFromWindow(void *, unsigned);
DLL int GetMonitorInfoW(void *, MONINFO_ *);
DLL int IsZoomed(void *);
DLL void *CreateCompatibleDC(void *);
DLL void *CreateCompatibleBitmap(void *, int, int);
DLL void *CreateDIBSection(void *, const void *, unsigned, void **, void *, unsigned);
DLL void *SelectObject(void *, void *);
DLL int DeleteObject(void *);
DLL int DeleteDC(void *);
DLL int GdiFlush(void);
DLL int BitBlt(void *, int, int, int, int, void *, int, int, unsigned);
DLL void *GetStockObject(int);
DLL unsigned SetDCBrushColor(void *, unsigned);
DLL unsigned SetDCPenColor(void *, unsigned);
DLL unsigned SetTextColor(void *, unsigned);
DLL int SetBkMode(void *, int);
DLL int TextOutW(void *, int, int, const W16 *, int);
DLL int GetTextExtentPoint32W(void *, const W16 *, int, SIZE_ *);
DLL void *CreateFontW(int, int, int, int, int, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, const W16 *);
DLL int MoveToEx(void *, int, int, void *);
DLL int LineTo(void *, int, int);
DLL int Ellipse(void *, int, int, int, int);
DLL int AlphaBlend(void *, int, int, int, int, void *, int, int, int, int, unsigned);
/* GDI+ (API "plate") */
DLL int GdiplusStartup(UPTR *, const void *, void *);
DLL int GdipCreateFromHDC(void *, void **);
DLL int GdipGetImageGraphicsContext(void *, void **);
DLL int GdipDisposeImage(void *);
DLL int GdipDeleteGraphics(void *);
DLL int GdipSetSmoothingMode(void *, int);
DLL int GdipFlush(void *, int);
DLL int GdipCreateSolidFill(unsigned, void **);
DLL int GdipSetSolidFillColor(void *, unsigned);
DLL int GdipDeleteBrush(void *);
DLL int GdipFillRectangleI(void *, void *, int, int, int, int);
DLL int GdipFillEllipseI(void *, void *, int, int, int, int);
DLL int GdipCreatePath(int, void **);
DLL int GdipDeletePath(void *);
DLL int GdipAddPathArcI(void *, int, int, int, int, float, float);
DLL int GdipClosePathFigure(void *);
DLL int GdipFillPath(void *, void *, void *);
DLL int GdipDrawPath(void *, void *, void *);
DLL int GdipCreatePen1(unsigned, float, int, void **);
DLL int GdipSetPenColor(void *, unsigned);
DLL int GdipSetPenWidth(void *, float);
DLL int GdipDrawLineI(void *, void *, int, int, int, int);
DLL int GdipCreateLineBrushI(const int *, const int *, unsigned, unsigned, int, void **);
DLL int GdipCreateBitmapFromScan0(int, int, int, int, void *, void **);
DLL int GdipDrawImageRectI(void *, void *, int, int, int, int);
DLL int GdipSetInterpolationMode(void *, int);
DLL int GdipFillPolygonI(void *, void *, const void *, int, int);

#define RGBX(c) (((c) & 0xFFu) << 16 | ((c) & 0xFF00u) | (((c) >> 16) & 0xFFu))
#define ARGBX(c, a) (((unsigned)(a) << 24) | ((c) & 0xFFFFFFu))
static void *bdc, *bbmp, *mainwnd;
static void *bdc_oldbmp;
static int bw_, bh_, fs_on, fs_prevmax;
static float S_ = 1.0f, ox_, oy_;
typedef struct {
    void *dc, *bitmap, *original;
    int w, h;
    void (*drawn)(void);
} SceneCache;
static SceneCache scenes[2];
/* F9 : diagnostic réel mesuré localement, et non une promesse de FPS. */
static int perf_stats_enabled, hover_dirty;
static unsigned perf_fps_, perf_logic_hz_;
static float mouse_scale_ = 1.0f, mouse_ox_, mouse_oy_;
static RECT_ fs_prev;
static unsigned fs_prevstyle;
static struct { unsigned ver; void *cb; int a, b; } gp_in = {1, 0, 0, 0};
static UPTR gp_tok; static int gp_ok, gp_dirty;
static void *gfx, *gbr, *gpen, *gdi_image;
static int gdi_dirty;
/* Rounded paths depend only on their geometry, not on their colour.
 * Cache them across frames: hundreds of GdipCreatePath/DeletePath calls vanish. */
#define GP_PATH_CACHE 4096
static struct { int x, y, w, h, r; void *path; } gp_paths[GP_PATH_CACHE];
static void gp_paths_clear(void) {
    for (int i = 0; i < GP_PATH_CACHE; i++) if (gp_paths[i].path) {
        GdipDeletePath(gp_paths[i].path); gp_paths[i].path = 0;
    }
}

static int PX(int v) { return (int)(ox_ + (float)v * S_ + 0.5f); }
static int PY(int v) { return (int)(oy_ + (float)v * S_ + 0.5f); }
static int PL(int v) { return (int)((float)v * S_ + 0.5f); }

static struct { int sz, b; void *f; } fonts[96]; static int nfonts;
static void fonts_reset(void) {
    if (bdc) SelectObject(bdc,GetStockObject(13));
    for (int i=0;i<nfonts;i++) DeleteObject(fonts[i].f);
    nfonts=0;
}

/* Un DIB 32 bits partage la même mémoire entre les primitives GDI et GDI+. */
static void *gdi_surface(void *dc,int w,int h,void **bits) {
    struct {
        unsigned size;
        int width, height;
        unsigned short planes, bits;
        unsigned compression, image_size;
        int xppm, yppm;
        unsigned used, important;
    } info={40,w,-h,1,32,0,0,0,0,0,0};
    void *pixels=0;
    void *bitmap=CreateDIBSection(dc,&info,0,&pixels,0,0);
    if (bits) *bits=pixels;
    return bitmap ? bitmap : CreateCompatibleBitmap(dc,w,h);
}
static void gdi_ensure(void *wdc, int cw, int ch) {
    if (bdc && cw == bw_ && ch == bh_) return;
    if (gfx) { GdipDeleteGraphics(gfx); gfx = 0; }
    if (gdi_image) { GdipDisposeImage(gdi_image); gdi_image=0; }
    gp_dirty=gdi_dirty=0;
    gp_paths_clear();
    if (bdc) {
        SelectObject(bdc, bdc_oldbmp); /* Ne jamais detruire un bitmap selectionne. */
        DeleteObject(bbmp); DeleteDC(bdc); bdc = 0;
    }
    bdc = CreateCompatibleDC(wdc);
    void *pixels=0;
    bbmp = gdi_surface(wdc,cw,ch,&pixels);
    if (!bdc || !bbmp) {
        if (bbmp) DeleteObject(bbmp);
        if (bdc) DeleteDC(bdc);
        bdc=bbmp=0;
        return;
    }
    bdc_oldbmp = SelectObject(bdc, bbmp);
    SetBkMode(bdc, 1); bw_ = cw; bh_ = ch;
    if (gp_ok) {
        if (pixels && GdipCreateBitmapFromScan0(cw,ch,cw*4,0x00022009,pixels,&gdi_image)==0)
            GdipGetImageGraphicsContext(gdi_image,&gfx);
        if (!gfx) GdipCreateFromHDC(bdc,&gfx);
        if (gfx) { GdipSetSmoothingMode(gfx,4); GdipSetInterpolationMode(gfx,3); }
    }
}
static void gdi_pre(void) {
    if (gfx && gp_dirty) { GdipFlush(gfx,1); gp_dirty=0; }
    gdi_dirty=1;
}
static void gdip_pre(void) {
    if (gdi_dirty) { GdiFlush(); gdi_dirty=0; }
    gp_dirty=1;
}

/* Copie du décor à la résolution native. La géométrie est calculée
 * uniquement quand le décor ou les dimensions changent. */
static void d_scene_region(int x,int y,int w,int h,void (*draw)(void),int slot) {
    SceneCache *cache=&scenes[slot];
    w=PX(x+w)-PX(x);
    h=PY(y+h)-PY(y);
    x=PX(x);
    y=PY(y);
    if (cache->dc && (cache->w!=w || cache->h!=h)) {
        SelectObject(cache->dc,cache->original);
        DeleteObject(cache->bitmap);
        DeleteDC(cache->dc);
        cache->dc=0;
        cache->drawn=0;
    }
    if (!cache->dc) {
        cache->dc=CreateCompatibleDC(bdc);
        if (cache->dc) {
            cache->bitmap=gdi_surface(bdc,w,h,0);
            if (!cache->bitmap) { DeleteDC(cache->dc); cache->dc=0; }
            else {
                cache->original=SelectObject(cache->dc,cache->bitmap);
                cache->w=w;
                cache->h=h;
            }
        }
    }
    if (!cache->dc) { draw(); return; }
    if (cache->drawn==draw) {
        gdi_pre();
        BitBlt(bdc,x,y,w,h,cache->dc,0,0,0x00CC0020u);
    } else {
        draw();
        gdi_pre();
        if (BitBlt(cache->dc,0,0,w,h,bdc,x,y,0x00CC0020u)) cache->drawn=draw;
        else cache->drawn=0;
    }
}
static void d_scene(void (*draw)(void)) { d_scene_region(0,0,SW,SH,draw,0); }

/* ---- primitives GDI (pixels exacts) ---- */
static void d_rect(int x, int y, int w, int h, col c) {
    RECT_ r; if (w <= 0 || h <= 0) return;
    r.left = PX(x); r.top = PY(y); r.right = PX(x + w); r.bottom = PY(y + h);
    if (r.right <= r.left) r.right = r.left + 1;
    if (r.bottom <= r.top) r.bottom = r.top + 1;
    gdi_pre(); SetDCBrushColor(bdc, RGBX(c)); FillRect(bdc, &r, GetStockObject(18));
}
static void d_line(int x1, int y1, int x2, int y2, col c) {
    gdi_pre(); SelectObject(bdc, GetStockObject(19)); SetDCPenColor(bdc, RGBX(c)); MoveToEx(bdc, PX(x1), PY(y1), 0); LineTo(bdc, PX(x2), PY(y2));
}
/* ---- primitives GDI+ (anti-crénelées) avec repli GDI ---- */
static void *gp_rpath(int x, int y, int w, int h, int r) { /* cached physical coordinates */
    unsigned hash = (unsigned)x * 2654435761u ^ (unsigned)y * 2246822519u ^
                    (unsigned)w * 3266489917u ^ (unsigned)h * 668265263u ^ (unsigned)r * 374761393u;
    unsigned idx = (hash ^ (hash >> 13)) & (GP_PATH_CACHE - 1u);
    void *p = 0; int d;
    if (gp_paths[idx].path && gp_paths[idx].x == x && gp_paths[idx].y == y &&
        gp_paths[idx].w == w && gp_paths[idx].h == h && gp_paths[idx].r == r)
        return gp_paths[idx].path;
    if (gp_paths[idx].path) { GdipDeletePath(gp_paths[idx].path); gp_paths[idx].path = 0; }
    if (r * 2 > w) r = w / 2;
    if (r * 2 > h) r = h / 2;
    if (r < 1) r = 1;
    d = r * 2;
    if (GdipCreatePath(0, &p) != 0) return 0;
    GdipAddPathArcI(p, x, y, d, d, 180.0f, 90.0f);
    GdipAddPathArcI(p, x + w - d, y, d, d, 270.0f, 90.0f);
    GdipAddPathArcI(p, x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    GdipAddPathArcI(p, x, y + h - d, d, d, 90.0f, 90.0f);
    GdipClosePathFigure(p);
    gp_paths[idx].x = x; gp_paths[idx].y = y; gp_paths[idx].w = w;
    gp_paths[idx].h = h; gp_paths[idx].r = r; gp_paths[idx].path = p;
    return p;
}
static void d_rrect_a(int x, int y, int w, int h, int r, col c, int a) {
    int x0 = PX(x), y0 = PY(y), x1 = PX(x + w), y1 = PY(y + h);
    if (w <= 0 || h <= 0) return;
    if (r <= 0 && a == 255) { d_rect(x, y, w, h, c); return; }
    if (!gfx) { if (a >= 128) d_rect(x, y, w, h, c); return; }
    gdip_pre();
    GdipSetSolidFillColor(gbr, ARGBX(c, a));
    if (r <= 0) GdipFillRectangleI(gfx, gbr, x0, y0, x1 - x0, y1 - y0);
    else { void *p = gp_rpath(x0, y0, x1 - x0, y1 - y0, PL(r)); if (p) GdipFillPath(gfx, gbr, p); }
}
static void d_rrect(int x, int y, int w, int h, int r, col c) { d_rrect_a(x, y, w, h, r, c, 255); }
static void d_rgrad(int x, int y, int w, int h, int r, col c1, col c2) {
    int x0 = PX(x), y0 = PY(y), x1 = PX(x + w), y1 = PY(y + h), p1[2], p2[2]; void *lb = 0;
    if (w <= 0 || h <= 0) return;
    if (!gfx) { d_rect(x, y, w, h, c1); return; }
    p1[0] = x0; p1[1] = y0; p2[0] = x0; p2[1] = y1;
    if (y1 <= y0 || GdipCreateLineBrushI(p1, p2, ARGBX(c1, 255), ARGBX(c2, 255), 3, &lb) != 0) { d_rrect(x, y, w, h, r, c1); return; }
    gdip_pre();
    if (r <= 0) GdipFillRectangleI(gfx, lb, x0, y0, x1 - x0, y1 - y0);
    else { void *p = gp_rpath(x0, y0, x1 - x0, y1 - y0, PL(r)); if (p) GdipFillPath(gfx, lb, p); }
    GdipDeleteBrush(lb);
}
static void d_rframe(int x, int y, int w, int h, int r, col c) { /* contour 1 px logique */
    int x0 = PX(x), y0 = PY(y), x1 = PX(x + w), y1 = PY(y + h), t = PL(1);
    if (w <= 1 || h <= 1) return;
    if (!gfx) { d_rect(x, y, w, 1, c); d_rect(x, y + h - 1, w, 1, c); d_rect(x, y, 1, h, c); d_rect(x + w - 1, y, 1, h, c); return; }
    if (t < 1) t = 1;
    gdip_pre();
    GdipSetPenColor(gpen, ARGBX(c, 255)); GdipSetPenWidth(gpen, (float)t);
    { void *p = gp_rpath(x0, y0, x1 - x0 - 1, y1 - y0 - 1, PL(r)); if (p) GdipDrawPath(gfx, gpen, p); }
}
static void d_tri(int x1, int y1, int x2, int y2, int x3, int y3, col c) {
    if (gfx) {
        gdip_pre();
        int pts[6] = {PX(x1), PY(y1), PX(x2), PY(y2), PX(x3), PY(y3)};
        GdipSetSolidFillColor(gbr, ARGBX(c, 255));
        GdipFillPolygonI(gfx, gbr, pts, 3, 0); 
    } else {
        int half = (x2 - x1) / 2, h = y3 - y1;
        if (h < 1) return;
        for (int i = 0; i <= h; i++) { int r = half * (h - i) / h; d_rect(x3-r, y1+i, 2*r+1, 1, c); }
    }
}
static void d_oval(int x, int y, int w, int h, col c) {
    int x0 = PX(x), y0 = PY(y), x1 = PX(x + w), y1 = PY(y + h);
    if (gfx) { gdip_pre(); GdipSetSolidFillColor(gbr, ARGBX(c, 255)); GdipFillEllipseI(gfx, gbr, x0, y0, x1 - x0, y1 - y0); return; }
    gdi_pre(); SelectObject(bdc, GetStockObject(18)); SelectObject(bdc, GetStockObject(8)); SetDCBrushColor(bdc, RGBX(c)); Ellipse(bdc, x0, y0, x1 + 1, y1 + 1);
}
static void d_linew(int x1, int y1, int x2, int y2, col c, int w) {
    int t = PL(w); if (t < 1) t = 1;
    if (!gfx) { d_line(x1, y1, x2, y2, c); return; }
    gdip_pre();
    GdipSetPenColor(gpen, ARGBX(c, 255)); GdipSetPenWidth(gpen, (float)t);
    GdipDrawLineI(gfx, gpen, PX(x1), PY(y1), PX(x2), PY(y2)); 
}
static void d_dim(int x, int y, int w, int h, int alpha) {
    int x0 = PX(x), y0 = PY(y), x1 = PX(x + w), y1 = PY(y + h);
    if (gfx) { gdip_pre(); GdipSetSolidFillColor(gbr, ARGBX(0x000000u, alpha)); GdipFillRectangleI(gfx, gbr, x0, y0, x1 - x0, y1 - y0);  }
}
static void d_shadow(int x, int y, int w, int h, int r) {
    /* L'intérieur sera recouvert par le panneau opaque. */
    d_rrect_a(x+1,y+h-4,w-2,11,r,0x000000u,48);
}

/* ---- texte ---- */
static void *fnt(int sz, int b) {
    int px = PL(sz); if (px < 6) px = 6;
    for (int i = 0; i < nfonts; i++) if (fonts[i].sz == px && fonts[i].b == b) return fonts[i].f;
    void *f = CreateFontW(-px, 0, 0, 0, b ? 700 : 400, 0, 0, 0, 1, 0, 0, 5, 0, (const W16 *)u"Segoe UI");
    if (nfonts < 96) { fonts[nfonts].sz = px; fonts[nfonts].b = b; fonts[nfonts].f = f; nfonts++; }
    return f;
}
static int to_w(const char *s, W16 *o, int cap) { int n = MultiByteToWideChar(65001, 0, s, -1, o, cap); return n > 0 ? n - 1 : 0; }
static void d_text(int x, int y, const char *s, col c, int sz, int bold) {
    W16 w[400]; int n = to_w(parody_text(s), w, 400);
    gdi_pre(); SelectObject(bdc, fnt(sz, bold)); SetTextColor(bdc, RGBX(c)); TextOutW(bdc, PX(x), PY(y), w, n);
}
static int d_tw(const char *s, int sz, int bold) {
    W16 w[400]; SIZE_ z; int n = to_w(parody_text(s), w, 400);
    SelectObject(bdc, fnt(sz, bold)); z.cx = 0; z.cy = 0; GetTextExtentPoint32W(bdc, w, n, &z); return (int)((float)z.cx / S_ + 0.5f);
}
/* QPC évite les sauts de 10-16 ms de GetTickCount lors des mises à jour 300 Hz. */
static unsigned p_ms(void) {
    static long long clock_start, clock_freq;
    long long now;
    if (!clock_freq) {
        if (!QueryPerformanceFrequency(&clock_freq) || clock_freq < 1000) return GetTickCount();
        QueryPerformanceCounter(&clock_start);
    }
    if (!QueryPerformanceCounter(&now)) return GetTickCount();
    return (unsigned)(((now - clock_start) * 1000) / clock_freq);
}
/* sprites (onglet Médecine) : bitmaps GDI+ créés à la demande, pixels ARGB pré-multipliés fournis par le jeu */
static void *spr_bmp[NSPR];
static void d_img(int id, int x, int y, int w, int h) {
    if (id < 0 || id >= NSPR || !spr_px[id] || w <= 0 || h <= 0) return;
    if (gfx) {
        if (!spr_bmp[id]) GdipCreateBitmapFromScan0(spr_w[id], spr_h[id], spr_w[id] * 4, 0x000E200B, spr_px[id], &spr_bmp[id]);
        if (spr_bmp[id]) { gdip_pre(); GdipDrawImageRectI(gfx, spr_bmp[id], PX(x), PY(y), PL(w), PL(h)); return; }
    }
    d_oval(x + w / 4, y + h / 6, w / 2, h * 2 / 3, 0x8A7A6Au);   /* repli sans GDI+ : silhouette */
}
/* Scheduler haute résolution : les anciens appels p_timer sont conservés pour compatibilité. */
static void p_timer(int ms) { (void)ms; }
static void dbg_btn(const char *label, int x, int y, int w, int h) { (void)label; (void)x; (void)y; (void)w; (void)h; }

/* ---- plein écran ---- */
static int p_isfs(void) { return fs_on; }
static void fs_save_cfg(void) { int v = fs_on; p_save("ramzy.cfg", &v, 4); }
static void p_fullscreen(void) {
    if (!mainwnd) return;
    if (!fs_on) {
        MONINFO_ mi; fs_prevstyle = (unsigned)GetWindowLongPtrW(mainwnd, -16); fs_prevmax = IsZoomed(mainwnd);
        GetWindowRect(mainwnd, &fs_prev);
        mi.cbSize = (unsigned)sizeof mi;
        if (!GetMonitorInfoW(MonitorFromWindow(mainwnd, 2), &mi)) { mi.mon.left = 0; mi.mon.top = 0; mi.mon.right = GetSystemMetrics(0); mi.mon.bottom = GetSystemMetrics(1); }
        SetWindowLongPtrW(mainwnd, -16, (SPTR)0x90000000u);
        SetWindowPos(mainwnd, 0, mi.mon.left, mi.mon.top, mi.mon.right - mi.mon.left, mi.mon.bottom - mi.mon.top, 0x0020u | 0x0040u);
        fs_on = 1;
    } else {
        SetWindowLongPtrW(mainwnd, -16, (SPTR)(fs_prevstyle | 0x10000000u));
        SetWindowPos(mainwnd, 0, fs_prev.left, fs_prev.top, fs_prev.right - fs_prev.left, fs_prev.bottom - fs_prev.top, 0x0020u | 0x0040u | 0x0004u);
        if (fs_prevmax) ShowWindow(mainwnd, 3);
        fs_on = 0;
    }
    fs_save_cfg(); InvalidateRect(mainwnd, 0, 0);
}

/* ---- fenêtre ---- */
static void redraw(void *h) { InvalidateRect(h, 0, 0); UpdateWindow(h); }
static void set_mouse(SPTR l) {
    float fx = (float)(short)(l & 0xFFFF), fy = (float)(short)((l >> 16) & 0xFFFF);
    mx = (int)((fx - mouse_ox_) / mouse_scale_); my = (int)((fy - mouse_oy_) / mouse_scale_);
    if (fx < mouse_ox_ || fy < mouse_oy_ || mx >= SW || my >= SH) { mx = -1; my = -1; }
}
static SPTR wproc(void *h, unsigned m, UPTR w, SPTR l) {
    switch (m) {
    case 0x000F: {
        PAINT_ ps; RECT_ cr; void *dc=BeginPaint(h,&ps);
        GetClientRect(h,&cr);
        if (cr.right>8 && cr.bottom>8) {
            float sx=(float)cr.right/SW, sy=(float)cr.bottom/SH;
            float scale=sx<sy ? sx : sy;
            if (scale!=S_) { gp_paths_clear(); fonts_reset(); scenes[0].drawn=scenes[1].drawn=0; S_=scale; }
            gdi_ensure(dc,cr.right,cr.bottom);
            if (!bdc) { EndPaint(h,&ps); return 0; }
            ox_=mouse_ox_=((float)cr.right-SW*S_)*0.5f;
            oy_=mouse_oy_=((float)cr.bottom-SH*S_)*0.5f;
            mouse_scale_=S_;
            /* Les écrans remplissent le canevas. On efface uniquement les bandes. */
            RECT_ bars[]={{0,0,PX(0),cr.bottom},{PX(SW),0,cr.right,cr.bottom},
                          {PX(0),0,PX(SW),PY(0)},{PX(0),PY(SH),PX(SW),cr.bottom}};
            for (int i=0;i<4;i++) if (bars[i].right>bars[i].left && bars[i].bottom>bars[i].top)
                FillRect(bdc,&bars[i],GetStockObject(4));
            ui_frame();
            if (ui_heavy_page() && perf_stats_enabled) {
                char metrics[80];
                sf(metrics,sizeof metrics,"%d FPS  /  %d Hz",(int)perf_fps_,(int)perf_logic_hz_);
                d_rrect(10,80,166,28,6,0x101820u);
                d_text(20,85,metrics,0xC8EDFFu,13,1);
            }
            gdi_pre();
            BitBlt(dc,0,0,cr.right,cr.bottom,bdc,0,0,0x00CC0020u);
        }
        EndPaint(h, &ps); return 0; }
    case 0x0113: return 0; /* le scheduler QPC remplace WM_TIMER */
    case 0x0014: return 1; /* WM_ERASEBKGND */
    case 0x0005: InvalidateRect(h, 0, 0); return 0; /* WM_SIZE */
    case 0x0200: set_mouse(l); m_down = (w & 1) != 0;
        if (ui_heavy_page()) hover_dirty=1;
        else InvalidateRect(h,0,0);
        return 0; /* mini-jeux : rendu cadencé, pas un WM_PAINT par mouvement */
    case 0x0201: set_mouse(l); m_down = 1; m_press = 1; redraw(h); return 0;                 /* WM_LBUTTONDOWN */
    case 0x0202: set_mouse(l); m_down = 0; m_rel = 1; m_click = 1; redraw(h); return 0;     /* WM_LBUTTONUP */
    case 0x0205: set_mouse(l); m_rclick = 1; redraw(h); return 0;                            /* WM_RBUTTONUP */
    case 0x0008: br_release_input(); m_down=0; return 0; /* WM_KILLFOCUS */
    case 0x0101: /* key-up : déplacement continu dans le Battle Royale */
        br_key((int)w, 0); return 0;
    case 0x0100:
        br_key((int)w, 1);
        if (br_active() && br_player_key((int)w)) return 0;
        if (w == 0x7A) { p_fullscreen(); return 0; } /* F11 */
        if (w == 0x78) { perf_stats_enabled = !perf_stats_enabled; InvalidateRect(h, 0, 0); return 0; } /* F9 : FPS réels */
        ui_key((int)w); redraw(h); return 0;
    case 0x0104: if (w == 13) { p_fullscreen(); return 0; } break; /* Alt+Entrée */
    case 0x0102: if (br_active()) return 0; if (w < 0xD800 || w > 0xDFFF) ui_char((unsigned)w); redraw(h); return 0;
    case 0x0002: PostQuitMessage(0); return 0;
    default: break;
    }
    return DefWindowProcW(h, m, w, l);
}
static int gui_main(void) {
    game_directory();
    static const W16 WCLS[] = {'R', 'a', 'm', 'z', 'y', 'S', 'i', 'm', 0};
    void *inst = GetModuleHandleW(0); WNDCLASSEXW_ wc; MSG_ msg; int cfg = 0;
    SetProcessDPIAware();            /* pas de flou : on rend à la vraie résolution */
    gp_ok = (GdiplusStartup(&gp_tok, &gp_in, 0) == 0);
    if (gp_ok) { GdipCreateSolidFill(0xFF000000u, &gbr); GdipCreatePen1(0xFF000000u, 1.0f, 0, &gpen); if (!gbr || !gpen) gp_ok = 0; }
    ui_init();
    au_init();                       /* musique de fond + bruitages */
    memset(&wc, 0, sizeof wc); wc.cbSize = (unsigned)sizeof wc; wc.proc = wproc; wc.inst = inst; wc.cursor = LoadCursorW(0, (const W16 *)(UPTR)32512); wc.cls = WCLS;
    RegisterClassExW(&wc);
    { int sw = GetSystemMetrics(0), sh = GetSystemMetrics(1), ww = sw * 9 / 10, wh = sh * 9 / 10;
      mainwnd = CreateWindowExW(0, WCLS, (const W16 *)u"Ramzy Simulator", 0x00CF0000u | 0x10000000u, (sw - ww) / 2, (sh - wh) / 2, ww, wh, 0, 0, inst, 0); }
    ShowWindow(mainwnd, 3);          /* démarre maximisée : résolution native de l'écran */
    if (p_load("ramzy.cfg", &cfg, 4) && cfg == 1) p_fullscreen();
    UpdateWindow(mainwnd);
    /* Horloge QPC indépendante des timers Windows (résolution de WM_TIMER insuffisante
     * pour 300 Hz). On limite les messages traités par tour pour que le rendu ne soit
     * pas affamé par de nombreux mouvements de souris. Aucun thread de dessin GDI. */
    {
        long long freq = 0, now = 0, next_logic = 0, next_frame = 0;
        long long logic_step, interval, last_active = 0, perf_start = 0;
        int live = 1, target_fps = 120, overload = 0, headroom = 0;
        unsigned perf_frame_count = 0, perf_tick_count = 0;
        int pending_redraw=0;
        if (!QueryPerformanceFrequency(&freq) || freq < 1000) freq = 1000000;
        logic_step = freq / 300; if (logic_step < 1) logic_step = 1;
        QueryPerformanceCounter(&now);
        next_logic = next_frame = now;
        perf_start = now;
        while (live) {
            int pumped = 0, animated, needed_redraw = 0;
            while (pumped < 96 && PeekMessageW(&msg, 0, 0, 0, 1)) {
                if (msg.message == 0x0012) { live = 0; break; } /* WM_QUIT */
                TranslateMessage(&msg); DispatchMessageW(&msg); pumped++;
            }
            if (!live) break;
            QueryPerformanceCounter(&now);
            animated = ui_heavy_page();
            if (animated != (int)last_active) {
                next_logic = next_frame = now; last_active = animated;
                target_fps = 120; overload = headroom = 0;
                pending_redraw=1;
            }
            interval = freq / (animated ? target_fps : 10);
            if (interval < 1) interval = 1;
            if (now >= next_logic) {
                if (animated) {
                    /* Le dessin peut bloquer le thread ~8 ms : rattraper quelques
                     * ticks sans gonfler le temps de jeu. Maximum 8 appels par tour. */
                    int updates = 0;
                    while (next_logic <= now && updates < 8) {
                        needed_redraw |= minigame_tick(); perf_tick_count++;
                        next_logic += logic_step;
                        updates++;
                    }
                    if (next_logic <= now) next_logic = now + logic_step;
                } else {
                    needed_redraw = minigame_tick(); perf_tick_count++;
                    next_logic = now + freq / 10;
                }
            }
            pending_redraw |= needed_redraw || hover_dirty;
            hover_dirty=0;
            if (now >= next_frame) {
                long long before, after, cost;
                /* 120 FPS visés, éventuellement 60 FPS pour préserver la réactivité.
                 * Les images en retard sont sautées (pas de backlog de rendu). */
                before = now;
                int painted=ui_continuous_animation() || pending_redraw;
                if (painted) {
                    pending_redraw=0;
                    InvalidateRect(mainwnd, 0, 0);
                    UpdateWindow(mainwnd);
                    if (animated) perf_frame_count++;
                }
                QueryPerformanceCounter(&after);
                cost = after - before;
                if (animated && painted) {
                    if (target_fps == 120) {
                        if (cost * 1000 > freq * 7) { overload++; headroom = 0; }
                        else if (overload > 0) overload--;
                        if (overload >= 32) {
                            target_fps = 60;
                            overload = headroom = 0;
                        }
                    } else {
                        if (cost * 1000 < freq * 5) headroom++;
                        else headroom = 0;
                        if (headroom >= 180) {
                            target_fps = 120;
                            headroom = overload = 0;
                        }
                    }
                }
                interval = freq / (animated ? target_fps : 10);
                if (interval < 1) interval = 1;
                next_frame += interval;
                if (next_frame <= after) next_frame += ((after-next_frame)/interval+1)*interval;
            }
            /* Avec timeBeginPeriod(1) dans l'audio, Sleep(1) laisse du CPU libre.
             * Les événements souris/clavier restent pris en compte immédiatement. */
            QueryPerformanceCounter(&now);
            if (now - perf_start >= freq) {
                long long elapsed = now - perf_start;
                perf_fps_ = (unsigned)((long long)perf_frame_count * freq / elapsed);
                perf_logic_hz_ = (unsigned)((long long)perf_tick_count * freq / elapsed);
                perf_frame_count = perf_tick_count = 0; perf_start = now;
            }
            if (now < next_logic && now < next_frame && !pumped) Sleep(1);
        }
    }
    return 0;
}
void mainCRTStartup(void) { ExitProcess((unsigned)gui_main()); }
