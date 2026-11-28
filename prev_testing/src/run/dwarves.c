#include "dwarves.h"
#include <raylib.h>
#include <time.h>
#include <stdlib.h>
#include "logging.h"

// Aaaaaaaargh
// TODO: Fix all

bool move_dwarf(direction direct, dwarf *dw, world *wrl)
{
    switch (direct)
    {
    case RIGHT:
        if (dw->coords.x + 1 < wrl->map_size.x && wrl->map[cell_id_in_map(dw->coords.x + 1, dw->coords.y, wrl->map_size.x)].land_type.can_be_occupied)
        {
            wrl->map[cell_id_in_map(dw->coords.x, dw->coords.y, wrl->map_size.x)].is_occupied = false;
            dw->coords.x++;

            wrl->map[cell_id_in_map(dw->coords.x, dw->coords.y, wrl->map_size.x)].is_occupied = true;
        }
        else
        {
            return false;
        }

        break;
    case LEFT:
        if (dw->coords.x - 1 >= 0 && wrl->map[cell_id_in_map(dw->coords.x - 1, dw->coords.y, wrl->map_size.x)].land_type.can_be_occupied)
        {
            wrl->map[cell_id_in_map(dw->coords.x, dw->coords.y, wrl->map_size.x)].is_occupied = false;
            dw->coords.x--;

            wrl->map[cell_id_in_map(dw->coords.x, dw->coords.y, wrl->map_size.x)].is_occupied = true;
        }
        else
        {
            return false;
        }

        break;
    case DOWN:
        if (dw->coords.y + 1 < wrl->map_size.y && wrl->map[cell_id_in_map(dw->coords.x, dw->coords.y + 1, wrl->map_size.x)].land_type.can_be_occupied)
        {
            wrl->map[cell_id_in_map(dw->coords.x, dw->coords.y, wrl->map_size.x)].is_occupied = false;
            dw->coords.y++;

            wrl->map[cell_id_in_map(dw->coords.x, dw->coords.y, wrl->map_size.x)].is_occupied = true;
        }
        else
        {
            return false;
        }

        break;
    case UP:
        if (dw->coords.y - 1 >= 0 && wrl->map[cell_id_in_map(dw->coords.x, dw->coords.y - 1, wrl->map_size.x)].land_type.can_be_occupied)
        {
            wrl->map[cell_id_in_map(dw->coords.x, dw->coords.y, wrl->map_size.x)].is_occupied = false;
            dw->coords.y--;

            wrl->map[cell_id_in_map(dw->coords.x, dw->coords.y, wrl->map_size.x)].is_occupied = true;
        }
        else
        {
            return false;
        }

        break;
    }

    return true;
}

void bypass_obstacle(dwarf *dw, world *wrl)
{
    if (dw->nm_direct == RIGHT || dw->nm_direct == LEFT)
    {
        dw->nm_target_cell_coords.x = dw->coords.x;
        if (wrl->map[cell_id_in_map(dw->coords.x, dw->coords.y + 1, wrl->map_size.x)].land_type.can_be_occupied)
        {
            dw->nm_target_cell_coords.y -= 2;
        }
        else
        {
            dw->nm_target_cell_coords.y += 2;
        }
    }
    else
    {
        if (wrl->map[cell_id_in_map(dw->coords.x + 1, dw->coords.y, wrl->map_size.x)].land_type.can_be_occupied)
        {
            dw->nm_target_cell_coords.x -= 2;
        }
        else
        {
            dw->nm_target_cell_coords.x += 2;
        }
        dw->nm_target_cell_coords.y = dw->coords.y;
    }
}

void continue_moving_to_target_cell(dwarf *dw, world *wrl, world_params_data_lord *world_params_data)
{
    if (dw->coords.x < dw->nm_target_cell_coords.x)
    {
        if (!move_dwarf(RIGHT, dw, wrl))
        {
            dw->nm_direct = RIGHT;
            bypass_obstacle(dw, wrl);
        }
    }
    if (dw->coords.x > dw->nm_target_cell_coords.x)
    {
        if (!move_dwarf(LEFT, dw, wrl))
        {
            dw->nm_direct = LEFT;
            bypass_obstacle(dw, wrl);
        }
    }

    if (dw->coords.y < dw->nm_target_cell_coords.y)
    {
        if (!move_dwarf(DOWN, dw, wrl))
        {
            dw->nm_direct = DOWN;
            bypass_obstacle(dw, wrl);
        }
    }
    if (dw->coords.y > dw->nm_target_cell_coords.y)
    {
        if (!move_dwarf(UP, dw, wrl))
        {
            dw->nm_direct = UP;
            bypass_obstacle(dw, wrl);
        }
    }
}

void restore_hunger_dwarf(world *wrl, dwarf *dw, world_params_data_lord *world_params_data, log_data_lord *log_data)
{
    if (wrl->items[dw->target_food_id].number > 0)
    {
        wrl->items[dw->target_food_id].number--;

        dw->hunger -= (dw->die_level_hunger / 4) + (rand() % 20) / (float)(1 + rand() % 5);
        if (dw->hunger < 0)
        {
            dw->hunger = 0;
        }
    }
}

bool find_nearest_food(world *wrl, dwarf *dw, world_params_data_lord *world_params_data)
{
    int min_distance = 1000;
    bool is_exist_any_food = false;

    for (int z = 0; z < world_params_data->food_exists; z++) // Finding nearest food
    {
        if (wrl->items[z].number > 0 && (abs(dw->coords.x - wrl->items[z].coords.x) + abs(dw->coords.y - wrl->items[z].coords.y)) < min_distance)
        {
            dw->target_food_id = z;
            min_distance = abs(dw->coords.x - wrl->items[z].coords.x) + abs(dw->coords.y - wrl->items[z].coords.y);

            wrl->items[dw->target_food_id].coords.x = wrl->items[z].coords.x;
            wrl->items[dw->target_food_id].coords.y = wrl->items[z].coords.y;

            dw->nm_target_cell_coords.x = wrl->items[dw->target_food_id].coords.x;
            dw->nm_target_cell_coords.y = wrl->items[dw->target_food_id].coords.y;

            is_exist_any_food = true;
        }
    }

    if (is_exist_any_food)
    {
        return true;
    }
    else
    {
        return false;
    }

    return false;
}

void update_dwarf(world *wrl, coord map_size, dwarf *dw, prog_params_data_lord *prog_params_data, world_params_data_lord *world_params_data, log_data_lord *log_data) // Updating dwarf
{
    int random_for_move = rand() % 5;

    bool is_reached_target_food = (dw->coords.x == wrl->items[dw->target_food_id].coords.x && dw->coords.y == wrl->items[dw->target_food_id].coords.y && wrl->items[dw->target_food_id].number > 0);
    bool is_enough_hunger_reached = dw->hunger >= (dw->die_level_hunger * 0.60);

    if (dw->dwarvenness == true)
    {
        if (!is_enough_hunger_reached)
        {
            dw->moving_state = UNTARGET_MOVING; // Boring
        }

        if (is_enough_hunger_reached && !is_reached_target_food)
        {
            dw->moving_state = TARGETING;

            if (!find_nearest_food(wrl, dw, world_params_data)) // Find nearest food, if wasn't finded - boring
            {
                dw->moving_state = UNTARGET_MOVING;
                dw->target_food_id = -1;
            }
        }
        else if (is_enough_hunger_reached && is_reached_target_food) // Eating
        {
            dw->moving_state = EATING;
        }

        if (dw->is_alive == false)
        {
            dw->moving_state = DIED;
        }

        if (prog_params_data->timer % 10 == 0) // Moving and eating
        {
            if (dw->moving_state == UNTARGET_MOVING && rand() % 10 > 7) // Random moving
            {
                switch (random_for_move)
                {
                case 1:
                    move_dwarf(RIGHT, dw, wrl);
                    break;
                case 2:
                    move_dwarf(LEFT, dw, wrl);
                    break;
                case 3:
                    move_dwarf(DOWN, dw, wrl);
                    break;
                case 4:
                    move_dwarf(UP, dw, wrl);
                    break;
                }
            }
            else if (dw->moving_state == TARGETING) // Go to target
            {
                continue_moving_to_target_cell(dw, wrl, world_params_data);
            }
            else if (dw->moving_state == EATING) // Eating
            {
                if (wrl->items[dw->target_food_id].number <= 0)
                {
                    dw->moving_state = TARGETING;

                    if (!find_nearest_food(wrl, dw, world_params_data))
                    {
                        dw->moving_state = UNTARGET_MOVING;
                        dw->target_food_id = -1;
                    }
                }
                else
                {
                    restore_hunger_dwarf(wrl, dw, world_params_data, log_data);
                }
            }
        }

        if (prog_params_data->timer % 1 == 0 && dw->is_alive == true)
        {
            dw->hunger += (rand() % 10) / (float)(1 + rand() % 200);

            if (dw->hunger >= dw->die_level_hunger) // Die from hunger
            {
                dw->is_alive = false;
                log_to_file(log_data, "Dwarf with id |");
                raw_log_to_file(log_data, dw->game_id);
                raw_log_to_file(log_data, "| died from hunger\n");
            }
        }

        dw->drawing_color = GREEN;

        if (wrl->map[cell_id_in_map(dw->coords.x, dw->coords.y, wrl->map_size.x)].is_selected)
        {
            dw->drawing_color = RED;
        }
        else if (!dw->is_alive)
        {
            dw->drawing_color = GRAY;
        }
        else if (dw->moving_state == EATING)
        {
            dw->drawing_color = ORANGE;
        }
        else if (is_enough_hunger_reached)
        {
            if (prog_params_data->timer > 20)
            {
                dw->drawing_color = BLUE;
            }
            else
            {
                dw->drawing_color = GREEN;
            }
        }
    }
}