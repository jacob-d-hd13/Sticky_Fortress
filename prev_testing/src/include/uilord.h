#if !defined(UILORD_H)
#define UILORD_H

#include "types.h"
#include <stdlib.h>

ui_lord *initialize_ui_lord(prog_params_data_lord *prog_params_data, draw_data_lord *draw_data, world_params_data_lord *world_params_data);
void delete_ui_lord(ui_lord *uil);
void update_ui_text(world *wrl, ui_lord *uil, world_params_data_lord *world_params_data, prog_params_data_lord *prog_params_data);
void update_ui_buttons(ui_lord *uil, prog_params_data_lord *prog_params_data);
void update_ui_lord(ui_lord *uil, world_params_data_lord *world_params_data, prog_params_data_lord *prog_params_data, world *wrl);
void draw_ui_lord(ui_lord *uil, world_params_data_lord *world_params_data, draw_data_lord *draw_data);

#endif