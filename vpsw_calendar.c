static calendar_state *
InitCalendarState()
{
    calendar_state *result = (calendar_state *)malloc(sizeof(calendar_state));
    memset(result, 0, sizeof(calendar_state));

    XGlyphInfo ext;
    char Label[2] = "00";
    XftTextExtentsUtf8(AppState->Display, AppState->Font, (XftChar8 *)Label, sizeof(Label), &ext);

    result->CellPadding = 6;

    result->LabelWidth = ext.xOff;
    result->LabelHeight = AppState->Font->ascent + AppState->Font->descent;
    result->CellDim = result->LabelWidth + result->CellPadding * 2;
    
    result->Width = result->CellPadding + result->CellDim * 7 + result->CellPadding;
    result->Height = result->CellPadding + result->CellDim * 8 + result->CellPadding;

    return result;
}

static void
CloseCalendar()
{
    XDestroyWindow(AppState->Display, CalendarState->Win);
    CalendarState->Win = 0;
}

static char *
GetMonthName(u32 MonthIndex)
{
    char *MonthNames[] = {
        "Январь",
        "Февраль",
        "Март",
        "Апрель",
        "Май",
        "Июнь",
        "Июль",
        "Август",
        "Сентябрь",
        "Октябрь",
        "Ноябрь",
        "Декабрь",
    };
    if (MonthIndex > 11) {
        return "???";
    }
    return MonthNames[MonthIndex];
}

static void
OpenCalendar(u32 x, u32 y)
{
    if (CalendarState->Win) {
        CloseCalendar();
    }

    XSetWindowAttributes swa;
    swa.override_redirect = True;
    swa.background_pixel = AppState->Colors[UIColor_WIDGET_BG].pixel;
    swa.event_mask = PointerMotionMask | EnterWindowMask | LeaveWindowMask;
    CalendarState->Win = XCreateWindow(AppState->Display, AppState->RootWin, x, y, CalendarState->Width, CalendarState->Height, 0,
                                             CopyFromParent, CopyFromParent, CopyFromParent,
                                             CWOverrideRedirect | CWBackPixel | CWEventMask, &swa);

    XClassHint ch = {"simple calendar", "simple calendar"};
    XSetClassHint(AppState->Display, CalendarState->Win, &ch);

    XMapRaised(AppState->Display, CalendarState->Win);

    // TODO: render calendar
    // - render text grid
    // - date functions?

    struct tm TimeInfo;
    localtime_r(&AppState->Time, &TimeInfo);

    u32 CurrentMDay = TimeInfo.tm_mday;
    u32 CurrentMonth = TimeInfo.tm_mon;
    u32 CurrentYear = TimeInfo.tm_year;

    TimeInfo.tm_mday = 1;
    TimeInfo.tm_hour = 0;
    TimeInfo.tm_min = 0;
    TimeInfo.tm_sec = 0;
    TimeInfo.tm_isdst = -1;

    mktime(&TimeInfo);

    TimeInfo.tm_mday -= (TimeInfo.tm_wday == 0) ? 6 : (TimeInfo.tm_wday - 1);
    mktime(&TimeInfo);

    u32 CellDim = CalendarState->CellDim;
    u32 CellPadding = CalendarState->CellPadding;

    u32 Px = CalendarState->CellPadding;
    u32 Py = CalendarState->CellPadding;

    CalendarState->Pixmap = XCreatePixmap(AppState->Display, CalendarState->Win, CalendarState->Width, CalendarState->Height, DefaultDepth(AppState->Display, AppState->Screen));
    CalendarState->GC = XCreateGC(AppState->Display, AppState->RootWin, 0, NULL);
    CalendarState->TextDraw = XftDrawCreate(AppState->Display, CalendarState->Pixmap,
                                       DefaultVisual(AppState->Display, AppState->Screen),
                                       DefaultColormap(AppState->Display, AppState->Screen));

    FillRectangle(CalendarState->Pixmap, CalendarState->GC, 0, 0, CalendarState->Width, CalendarState->Height, AppState->Colors[UIColor_WIDGET_BG]);

    // top bar

    char *MonthLabel = GetMonthName(CurrentMonth);
    XftDrawStringUtf8(CalendarState->TextDraw, &AppState->Colors[UIColor_WIDGET_FG], AppState->Font, Px, Py + CalendarState->LabelHeight, (XftChar8 *)MonthLabel, strlen(MonthLabel));

    Py += CellDim;

    // headers

    char *DayLables[] = {"пт", "вт", "ср", "чт", "пт", "сб", "вс"};
    for (u32 idx=0; idx < 7; idx++) {
        u32 TextColor = UIColor_WIDGET_FG;
        char *Label = DayLables[idx];

        u32 LabelLen = 4;

        u32 VertAlignment = (CellDim - CalendarState->LabelHeight) / 2;
        XftDrawStringUtf8(CalendarState->TextDraw, &AppState->Colors[TextColor], AppState->Font, Px + CellPadding, Py + CalendarState->LabelHeight + VertAlignment, (XftChar8 *)Label, LabelLen);

        Px += CellDim;
    }

    Px = CellPadding;
    Py += CellDim;

    for(;;)
    {
        if (TimeInfo.tm_year >= CurrentYear && TimeInfo.tm_mon > CurrentMonth && TimeInfo.tm_wday == 1) {
            break;
        }
        
        u32 TextColor = UIColor_WIDGET_FG;
        b32 BackgroundCell = 0;
        if (TimeInfo.tm_mon != CurrentMonth) {
            TextColor = UIColor_Text_Muted;
        } else if (TimeInfo.tm_mday == CurrentMDay) {
            TextColor = UIColor_Text_HL;
            BackgroundCell = 1;
        }
        
        char Label[2];
        u32 LabelLen = 2;
        sprintf(Label, "%02d", TimeInfo.tm_mday);

        //u32 VertAlignment = CellDim - (CellDim - CalendarState->LabelHeight) / 2;
        u32 VertAlignment = (CellDim - CalendarState->LabelHeight) / 2;
        if (BackgroundCell) {
            FillRectangle(CalendarState->Pixmap, CalendarState->GC, Px, Py, CellDim, CellDim, AppState->Colors[UIColor_HL]);
            //FillRectangle(CalendarState->Pixmap, CalendarState->GC, Px, Py + VertAlignment, CellDim, CalendarState->LabelHeight, AppState->Colors[UIColor_Red]);
        }

        XftDrawStringUtf8(CalendarState->TextDraw, &AppState->Colors[TextColor], AppState->Font, Px + CellPadding, Py + CalendarState->LabelHeight + VertAlignment, (XftChar8 *)Label, LabelLen);

        if (TimeInfo.tm_wday == 0) {
            Px = CellPadding;
            Py += CellDim;
        } else {
            Px += CellDim;
        }
        
        TimeInfo.tm_mday++;
        mktime(&TimeInfo);
    }

    XCopyArea(AppState->Display, CalendarState->Pixmap, CalendarState->Win, CalendarState->GC, 0, 0, CalendarState->Width, CalendarState->Height, 0, 0);
    XSync(AppState->Display, False);
}