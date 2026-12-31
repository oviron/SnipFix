#include "logic.h"

unsigned sf_on_event(SfState *s, SfEvent e)
{
    switch (e) {
    case SF_EV_OVERLAY_CREATED:
    case SF_EV_DIRECT_CAPTURE:
    case SF_EV_SNIPASTE_KEY:
        if (s->active) return SF_ACT_NONE;  /* one capture at a time */
        s->active = e == SF_EV_SNIPASTE_KEY ? 2 : 1;
        return SF_ACT_BEGIN;
    case SF_EV_OVERLAY_SHOWN:
        return s->active ? SF_ACT_END_SOON : SF_ACT_NONE;
    case SF_EV_SNIPASTE_SHOWN:              /* not while Snipping Tool is capturing */
        return s->active == 2 ? SF_ACT_END_SOON : SF_ACT_NONE;
    case SF_EV_OVERLAY_GONE:
    case SF_EV_TIMER:
        if (!s->active) return SF_ACT_NONE;
        s->active = 0;
        return SF_ACT_END;
    }
    return SF_ACT_NONE;
}

void sf_cancel(SfState *s)
{
    s->active = 0;
}

int sf_direct_capture(unsigned vk, int down, int win, int alt, int prtscn_opens_snipping)
{
    return down && vk == SF_VK_SNAPSHOT && (win || alt || !prtscn_opens_snipping);
}

static const wchar_t *number(const wchar_t *p, unsigned *out)
{
    unsigned v = 0;
    while (*p == L' ') p++;
    if (*p < L'0' || *p > L'9') return NULL;
    for (; *p >= L'0' && *p <= L'9'; p++) v = v * 10 + (unsigned)(*p - L'0');
    *out = v;
    return p;
}

unsigned sf_parse_hotkey(const wchar_t *text)
{
    unsigned qt, win;
    const wchar_t *p = number(text, &qt);
    if (!p || *p != L',' || !number(p + 1, &win) || !(win & 0xFF)) return 0;
    return ((qt | win) & SF_MOD_ALL) | (win & 0xFF);
}

int sf_needs_adjust(unsigned level)
{
    return level > SF_LEVEL_80_NITS;
}
