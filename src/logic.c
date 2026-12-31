#include "logic.h"

unsigned sf_on_event(SfState *s, SfEvent e)
{
    switch (e) {
    case SF_EV_OVERLAY_CREATED:
    case SF_EV_DIRECT_CAPTURE:
    case SF_EV_SNIPASTE_KEY:
        if (s->active) return SF_ACT_NONE;  /* one capture at a time */
        s->active = 1;
        return SF_ACT_BEGIN;
    case SF_EV_OVERLAY_SHOWN:
        return s->active ? SF_ACT_END_SOON : SF_ACT_NONE;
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

int sf_parse_hotkey(const wchar_t *text, SfHotkey *k)
{
    unsigned qt, win;
    const wchar_t *p = number(text, &qt);
    k->vk = k->mods = 0;
    if (!p || *p != L',' || !number(p + 1, &win) || !(win & 0xFF)) return 0;
    k->vk = win & 0xFF;
    k->mods = (qt | win) & SF_MOD_ALL;
    return 1;
}

int sf_hotkey_pressed(const SfHotkey *keys, int n, unsigned vk, unsigned mods)
{
    for (int i = 0; i < n; i++)
        if (keys[i].vk && keys[i].vk == vk && keys[i].mods == mods) return 1;
    return 0;
}

int sf_hotkey_like(unsigned vk, unsigned mods)
{
    if ((vk >= 0x10 && vk <= 0x12) || (vk >= 0xA0 && vk <= 0xA5) || vk == 0x5B || vk == 0x5C) return 0; /* a modifier itself */
    return (mods & ~SF_MOD_SHIFT) || vk == SF_VK_SNAPSHOT || (vk >= 0x70 && vk <= 0x87); /* F1-F24 */
}

int sf_needs_adjust(unsigned level)
{
    return level > SF_LEVEL_80_NITS;
}
