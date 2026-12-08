#include <stdio.h>
#include <string.h>
#include "globals.h"
#include "log.h"
#include "ui.h"
#include "ui_txt.h"
#include "scenes.h"

#if defined(VER_SDL) && VER_SDL == 1
    #include "ui_sdl.h"
#elif defined(VER_NC) && VER_NC == 1
    #include "ui_nc.h"
#endif

#include <string.h>

int ui_init(void) {
    if (fallback_mode) {
        return ui_txt_init();
    }

#if defined(VER_SDL) && VER_SDL == 1
    if (ui_sdl_init() != 0) {
        fprintf(stderr, "Warning: ui_sdl_init() failed. Switching to text mode.\n");
        var_log("s","Warning: ui_sdl_init() failed. Switching to text mode.");
        fallback_mode = 1;
        return ui_txt_init();
    }
#elif defined(VER_NC) && VER_NC == 1
    if (ui_nc_init() != 0) {
        fprintf(stderr, "Warning: ui_nc_init() failed. Switching to text mode.\n");
        var_log("s","Warning: ui_nc_init() failed. Switching to text mode.");
        fallback_mode = 1;
        return ui_txt_init();
    }
#else
    return ui_txt_init();
#endif

    return 0;
}

int ui_show_scene(const char *sid, int force_alt) {
    if (fallback_mode) {
        return ui_txt_show_scene(sid, force_alt);
    }

#if defined(VER_SDL) && VER_SDL == 1
    return ui_sdl_show_scene(sid, force_alt);
#elif defined(VER_NC) && VER_NC == 1
    return ui_nc_show_scene(sid, force_alt);
#else
    return ui_txt_show_scene(sid, force_alt);
#endif
}

void ui_close(void) {
    if (fallback_mode) {
        ui_txt_close();
        return;
    }

#if defined(VER_SDL) && VER_SDL == 1
    ui_sdl_close();
#elif defined(VER_NC) && VER_NC == 1
    ui_nc_close();
#else
    ui_txt_close();
#endif
}