/* Unit tests for the SnipFix state machine. Plain C, runs on any OS:
 *   cc -std=c99 -Wall -Wextra -Isrc tests/test_logic.c src/logic.c -o test && ./test */
#include <stdio.h>
#include "logic.h"

static int failures, checks;

#define CHECK(cond) do { checks++; if (!(cond)) { failures++; \
    printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); } } while (0)

static void test_overlay_cycle(void)
{
    SfState s = { 0 };
    CHECK(sf_on_event(&s, SF_EV_OVERLAY_CREATED) == SF_ACT_BEGIN && s.active);
    CHECK(sf_on_event(&s, SF_EV_OVERLAY_SHOWN) == SF_ACT_END_SOON && s.active);
    CHECK(sf_on_event(&s, SF_EV_TIMER) == SF_ACT_END && !s.active);
    CHECK(sf_on_event(&s, SF_EV_OVERLAY_GONE) == SF_ACT_NONE);   /* the user finishes the snip later */
}

static void test_cancelled_before_shown(void)
{
    SfState s = { 0 };
    sf_on_event(&s, SF_EV_OVERLAY_CREATED);
    CHECK(sf_on_event(&s, SF_EV_OVERLAY_GONE) == SF_ACT_END && !s.active);
    CHECK(sf_on_event(&s, SF_EV_TIMER) == SF_ACT_NONE);         /* the safety timer finds nothing to do */
}

static void test_overlay_never_shows(void)
{
    SfState s = { 0 };
    sf_on_event(&s, SF_EV_OVERLAY_CREATED);
    CHECK(sf_on_event(&s, SF_EV_TIMER) == SF_ACT_END && !s.active); /* safety timer restores */
}

static void test_one_capture_at_a_time(void)
{
    SfState s = { 0 };
    CHECK(sf_on_event(&s, SF_EV_DIRECT_CAPTURE) == SF_ACT_BEGIN);
    CHECK(sf_on_event(&s, SF_EV_DIRECT_CAPTURE) == SF_ACT_NONE);   /* key auto-repeat */
    CHECK(sf_on_event(&s, SF_EV_OVERLAY_CREATED) == SF_ACT_NONE);  /* already lowered */
    CHECK(sf_on_event(&s, SF_EV_TIMER) == SF_ACT_END);
    CHECK(sf_on_event(&s, SF_EV_DIRECT_CAPTURE) == SF_ACT_BEGIN);   /* the next one works again */
}

static void test_shown_without_begin_is_ignored(void)
{
    SfState s = { 0 };
    CHECK(sf_on_event(&s, SF_EV_OVERLAY_SHOWN) == SF_ACT_NONE);
    CHECK(sf_on_event(&s, SF_EV_OVERLAY_GONE) == SF_ACT_NONE);
    CHECK(sf_on_event(&s, SF_EV_TIMER) == SF_ACT_NONE && !s.active);
}

static void test_cancel(void)
{
    SfState s = { 0 };
    sf_on_event(&s, SF_EV_OVERLAY_CREATED);
    sf_cancel(&s);                                    /* no HDR display needed lowering */
    CHECK(!s.active);
    CHECK(sf_on_event(&s, SF_EV_OVERLAY_SHOWN) == SF_ACT_NONE);
    CHECK(sf_on_event(&s, SF_EV_OVERLAY_CREATED) == SF_ACT_BEGIN);
}

static void test_direct_capture_keys(void)
{
    CHECK(sf_direct_capture(SF_VK_SNAPSHOT, 1, 1, 0, 1));    /* Win+PrtScn */
    CHECK(sf_direct_capture(SF_VK_SNAPSHOT, 1, 0, 1, 1));    /* Alt+PrtScn */
    CHECK(!sf_direct_capture(SF_VK_SNAPSHOT, 1, 0, 0, 1));   /* PrtScn opens snipping: the overlay is watched */
    CHECK(sf_direct_capture(SF_VK_SNAPSHOT, 1, 0, 0, 0));    /* PrtScn copies the screen itself */
    CHECK(!sf_direct_capture(SF_VK_SNAPSHOT, 0, 1, 0, 1));   /* key up */
    CHECK(!sf_direct_capture(0x53, 1, 1, 0, 1));             /* Win+S */
}

static void test_needs_adjust(void)
{
    CHECK(!sf_needs_adjust(SF_LEVEL_80_NITS));      /* already 80 nits: nothing to do */
    CHECK(!sf_needs_adjust(0));
    CHECK(sf_needs_adjust(3000));                   /* 240 nits */
    CHECK(sf_needs_adjust(SF_LEVEL_80_NITS + 1));
}

static void test_snipaste_cycle(void)
{
    SfState s = { 0 };
    CHECK(sf_on_event(&s, SF_EV_SNIPASTE_KEY) == SF_ACT_BEGIN && s.active);
    CHECK(sf_on_event(&s, SF_EV_SNIPASTE_KEY) == SF_ACT_NONE);    /* key auto-repeat */
    CHECK(sf_on_event(&s, SF_EV_OVERLAY_SHOWN) == SF_ACT_END_SOON);
    CHECK(sf_on_event(&s, SF_EV_TIMER) == SF_ACT_END && !s.active);
}

static void test_snipaste_hotkeys(void)
{
    SfHotkey k[3];
    CHECK(sf_parse_hotkey(L"16777264, 112", &k[0]) && k[0].vk == 0x70 && k[0].mods == 0);          /* F1 */
    CHECK(sf_parse_hotkey(L"83886128, 112", &k[1]) && k[1].vk == 0x70 && k[1].mods == SF_MOD_CTRL); /* Ctrl+F1 */
    CHECK(sf_parse_hotkey(L"134217815, 87", &k[1]) && k[1].vk == 'W' && k[1].mods == SF_MOD_ALT);  /* Alt+W */
    CHECK(!sf_parse_hotkey(L"", &k[2]) && k[2].vk == 0);                                          /* turned off */
    CHECK(sf_hotkey_pressed(k, 3, 0x70, 0));
    CHECK(!sf_hotkey_pressed(k, 3, 0x70, SF_MOD_CTRL));
    CHECK(sf_hotkey_pressed(k, 3, 'W', SF_MOD_ALT));
    CHECK(!sf_hotkey_pressed(k, 3, 'W', 0));
    CHECK(!sf_hotkey_pressed(k, 3, 0, 0));                       /* an unset hotkey matches nothing */
    /* Alt+[ with the modifiers in both numbers; Ctrl+Alt+A */
    CHECK(sf_parse_hotkey(L"134217819, 134217947", &k[2]) && k[2].vk == 0xDB && k[2].mods == SF_MOD_ALT);
    CHECK(sf_parse_hotkey(L"201326657, 201326657", &k[2]) && k[2].vk == 'A' && k[2].mods == (SF_MOD_CTRL | SF_MOD_ALT));
    CHECK(!sf_parse_hotkey(L"F1", &k[2]) && !sf_parse_hotkey(L"112", &k[2]) && !sf_parse_hotkey(L"1, x", &k[2]));
}

static void test_hotkey_like(void)
{
    CHECK(sf_hotkey_like(0x70, 0) && sf_hotkey_like(SF_VK_SNAPSHOT, 0) && sf_hotkey_like('W', SF_MOD_ALT));
    CHECK(!sf_hotkey_like('W', 0) && !sf_hotkey_like('W', SF_MOD_SHIFT));   /* typing */
    CHECK(!sf_hotkey_like(0xA4, SF_MOD_ALT) && !sf_hotkey_like(0x5B, SF_MOD_WIN));  /* the modifier itself */
}

int main(void)
{
    test_overlay_cycle();
    test_cancelled_before_shown();
    test_overlay_never_shows();
    test_one_capture_at_a_time();
    test_shown_without_begin_is_ignored();
    test_cancel();
    test_direct_capture_keys();
    test_needs_adjust();
    test_snipaste_cycle();
    test_snipaste_hotkeys();
    test_hotkey_like();
    printf("%d checks, %d failures\n", checks, failures);
    return failures != 0;
}
