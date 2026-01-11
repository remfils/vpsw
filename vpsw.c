#include "vpsw.h"

#include "vpsw_render.c"
#include "vpsw_calendar.h"
#include "vpsw_calendar.c"
#include "vpsw_widgets.c"

/*

  TODO: add mouse interaction
  TODO: add cache for string rendering

  TODO: how to handle two monitors? should be displayed on currently working or __ON SINGLE ONE__?
 */


void
custom_sleep(s64 ms)
{
  struct timespec ts;
  ts.tv_sec = ms / 1000;
  ts.tv_nsec = (ms % 1000) * 1000000;
  nanosleep(&ts, NULL);
}

s64
custom_time()
{
  struct timespec time;
  clock_gettime(CLOCK_REALTIME, &time);
  return time.tv_sec * 1000 + (time.tv_nsec / 1000000);
}

static void
AddLabelAction(void (*LabelFn)(char *, u32), void (*HoverFn)())
{
    
    AppState->LabelActions[AppState->LabelCount].LabelFn = LabelFn;
    AppState->LabelActions[AppState->LabelCount].HoverFn = HoverFn;

    AppState->LabelCount++;
}


static void
InitAppState(void)
{
     printf("setup begin\n");
     

     AppState = (app_state*)malloc(sizeof(app_state));
     memset(AppState, 0, sizeof(app_state));

     Assert(AppState->Display = XOpenDisplay(NULL), "cannot open display");
          
     AppState->Screen = DefaultScreen(AppState->Display);
     AppState->RootWin = RootWindow(AppState->Display, AppState->Screen);
     AppState->ParentWin = AppState->RootWin;

     AppState->Width = 500;
     AppState->Height = 30;

     AppState->Atom_utf8 = XInternAtom(AppState->Display, "UTF8_STRING", False);
     AppState->Atom_clip = XInternAtom(AppState->Display, "CLIPBOARD",   False);

     AppState->BallX = 0;
     AppState->BallY = 0;

     // init colors

     DefineColor(UIColor_BG         , "#00afda");
     DefineColor(UIColor_HL         , "#287e40");
     DefineColor(UIColor_Text       , "#131313");
     DefineColor(UIColor_Text_HL    , "#EEEEEE");
     DefineColor(UIColor_Text_Muted , "#666666");

     DefineColor(UIColor_WIDGET_BG  , "#222222");
     DefineColor(UIColor_WIDGET_FG  , "#bbbbbb");
     
     DefineColor(UIColor_Red        , "#FF0000");

     // init actions

     AddLabelAction(DateLabel_Render, DateLabel_Hover);
     AddLabelAction(TimeLabel_Render, TimeLabel_Hover);

     //AppState->LabelActions[AppState->LabelCount++] = {, };
     //AppState->LabelActions[AppState->LabelCount++] = {(void*), (void *)StubHover};

     AppState->Font = XftFontOpenName(AppState->Display, AppState->Screen, "Hack:size=12:antialias=true:autohint=true");
     
     /* init appearance */
     //for (j = 0; j < SchemeLast; j++)
     //     scheme[j] = drw_scm_create(drw, colors[j], 2);

     //
     

     /* calculate menu geometry */
     //bh = drw->fonts->h + 2;
     //lines = MAX(lines, 0);
     //mh = (lines + 1) * bh;
     //promptw = (prompt && *prompt) ? TEXTW(prompt) - lrpad / 4 : 0;
     XWindowAttributes wa;
     Assert(
            XGetWindowAttributes(AppState->Display, AppState->ParentWin, &wa),
            "could not get embedding window attributes");

     AppState->x = wa.width - AppState->Width;
     AppState->y = 0;
               
     //promptw = (prompt && *prompt) ? TEXTW(prompt) - lrpad / 4 : 0;
     //inputw = mw / 3; /* input width: ~33% of monitor width */
     //match();

     /* create menu window */
     XSetWindowAttributes swa;
     swa.override_redirect = True;
     swa.background_pixel = AppState->Colors[UIColor_BG].pixel;
     swa.event_mask = PointerMotionMask | EnterWindowMask | LeaveWindowMask;
     AppState->Win = XCreateWindow(AppState->Display, AppState->RootWin, AppState->x, AppState->y, AppState->Width, AppState->Height, 0,
                         CopyFromParent, CopyFromParent, CopyFromParent,
                         CWOverrideRedirect | CWBackPixel | CWEventMask, &swa);

     XClassHint ch = {"simple window", "simple window"};
     XSetClassHint(AppState->Display, AppState->Win, &ch);

     //XIM xim;
     //Assert((xim = XOpenIM(AppState->Display, NULL, NULL, NULL)) != NULL, "XOpenIM failed: could not open input device");

     //AppState->InputContext = XCreateIC(xim, XNInputStyle, XIMPreeditNothing | XIMStatusNothing, XNClientWindow, AppState->Win, XNFocusWindow, AppState->Win, NULL);

     XMapRaised(AppState->Display, AppState->Win);

     // drawing initialization

     AppState->Pixmap = XCreatePixmap(AppState->Display, AppState->RootWin, AppState->Width, AppState->Height, DefaultDepth(AppState->Display, AppState->Screen));
     AppState->GC = XCreateGC(AppState->Display, AppState->RootWin, 0, NULL);

     AppState->TextDraw = XftDrawCreate(AppState->Display, AppState->Pixmap,
                                       DefaultVisual(AppState->Display, AppState->Screen),
                                       DefaultColormap(AppState->Display, AppState->Screen));



     // drw_resize(drw, mw, mh);
     // drawmenu();

     CalendarState = InitCalendarState();

     printf("setup end\n");
}

static void
HandleEvent(XEvent ev)
{
    switch(ev.type) {
    case DestroyNotify: {
        if (ev.xdestroywindow.window == AppState->Win)
        {
            AppState->Running = 0;
        }
    } break;
    case Expose: {
        if (ev.xexpose.count == 0) {
            //drw_map(drw, win, 0, 0, mw, mh);
        }
                    
    } break;
    case EnterNotify: {
        AppState->PointerActive = 1;
        AppState->PointerX = ev.xmotion.x;
        AppState->PointerY = ev.xmotion.y;
    } break;
    case LeaveNotify: {
        AppState->PointerActive = 0;
        printf(" >> mouse leave");
    } break;
    case MotionNotify: {
        AppState->PointerActive = 1;
        AppState->PointerX = ev.xmotion.x;
        AppState->PointerY = ev.xmotion.y;
    } break;
    case FocusIn:
        /* regrab focus from parent window */
        if (ev.xfocus.window != AppState->Win) {
            //grabfocus();
        }
        break;
    case KeyPress:
        //keypress(&ev.xkey);
        break;
    case SelectionNotify:
        if (ev.xselection.property == AppState->Atom_utf8) {
            //paste();
        }
        break;
    case VisibilityNotify:
        if (ev.xvisibility.state != VisibilityUnobscured)
            XRaiseWindow(AppState->Display, AppState->Win);
        break;
    }
}

static void
PushLabeledButton(layout_context *Layout, char *Label, label_action *LabelAction)
{
    XGlyphInfo ext;
    u32 LabelLen = strlen(Label);
    XftTextExtentsUtf8(AppState->Display, AppState->Font, (XftChar8 *)Label, LabelLen, &ext);
    u32 TextWidth = ext.xOff;
    Layout->Begin -= TextWidth;

    b32 isHover = 0;

    if (AppState->PointerActive) {
        if (AppState->PointerX > Layout->Begin && AppState->PointerX < Layout->End) {
            isHover = 1;
            if (LabelAction->HoverFn) {
                LabelAction->HoverFn(Layout);
            }
        }
    }

    if (isHover) {
        FillRectangle(AppState->Pixmap, AppState->GC, Layout->Begin, 0, TextWidth, AppState->Height, AppState->Colors[UIColor_HL]);
    }
    u32 TextColor = isHover ? UIColor_Text_HL : UIColor_Text;
    XftDrawStringUtf8(AppState->TextDraw, &AppState->Colors[TextColor], AppState->Font, Layout->Begin, 20, (XftChar8 *)Label, LabelLen);

    Layout->End = Layout->Begin;
}

static void
RunApp(void)
{
     printf("run\n");
     XEvent Event;

     AppState->Running = 1;

     u64 LastFrameTime = custom_time();

     u64 TargetMs = 1000 / 60;

     while (AppState->Running)
     {
         AppState->Time = time(NULL);
         
         // handle events

         while (XPending(AppState->Display) > 0) {
             XNextEvent(AppState->Display, &Event);
             if (XFilterEvent(&Event, AppState->Win)) {
                 continue;
             }

             HandleEvent(Event);
         }

         // "game" logic

         AppState->BallX += 2;
         if (AppState->BallX > AppState->Width - 10) {
             AppState->BallX = 0;
         }

         // render items
         
         FillRectangle(AppState->Pixmap, AppState->GC, 0, 0, AppState->Width, AppState->Height, AppState->Colors[UIColor_BG]);

         // date time

         u32 WidgetPadding = 4;
         u32 TextPosition = AppState->Width;
         
         

         layout_context Layout = {AppState->Width, AppState->Width};
         label_action *LabelAction;
         char buf[100];

         LabelAction = AppState->LabelActions + 0;
         LabelAction->LabelFn(buf, sizeof(buf));
         PushLabeledButton(&Layout, buf, LabelAction);

         LabelAction = AppState->LabelActions + 1;
         LabelAction->LabelFn(buf, sizeof(buf));
         PushLabeledButton(&Layout, buf, LabelAction);
        


         FillRectangle(AppState->Pixmap, AppState->GC, AppState->BallX, AppState->BallY, 3, 20, AppState->Colors[UIColor_Red]);

         // flush to window

         XCopyArea(AppState->Display, AppState->Pixmap, AppState->Win, AppState->GC, 0, 0, AppState->Width, AppState->Height, 0, 0);
         XSync(AppState->Display, False);
 
         // frame limiter

         u64 ms = custom_time() - LastFrameTime;
         if (ms < TargetMs) {
             custom_sleep(TargetMs - ms);
         }
         LastFrameTime = custom_time();
     }
}

void
CleanApp()
{
    XftDrawDestroy(AppState->TextDraw);
}

int
main(int argc, char *argv[])
{
     printf("program started\n");
     
#if 0
     for (i = 1; i < argc; i++) {
          /* these options take no arguments */
          if (!strcmp(argv[i], "-v")) {      /* prints version information */
               puts("dmenu-"VERSION);
               exit(0);
          } else if (!strcmp(argv[i], "-b")) /* appears at the bottom of the screen */
               topbar = 0;
          else if (!strcmp(argv[i], "-f"))   /* grabs keyboard before reading stdin */
               fast = 1;
          else if (!strcmp(argv[i], "-c"))   /* centers dmenu on screen */
               centered = 1;
          else if (!strcmp(argv[i], "-i")) { /* case-insensitive item matching */
               fstrncmp = strncasecmp;
               fstrstr = cistrstr;
          } else if (i + 1 == argc)
               usage();
          /* these options take one argument */
          else if (!strcmp(argv[i], "-l"))   /* number of lines in vertical list */
               lines = atoi(argv[++i]);
          else if (!strcmp(argv[i], "-m"))
               mon = atoi(argv[++i]);
          else if (!strcmp(argv[i], "-p"))   /* adds prompt to left of input field */
               prompt = argv[++i];
          else if (!strcmp(argv[i], "-fn"))  /* font or font set */
               fonts[0] = argv[++i];
          else if (!strcmp(argv[i], "-nb"))  /* normal background color */
               colors[SchemeNorm][ColBg] = argv[++i];
          else if (!strcmp(argv[i], "-nf"))  /* normal foreground color */
               colors[SchemeNorm][ColFg] = argv[++i];
          else if (!strcmp(argv[i], "-sb"))  /* selected background color */
               colors[SchemeSel][ColBg] = argv[++i];
          else if (!strcmp(argv[i], "-sf"))  /* selected foreground color */
               colors[SchemeSel][ColFg] = argv[++i];
          else if (!strcmp(argv[i], "-w"))   /* embedding window id */
               embed = argv[++i];
          else
               usage();
     }
#endif

     Assert(setlocale(LC_CTYPE, ""), "failed to set locale");
     Assert(XSupportsLocale(), "doe not support locale");
     XSetLocaleModifiers("");

     //if (!XGetWindowAttributes(dpy, parentwin, &wa))
     //     die("could not get embedding window attributes: 0x%lx",
     //         parentwin);
     //XGetWindowAttributes(dpy, parentwin, &wa);
     
     //drw = drw_create(dpy, screen, root, wa.width, wa.height);
     //if (!drw_fontset_create(drw, fonts, LENGTH(fonts)))
     //     die("no fonts could be loaded.");
     //lrpad = drw->fonts->h;

     //if (fast && !isatty(0)) {
     //     grabkeyboard();
     //     readstdin();
     //} else {
     //     readstdin();
     //     grabkeyboard();
     //}
     InitAppState();

     RunApp();

     CleanApp();

     // TODO: cleanup

     printf("program ended\n");

     return 1;
}