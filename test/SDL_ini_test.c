/*
 * SDL_ini_test.c - Comprehensive tests for SDL_ini.h
 *
 * Built on the SDL_test harness. Build via the project's CMake, or:
 *   cc SDL_ini_test.c -o SDL_ini_test $(pkg-config --cflags --libs sdl3) -lSDL3_test
 */
#define SDL_INI_IMPLEMENTATION
#include "SDL_ini.h"

#include <SDL3/SDL_test.h>

/* Check a boolean condition. */
#define TEST(cond, msg) SDLTest_AssertCheck((cond) ? 1 : 0, "%s", (msg))

/* Check string equality, reporting the actual and expected values on failure. */
#define TEST_STR(a, b, msg)                                                                                                                                \
    do {                                                                                                                                                   \
        const char* sa_ = (a);                                                                                                                             \
        const char* sb_ = (b);                                                                                                                             \
        SDLTest_AssertCheck(sa_&& sb_&& SDL_strcmp(sa_, sb_) == 0, "%s (got \"%s\", expected \"%s\")", (msg), sa_ ? sa_ : "(null)", sb_ ? sb_ : "(null)"); \
    } while (0)

/* Collects names/values seen during enumeration, passed via the callback's
 * userdata. Sections use only the names; keys use names and values. */
typedef struct {
    int count;
    char names[32][64];
    char values[32][128];
} Collector;

static void SDLCALL collect_section(void* userdata, const SDL_ini* ini, const char* section) {
    Collector* c = (Collector*)userdata;
    (void)ini;
    if (c->count < 32) {
        SDL_strlcpy(c->names[c->count], section, sizeof(c->names[0]));
    }
    c->count++;
}

static void SDLCALL collect_key(void* userdata, const SDL_ini* ini, const char* section, const char* key, const char* value) {
    Collector* c = (Collector*)userdata;
    (void)ini;
    (void)section;
    if (c->count < 32) {
        SDL_strlcpy(c->names[c->count], key, sizeof(c->names[0]));
        SDL_strlcpy(c->values[c->count], value, sizeof(c->values[0]));
    }
    c->count++;
}

/* Records the section string handed to enumeration callbacks, and whether
 * any callback ever received NULL for it. Shared by both the section and
 * key enumeration callbacks to verify the "" global-section contract. */
typedef struct {
    int count;
    bool saw_null;
    char sections[8][64];
} SectionProbe;

static void probe_record(SectionProbe* p, const char* section) {
    if (!section) {
        p->saw_null = true;
    } else if (p->count < 8) {
        SDL_strlcpy(p->sections[p->count], section, sizeof(p->sections[0]));
    }
    p->count++;
}

static void SDLCALL probe_section(void* userdata, const SDL_ini* ini, const char* section) {
    (void)ini;
    probe_record((SectionProbe*)userdata, section);
}

static void SDLCALL probe_key(void* userdata, const SDL_ini* ini, const char* section, const char* key, const char* value) {
    (void)ini;
    (void)key;
    (void)value;
    probe_record((SectionProbe*)userdata, section);
}

static int SDLCALL test_create_destroy(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();
    TEST(ini != NULL, "INI_Create returns non-NULL");
    INI_Destroy(ini);

    // Destroying NULL should be a no-op.
    INI_Destroy(NULL);
    TEST(true, "INI_Destroy(NULL) does not crash");
    return TEST_COMPLETED;
}

static int SDLCALL test_set_get_string(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    // Global section.
    TEST(INI_SetString(ini, NULL, "name", "hello") == true, "set global key");
    TEST_STR(INI_GetString(ini, NULL, "name", "x"), "hello", "get global key");

    // Named section.
    TEST(INI_SetString(ini, "Video", "width", "1920") == true, "set named section key");
    TEST_STR(INI_GetString(ini, "Video", "width", "0"), "1920", "get named section key");

    // Case-insensitive lookup.
    TEST_STR(INI_GetString(ini, "video", "WIDTH", "0"), "1920", "case-insensitive lookup");

    // Default value for missing key.
    TEST_STR(INI_GetString(ini, "Video", "missing", "default"), "default", "missing key returns default");

    // Default value for missing section.
    TEST_STR(INI_GetString(ini, "NoSuch", "key", "fallback"), "fallback", "missing section returns default");

    // Overwrite existing key.
    INI_SetString(ini, "Video", "width", "2560");
    TEST_STR(INI_GetString(ini, "Video", "width", "0"), "2560", "overwrite existing key");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_set_get_int(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    INI_SetInt(ini, "Numbers", "decimal", 42);
    TEST(INI_GetInt(ini, "Numbers", "decimal", 0) == 42, "int round-trip (decimal)");

    INI_SetString(ini, "Numbers", "hex", "0xFF");
    TEST(INI_GetInt(ini, "Numbers", "hex", 0) == 255, "int parse hex 0xFF");

    INI_SetString(ini, "Numbers", "negative", "-100");
    TEST(INI_GetInt(ini, "Numbers", "negative", 0) == -100, "int parse negative");

    // Leading zero is decimal, not octal.
    INI_SetString(ini, "Numbers", "leading_zero", "010");
    TEST(INI_GetInt(ini, "Numbers", "leading_zero", 0) == 10, "int parse leading zero is decimal");

    // Non-numeric string returns default.
    INI_SetString(ini, "Numbers", "text", "abc");
    TEST(INI_GetInt(ini, "Numbers", "text", 999) == 999, "non-numeric returns default");

    // Missing key returns default.
    TEST(INI_GetInt(ini, "Numbers", "missing", -1) == -1, "missing key returns default");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_get_uint32(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    INI_SetInt(ini, "Numbers", "decimal", 42);
    TEST(INI_GetUint32(ini, "Numbers", "decimal", 0) == 42, "uint32 parse decimal");

    INI_SetString(ini, "Numbers", "hex", "0xFFFFFFFF");
    TEST(INI_GetUint32(ini, "Numbers", "hex", 0) == SDL_MAX_UINT32, "uint32 parse max hex");

    INI_SetString(ini, "Numbers", "negative", "-1");
    TEST(INI_GetUint32(ini, "Numbers", "negative", 7) == 7, "uint32 negative returns default");

    INI_SetString(ini, "Numbers", "too_big", "4294967296");
    TEST(INI_GetUint32(ini, "Numbers", "too_big", 7) == 7, "uint32 overflow returns default");

    INI_SetString(ini, "Numbers", "text", "abc");
    TEST(INI_GetUint32(ini, "Numbers", "text", 999) == 999, "uint32 non-numeric returns default");

    TEST(INI_GetUint32(ini, "Numbers", "missing", 5) == 5, "uint32 missing key returns default");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_set_get_float(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    INI_SetFloat(ini, "Physics", "gravity", 9.81f);
    float val = INI_GetFloat(ini, "Physics", "gravity", 0.0f);
    TEST(val > 9.80f && val < 9.82f, "float round-trip 9.81");

    INI_SetString(ini, "Physics", "pi", "3.14159");
    val = INI_GetFloat(ini, "Physics", "pi", 0.0f);
    TEST(val > 3.14f && val < 3.15f, "float parse 3.14159");

    // Non-numeric
    INI_SetString(ini, "Physics", "bad", "xyz");
    TEST(INI_GetFloat(ini, "Physics", "bad", -1.0f) == -1.0f, "non-numeric float returns default");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_set_get_double(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    // Double-precision round-trip.
    INI_SetDouble(ini, "Physics", "precise_pi", 3.141592653589793);
    double dval = INI_GetDouble(ini, "Physics", "precise_pi", 0.0);
    TEST(dval > 3.14159265358979 && dval < 3.14159265358980, "double round-trip precise pi");

    INI_SetString(ini, "Physics", "large", "1.23456789012345e+100");
    dval = INI_GetDouble(ini, "Physics", "large", 0.0);
    TEST(dval > 1.2e+100, "double parse large exponent");

    // Non-numeric
    INI_SetString(ini, "Physics", "bad", "xyz");
    TEST(INI_GetDouble(ini, "Physics", "bad", -1.0) == -1.0, "non-numeric double returns default");

    // Missing key
    TEST(INI_GetDouble(ini, "Physics", "missing", 42.5) == 42.5, "missing key returns default");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_set_get_boolean(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    INI_SetBoolean(ini, "Flags", "fullscreen", true);
    TEST(INI_GetBoolean(ini, "Flags", "fullscreen", false) == true, "boolean round-trip true");

    INI_SetBoolean(ini, "Flags", "vsync", false);
    TEST(INI_GetBoolean(ini, "Flags", "vsync", true) == false, "boolean round-trip false");

    // Various truthy/falsy strings.
    INI_SetString(ini, "Flags", "a", "YES");
    TEST(INI_GetBoolean(ini, "Flags", "a", false) == true, "YES -> true");

    INI_SetString(ini, "Flags", "b", "on");
    TEST(INI_GetBoolean(ini, "Flags", "b", false) == true, "on -> true");

    INI_SetString(ini, "Flags", "c", "No");
    TEST(INI_GetBoolean(ini, "Flags", "c", true) == false, "No -> false");

    INI_SetString(ini, "Flags", "d", "OFF");
    TEST(INI_GetBoolean(ini, "Flags", "d", true) == false, "OFF -> false");

    INI_SetString(ini, "Flags", "e", "1");
    TEST(INI_GetBoolean(ini, "Flags", "e", false) == true, "1 -> true");

    INI_SetString(ini, "Flags", "f", "0");
    TEST(INI_GetBoolean(ini, "Flags", "f", true) == false, "0 -> false");

    // Unrecognised string returns default.
    INI_SetString(ini, "Flags", "g", "maybe");
    TEST(INI_GetBoolean(ini, "Flags", "g", true) == true, "unrecognised -> default (true)");
    TEST(INI_GetBoolean(ini, "Flags", "g", false) == false, "unrecognised -> default (false)");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_set_get_keycode(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    INI_SetString(ini, "Keys", "jump", "Space");
    TEST(INI_GetKeycode(ini, "Keys", "jump", SDLK_UNKNOWN) == SDLK_SPACE, "keycode parse Space");

    INI_SetString(ini, "Keys", "fire", "left ctrl");
    TEST(INI_GetKeycode(ini, "Keys", "fire", SDLK_UNKNOWN) == SDLK_LCTRL, "keycode parse is case-insensitive");

    TEST(INI_SetKeycode(ini, "Keys", "menu", SDLK_ESCAPE), "keycode set Escape");
    TEST_STR(INI_GetString(ini, "Keys", "menu", NULL), "Escape", "keycode written as name");
    TEST(INI_GetKeycode(ini, "Keys", "menu", SDLK_UNKNOWN) == SDLK_ESCAPE, "keycode round-trip Escape");

    TEST(INI_SetKeycode(ini, "Keys", "help", SDLK_F1), "keycode set F1");
    TEST(INI_GetKeycode(ini, "Keys", "help", SDLK_UNKNOWN) == SDLK_F1, "keycode round-trip F1");

    INI_SetString(ini, "Keys", "bogus", "NotAKey");
    TEST(INI_GetKeycode(ini, "Keys", "bogus", SDLK_RETURN) == SDLK_RETURN, "keycode unknown name returns default");

    INI_SetString(ini, "Keys", "empty", "");
    TEST(INI_GetKeycode(ini, "Keys", "empty", SDLK_RETURN) == SDLK_RETURN, "keycode empty value returns default");

    TEST(INI_GetKeycode(ini, "Keys", "missing", SDLK_TAB) == SDLK_TAB, "keycode missing key returns default");

    TEST(!INI_SetKeycode(ini, "Keys", "unknown", SDLK_UNKNOWN), "keycode set SDLK_UNKNOWN fails");
    TEST(!INI_HasKey(ini, "Keys", "unknown"), "keycode failed set leaves no key");

    TEST(INI_GetKeycode(NULL, "Keys", "jump", SDLK_TAB) == SDLK_TAB, "keycode NULL ini returns default");
    TEST(INI_GetKeycode(ini, "Keys", NULL, SDLK_TAB) == SDLK_TAB, "keycode NULL key returns default");
    TEST(!INI_SetKeycode(NULL, "Keys", "jump", SDLK_SPACE), "keycode set NULL ini fails");
    TEST(!INI_SetKeycode(ini, "Keys", NULL, SDLK_SPACE), "keycode set NULL key fails");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_set_get_scancode(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    INI_SetString(ini, "Keys", "jump", "Space");
    TEST(INI_GetScancode(ini, "Keys", "jump", SDL_SCANCODE_UNKNOWN) == SDL_SCANCODE_SPACE, "scancode parse Space");

    INI_SetString(ini, "Keys", "up", "w");
    TEST(INI_GetScancode(ini, "Keys", "up", SDL_SCANCODE_UNKNOWN) == SDL_SCANCODE_W, "scancode parse is case-insensitive");

    TEST(INI_SetScancode(ini, "Keys", "menu", SDL_SCANCODE_ESCAPE), "scancode set Escape");
    TEST_STR(INI_GetString(ini, "Keys", "menu", NULL), "Escape", "scancode written as name");
    TEST(INI_GetScancode(ini, "Keys", "menu", SDL_SCANCODE_UNKNOWN) == SDL_SCANCODE_ESCAPE, "scancode round-trip Escape");

    INI_SetString(ini, "Keys", "bogus", "NotAKey");
    TEST(INI_GetScancode(ini, "Keys", "bogus", SDL_SCANCODE_RETURN) == SDL_SCANCODE_RETURN, "scancode unknown name returns default");

    INI_SetString(ini, "Keys", "empty", "");
    TEST(INI_GetScancode(ini, "Keys", "empty", SDL_SCANCODE_RETURN) == SDL_SCANCODE_RETURN, "scancode empty value returns default");

    TEST(INI_GetScancode(ini, "Keys", "missing", SDL_SCANCODE_TAB) == SDL_SCANCODE_TAB, "scancode missing key returns default");

    TEST(!INI_SetScancode(ini, "Keys", "unknown", SDL_SCANCODE_UNKNOWN), "scancode set SDL_SCANCODE_UNKNOWN fails");
    TEST(!INI_SetScancode(ini, "Keys", "unknown", SDL_SCANCODE_COUNT), "scancode set out of range fails");
    TEST(!INI_HasKey(ini, "Keys", "unknown"), "scancode failed set leaves no key");

    TEST(INI_GetScancode(NULL, "Keys", "jump", SDL_SCANCODE_TAB) == SDL_SCANCODE_TAB, "scancode NULL ini returns default");
    TEST(INI_GetScancode(ini, "Keys", NULL, SDL_SCANCODE_TAB) == SDL_SCANCODE_TAB, "scancode NULL key returns default");
    TEST(!INI_SetScancode(NULL, "Keys", "jump", SDL_SCANCODE_SPACE), "scancode set NULL ini fails");
    TEST(!INI_SetScancode(ini, "Keys", NULL, SDL_SCANCODE_SPACE), "scancode set NULL key fails");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_set_get_gamepad(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    // Buttons.
    INI_SetString(ini, "Pad", "jump", "leftshoulder");
    TEST(INI_GetGamepadButton(ini, "Pad", "jump", SDL_GAMEPAD_BUTTON_INVALID) == SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, "button parse leftshoulder");

    TEST(INI_SetGamepadButton(ini, "Pad", "pause", SDL_GAMEPAD_BUTTON_START), "button set start");
    TEST_STR(INI_GetString(ini, "Pad", "pause", NULL), "start", "button written as name");
    TEST(INI_GetGamepadButton(ini, "Pad", "pause", SDL_GAMEPAD_BUTTON_INVALID) == SDL_GAMEPAD_BUTTON_START, "button round-trip start");

    TEST(INI_SetGamepadButton(ini, "Pad", "fire", SDL_GAMEPAD_BUTTON_SOUTH), "button set south");
    TEST(INI_GetGamepadButton(ini, "Pad", "fire", SDL_GAMEPAD_BUTTON_INVALID) == SDL_GAMEPAD_BUTTON_SOUTH, "button round-trip south");

    INI_SetString(ini, "Pad", "bogus", "notabutton");
    TEST(INI_GetGamepadButton(ini, "Pad", "bogus", SDL_GAMEPAD_BUTTON_BACK) == SDL_GAMEPAD_BUTTON_BACK, "button unknown name returns default");
    TEST(INI_GetGamepadButton(ini, "Pad", "missing", SDL_GAMEPAD_BUTTON_BACK) == SDL_GAMEPAD_BUTTON_BACK, "button missing key returns default");

    TEST(!INI_SetGamepadButton(ini, "Pad", "invalid", SDL_GAMEPAD_BUTTON_INVALID), "button set INVALID fails");
    TEST(!INI_SetGamepadButton(ini, "Pad", "invalid", SDL_GAMEPAD_BUTTON_COUNT), "button set out of range fails");
    TEST(!INI_HasKey(ini, "Pad", "invalid"), "button failed set leaves no key");

    TEST(INI_GetGamepadButton(NULL, "Pad", "jump", SDL_GAMEPAD_BUTTON_BACK) == SDL_GAMEPAD_BUTTON_BACK, "button NULL ini returns default");
    TEST(INI_GetGamepadButton(ini, "Pad", NULL, SDL_GAMEPAD_BUTTON_BACK) == SDL_GAMEPAD_BUTTON_BACK, "button NULL key returns default");
    TEST(!INI_SetGamepadButton(NULL, "Pad", "jump", SDL_GAMEPAD_BUTTON_START), "button set NULL ini fails");
    TEST(!INI_SetGamepadButton(ini, "Pad", NULL, SDL_GAMEPAD_BUTTON_START), "button set NULL key fails");

    // Axes.
    INI_SetString(ini, "Pad", "move", "leftx");
    TEST(INI_GetGamepadAxis(ini, "Pad", "move", SDL_GAMEPAD_AXIS_INVALID) == SDL_GAMEPAD_AXIS_LEFTX, "axis parse leftx");

    TEST(INI_SetGamepadAxis(ini, "Pad", "throttle", SDL_GAMEPAD_AXIS_RIGHT_TRIGGER), "axis set right trigger");
    TEST_STR(INI_GetString(ini, "Pad", "throttle", NULL), "righttrigger", "axis written as name");
    TEST(INI_GetGamepadAxis(ini, "Pad", "throttle", SDL_GAMEPAD_AXIS_INVALID) == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, "axis round-trip right trigger");

    INI_SetString(ini, "Pad", "bogus_axis", "notanaxis");
    TEST(INI_GetGamepadAxis(ini, "Pad", "bogus_axis", SDL_GAMEPAD_AXIS_LEFTY) == SDL_GAMEPAD_AXIS_LEFTY, "axis unknown name returns default");
    TEST(INI_GetGamepadAxis(ini, "Pad", "missing", SDL_GAMEPAD_AXIS_LEFTY) == SDL_GAMEPAD_AXIS_LEFTY, "axis missing key returns default");

    TEST(!INI_SetGamepadAxis(ini, "Pad", "invalid_axis", SDL_GAMEPAD_AXIS_INVALID), "axis set INVALID fails");
    TEST(!INI_SetGamepadAxis(ini, "Pad", "invalid_axis", SDL_GAMEPAD_AXIS_COUNT), "axis set out of range fails");
    TEST(!INI_HasKey(ini, "Pad", "invalid_axis"), "axis failed set leaves no key");

    TEST(INI_GetGamepadAxis(NULL, "Pad", "move", SDL_GAMEPAD_AXIS_LEFTY) == SDL_GAMEPAD_AXIS_LEFTY, "axis NULL ini returns default");
    TEST(INI_GetGamepadAxis(ini, "Pad", NULL, SDL_GAMEPAD_AXIS_LEFTY) == SDL_GAMEPAD_AXIS_LEFTY, "axis NULL key returns default");
    TEST(!INI_SetGamepadAxis(NULL, "Pad", "move", SDL_GAMEPAD_AXIS_LEFTX), "axis set NULL ini fails");
    TEST(!INI_SetGamepadAxis(ini, "Pad", NULL, SDL_GAMEPAD_AXIS_LEFTX), "axis set NULL key fails");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static bool color_eq(SDL_Color a, Uint8 r, Uint8 g, Uint8 b, Uint8 alpha) {
    return a.r == r && a.g == g && a.b == b && a.a == alpha;
}

static int SDLCALL test_set_get_color(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();
    const SDL_Color def = {1, 2, 3, 4};

    // Hex forms.
    INI_SetString(ini, "Colors", "hex6", "#FF8000");
    TEST(color_eq(INI_GetColor(ini, "Colors", "hex6", def), 255, 128, 0, 255), "color #RRGGBB, alpha defaults to 255");

    INI_SetString(ini, "Colors", "hex8", "#11223344");
    TEST(color_eq(INI_GetColor(ini, "Colors", "hex8", def), 0x11, 0x22, 0x33, 0x44), "color #RRGGBBAA");

    INI_SetString(ini, "Colors", "lower", "#abcdef");
    TEST(color_eq(INI_GetColor(ini, "Colors", "lower", def), 0xAB, 0xCD, 0xEF, 255), "color hex is case-insensitive");

    // Decimal forms.
    INI_SetString(ini, "Colors", "rgb", "10, 20, 30");
    TEST(color_eq(INI_GetColor(ini, "Colors", "rgb", def), 10, 20, 30, 255), "color r, g, b");

    INI_SetString(ini, "Colors", "rgba", "0,255 ,  7 , 128");
    TEST(color_eq(INI_GetColor(ini, "Colors", "rgba", def), 0, 255, 7, 128), "color r, g, b, a with uneven whitespace");

    // Setter output and round-trips.
    const SDL_Color opaque = {0xAB, 0x00, 0x7F, 255};
    TEST(INI_SetColor(ini, "Colors", "set6", opaque), "color set opaque");
    TEST_STR(INI_GetString(ini, "Colors", "set6", NULL), "#AB007F", "color opaque written as #RRGGBB");
    TEST(color_eq(INI_GetColor(ini, "Colors", "set6", def), 0xAB, 0x00, 0x7F, 255), "color opaque round-trip");

    const SDL_Color translucent = {1, 2, 3, 0x80};
    TEST(INI_SetColor(ini, "Colors", "set8", translucent), "color set translucent");
    TEST_STR(INI_GetString(ini, "Colors", "set8", NULL), "#01020380", "color translucent written as #RRGGBBAA");
    TEST(color_eq(INI_GetColor(ini, "Colors", "set8", def), 1, 2, 3, 0x80), "color translucent round-trip");

    // Rejections.
    const char* bad[] = {
        "red", // junk
        "#FFF", // short hex
        "#FF00000", // 7 hex digits
        "#FF0000000", // 9 hex digits
        "#GG0000", // not hex
        "#FF0000 ", // trailing character after hex
        "FF0000", // missing #
        "1, 2", // too few components
        "1, 2, 3, 4, 5", // too many components
        "1, 2, 256", // out of range
        "-1, 2, 3", // negative
        "1, 2, 3x", // trailing junk
        "1, 2, 3,", // trailing comma
        "1, , 3", // empty component
        "1.5, 2, 3", // not an integer
        "", // empty
    };
    for (size_t i = 0; i < SDL_arraysize(bad); ++i) {
        INI_SetString(ini, "Colors", "bad", bad[i]);
        SDLTest_AssertCheck(color_eq(INI_GetColor(ini, "Colors", "bad", def), 1, 2, 3, 4), "color \"%s\" returns default", bad[i]);
    }

    TEST(color_eq(INI_GetColor(ini, "Colors", "missing", def), 1, 2, 3, 4), "color missing key returns default");
    TEST(color_eq(INI_GetColor(NULL, "Colors", "hex6", def), 1, 2, 3, 4), "color NULL ini returns default");
    TEST(color_eq(INI_GetColor(ini, "Colors", NULL, def), 1, 2, 3, 4), "color NULL key returns default");
    TEST(!INI_SetColor(NULL, "Colors", "hex6", opaque), "color set NULL ini fails");
    TEST(!INI_SetColor(ini, "Colors", NULL, opaque), "color set NULL key fails");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_set_get_points_rects(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();
    const SDL_Point def_point = {-7, -7};
    const SDL_FPoint def_fpoint = {-7.0f, -7.0f};
    const SDL_Rect def_rect = {-7, -7, -7, -7};
    const SDL_FRect def_frect = {-7.0f, -7.0f, -7.0f, -7.0f};
    SDL_Point p;
    SDL_FPoint fp;
    SDL_Rect r;
    SDL_FRect fr;

    // SDL_Point.
    INI_SetString(ini, "Geometry", "point", "  10 ,-20  ");
    p = INI_GetPoint(ini, "Geometry", "point", def_point);
    TEST(p.x == 10 && p.y == -20, "point parse with whitespace");

    INI_SetString(ini, "Geometry", "point_limits", "-2147483648, 2147483647");
    p = INI_GetPoint(ini, "Geometry", "point_limits", def_point);
    TEST(p.x == SDL_MIN_SINT32 && p.y == SDL_MAX_SINT32, "point parse int limits");

    const SDL_Point set_point = {640, -480};
    TEST(INI_SetPoint(ini, "Geometry", "set_point", set_point), "point set");
    TEST_STR(INI_GetString(ini, "Geometry", "set_point", NULL), "640, -480", "point written as \"x, y\"");
    p = INI_GetPoint(ini, "Geometry", "set_point", def_point);
    TEST(p.x == 640 && p.y == -480, "point round-trip");

    // SDL_FPoint.
    INI_SetString(ini, "Geometry", "fpoint", "1.5, -2");
    fp = INI_GetFPoint(ini, "Geometry", "fpoint", def_fpoint);
    TEST(fp.x == 1.5f && fp.y == -2.0f, "fpoint parse");

    const SDL_FPoint set_fpoint = {0.1f, -3.14159274f};
    TEST(INI_SetFPoint(ini, "Geometry", "set_fpoint", set_fpoint), "fpoint set");
    TEST_STR(INI_GetString(ini, "Geometry", "set_fpoint", NULL), "0.1, -3.1415927", "fpoint written as \"x, y\"");
    fp = INI_GetFPoint(ini, "Geometry", "set_fpoint", def_fpoint);
    TEST(fp.x == set_fpoint.x && fp.y == set_fpoint.y, "fpoint round-trip is exact");

    // SDL_Rect.
    INI_SetString(ini, "Geometry", "rect", "1,2,3,4");
    r = INI_GetRect(ini, "Geometry", "rect", def_rect);
    TEST(r.x == 1 && r.y == 2 && r.w == 3 && r.h == 4, "rect parse without whitespace");

    const SDL_Rect set_rect = {-5, 6, 1920, 1080};
    TEST(INI_SetRect(ini, "Geometry", "set_rect", set_rect), "rect set");
    TEST_STR(INI_GetString(ini, "Geometry", "set_rect", NULL), "-5, 6, 1920, 1080", "rect written as \"x, y, w, h\"");
    r = INI_GetRect(ini, "Geometry", "set_rect", def_rect);
    TEST(r.x == -5 && r.y == 6 && r.w == 1920 && r.h == 1080, "rect round-trip");

    // SDL_FRect.
    INI_SetString(ini, "Geometry", "frect", "0.5, 1e2, -3, 4.25");
    fr = INI_GetFRect(ini, "Geometry", "frect", def_frect);
    TEST(fr.x == 0.5f && fr.y == 100.0f && fr.w == -3.0f && fr.h == 4.25f, "frect parse");

    const SDL_FRect set_frect = {0.1f, 0.2f, 123456.789f, 1e-7f};
    TEST(INI_SetFRect(ini, "Geometry", "set_frect", set_frect), "frect set");
    fr = INI_GetFRect(ini, "Geometry", "set_frect", def_frect);
    TEST(fr.x == set_frect.x && fr.y == set_frect.y && fr.w == set_frect.w && fr.h == set_frect.h, "frect round-trip is exact");

    // Rejections common to every type: each value is invalid as a point
    // (two components) and as a rect (four components).
    const char* bad[] = {
        "", // empty
        "abc", // junk
        "1", // too few
        "1, 2, 3", // between counts
        "1, 2, 3, 4, 5", // too many
        "1, 2x", // trailing junk
        "1, 2,", // trailing comma
        ", 1, 2", // leading comma
        "1,, 2", // empty component
    };
    for (size_t i = 0; i < SDL_arraysize(bad); ++i) {
        INI_SetString(ini, "Geometry", "bad", bad[i]);
        p = INI_GetPoint(ini, "Geometry", "bad", def_point);
        SDLTest_AssertCheck(p.x == -7 && p.y == -7, "point \"%s\" returns default", bad[i]);
        fp = INI_GetFPoint(ini, "Geometry", "bad", def_fpoint);
        SDLTest_AssertCheck(fp.x == -7.0f && fp.y == -7.0f, "fpoint \"%s\" returns default", bad[i]);
        r = INI_GetRect(ini, "Geometry", "bad", def_rect);
        SDLTest_AssertCheck(r.x == -7 && r.h == -7, "rect \"%s\" returns default", bad[i]);
        fr = INI_GetFRect(ini, "Geometry", "bad", def_frect);
        SDLTest_AssertCheck(fr.x == -7.0f && fr.h == -7.0f, "frect \"%s\" returns default", bad[i]);
    }

    // Exact component count.
    INI_SetString(ini, "Geometry", "four", "1, 2, 3, 4");
    p = INI_GetPoint(ini, "Geometry", "four", def_point);
    TEST(p.x == -7 && p.y == -7, "point rejects four components");
    INI_SetString(ini, "Geometry", "two", "1, 2");
    r = INI_GetRect(ini, "Geometry", "two", def_rect);
    TEST(r.x == -7 && r.h == -7, "rect rejects two components");

    // Integer-only rejections.
    INI_SetString(ini, "Geometry", "fraction", "1.5, 2");
    p = INI_GetPoint(ini, "Geometry", "fraction", def_point);
    TEST(p.x == -7 && p.y == -7, "point rejects fractional component");
    INI_SetString(ini, "Geometry", "overflow", "2147483648, 0");
    p = INI_GetPoint(ini, "Geometry", "overflow", def_point);
    TEST(p.x == -7 && p.y == -7, "point rejects component above INT_MAX");
    INI_SetString(ini, "Geometry", "underflow", "0, 0, -2147483649, 0");
    r = INI_GetRect(ini, "Geometry", "underflow", def_rect);
    TEST(r.x == -7 && r.h == -7, "rect rejects component below INT_MIN");
    INI_SetString(ini, "Geometry", "hex", "0x10, 0");
    p = INI_GetPoint(ini, "Geometry", "hex", def_point);
    TEST(p.x == -7 && p.y == -7, "point rejects hex component");

    // Missing key and NULL arguments.
    p = INI_GetPoint(ini, "Geometry", "missing", def_point);
    TEST(p.x == -7 && p.y == -7, "point missing key returns default");
    fp = INI_GetFPoint(NULL, "Geometry", "fpoint", def_fpoint);
    TEST(fp.x == -7.0f && fp.y == -7.0f, "fpoint NULL ini returns default");
    r = INI_GetRect(ini, "Geometry", NULL, def_rect);
    TEST(r.x == -7 && r.h == -7, "rect NULL key returns default");
    fr = INI_GetFRect(ini, "Geometry", "missing", def_frect);
    TEST(fr.x == -7.0f && fr.h == -7.0f, "frect missing key returns default");
    TEST(!INI_SetPoint(NULL, "Geometry", "p", set_point), "point set NULL ini fails");
    TEST(!INI_SetFPoint(ini, "Geometry", NULL, set_fpoint), "fpoint set NULL key fails");
    TEST(!INI_SetRect(ini, "Geometry", NULL, set_rect), "rect set NULL key fails");
    TEST(!INI_SetFRect(NULL, "Geometry", "fr", set_frect), "frect set NULL ini fails");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_set_get_enum(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();
    static const char* const quality[] = {"low", "medium", "high", NULL};

    INI_SetString(ini, "Video", "quality", "medium");
    TEST(INI_GetEnum(ini, "Video", "quality", quality, -1) == 1, "enum parse medium");

    INI_SetString(ini, "Video", "upper", "HIGH");
    TEST(INI_GetEnum(ini, "Video", "upper", quality, -1) == 2, "enum parse is case-insensitive");

    TEST(INI_SetEnum(ini, "Video", "set", quality, 0), "enum set low");
    TEST_STR(INI_GetString(ini, "Video", "set", NULL), "low", "enum written as name");
    TEST(INI_GetEnum(ini, "Video", "set", quality, -1) == 0, "enum round-trip low");

    TEST(INI_SetEnum(ini, "Video", "set", quality, 2), "enum set high");
    TEST(INI_GetEnum(ini, "Video", "set", quality, -1) == 2, "enum round-trip high");

    INI_SetString(ini, "Video", "bogus", "ultra");
    TEST(INI_GetEnum(ini, "Video", "bogus", quality, 1) == 1, "enum unknown name returns default");
    TEST(INI_GetEnum(ini, "Video", "missing", quality, 1) == 1, "enum missing key returns default");
    TEST(INI_GetEnum(ini, "Video", "quality", NULL, 1) == 1, "enum NULL names returns default");

    TEST(!INI_SetEnum(ini, "Video", "invalid", quality, 3), "enum set index at terminator fails");
    TEST(!INI_SetEnum(ini, "Video", "invalid", quality, 100), "enum set index past list fails");
    TEST(!INI_SetEnum(ini, "Video", "invalid", quality, -1), "enum set negative index fails");
    TEST(!INI_SetEnum(ini, "Video", "invalid", NULL, 0), "enum set NULL names fails");
    TEST(!INI_HasKey(ini, "Video", "invalid"), "enum failed set leaves no key");

    TEST(INI_GetEnum(NULL, "Video", "quality", quality, 1) == 1, "enum NULL ini returns default");
    TEST(INI_GetEnum(ini, "Video", NULL, quality, 1) == 1, "enum NULL key returns default");
    TEST(!INI_SetEnum(NULL, "Video", "quality", quality, 0), "enum set NULL ini fails");
    TEST(!INI_SetEnum(ini, "Video", NULL, quality, 0), "enum set NULL key fails");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_deletion(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    INI_SetString(ini, "Sec", "a", "1");
    INI_SetString(ini, "Sec", "b", "2");
    INI_SetString(ini, "Sec", "c", "3");

    // Delete middle key.
    TEST(INI_RemoveKey(ini, "Sec", "b") == true, "delete existing key");
    TEST_STR(INI_GetString(ini, "Sec", "b", "gone"), "gone", "deleted key returns default");

    // Remaining keys are intact.
    TEST_STR(INI_GetString(ini, "Sec", "a", "?"), "1", "key a intact");
    TEST_STR(INI_GetString(ini, "Sec", "c", "?"), "3", "key c intact");

    // Delete non-existent key.
    TEST(INI_RemoveKey(ini, "Sec", "z") == false, "delete non-existent key returns false");

    // Delete entire section.
    INI_SetString(ini, "Other", "x", "10");
    TEST(INI_RemoveSection(ini, "Sec") == true, "delete section");
    TEST_STR(INI_GetString(ini, "Sec", "a", "gone"), "gone", "deleted section key returns default");

    // Other section unaffected.
    TEST_STR(INI_GetString(ini, "Other", "x", "?"), "10", "other section intact");

    // Delete non-existent section.
    TEST(INI_RemoveSection(ini, "NoSuch") == false, "delete non-existent section returns false");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_enumeration(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();
    Collector got;

    INI_SetString(ini, NULL, "global_key", "gv");
    INI_SetString(ini, "Alpha", "a1", "v1");
    INI_SetString(ini, "Alpha", "a2", "v2");
    INI_SetString(ini, "Beta", "b1", "v3");

    // Enumerate sections.
    got.count = 0;
    INI_EnumerateSections(ini, collect_section, &got);
    TEST(got.count == 3, "3 sections enumerated");

    // Enumerate keys in Alpha.
    got.count = 0;
    INI_EnumerateKeys(ini, "Alpha", collect_key, &got);
    TEST(got.count == 2, "2 keys in Alpha");
    TEST_STR(got.names[0], "a1", "first key is a1");
    TEST_STR(got.values[0], "v1", "first value is v1");

    // Enumerate keys in global section.
    got.count = 0;
    INI_EnumerateKeys(ini, NULL, collect_key, &got);
    TEST(got.count == 1, "1 key in global section");
    TEST_STR(got.names[0], "global_key", "global key name");

    // Enumerate keys in non-existent section.
    got.count = 0;
    INI_EnumerateKeys(ini, "NoSuch", collect_key, &got);
    TEST(got.count == 0, "0 keys in non-existent section");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_callback_error_contracts(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();
    SectionProbe probe;

    INI_SetString(ini, NULL, "global_key", "gv");
    INI_SetString(ini, "Alpha", "a1", "v1");

    // INI_EnumerateSections reports the global section as "".
    probe.count = 0;
    probe.saw_null = false;
    INI_EnumerateSections(ini, probe_section, &probe);
    TEST(probe.count == 2, "2 sections enumerated");
    TEST(probe.saw_null == false, "sections callback never receives NULL");
    TEST_STR(probe.sections[0], "", "global section reported as \"\"");
    TEST_STR(probe.sections[1], "Alpha", "named section reported as-is");

    // INI_EnumerateKeys with a NULL section reports "" to the callback.
    probe.count = 0;
    probe.saw_null = false;
    INI_EnumerateKeys(ini, NULL, probe_key, &probe);
    TEST(probe.count == 1, "1 key enumerated in global section via NULL");
    TEST(probe.saw_null == false, "keys callback never receives NULL section");
    TEST_STR(probe.sections[0], "", "NULL section reported to keys callback as \"\"");

    // INI_EnumerateKeys with "" also reports "".
    probe.count = 0;
    probe.saw_null = false;
    INI_EnumerateKeys(ini, "", probe_key, &probe);
    TEST(probe.count == 1, "1 key enumerated in global section via \"\"");
    TEST_STR(probe.sections[0], "", "\"\" section reported to keys callback as \"\"");

    // INI_RemoveKey with NULL arguments returns false and sets an error.
    SDL_ClearError();
    TEST(INI_RemoveKey(NULL, "Alpha", "a1") == false, "RemoveKey NULL ini returns false");
    TEST(SDL_GetError()[0] != '\0', "RemoveKey NULL ini sets an error");

    SDL_ClearError();
    TEST(INI_RemoveKey(ini, "Alpha", NULL) == false, "RemoveKey NULL key returns false");
    TEST(SDL_GetError()[0] != '\0', "RemoveKey NULL key sets an error");

    // INI_RemoveSection with a NULL ini returns false and sets an error.
    SDL_ClearError();
    TEST(INI_RemoveSection(NULL, "Alpha") == false, "RemoveSection NULL ini returns false");
    TEST(SDL_GetError()[0] != '\0', "RemoveSection NULL ini sets an error");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_save_and_load(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    // Build some data.
    INI_SetString(ini, NULL, "app", "SDL_ini_test");
    INI_SetString(ini, "Video", "width", "1920");
    INI_SetString(ini, "Video", "height", "1080");
    INI_SetBoolean(ini, "Video", "fullscreen", true);
    INI_SetInt(ini, "Audio", "volume", 85);
    INI_SetFloat(ini, "Physics", "gravity", 9.81f);

    // Save to file.
    const char* path = "test_output.ini";
    TEST(INI_Save(ini, path) == true, "save to file");
    INI_Destroy(ini);

    // Load it back.
    SDL_ini* loaded = INI_Load(path);
    TEST(loaded != NULL, "load from file");

    if (loaded) {
        TEST_STR(INI_GetString(loaded, NULL, "app", "?"), "SDL_ini_test", "global key round-trip");
        TEST_STR(INI_GetString(loaded, "Video", "width", "0"), "1920", "video width round-trip");
        TEST_STR(INI_GetString(loaded, "Video", "height", "0"), "1080", "video height round-trip");
        TEST(INI_GetBoolean(loaded, "Video", "fullscreen", false) == true, "fullscreen round-trip");
        TEST(INI_GetInt(loaded, "Audio", "volume", 0) == 85, "volume round-trip");

        float grav = INI_GetFloat(loaded, "Physics", "gravity", 0.0f);
        TEST(grav > 9.80f && grav < 9.82f, "gravity round-trip");

        INI_Destroy(loaded);
    }

    // Clean up test file.
    SDL_RemovePath(path);
    return TEST_COMPLETED;
}

static int SDLCALL test_parse_edge_cases(void* arg) {
    (void)arg;
    TEST(INI_LoadString(NULL) == NULL, "LoadString(NULL) returns NULL");
    // Build an INI string with tricky formatting.
    SDL_ini* ini = INI_LoadString(
        "  ; This is a comment  \n"
        "# Another comment\n"
        "   \n"
        "global = value\n"
        "\n"
        "  [  Spaced Section  ]  \n"
        "  key1   =   value with spaces  \n"
        "key2=nospace\n"
        "noequals_line\n"
        "[Empty]\n"
        "[HasKeys]\n"
        "x = 1\n");
    TEST(ini != NULL, "parse edge-case INI");

    if (ini) {
        Collector got;

        // Global key.
        TEST_STR(INI_GetString(ini, NULL, "global", "?"), "value", "global key parsed");

        // Spaced section and trimmed values.
        TEST_STR(INI_GetString(ini, "Spaced Section", "key1", "?"), "value with spaces", "trimmed key1");
        TEST_STR(INI_GetString(ini, "Spaced Section", "key2", "?"), "nospace", "key2 no-space");

        // Lines without '=' should be ignored.
        TEST_STR(INI_GetString(ini, "Spaced Section", "noequals_line", "missing"), "missing", "no-equals line ignored");

        // Empty section exists but has no keys.
        got.count = 0;
        INI_EnumerateKeys(ini, "Empty", collect_key, &got);
        TEST(got.count == 0, "empty section has 0 keys");

        // HasKeys section.
        TEST_STR(INI_GetString(ini, "HasKeys", "x", "?"), "1", "HasKeys.x parsed");

        INI_Destroy(ini);
    }

    // Empty section headers are a parse error rather than an alias for the
    // global section (which would reorder keys on save).
    ini = INI_LoadString("[S]\na=1\n[]\nb=2\n");
    TEST(ini == NULL, "empty section header fails to load");
    TEST(SDL_strstr(SDL_GetError(), "line 3") != NULL, "empty section error names line 3");
    INI_Destroy(ini);

    ini = INI_LoadString("[   ]\nb=2\n");
    TEST(ini == NULL, "whitespace-only section header fails to load");
    TEST(SDL_strstr(SDL_GetError(), "line 1") != NULL, "whitespace section error names line 1");
    INI_Destroy(ini);

    // Missing closing bracket also fails with the line number.
    ini = INI_LoadString("a=1\n[S\n");
    TEST(ini == NULL, "unclosed section header fails to load");
    TEST(SDL_strstr(SDL_GetError(), "line 2") != NULL, "unclosed section error names line 2");
    INI_Destroy(ini);

    return TEST_COMPLETED;
}

static int SDLCALL test_io_stream(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();
    INI_SetString(ini, "Test", "key", "value");

    // Save to a dynamic memory stream.
    SDL_IOStream* out = SDL_IOFromDynamicMem();
    TEST(out != NULL, "create dynamic mem IOStream");
    TEST(INI_Save_IO(ini, out, false) == true, "save to dynamic mem");

    // Seek back to start and load.
    SDL_SeekIO(out, 0, SDL_IO_SEEK_SET);
    SDL_ini* loaded = INI_Load_IO(out, true);
    TEST(loaded != NULL, "load from dynamic mem");
    if (loaded) {
        TEST_STR(INI_GetString(loaded, "Test", "key", "?"), "value", "IOStream round-trip");
        INI_Destroy(loaded);
    }

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_quoted_values(void* arg) {
    (void)arg;
    // Parse: double-quoted values should have quotes stripped.
    SDL_ini* ini = INI_LoadString(
        "[Quoted]\n"
        "plain = hello\n"
        "quoted = \"world\"\n"
        "spaced = \"  leading and trailing  \"\n"
        "empty = \"\"\n"
        "single_quote = \"only one side\n"
        "inner_quotes = \"she said \"hi\"\"\n"
        "multi = \"a\" b \"c\"\n"
        "escaped = \"say \\\"hi\\\"\"\n"
        "trailing_backslash = \"a\\\\\"\n"
        "unterminated = \"abc\\\"\n");
    TEST(ini != NULL, "parse quoted INI");

    if (ini) {
        // Unquoted value unchanged.
        TEST_STR(INI_GetString(ini, "Quoted", "plain", "?"), "hello", "unquoted value");

        // Simple quoted value: quotes stripped.
        TEST_STR(INI_GetString(ini, "Quoted", "quoted", "?"), "world", "simple quoted value");

        // Quoted value preserves inner whitespace.
        TEST_STR(INI_GetString(ini, "Quoted", "spaced", "?"), "  leading and trailing  ", "quoted preserves whitespace");

        // Empty quoted value.
        TEST_STR(INI_GetString(ini, "Quoted", "empty", "?"), "", "empty quoted value");

        // Only one side quoted: kept verbatim.
        TEST_STR(INI_GetString(ini, "Quoted", "single_quote", "?"), "\"only one side", "one-sided quote kept verbatim");

        // Not a single quoted string: kept verbatim.
        TEST_STR(INI_GetString(ini, "Quoted", "inner_quotes", "?"), "\"she said \"hi\"\"", "unescaped inner quotes kept verbatim");
        TEST_STR(INI_GetString(ini, "Quoted", "multi", "?"), "\"a\" b \"c\"", "multiple quoted strings kept verbatim");

        // Escaped quotes inside a single quoted string are decoded.
        TEST_STR(INI_GetString(ini, "Quoted", "escaped", "?"), "say \"hi\"", "escaped inner quotes decoded");
        TEST_STR(INI_GetString(ini, "Quoted", "trailing_backslash", "?"), "a\\", "escaped trailing backslash decoded");

        // Closing quote is escaped, so the string is unterminated: kept verbatim.
        TEST_STR(INI_GetString(ini, "Quoted", "unterminated", "?"), "\"abc\\\"", "escaped closing quote kept verbatim");

        INI_Destroy(ini);
    }

    // Round-trip: values with leading/trailing whitespace get auto-quoted.
    SDL_ini* ini2 = INI_Create();
    INI_SetString(ini2, "RT", "normal", "abc");
    INI_SetString(ini2, "RT", "spaces", "  padded  ");
    INI_SetString(ini2, "RT", "empty", "");
    // Values that are themselves quoted or contain quotes/backslashes must
    // round-trip exactly (regression: previously silently lost the quotes).
    INI_SetString(ini2, "RT", "literal_quotes", "\"quoted\"");
    INI_SetString(ini2, "RT", "inner_quote", "she said \"hi\"");
    INI_SetString(ini2, "RT", "backslash", "C:\\path\\file");
    INI_SetString(ini2, "RT", "multi_quoted", "\"a\" b \"c\"");
    INI_SetString(ini2, "RT", "trailing_backslash", "dir\\");

    const char* path = "test_quoted_rt.ini";
    TEST(INI_Save(ini2, path) == true, "save quoted round-trip");
    INI_Destroy(ini2);

    SDL_ini* loaded = INI_Load(path);
    TEST(loaded != NULL, "load quoted round-trip");
    if (loaded) {
        TEST_STR(INI_GetString(loaded, "RT", "normal", "?"), "abc", "normal value round-trip");
        TEST_STR(INI_GetString(loaded, "RT", "spaces", "?"), "  padded  ", "whitespace value round-trip");
        TEST_STR(INI_GetString(loaded, "RT", "empty", "?"), "", "empty value round-trip");
        TEST_STR(INI_GetString(loaded, "RT", "literal_quotes", "?"), "\"quoted\"", "literal-quotes value round-trip");
        TEST_STR(INI_GetString(loaded, "RT", "inner_quote", "?"), "she said \"hi\"", "inner-quote value round-trip");
        TEST_STR(INI_GetString(loaded, "RT", "backslash", "?"), "C:\\path\\file", "backslash value round-trip");
        TEST_STR(INI_GetString(loaded, "RT", "multi_quoted", "?"), "\"a\" b \"c\"", "multi-quoted value round-trip");
        TEST_STR(INI_GetString(loaded, "RT", "trailing_backslash", "?"), "dir\\", "trailing backslash value round-trip");
        INI_Destroy(loaded);
    }
    SDL_RemovePath(path);
    return TEST_COMPLETED;
}

static int SDLCALL test_newline_values(void* arg) {
    (void)arg;
    // Values containing newlines/tabs must be escaped so they don't break the
    // file structure on reload.
    SDL_ini* ini = INI_Create();
    INI_SetString(ini, "Multi", "line", "first\nsecond");
    INI_SetString(ini, "Multi", "tabbed", "a\tb\tc");
    INI_SetString(ini, "Multi", "after", "sentinel");

    const char* path = "test_newline.ini";
    TEST(INI_Save(ini, path) == true, "save newline values");
    INI_Destroy(ini);

    SDL_ini* loaded = INI_Load(path);
    TEST(loaded != NULL, "load newline values");
    if (loaded) {
        Collector got;

        TEST_STR(INI_GetString(loaded, "Multi", "line", "?"), "first\nsecond", "newline value round-trip");
        TEST_STR(INI_GetString(loaded, "Multi", "tabbed", "?"), "a\tb\tc", "tab value round-trip");
        TEST_STR(INI_GetString(loaded, "Multi", "after", "?"), "sentinel", "value after newline value intact");

        // The embedded newline must not have created extra keys.
        got.count = 0;
        INI_EnumerateKeys(loaded, "Multi", collect_key, &got);
        TEST(got.count == 3, "newline did not split into extra keys");

        INI_Destroy(loaded);
    }
    SDL_RemovePath(path);
    return TEST_COMPLETED;
}

static int SDLCALL test_duplicate_keys(void* arg) {
    (void)arg;
    // A key repeated within one section collapses to a single entry with the
    // last value.
    SDL_ini* ini = INI_LoadString(
        "[Sec]\n"
        "key = first\n"
        "key = second\n"
        "key = third\n");
    TEST(ini != NULL, "load duplicate keys");

    if (ini) {
        Collector got;

        TEST_STR(INI_GetString(ini, "Sec", "key", "?"), "third", "duplicate key takes last value");

        got.count = 0;
        INI_EnumerateKeys(ini, "Sec", collect_key, &got);
        TEST(got.count == 1, "duplicate keys collapse to one entry");

        INI_Destroy(ini);
    }
    return TEST_COMPLETED;
}

static int SDLCALL test_comment_preservation(void* arg) {
    (void)arg;
    // Build an INI with comments and blank lines.
    const char* ini_text =
        "; Global header comment\n"
        "app = MyApp\n"
        "\n"
        "[Video]\n"
        "; Resolution settings\n"
        "width = 1920\n"
        "height = 1080\n"
        "\n"
        "# Flags\n"
        "fullscreen = true\n"
        "\n"
        "[Audio]\n"
        "; Volume from 0 to 100\n"
        "volume = 85\n";

    SDL_ini* ini = INI_LoadString(ini_text);
    TEST(ini != NULL, "load INI with comments");

    if (ini) {
        // Verify values are still correct.
        TEST_STR(INI_GetString(ini, NULL, "app", "?"), "MyApp", "global key with comments");
        TEST_STR(INI_GetString(ini, "Video", "width", "?"), "1920", "video width with comments");
        TEST(INI_GetBoolean(ini, "Video", "fullscreen", false) == true, "fullscreen with comments");
        TEST(INI_GetInt(ini, "Audio", "volume", 0) == 85, "volume with comments");

        // Save to a string and compare output.
        char* output = INI_SaveString(ini);
        TEST(output != NULL, "read back saved INI");

        if (output) {
            TEST(SDL_strlen(output) == SDL_strlen(ini_text), "output size matches");
            TEST(SDL_strcmp(output, ini_text) == 0, "round-trip preserves comments and blanks");
            if (SDL_strcmp(output, ini_text) != 0) {
                SDL_Log("  EXPECTED:\n%s", ini_text);
                SDL_Log("  GOT:\n%s", output);
            }
            SDL_free(output);
        }

        INI_Destroy(ini);
    }
    return TEST_COMPLETED;
}

static int SDLCALL test_comment_types(void* arg) {
    (void)arg;
    // Both ; and # comments are preserved.
    const char* ini_text =
        "; semicolon comment\n"
        "# hash comment\n"
        "\n"
        "[Sec]\n"
        "key = val\n";

    SDL_ini* ini = INI_LoadString(ini_text);
    TEST(ini != NULL, "parse both comment types");

    if (ini) {
        // Save and verify both comment styles are preserved.
        char* output = INI_SaveString(ini);
        if (output) {
            TEST(SDL_strcmp(output, ini_text) == 0, "both comment styles round-trip");
            SDL_free(output);
        }
        INI_Destroy(ini);
    }
    return TEST_COMPLETED;
}

/* Check that saving ini produces exactly the expected text. */
static void check_saved(SDL_ini* ini, const char* expected, const char* msg) {
    char* output = INI_SaveString(ini);
    TEST_STR(output, expected, msg);
    SDL_free(output);
}

/* Check that INI_GetComment returns the expected text, or NULL. */
static void check_comment(const SDL_ini* ini, const char* section, const char* key, const char* expected, const char* msg) {
    char* comment = INI_GetComment(ini, section, key);
    if (expected) {
        TEST_STR(comment, expected, msg);
    }
    else {
        TEST(comment == NULL, msg);
    }
    SDL_free(comment);
}

static int SDLCALL test_set_comment_key(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_LoadString(
        "[Video]\n"
        "; Old width comment\n"
        "# second line\n"
        "width = 1920\n"
        "; height comment\n"
        "\n"
        "height = 1080\n");
    TEST(ini != NULL, "load INI with key comments");
    if (!ini) {
        return TEST_COMPLETED;
    }

    check_comment(ini, "Video", "width", "Old width comment\nsecond line", "get loaded comment block");
    check_comment(ini, "video", "WIDTH", "Old width comment\nsecond line", "get comment is case-insensitive");
    check_comment(ini, "Video", "height", NULL, "blank line breaks the block");

    // Replace an existing block.
    TEST(INI_SetComment(ini, "Video", "width", "Screen width") == true, "replace comment above key");
    check_saved(ini, "[Video]\n"
                     "; Screen width\n"
                     "width = 1920\n"
                     "; height comment\n"
                     "\n"
                     "height = 1080\n",
                "replaced comment saves");

    // Add a comment where there was none; the block past the blank line stays.
    TEST(INI_SetComment(ini, "Video", "height", "Screen height") == true, "add comment above key");
    check_saved(ini, "[Video]\n"
                     "; Screen width\n"
                     "width = 1920\n"
                     "; height comment\n"
                     "\n"
                     "; Screen height\n"
                     "height = 1080\n",
                "added comment saves");

    // Remove with NULL and with "".
    TEST(INI_SetComment(ini, "Video", "width", NULL) == true, "remove comment with NULL");
    TEST(INI_SetComment(ini, "Video", "height", "") == true, "remove comment with empty string");
    check_saved(ini, "[Video]\n"
                     "width = 1920\n"
                     "; height comment\n"
                     "\n"
                     "height = 1080\n",
                "removed comments save");
    check_comment(ini, "Video", "width", NULL, "no comment after removal");

    // A comment on a key set in code.
    SDL_ini* created = INI_Create();
    INI_SetString(created, NULL, "title", "My Game");
    INI_SetInt(created, "Audio", "volume", 75);
    TEST(INI_SetComment(created, NULL, "title", "The window title") == true, "comment on global key");
    TEST(INI_SetComment(created, "Audio", "volume", "From 0 to 100") == true, "comment on section key");
    check_saved(created, "; The window title\n"
                         "title = My Game\n"
                         "\n"
                         "[Audio]\n"
                         "; From 0 to 100\n"
                         "volume = 75\n",
                "comments on created keys save");
    // Without a blank line between them, the section comment is the first key's comment.
    check_comment(created, "Audio", NULL, "From 0 to 100", "section comment shares the first key's block");
    INI_Destroy(created);

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_set_comment_section(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_LoadString(
        "; File header\n"
        "\n"
        "app = MyApp\n"
        "\n"
        "[Video]\n"
        "; Video settings\n"
        "\n"
        "width = 1920\n");
    TEST(ini != NULL, "load INI with section comments");
    if (!ini) {
        return TEST_COMPLETED;
    }

    check_comment(ini, NULL, NULL, "File header", "get file-top comment");
    check_comment(ini, "", NULL, "File header", "empty section name is global");
    check_comment(ini, "Video", NULL, "Video settings", "get section-top comment");
    check_comment(ini, "Video", "width", NULL, "section comment is not the key comment");

    TEST(INI_SetComment(ini, NULL, NULL, "Settings file") == true, "replace file-top comment");
    TEST(INI_SetComment(ini, "Video", NULL, "Display options") == true, "replace section-top comment");
    check_saved(ini, "; Settings file\n"
                     "\n"
                     "app = MyApp\n"
                     "\n"
                     "[Video]\n"
                     "; Display options\n"
                     "\n"
                     "width = 1920\n",
                "replaced section comments save");

    // Creates the section when it doesn't exist.
    TEST(INI_SetComment(ini, "Audio", NULL, "Sound options") == true, "comment creates section");
    INI_SetInt(ini, "Audio", "volume", 75);
    check_saved(ini, "; Settings file\n"
                     "\n"
                     "app = MyApp\n"
                     "\n"
                     "[Video]\n"
                     "; Display options\n"
                     "\n"
                     "width = 1920\n"
                     "\n"
                     "[Audio]\n"
                     "; Sound options\n"
                     "volume = 75\n",
                "created section with comment saves");

    // Removing from a missing section is a no-op that doesn't create it.
    TEST(INI_SetComment(ini, "Missing", NULL, NULL) == true, "remove from missing section succeeds");
    TEST(INI_GetSectionCount(ini) == 3, "removing does not create a section");

    TEST(INI_SetComment(ini, NULL, NULL, NULL) == true, "remove file-top comment");
    TEST(INI_SetComment(ini, "Video", NULL, "") == true, "remove section-top comment");
    check_comment(ini, NULL, NULL, NULL, "no file-top comment after removal");
    check_saved(ini, "\n"
                     "app = MyApp\n"
                     "\n"
                     "[Video]\n"
                     "\n"
                     "width = 1920\n"
                     "\n"
                     "[Audio]\n"
                     "; Sound options\n"
                     "volume = 75\n",
                "removed section comments save");
    INI_Destroy(ini);

    // A file-top comment on a fresh INI.
    ini = INI_Create();
    TEST(INI_SetComment(ini, NULL, NULL, "Header") == true, "file-top comment on empty INI");
    INI_SetString(ini, NULL, "a", "1");
    check_saved(ini, "; Header\na = 1\n", "file-top comment on empty INI saves");
    INI_Destroy(ini);

    return TEST_COMPLETED;
}

static int SDLCALL test_set_comment_multiline(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();
    INI_SetString(ini, "Sec", "key", "value");

    TEST(INI_SetComment(ini, "Sec", "key", "First\n\nThird  \r\n; raw\r# hash\n") == true, "set multi-line comment");
    const char* expected =
        "[Sec]\n"
        "; First\n"
        ";\n"
        "; Third\n"
        "; raw\n"
        "# hash\n"
        "key = value\n";
    check_saved(ini, expected, "multi-line comment saves");
    check_comment(ini, "Sec", "key", "First\n\nThird\nraw\nhash", "get multi-line comment");

    // Comments can't inject sections or keys.
    TEST(INI_SetComment(ini, "Sec", "key", "x\n[Evil]\r\nevil = 1\rk=v") == true, "set comment with INI syntax");
    char* output = INI_SaveString(ini);
    TEST(output != NULL, "save comment with INI syntax");
    if (output) {
        TEST_STR(output, "[Sec]\n"
                         "; x\n"
                         "; [Evil]\n"
                         "; evil = 1\n"
                         "; k=v\n"
                         "key = value\n",
                 "INI syntax in comments is commented out");

        // Reload and check the comments round-trip.
        SDL_ini* loaded = INI_LoadString(output);
        TEST(loaded != NULL, "reload commented INI");
        if (loaded) {
            TEST(INI_GetSectionCount(loaded) == 1, "no injected section");
            TEST(INI_GetKeyCount(loaded, "Sec") == 1, "no injected keys");
            check_comment(loaded, "Sec", "key", "x\n[Evil]\nevil = 1\nk=v", "reloaded key comment");
            INI_Destroy(loaded);
        }
        SDL_free(output);
    }
    INI_Destroy(ini);

    // Round-trip through a CRLF file.
    ini = INI_LoadString("[Sec]\r\nkey = value\r\n");
    TEST(ini != NULL, "load CRLF INI");
    if (ini) {
        TEST(INI_SetComment(ini, "Sec", "key", "one\r\ntwo") == true, "set comment on CRLF INI");
        check_saved(ini, "[Sec]\r\n; one\r\n; two\r\nkey = value\r\n", "CRLF comment saves");
        INI_Destroy(ini);
    }

    return TEST_COMPLETED;
}

static int SDLCALL test_set_comment_errors(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();
    INI_SetString(ini, "Sec", "key", "value");

    // Missing key or section.
    SDL_ClearError();
    TEST(INI_SetComment(ini, "Sec", "missing", "text") == false, "missing key returns false");
    TEST(SDL_GetError()[0] != '\0', "missing key sets an error");
    SDL_ClearError();
    TEST(INI_SetComment(ini, "Nope", "key", "text") == false, "missing section with key returns false");
    TEST(SDL_GetError()[0] != '\0', "missing section with key sets an error");
    TEST(INI_GetSectionCount(ini) == 1, "missing key does not create a section");
    check_comment(ini, "Sec", "missing", NULL, "get missing key is NULL");
    check_comment(ini, "Nope", NULL, NULL, "get missing section is NULL");
    check_comment(ini, "Sec", "key", NULL, "get key without comment is NULL");

    // NULL arguments.
    SDL_ClearError();
    TEST(INI_SetComment(NULL, "Sec", "key", "text") == false, "SetComment NULL ini returns false");
    TEST(SDL_GetError()[0] != '\0', "SetComment NULL ini sets an error");
    TEST(INI_GetComment(NULL, "Sec", "key") == NULL, "GetComment NULL ini returns NULL");

    // Invalid section names are rejected when creating a section.
    SDL_ClearError();
    TEST(INI_SetComment(ini, "bad]name", NULL, "text") == false, "invalid section name returns false");
    TEST(SDL_GetError()[0] != '\0', "invalid section name sets an error");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_set_comment_dirty(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_LoadString("[Sec]\n; note\nkey = value\n");
    TEST(ini != NULL, "load INI");
    if (!ini) {
        return TEST_COMPLETED;
    }
    TEST(INI_IsDirty(ini) == false, "loaded INI is clean");

    TEST(INI_SetComment(ini, "Sec", "key", "note") == true, "set unchanged comment");
    TEST(INI_IsDirty(ini) == false, "unchanged comment leaves INI clean");
    TEST(INI_SetComment(ini, "Sec", "missing", "note") == false, "set comment on missing key");
    TEST(INI_IsDirty(ini) == false, "failed set leaves INI clean");

    TEST(INI_SetComment(ini, "Sec", "key", "changed") == true, "change comment");
    TEST(INI_IsDirty(ini) == true, "changed comment marks dirty");
    INI_SetDirty(ini, false);

    TEST(INI_SetComment(ini, "Sec", "key", NULL) == true, "remove comment");
    TEST(INI_IsDirty(ini) == true, "removed comment marks dirty");
    INI_SetDirty(ini, false);

    TEST(INI_SetComment(ini, "Sec", "key", NULL) == true, "remove missing comment");
    TEST(INI_IsDirty(ini) == false, "removing nothing leaves INI clean");

    // Section comments.
    TEST(INI_SetComment(ini, "Missing", NULL, NULL) == true, "remove comment from missing section");
    TEST(INI_IsDirty(ini) == false, "removing from a missing section leaves INI clean");
    TEST(INI_SetComment(ini, "Sec", NULL, "header") == true, "add section comment");
    TEST(INI_IsDirty(ini) == true, "added section comment marks dirty");
    INI_SetDirty(ini, false);
    TEST(INI_SetComment(ini, "Sec", NULL, "header\n") == true, "set unchanged section comment");
    TEST(INI_IsDirty(ini) == false, "unchanged section comment leaves INI clean");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_null_section(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    // NULL section stores keys at the top level.
    INI_SetString(ini, NULL, "key1", "val1");
    INI_SetString(ini, NULL, "key2", "val2");
    INI_SetString(ini, "Named", "key3", "val3");

    TEST_STR(INI_GetString(ini, NULL, "key1", "?"), "val1", "NULL section get");
    TEST_STR(INI_GetString(ini, "", "key1", "?"), "val1", "empty-string section get (same as NULL)");

    // Save and verify global keys appear at top without a header.
    char* output = INI_SaveString(ini);
    if (output) {
        // Output should start with keys, not a section header.
        TEST(SDL_strncmp(output, "key1 = val1\n", 12) == 0, "global keys at top of file");
        TEST(SDL_strstr(output, "[Named]") != NULL, "named section present");
        SDL_free(output);
    }

    // Delete from NULL section.
    TEST(INI_RemoveKey(ini, NULL, "key1") == true, "delete from NULL section");
    TEST_STR(INI_GetString(ini, NULL, "key1", "gone"), "gone", "deleted NULL-section key returns default");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_has_key(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    INI_SetString(ini, "Sec", "exists", "value");
    INI_SetString(ini, NULL, "global", "gv");

    TEST(INI_HasKey(ini, "Sec", "exists") == true, "existing key found");
    TEST(INI_HasKey(ini, "Sec", "missing") == false, "missing key not found");
    TEST(INI_HasKey(ini, "NoSuch", "exists") == false, "missing section not found");
    TEST(INI_HasKey(ini, NULL, "global") == true, "global section key found");
    TEST(INI_HasKey(ini, NULL, "nope") == false, "global section missing key");
    TEST(INI_HasKey(NULL, "Sec", "exists") == false, "NULL ini returns false");
    TEST(INI_HasKey(ini, "Sec", NULL) == false, "NULL key returns false");

    INI_SetString(ini, "Sec", "exists", "updated");
    TEST(INI_HasKey(ini, "Sec", "exists") == true, "key still found after update");

    INI_RemoveKey(ini, "Sec", "exists");
    TEST(INI_HasKey(ini, "Sec", "exists") == false, "key gone after removal");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_has_section(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    INI_SetString(ini, "Sec", "exists", "value");
    INI_SetString(ini, NULL, "global", "gv");

    TEST(INI_HasSection(ini, "Sec") == true, "existing section found");
    TEST(INI_HasSection(ini, "NoSuch") == false, "missing section not found");
    TEST(INI_HasSection(ini, "sec") == true, "section lookup is case-insensitive");
    TEST(INI_HasSection(ini, NULL) == true, "global section found");
    TEST(INI_HasSection(ini, "") == true, "global section found via empty string");
    TEST(INI_HasSection(NULL, "Sec") == false, "NULL ini returns false");

    INI_RemoveSection(ini, "Sec");
    TEST(INI_HasSection(ini, "Sec") == false, "section gone after removal");

    INI_Destroy(ini);

    // A section that holds only comments/blank lines is not "present".
    ini = INI_LoadString("[Empty]\n; just a comment\n\n[Real]\nkey = value\n");
    TEST(INI_HasSection(ini, "Empty") == false, "comment-only section not present");
    TEST(INI_HasSection(ini, "Real") == true, "section with a key is present");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_version(void* arg) {
    (void)arg;
    int ver = INI_GetVersion();
    TEST(ver > 0, "INI_GetVersion returns positive value");
    TEST(ver == SDL_INI_VERSION, "INI_GetVersion matches SDL_INI_VERSION macro");
    TEST(SDL_INI_MAJOR_VERSION >= 1, "major version is >= 1");
    TEST(SDL_INI_MINOR_VERSION >= 1, "minor version is >= 1");
    TEST(SDL_INI_MICRO_VERSION >= 0, "micro version is >= 0");
    TEST(SDL_INI_VERSION_ATLEAST(1, 0, 0), "version at least 1.0.0");
    TEST(!SDL_INI_VERSION_ATLEAST(2, 0, 0), "version not at least 2.0.0");
    return TEST_COMPLETED;
}

static int SDLCALL test_crlf(void* arg) {
    (void)arg;

    // Load a CRLF-encoded string and verify values parse correctly.
    SDL_ini* ini = INI_LoadString("[Section]\r\nkey = value\r\nnum = 42\r\n");
    TEST(ini != NULL, "parse CRLF input");
    if (ini) {
        TEST_STR(INI_GetString(ini, "Section", "key", "?"), "value", "CRLF value parsed");
        TEST(INI_GetInt(ini, "Section", "num", 0) == 42, "CRLF int parsed");

        // Save and verify output uses CRLF.
        SDL_IOStream* out = SDL_IOFromDynamicMem();
        TEST(INI_Save_IO(ini, out, false) == true, "save CRLF");
        size_t len = (size_t)SDL_TellIO(out);
        SDL_SeekIO(out, 0, SDL_IO_SEEK_SET);
        char* buf = (char*)SDL_malloc(len + 1);
        SDL_ReadIO(out, buf, len);
        buf[len] = '\0';
        SDL_CloseIO(out);

        TEST(SDL_strstr(buf, "\r\n") != NULL, "output contains CRLF");
        TEST(buf[len - 1] == '\n' && buf[len - 2] == '\r', "lines end with CRLF");

        // Reload the CRLF output and verify round-trip.
        SDL_ini* reloaded = INI_LoadString(buf);
        TEST(reloaded != NULL, "reload CRLF output");
        if (reloaded) {
            TEST_STR(INI_GetString(reloaded, "Section", "key", "?"), "value", "CRLF round-trip");
            INI_Destroy(reloaded);
        }
        SDL_free(buf);
        INI_Destroy(ini);
    }

    // LF-only input should save with LF.
    ini = INI_LoadString("[Section]\nkey = value\n");
    TEST(ini != NULL, "parse LF input");
    if (ini) {
        SDL_IOStream* out = SDL_IOFromDynamicMem();
        INI_Save_IO(ini, out, false);
        size_t len = (size_t)SDL_TellIO(out);
        SDL_SeekIO(out, 0, SDL_IO_SEEK_SET);
        char* buf = (char*)SDL_malloc(len + 1);
        SDL_ReadIO(out, buf, len);
        buf[len] = '\0';
        SDL_CloseIO(out);

        TEST(SDL_strstr(buf, "\r\n") == NULL, "LF input produces LF output");
        SDL_free(buf);
        INI_Destroy(ini);
    }

    return TEST_COMPLETED;
}

static int SDLCALL test_utf8_bom(void* arg) {
    (void)arg;

    // A leading UTF-8 BOM should be skipped so the first line parses.
    SDL_ini* ini = INI_LoadString("\xEF\xBB\xBF[S]\nk=v\n");
    TEST(ini != NULL, "parse BOM-prefixed input");
    if (ini) {
        TEST(INI_HasSection(ini, "S"), "section after BOM exists");
        TEST_STR(INI_GetString(ini, "S", "k", "?"), "v", "key lands in section after BOM");
        TEST(!INI_HasKey(ini, NULL, "k"), "key not in global section");
        INI_Destroy(ini);
    }

    // A BOM before a global key should not become part of the key name.
    ini = INI_LoadString("\xEF\xBB\xBFkey=value\n");
    TEST(ini != NULL, "parse BOM-prefixed global key");
    if (ini) {
        TEST_STR(INI_GetString(ini, NULL, "key", "?"), "value", "global key after BOM");
        INI_Destroy(ini);
    }

    return TEST_COMPLETED;
}

static int SDLCALL test_cr_only(void* arg) {
    (void)arg;

    // Lone CR (classic Mac) line endings split lines.
    SDL_ini* ini = INI_LoadString("a=1\rb=2\r[Section]\rkey = value\r");
    TEST(ini != NULL, "parse CR-only input");
    if (ini) {
        TEST_STR(INI_GetString(ini, NULL, "a", "?"), "1", "CR-only a parsed");
        TEST_STR(INI_GetString(ini, NULL, "b", "?"), "2", "CR-only b parsed");
        TEST_STR(INI_GetString(ini, "Section", "key", "?"), "value", "CR-only section key parsed");

        // Save and reload round-trips the values.
        char* str = INI_SaveString(ini);
        TEST(str != NULL, "save CR-only input");
        if (str) {
            SDL_ini* reloaded = INI_LoadString(str);
            TEST(reloaded != NULL, "reload CR-only output");
            if (reloaded) {
                TEST_STR(INI_GetString(reloaded, NULL, "b", "?"), "2", "CR-only round-trip");
                INI_Destroy(reloaded);
            }
            SDL_free(str);
        }
        INI_Destroy(ini);
    }

    // Line numbers count lone CRs and CRLF pairs as single line breaks.
    SDL_ClearError();
    TEST(INI_LoadString("a=1\rb=2\r[bad\r") == NULL, "CR-only parse error");
    TEST(SDL_strstr(SDL_GetError(), "line 3") != NULL, "CR-only error reports line 3");
    SDL_ClearError();
    TEST(INI_LoadString("a=1\r\nb=2\r\n[bad\r\n") == NULL, "CRLF parse error");
    TEST(SDL_strstr(SDL_GetError(), "line 3") != NULL, "CRLF error reports line 3");

    return TEST_COMPLETED;
}

static int SDLCALL test_merge(void* arg) {
    (void)arg;

    SDL_ini* a = INI_LoadString("[S1]\nk1 = v1\nk2 = v2\n[S2]\nx = 10\n");
    SDL_ini* b = INI_LoadString("[S1]\nk2 = overwritten\nk3 = new\n[S3]\ny = 20\n");
    TEST(a != NULL && b != NULL, "parse merge inputs");

    TEST(INI_Merge(a, b) == true, "merge succeeds");

    // Existing key preserved.
    TEST_STR(INI_GetString(a, "S1", "k1", "?"), "v1", "k1 preserved");
    // Duplicate key overwritten by src.
    TEST_STR(INI_GetString(a, "S1", "k2", "?"), "overwritten", "k2 overwritten");
    // New key added.
    TEST_STR(INI_GetString(a, "S1", "k3", "?"), "new", "k3 added");
    // Original section preserved.
    TEST(INI_GetInt(a, "S2", "x", 0) == 10, "S2.x preserved");
    // New section added.
    TEST(INI_GetInt(a, "S3", "y", 0) == 20, "S3.y added");

    INI_Destroy(a);
    INI_Destroy(b);

    // NULL safety.
    TEST(INI_Merge(NULL, NULL) == false, "Merge(NULL,NULL) fails");

    // Merge_IO via dynamic mem.
    a = INI_Create();
    INI_SetString(a, "A", "key", "original");
    const char* src_text = "[A]\nkey = merged\nnew = yes\n";
    SDL_IOStream* io = SDL_IOFromConstMem(src_text, SDL_strlen(src_text));
    TEST(INI_Merge_IO(a, io, true) == true, "Merge_IO succeeds");
    TEST_STR(INI_GetString(a, "A", "key", "?"), "merged", "Merge_IO overwrites");
    TEST_STR(INI_GetString(a, "A", "new", "?"), "yes", "Merge_IO adds key");
    INI_Destroy(a);

    return TEST_COMPLETED;
}

static int SDLCALL test_dirty_flag(void* arg) {
    (void)arg;

    // Fresh and loaded INIs start clean.
    SDL_ini* ini = INI_Create();
    TEST(INI_IsDirty(ini) == false, "new INI is not dirty");
    TEST(INI_IsDirty(NULL) == false, "IsDirty(NULL) is false");

    // SetString marks dirty.
    INI_SetString(ini, "s", "k", "v");
    TEST(INI_IsDirty(ini) == true, "dirty after SetString");

    // Manual clear.
    INI_SetDirty(ini, false);
    TEST(INI_IsDirty(ini) == false, "clean after SetDirty(false)");

    // Updating existing key marks dirty.
    INI_SetString(ini, "s", "k", "v2");
    TEST(INI_IsDirty(ini) == true, "dirty after update");
    INI_SetDirty(ini, false);

    // SetInt marks dirty.
    INI_SetInt(ini, "s", "n", 42);
    TEST(INI_IsDirty(ini) == true, "dirty after SetInt");
    INI_SetDirty(ini, false);

    // RemoveKey marks dirty.
    INI_RemoveKey(ini, "s", "n");
    TEST(INI_IsDirty(ini) == true, "dirty after RemoveKey");
    INI_SetDirty(ini, false);

    // RemoveSection marks dirty.
    INI_RemoveSection(ini, "s");
    TEST(INI_IsDirty(ini) == true, "dirty after RemoveSection");

    INI_Destroy(ini);

    // Loaded INI starts clean.
    ini = INI_LoadString("[Test]\nkey = value\n");
    TEST(ini != NULL, "load INI");
    if (ini) {
        TEST(INI_IsDirty(ini) == false, "loaded INI is not dirty");
        INI_Destroy(ini);
    }

    // SetDirty(NULL) doesn't crash.
    INI_SetDirty(NULL, true);

    return TEST_COMPLETED;
}

static int SDLCALL test_save_string(void* arg) {
    (void)arg;

    // NULL returns NULL.
    TEST(INI_SaveString(NULL) == NULL, "INI_SaveString(NULL) returns NULL");

    // Round-trip through SaveString/LoadString.
    SDL_ini* ini = INI_Create();
    INI_SetString(ini, NULL, "app", "test");
    INI_SetString(ini, "Video", "width", "1920");
    INI_SetInt(ini, "Audio", "volume", 85);

    char* str = INI_SaveString(ini);
    TEST(str != NULL, "INI_SaveString returns non-NULL");
    INI_Destroy(ini);

    if (str) {
        SDL_ini* loaded = INI_LoadString(str);
        TEST(loaded != NULL, "reload from SaveString");
        if (loaded) {
            TEST_STR(INI_GetString(loaded, NULL, "app", "?"), "test", "global key round-trip");
            TEST_STR(INI_GetString(loaded, "Video", "width", "?"), "1920", "section key round-trip");
            TEST(INI_GetInt(loaded, "Audio", "volume", 0) == 85, "int value round-trip");
            INI_Destroy(loaded);
        }
        SDL_free(str);
    }

    // Empty INI produces a valid (possibly empty) string.
    ini = INI_Create();
    str = INI_SaveString(ini);
    TEST(str != NULL, "INI_SaveString on empty INI");
    if (str) {
        SDL_free(str);
    }
    INI_Destroy(ini);

    return TEST_COMPLETED;
}

static bool SDLCALL storage_not_ready(void* userdata) {
    (void)userdata;
    return false;
}

static int SDLCALL test_storage(void* arg) {
    (void)arg;
    const char* dir = "test_storage/";
    TEST(SDL_CreateDirectory(dir), "create storage directory");
    SDL_Storage* storage = SDL_OpenFileStorage(dir);
    TEST(storage != NULL, "open file storage");
    if (!storage) {
        SDL_RemovePath(dir);
        return TEST_ABORTED;
    }

    SDL_ini* ini = INI_Create();
    INI_SetString(ini, NULL, "app", "test");
    INI_SetString(ini, "Video", "width", "1920");
    INI_SetInt(ini, "Audio", "volume", 85);

    // NULL arguments.
    TEST(INI_LoadStorage(NULL, "settings.ini") == NULL, "LoadStorage NULL storage fails");
    TEST(INI_LoadStorage(storage, NULL) == NULL, "LoadStorage NULL path fails");
    TEST(!INI_SaveStorage(NULL, storage, "settings.ini"), "SaveStorage NULL ini fails");
    TEST(!INI_SaveStorage(ini, NULL, "settings.ini"), "SaveStorage NULL storage fails");
    TEST(!INI_SaveStorage(ini, storage, NULL), "SaveStorage NULL path fails");

    // Missing file.
    SDL_ClearError();
    TEST(INI_LoadStorage(storage, "missing.ini") == NULL, "LoadStorage missing file fails");
    TEST(SDL_GetError()[0] != '\0', "LoadStorage missing file sets an error");

    // A failed write keeps the dirty flag.
    TEST(!INI_SaveStorage(ini, storage, "no/such/dir/settings.ini"), "SaveStorage into missing directory fails");
    TEST(INI_IsDirty(ini), "failed SaveStorage keeps dirty flag");

    // Round-trip.
    TEST(INI_SaveStorage(ini, storage, "settings.ini"), "SaveStorage succeeds");
    TEST(!INI_IsDirty(ini), "SaveStorage clears dirty flag");
    INI_Destroy(ini);

    SDL_ini* loaded = INI_LoadStorage(storage, "settings.ini");
    TEST(loaded != NULL, "LoadStorage succeeds");
    if (loaded) {
        TEST_STR(INI_GetString(loaded, NULL, "app", "?"), "test", "global key round-trip");
        TEST_STR(INI_GetString(loaded, "Video", "width", "?"), "1920", "section key round-trip");
        TEST(INI_GetInt(loaded, "Audio", "volume", 0) == 85, "int value round-trip");
        TEST(!INI_IsDirty(loaded), "loaded INI is not dirty");
        INI_Destroy(loaded);
    }

    // An empty file loads as an empty INI.
    TEST(SDL_WriteStorageFile(storage, "empty.ini", "", 0), "write empty file");
    loaded = INI_LoadStorage(storage, "empty.ini");
    TEST(loaded != NULL, "LoadStorage empty file succeeds");
    TEST(INI_GetSectionCount(loaded) == 0, "empty file has no sections");
    INI_Destroy(loaded);

    SDL_RemoveStoragePath(storage, "settings.ini");
    SDL_RemoveStoragePath(storage, "empty.ini");
    SDL_CloseStorage(storage);
    TEST(SDL_RemovePath(dir), "remove storage directory");

    // Storage that is not ready.
    SDL_StorageInterface iface;
    SDL_INIT_INTERFACE(&iface);
    iface.ready = storage_not_ready;
    storage = SDL_OpenStorage(&iface, NULL);
    TEST(storage != NULL, "open custom storage");
    if (storage) {
        ini = INI_Create();
        INI_SetString(ini, "s", "k", "v");
        TEST(INI_LoadStorage(storage, "settings.ini") == NULL, "LoadStorage fails when not ready");
        TEST(!INI_SaveStorage(ini, storage, "settings.ini"), "SaveStorage fails when not ready");
        TEST(INI_IsDirty(ini), "not-ready SaveStorage keeps dirty flag");
        INI_Destroy(ini);
        SDL_CloseStorage(storage);
    }

    return TEST_COMPLETED;
}

static int SDLCALL test_pref(void* arg) {
    (void)arg;
    const char* org = "SDL_ini_test_org";
    const char* app = "SDL_ini_test_pref";

    SDL_ini* ini = INI_Create();
    INI_SetString(ini, "Video", "width", "1920");

    // NULL arguments.
    TEST(INI_LoadPref(org, app, NULL) == NULL, "LoadPref NULL file fails");
    TEST(!INI_SavePref(NULL, org, app, "settings.ini"), "SavePref NULL ini fails");
    TEST(!INI_SavePref(ini, org, app, NULL), "SavePref NULL file fails");
    TEST(INI_LoadPref(org, app, "missing.ini") == NULL, "LoadPref missing file fails");

    // Round-trip.
    TEST(INI_SavePref(ini, org, app, "settings.ini"), "SavePref succeeds");
    TEST(!INI_IsDirty(ini), "SavePref clears dirty flag");
    INI_Destroy(ini);

    SDL_ini* loaded = INI_LoadPref(org, app, "settings.ini");
    TEST(loaded != NULL, "LoadPref succeeds");
    TEST_STR(INI_GetString(loaded, "Video", "width", "?"), "1920", "pref round-trip");
    INI_Destroy(loaded);

    // Clean up the file, the app directory, then the org directory.
    char* pref = SDL_GetPrefPath(org, app);
    TEST(pref != NULL, "get pref path");
    if (pref) {
        char* file = NULL;
        if (SDL_asprintf(&file, "%ssettings.ini", pref) >= 0) {
            TEST(SDL_RemovePath(file), "remove pref file");
            SDL_free(file);
        }
        size_t len = SDL_strlen(pref);
        for (int level = 0; level < 2; ++level) {
            // Strip the trailing separator, remove the directory, then go up one.
            while (len > 0 && (pref[len - 1] == '/' || pref[len - 1] == '\\')) {
                pref[--len] = '\0';
            }
            TEST(SDL_RemovePath(pref), "remove pref directory");
            while (len > 0 && pref[len - 1] != '/' && pref[len - 1] != '\\') {
                pref[--len] = '\0';
            }
        }
        SDL_free(pref);
    }

    return TEST_COMPLETED;
}

static int SDLCALL test_loop_utilities(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();
    INI_SetString(ini, NULL, "global_key", "gv");
    INI_SetString(ini, "Alpha", "a1", "v1");
    INI_SetString(ini, "Alpha", "a2", "v2");
    INI_SetString(ini, "Beta", "b1", "v3");

    TEST(INI_GetSectionCount(ini) == 3, "GetSectionCount == 3");
    TEST(INI_GetSectionCount(NULL) == 0, "GetSectionCount(NULL) == 0");

    TEST_STR(INI_GetSection(ini, 0), "", "GetSection 0 is global");
    TEST_STR(INI_GetSection(ini, 1), "Alpha", "GetSection 1 is Alpha");
    TEST_STR(INI_GetSection(ini, 2), "Beta", "GetSection 2 is Beta");
    TEST(INI_GetSection(ini, 3) == NULL, "GetSection out-of-range is NULL");
    TEST(INI_GetSection(NULL, 0) == NULL, "GetSection(NULL ini) is NULL");

    TEST(INI_GetKeyCount(ini, "Alpha") == 2, "GetKeyCount Alpha == 2");
    TEST(INI_GetKeyCount(ini, NULL) == 1, "GetKeyCount global == 1");
    TEST(INI_GetKeyCount(ini, "NoSuch") == 0, "GetKeyCount missing == 0");
    TEST(INI_GetKeyCount(NULL, "Alpha") == 0, "GetKeyCount(NULL ini) == 0");

    TEST_STR(INI_GetKey(ini, "Alpha", 0), "a1", "GetKey Alpha 0 == a1");
    TEST_STR(INI_GetKey(ini, "Alpha", 1), "a2", "GetKey Alpha 1 == a2");
    TEST(INI_GetKey(ini, "Alpha", 2) == NULL, "GetKey out-of-range is NULL");
    TEST(INI_GetKey(NULL, "Alpha", 0) == NULL, "GetKey(NULL ini) is NULL");

    TEST_STR(INI_GetKeyValue(ini, "Alpha", 0), "v1", "GetKeyValue Alpha 0 == v1");
    TEST_STR(INI_GetKeyValue(ini, "Alpha", 1), "v2", "GetKeyValue Alpha 1 == v2");
    TEST(INI_GetKeyValue(ini, "Alpha", 2) == NULL, "GetKeyValue out-of-range is NULL");
    TEST(INI_GetKeyValue(NULL, "Alpha", 0) == NULL, "GetKeyValue(NULL ini) is NULL");

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_clone(void* arg) {
    (void)arg;

    // NULL returns NULL.
    TEST(INI_Clone(NULL) == NULL, "INI_Clone(NULL) returns NULL");

    // Build an INI with comments, blanks, multiple sections, and CRLF.
    SDL_ini* ini = INI_LoadString(
        "; header\r\n"
        "app = test\r\n"
        "\r\n"
        "[Video]\r\n"
        "width = 1920\r\n"
        "height = 1080\r\n");
    TEST(ini != NULL, "load source INI for clone");
    INI_SetDirty(ini, true);

    SDL_ini* clone = INI_Clone(ini);
    TEST(clone != NULL, "INI_Clone returns non-NULL");

    if (clone) {
        // All keys/values match.
        TEST_STR(INI_GetString(clone, NULL, "app", "?"), "test", "clone global key");
        TEST_STR(INI_GetString(clone, "Video", "width", "?"), "1920", "clone width");
        TEST_STR(INI_GetString(clone, "Video", "height", "?"), "1080", "clone height");

        // Dirty flag starts false.
        TEST(INI_IsDirty(clone) == false, "clone dirty flag is false");

        // CRLF flag preserved.
        char* str = INI_SaveString(clone);
        TEST(str != NULL, "clone SaveString");
        if (str) {
            TEST(SDL_strstr(str, "\r\n") != NULL, "clone preserves CRLF");
            SDL_free(str);
        }

        // Independence: modify clone, original unchanged.
        INI_SetString(clone, "Video", "width", "2560");
        TEST_STR(INI_GetString(ini, "Video", "width", "?"), "1920", "original unchanged after clone modified");
        TEST_STR(INI_GetString(clone, "Video", "width", "?"), "2560", "clone has new value");

        // Comments preserved via round-trip comparison.
        char* orig_str = INI_SaveString(ini);
        // Reset clone to match original for comparison.
        INI_Destroy(clone);
        clone = INI_Clone(ini);
        char* clone_str = INI_SaveString(clone);
        if (orig_str && clone_str) {
            TEST(SDL_strcmp(orig_str, clone_str) == 0, "clone serializes identically");
        }
        SDL_free(orig_str);
        SDL_free(clone_str);

        INI_Destroy(clone);
    }

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_global_after_named(void* arg) {
    (void)arg;

    SDL_ini* ini = INI_Create();
    INI_SetString(ini, "Video", "width", "1920");
    INI_SetString(ini, NULL, "app", "test");

    char* str = INI_SaveString(ini);
    TEST(str != NULL, "SaveString with global keys set after named section");
    INI_Destroy(ini);

    if (str) {
        SDL_ini* loaded = INI_LoadString(str);
        TEST(loaded != NULL, "reload global-after-named INI");
        if (loaded) {
            TEST_STR(INI_GetString(loaded, NULL, "app", "?"), "test", "global key stays global after reload");
            TEST(INI_HasKey(loaded, "Video", "app") == false, "global key not absorbed by named section");
            TEST_STR(INI_GetString(loaded, "Video", "width", "?"), "1920", "named section key survives reload");
            INI_Destroy(loaded);
        }
        SDL_free(str);
    }

    return TEST_COMPLETED;
}

static int SDLCALL test_clone_global_after_named(void* arg) {
    (void)arg;

    // When saving an INI, we need to have the globals appear first.
    SDL_ini* ini = INI_Create();
    INI_SetString(ini, "Video", "width", "1920");
    INI_SetString(ini, NULL, "app", "test");

    SDL_ini* clone = INI_Clone(ini);
    TEST(clone != NULL, "clone with global keys set after named section");
    if (clone) {
        TEST_STR(INI_GetString(clone, NULL, "app", "?"), "test", "clone keeps global key global");
        TEST(INI_HasKey(clone, "Video", "app") == false, "clone does not move global key into named section");
        TEST_STR(INI_GetString(clone, "Video", "width", "?"), "1920", "clone keeps named section key");
        INI_Destroy(clone);
    }

    INI_Destroy(ini);
    return TEST_COMPLETED;
}

static int SDLCALL test_invalid_names(void* arg) {
    (void)arg;
    SDL_ini* ini = INI_Create();

    // Keys that would reparse as other INI syntax are rejected.
    TEST(INI_SetString(ini, "s", "[x]", "1") == false, "key starting with '[' rejected");
    TEST(INI_SetString(ini, "s", ";note", "1") == false, "key starting with ';' rejected");
    TEST(INI_SetString(ini, "s", "#note", "1") == false, "key starting with '#' rejected");
    TEST(INI_SetString(ini, "s", "a=b", "1") == false, "key containing '=' rejected");
    TEST(INI_SetString(ini, "s", "a\nb", "1") == false, "key containing newline rejected");
    TEST(INI_SetString(ini, "s", "a\rb", "1") == false, "key containing carriage return rejected");

    // Keys with leading/trailing whitespace cannot round-trip (parser trims).
    TEST(INI_SetString(ini, "s", " key", "1") == false, "key with leading space rejected");
    TEST(INI_SetString(ini, "s", "key ", "1") == false, "key with trailing space rejected");
    TEST(INI_SetString(ini, "s", "\tkey", "1") == false, "key with leading tab rejected");

    // Section names that would break the header line are rejected.
    TEST(INI_SetString(ini, "a]b", "key", "1") == false, "section containing ']' rejected");
    TEST(INI_SetString(ini, "a\nb", "key", "1") == false, "section containing newline rejected");
    TEST(INI_SetString(ini, " sec", "key", "1") == false, "section with leading space rejected");
    TEST(INI_SetString(ini, "sec ", "key", "1") == false, "section with trailing space rejected");

    // The typed setters route through the same validation.
    TEST(INI_SetInt(ini, "s", "[x]", 1) == false, "SetInt rejects invalid key");
    TEST(INI_SetFloat(ini, "s", "a=b", 1.0f) == false, "SetFloat rejects invalid key");
    TEST(INI_SetDouble(ini, "a]b", "key", 1.0) == false, "SetDouble rejects invalid section");
    TEST(INI_SetBoolean(ini, "s", ";note", true) == false, "SetBoolean rejects invalid key");

    // Nothing was created by the failed calls.
    TEST(INI_HasSection(ini, "s") == false, "rejected set did not create section");
    TEST(INI_HasSection(ini, "a]b") == false, "rejected section name was not created");
    TEST(INI_GetSectionCount(ini) == 0, "no sections created by rejected sets");

    // Names that merely contain (not start with) comment chars, or contain
    // '[' / interior whitespace, are fine.
    TEST(INI_SetString(ini, "s", "a;b", "1") == true, "key with interior ';' accepted");
    TEST(INI_SetString(ini, "s", "a#b", "2") == true, "key with interior '#' accepted");
    TEST(INI_SetString(ini, "s", "a[b]", "3") == true, "key with interior '[' accepted");
    TEST(INI_SetString(ini, "s", "my key", "4") == true, "key with interior space accepted");
    TEST(INI_SetString(ini, "a[b", "key", "5") == true, "section containing '[' accepted");
    TEST(INI_SetString(ini, "a;b", "key", "6") == true, "section containing ';' accepted");

    // The valid names above round-trip through SaveString/LoadString.
    char* str = INI_SaveString(ini);
    TEST(str != NULL, "SaveString with valid unusual names");
    INI_Destroy(ini);
    if (str) {
        SDL_ini* loaded = INI_LoadString(str);
        TEST(loaded != NULL, "reload valid unusual names");
        if (loaded) {
            TEST_STR(INI_GetString(loaded, "s", "a;b", "?"), "1", "interior ';' key round-trip");
            TEST_STR(INI_GetString(loaded, "s", "a#b", "?"), "2", "interior '#' key round-trip");
            TEST_STR(INI_GetString(loaded, "s", "a[b]", "?"), "3", "interior '[' key round-trip");
            TEST_STR(INI_GetString(loaded, "s", "my key", "?"), "4", "interior space key round-trip");
            TEST_STR(INI_GetString(loaded, "a[b", "key", "?"), "5", "section with '[' round-trip");
            TEST_STR(INI_GetString(loaded, "a;b", "key", "?"), "6", "section with ';' round-trip");
            INI_Destroy(loaded);
        }
        SDL_free(str);
    }

    // Issue #50 repro: the malicious key is rejected, so reloading the saved
    // document does not conjure a bogus "x" section.
    ini = INI_Create();
    TEST(INI_SetString(ini, "safe", "[x]", "boom") == false, "issue #50 key rejected");
    INI_SetString(ini, "safe", "ok", "yes");
    str = INI_SaveString(ini);
    TEST(str != NULL, "SaveString after rejected set");
    INI_Destroy(ini);
    if (str) {
        SDL_ini* loaded = INI_LoadString(str);
        TEST(loaded != NULL, "reload after rejected set");
        if (loaded) {
            TEST(INI_HasSection(loaded, "x") == false, "no phantom section after reload");
            TEST_STR(INI_GetString(loaded, "safe", "ok", "?"), "yes", "valid key survives round-trip");
            INI_Destroy(loaded);
        }
        SDL_free(str);
    }

    return TEST_COMPLETED;
}

#define CASE(fn, desc)                   \
    &(const SDLTest_TestCaseReference) { \
        fn, #fn, desc, TEST_ENABLED      \
    }

static const SDLTest_TestCaseReference* iniTestCases[] = {
    CASE(test_version, "Version macros and INI_GetVersion"),
    CASE(test_create_destroy, "Create and destroy lifecycle"),
    CASE(test_set_get_string, "Set/get strings, sections, defaults"),
    CASE(test_set_get_int, "Set/get and parse integers"),
    CASE(test_get_uint32, "Get and parse unsigned 32-bit integers"),
    CASE(test_set_get_float, "Set/get and parse floats"),
    CASE(test_set_get_double, "Set/get and parse doubles"),
    CASE(test_set_get_boolean, "Set/get and parse booleans"),
    CASE(test_set_get_keycode, "Set/get and parse keycodes"),
    CASE(test_set_get_scancode, "Set/get and parse scancodes"),
    CASE(test_set_get_gamepad, "Set/get and parse gamepad buttons and axes"),
    CASE(test_set_get_color, "Set/get and parse colors"),
    CASE(test_set_get_points_rects, "Set/get and parse points and rectangles"),
    CASE(test_set_get_enum, "Set/get and parse enumerated names"),
    CASE(test_deletion, "Remove keys and sections"),
    CASE(test_enumeration, "Enumerate sections and keys"),
    CASE(test_callback_error_contracts, "Callback \"\" contract and remove error reporting"),
    CASE(test_save_and_load, "Save to and load from a file"),
    CASE(test_parse_edge_cases, "Parse whitespace/comment edge cases"),
    CASE(test_io_stream, "Save/load through an IOStream"),
    CASE(test_quoted_values, "Quoted value parsing and round-trip"),
    CASE(test_newline_values, "Escaped newline/tab values"),
    CASE(test_duplicate_keys, "Duplicate keys collapse to last"),
    CASE(test_comment_preservation, "Comments and blanks round-trip"),
    CASE(test_comment_types, "Both ; and # comment styles"),
    CASE(test_set_comment_key, "Set/get comments above keys"),
    CASE(test_set_comment_section, "Set/get section and file comments"),
    CASE(test_set_comment_multiline, "Multi-line comments and injection"),
    CASE(test_set_comment_errors, "Comment error handling"),
    CASE(test_set_comment_dirty, "Comment dirty flag tracking"),
    CASE(test_null_section, "NULL/global section handling"),
    CASE(test_has_key, "INI_HasKey"),
    CASE(test_has_section, "INI_HasSection"),
    CASE(test_crlf, "CRLF detection and round-trip"),
    CASE(test_utf8_bom, "Leading UTF-8 BOM is skipped"),
    CASE(test_cr_only, "Lone CR line endings"),
    CASE(test_merge, "Merge INI files"),
    CASE(test_dirty_flag, "Dirty flag tracking"),
    CASE(test_save_string, "INI_SaveString round-trip"),
    CASE(test_storage, "INI_LoadStorage/INI_SaveStorage round-trip"),
    CASE(test_pref, "INI_LoadPref/INI_SavePref round-trip"),
    CASE(test_loop_utilities, "Index-based loop utilities"),
    CASE(test_clone, "INI_Clone deep copy"),
    CASE(test_global_after_named, "Global keys set after named section round-trip"),
    CASE(test_clone_global_after_named, "Clone keeps global keys global"),
    CASE(test_invalid_names, "Reject unsafe key/section names"),
    NULL};

static SDLTest_TestSuiteReference iniSuite = {
    "INI",
    NULL,
    iniTestCases,
    NULL};

static SDLTest_TestSuiteReference* testSuites[] = {
    &iniSuite,
    NULL};

int main(int argc, char* argv[]) {
    SDLTest_CommonState* state;
    SDLTest_TestSuiteRunner* runner;
    int result;

    state = SDLTest_CommonCreateState(argv, 0);
    if (!state) {
        return 1;
    }

    /* Create the runner before parsing args so its CLI options are recognised. */
    runner = SDLTest_CreateTestSuiteRunner(state, testSuites);

    if (!SDLTest_CommonDefaultArgs(state, argc, argv)) {
        SDLTest_DestroyTestSuiteRunner(runner);
        SDLTest_CommonDestroyState(state);
        return 1;
    }

    result = SDLTest_ExecuteTestSuiteRunner(runner);

    SDLTest_DestroyTestSuiteRunner(runner);
    SDLTest_CommonDestroyState(state);
    return result;
}
