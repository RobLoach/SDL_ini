# SDL_ini

A lightweight, single-header C library for reading and writing **INI configuration files** with [SDL3](https://libsdl.org/).

## Features

- **Single-header**: Drop `SDL_ini.h` into your project
- **Pure SDL3**: Uses only SDL3 APIs (`SDL_malloc`, `SDL_IOStream`, `SDL_asprintf`, etc)
- **Typed Properties**: `String`, `Int`, `Float`, `Double`, `Boolean`
- **Case-Insensitive**: Section and key lookups can be any case
- **Comments**: `#` and `;` comments and blank lines are preserved
- **Quoted Values**: Values can be wrapped in `"double quotes"` to preserve leading/trailing whitespace
- **Globals**: A `NULL` section appears before the first `[section]`
- **Enumeration**: Iterate through sections and keys with callbacks
- **Environment Variables**: Opt-in `${NAME}` expansion when getting values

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
void INI_SetEnvironmentExpansion(SDL_ini *ini, bool enabled);
bool INI_GetEnvironmentExpansion(const SDL_ini *ini);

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
width = 1920
title = "  My Game  "

[Flags]
fullscreen = true
vsync = off
```

- **Sections** are delimited by `[name]`
- **Keys** are separated from values by `=`
- **Comments** begin with `;` or `#`
- **Quoted values** — surrounding `"double quotes"` are stripped on load and added on save when the value contains leading/trailing whitespace, is empty, or contains a character that needs escaping
- **Escape sequences** — inside quoted values, `\n`, `\r`, `\t`, `\\` and `\"` are decoded on load (unknown escapes keep the character literally), and the same sequences are written on save
- **Lookups** are case-insensitive for both section names and keys

### Environment Variables

Expansion of `${NAME}` references is **off by default**. Enable it per instance:

```c
// config.ini: database_url = ${DB_HOST}:5432
INI_SetEnvironmentExpansion(ini, true);
const char *url = INI_GetString(ini, "Database", "database_url", NULL);
```

- `INI_GetString()` and the typed getters expand values; `INI_HasValue()`, `INI_GetKeyValue()`, enumeration, merging, cloning and saving always use the raw `${NAME}` text, so environment values are never written back to disk
- While enabled, getters update an internal cache, so lock around concurrent reads of the same `SDL_ini` from multiple threads
- Unset variables expand to an empty string, `$${` yields a literal `${`, and a `${` without `}` is left as-is
- Expansion is a single pass: text coming from a variable is not expanded again

> **Security:** only enable this for trusted INI files. Anyone who can edit the file can read any environment variable (including secrets) through the values your application exposes.

### Format Notes / Limitations

- Lines without an `=` (that aren't a section or comment) are silently dropped
- Inline comments are not supported: `key = value ; note` stores `value ; note` as the value
- `INI_Merge()` copies only key/value entries; comments and blank lines from the source are dropped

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
