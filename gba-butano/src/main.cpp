#include "bn_core.h"
#include "bn_keypad.h"
#include "aphrodite_art.h"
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

    const std::uint16_t region_colors[9] = {
        rgb(25, 12, 8), rgb(8, 15, 27), rgb(26, 18, 8),
        rgb(26, 22, 10), rgb(10, 20, 28), rgb(8, 18, 22),
        rgb(8, 24, 10), rgb(20, 13, 25), rgb(24, 18, 8)
    };

    void draw_art_scene()
    {
        for(int ty = 0; ty < 7; ++ty)
        {
            for(int tx = 0; tx < 10; ++tx)
            {
                int tile_index = aphrodite_art::map[ty * 10 + tx];
                for(int py = 0; py < 8; ++py)
                {
                    for(int px = 0; px < 8; ++px)
                    {
                        int pixel_index = py * 8 + px;
                        std::uint8_t packed = aphrodite_art::tiles[tile_index][pixel_index >> 1];
                        int palette_index = (pixel_index & 1) ? (packed >> 4) : (packed & 15);
                        std::uint16_t color = aphrodite_art::palette[palette_index & 7];
                        int screen_x = tx * 24 + px * 3;
                        int screen_y = ty * 24 + py * 3;
                        for(int sy = 0; sy < 3 && screen_y + sy < SCREEN_H; ++sy)
                            for(int sx = 0; sx < 3; ++sx)
                                framebuffer[(screen_y + sy) * SCREEN_W + screen_x + sx] = color;
                    }
                }
            }
        }
        // Small in-game status strip, kept clear of the character artwork.
        rect(3, 3, 73, 13, rgb(2, 5, 12));
        border(3, 3, 73, 13, rgb(24, 27, 24));
        rect(8, 8, 7, 3, rgb(31, 25, 8));
        rect(19, 8, 43, 3, rgb(22, 27, 24));
    }

    void draw_title()
    {
        clear(rgb(3, 5, 15));
        rect(0, 0, 240, 160, rgb(3, 5, 15));
        rect(0, 112, 240, 48, rgb(5, 13, 24));
        border(78, 42, 84, 70, rgb(24, 26, 30));
        rect(112, 55, 16, 44, rgb(27, 24, 8));
        rect(98, 69, 44, 16, rgb(27, 24, 8));
        rect(117, 60, 6, 34, rgb(31, 31, 20));
        rect(103, 74, 34, 6, rgb(31, 31, 20));
        rect(91, 119, 58, 5, rgb(31, 28, 12));
    }

    void draw_world_map()
    {
        clear(rgb(5, 12, 18));
        for(int i = 0; i < 9; ++i)
        {
            int x = 14 + (i % 3) * 72;
            int y = 12 + (i / 3) * 45;
            rect(x, y, 60, 34, region_colors[i]);
            border(x, y, 60, 34, i == selected_region ? rgb(31, 28, 8) : rgb(12, 20, 24));
            rect(x + 24, y + 10, 12, 12, rgb(18 + i, 20, 12 + i));
        }
    }
}

int main()
{
    bn::core::init();
    *display_control = 0x0403;
    while(true)
    {
        switch(current_scene)
        {
        case scene::title:
            draw_title();
            if(bn::keypad::a_pressed() || bn::keypad::start_pressed())
                current_scene = scene::region;
            break;
        case scene::world_map:
            draw_world_map();
            if(bn::keypad::left_pressed() || bn::keypad::up_pressed())
                selected_region = (selected_region + 8) % 9;
            else if(bn::keypad::right_pressed() || bn::keypad::down_pressed())
                selected_region = (selected_region + 1) % 9;
            if(bn::keypad::a_pressed()) current_scene = scene::region;
            if(bn::keypad::b_pressed()) current_scene = scene::title;
            break;
        case scene::region:
            draw_art_scene();
            if(bn::keypad::start_pressed()) current_scene = scene::world_map;
            if(bn::keypad::b_pressed()) current_scene = scene::title;
            break;
        }
        bn::core::update();
    }
}