#include "bn_core.h"
#include "bn_keypad.h"

#include <cstdint>

namespace
{
    constexpr int SCREEN_W = 240;
    constexpr int SCREEN_H = 160;
    volatile std::uint16_t* const framebuffer =
        reinterpret_cast<volatile std::uint16_t*>(0x06000000);
    volatile std::uint16_t* const display_control =
        reinterpret_cast<volatile std::uint16_t*>(0x04000000);

    constexpr std::uint16_t rgb(int r, int g, int b)
    {
        return std::uint16_t((r & 31) | ((g & 31) << 5) | ((b & 31) << 10));
    }

    void clear(std::uint16_t color)
    {
        for(int i = 0; i < SCREEN_W * SCREEN_H; ++i) framebuffer[i] = color;
    }

    void rect(int x, int y, int w, int h, std::uint16_t color)
    {
        if(x < 0) { w += x; x = 0; }
        if(y < 0) { h += y; y = 0; }
        if(x + w > SCREEN_W) w = SCREEN_W - x;
        if(y + h > SCREEN_H) h = SCREEN_H - y;
        for(int py = 0; py < h; ++py)
            for(int px = 0; px < w; ++px)
                framebuffer[(y + py) * SCREEN_W + x + px] = color;
    }

    void border(int x, int y, int w, int h, std::uint16_t color)
    {
        rect(x, y, w, 2, color);
        rect(x, y + h - 2, w, 2, color);
        rect(x, y, 2, h, color);
        rect(x + w - 2, y, 2, h, color);
    }

    enum class scene : unsigned char { title, world_map, region };
    scene current_scene = scene::title;
    int selected_region = 0;
    int player_x = 120;
    int player_y = 82;
    int steps = 0;

    const std::uint16_t region_colors[9] = {
        rgb(25, 12, 8), rgb(8, 15, 27), rgb(26, 18, 8),
        rgb(26, 22, 10), rgb(10, 20, 28), rgb(8, 18, 22),
        rgb(8, 24, 10), rgb(20, 13, 25), rgb(24, 18, 8)
    };

    void draw_title()
    {
        clear(rgb(3, 5, 15));
        rect(0, 0, 240, 160, rgb(3, 5, 15));
        // Decorative horizon and glowing emblem.
        rect(0, 112, 240, 48, rgb(5, 13, 24));
        rect(24, 32, 192, 3, rgb(10, 23, 31));
        rect(48, 48, 144, 3, rgb(10, 23, 31));
        border(78, 42, 84, 70, rgb(24, 26, 30));
        rect(112, 55, 16, 44, rgb(27, 24, 8));
        rect(98, 69, 44, 16, rgb(27, 24, 8));
        rect(117, 60, 6, 34, rgb(31, 31, 20));
        rect(103, 74, 34, 6, rgb(31, 31, 20));
        rect(44, 128, 152, 4, rgb(16, 25, 30));
        rect(52, 140, 136, 3, rgb(16, 25, 30));
        rect(88, 146, 64, 5, rgb(26, 26, 31));
        // Start prompt marker.
        rect(91, 119, 58, 5, rgb(31, 28, 12));
        rect(96, 120, 48, 3, rgb(31, 31, 24));
    }

    void draw_world_map()
    {
        clear(rgb(5, 12, 18));
        // Nine selectable region tiles.
        for(int i = 0; i < 9; ++i)
        {
            int x = 14 + (i % 3) * 72;
            int y = 12 + (i / 3) * 45;
            rect(x, y, 60, 34, region_colors[i]);
            border(x, y, 60, 34, i == selected_region ? rgb(31, 28, 8) : rgb(12, 20, 24));
            rect(x + 24, y + 10, 12, 12, rgb(18 + i, 20, 12 + i));
            if(i == selected_region) rect(x + 26, y + 12, 8, 8, rgb(31, 31, 20));
        }
        rect(14, 150, 212, 2, rgb(20, 23, 26));
    }

    void draw_region()
    {
        clear(rgb(7, 18, 13));
        // Grass, path, water and buildings.
        rect(0, 0, 240, 160, rgb(7, 19, 13));
        for(int y = 8; y < 160; y += 16)
            for(int x = 8; x < 240; x += 24)
                rect(x, y, 3, 3, rgb(9, 23, 15));
        rect(0, 112, 240, 28, rgb(19, 16, 10));
        rect(0, 118, 240, 3, rgb(25, 21, 13));
        rect(25, 30, 48, 42, rgb(18, 10, 8));
        rect(21, 26, 56, 8, rgb(27, 12, 7));
        rect(39, 45, 18, 27, rgb(8, 13, 18));
        rect(157, 26, 52, 44, rgb(18, 10, 8));
        rect(153, 22, 60, 8, rgb(27, 12, 7));
        rect(176, 43, 16, 27, rgb(8, 13, 18));
        // Trees.
        rect(12, 75, 8, 25, rgb(16, 10, 5));
        rect(4, 58, 24, 22, rgb(4, 24, 10));
        rect(212, 76, 8, 26, rgb(16, 10, 5));
        rect(204, 58, 24, 22, rgb(4, 24, 10));
        // Player sprite, with a bright head and body.
        rect(player_x - 4, player_y - 10, 8, 8, rgb(25, 19, 13));
        rect(player_x - 5, player_y - 2, 10, 11, rgb(7, 14, 27));
        rect(player_x - 7, player_y + 8, 5, 5, rgb(24, 18, 11));
        rect(player_x + 2, player_y + 8, 5, 5, rgb(24, 18, 11));
        // HUD.
        rect(5, 5, 82, 12, rgb(2, 6, 9));
        border(5, 5, 82, 12, rgb(20, 25, 23));
        for(int i = 0; i < (steps % 10); ++i) rect(10 + i * 7, 9, 4, 4, rgb(31, 25, 8));
    }
}

int main()
{
    bn::core::init();
    // GBA mode 3 with BG2 enabled: direct framebuffer drawing.
    *display_control = 0x0403;

    while(true)
    {
        switch(current_scene)
        {
        case scene::title:
            draw_title();
            if(bn::keypad::a_pressed() || bn::keypad::start_pressed())
                current_scene = scene::world_map;
            break;

        case scene::world_map:
            draw_world_map();
            if(bn::keypad::left_pressed() || bn::keypad::up_pressed())
                selected_region = (selected_region + 8) % 9;
            else if(bn::keypad::right_pressed() || bn::keypad::down_pressed())
                selected_region = (selected_region + 1) % 9;
            if(bn::keypad::a_pressed())
            {
                current_scene = scene::region;
                player_x = 120;
                player_y = 82;
            }
            if(bn::keypad::b_pressed()) current_scene = scene::title;
            break;

        case scene::region:
            if(bn::keypad::left_pressed() && player_x > 8) { player_x -= 2; ++steps; }
            if(bn::keypad::right_pressed() && player_x < 232) { player_x += 2; ++steps; }
            if(bn::keypad::up_pressed() && player_y > 18) { player_y -= 2; ++steps; }
            if(bn::keypad::down_pressed() && player_y < 140) { player_y += 2; ++steps; }
            draw_region();
            if(bn::keypad::start_pressed()) current_scene = scene::world_map;
            break;
        }
        bn::core::update();
    }
}
