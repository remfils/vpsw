typedef struct
{
    u32 Width;
    u32 Height;

    u32 CellDim;
    u32 CellPadding;

    u32 LabelWidth;
    u32 LabelHeight;

    
    Window Win;

    Drawable Pixmap;
    GC GC;
    XftDraw *TextDraw;

} calendar_state;

static calendar_state *CalendarState;

