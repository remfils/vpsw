#include <ctype.h>
#include <locale.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#include <unistd.h>

#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <X11/Xutil.h>
#include <X11/Xft/Xft.h>

typedef int32_t b32;
typedef int8_t  s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef float r32;
typedef double r64;

#define Assert(cond, msg) if (!(cond)) { fprintf(stderr, msg); exit(1); }

enum ui_color
{
    UIColor_BG,
    UIColor_HL,
    UIColor_Text,
    UIColor_Text_Muted,
    UIColor_Text_HL,
    UIColor_WIDGET_BG,
    UIColor_WIDGET_FG,
    UIColor_Red,
    UIColor_Count,
};

typedef struct
{
    u32 Begin;
    u32 End;
} layout_context;

typedef struct
{
    void (*LabelFn)(char *, u32);
    void (*HoverFn)(layout_context *);
} label_action;

typedef struct
{
    b32 Running;
    
    u32 Width;
    u32 Height;
    u32 x;
    u32 y;

    u32 BallX;
    u32 BallY;

    time_t Time;

    //s32 Montitor; // TODO: 
    s32 Screen;

    Atom Atom_utf8; // TODO:?
    Atom Atom_clip; // TODO:?

    b32 PointerActive;
    s32 PointerX;
    s32 PointerY;

    Display *Display;
    Window Win; // main window
    Window RootWin;
    Window ParentWin;

    XftFont *Font;

    // drawing
    Drawable Pixmap;
    GC GC;
    XftDraw *TextDraw;

    XftColor Colors[UIColor_Count];


    label_action LabelActions[12];
    u32 LabelCount;

    //XIC InputContext; // for text?
} app_state;

static app_state *AppState;