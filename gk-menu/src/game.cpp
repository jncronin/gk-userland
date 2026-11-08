#include "game.h"
#include <gk.h>
#include <cstring>
#include <sys/wait.h>
#include <sstream>
#include <string>
#include <sys/mman.h>
#include "img.h"

void Game::Load()
{
    proccreate_t pcinfo;

    memset(&pcinfo, 0, sizeof(proccreate_t));

    pcinfo.cwd = cwd.c_str();
    pcinfo.argc = args.size();
    pcinfo.argv = (const char **)malloc(pcinfo.argc * sizeof(const char *));
    for(int i = 0; i < pcinfo.argc; i++)
    {
        pcinfo.argv[i] = args[i].c_str();
    }
    pcinfo.heap_size = heap_size;
    pcinfo.stack_size = stack_size;
    pcinfo.screen_w = screen_w;
    pcinfo.screen_h = screen_h;
    pcinfo.screen_ignore_vsync = screen_ignore_vsync;
    pcinfo.screen_overwritten_each_frame = screen_update_method;
    pcinfo.pixel_format = screen_pf;
    pcinfo.screen_refresh = screen_refresh;
    pcinfo.with_focus = 1;
    pcinfo.keymap = keymap;
    pcinfo.graphics_texture_size = graphics_texture_size;
    pcinfo.cpu_freq = cpu_freq;
    pcinfo.osd = nullptr;
    // inherit stdin/out/err, nil else
    pcinfo.acquire_fds[0] = 1;
    pcinfo.acquire_fds[1] = 2;
    pcinfo.acquire_fds[2] = 3;

    printf("osd: %s\n", osd.c_str());

    if(!osd.empty() && osd_text.empty())
    {
        auto f = fopen(osd.c_str(), "r");
        if(f)
        {
            const unsigned int nbuf = 256;
            char buf[nbuf];

            while(true)
            {
                auto br = fread(buf, 1, nbuf, f);
                if(br)
                {
                    std::string cstr(buf, br);
                    osd_text.append(cstr.begin(), cstr.end());
                }
                else
                {
                    break;
                }
            }

            fclose(f);
        }
        else
        {
            printf("could not open %s\n", osd.c_str());
        }
    }
    pcinfo.osd = osd_text.empty() ? nullptr : osd_text.c_str();

#if __GAMEKID__ >= 4
    if(!osd.empty())
    {
        pcinfo.processdata = osd.c_str();
        pcinfo.nprocessdata = osd.size();
    }
#endif

    pid_t cpid;
    if(GK_CreateProcess(fname.c_str(), &pcinfo, &cpid) < 0)
    {
        printf("process creation failed %d\n", errno);
    }
    else
    {
        /* Load OLED images, if specified */
        std::vector<int> oled_fds;
        for(const auto &[gkk, fname] : oled_images)
        {
            auto lv_img = get_img(fname);
            if(lv_img)
            {
                auto dbuf_fd = GK_DMABufAlloc(lv_img->data_size);
                if(!dbuf_fd)
                {
                    fprintf(stderr, "GK_DMABufAlloc failed\n");
                    continue;
                }

                auto dbuf_addr = mmap(NULL, lv_img->data_size, PROT_WRITE, MAP_SYNC, dbuf_fd, 0);
                if(dbuf_addr == MAP_FAILED)
                {
                    fprintf(stderr, "mmap of DMABuf failed: %d\n", errno);
                    close(dbuf_fd);
                    continue;
                }

                memcpy(dbuf_addr, lv_img->data, lv_img->data_size);
                munmap(dbuf_addr, lv_img->data_size);

                oled_fds.push_back(dbuf_fd);

                int scr_id = -1;
                switch(gkk)
                {
                    case GK_KEYA:
                        scr_id = 0;
                        break;
                    case GK_KEYB:
                        scr_id = 1;
                        break;
                    case GK_KEYY:
                        scr_id = 2;
                        break;
                    case GK_KEYX:
                        scr_id = 3;
                        break;
                }
                if(scr_id >= 0)
                {
                    GK_SetOled(cpid, scr_id, dbuf_fd, lv_img->header.w, lv_img->header.h,
                        GK_PIXELFORMAT_ARGB8888, lv_img->header.stride);

                    fprintf(stderr, "Game::Load: set oled for pid %d, scr_id %d to fd %d\n",
                        cpid, scr_id, dbuf_fd);
                }
            }
        }

        int retno;
        waitpid(cpid, &retno, 0);
        printf("process returned %d\n", retno);

        /* Close any allocated DMA buffers */
        for(auto dbuf_fd : oled_fds)
        {
            close(dbuf_fd);
        }
    }
}

Game::Game()
{
    /* keymap defaults */
#if __GAMEKID__ >= 4
    keymap.left_stick = GK_STICK_DIGITAL;
    keymap.right_stick = GK_STICK_DIGITAL;
    keymap.tilt_stick = GK_STICK_DIGITAL;
    keymap.touch_is_mouse = 0;
#else
    keymap.gamepad_is_joystick = 0;
    keymap.gamepad_is_keyboard = 1;
    keymap.gamepad_is_mouse = 0;
#endif

    /* default to mednafen NES */
    memset(keymap.gamepad_to_scancode, 0, sizeof(keymap.gamepad_to_scancode));
    keymap.gamepad_to_scancode[GK_KEYLEFT] = GK_SCANCODE_A;
    keymap.gamepad_to_scancode[GK_KEYRIGHT] = GK_SCANCODE_D;
    keymap.gamepad_to_scancode[GK_KEYUP] = GK_SCANCODE_W;
    keymap.gamepad_to_scancode[GK_KEYDOWN] = GK_SCANCODE_S;
    keymap.gamepad_to_scancode[GK_KEYA] = GK_SCANCODE_KP_2;
    keymap.gamepad_to_scancode[GK_KEYB] = GK_SCANCODE_KP_3;
    keymap.gamepad_to_scancode[GK_KEYX] = GK_SCANCODE_RETURN;
    keymap.gamepad_to_scancode[GK_KEYY] = GK_SCANCODE_TAB;
}