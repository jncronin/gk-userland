#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <list>
#include <gk.h>
#include "joystick_conf.h"

struct pt { int16_t x; int16_t y; };

const unsigned int scr_w = 640;
const unsigned int scr_h = 480;

static void do_calib(unsigned int axis_pair, const std::list<pt> &raw_pts);
static void draw_thickline(SDL_Renderer * renderer, int x1, int y1, int x2, int y2, int thickness = 3);
static int joy_to_screen(int v, unsigned int scr_size);
static int joy_to_screen(double v, unsigned int scr_size);
static int joyx_to_screen(int v);
static int joyy_to_screen(int v);
static int joyx_to_screen(double v);
static int joyy_to_screen(double v);
static void draw_circle(SDL_Renderer *r, double radius, int segments = 32);

json conf;

int main()
{
    conf = joystick_conf_read();
    joystick_conf_apply_calib(conf);

    int deadzone = 12000;
    int analog_deadzone = 250;

    auto json_dz = conf["deadzone"]["digital"];
    if(json_dz.is_number())
        deadzone = json_dz.get<int>();
    auto json_adz = conf["deadzone"]["analog"];
    if(json_adz.is_number())
        analog_deadzone = json_adz.get<int>();

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_JOYSTICK);

    SDL_Window *w;
    SDL_Renderer *r;
    SDL_CreateWindowAndRenderer(scr_w, scr_h,
        SDL_WINDOW_FULLSCREEN,
        &w, &r);

    SDL_Joystick *j;
    j = SDL_JoystickOpen(0);

    printf("gkjoy: naxes: %u, nbuttons: %u\n",
        SDL_JoystickNumAxes(j),
        SDL_JoystickNumButtons(j));
    
    SDL_Event ev;
    bool quit = false;

    std::list<pt> jpt;
    std::list<pt> rawpt;

    unsigned int cur_axispair = 0;

    /* Build textures containing the labels for each axis pair */
    std::vector<SDL_Texture *> labels;
    TTF_Init();
    TTF_Font *f = TTF_OpenFont("/usr/share/fonts/Montserrat-Medium.ttf", 24);
    if(f)
    {
        SDL_Color fcol = { 255, 255, 255, 255 };
        for(auto i = 0u; i < joystick_naxes(); i++)
        {
            auto cstr = joystick_get_axis_pair(i).name;

            auto sname = TTF_RenderText_Solid(f, cstr.c_str(), fcol);
            auto tname = SDL_CreateTextureFromSurface(r, sname);
            SDL_FreeSurface(sname);

            labels.push_back(tname);
        }

        TTF_CloseFont(f);
    }
    else
    {
        fprintf(stderr, "could not find font: %s\n", SDL_GetError());
    }

    while(!quit)
    {
        while(SDL_PollEvent(&ev))
        {
            if(ev.type == SDL_QUIT)
            {
                quit = true;
                break;
            }

            if(ev.type == SDL_JOYBUTTONDOWN)
            {
                switch(ev.jbutton.button)
                {
                    case 0:
                        do_calib(cur_axispair, rawpt);
                        break;
                    case 1:
                        cur_axispair = cur_axispair + 1;
                        if(cur_axispair >= joystick_naxes())
                            cur_axispair = 0;
                        rawpt.clear();
                        jpt.clear();
                        break;
                }
            }

            if(ev.type == SDL_KEYDOWN)
            {
                switch(ev.key.keysym.scancode)
                {
                    case SDL_SCANCODE_LEFT:
                        deadzone -= 100;
                        if(deadzone < analog_deadzone)
                            deadzone = analog_deadzone;
                        break;
                    case SDL_SCANCODE_RIGHT:
                        deadzone += 100;
                        if(deadzone >= 32000)
                            deadzone = 32000;
                        break;
                    case SDL_SCANCODE_UP:
                        analog_deadzone -= 25;
                        if(analog_deadzone < 0)
                            analog_deadzone = 0;
                        break;
                    case SDL_SCANCODE_DOWN:
                        analog_deadzone += 25;
                        if(analog_deadzone >= deadzone)
                            analog_deadzone = deadzone;
                        break;
                    case SDL_SCANCODE_TAB:
                        quit = true;
                        break;
                    case SDL_SCANCODE_RETURN:
                        GK_SetJoystickDeadzones(deadzone, analog_deadzone);
                        joystick_conf_set_deadzones(conf, deadzone, analog_deadzone);
                        joystick_conf_write(conf);
                        break;
                }
            }
        }

        if(quit)
            break;

        int calib_x, calib_y, raw_x, raw_y;
        GK_GetJoystickAxesEx(cur_axispair, &calib_x, &calib_y, false);
        GK_GetJoystickAxesEx(cur_axispair, &raw_x, &raw_y, true);

        jpt.push_back({ .x = (int16_t)calib_x, .y = (int16_t)calib_y });
        while(jpt.size() >= 256)
        {
            jpt.pop_front();
        }

        rawpt.push_front({ .x = (int16_t)raw_x, .y = (int16_t)raw_y });
        while(rawpt.size() >= 256)
        {
            rawpt.pop_back();
        }

        SDL_SetRenderDrawColor(r, 0, 0, 0, 0);
        SDL_RenderClear(r);

        // title
        if(cur_axispair < labels.size())
        {
            int tw, th;
            SDL_QueryTexture(labels[cur_axispair], nullptr, nullptr, &tw, &th);
            SDL_Rect title_rect;
            title_rect.x = (scr_w - tw) / 2;
            title_rect.y = 0;
            title_rect.w = tw;
            title_rect.h = th;
            SDL_RenderCopy(r, labels[cur_axispair], nullptr, &title_rect);
        }        
        
        auto axiscount = joystick_get_axis_pair(cur_axispair).naxes;

        if(axiscount == 2)
        {
            /* Draw digital and analog bounding boxes */
            draw_circle(r, (double)deadzone);
            draw_circle(r, (double)analog_deadzone);

            for(auto ang_i = -7; ang_i <= 7; ang_i += 2)
            {
                auto ang = (double)ang_i * (double)M_PI / 8.0;
                SDL_RenderDrawLine(r,
                    joyx_to_screen((double)deadzone * cos(ang)),
                    joyy_to_screen((double)deadzone * sin(ang)),
                    joyx_to_screen(32768.0 * cos(ang)),
                    joyy_to_screen(32768.0 * sin(ang)));
            }

            /* Draw points in increasing intensity */
            auto intens = 1;
            unsigned int last_x = ~0U;
            unsigned int last_y = ~0U;
            for(const auto &p : jpt)
            {
                SDL_SetRenderDrawColor(r, intens, 0, 0, 255);

                auto scr_x = (((int)p.x + 32768) * scr_w) / 65536;
                auto scr_y = (((int)p.y + 32768) * scr_h) / 65536;

                if(last_x != ~0U && last_y != ~0U)
                    draw_thickline(r, last_x, last_y, scr_x, scr_y);
                last_x = scr_x;
                last_y = scr_y;

                if(intens < 255)
                    intens++;
            }
        }
        else if(axiscount == 1)
        {
            /* Draw horizontal lines representing the axis values */
            auto intens = 1;
            for(const auto &p : jpt)
            {
                SDL_SetRenderDrawColor(r, intens, 0, 0, 255);

                auto scr_x1 = scr_w * 4 / 10;
                auto scr_x2 = scr_w * 6 / 10;
                auto scr_y = (((int)p.y + 32768) * scr_h) / 65536;
                draw_thickline(r, scr_x1, scr_y, scr_x2, scr_y);

                if(intens < 255)
                    intens++;
            }
        }

        SDL_RenderPresent(r);

        SDL_Delay(20);
    }

    for(auto label : labels)
    {
        SDL_DestroyTexture(label);
    }

    return 0;
}

static void draw_thickline(SDL_Renderer * renderer, int x1, int y1, int x2, int y2, int thickness)
{
    for(int y = -thickness/2; y <= -thickness/2 + thickness; y++)
    {
        for(int x = -thickness/2; x <= -thickness/2 + thickness; x++)
        {
            SDL_RenderDrawLine(renderer, x1 + x, y1 + y, x2 + x, y2 + y);
        }
    }
}

static void do_calib(unsigned int axis_pair, const std::list<pt> &raw_pts)
{
    // centre is most recent
    auto centre = *raw_pts.begin();

    // get top/bottom/left/right etc
    int16_t top = -32767;
    int16_t right = -32767;
    int16_t bottom = 32767;
    int16_t left = 32767;

    for(const auto &p : raw_pts)
    {
        if(p.x < left)
            left = p.x;
        if(p.x > right)
            right = p.x;
        if(p.y > top)
            top = p.y;
        if(p.y < bottom)
            bottom = p.y;
    }

    // throttle does not auto return to centre, therefore just take average value as centre
    if(axis_pair == 3)
    {
        centre.x = (int16_t)(((int)left + (int)right) / 2);
        centre.y = (int16_t)(((int)top + (int)bottom) / 2);
    }

    GK_SetJoystickCalibration(axis_pair, left, right, top, bottom, (int)centre.x, (int)centre.y);
    joystick_conf_add_calib(conf, axis_pair,
        { left, right, top, bottom, centre.x, centre.y });
    joystick_conf_write(conf);
}

static int joy_to_screen(int v, unsigned int scr)
{
    return ((v + 32768) * (int)scr) / 65536;
}

static int joy_to_screen(double v, unsigned int scr)
{
    return (int)std::round((v + 32768.0) * (double)scr / 65536.0);
}

static inline int joyx_to_screen(int v)
{
    return joy_to_screen(v, scr_w);
}

static inline int joyy_to_screen(int v)
{
    return joy_to_screen(v, scr_h);
}

static inline int joyx_to_screen(double v)
{
    return joy_to_screen(v, scr_w);
}

static inline int joyy_to_screen(double v)
{
    return joy_to_screen(v, scr_h);
}

static void draw_circle(SDL_Renderer *r, double deadzone, int circle_segments)
{
    SDL_Point cs[circle_segments + 1];
    for(auto ccs = 0; ccs < circle_segments; ccs++)
    {
        auto ang = 2.0 * (double)M_PI / (double)circle_segments * (double)ccs;
        cs[ccs].x = joyx_to_screen(deadzone * std::cos(ang));
        cs[ccs].y = joyy_to_screen(deadzone * std::sin(ang));
    }
    cs[circle_segments].x = joyx_to_screen(deadzone);
    cs[circle_segments].y = joyy_to_screen(0);
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    SDL_RenderDrawLines(r, cs, circle_segments + 1);
}
