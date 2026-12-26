/*
- Key and mouse bindings.
- Binding format: { modifiers, key, function, argument }
- Note: for keys, the first matching entry in keys[] wins and stops the search.
 */

/* Main modifier: Super (Logo) key. */
#define MODKEY WLR_MODIFIER_LOGO
#define ALT_MODKEY WLR_MODIFIER_ALT  /* secondary modifier: Alt */

#define TAGKEYS(KEY,SKEY,TAG) \
{ MODKEY,                    KEY,            view,            {.ui = 1 << TAG} }, \
{ MODKEY|WLR_MODIFIER_CTRL,  KEY,            toggleview,      {.ui = 1 << TAG} }, \
{ MODKEY|WLR_MODIFIER_SHIFT, SKEY,           tag,             {.ui = 1 << TAG} }, \
{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT,SKEY,toggletag, {.ui = 1 << TAG} }

#define MONKEYS(KEY,SKEY,IDX) \
{ MODKEY|ALT_MODKEY,                    KEY,  focusmonidx, {.i = IDX} }, \
{ MODKEY|ALT_MODKEY|WLR_MODIFIER_SHIFT, SKEY, tagmonidx,   {.i = IDX} }

#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* Commands (залишені дефолтні). */
static const char *termcmd[]    = { "foot", NULL };
static const char *clockcmd[]   = { "foot", "-a", "clock", "tty-clock", "-sc", "-C", "7", NULL };
static const char *wlaunch[]    = { "/bin/sh", "-c", "$HOME/.local/bin/wmenu-theme --run", NULL };
static const char *btop[]       = { "foot", "btop", NULL };
static const char *telegram[]   = { "Telegram", NULL };
static const char *browser[]    = { "firefox", NULL };
static const char *volupcmd[]   = { "wpctl", "set-volume", "-l", "1.0", "@DEFAULT_AUDIO_SINK@", "5%+", NULL };
static const char *voldowncmd[] = { "wpctl", "set-volume", "@DEFAULT_AUDIO_SINK@", "5%-", NULL };
static const char *volmutecmd[] = { "wpctl", "set-mute", "@DEFAULT_AUDIO_SINK@", "toggle", NULL };
static const char *brupcmd[]    = { "brightnessctl", "set", "10%+", NULL };
static const char *brdowncmd[]  = { "brightnessctl", "set", "10%-", NULL };

/* Keyboard bindings. */
static const Key keys[] = {
/* Apps */
{ MODKEY,                    XKB_KEY_t,           spawn,            {.v = termcmd} },
{ MODKEY,                    XKB_KEY_w,           spawn,            {.v = browser} },
{ MODKEY,                    XKB_KEY_r,           spawn,            {.v = wlaunch} },
{ MODKEY,                    XKB_KEY_v,           spawn,            SHCMD("$HOME/.local/bin/clip-pick") },
{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_t,           spawn,            {.v = telegram} },
{ WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_Escape, spawn,      {.v = btop} },
{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_d,           spawn,            {.v = clockcmd} },

/* Screenshots & Recording */
{ 0,                         XKB_KEY_Print,       spawn,            SHCMD("$HOME/.local/bin/shot") },
{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_s,           spawn,            SHCMD("$HOME/.local/bin/shot area") },
{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_r,           spawn,            SHCMD("$HOME/.local/bin/rec-toggle") },
{ MODKEY|ALT_MODKEY,         XKB_KEY_r,           spawn,            SHCMD("$HOME/.local/bin/rec-toggle area") },

/* Window actions */
{ MODKEY,                    XKB_KEY_q,           killclient,       {0} },
{ MODKEY,                    XKB_KEY_f,           togglefullscreen, {0} },
{ MODKEY|WLR_MODIFIER_ALT,   XKB_KEY_f,           togglefakefullscreen, {0} },
{ MODKEY,                    XKB_KEY_space,       centerwindowzoom,     {0} },
{ MODKEY|ALT_MODKEY,         XKB_KEY_space,       togglemaximizecanvas, {0} },
{ MODKEY,                    XKB_KEY_Tab,         focusstackcenterzoom, {.i = +1} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_ISO_Left_Tab, focusstackcenter, {.i = -1} }, { MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Tab, focusstackcenter, {.i = -1} },
{ MODKEY,                    XKB_KEY_z,           zoomfit,          {0} },
{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_W, spawn, {.v = (const char*[]){ "/bin/sh", "-c", "$HOME/.local/bin/wallpick", NULL }} },
{ MODKEY,                    XKB_KEY_0,           view,             {.ui = ~0} },
{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_parenright,  tag,              {.ui = ~0} },

/* Monitors */
{ MODKEY,                    XKB_KEY_comma,       focusmon,         {.i = WLR_DIRECTION_LEFT} },
{ MODKEY,                    XKB_KEY_period,      focusmon,         {.i = WLR_DIRECTION_RIGHT} },
{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_less,        tagmon,           {.i = WLR_DIRECTION_LEFT} },
{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_greater,     tagmon,           {.i = WLR_DIRECTION_RIGHT} },
MONKEYS(          XKB_KEY_1, XKB_KEY_exclam,                        0),
MONKEYS(          XKB_KEY_2, XKB_KEY_at,                            1),
MONKEYS(          XKB_KEY_3, XKB_KEY_numbersign,                    2),
MONKEYS(          XKB_KEY_4, XKB_KEY_dollar,                        3),
MONKEYS(          XKB_KEY_5, XKB_KEY_percent,                       4),
MONKEYS(          XKB_KEY_6, XKB_KEY_asciicircum,                   5),
MONKEYS(          XKB_KEY_7, XKB_KEY_ampersand,                     6),
MONKEYS(          XKB_KEY_8, XKB_KEY_asterisk,                      7),
MONKEYS(          XKB_KEY_9, XKB_KEY_parenleft,                     8),

/* Tags 1..9 */
TAGKEYS(          XKB_KEY_1, XKB_KEY_exclam,                        0),
TAGKEYS(          XKB_KEY_2, XKB_KEY_at,                            1),
TAGKEYS(          XKB_KEY_3, XKB_KEY_numbersign,                    2),
TAGKEYS(          XKB_KEY_4, XKB_KEY_dollar,                        3),
TAGKEYS(          XKB_KEY_5, XKB_KEY_percent,                       4),
TAGKEYS(          XKB_KEY_6, XKB_KEY_asciicircum,                   5),
TAGKEYS(          XKB_KEY_7, XKB_KEY_ampersand,                     6),
TAGKEYS(          XKB_KEY_8, XKB_KEY_asterisk,                      7),
TAGKEYS(          XKB_KEY_9, XKB_KEY_parenleft,                     8),

/* Compositor & Bar */
{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_q,           quit,             {0} },
{ MODKEY,                    XKB_KEY_b,           togglebar,        {0} },
{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_b,           barcyclepos,      {.i = +1} },
{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_b, barcyclepos, {.i = -1} },
{ MODKEY|ALT_MODKEY,         XKB_KEY_b,           togglebarfloat,   {0} },
{ MODKEY|ALT_MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_b, togglebarlayer,  {0} },

/* Canvas navigation */
{ MODKEY,                    XKB_KEY_Home,        homecanvas,       {0} },
{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Left,        movecanvas,       {.i = 0} },
{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Right,       movecanvas,       {.i = 1} },
{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Up,          movecanvas,       {.i = 2} },
{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Down,        movecanvas,       {.i = 3} },

/* Zoom */
{ MODKEY,                    XKB_KEY_equal,       zoom,             {.f = +0.25f} },
{ MODKEY,                    XKB_KEY_minus,       zoom,             {.f = -0.25f} },

/* Media keys */
{ 0, XKB_KEY_XF86AudioRaiseVolume,  barspawn, {.v = volupcmd} },
{ 0, XKB_KEY_XF86AudioLowerVolume,  barspawn, {.v = voldowncmd} },
{ 0, XKB_KEY_XF86AudioMute,         barspawn, {.v = volmutecmd} },
{ 0, XKB_KEY_XF86MonBrightnessUp,   barspawn, {.v = brupcmd} },
{ 0, XKB_KEY_XF86MonBrightnessDown, barspawn, {.v = brdowncmd} },

{ WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT, XKB_KEY_Terminate_Server, quit, {0} },
#define CHVT(n) { WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT, XKB_KEY_XF86Switch_VT_##n, chvt, {.ui = (n)} }
CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),
CHVT(7), CHVT(8), CHVT(9), CHVT(10), CHVT(11), CHVT(12),
};

/* Mouse bindings. */
static const Button buttons[] = {
{ ClkClient, MODKEY|WLR_MODIFIER_SHIFT, BTN_LEFT, moveresize, {.ui = CurMove} },
{ ClkClient, MODKEY|WLR_MODIFIER_SHIFT, BTN_RIGHT, moveresize,      {.ui = CurResize} },
{ ClkClient, MODKEY, BTN_LEFT,   movecanvasmouse, {.f = 1} },
{ ClkRoot,   MODKEY, BTN_LEFT,   movecanvasmouse, {.f = 1} },
{ ClkRoot,   0, BTN_LEFT,        movecanvasmouse, {.f = 1} },
{ ClkRoot,   0, BTN_RIGHT,       spawn,           {.v = termcmd} },
{ ClkTagBar, 0, BTN_LEFT,        view,            {0} },
{ ClkTagBar, 0, BTN_RIGHT,       toggleview,      {0} },
{ ClkTagBar, MODKEY, BTN_LEFT,   tag,             {0} },
{ ClkTagBar, MODKEY, BTN_RIGHT,  toggletag,       {0} },
{ ClkStatus, 0, BTN_MIDDLE,      spawn,           {.v = termcmd} },
{ ClkClient, MODKEY, SCROLL_UP,   zoom, {.f = +0.25f} },
{ ClkClient, MODKEY, SCROLL_DOWN, zoom, {.f = -0.25f} },
{ ClkRoot,   MODKEY, SCROLL_UP,   zoom, {.f = +0.25f} },
{ ClkRoot,   MODKEY, SCROLL_DOWN, zoom, {.f = -0.25f} },
{ ClkRoot,   0,      SCROLL_UP,   zoom, {.f = +0.25f} },
{ ClkRoot,   0,      SCROLL_DOWN, zoom, {.f = -0.25f} },
};

static const TabletButton tabletbuttons[] = {
{ 0, 0, NULL, {0} }
};

static const TabletPadButton tabletpadbuttons[] = {
{ 0, 0, NULL, {0} }
};
