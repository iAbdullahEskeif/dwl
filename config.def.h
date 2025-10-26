#define COLOR(hex)    { ((hex >> 24) & 0xFF) / 255.0f, \
                        ((hex >> 16) & 0xFF) / 255.0f, \
                        ((hex >> 8) & 0xFF) / 255.0f, \
                        (hex & 0xFF) / 255.0f }
static const int sloppyfocus               = 1;  /* focus follows mouse */
static const int bypass_surface_visibility = 0;  /* 1 means idle inhibitors will disable idle tracking even if it's surface isn't visible  */
static const int enablegaps                = 1;  /* 1 means gaps are enabled */
static const int smartgaps                 = 1;  /* 1 means no outer gap when there is only one window */
static const float rootcolor[]             = COLOR(0x222222ff);
static const float bordercolor[]           = COLOR(0x444444ff);
static const float focuscolor[]            = COLOR(0x005577ff);
static const float urgentcolor[]           = COLOR(0xff0000ff);
static const int monoclegaps               = 0;  /* 1 means outer gaps in monocle layout */
static const unsigned int borderpx         = 0;  /* border pixel of windows */
static const unsigned int gappih           = 10; /* horiz inner gap between windows */
static const unsigned int gappiv           = 10; /* vert inner gap between windows */
static const unsigned int gappoh           = 10; /* horiz outer gap between windows and screen edge */
static const unsigned int gappov           = 10; /* vert outer gap between windows and screen edge */
static const float fullscreen_bg[]         = {0.1f, 0.1f, 0.1f, 1.0f}; /* You can also use glsl colors */
static int enableautoswallow = 1; /* enables autoswallowing newly spawned clients */
static float swallowborder = 1.0f; /* add this multiplied by borderpx to border when a client is swallowed */

#define TAGCOUNT (9)
static int log_level = WLR_ERROR;

static const char *const autostart[] = {
        "mako", NULL,
        "foot","--server","<&-", NULL,
        "swaybg","-i","/home/aboud/dwl/sheng-l-q2dUSl9S4Xg-unsplash.jpg", NULL,
        NULL
};


static const Rule rules[] = {
	/* app_id                    title         tags mask     switchtotag isfloating   monitor isterm noswallow scratchkey */
	{ "foot",                    NULL,          1 << 0,         1,       0,           -1,     0,     0,        0   },
	{ "obsidian",                NULL,          1 << 1,         1,       0,           -1,     0,     1,        0   },
	{ "zen",                     NULL,          1 << 2,         1,       0,           -1,     0,     1,        0   },
	{ "thunderbird",             NULL,          1 << 3,         1,       0,           -1,     0,     1,        0   },
	{ "org.freecad.FreeCAD",     NULL,          1 << 4,         1,       0,           -1,     0,     1,        0   },
	{ "org.pwmt.zathura",        NULL,          1 << 5,         1,       0,           -1,     0,     1,        0   },
	{ "org.telegram.desktop",    NULL,          1 << 6,         1,       0,           -1,     0,     1,        0   },
	{ "s2",                      "scratchpad2", 0,              0,       1,           -1,     1,     1,       'c'  },
	{ "s3",                      "scratchpad3", 0,              0,       1,           -1,     1,     1,       'f'  },
    { "s1",                      "scratchpad1", 0,              0,       1,           -1,     1,     1,       's'  },
	{ "s4",                      "scratchpad4", 0,              0,       1,           -1,     1,     1,       'n'  },
};

static const Layout layouts[] = {
	{ "[]=",      tile },
	{ "><>",      NULL },
	{ "[M]",      monocle },
};

static const MonitorRule monrules[] = {
	{ NULL,       0.55f, 1,      1,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 },
};

static const struct xkb_rule_names xkb_rules = {
	.layout = "us,de,ara",
	.options = "grp:ctrl_space_toggle",
};

static const int repeat_rate = 25;
static const int repeat_delay = 600;
static const int tap_to_click = 1;
static const int tap_and_drag = 1;
static const int drag_lock = 1;
static const int natural_scrolling = 0;
static const int disable_while_typing = 1;
static const int left_handed = 0;
static const int middle_button_emulation = 0;
static const enum libinput_config_scroll_method scroll_method = LIBINPUT_CONFIG_SCROLL_2FG;
static const enum libinput_config_click_method click_method = LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS;
static const uint32_t send_events_mode = LIBINPUT_CONFIG_SEND_EVENTS_ENABLED;
static const enum libinput_config_accel_profile accel_profile = LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE;
static const double accel_speed = 0.0;
static const enum libinput_config_tap_button_map button_map = LIBINPUT_CONFIG_TAP_MAP_LRM;
#define MODKEY WLR_MODIFIER_LOGO

#define TAGKEYS(KEY,SKEY,TAG) \
	{ MODKEY,                    KEY,            view,            {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL,  KEY,            toggleview,      {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_SHIFT, SKEY,           tag,             {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT,SKEY,toggletag, {.ui = 1 << TAG} }

/* commands */
static const char *termsource[]       = { "foot", NULL };
static const char *termcmd[]	      = { "footclient", NULL };
static const char *browser[]          = { "zen-browser", NULL };
static const char *menucmd[]          = { "fuzzel", NULL };
static const char *monitorbtop[]      = { "foot","-e","btop", NULL };
static const char *wifimenu[]         = { "networkmanager_dmenu", NULL };
static const char *lockscreen[]	      = { "/home/aboud/.local/bin/scripts/powermenu",  NULL };
static const char *bluetoothmanager[] = { "blueman-manager",  NULL };
static const char *telegram[]	      = { "Telegram", NULL };
static const char *email[]	          = { "thunderbird", NULL };
static const char *music[]	          = { "spotify", NULL };
static const char *discord[]	      = { "discord", NULL };
static const char *notes[]		      = { "obsidian", NULL };
static const char *editor[]		      = { "foot","-e","nvim", NULL };
static const char *files[]		      = { "foot","-e","yazi", NULL };
static const char *brightnessup[]	  = { "brightnessctl", "s", "10%+", NULL };
static const char *brightnessdown[]	  = { "brightnessctl", "s", "10%-", NULL };
static const char *screenshotcopy[]	  = { "/home/aboud/.local/bin/scripts/screenshotcopy.sh", NULL };
static const char *screenshotsave[]	  = { "/home/aboud/.local/bin/scripts/screenshotsave.sh", NULL };
static const char *datetime[]	      = { "/home/aboud/.local/bin/scripts/time.sh", NULL };
static const char *books[]	          = { "/home/aboud/.local/bin/scripts/books", NULL };
static const char *volup[]			  = { "/home/aboud/.local/bin/scripts/volume-up.sh", NULL };
static const char *voldown[]		  = { "/home/aboud/.local/bin/scripts/volume-down.sh",  NULL };
static const char *mute[]			  = { "/home/aboud/.local/bin/scripts/volume-mute-toggle.sh", NULL };
static const char *play[]			  = { "playerctl","play-pause", NULL };
static const char *next[]			  = { "playerctl","next", NULL };
static const char *prev[]			  = { "playerctl","previous", NULL };
#define INBOX_FILE "/home/aboud/notes/inbox/inbox.md"

static const char *scratchpadcmd1[] = { "s", "foot", "-T", "scratchpad1",  "--app-id",  "s1",                            NULL };
static const char *scratchpadcmd2[] = { "c", "foot", "-T", "scratchpad2",  "--app-id",  "s2",  "-e",  "python3",         NULL };
static const char *scratchpadcmd3[] = { "f", "foot", "-T", "scratchpad3",  "--app-id",  "s3",  "-e",  "yazi",            NULL };
static const char *scratchpadcmd4[] = { "n", "foot", "-T", "scratchpad4",  "--app-id",  "s4",  "-e",  "nvim",    INBOX_FILE,  NULL };
#include "shiftview.c"

static const Key keys[] = {
	/* modifier                                        key                         function              argument */
	{ MODKEY,                                       XKB_KEY_d,                      spawn,            {.v = menucmd} },
	{ MODKEY,                                       XKB_KEY_Return,                 spawn,            {.v = termcmd} },
	{ MODKEY|WLR_MODIFIER_SHIFT|WLR_MODIFIER_ALT,   XKB_KEY_Return,                 spawn,            {.v = termsource} },
	{ MODKEY,                                       XKB_KEY_w,                      spawn,            {.v = browser} },
	{ MODKEY,                                       XKB_KEY_r,                      spawn,            {.v = files} },
	{ MODKEY,                                       XKB_KEY_n,                      spawn,            {.v = editor} },
	{ MODKEY,                                       XKB_KEY_period,                 spawn,            {.v = notes} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_Q,                      spawn,            {.v = lockscreen} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_R,                      spawn,            {.v = monitorbtop} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_W,                      spawn,            {.v = wifimenu} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_D,                      spawn,            {.v = discord} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_M,                      spawn,            {.v = music} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_B,                      spawn,            {.v = books} },
	{ MODKEY,                                       XKB_KEY_m,                      spawn,            {.v = email} },
	{ MODKEY,                                       XKB_KEY_b,                      spawn,            {.v = bluetoothmanager} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_D,                      spawn,            {.v = discord} },
	{ MODKEY,                                       XKB_KEY_t,                      spawn,            {.v = telegram} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_T,                      spawn,            {.v = datetime} },
	{ 0,                                            XKB_KEY_XF86AudioRaiseVolume,   spawn,            {.v = volup} },
	{ 0,                                            XKB_KEY_XF86AudioLowerVolume,   spawn,            {.v = voldown} },
	{ 0,                                            XKB_KEY_XF86AudioMute,          spawn,            {.v = mute} },
	{ 0,                                            XKB_KEY_XF86AudioPlay,          spawn,            {.v = play} },
	{ 0,                                            XKB_KEY_XF86AudioPrev,          spawn,            {.v = prev} },
	{ 0,                                            XKB_KEY_XF86AudioNext,          spawn,            {.v = next} },
	{ 0,                                            XKB_KEY_XF86MonBrightnessUp,    spawn,            {.v = brightnessup} },
	{ 0,                                            XKB_KEY_XF86MonBrightnessDown,  spawn,            {.v = brightnessdown} },
	{ MODKEY,                                       XKB_KEY_j,                      focusstack,       {.i = +1} },
	{ MODKEY,                                       XKB_KEY_k,                      focusstack,       {.i = -1} },
	{ MODKEY,                                       XKB_KEY_i,                      incnmaster,       {.i = +1} },
	{ MODKEY,                                       XKB_KEY_d,                      incnmaster,       {.i = -1} },
	{ MODKEY,                                       XKB_KEY_Tab,                    shiftview,        {.i = 1} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_H,                      setmfact,         {.f = -0.05f} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_L,                      setmfact,         {.f = +0.05f} },
	{ MODKEY,                                       XKB_KEY_q,                      killclient,       {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT|WLR_MODIFIER_ALT,   XKB_KEY_J,                      moveresizekb,     {.v = (int []){ 0, 40, 0, 0 }}},
	{ MODKEY|WLR_MODIFIER_SHIFT|WLR_MODIFIER_ALT,   XKB_KEY_K,                      moveresizekb,     {.v = (int []){ 0, -40, 0, 0 }}},
	{ MODKEY|WLR_MODIFIER_SHIFT|WLR_MODIFIER_ALT,   XKB_KEY_L,                      moveresizekb,     {.v = (int []){ 40, 0, 0, 0 }}},
	{ MODKEY|WLR_MODIFIER_SHIFT|WLR_MODIFIER_ALT,   XKB_KEY_H,                      moveresizekb,     {.v = (int []){ -40, 0, 0, 0 }}},
	{ MODKEY|WLR_MODIFIER_SHIFT|WLR_MODIFIER_CTRL,  XKB_KEY_J,                      moveresizekb,     {.v = (int []){ 0, 0, 0, 40 }}},
	{ MODKEY|WLR_MODIFIER_SHIFT|WLR_MODIFIER_CTRL,  XKB_KEY_K,                      moveresizekb,     {.v = (int []){ 0, 0, 0, -40 }}},
	{ MODKEY|WLR_MODIFIER_SHIFT|WLR_MODIFIER_CTRL,  XKB_KEY_L,                      moveresizekb,     {.v = (int []){ 0, 0, 40, 0 }}},
	{ MODKEY|WLR_MODIFIER_SHIFT|WLR_MODIFIER_CTRL,  XKB_KEY_H,                      moveresizekb,     {.v = (int []){ 0, 0, -40, 0 }}},
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_J,                      relativeswap,     {.i = +1} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_K,                      relativeswap,     {.i = -1} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_Return,                 togglescratch,    {.v = scratchpadcmd1 } },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_C,                      togglescratch,    {.v = scratchpadcmd2 } },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_F,                      togglescratch,    {.v = scratchpadcmd3 } },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_N,                      togglescratch,    {.v = scratchpadcmd4 } },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_space,                  togglefloating,   {0} },
	{ MODKEY,                                       XKB_KEY_f,                      togglefullscreen, {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_A,                      togglegaps,       {0} },
	{ MODKEY,                                       XKB_KEY_a,                      incgaps,          {.i = +1 } },
	{ MODKEY,                                       XKB_KEY_x,                      incgaps,          {.i = -1 } },
	{ MODKEY|WLR_MODIFIER_ALT|WLR_MODIFIER_SHIFT,   XKB_KEY_A,                      defaultgaps,      {0} },
	{ MODKEY,                                       XKB_KEY_s,                      spawn,            {.v = screenshotcopy} },
	{ MODKEY|WLR_MODIFIER_SHIFT,                    XKB_KEY_S,                      spawn,            {.v = screenshotsave} },
	TAGKEYS(          XKB_KEY_1, XKB_KEY_exclam,                     0),
	TAGKEYS(          XKB_KEY_2, XKB_KEY_at,                         1),
	TAGKEYS(          XKB_KEY_3, XKB_KEY_numbersign,                 2),
	TAGKEYS(          XKB_KEY_4, XKB_KEY_dollar,                     3),
    TAGKEYS(          XKB_KEY_5, XKB_KEY_percent,                    4),
	TAGKEYS(          XKB_KEY_6, XKB_KEY_asciicircum,                5),
	TAGKEYS(          XKB_KEY_7, XKB_KEY_ampersand,                  6),
	TAGKEYS(          XKB_KEY_8, XKB_KEY_asterisk,                   7),
	TAGKEYS(          XKB_KEY_9, XKB_KEY_parenleft,                  8),

#define CHVT(n) { WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT,XKB_KEY_XF86Switch_VT_##n, chvt, {.ui = (n)} }
	CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),
	CHVT(7), CHVT(8), CHVT(9), CHVT(10), CHVT(11), CHVT(12),
};

static const Button buttons[] = {
    /* click         event mask   button     function        argument */
    {   MODKEY,      BTN_LEFT,  moveresize,     {.ui = CurMove} },
    {   MODKEY,      BTN_MIDDLE,togglefloating, {0} },
    {   MODKEY,      BTN_RIGHT, moveresize,     {.ui = CurResize} },
};

