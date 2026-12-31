#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_string.h"

namespace
{
    enum class scene : unsigned char
    {
        title,
        world_map,
        region
    };

    scene current_scene = scene::title;
    int selected_region = 0;
    int player_x = 120;
    int player_y = 80;
    int steps = 0;

    void update_title()
    {
        if(bn::keypad::a_pressed())
        {
            current_scene = scene::world_map;
        }
    }

    void update_world_map()
    {
        if(bn::keypad::left_pressed() || bn::keypad::up_pressed())
        {
            selected_region = (selected_region + 8) % 9;
        }
        else if(bn::keypad::right_pressed() || bn::keypad::down_pressed())
        {
            selected_region = (selected_region + 1) % 9;
        }

        if(bn::keypad::a_pressed())
        {
            current_scene = scene::region;
            player_x = 120;
            player_y = 80;
        }
        else if(bn::keypad::b_pressed())
        {
            current_scene = scene::title;
        }
    }

    void update_region()
    {
        if(bn::keypad::left_pressed() && player_x > 8) { player_x -= 2; ++steps; }
        if(bn::keypad::right_pressed() && player_x < 232) { player_x += 2; ++steps; }
        if(bn::keypad::up_pressed() && player_y > 16) { player_y -= 2; ++steps; }
        if(bn::keypad::down_pressed() && player_y < 144) { player_y += 2; ++steps; }

        if(bn::keypad::start_pressed())
        {
            current_scene = scene::world_map;
        }
    }
}

int main()
{
    bn::core::init();

    while(true)
    {
        switch(current_scene)
        {
        case scene::title:
            update_title();
            break;
        case scene::world_map:
            update_world_map();
            break;
        case scene::region:
            update_region();
            break;
        }

        bn::core::update();
    }
}
