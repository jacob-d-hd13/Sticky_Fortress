#include "draw.h"
#include <raylib.h>

void draw_gui_pannel(gui_pannel guip) // Draw pannel
{
    DrawRectangle(guip.start_coords.x, guip.start_coords.y, guip.canv_size_coords.x, guip.canv_size_coords.y, guip.background_color);

    DrawRectangle(guip.start_coords.x + (guip.canv_size_coords.x / 50), (guip.start_coords.y + guip.canv_size_coords.y) - 2, guip.canv_size_coords.x - ((guip.canv_size_coords.x / 50) * 2), 1, (Color){255, 255, 255, 120});
    DrawRectangle(guip.start_coords.x + (guip.canv_size_coords.x / 50), (guip.start_coords.y + guip.canv_size_coords.y) - 4, guip.canv_size_coords.x - ((guip.canv_size_coords.x / 50) * 2), 1, (Color){255, 255, 255, 120});

    DrawRectangle(guip.start_coords.x + (guip.canv_size_coords.x / 50), guip.start_coords.y + 2, guip.canv_size_coords.x - ((guip.canv_size_coords.x / 50) * 2), 1, (Color){255, 255, 255, 120});
    DrawRectangle(guip.start_coords.x + (guip.canv_size_coords.x / 50), guip.start_coords.y + 4, guip.canv_size_coords.x - ((guip.canv_size_coords.x / 50) * 2), 1, (Color){255, 255, 255, 120});
}

void draw_gui_text(gui_text guitx, draw_data_lord *draw_data) // Draw text
{
    DrawTextEx(draw_data->main_font, guitx.text, (Vector2) {guitx.start_coords.x, guitx.start_coords.y}, (float) guitx.font_size, (float) 2, guitx.font_color);
}

void draw_gui_button(gui_button guibt, draw_data_lord *draw_data)
{
    DrawRectangle(guibt.start_coords.x, guibt.start_coords.y, guibt.canv_size_coords.x, guibt.canv_size_coords.y, guibt.background_color);
    DrawTextEx(draw_data->main_font, guibt.text, (Vector2) {guibt.start_coords.x + 1, guibt.start_coords.y + 1}, (float) guibt.font_size, (float) 1, guibt.font_color);
}

void draw_dwarf(world *wrl, dwarf dw, prog_params_data_lord *prog_params_data, draw_data_lord *draw_data) // Draw dwarf(ASCII)
{
    DrawTextEx(draw_data->main_font, dw.char_value, (Vector2) {dw.coords.x * prog_params_data->rect_size.x + 1, dw.coords.y * prog_params_data->rect_size.y - 1}, (float) prog_params_data->rect_size.y * 1.3, (float) 1, dw.drawing_color);

    char *dw_hunger_text = malloc(prog_params_data->text_buffer_size);
    sprintf(dw_hunger_text, "%.2f", dw.hunger);
    DrawTextEx(draw_data->main_font, dw_hunger_text, (Vector2) {dw.coords.x * prog_params_data->rect_size.x - (sizeof(dw_hunger_text) / sizeof(char)), dw.coords.y * prog_params_data->rect_size.y - 10}, 13, (float) 1, YELLOW);

    free(dw_hunger_text);
}

void draw_item(item i, prog_params_data_lord *prog_params_data, draw_data_lord *draw_data) // Draw item(ASCII)
{
    DrawTextEx(draw_data->main_font, i.char_value, (Vector2) {i.coords.x * prog_params_data->rect_size.x + 1, i.coords.y * prog_params_data->rect_size.y - 1}, (float) prog_params_data->rect_size.y * 2, (float) 1, YELLOW);    

    char *im_num_text = malloc(prog_params_data->text_buffer_size);
    sprintf(im_num_text, "%.0f", i.number);
    DrawTextEx(draw_data->main_font, im_num_text, (Vector2) {i.coords.x * prog_params_data->rect_size.x, i.coords.y * prog_params_data->rect_size.y - 10}, (float) 14, (float) 1, RED); 

    free(im_num_text);
}

void draw_world_graphics(world *wrl, prog_params_data_lord *prog_params_data, world_params_data_lord *world_params_data, draw_data_lord *draw_data)
{
    for (int x = 0; x < wrl->map_size.x; x++) // Drawing map
    {
        for (int y = 0; y < wrl->map_size.y; y++)
        {
            if (wrl->map[cell_id_in_map(x, y, wrl->map_size.x)].is_selected == true) // If cell is selected
            {
                DrawRectangle(x * prog_params_data->rect_size.x, y * prog_params_data->rect_size.y, prog_params_data->rect_size.x + 1, prog_params_data->rect_size.y + 1, GOLD);
            }

            DrawRectangle(x * prog_params_data->rect_size.x + 1, y * prog_params_data->rect_size.y + 1, prog_params_data->rect_size.x - 1, prog_params_data->rect_size.y - 1, wrl->map[cell_id_in_map(x, y, wrl->map_size.x)].land_type.draw_color);
        }
    }

    for (int x = 0; x < world_params_data->food_exists; x++) // Draw items
    {
        draw_item(wrl->items[x], prog_params_data, draw_data);
    }

    for (int x = 0; x < world_params_data->start_dwarves_number; x++) // Draw dwarves
    {
        draw_dwarf(wrl, wrl->dwarves[x], prog_params_data, draw_data);
    }
}