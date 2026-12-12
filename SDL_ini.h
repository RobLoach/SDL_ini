/*
 * SDL_ini.h - Single-header INI file library for SDL3
 *
 * Website:
 *   https://github.com/robloach/SDL_ini
 *
 * Usage:
 *   In exactly one C source file, define the implementation before including:
 *
 *     #define SDL_INI_IMPLEMENTATION
 *     #include "SDL_ini.h"
 *
 *   In all other files, just include the header normally:
 *
 *     #include "SDL_ini.h"
 *
 * License:
 *   SDL_ini: Single-header C library for reading/writing INI files with SDL3
 *   Copyright (C) 2026 Rob Loach (https://robloach.net)
 *
 *   This software is provided 'as-is', without any express or implied
 *   warranty.  In no event will the authors be held liable for any damages
 *   arising from the use of this software.
 *
 *   Permission is granted to anyone to use this software for any purpose,
 *   including commercial applications, and to alter it and redistribute it
 *   freely, subject to the following restrictions:
 *
 *   1. The origin of this software must not be misrepresented; you must not
 *       claim that you wrote the original software. If you use this software
 *       in a product, an acknowledgment in the product documentation would be
 *       appreciated but is not required.
 *   2. Altered source versions must be plainly marked as such, and must not be
 *       misrepresented as being the original software.
 *   3. This notice may not be removed or altered from any source distribution.
 */

#ifndef SDL_INI_H_
#define SDL_INI_H_

#include <SDL3/SDL.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \defgroup SDL_ini SDL_ini
 * @{
 */

/**
 * An SDL_ini instance to handle the data for an INI file.
 * \see INI_Create()
 * \see INI_Destroy()
 */
typedef struct SDL_ini SDL_ini;

/**
 * The major version of SDL_ini.
 *
 * \see SDL_INI_VERSION
 * \see SDL_INI_VERSION_ATLEAST
 */
#define SDL_INI_MAJOR_VERSION 1

/**
 * The minor version of SDL_ini.
 *
 * \see SDL_INI_VERSION
 * \see SDL_INI_VERSION_ATLEAST
 */
#define SDL_INI_MINOR_VERSION 2

/**
 * The micro/patch version of SDL_ini.
 *
 * \see SDL_INI_VERSION
 * \see SDL_INI_VERSION_ATLEAST
 */
#define SDL_INI_MICRO_VERSION 0

/**
 * Retrieves an integer representation of the of the SDL_ini version.
 */
#define SDL_INI_VERSION SDL_VERSIONNUM(SDL_INI_MAJOR_VERSION, SDL_INI_MINOR_VERSION, SDL_INI_MICRO_VERSION)

/**
 * Checks if SDL_ini is at least the given version.
 */
#define SDL_INI_VERSION_ATLEAST(X, Y, Z) (SDL_INI_VERSION >= SDL_VERSIONNUM(X, Y, Z))

/**
 * Get the version of SDL_ini that is linked against.
 *
 * \returns the version number as SDL_VERSIONNUM(major, minor, micro).
 */
int INI_GetVersion(void);

/**
 * Create an empty INI object.
 *
 * \returns a new SDL_ini on success, or NULL on failure; call SDL_GetError() for more information.
 * \see INI_Destroy()
 */
SDL_ini* INI_Create(void);

/**
 * Load an INI file from an SDL_IOStream.
 *
 * \param src the SDL_IOStream to read from.
 * \param closeio if true, the stream is closed after reading.
 * \returns a new SDL_ini on success, or NULL on failure; call SDL_GetError() for more information.
 * \see INI_Save_IO()
 * \see INI_Load()
 */
SDL_ini* INI_Load_IO(SDL_IOStream* src, bool closeio);

/**
 * Load an INI file from a filesystem path.
 *
 * \param file the path to the INI file.
 * \returns a new SDL_ini on success, or NULL on failure; call SDL_GetError() for more information.
 * \see INI_Save()
 */
SDL_ini* INI_Load(const char* file);

/**
 * Load an INI from the given string.
 *
 * Parsing fails on a malformed section header, such as one missing its
 * closing bracket (`[name`) or one with an empty name (`[]`); the error
 * message names the offending line number.
 *
 * \param text the string containing the ini data.
 * \returns a new SDL_ini on success, or NULL on failure; call SDL_GetError() for more information.
 * \see INI_Load()
 */
SDL_ini* INI_LoadString(const char* text);

/**
 * Save an INI object to an SDL_IOStream.
 *
 * \param ini the SDL_ini to write.
 * \param dst the SDL_IOStream to write to.
 * \param closeio if true, the stream is closed after writing.
 * \returns true on success or false on failure; call SDL_GetError() for more information.
 * \see INI_Load_IO()
 * \see INI_Save()
 */
bool INI_Save_IO(SDL_ini* ini, SDL_IOStream* dst, bool closeio);

/**
 * Save an INI object to a filesystem path.
 *
 * \param ini the SDL_ini to write.
 * \param file the path to write to.
 * \returns true on success or false on failure; call SDL_GetError() for more information.
 * \see INI_Load()
 */
bool INI_Save(SDL_ini* ini, const char* file);

/**
 * Save an INI object to a newly allocated, NUL-terminated string.
 *
 * \param ini the SDL_ini to write.
 * \returns a NUL-terminated string on success (free with SDL_free), or NULL on failure.
 * \see INI_LoadString()
 */
char* INI_SaveString(SDL_ini* ini);

/**
 * Load an INI file from an SDL_Storage container.
 *
 * The caller owns the storage: open it, wait until SDL_StorageReady()
 * returns true, and close it when done. The call fails if the storage is
 * not ready yet.
 *
 * \code
 * SDL_Storage* storage = SDL_OpenUserStorage("MyOrg", "MyGame", 0);
 * while (!SDL_StorageReady(storage)) {
 *     SDL_Delay(1);
 * }
 * SDL_ini* ini = INI_LoadStorage(storage, "settings.ini");
 * SDL_CloseStorage(storage);
 * \endcode
 *
 * \param storage the SDL_Storage to read from.
 * \param path the storage-relative path of the INI file.
 * \returns a new SDL_ini on success, or NULL on failure; call SDL_GetError() for more information.
 * \see INI_SaveStorage()
 * \see INI_Load()
 */
SDL_ini* INI_LoadStorage(SDL_Storage* storage, const char* path);

/**
 * Save an INI object to an SDL_Storage container.
 *
 * The caller owns the storage: open it, wait until SDL_StorageReady()
 * returns true, and close it when done. Closing the storage may be what
 * commits the write. The dirty flag is cleared only on success.
 *
 * \code
 * SDL_Storage* storage = SDL_OpenUserStorage("MyOrg", "MyGame", 0);
 * while (!SDL_StorageReady(storage)) {
 *     SDL_Delay(1);
 * }
 * INI_SaveStorage(ini, storage, "settings.ini");
 * SDL_CloseStorage(storage);
 * \endcode
 *
 * \param ini the SDL_ini to write.
 * \param storage the SDL_Storage to write to.
 * \param path the storage-relative path to write to.
 * \returns true on success or false on failure; call SDL_GetError() for more information.
 * \see INI_LoadStorage()
 * \see INI_Save()
 */
bool INI_SaveStorage(SDL_ini* ini, SDL_Storage* storage, const char* path);

/**
 * Load an INI file from the user's preference directory.
 *
 * The path is built from SDL_GetPrefPath(org, app) followed by file.
 * SDL_GetPrefPath() creates the preference directory if it does not exist.
 *
 * \param org the name of your organization.
 * \param app the name of your application.
 * \param file the file name within the preference directory.
 * \returns a new SDL_ini on success, or NULL on failure; call SDL_GetError() for more information.
 * \see INI_SavePref()
 * \see INI_Load()
 */
SDL_ini* INI_LoadPref(const char* org, const char* app, const char* file);

/**
 * Save an INI object to the user's preference directory.
 *
 * The path is built from SDL_GetPrefPath(org, app) followed by file. The
 * dirty flag is cleared only on success.
 *
 * \param ini the SDL_ini to write.
 * \param org the name of your organization.
 * \param app the name of your application.
 * \param file the file name within the preference directory.
 * \returns true on success or false on failure; call SDL_GetError() for more information.
 * \see INI_LoadPref()
 * \see INI_Save()
 */
bool INI_SavePref(SDL_ini* ini, const char* org, const char* app, const char* file);

/**
 * Create an independent deep copy of an INI object.
 *
 * All sections, keys, values, comments, and blank lines are duplicated.
 * The clone starts with a clean dirty flag.
 *
 * \param ini the SDL_ini to clone.
 * \returns a new SDL_ini on success, or NULL on failure; call SDL_GetError() for more information.
 * \see INI_Create()
 */
SDL_ini* INI_Clone(const SDL_ini* ini);

/**
 * Free an INI object and all associated memory.
 *
 * \param ini the SDL_ini to destroy. NULL is safely ignored.
 * \see INI_Create()
 * \see INI_Load()
 */
void INI_Destroy(SDL_ini* ini);

/**
 * Get a string value from the INI.
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found.
 * \returns the value string, or default_value if not found.
 *
 * Passing a NULL \c ini or \c key is not an error: default_value is
 * returned by design, and no error is set.
 */
const char* INI_GetString(const SDL_ini* ini, const char* section, const char* key, const char* default_value);

/**
 * Get a signed 64-bit integer value from the INI.
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found.
 * \returns the parsed value, or default_value if not found.
 * \see INI_GetString()
 */
Sint64 INI_GetInt(const SDL_ini* ini, const char* section, const char* key, Sint64 default_value);

/**
 * Get an unsigned 32-bit integer value from the INI.
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found, or its value is
 *                      not a number in the range 0 to SDL_MAX_UINT32.
 * \returns the parsed value, or default_value if not found.
 * \see INI_GetInt()
 */
Uint32 INI_GetUint32(const SDL_ini* ini, const char* section, const char* key, Uint32 default_value);

/**
 * Get a floating-point value from the INI.
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found.
 * \returns the parsed value, or default_value if not found.
 * \see INI_GetString()
 */
float INI_GetFloat(const SDL_ini* ini, const char* section, const char* key, float default_value);

/**
 * Get a double-precision floating-point value from the INI.
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found.
 * \returns the parsed value, or default_value if not found.
 * \see INI_GetString()
 */
double INI_GetDouble(const SDL_ini* ini, const char* section, const char* key, double default_value);

/**
 * Get a boolean value from the INI.
 *
 * Recognises "1", "true", "t", "yes", "y", "on", "enabled", "enable" and
 * "active" as true, and "0", "false", "f", "no", "n", "off", "disabled",
 * "disable", "inactive" and "none" as false (case-insensitive).
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found or is unrecognised.
 * \returns the parsed value, or default_value if not found.
 * \see INI_GetString()
 */
bool INI_GetBoolean(const SDL_ini* ini, const char* section, const char* key, bool default_value);

/**
 * Get a keycode from the INI, stored by its key name (such as "Space").
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found, or its value is
 *                      not a name SDL_GetKeyFromName() recognises.
 * \returns the parsed keycode, or default_value if not found.
 * \see INI_SetKeycode()
 */
SDL_Keycode INI_GetKeycode(const SDL_ini* ini, const char* section, const char* key, SDL_Keycode default_value);

/**
 * Get a scancode from the INI, stored by its scancode name (such as "Space").
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found, or its value is
 *                      not a name SDL_GetScancodeFromName() recognises.
 * \returns the parsed scancode, or default_value if not found.
 * \see INI_SetScancode()
 */
SDL_Scancode INI_GetScancode(const SDL_ini* ini, const char* section, const char* key, SDL_Scancode default_value);

/**
 * Get a gamepad button from the INI, stored by its name (such as "south").
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found, or its value is
 *                      not a name SDL_GetGamepadButtonFromString()
 *                      recognises.
 * \returns the parsed button, or default_value if not found.
 * \see INI_SetGamepadButton()
 */
SDL_GamepadButton INI_GetGamepadButton(const SDL_ini* ini, const char* section, const char* key, SDL_GamepadButton default_value);

/**
 * Get a gamepad axis from the INI, stored by its name (such as "leftx").
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found, or its value is
 *                      not a name SDL_GetGamepadAxisFromString() recognises.
 * \returns the parsed axis, or default_value if not found.
 * \see INI_SetGamepadAxis()
 */
SDL_GamepadAxis INI_GetGamepadAxis(const SDL_ini* ini, const char* section, const char* key, SDL_GamepadAxis default_value);

/**
 * Get a color from the INI.
 *
 * Accepts "#RRGGBB" or "#RRGGBBAA" (hexadecimal, case-insensitive; alpha is
 * 255 when omitted), or "r, g, b" or "r, g, b, a" with decimal components
 * from 0 to 255 and optional whitespace around each component.
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found, or its value is
 *                      not a color in one of the formats above.
 * \returns the parsed color, or default_value if not found.
 * \see INI_SetColor()
 */
SDL_Color INI_GetColor(const SDL_ini* ini, const char* section, const char* key, SDL_Color default_value);

/**
 * Get a point from the INI, stored as "x, y".
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found, or its value is
 *                      not exactly two comma-separated integers that fit in
 *                      an int.
 * \returns the parsed point, or default_value if not found.
 * \see INI_SetPoint()
 */
SDL_Point INI_GetPoint(const SDL_ini* ini, const char* section, const char* key, SDL_Point default_value);

/**
 * Get a floating-point point from the INI, stored as "x, y".
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found, or its value is
 *                      not exactly two comma-separated numbers.
 * \returns the parsed point, or default_value if not found.
 * \see INI_SetFPoint()
 */
SDL_FPoint INI_GetFPoint(const SDL_ini* ini, const char* section, const char* key, SDL_FPoint default_value);

/**
 * Get a rectangle from the INI, stored as "x, y, w, h".
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found, or its value is
 *                      not exactly four comma-separated integers that fit in
 *                      an int.
 * \returns the parsed rectangle, or default_value if not found.
 * \see INI_SetRect()
 */
SDL_Rect INI_GetRect(const SDL_ini* ini, const char* section, const char* key, SDL_Rect default_value);

/**
 * Get a floating-point rectangle from the INI, stored as "x, y, w, h".
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param default_value returned when the key is not found, or its value is
 *                      not exactly four comma-separated numbers.
 * \returns the parsed rectangle, or default_value if not found.
 * \see INI_SetFRect()
 */
SDL_FRect INI_GetFRect(const SDL_ini* ini, const char* section, const char* key, SDL_FRect default_value);

/**
 * Get an enumerated value from the INI, stored by name.
 *
 * The value is compared case-insensitively against each entry of \c names.
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \param names a NULL-terminated list of names, indexed by value.
 * \param default_value returned when the key is not found, \c names is NULL,
 *                      or its value matches none of the names.
 * \returns the index of the matching name, or default_value if not found.
 * \see INI_SetEnum()
 */
int INI_GetEnum(const SDL_ini* ini, const char* section, const char* key, const char* const* names, int default_value);

/**
 * Get the comment attached to a key, or to the start of a section.
 *
 * With a key, this is the contiguous block of comment lines directly above
 * the key's entry. With a NULL key, it is the contiguous block of comment
 * lines at the start of the section, directly after its header (for the
 * global section, at the top of the file). A blank line ends the block.
 *
 * Lines are joined with "\n". The leading ';' or '#' of each line, and one
 * space following it, are removed.
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key whose comment to get, or NULL for the section comment.
 * \returns a newly allocated string that must be freed with SDL_free(), or
 *          NULL when there is no comment, the key or section is not found,
 *          or ini is NULL.
 * \see INI_SetComment()
 */
char* INI_GetComment(const SDL_ini* ini, const char* section, const char* key);

/**
 * Set a string value in the INI.
 *
 * The section is created if it does not exist.
 *
 * Names are validated so that the document can round-trip through
 * INI_Save() and INI_Load(). The call fails, with SDL_GetError() set, when:
 *
 * - the key begins with '[', ';' or '#'
 * - the key contains '='
 * - the key or section name contains a newline or carriage return
 * - the section name contains ']'
 * - the key or section name has leading or trailing whitespace (the parser
 *   trims names, so such names could never be read back)
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param value the string value. Providing NULL will set an empty string.
 * \returns true on success or false on failure; call SDL_GetError() for
 *          more information.
 */
bool INI_SetString(SDL_ini* ini, const char* section, const char* key, const char* value);

/**
 * Set a signed 64-bit integer value in the INI.
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param value the integer value.
 * \returns true on success or false on failure.
 * \see INI_SetString()
 */
bool INI_SetInt(SDL_ini* ini, const char* section, const char* key, Sint64 value);

/**
 * Set a single-precision floating-point value in the INI.
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param value the float value.
 * \returns true on success or false on failure.
 * \see INI_SetString()
 */
bool INI_SetFloat(SDL_ini* ini, const char* section, const char* key, float value);

/**
 * Set a double-precision floating-point value in the INI.
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param value the double value.
 * \returns true on success or false on failure.
 * \see INI_SetString()
 */
bool INI_SetDouble(SDL_ini* ini, const char* section, const char* key, double value);

/**
 * Set a boolean value in the INI.
 *
 * Written as "true" or "false".
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param value the boolean value.
 * \returns true on success or false on failure.
 * \see INI_SetString()
 */
bool INI_SetBoolean(SDL_ini* ini, const char* section, const char* key, bool value);

/**
 * Set a keycode in the INI, written as its key name from SDL_GetKeyName().
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param value the keycode; SDLK_UNKNOWN or a keycode without a name fails.
 * \returns true on success or false on failure; call SDL_GetError() for
 *          more information.
 * \see INI_GetKeycode()
 */
bool INI_SetKeycode(SDL_ini* ini, const char* section, const char* key, SDL_Keycode value);

/**
 * Set a scancode in the INI, written as its name from SDL_GetScancodeName().
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param value the scancode; SDL_SCANCODE_UNKNOWN or a scancode without a
 *              name fails.
 * \returns true on success or false on failure; call SDL_GetError() for
 *          more information.
 * \see INI_GetScancode()
 */
bool INI_SetScancode(SDL_ini* ini, const char* section, const char* key, SDL_Scancode value);

/**
 * Set a gamepad button in the INI, written as its name from
 * SDL_GetGamepadStringForButton().
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param value the button; SDL_GAMEPAD_BUTTON_INVALID or an out of range
 *              button fails.
 * \returns true on success or false on failure; call SDL_GetError() for
 *          more information.
 * \see INI_GetGamepadButton()
 */
bool INI_SetGamepadButton(SDL_ini* ini, const char* section, const char* key, SDL_GamepadButton value);

/**
 * Set a gamepad axis in the INI, written as its name from
 * SDL_GetGamepadStringForAxis().
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param value the axis; SDL_GAMEPAD_AXIS_INVALID or an out of range axis
 *              fails.
 * \returns true on success or false on failure; call SDL_GetError() for
 *          more information.
 * \see INI_GetGamepadAxis()
 */
bool INI_SetGamepadAxis(SDL_ini* ini, const char* section, const char* key, SDL_GamepadAxis value);

/**
 * Set a color in the INI.
 *
 * Written as uppercase hexadecimal "#RRGGBB" when alpha is 255, otherwise
 * as "#RRGGBBAA".
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param value the color.
 * \returns true on success or false on failure.
 * \see INI_GetColor()
 */
bool INI_SetColor(SDL_ini* ini, const char* section, const char* key, SDL_Color value);

/**
 * Set a point in the INI, written as "x, y".
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param value the point.
 * \returns true on success or false on failure.
 * \see INI_GetPoint()
 */
bool INI_SetPoint(SDL_ini* ini, const char* section, const char* key, SDL_Point value);

/**
 * Set a floating-point point in the INI, written as "x, y".
 *
 * Components are formatted like INI_SetFloat() so they read back exactly.
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param value the point.
 * \returns true on success or false on failure.
 * \see INI_GetFPoint()
 */
bool INI_SetFPoint(SDL_ini* ini, const char* section, const char* key, SDL_FPoint value);

/**
 * Set a rectangle in the INI, written as "x, y, w, h".
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param value the rectangle.
 * \returns true on success or false on failure.
 * \see INI_GetRect()
 */
bool INI_SetRect(SDL_ini* ini, const char* section, const char* key, SDL_Rect value);

/**
 * Set a floating-point rectangle in the INI, written as "x, y, w, h".
 *
 * Components are formatted like INI_SetFloat() so they read back exactly.
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param value the rectangle.
 * \returns true on success or false on failure.
 * \see INI_GetFRect()
 */
bool INI_SetFRect(SDL_ini* ini, const char* section, const char* key, SDL_FRect value);

/**
 * Set an enumerated value in the INI, written as \c names[value].
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to set.
 * \param names a NULL-terminated list of names, indexed by value.
 * \param value the index into \c names; fails when \c names is NULL or value
 *              is outside the list.
 * \returns true on success or false on failure; call SDL_GetError() for
 *          more information.
 * \see INI_GetEnum()
 */
bool INI_SetEnum(SDL_ini* ini, const char* section, const char* key, const char* const* names, int value);

/**
 * Set the comment attached to a key, or to the start of a section.
 *
 * With a key, this replaces the contiguous block of comment lines directly
 * above the key's entry; the key must already exist. With a NULL key, it
 * replaces the contiguous block of comment lines at the start of the
 * section, directly after its header (for the global section, at the top of
 * the file), and the section is created if it does not exist. A blank line
 * ends the block, so comments past it are left alone. Removing a comment
 * never creates a section.
 *
 * The comment is split on "\n", "\r\n" or "\r", and each line is written as
 * "; <text>". A line that already starts with ';' or '#' is kept as-is, and
 * an empty line becomes ";". Trailing whitespace is removed from each line,
 * and a single line break at the very end of the comment is ignored.
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key whose comment to set, or NULL for the section comment.
 * \param comment the comment text. NULL or "" removes the existing comment.
 * \returns true on success or false on failure; call SDL_GetError() for
 *          more information.
 * \see INI_GetComment()
 */
bool INI_SetComment(SDL_ini* ini, const char* section, const char* key, const char* comment);

/**
 * Check whether the INI has been modified since creation or last load.
 *
 * \param ini the SDL_ini to query.
 * \returns true if any key has been set, removed, or a section removed.
 * \see INI_SetDirty()
 */
bool INI_IsDirty(const SDL_ini* ini);

/**
 * Manually set or clear the dirty flag.
 *
 * \param ini the SDL_ini to modify.
 * \param dirty the new dirty state.
 * \see INI_IsDirty()
 */
void INI_SetDirty(SDL_ini* ini, bool dirty);

/**
 * Check whether a section exists and contains at least one key.
 *
 * Sections that hold only comments or blank lines are not considered present.
 *
 * \param ini the SDL_ini to query.
 * \param section the section name to check for.
 * \returns true if the section has at least one key, false otherwise.
 * \see INI_HasKey()
 * \see INI_RemoveSection()
 */
bool INI_HasSection(const SDL_ini* ini, const char* section);

/**
 * Check whether a key exists in a section.
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \returns true if the key exists, false otherwise.
 *
 * A key with an empty value (for example `key=`) still counts as
 * existing. Use INI_HasValue() to check for a key that also has a
 * non-empty value.
 *
 * \see INI_GetString()
 * \see INI_RemoveKey()
 * \see INI_HasValue()
 */
bool INI_HasKey(const SDL_ini* ini, const char* section, const char* key);

/**
 * Check whether a key exists and has a non-empty value.
 *
 * Unlike \c INI_HasKey(), a key with an empty value (for example `key=`) is not
 * considered to have a value.
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to look up.
 * \returns true if the key exists and its value is non-empty, false otherwise.
 * \see INI_HasKey()
 */
bool INI_HasValue(const SDL_ini* ini, const char* section, const char* key);

/**
 * Delete a key from a section.
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \param key the key to remove.
 * \returns true if the key was found and removed, false otherwise.
 * \see INI_RemoveSection()
 */
bool INI_RemoveKey(SDL_ini* ini, const char* section, const char* key);

/**
 * Delete an entire section and all its keys.
 *
 * \param ini the SDL_ini to modify.
 * \param section section name (NULL or "" for the global section).
 * \returns true if the section was found and removed, false otherwise.
 * \see INI_RemoveKey()
 */
bool INI_RemoveSection(SDL_ini* ini, const char* section);

/**
 * Callback invoked for each section name during enumeration.
 *
 * \param userdata user-provided pointer.
 * \param section the section name. The global/root section is always
 *                reported as the empty string "", never NULL.
 */
typedef void(SDLCALL* INI_EnumerateSectionsCallback)(void* userdata, const SDL_ini* ini, const char* section);

/**
 * Callback invoked for each key/value pair during enumeration.
 *
 * \param userdata user-provided pointer.
 * \param section the section name. The global/root section is always
 *                reported as the empty string "", never NULL, even when
 *                the caller passed NULL to INI_EnumerateKeys().
 * \param key the key name.
 * \param value the associated value.
 */
typedef void(SDLCALL* INI_EnumerateKeysCallback)(void* userdata, const SDL_ini* ini, const char* section, const char* key, const char* value);

/**
 * Enumerate all sections in the INI.
 *
 * \param ini the SDL_ini to enumerate.
 * \param callback called once per section.
 * \param userdata passed through to the callback.
 */
void INI_EnumerateSections(const SDL_ini* ini, INI_EnumerateSectionsCallback callback, void* userdata);

/**
 * Enumerate all key/value pairs in a section.
 *
 * \param ini the SDL_ini to enumerate.
 * \param section section name (NULL or "" for the global section).
 * \param callback called once per key.
 * \param userdata passed through to the callback.
 */
void INI_EnumerateKeys(const SDL_ini* ini, const char* section, INI_EnumerateKeysCallback callback, void* userdata);

/**
 * Merge all sections and keys from src into dest.
 *
 * Duplicate keys in dest are overwritten by the values from src.
 * Sections that exist only in src are created in dest.
 *
 * \param dest the destination SDL_ini.
 * \param src the source SDL_ini to merge from.
 * \returns true on success or false on failure.
 * \see INI_Merge_IO()
 * \see INI_MergeFile()
 */
bool INI_Merge(SDL_ini* dest, const SDL_ini* src);

/**
 * Load an INI from an SDL_IOStream and merge it into dest.
 *
 * \param dest the destination SDL_ini.
 * \param src the SDL_IOStream to read from.
 * \param closeio if true, the stream is closed after reading.
 * \returns true on success or false on failure.
 * \see INI_Merge()
 */
bool INI_Merge_IO(SDL_ini* dest, SDL_IOStream* src, bool closeio);

/**
 * Load an INI from a file and merge it into dest.
 *
 * \param dest the destination SDL_ini.
 * \param file the path to the INI file.
 * \returns true on success or false on failure.
 * \see INI_Merge()
 */
bool INI_MergeFile(SDL_ini* dest, const char* file);

/**
 * Load multiple INI files, merging them in order.
 *
 * Later files overwrite keys from earlier files.
 *
 * \param files NULL-terminated array of file paths.
 * \returns a new SDL_ini on success, or NULL on failure.
 * \see INI_Merge()
 */
SDL_ini* INI_LoadMultiple(const char** files);

/**
 * Return the number of sections in the INI.
 *
 * \param ini the SDL_ini to query.
 * \returns the section count, or 0 if ini is NULL.
 */
int INI_GetSectionCount(const SDL_ini* ini);

/**
 * Return the name of the section at the given index.
 *
 * \param ini the SDL_ini to query.
 * \param index zero-based section index.
 * \returns the section name, or NULL if out of range.
 */
const char* INI_GetSection(const SDL_ini* ini, int index);

/**
 * Return the number of key/value entries in a section (comments and blank
 * lines are not counted).
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \returns the key count, or 0 if the section does not exist.
 */
int INI_GetKeyCount(const SDL_ini* ini, const char* section);

/**
 * Return the key name at the given index within a section.
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param index zero-based index among key/value entries only.
 * \returns the key name, or NULL if out of range.
 */
const char* INI_GetKey(const SDL_ini* ini, const char* section, int index);

/**
 * Return the value at the given key index within a section.
 *
 * \param ini the SDL_ini to query.
 * \param section section name (NULL or "" for the global section).
 * \param index zero-based index among key/value entries only.
 * \returns the value string, or NULL if out of range.
 */
const char* INI_GetKeyValue(const SDL_ini* ini, const char* section, int index);

#ifdef __DOXYGEN
/**
 * In exactly one C source file, define \c SDL_INI_IMPLEMENTATION before including `SDL_ini.h`.
 *
 * \code
 * #define SDL_INI_IMPLEMENTATION
 * #include "SDL_ini.h"
 * \endcode
 *
 * In all other files, just include the header normally:
 * \code
 * #include "SDL_ini.h"
 * \endcode
 *
 * \see INI_Create()
 */
#define SDL_INI_IMPLEMENTATION
#endif /* __DOXYGEN */

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* SDL_INI_H_ */

#ifdef SDL_INI_IMPLEMENTATION
#ifndef SDL_INI_IMPLEMENTATION_ONCE
#define SDL_INI_IMPLEMENTATION_ONCE

/**
 * The type of a given SDL_ini_item.
 *
 * \see SDL_ini_item
 * \internal
 */
typedef enum SDL_ini_item_type {
    SDL_INI_ITEM_ENTRY, /* The SDL_ini_item is something like "key = value". */
    SDL_INI_ITEM_COMMENT, /* The SDL_ini_item is a comment, the the ; or # prefix. */
    SDL_INI_ITEM_BLANK /* The SDL_ini_item is an empty line, because empty lines are preserved. */
} SDL_ini_item_type;

/**
 * A single SDL_ini item, held within a section.
 * \see SDL_ini_section
 * \internal
 */
typedef struct SDL_ini_item {
    SDL_ini_item_type type;
    char* key; /* When the entry is a SDL_INI_ITEM_ENTRY, includes the key. */
    char* value; /* When the entry is a SDL_INI_ITEM_ENTRY, provides the value. */
    char* comment; /* When the entry is a SDL_INI_ITEM_COMMENT, this includes the full text, including ; or # prefix. */
} SDL_ini_item;

/**
 * An SDL_ini section, holding any number of items.
 * \see SDL_ini
 * \internal
 */
typedef struct SDL_ini_section {
    char* name; /** Empty string for the global section. */
    SDL_ini_item* items; /** The array of items that are held within this section. */
    int item_count; /** The number of items. */
    int item_capacity; /** The maximum capacity of the items array. */
} SDL_ini_section;

/**
 * An SDL_ini instance to handle the data for an INI file.
 * \see INI_Create()
 * \see INI_Destroy()
 */
struct SDL_ini {
    SDL_ini_section* sections;
    int section_count;
    int section_capacity;
    bool crlf;
    bool dirty;
};

/**
 * Normalise NULL section name to empty string for internal use.
 *
 * \internal
 */
static const char* INI__section_name(const char* section) {
    return section ? section : "";
}

/**
 * Check whether a section name can round-trip through save and load.
 *
 * \returns true if the section name is safe to serialize.
 *
 * \internal
 */
static bool INI__valid_section_name(const char* name) {
    for (const char* p = name; *p; ++p) {
        if (*p == ']' || *p == '\n' || *p == '\r') {
            return false;
        }
    }
    if (name[0] == ' ' || name[0] == '\t') {
        return false;
    }
    size_t len = SDL_strlen(name);
    if (len > 0 && (name[len - 1] == ' ' || name[len - 1] == '\t')) {
        return false;
    }
    return true;
}

/**
 * Check whether a key name can round-trip through save and load.
 *
 * \returns true if the key is safe to serialize.
 *
 * \internal
 */
static bool INI__valid_key(const char* key) {
    if (key[0] == '[' || key[0] == ';' || key[0] == '#' ||
        key[0] == ' ' || key[0] == '\t') {
        return false;
    }
    for (const char* p = key; *p; ++p) {
        if (*p == '=' || *p == '\n' || *p == '\r') {
            return false;
        }
    }
    size_t len = SDL_strlen(key);
    if (len > 0 && (key[len - 1] == ' ' || key[len - 1] == '\t')) {
        return false;
    }
    return true;
}

/**
 * Trim leading and trailing whitespace in-place.
 *
 * \returns pointer into the original buffer (does NOT allocate).
 *
 * \internal
 */
static char* INI__trim(char* s) {
    while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n') {
        ++s;
    }
    if (*s == '\0') {
        return s;
    }
    char* end = s + SDL_strlen(s) - 1;
    while (end > s && (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n')) {
        --end;
    }
    *(end + 1) = '\0';
    return s;
}

/**
 * Un-escape backslash sequences in-place: \\ \" \n \r \t.
 *
 * The result is never longer than the input, so this is safe to do in place.
 *
 * \internal
 */
static void INI__unescape(char* s) {
    char* d = s;
    for (char* p = s; *p; ++p) {
        if (*p == '\\' && p[1] != '\0') {
            ++p;
            switch (*p) {
                case 'n': *d++ = '\n'; break;
                case 'r': *d++ = '\r'; break;
                case 't': *d++ = '\t'; break;
                case '\\': *d++ = '\\'; break;
                case '"': *d++ = '"'; break;
                default: *d++ = *p; break; // unknown escape: keep literal
            }
        }
        else {
            *d++ = *p;
        }
    }
    *d = '\0';
}

/**
 * Strip surrounding double quotes from a value in-place, un-escaping the contents.
 *
 * '"hello world"' becomes 'hello world'; '"a\"b"' becomes 'a"b'. Only applies
 * when the whole value is a single quoted string: '"a" b "c"' is kept verbatim.
 *
 * \returns pointer into the original buffer (does NOT allocate).
 *
 * \internal
 */
static char* INI__unquote(char* s) {
    if (s[0] != '"') {
        return s;
    }
    // Find the closing quote, skipping escaped characters.
    char* close = NULL;
    for (char* p = s + 1; *p; ++p) {
        if (*p == '\\' && p[1] != '\0') {
            ++p;
        }
        else if (*p == '"') {
            close = p;
            break;
        }
    }
    if (close && close[1] == '\0') {
        *close = '\0';
        char* inner = s + 1;
        INI__unescape(inner);
        return inner;
    }
    return s;
}

/**
 * Allocate an escaped copy of s suitable for writing between double quotes.
 *
 * Escapes \\, ", newline, carriage return and tab so the value round-trips  through INI__unquote().
 *
 * \returns a newly allocated string (free with SDL_free), or NULL on OOM.
 *
 * \internal
 */
static char* INI__escape(const char* s) {
    size_t needed = 1;
    for (const char* p = s; *p; ++p) {
        switch (*p) {
            case '\\':
            case '"':
            case '\n':
            case '\r':
            case '\t':
                needed += 2;
                break;
            default:
                needed += 1;
                break;
        }
    }
    char* out = (char*)SDL_malloc(needed);
    if (!out) {
        SDL_OutOfMemory();
        return NULL;
    }
    char* d = out;
    for (const char* p = s; *p; ++p) {
        switch (*p) {
            case '\\':
                *d++ = '\\';
                *d++ = '\\';
                break;
            case '"':
                *d++ = '\\';
                *d++ = '"';
                break;
            case '\n':
                *d++ = '\\';
                *d++ = 'n';
                break;
            case '\r':
                *d++ = '\\';
                *d++ = 'r';
                break;
            case '\t':
                *d++ = '\\';
                *d++ = 't';
                break;
            default: *d++ = *p; break;
        }
    }
    *d = '\0';
    return out;
}

/**
 * Checks if the value needs to be wrapped in double quotes when serializing.
 *
 * Empty string, leading/trailing whitespace, or any character must be
 * escaped (", backslash, newline, carriage return, tab).
 *
 * \returns true if the value needs to be wrapped in double quotes.
 *
 * \internal
 */
static bool INI__needs_quoting(const char* s) {
    if (s[0] == '\0') {
        return true;
    }
    if (s[0] == ' ' || s[0] == '\t') {
        return true;
    }
    size_t len = SDL_strlen(s);
    if (s[len - 1] == ' ' || s[len - 1] == '\t') {
        return true;
    }
    for (const char* p = s; *p; ++p) {
        if (*p == '"' || *p == '\\' ||
            *p == '\n' || *p == '\r' || *p == '\t') {
            return true;
        }
    }
    return false;
}

/**
 * Parse a list of comma-separated numbers, such as "1, 2, 3", into out.
 *
 * Whitespace is allowed around each number. When integers is true, each
 * number must be a base-10 integer that fits in an int.
 *
 * \returns the number of values parsed, or -1 when a value is missing or
 *          malformed, there are more than max_count values, or there are
 *          trailing characters.
 *
 * \internal
 */
static int INI__parse_numbers(const char* str, bool integers, double* out, int max_count) {
    int count = 0;
    const char* p = str;
    for (;;) {
        if (count == max_count) {
            return -1;
        }
        while (SDL_isspace(*p)) {
            ++p;
        }
        char* endp = NULL;
        if (integers) {
            Sint64 val = SDL_strtoll(p, &endp, 10);
            if (val < SDL_MIN_SINT32 || val > SDL_MAX_SINT32) {
                return -1;
            }
            out[count] = (double)val;
        }
        else {
            out[count] = SDL_strtod(p, &endp);
        }
        if (endp == p) {
            return -1; // no digits parsed
        }
        ++count;
        p = endp;
        while (SDL_isspace(*p)) {
            ++p;
        }
        if (*p == '\0') {
            return count;
        }
        if (*p != ',') {
            return -1;
        }
        ++p;
    }
}

/**
 * Find a section by name (case-insensitive).
 *
 * \returns NULL if not found.
 *
 * \internal
 */
static SDL_ini_section* INI__find_section(const SDL_ini* ini, const char* name) {
    name = INI__section_name(name);
    for (int i = 0; i < ini->section_count; ++i) {
        if (SDL_strcasecmp(ini->sections[i].name, name) == 0) {
            return &ini->sections[i];
        }
    }
    return NULL;
}

/**
 * Find an ENTRY item by key within a section (case-insensitive).
 *
 * \internal
 */
static SDL_ini_item* INI__find_entry(const SDL_ini_section* sec, const char* key) {
    for (int i = 0; i < sec->item_count; ++i) {
        if (sec->items[i].type == SDL_INI_ITEM_ENTRY &&
            SDL_strcasecmp(sec->items[i].key, key) == 0) {
            return &sec->items[i];
        }
    }
    return NULL;
}

/**
 * Find the contiguous block of COMMENT items directly above a key's entry, or
 * at the start of the section when key is NULL.
 *
 * \returns false when key is not NULL and is not found in the section.
 *
 * \internal
 */
static bool INI__find_comment_block(const SDL_ini_section* sec, const char* key, int* start, int* count) {
    int end = 0;
    if (key) {
        const SDL_ini_item* entry = INI__find_entry(sec, key);
        if (!entry) {
            return false;
        }
        end = (int)(entry - sec->items);
        *start = end;
        while (*start > 0 && sec->items[*start - 1].type == SDL_INI_ITEM_COMMENT) {
            --*start;
        }
    }
    else {
        while (end < sec->item_count && sec->items[end].type == SDL_INI_ITEM_COMMENT) {
            ++end;
        }
        *start = 0;
    }
    *count = end - *start;
    return true;
}

/**
 * Free an array of lines from INI__split_comment().
 *
 * \internal
 */
static void INI__free_lines(char** lines, int count) {
    for (int i = 0; i < count; ++i) {
        SDL_free(lines[i]);
    }
    SDL_free(lines);
}

/**
 * Split comment text into formatted comment lines, each starting with ; or #.
 *
 * Lines break on LF, CRLF or a lone CR, so no line can hold a line break and
 * become a non-comment line when saved. Trailing whitespace is trimmed, as the
 * parser would, and a single line break at the end of the text is ignored.
 *
 * \returns false on OOM. On success, *lines is NULL when *count is 0.
 *
 * \internal
 */
static bool INI__split_comment(const char* comment, char*** lines, int* count) {
    *lines = NULL;
    *count = 0;
    if (comment[0] == '\0') {
        return true;
    }

    int total = 1;
    for (const char* p = comment; *p; ++p) {
        if (*p == '\r' && p[1] == '\n') {
            ++p;
        }
        if ((*p == '\n' || *p == '\r') && p[1] != '\0') {
            ++total;
        }
    }

    char** out = (char**)SDL_calloc((size_t)total, sizeof(*out));
    if (!out) {
        return SDL_OutOfMemory();
    }

    const char* p = comment;
    for (int i = 0; i < total; ++i) {
        size_t len = 0;
        while (p[len] && p[len] != '\n' && p[len] != '\r') {
            ++len;
        }
        const char* next = p + len;
        if (*next == '\r' && next[1] == '\n') {
            next += 2;
        }
        else if (*next) {
            next += 1;
        }
        while (len > 0 && (p[len - 1] == ' ' || p[len - 1] == '\t')) {
            --len;
        }

        // Keep lines that are already comments, otherwise add the "; " prefix.
        bool keep = (len > 0 && (p[0] == ';' || p[0] == '#'));
        const char* prefix = keep ? "" : (len > 0 ? "; " : ";");
        size_t prefix_len = SDL_strlen(prefix);
        out[i] = (char*)SDL_malloc(prefix_len + len + 1);
        if (!out[i]) {
            INI__free_lines(out, i);
            return SDL_OutOfMemory();
        }
        SDL_memcpy(out[i], prefix, prefix_len);
        SDL_memcpy(out[i] + prefix_len, p, len);
        out[i][prefix_len + len] = '\0';
        p = next;
    }

    *lines = out;
    *count = total;
    return true;
}

/**
 * Ensure capacity for one more section.
 *
 * \returns false on OOM.
 *
 * \internal
 */
static bool INI__grow_sections(SDL_ini* ini) {
    if (ini->section_count < ini->section_capacity) {
        return true;
    }
    int new_cap = ini->section_capacity ? ini->section_capacity * 2 : 4;
    SDL_ini_section* tmp = (SDL_ini_section*)SDL_realloc(
        ini->sections,
        (size_t)new_cap * sizeof(*tmp));
    if (!tmp) {
        return SDL_OutOfMemory();
    }
    ini->sections = tmp;
    ini->section_capacity = new_cap;
    return true;
}

/**
 * Ensure capacity for one more item in a section.
 *
 * \returns false on OOM.
 *
 * \internal
 */
static bool INI__grow_items(SDL_ini_section* sec) {
    if (sec->item_count < sec->item_capacity) {
        return true;
    }
    int new_cap = sec->item_capacity ? sec->item_capacity * 2 : 8;
    SDL_ini_item* tmp = (SDL_ini_item*)SDL_realloc(
        sec->items,
        (size_t)new_cap * sizeof(*tmp));
    if (!tmp) {
        return SDL_OutOfMemory();
    }
    sec->items = tmp;
    sec->item_capacity = new_cap;
    return true;
}

/**
 * Add or get a section by name.
 *
 * \returns NULL on OOM.
 *
 * \internal
 */
static SDL_ini_section* INI__get_or_create_section(SDL_ini* ini, const char* name) {
    name = INI__section_name(name);
    SDL_ini_section* sec = INI__find_section(ini, name);
    if (sec) {
        return sec;
    }
    if (!INI__grow_sections(ini)) {
        return NULL;
    }
    sec = &ini->sections[ini->section_count];
    SDL_memset(sec, 0, sizeof(*sec));
    sec->name = SDL_strdup(name);
    if (!sec->name) {
        SDL_OutOfMemory();
        return NULL;
    }
    ini->section_count++;
    return sec;
}

/**
 * Free all memory owned by a section (not the section struct itself).
 *
 * \internal
 */
static void INI__free_section_contents(SDL_ini_section* sec) {
    for (int i = 0; i < sec->item_count; ++i) {
        if (sec->items[i].type == SDL_INI_ITEM_ENTRY) {
            SDL_free(sec->items[i].key);
            SDL_free(sec->items[i].value);
        }
        else if (sec->items[i].type == SDL_INI_ITEM_COMMENT) {
            SDL_free(sec->items[i].comment);
        }
        // BLANK items have no allocated memory.
    }
    SDL_free(sec->items);
    SDL_free(sec->name);
}

int INI_GetVersion(void) {
    return SDL_INI_VERSION;
}

SDL_ini* INI_Create(void) {
    SDL_ini* ini = (SDL_ini*)SDL_calloc(1, sizeof(*ini));
    if (!ini) {
        SDL_OutOfMemory();
    }
    return ini;
}

SDL_ini* INI_Load_IO(SDL_IOStream* src, bool closeio) {
    if (!src) {
        SDL_SetError("INI_Load_IO: src is NULL");
        return NULL;
    }

    size_t datasize = 0;
    char* data = (char*)SDL_LoadFile_IO(src, &datasize, closeio);
    if (!data) {
        return NULL; // SDL_GetError() already set
    }

    SDL_ini* ini = INI_Create();
    if (!ini) {
        SDL_free(data);
        return NULL;
    }

    ini->crlf = false;
    for (size_t i = 0; i < datasize; ++i) {
        if (data[i] == '\r') {
            ini->crlf = true;
            break;
        }
    }

    // Current section name (empty = global).
    const char* cur_section = "";
    int line_number = 1;

    // Skip a UTF-8 BOM at the start of the input.
    char* line = data;
    if (datasize >= 3 && SDL_memcmp(data, "\xEF\xBB\xBF", 3) == 0) {
        line += 3;
    }

    while (line && *line) {
        // End of Line: LF, CRLF, or a lone CR (classic Mac).
        char* eol = line;
        while (*eol && *eol != '\n' && *eol != '\r') {
            eol++;
        }
        char* next = NULL;
        if (*eol == '\r' && eol[1] == '\n') {
            next = eol + 2;
        }
        else if (*eol) {
            next = eol + 1;
        }
        *eol = '\0';

        char* trimmed = INI__trim(line);

        // Blank Line
        if (*trimmed == '\0') {
            SDL_ini_section* sec = INI__get_or_create_section(ini, cur_section);
            if (!sec) {
                INI_Destroy(ini);
                SDL_free(data);
                return NULL;
            }
            cur_section = sec->name;
            if (!INI__grow_items(sec)) {
                INI_Destroy(ini);
                SDL_free(data);
                return NULL;
            }
            SDL_ini_item* item = &sec->items[sec->item_count];
            SDL_memset(item, 0, sizeof(*item));
            item->type = SDL_INI_ITEM_BLANK;
            sec->item_count++;
            line = next;
            line_number++;
            continue;
        }

        // Comment
        if (*trimmed == '#' || *trimmed == ';') {
            SDL_ini_section* sec = INI__get_or_create_section(ini, cur_section);
            if (!sec) {
                INI_Destroy(ini);
                SDL_free(data);
                return NULL;
            }
            cur_section = sec->name;
            if (!INI__grow_items(sec)) {
                INI_Destroy(ini);
                SDL_free(data);
                return NULL;
            }
            SDL_ini_item* item = &sec->items[sec->item_count];
            SDL_memset(item, 0, sizeof(*item));
            item->type = SDL_INI_ITEM_COMMENT;
            item->comment = SDL_strdup(trimmed);
            if (!item->comment) {
                SDL_OutOfMemory();
                INI_Destroy(ini);
                SDL_free(data);
                return NULL;
            }
            sec->item_count++;
            line = next;
            line_number++;
            continue;
        }

        // Section
        if (*trimmed == '[') {
            char* close = SDL_strchr(trimmed, ']');
            if (close) {
                *close = '\0';
                char* sec_name = INI__trim(trimmed + 1);

                // An empty header ("[]") is malformed; treating it as the
                // global section would move its keys above earlier sections
                // on save and change the document's meaning.
                if (*sec_name == '\0') {
                    SDL_SetError("INI parse error on line %d: empty section name", line_number);
                    INI_Destroy(ini);
                    SDL_free(data);
                    return NULL;
                }

                // Ensure section exists.
                SDL_ini_section* sec = INI__get_or_create_section(ini, sec_name);
                if (!sec) {
                    INI_Destroy(ini);
                    SDL_free(data);
                    return NULL;
                }
                cur_section = sec->name; // point at the owned copy
            }
            else {
                SDL_SetError("INI parse error on line %d: missing closing bracket for section", line_number);
                INI_Destroy(ini);
                SDL_free(data);
                return NULL;
            }
            line = next;
            line_number++;
            continue;
        }

        // Key Value
        char* eq = SDL_strchr(trimmed, '=');
        if (eq) {
            *eq = '\0';
            char* key = INI__trim(trimmed);
            char* value = INI__unquote(INI__trim(eq + 1));

            // Make sure the current section exists.
            SDL_ini_section* sec = INI__get_or_create_section(ini, cur_section);
            if (!sec) {
                INI_Destroy(ini);
                SDL_free(data);
                return NULL;
            }

            // Grab the owned name pointer so cur_section stays valid.
            cur_section = sec->name;

            // Duplicate key in the same section: overwrite the existing value
            // instead of appending a second entry (matches set-path semantics).
            SDL_ini_item* existing = INI__find_entry(sec, key);
            if (existing) {
                char* new_value = SDL_strdup(value);
                if (!new_value) {
                    SDL_OutOfMemory();
                    INI_Destroy(ini);
                    SDL_free(data);
                    return NULL;
                }
                SDL_free(existing->value);
                existing->value = new_value;
                line = next;
                line_number++;
                continue;
            }

            if (!INI__grow_items(sec)) {
                INI_Destroy(ini);
                SDL_free(data);
                return NULL;
            }

            SDL_ini_item* item = &sec->items[sec->item_count];
            SDL_memset(item, 0, sizeof(*item));
            item->type = SDL_INI_ITEM_ENTRY;
            item->key = SDL_strdup(key);
            item->value = SDL_strdup(value);
            if (!item->key || !item->value) {
                SDL_free(item->key);
                SDL_free(item->value);
                SDL_OutOfMemory();
                INI_Destroy(ini);
                SDL_free(data);
                return NULL;
            }
            sec->item_count++;
        }
        // Lines without '=' are silently ignored.

        line = next;
        line_number++;
    }

    SDL_free(data);
    return ini;
}

SDL_ini* INI_Load(const char* file) {
    SDL_IOStream* io = SDL_IOFromFile(file, "r");
    if (!io) {
        return NULL;
    }
    return INI_Load_IO(io, true);
}

SDL_ini* INI_LoadString(const char* text) {
    if (!text) {
        SDL_SetError("INI_LoadString: text is NULL");
        return NULL;
    }
    return INI_Load_IO(SDL_IOFromConstMem(text, SDL_strlen(text)), true);
}

bool INI_Save_IO(SDL_ini* ini, SDL_IOStream* dst, bool closeio) {
    if (!ini || !dst) {
        if (closeio && dst) {
            SDL_CloseIO(dst);
        }
        return SDL_SetError("INI_Save_IO: invalid arguments");
    }

    const char* eol = ini->crlf ? "\r\n" : "\n";
    bool wrote_any = false;
    bool last_was_blank = false;

    // Write the global section first, regardless of
    // its position in the array. This is so that the
    // keys don't end up in other sections.
    for (int pass = 0; pass < 2; ++pass) {
        for (int s = 0; s < ini->section_count; ++s) {
            const SDL_ini_section* sec = &ini->sections[s];
            bool is_global = (sec->name[0] == '\0');

            // Pass 0 writes only the global section; pass 1 only named ones.
            if (is_global != (pass == 0)) {
                continue;
            }

            // Skip empty global section entirely.
            if (is_global && sec->item_count == 0) {
                continue;
            }

            if (!is_global) {
                // Add a blank line separator before section headers when needed.
                if (wrote_any && !last_was_blank) {
                    SDL_IOprintf(dst, "%s", eol);
                }
                SDL_IOprintf(dst, "[%s]%s", sec->name, eol);
                last_was_blank = false;
                wrote_any = true;
            }

            for (int i = 0; i < sec->item_count; ++i) {
                const SDL_ini_item* item = &sec->items[i];
                switch (item->type) {
                    case SDL_INI_ITEM_ENTRY: {
                        const char* val = item->value;
                        if (INI__needs_quoting(val)) {
                            char* esc = INI__escape(val);
                            if (!esc) {
                                if (closeio) {
                                    SDL_CloseIO(dst);
                                }
                                return false; // SDL_OutOfMemory() already set
                            }
                            SDL_IOprintf(dst, "%s = \"%s\"%s", item->key, esc, eol);
                            SDL_free(esc);
                        }
                        else {
                            SDL_IOprintf(dst, "%s = %s%s", item->key, val, eol);
                        }
                        last_was_blank = false;
                        break;
                    }
                    case SDL_INI_ITEM_COMMENT:
                        SDL_IOprintf(dst, "%s%s", item->comment, eol);
                        last_was_blank = false;
                        break;
                    case SDL_INI_ITEM_BLANK:
                        SDL_IOprintf(dst, "%s", eol);
                        last_was_blank = true;
                        break;
                }
                wrote_any = true;
            }
        }
    }

    if (closeio) {
        if (!SDL_CloseIO(dst)) {
            return false;
        }
    }
    ini->dirty = false;
    return true;
}

bool INI_Save(SDL_ini* ini, const char* file) {
    SDL_IOStream* io = SDL_IOFromFile(file, "w");
    if (!io) {
        return false;
    }
    return INI_Save_IO(ini, io, true);
}

char* INI_SaveString(SDL_ini* ini) {
    if (!ini) {
        SDL_SetError("INI_SaveString: ini is NULL");
        return NULL;
    }
    bool was_dirty = ini->dirty;
    SDL_IOStream* out = SDL_IOFromDynamicMem();
    if (!out || !INI_Save_IO(ini, out, false)) {
        if (out) {
            SDL_CloseIO(out);
        }
        ini->dirty = was_dirty;
        return NULL;
    }
    ini->dirty = was_dirty;
    SDL_SeekIO(out, 0, SDL_IO_SEEK_SET);
    return (char*)SDL_LoadFile_IO(out, NULL, true);
}

SDL_ini* INI_LoadStorage(SDL_Storage* storage, const char* path) {
    if (!storage || !path) {
        SDL_SetError("INI_LoadStorage: invalid arguments");
        return NULL;
    }
    if (!SDL_StorageReady(storage)) {
        SDL_SetError("INI_LoadStorage: storage is not ready");
        return NULL;
    }

    Uint64 size = 0;
    if (!SDL_GetStorageFileSize(storage, path, &size)) {
        return NULL; // SDL_GetError() already set
    }
    if (size >= SDL_SIZE_MAX) {
        SDL_SetError("INI_LoadStorage: file is too large");
        return NULL;
    }

    char* data = (char*)SDL_malloc((size_t)size + 1);
    if (!data) {
        return NULL; // SDL_OutOfMemory() already set
    }
    if (size > 0 && !SDL_ReadStorageFile(storage, path, data, size)) {
        SDL_free(data);
        return NULL;
    }

    SDL_ini* ini = INI_Load_IO(SDL_IOFromConstMem(data, (size_t)size), true);
    SDL_free(data);
    return ini;
}

bool INI_SaveStorage(SDL_ini* ini, SDL_Storage* storage, const char* path) {
    if (!ini || !storage || !path) {
        return SDL_SetError("INI_SaveStorage: invalid arguments");
    }
    if (!SDL_StorageReady(storage)) {
        return SDL_SetError("INI_SaveStorage: storage is not ready");
    }

    char* text = INI_SaveString(ini);
    if (!text) {
        return false;
    }
    bool result = SDL_WriteStorageFile(storage, path, text, SDL_strlen(text));
    SDL_free(text);
    if (result) {
        ini->dirty = false;
    }
    return result;
}

// Build "<pref path><file>"; the result must be freed with SDL_free().
static char* INI__pref_file(const char* org, const char* app, const char* file) {
    char* pref = SDL_GetPrefPath(org, app);
    if (!pref) {
        return NULL; // SDL_GetError() already set
    }
    char* path = NULL;
    if (SDL_asprintf(&path, "%s%s", pref, file) < 0) {
        path = NULL;
    }
    SDL_free(pref);
    return path;
}

SDL_ini* INI_LoadPref(const char* org, const char* app, const char* file) {
    if (!file) {
        SDL_SetError("INI_LoadPref: file is NULL");
        return NULL;
    }
    char* path = INI__pref_file(org, app, file);
    if (!path) {
        return NULL;
    }
    SDL_ini* ini = INI_Load(path);
    SDL_free(path);
    return ini;
}

bool INI_SavePref(SDL_ini* ini, const char* org, const char* app, const char* file) {
    if (!ini || !file) {
        return SDL_SetError("INI_SavePref: invalid arguments");
    }
    char* path = INI__pref_file(org, app, file);
    if (!path) {
        return false;
    }
    bool result = INI_Save(ini, path);
    SDL_free(path);
    return result;
}

SDL_ini* INI_Clone(const SDL_ini* ini) {
    if (!ini) {
        SDL_SetError("INI_Clone: ini is NULL");
        return NULL;
    }

    // Serialize to string, then parse back to get an independent deep copy.
    // The const cast is safe: INI_SaveString only mutates the dirty flag.
    bool saved_dirty = ini->dirty;
    char* text = INI_SaveString((SDL_ini*)ini);
    ((SDL_ini*)ini)->dirty = saved_dirty;
    if (!text) {
        return NULL;
    }

    SDL_ini* clone = INI_LoadString(text);
    SDL_free(text);
    if (clone) {
        clone->dirty = false;
    }
    return clone;
}

void INI_Destroy(SDL_ini* ini) {
    if (!ini) {
        return;
    }
    for (int i = 0; i < ini->section_count; ++i) {
        INI__free_section_contents(&ini->sections[i]);
    }
    SDL_free(ini->sections);
    SDL_free(ini);
}

const char* INI_GetString(const SDL_ini* ini, const char* section, const char* key, const char* default_value) {
    if (!ini || !key) {
        return default_value;
    }
    const SDL_ini_section* sec = INI__find_section(ini, section);
    if (!sec) {
        return default_value;
    }
    const SDL_ini_item* item = INI__find_entry(sec, key);
    if (!item) {
        return default_value;
    }
    return item->value;
}

bool INI_HasSection(const SDL_ini* ini, const char* section) {
    if (!ini) {
        return false;
    }
    const SDL_ini_section* sec = INI__find_section(ini, section);
    if (!sec) {
        return false;
    }
    // A section counts as present only if it holds at least one key/value.
    for (int i = 0; i < sec->item_count; ++i) {
        // Comments or blank lines are not considered as filling a section.
        if (sec->items[i].type == SDL_INI_ITEM_ENTRY) {
            return true;
        }
    }
    return false;
}

bool INI_HasKey(const SDL_ini* ini, const char* section, const char* key) {
    if (!ini || !key) {
        return false;
    }
    const SDL_ini_section* sec = INI__find_section(ini, section);
    if (!sec) {
        return false;
    }
    return INI__find_entry(sec, key) != NULL;
}

bool INI_HasValue(const SDL_ini* ini, const char* section, const char* key) {
    if (!ini || !key) {
        return false;
    }
    const SDL_ini_section* sec = INI__find_section(ini, section);
    if (!sec) {
        return false;
    }
    const SDL_ini_item* item = INI__find_entry(sec, key);
    return item != NULL && item->value && item->value[0] != '\0';
}

bool INI_IsDirty(const SDL_ini* ini) {
    if (!ini) {
        return false;
    }
    return ini->dirty;
}

void INI_SetDirty(SDL_ini* ini, bool dirty) {
    if (ini) {
        ini->dirty = dirty;
    }
}

Sint64 INI_GetInt(const SDL_ini* ini, const char* section, const char* key, Sint64 default_value) {
    const char* str = INI_GetString(ini, section, key, NULL);
    if (!str) {
        return default_value;
    }
    // Detect a 0x/0X prefix for hex; otherwise parse base 10 so a leading
    // zero ("010") is decimal 10, not octal 8.
    const char* p = str;
    while (*p == ' ' || *p == '\t') {
        ++p;
    }
    if (*p == '+' || *p == '-') {
        ++p;
    }
    int base = (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) ? 16 : 10;
    char* endp = NULL;
    Sint64 val = SDL_strtoll(str, &endp, base);
    if (endp == str) {
        return default_value; // no digits parsed
    }
    return val;
}

Uint32 INI_GetUint32(const SDL_ini* ini, const char* section, const char* key, Uint32 default_value) {
    // -1 is out of range, so it marks a missing or unparsable value.
    Sint64 val = INI_GetInt(ini, section, key, -1);
    if (val < 0 || val > (Sint64)SDL_MAX_UINT32) {
        return default_value;
    }
    return (Uint32)val;
}

double INI_GetDouble(const SDL_ini* ini, const char* section, const char* key, double default_value) {
    const char* str = INI_GetString(ini, section, key, NULL);
    if (!str) {
        return default_value;
    }
    char* endp = NULL;
    double val = SDL_strtod(str, &endp);
    if (endp == str) {
        return default_value;
    }
    return val;
}

float INI_GetFloat(const SDL_ini* ini, const char* section, const char* key, float default_value) {
    return (float)INI_GetDouble(ini, section, key, (double)default_value);
}

bool INI_GetBoolean(const SDL_ini* ini, const char* section, const char* key, bool default_value) {
    const char* str = INI_GetString(ini, section, key, NULL);
    if (!str) {
        return default_value;
    }
    if (SDL_strcasecmp(str, "1") == 0 ||
        SDL_strcasecmp(str, "true") == 0 ||
        SDL_strcasecmp(str, "t") == 0 ||
        SDL_strcasecmp(str, "yes") == 0 ||
        SDL_strcasecmp(str, "y") == 0 ||
        SDL_strcasecmp(str, "on") == 0 ||
        SDL_strcasecmp(str, "enabled") == 0 ||
        SDL_strcasecmp(str, "enable") == 0 ||
        SDL_strcasecmp(str, "active") == 0) {
        return true;
    }

    if (SDL_strcasecmp(str, "0") == 0 ||
        SDL_strcasecmp(str, "false") == 0 ||
        SDL_strcasecmp(str, "f") == 0 ||
        SDL_strcasecmp(str, "no") == 0 ||
        SDL_strcasecmp(str, "n") == 0 ||
        SDL_strcasecmp(str, "off") == 0 ||
        SDL_strcasecmp(str, "disabled") == 0 ||
        SDL_strcasecmp(str, "disable") == 0 ||
        SDL_strcasecmp(str, "inactive") == 0 ||
        SDL_strcasecmp(str, "none") == 0) {
        return false;
    }
    return default_value;
}

SDL_Keycode INI_GetKeycode(const SDL_ini* ini, const char* section, const char* key, SDL_Keycode default_value) {
    const char* str = INI_GetString(ini, section, key, NULL);
    if (!str) {
        return default_value;
    }
    SDL_Keycode val = SDL_GetKeyFromName(str);
    if (val == SDLK_UNKNOWN) {
        return default_value;
    }
    return val;
}

SDL_Scancode INI_GetScancode(const SDL_ini* ini, const char* section, const char* key, SDL_Scancode default_value) {
    const char* str = INI_GetString(ini, section, key, NULL);
    if (!str) {
        return default_value;
    }
    SDL_Scancode val = SDL_GetScancodeFromName(str);
    if (val == SDL_SCANCODE_UNKNOWN) {
        return default_value;
    }
    return val;
}

SDL_GamepadButton INI_GetGamepadButton(const SDL_ini* ini, const char* section, const char* key, SDL_GamepadButton default_value) {
    const char* str = INI_GetString(ini, section, key, NULL);
    if (!str) {
        return default_value;
    }
    SDL_GamepadButton val = SDL_GetGamepadButtonFromString(str);
    if (val == SDL_GAMEPAD_BUTTON_INVALID) {
        return default_value;
    }
    return val;
}

SDL_GamepadAxis INI_GetGamepadAxis(const SDL_ini* ini, const char* section, const char* key, SDL_GamepadAxis default_value) {
    const char* str = INI_GetString(ini, section, key, NULL);
    if (!str) {
        return default_value;
    }
    SDL_GamepadAxis val = SDL_GetGamepadAxisFromString(str);
    if (val == SDL_GAMEPAD_AXIS_INVALID) {
        return default_value;
    }
    return val;
}

SDL_Color INI_GetColor(const SDL_ini* ini, const char* section, const char* key, SDL_Color default_value) {
    const char* str = INI_GetString(ini, section, key, NULL);
    if (!str) {
        return default_value;
    }
    Uint8 c[4] = {0, 0, 0, 255};
    if (str[0] == '#') {
        size_t len = SDL_strlen(str + 1);
        if (len != 6 && len != 8) {
            return default_value;
        }
        for (size_t i = 0; i < len; ++i) {
            char ch = str[1 + i];
            int digit;
            if (ch >= '0' && ch <= '9') {
                digit = ch - '0';
            }
            else if (ch >= 'a' && ch <= 'f') {
                digit = ch - 'a' + 10;
            }
            else if (ch >= 'A' && ch <= 'F') {
                digit = ch - 'A' + 10;
            }
            else {
                return default_value;
            }
            if (i % 2 == 0) {
                c[i / 2] = (Uint8)(digit << 4);
            }
            else {
                c[i / 2] |= (Uint8)digit;
            }
        }
    }
    else {
        double vals[4];
        int count = INI__parse_numbers(str, true, vals, 4);
        if (count < 3) {
            return default_value;
        }
        for (int i = 0; i < count; ++i) {
            if (vals[i] < 0 || vals[i] > 255) {
                return default_value;
            }
            c[i] = (Uint8)vals[i];
        }
    }
    SDL_Color color = {c[0], c[1], c[2], c[3]};
    return color;
}

SDL_Point INI_GetPoint(const SDL_ini* ini, const char* section, const char* key, SDL_Point default_value) {
    const char* str = INI_GetString(ini, section, key, NULL);
    double v[2];
    if (!str || INI__parse_numbers(str, true, v, 2) != 2) {
        return default_value;
    }
    SDL_Point point = {(int)v[0], (int)v[1]};
    return point;
}

SDL_FPoint INI_GetFPoint(const SDL_ini* ini, const char* section, const char* key, SDL_FPoint default_value) {
    const char* str = INI_GetString(ini, section, key, NULL);
    double v[2];
    if (!str || INI__parse_numbers(str, false, v, 2) != 2) {
        return default_value;
    }
    SDL_FPoint point = {(float)v[0], (float)v[1]};
    return point;
}

SDL_Rect INI_GetRect(const SDL_ini* ini, const char* section, const char* key, SDL_Rect default_value) {
    const char* str = INI_GetString(ini, section, key, NULL);
    double v[4];
    if (!str || INI__parse_numbers(str, true, v, 4) != 4) {
        return default_value;
    }
    SDL_Rect rect = {(int)v[0], (int)v[1], (int)v[2], (int)v[3]};
    return rect;
}

SDL_FRect INI_GetFRect(const SDL_ini* ini, const char* section, const char* key, SDL_FRect default_value) {
    const char* str = INI_GetString(ini, section, key, NULL);
    double v[4];
    if (!str || INI__parse_numbers(str, false, v, 4) != 4) {
        return default_value;
    }
    SDL_FRect rect = {(float)v[0], (float)v[1], (float)v[2], (float)v[3]};
    return rect;
}

int INI_GetEnum(const SDL_ini* ini, const char* section, const char* key, const char* const* names, int default_value) {
    const char* str = INI_GetString(ini, section, key, NULL);
    if (!str || !names) {
        return default_value;
    }
    for (int i = 0; names[i]; ++i) {
        if (SDL_strcasecmp(str, names[i]) == 0) {
            return i;
        }
    }
    return default_value;
}

char* INI_GetComment(const SDL_ini* ini, const char* section, const char* key) {
    if (!ini) {
        return NULL;
    }
    const SDL_ini_section* sec = INI__find_section(ini, section);
    int start = 0;
    int count = 0;
    if (!sec || !INI__find_comment_block(sec, key, &start, &count) || count == 0) {
        return NULL;
    }

    // Strip the ; or # prefix and one following space from each line.
    size_t size = 0;
    for (int i = start; i < start + count; ++i) {
        const char* text = sec->items[i].comment + 1;
        if (*text == ' ') {
            ++text;
        }
        size += SDL_strlen(text) + 1;
    }
    char* out = (char*)SDL_malloc(size);
    if (!out) {
        SDL_OutOfMemory();
        return NULL;
    }
    char* d = out;
    for (int i = start; i < start + count; ++i) {
        const char* text = sec->items[i].comment + 1;
        if (*text == ' ') {
            ++text;
        }
        size_t len = SDL_strlen(text);
        SDL_memcpy(d, text, len);
        d += len;
        *d++ = (i < start + count - 1) ? '\n' : '\0';
    }
    return out;
}

bool INI_SetString(SDL_ini* ini, const char* section, const char* key, const char* value) {
    if (!ini || !key) {
        return SDL_SetError("INI_SetString: invalid arguments");
    }
    if (!value) {
        value = "";
    }

    const char* sec_name = INI__section_name(section);
    if (!INI__valid_section_name(sec_name)) {
        return SDL_SetError("INI_SetString: section name contains INI syntax characters or padding whitespace");
    }
    if (!INI__valid_key(key)) {
        return SDL_SetError("INI_SetString: key contains INI syntax characters or padding whitespace");
    }
    SDL_ini_section* sec = INI__get_or_create_section(ini, sec_name);
    if (!sec) {
        return false;
    }

    // Update existing key if it exists.
    SDL_ini_item* item = INI__find_entry(sec, key);
    if (item) {
        char* new_value = SDL_strdup(value);
        if (!new_value) {
            return SDL_OutOfMemory();
        }
        SDL_free(item->value);
        item->value = new_value;
        ini->dirty = true;
        return true;
    }

    // Append new entry.
    if (!INI__grow_items(sec)) {
        return false;
    }
    item = &sec->items[sec->item_count];
    SDL_memset(item, 0, sizeof(*item));
    item->type = SDL_INI_ITEM_ENTRY;
    item->key = SDL_strdup(key);
    item->value = SDL_strdup(value);
    if (!item->key || !item->value) {
        SDL_free(item->key);
        SDL_free(item->value);
        return SDL_OutOfMemory();
    }
    sec->item_count++;
    ini->dirty = true;
    return true;
}

bool INI_SetInt(SDL_ini* ini, const char* section, const char* key, Sint64 value) {
    char buf[24];
    SDL_snprintf(buf, sizeof(buf), "%" SDL_PRIs64, value);
    return INI_SetString(ini, section, key, buf);
}

bool INI_SetDouble(SDL_ini* ini, const char* section, const char* key, double value) {
    char buf[32];
    SDL_snprintf(buf, sizeof(buf), "%.17g", value);
    return INI_SetString(ini, section, key, buf);
}

bool INI_SetFloat(SDL_ini* ini, const char* section, const char* key, float value) {
    char buf[24];
    SDL_snprintf(buf, sizeof(buf), "%.8g", (double)value);
    return INI_SetString(ini, section, key, buf);
}

bool INI_SetBoolean(SDL_ini* ini, const char* section, const char* key, bool value) {
    return INI_SetString(ini, section, key, value ? "true" : "false");
}

bool INI_SetKeycode(SDL_ini* ini, const char* section, const char* key, SDL_Keycode value) {
    const char* name = (value == SDLK_UNKNOWN) ? NULL : SDL_GetKeyName(value);
    if (!name || name[0] == '\0') {
        return SDL_SetError("INI_SetKeycode: invalid keycode");
    }
    return INI_SetString(ini, section, key, name);
}

bool INI_SetScancode(SDL_ini* ini, const char* section, const char* key, SDL_Scancode value) {
    const char* name = (value == SDL_SCANCODE_UNKNOWN) ? NULL : SDL_GetScancodeName(value);
    if (!name || name[0] == '\0') {
        return SDL_SetError("INI_SetScancode: invalid scancode");
    }
    return INI_SetString(ini, section, key, name);
}

bool INI_SetGamepadButton(SDL_ini* ini, const char* section, const char* key, SDL_GamepadButton value) {
    const char* name = (value == SDL_GAMEPAD_BUTTON_INVALID) ? NULL : SDL_GetGamepadStringForButton(value);
    if (!name || name[0] == '\0') {
        return SDL_SetError("INI_SetGamepadButton: invalid gamepad button");
    }
    return INI_SetString(ini, section, key, name);
}

bool INI_SetGamepadAxis(SDL_ini* ini, const char* section, const char* key, SDL_GamepadAxis value) {
    const char* name = (value == SDL_GAMEPAD_AXIS_INVALID) ? NULL : SDL_GetGamepadStringForAxis(value);
    if (!name || name[0] == '\0') {
        return SDL_SetError("INI_SetGamepadAxis: invalid gamepad axis");
    }
    return INI_SetString(ini, section, key, name);
}

bool INI_SetColor(SDL_ini* ini, const char* section, const char* key, SDL_Color value) {
    char buf[10];
    if (value.a == 255) {
        SDL_snprintf(buf, sizeof(buf), "#%02X%02X%02X", value.r, value.g, value.b);
    }
    else {
        SDL_snprintf(buf, sizeof(buf), "#%02X%02X%02X%02X", value.r, value.g, value.b, value.a);
    }
    return INI_SetString(ini, section, key, buf);
}

bool INI_SetPoint(SDL_ini* ini, const char* section, const char* key, SDL_Point value) {
    char buf[32];
    SDL_snprintf(buf, sizeof(buf), "%d, %d", value.x, value.y);
    return INI_SetString(ini, section, key, buf);
}

bool INI_SetFPoint(SDL_ini* ini, const char* section, const char* key, SDL_FPoint value) {
    char buf[48];
    SDL_snprintf(buf, sizeof(buf), "%.8g, %.8g", (double)value.x, (double)value.y);
    return INI_SetString(ini, section, key, buf);
}

bool INI_SetRect(SDL_ini* ini, const char* section, const char* key, SDL_Rect value) {
    char buf[64];
    SDL_snprintf(buf, sizeof(buf), "%d, %d, %d, %d", value.x, value.y, value.w, value.h);
    return INI_SetString(ini, section, key, buf);
}

bool INI_SetFRect(SDL_ini* ini, const char* section, const char* key, SDL_FRect value) {
    char buf[96];
    SDL_snprintf(buf, sizeof(buf), "%.8g, %.8g, %.8g, %.8g", (double)value.x, (double)value.y, (double)value.w, (double)value.h);
    return INI_SetString(ini, section, key, buf);
}

bool INI_SetEnum(SDL_ini* ini, const char* section, const char* key, const char* const* names, int value) {
    if (!names || value < 0) {
        return SDL_SetError("INI_SetEnum: invalid enum value");
    }
    // Walk up to value so an index past the NULL terminator is never read.
    for (int i = 0; i <= value; ++i) {
        if (!names[i]) {
            return SDL_SetError("INI_SetEnum: invalid enum value");
        }
    }
    return INI_SetString(ini, section, key, names[value]);
}

bool INI_SetComment(SDL_ini* ini, const char* section, const char* key, const char* comment) {
    if (!ini) {
        return SDL_SetError("INI_SetComment: invalid arguments");
    }
    if (!comment) {
        comment = "";
    }

    const char* sec_name = INI__section_name(section);
    SDL_ini_section* sec = INI__find_section(ini, sec_name);
    if (key) {
        if (!sec || !INI__find_entry(sec, key)) {
            return SDL_SetError("INI_SetComment: key not found");
        }
    }
    else if (!sec && !INI__valid_section_name(sec_name)) {
        return SDL_SetError("INI_SetComment: section name contains INI syntax characters or padding whitespace");
    }

    char** lines = NULL;
    int line_count = 0;
    if (!INI__split_comment(comment, &lines, &line_count)) {
        return false;
    }

    // Removing a comment from a section that doesn't exist is a no-op.
    if (!sec && line_count == 0) {
        return true;
    }
    if (!sec) {
        sec = INI__get_or_create_section(ini, sec_name);
        if (!sec) {
            INI__free_lines(lines, line_count);
            return false;
        }
    }

    int start = 0;
    int old_count = 0;
    INI__find_comment_block(sec, key, &start, &old_count);

    // Leave the INI clean when the comment is unchanged.
    bool same = (old_count == line_count);
    for (int i = 0; same && i < line_count; ++i) {
        same = (SDL_strcmp(sec->items[start + i].comment, lines[i]) == 0);
    }
    if (same) {
        INI__free_lines(lines, line_count);
        return true;
    }

    int new_item_count = sec->item_count - old_count + line_count;
    if (new_item_count > sec->item_capacity) {
        SDL_ini_item* tmp = (SDL_ini_item*)SDL_realloc(
            sec->items,
            (size_t)new_item_count * sizeof(*tmp));
        if (!tmp) {
            INI__free_lines(lines, line_count);
            return SDL_OutOfMemory();
        }
        sec->items = tmp;
        sec->item_capacity = new_item_count;
    }

    // Replace the old block with the new lines, shifting the items after it.
    for (int i = start; i < start + old_count; ++i) {
        SDL_free(sec->items[i].comment);
    }
    SDL_memmove(&sec->items[start + line_count], &sec->items[start + old_count], (size_t)(sec->item_count - start - old_count) * sizeof(sec->items[0]));
    for (int i = 0; i < line_count; ++i) {
        SDL_ini_item* item = &sec->items[start + i];
        SDL_memset(item, 0, sizeof(*item));
        item->type = SDL_INI_ITEM_COMMENT;
        item->comment = lines[i];
    }
    SDL_free(lines);
    sec->item_count = new_item_count;
    ini->dirty = true;
    return true;
}

bool INI_RemoveKey(SDL_ini* ini, const char* section, const char* key) {
    if (!ini || !key) {
        return SDL_SetError("INI_RemoveKey: invalid arguments");
    }
    SDL_ini_section* sec = INI__find_section(ini, section);
    if (!sec) {
        return false;
    }
    for (int i = 0; i < sec->item_count; ++i) {
        if (sec->items[i].type == SDL_INI_ITEM_ENTRY &&
            SDL_strcasecmp(sec->items[i].key, key) == 0) {
            SDL_free(sec->items[i].key);
            SDL_free(sec->items[i].value);
            // Shift remaining items down to preserve order.
            SDL_memmove(&sec->items[i], &sec->items[i + 1], (size_t)(sec->item_count - 1 - i) * sizeof(sec->items[0]));
            sec->item_count--;
            ini->dirty = true;
            return true;
        }
    }
    return false;
}

bool INI_RemoveSection(SDL_ini* ini, const char* section) {
    if (!ini) {
        return SDL_SetError("INI_RemoveSection: invalid arguments");
    }
    const char* sec_name = INI__section_name(section);
    for (int i = 0; i < ini->section_count; ++i) {
        if (SDL_strcasecmp(ini->sections[i].name, sec_name) == 0) {
            INI__free_section_contents(&ini->sections[i]);
            SDL_memmove(&ini->sections[i], &ini->sections[i + 1], (size_t)(ini->section_count - 1 - i) * sizeof(ini->sections[0]));
            ini->section_count--;
            ini->dirty = true;
            return true;
        }
    }
    return false;
}

void INI_EnumerateSections(const SDL_ini* ini, INI_EnumerateSectionsCallback callback, void* userdata) {
    if (!ini || !callback) {
        return;
    }
    for (int i = 0; i < ini->section_count; ++i) {
        callback(userdata, ini, ini->sections[i].name);
    }
}

void INI_EnumerateKeys(const SDL_ini* ini, const char* section, INI_EnumerateKeysCallback callback, void* userdata) {
    if (!ini || !callback) {
        return;
    }
    const SDL_ini_section* sec = INI__find_section(ini, section);
    if (!sec) {
        return;
    }
    // The callback always receives the canonical "" for the global section,
    // matching INI_EnumerateSections(), even when the caller passed NULL.
    const char* sec_name = INI__section_name(section);
    for (int i = 0; i < sec->item_count; ++i) {
        if (sec->items[i].type == SDL_INI_ITEM_ENTRY) {
            callback(userdata, ini, sec_name, sec->items[i].key, sec->items[i].value);
        }
    }
}

bool INI_Merge(SDL_ini* dest, const SDL_ini* src) {
    if (!dest || !src) {
        return SDL_SetError("INI_Merge: invalid arguments");
    }
    for (int s = 0; s < src->section_count; ++s) {
        const SDL_ini_section* sec = &src->sections[s];
        for (int i = 0; i < sec->item_count; ++i) {
            if (sec->items[i].type == SDL_INI_ITEM_ENTRY) {
                if (!INI_SetString(dest, sec->name, sec->items[i].key, sec->items[i].value)) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool INI_Merge_IO(SDL_ini* dest, SDL_IOStream* src, bool closeio) {
    SDL_ini* tmp = INI_Load_IO(src, closeio);
    if (!tmp) {
        return false;
    }
    bool ok = INI_Merge(dest, tmp);
    INI_Destroy(tmp);
    return ok;
}

bool INI_MergeFile(SDL_ini* dest, const char* file) {
    SDL_ini* tmp = INI_Load(file);
    if (!tmp) {
        return false;
    }
    bool ok = INI_Merge(dest, tmp);
    INI_Destroy(tmp);
    return ok;
}

SDL_ini* INI_LoadMultiple(const char** files) {
    if (!files) {
        SDL_SetError("INI_LoadMultiple: files is NULL");
        return NULL;
    }
    SDL_ini* ini = INI_Create();
    if (!ini) {
        return NULL;
    }
    for (int i = 0; files[i]; ++i) {
        if (!INI_MergeFile(ini, files[i])) {
            INI_Destroy(ini);
            return NULL;
        }
    }
    return ini;
}

int INI_GetSectionCount(const SDL_ini* ini) {
    if (!ini) return 0;
    return ini->section_count;
}

const char* INI_GetSection(const SDL_ini* ini, int index) {
    if (!ini || index < 0 || index >= ini->section_count) return NULL;
    return ini->sections[index].name;
}

int INI_GetKeyCount(const SDL_ini* ini, const char* section) {
    if (!ini) return 0;
    const SDL_ini_section* sec = INI__find_section(ini, INI__section_name(section));
    if (!sec) return 0;
    int count = 0;
    for (int i = 0; i < sec->item_count; ++i) {
        if (sec->items[i].type == SDL_INI_ITEM_ENTRY) ++count;
    }
    return count;
}

const char* INI_GetKey(const SDL_ini* ini, const char* section, int index) {
    if (!ini || index < 0) return NULL;
    const SDL_ini_section* sec = INI__find_section(ini, INI__section_name(section));
    if (!sec) return NULL;
    int count = 0;
    for (int i = 0; i < sec->item_count; ++i) {
        if (sec->items[i].type == SDL_INI_ITEM_ENTRY) {
            if (count == index) return sec->items[i].key;
            ++count;
        }
    }
    return NULL;
}

const char* INI_GetKeyValue(const SDL_ini* ini, const char* section, int index) {
    if (!ini || index < 0) return NULL;
    const SDL_ini_section* sec = INI__find_section(ini, INI__section_name(section));
    if (!sec) return NULL;
    int count = 0;
    for (int i = 0; i < sec->item_count; ++i) {
        if (sec->items[i].type == SDL_INI_ITEM_ENTRY) {
            if (count == index) return sec->items[i].value;
            ++count;
        }
    }
    return NULL;
}

#endif /* SDL_INI_IMPLEMENTATION_ONCE */
#endif /* SDL_INI_IMPLEMENTATION */
