#if !defined(DRAW_H)
#define DRAW_H

#include "types.h"

void draw_gui_pannel(gui_pannel guip);
void draw_gui_text(gui_text guitx, draw_data_lord *draw_data);
void draw_gui_button(gui_button guibt, draw_data_lord *draw_data);
void draw_dwarf(world *wrl, dwarf dw, prog_params_data_lord *prog_params_data, draw_data_lord *draw_data);
void draw_item(item i, prog_params_data_lord *prog_params_data, draw_data_lord *draw_data);
void draw_world_graphics(world *wrl, prog_params_data_lord *prog_params_data, world_params_data_lord *world_params_data, draw_data_lord *draw_data);

#endif