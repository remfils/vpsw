static void
StubHover()
{
    printf(" -> -> hover\n");
}

static void
DateLabel_Render(char *out, u32 maxSize)
{
    strftime(out, maxSize, " %F ", localtime(&AppState->Time));
}

static void
DateLabel_Hover(layout_context *Layout)
{
    if (!CalendarState->Win)
    {
        OpenCalendar(AppState->x + Layout->End - CalendarState->Width, AppState->Height + 1);
    }
}

static void
TimeLabel_Render(char *out, u32 maxSize)
{
    strftime(out, maxSize, " %T ", localtime(&AppState->Time));
}

static void
TimeLabel_Hover(layout_context *Layout)
{
    if (CalendarState->Win)
    {
        CloseCalendar();
    }
}