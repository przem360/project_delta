#ifndef UI_NC_H
#define UI_NC_H

#include "ui.h"

int ui_nc_init(void);
int ui_nc_show_scene(const char *sid, int force_alt);
void ui_nc_close(void);

#endif