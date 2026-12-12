# SDL_ini

A lightweight, single-header C library for reading and writing **INI configuration files** with [SDL3](https://libsdl.org/).

## Features

- **Single-header**: Drop `SDL_ini.h` into your project
- **Pure SDL3**: Uses only SDL3 APIs (`SDL_malloc`, `SDL_IOStream`, `SDL_asprintf`, etc)
- **Typed Properties**: `String`, `Int`, `Float`, `Double`, `Boolean`
- **Case-Insensitive**: Section and key lookups can be any case
- **Comments**: `#` and `;` comments, inline comments, and blank lines are preserved
- **Quoted Values**: Values can be wrapped in `"double quotes"` to preserve leading/trailing whitespace
- **Globals**: A `NULL` section appears before the first `[section]`
- **Enumeration**: Iterate through sections and keys with callbacks

## Usage

In **exactly one** C source file, define the implementation before including the header:

```c
#define SDL_INI_IMPLEMENTATION
#include "SDL_ini.h"
```

In all other files, include the header normally:

```c
#include "SDL_ini.h"
```

## Quick Example

```c
#define SDL_INI_IMPLEMENTATION
#include "SDL_ini.h"

int main(int argc, char *argv[])
{
    SDL_Init(0);

    // Creating and Saving
    SDL_ini *ini = INI_Create();
    INI_SetString(ini,  NULL,    "title",      "My Game");
    INI_SetInt(ini,     "Video", "width",      1920);
    INI_SetInt(ini,     "Video", "height",     1080);
    INI_SetBoolean(ini, "Video", "fullscreen", true);
    INI_SetFloat(ini,   "Audio", "volume",     0.75f);
    INI_Save(ini, "settings.ini");
    INI_Destroy(ini);

    // Loading
    SDL_ini *cfg = INI_Load("settings.ini");
    int w = (int)INI_GetInt(cfg, "Video", "width", 1280);
    bool fs = INI_GetBoolean(cfg, "Video", "fullscreen", false);
    SDL_Log("width = %d, fullscreen = %s", w, fs ? "true" : "false");
    INI_Destroy(cfg);

    SDL_Quit();
    return 0;
}
```

Produces `settings.ini`:

```ini
title = My Game

[Video]
width = 1920
height = 1080
fullscreen = true

[Audio]
volume = 0.75
```

## API Reference

```c
// Version

int INI_GetVersion(void);

// Lifecycle

SDL_ini *INI_Create(void);
SDL_ini *INI_Load_IO(SDL_IOStream *src, bool closeio);
SDL_ini *INI_Load(const char *file);
SDL_ini *INI_LoadString(const char *text);
SDL_ini *INI_LoadMultiple(const char **files);
bool INI_Save_IO(SDL_ini *ini, SDL_IOStream *dst, bool closeio);
bool INI_Save(SDL_ini *ini, const char *file);
char *INI_SaveString(SDL_ini *ini);
SDL_ini *INI_LoadStorage(SDL_Storage *storage, const char *path);
bool INI_SaveStorage(SDL_ini *ini, SDL_Storage *storage, const char *path);
SDL_ini *INI_LoadPref(const char *org, const char *app, const char *file);
bool INI_SavePref(SDL_ini *ini, const char *org, const char *app, const char *file);
SDL_ini *INI_Clone(const SDL_ini *ini);
void INI_Destroy(SDL_ini *ini);

// Get

const char *INI_GetString(const SDL_ini *ini, const char *section, const char *key, const char *default_value);
Sint64 INI_GetInt(const SDL_ini *ini, const char *section, const char *key, Sint64 default_value);
Uint32 INI_GetUint32(const SDL_ini *ini, const char *section, const char *key, Uint32 default_value);
float INI_GetFloat(const SDL_ini *ini, const char *section, const char *key, float default_value);
double INI_GetDouble(const SDL_ini *ini, const char *section, const char *key, double default_value);
bool INI_GetBoolean(const SDL_ini *ini, const char *section, const char *key, bool default_value);
SDL_Keycode INI_GetKeycode(const SDL_ini *ini, const char *section, const char *key, SDL_Keycode default_value);
SDL_Scancode INI_GetScancode(const SDL_ini *ini, const char *section, const char *key, SDL_Scancode default_value);
SDL_GamepadButton INI_GetGamepadButton(const SDL_ini *ini, const char *section, const char *key, SDL_GamepadButton default_value);
SDL_GamepadAxis INI_GetGamepadAxis(const SDL_ini *ini, const char *section, const char *key, SDL_GamepadAxis default_value);
SDL_Color INI_GetColor(const SDL_ini *ini, const char *section, const char *key, SDL_Color default_value);
SDL_Point INI_GetPoint(const SDL_ini *ini, const char *section, const char *key, SDL_Point default_value);
SDL_FPoint INI_GetFPoint(const SDL_ini *ini, const char *section, const char *key, SDL_FPoint default_value);
SDL_Rect INI_GetRect(const SDL_ini *ini, const char *section, const char *key, SDL_Rect default_value);
SDL_FRect INI_GetFRect(const SDL_ini *ini, const char *section, const char *key, SDL_FRect default_value);
int INI_GetEnum(const SDL_ini *ini, const char *section, const char *key, const char *const *names, int default_value);

// Query

bool INI_HasSection(const SDL_ini *ini, const char *section);
bool INI_HasKey(const SDL_ini *ini, const char *section, const char *key);
bool INI_HasValue(const SDL_ini *ini, const char *section, const char *key);
bool INI_IsDirty(const SDL_ini *ini);
void INI_SetDirty(SDL_ini *ini, bool dirty);

// Set

bool INI_SetString(SDL_ini *ini, const char *section, const char *key, const char *value);
bool INI_SetInt(SDL_ini *ini, const char *section, const char *key, Sint64 value);
bool INI_SetFloat(SDL_ini *ini, const char *section, const char *key, float value);
bool INI_SetDouble(SDL_ini *ini, const char *section, const char *key, double value);
bool INI_SetBoolean(SDL_ini *ini, const char *section, const char *key, bool value);
bool INI_SetKeycode(SDL_ini *ini, const char *section, const char *key, SDL_Keycode value);
bool INI_SetScancode(SDL_ini *ini, const char *section, const char *key, SDL_Scancode value);
bool INI_SetGamepadButton(SDL_ini *ini, const char *section, const char *key, SDL_GamepadButton value);
bool INI_SetGamepadAxis(SDL_ini *ini, const char *section, const char *key, SDL_GamepadAxis value);
bool INI_SetColor(SDL_ini *ini, const char *section, const char *key, SDL_Color value);
bool INI_SetPoint(SDL_ini *ini, const char *section, const char *key, SDL_Point value);
bool INI_SetFPoint(SDL_ini *ini, const char *section, const char *key, SDL_FPoint value);
bool INI_SetRect(SDL_ini *ini, const char *section, const char *key, SDL_Rect value);
bool INI_SetFRect(SDL_ini *ini, const char *section, const char *key, SDL_FRect value);
bool INI_SetEnum(SDL_ini *ini, const char *section, const char *key, const char *const *names, int value);
bool INI_RemoveKey(SDL_ini *ini, const char *section, const char *key);
bool INI_RemoveSection(SDL_ini *ini, const char *section);

// Merge

bool INI_Merge(SDL_ini *dest, const SDL_ini *src);
bool INI_Merge_IO(SDL_ini *dest, SDL_IOStream *src, bool closeio);
bool INI_MergeFile(SDL_ini *dest, const char *file);

// Enumerate

typedef void (SDLCALL *INI_EnumerateSectionsCallback)(void *userdata, const SDL_ini *ini, const char *section);
typedef void (SDLCALL *INI_EnumerateKeysCallback)(void *userdata, const SDL_ini *ini, const char *section, const char *key, const char *value);
void INI_EnumerateSections(const SDL_ini *ini, INI_EnumerateSectionsCallback callback, void *userdata);
void INI_EnumerateKeys(const SDL_ini *ini, const char *section, INI_EnumerateKeysCallback callback, void *userdata);

// Index-based iteration

int INI_GetSectionCount(const SDL_ini *ini);
const char *INI_GetSection(const SDL_ini *ini, int index);
int INI_GetKeyCount(const SDL_ini *ini, const char *section);
const char *INI_GetKey(const SDL_ini *ini, const char *section, int index);
const char *INI_GetKeyValue(const SDL_ini *ini, const char *section, int index);
```

## INI File Format

```ini
; Comments start with ; or #
# This is also a comment

; Keys before any [section] belong in the NULL section
app_name = My Application

[Display]
; Values can optionally be double-quoted
width = 1920 ; Inline comments can follow a value
title = "  My Game  "

[Flags]
fullscreen = true
vsync = off
```

- **Sections** are delimited by `[name]`
- **Keys** are separated from values by `=`
- **Comments** begin with `;` or `#`
- **Inline comments** start at a `;` or `#` that follows whitespace, is not the first character of the value, and is outside a quoted value: `volume = 80 ; percent` reads `80`, while `color = #FF0000` and `url = http://x#y` are unchanged, and `name = "a ; b" ; note` reads `a ; b`. They are kept with the key and written back as `key = value ; comment`
- **Quoted values** — surrounding `"double quotes"` are stripped on load and added on save when the value contains leading/trailing whitespace, is empty, contains a character that needs escaping, or contains a space followed by `;` or `#`
- **Escape sequences** — inside quoted values, `\n`, `\r`, `\t`, `\\` and `\"` are decoded on load (unknown escapes keep the character literally), and the same sequences are written on save
- **Lookups** are case-insensitive for both section names and keys

### Format Notes / Limitations

- Lines without an `=` (that aren't a section or comment) are silently dropped
- To store a value containing whitespace followed by `;` or `#`, wrap it in `"double quotes"` (this is done automatically on save)
- Inline comment spacing is normalised to a single space on save
- `INI_Merge()` copies only key/value entries and their inline comments; other comments and blank lines from the source are dropped

## Building

### CMake

```bash
cmake -B build
cmake --build build
ctest --test-dir build
```

### Manual

```bash
cc test/SDL_ini_test.c -I. -o SDL_ini_test $(pkg-config --cflags --libs sdl3) -lSDL3_test
./SDL_ini_test
```

### Documentation

```bash
doxygen .Doxyfile
```

### Coding Standards

```bash
clang-format -i SDL_ini.h test/SDL_ini_test.c
```

## License

[zlib](LICENSE)
