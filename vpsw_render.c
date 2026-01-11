static void
DefineColor(u32 Color, char *ColorName)
{
    XftColorAllocName(AppState->Display, DefaultVisual(AppState->Display, AppState->Screen), DefaultColormap(AppState->Display, AppState->Screen), ColorName, &AppState->Colors[Color]);
}

static void
FillRectangle(Drawable Pixmap, GC gc, u32 x, u32 y, u32 w, u32 h, XftColor color)
{
    XSetForeground(AppState->Display, gc, color.pixel);
    XFillRectangle(AppState->Display, Pixmap, gc, x, y, w, h);
}