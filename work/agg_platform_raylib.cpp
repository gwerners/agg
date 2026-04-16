// AGG platform_support implementation for raylib + imgui
// Replaces X11/Win32/SDL backends. AGG renders to a CPU buffer,
// which is uploaded as a raylib Texture2D each frame.

#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include "platform/agg_platform_support.h"
#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"

// PNG saving uses raylib's ExportImage (which bundles stb_image_write internally)

namespace agg
{

    //------------------------------------------------------------------------
    class platform_specific
    {
    public:
        platform_specific(pix_format_e format, bool flip_y);
        ~platform_specific();

        pix_format_e  m_format;
        bool          m_flip_y;
        unsigned      m_bpp;
        bool          m_update_flag;
        bool          m_initialized;
        int           m_cur_x;
        int           m_cur_y;
        double        m_sw_start;

        // CPU pixel buffers
        unsigned char* m_buf_window;
        unsigned char* m_buf_img[platform_support::max_images];

        // RGBA conversion buffer (for display via raylib)
        unsigned char* m_buf_rgba;

        // raylib texture for display
        Texture2D      m_texture;
        bool           m_texture_loaded;

        unsigned       m_width;
        unsigned       m_height;

        void alloc_buffer(unsigned char*& buf, unsigned w, unsigned h, unsigned bpp);
        void free_buffer(unsigned char*& buf);
        void convert_to_rgba(const unsigned char* src, unsigned w, unsigned h);
    };

    //------------------------------------------------------------------------
    platform_specific::platform_specific(pix_format_e format, bool flip_y) :
        m_format(format),
        m_flip_y(flip_y),
        m_bpp(0),
        m_update_flag(true),
        m_initialized(false),
        m_cur_x(0),
        m_cur_y(0),
        m_sw_start(0),
        m_buf_window(0),
        m_buf_rgba(0),
        m_texture_loaded(false),
        m_width(0),
        m_height(0)
    {
        memset(m_buf_img, 0, sizeof(m_buf_img));

        switch(m_format)
        {
        case pix_format_gray8:  m_bpp = 8;  break;
        case pix_format_rgb565: m_bpp = 16; break;
        case pix_format_rgb555: m_bpp = 16; break;
        case pix_format_rgb24:  m_bpp = 24; break;
        case pix_format_bgr24:  m_bpp = 24; break;
        case pix_format_rgba32: m_bpp = 32; break;
        case pix_format_argb32: m_bpp = 32; break;
        case pix_format_abgr32: m_bpp = 32; break;
        case pix_format_bgra32: m_bpp = 32; break;
        case pix_format_rgb48:  m_bpp = 48; break;
        case pix_format_bgr48:  m_bpp = 48; break;
        case pix_format_rgba64: m_bpp = 64; break;
        case pix_format_argb64: m_bpp = 64; break;
        case pix_format_abgr64: m_bpp = 64; break;
        case pix_format_bgra64: m_bpp = 64; break;
        default: m_bpp = 32; break;
        }
    }

    //------------------------------------------------------------------------
    platform_specific::~platform_specific()
    {
        for(int i = platform_support::max_images - 1; i >= 0; --i)
            free_buffer(m_buf_img[i]);
        free_buffer(m_buf_window);
        free_buffer(m_buf_rgba);
        if(m_texture_loaded) UnloadTexture(m_texture);
    }

    //------------------------------------------------------------------------
    void platform_specific::alloc_buffer(unsigned char*& buf, unsigned w, unsigned h, unsigned bpp)
    {
        free_buffer(buf);
        buf = new unsigned char[w * h * (bpp / 8)];
        memset(buf, 0xFF, w * h * (bpp / 8));
    }

    //------------------------------------------------------------------------
    void platform_specific::free_buffer(unsigned char*& buf)
    {
        delete[] buf;
        buf = 0;
    }

    //------------------------------------------------------------------------
    // Convert from AGG's pixel format to RGBA8 for raylib display.
    // The raw buffer is always read linearly (top-to-bottom in memory).
    // With flip_y, AGG uses negative stride so row 0 (bottom of image)
    // is at the END of the buffer — meaning the memory is already in
    // screen order (top-to-bottom). No extra flip needed.
    void platform_specific::convert_to_rgba(const unsigned char* src, unsigned w, unsigned h)
    {
        if(!m_buf_rgba) return;

        unsigned src_stride = w * (m_bpp / 8);

        for(unsigned y = 0; y < h; ++y)
        {
            const unsigned char* row = src + y * src_stride;
            unsigned char* dst_row = m_buf_rgba + y * w * 4;

            for(unsigned x = 0; x < w; ++x)
            {
                unsigned char r = 0, g = 0, b = 0, a = 255;

                switch(m_format)
                {
                case pix_format_rgb24:
                    r = row[x*3 + 0]; g = row[x*3 + 1]; b = row[x*3 + 2];
                    break;
                case pix_format_bgr24:
                    b = row[x*3 + 0]; g = row[x*3 + 1]; r = row[x*3 + 2];
                    break;
                case pix_format_rgba32:
                    r = row[x*4 + 0]; g = row[x*4 + 1]; b = row[x*4 + 2]; a = row[x*4 + 3];
                    break;
                case pix_format_bgra32:
                    b = row[x*4 + 0]; g = row[x*4 + 1]; r = row[x*4 + 2]; a = row[x*4 + 3];
                    break;
                case pix_format_argb32:
                    a = row[x*4 + 0]; r = row[x*4 + 1]; g = row[x*4 + 2]; b = row[x*4 + 3];
                    break;
                case pix_format_abgr32:
                    a = row[x*4 + 0]; b = row[x*4 + 1]; g = row[x*4 + 2]; r = row[x*4 + 3];
                    break;
                case pix_format_gray8:
                    r = g = b = row[x];
                    break;
                default:
                    r = row[x*4 + 0]; g = row[x*4 + 1]; b = row[x*4 + 2]; a = row[x*4 + 3];
                    break;
                }

                dst_row[x*4 + 0] = r;
                dst_row[x*4 + 1] = g;
                dst_row[x*4 + 2] = b;
                dst_row[x*4 + 3] = a;
            }
        }
    }

    //------------------------------------------------------------------------
    platform_support::platform_support(pix_format_e format, bool flip_y) :
        m_specific(new platform_specific(format, flip_y)),
        m_format(format),
        m_bpp(m_specific->m_bpp),
        m_window_flags(0),
        m_wait_mode(true),
        m_flip_y(flip_y),
        m_initial_width(0),
        m_initial_height(0)
    {
        strcpy(m_caption, "AGG Application");
    }

    //------------------------------------------------------------------------
    platform_support::~platform_support()
    {
        delete m_specific;
    }

    //------------------------------------------------------------------------
    void platform_support::caption(const char* cap)
    {
        strcpy(m_caption, cap);
        if(m_specific->m_initialized)
        {
            SetWindowTitle(cap);
        }
    }

    //------------------------------------------------------------------------
    bool platform_support::init(unsigned width, unsigned height, unsigned flags)
    {
        m_window_flags = flags;

        if(!m_specific->m_initialized)
        {
            unsigned wflags = FLAG_MSAA_4X_HINT;
            if(m_window_flags & window_resize) wflags |= FLAG_WINDOW_RESIZABLE;
            SetConfigFlags(wflags);
            InitWindow(width, height, m_caption);
            SetTargetFPS(60);
            rlImGuiSetup(true);
            m_initial_width = width;
            m_initial_height = height;
        }
        else
        {
            SetWindowSize(width, height);
        }

        // Allocate CPU buffer for AGG rendering
        m_specific->m_width = width;
        m_specific->m_height = height;
        m_specific->alloc_buffer(m_specific->m_buf_window, width, height, m_bpp);
        m_specific->alloc_buffer(m_specific->m_buf_rgba, width, height, 32);

        int stride = width * (m_bpp / 8);
        m_rbuf_window.attach(m_specific->m_buf_window,
                             width, height,
                             m_flip_y ? -stride : stride);

        // Create or recreate raylib texture
        if(m_specific->m_texture_loaded) UnloadTexture(m_specific->m_texture);
        Image img = { 0 };
        img.width = width;
        img.height = height;
        img.mipmaps = 1;
        img.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
        img.data = m_specific->m_buf_rgba;
        m_specific->m_texture = LoadTextureFromImage(img);
        m_specific->m_texture_loaded = true;

        if(!m_specific->m_initialized)
        {
            on_init();
            m_specific->m_initialized = true;
        }
        on_resize(width, height);
        trans_affine_resizing(width, height);
        m_specific->m_update_flag = true;
        return true;
    }

    //------------------------------------------------------------------------
    void platform_support::update_window()
    {
        // Convert AGG buffer to RGBA and upload to GPU texture
        m_specific->convert_to_rgba(m_specific->m_buf_window,
                                    m_specific->m_width,
                                    m_specific->m_height);
        UpdateTexture(m_specific->m_texture, m_specific->m_buf_rgba);
    }

    //------------------------------------------------------------------------
    static unsigned map_raylib_key(int key)
    {
        switch(key)
        {
        case KEY_LEFT:      return agg::key_left;
        case KEY_RIGHT:     return agg::key_right;
        case KEY_UP:        return agg::key_up;
        case KEY_DOWN:      return agg::key_down;
        case KEY_F1:        return agg::key_f1;
        case KEY_F2:        return agg::key_f2;
        case KEY_F3:        return agg::key_f3;
        case KEY_F4:        return agg::key_f4;
        case KEY_F5:        return agg::key_f5;
        case KEY_F6:        return agg::key_f6;
        case KEY_F7:        return agg::key_f7;
        case KEY_F8:        return agg::key_f8;
        case KEY_TAB:       return agg::key_tab;
        case KEY_BACKSPACE: return agg::key_backspace;
        case KEY_DELETE:    return agg::key_delete;
        case KEY_HOME:      return agg::key_home;
        case KEY_END:       return agg::key_end;
        case KEY_PAGE_UP:   return agg::key_page_up;
        case KEY_PAGE_DOWN: return agg::key_page_down;
        case KEY_ENTER:     return agg::key_return;
        case KEY_ESCAPE:    return agg::key_escape;
        default:            return 0;
        }
    }

    //------------------------------------------------------------------------
    static unsigned get_input_flags()
    {
        unsigned flags = 0;
        if(IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) flags |= agg::kbd_shift;
        if(IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)) flags |= agg::kbd_ctrl;
        if(IsMouseButtonDown(MOUSE_BUTTON_LEFT))  flags |= agg::mouse_left;
        if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) flags |= agg::mouse_right;
        return flags;
    }

    //------------------------------------------------------------------------
    int platform_support::run()
    {
        while(!WindowShouldClose())
        {
            // Handle resize
            if(IsWindowResized() && (m_window_flags & window_resize))
            {
                int w = GetScreenWidth();
                int h = GetScreenHeight();

                m_specific->m_width = w;
                m_specific->m_height = h;
                m_specific->alloc_buffer(m_specific->m_buf_window, w, h, m_bpp);
                m_specific->alloc_buffer(m_specific->m_buf_rgba, w, h, 32);

                int stride = w * (m_bpp / 8);
                m_rbuf_window.attach(m_specific->m_buf_window, w, h,
                                     m_flip_y ? -stride : stride);

                if(m_specific->m_texture_loaded) UnloadTexture(m_specific->m_texture);
                Image img = { 0 };
                img.width = w; img.height = h; img.mipmaps = 1;
                img.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
                img.data = m_specific->m_buf_rgba;
                m_specific->m_texture = LoadTextureFromImage(img);

                on_resize(w, h);
                trans_affine_resizing(w, h);
                m_specific->m_update_flag = true;
            }

            bool imgui_wants_mouse = ImGui::GetIO().WantCaptureMouse;
            bool imgui_wants_kb    = ImGui::GetIO().WantCaptureKeyboard;

            // Mouse input (only if imgui doesn't want it)
            if(!imgui_wants_mouse)
            {
                Vector2 mp = GetMousePosition();
                int mx = (int)mp.x;
                int my = m_flip_y ? (int)m_rbuf_window.height() - (int)mp.y : (int)mp.y;
                m_specific->m_cur_x = mx;
                m_specific->m_cur_y = my;
                unsigned flags = get_input_flags();

                // Mouse move
                if(m_ctrls.on_mouse_move(mx, my, (flags & mouse_left) != 0))
                {
                    on_ctrl_change();
                    force_redraw();
                }
                else
                {
                    on_mouse_move(mx, my, flags);
                }

                // Mouse button down
                if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    if(m_ctrls.on_mouse_button_down(mx, my))
                    {
                        m_ctrls.set_cur(mx, my);
                        on_ctrl_change();
                        force_redraw();
                    }
                    else if(m_ctrls.in_rect(mx, my))
                    {
                        if(m_ctrls.set_cur(mx, my))
                        {
                            on_ctrl_change();
                            force_redraw();
                        }
                    }
                    else
                    {
                        on_mouse_button_down(mx, my, mouse_left);
                    }
                }

                if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
                {
                    on_mouse_button_down(mx, my, mouse_right);
                }

                // Mouse button up
                if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                {
                    if(m_ctrls.on_mouse_button_up(mx, my))
                    {
                        on_ctrl_change();
                        force_redraw();
                    }
                    on_mouse_button_up(mx, my, mouse_left);
                }
                if(IsMouseButtonReleased(MOUSE_BUTTON_RIGHT))
                {
                    on_mouse_button_up(mx, my, mouse_right);
                }
            }

            // Keyboard input
            if(!imgui_wants_kb)
            {
                int key = GetKeyPressed();
                while(key > 0)
                {
                    unsigned agg_key = map_raylib_key(key);
                    if(agg_key == 0 && key >= 32 && key < 127) agg_key = key;

                    if(agg_key)
                    {
                        bool left  = (agg_key == agg::key_left);
                        bool right = (agg_key == agg::key_right);
                        bool down  = (agg_key == agg::key_down);
                        bool up    = (agg_key == agg::key_up);

                        if(m_ctrls.on_arrow_keys(left, right, down, up))
                        {
                            on_ctrl_change();
                            force_redraw();
                        }
                        else
                        {
                            on_key(m_specific->m_cur_x, m_specific->m_cur_y,
                                   agg_key, get_input_flags());
                        }
                    }
                    key = GetKeyPressed();
                }
            }

            // Idle
            if(!m_wait_mode)
            {
                on_idle();
            }

            // Redraw
            if(m_specific->m_update_flag)
            {
                on_draw();
                update_window();
                m_specific->m_update_flag = false;
            }

            // Save screenshot on F12
            if(IsKeyPressed(KEY_F12))
            {
                m_specific->convert_to_rgba(m_specific->m_buf_window,
                                            m_specific->m_width,
                                            m_specific->m_height);
                Image screenshot = { 0 };
                screenshot.data = m_specific->m_buf_rgba;
                screenshot.width = (int)m_specific->m_width;
                screenshot.height = (int)m_specific->m_height;
                screenshot.mipmaps = 1;
                screenshot.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
                ExportImage(screenshot, "agg_screenshot.png");
                fprintf(stderr, "Screenshot saved: agg_screenshot.png\n");
            }

            // Render frame
            BeginDrawing();
            ClearBackground({30, 30, 35, 255});
            DrawTexture(m_specific->m_texture, 0, 0, WHITE);
            rlImGuiBegin();

            // Built-in overlay: FPS + help
            ImGui::SetNextWindowPos({(float)GetScreenWidth() - 160, 5}, ImGuiCond_Always);
            ImGui::SetNextWindowSize({155, 0}, ImGuiCond_Always);
            ImGui::Begin("##overlay", nullptr,
                ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_AlwaysAutoResize);
            ImGui::Text("FPS: %d", GetFPS());
            ImGui::Text("F12: Save PNG");
            ImGui::End();

            on_post_draw(nullptr);
            rlImGuiEnd();
            EndDrawing();
        }

        rlImGuiShutdown();
        CloseWindow();
        return 0;
    }

    //------------------------------------------------------------------------
    const char* platform_support::img_ext() const { return ".png"; }

    //------------------------------------------------------------------------
    // Resolve file name: try res dir first, then cwd.
    static char s_full_path[1024];

    static const char* resolve_file(const char* file_name)
    {
#ifdef AGG_RES_DIR
        // Try in res directory first
        snprintf(s_full_path, sizeof(s_full_path), "%s/%s", AGG_RES_DIR, file_name);
        if(FileExists(s_full_path)) return s_full_path;
#endif
        // Fall back to cwd
        return file_name;
    }

    const char* platform_support::full_file_name(const char* file_name)
    {
        return resolve_file(file_name);
    }

    //------------------------------------------------------------------------
    bool platform_support::load_img(unsigned idx, const char* file)
    {
        if(idx >= max_images) return false;

        char fn[1024];
        strcpy(fn, file);
        int len = strlen(fn);

        // Try to find the image file in multiple locations/extensions
        bool found = false;
        bool has_ext = (len >= 4 && (strcmp(fn + len - 4, ".png") == 0 ||
                                     strcmp(fn + len - 4, ".bmp") == 0));
        if(!has_ext)
        {
            char tmp[1024];
            const char* search_dirs[] = {
#ifdef AGG_RES_DIR
                AGG_RES_DIR "/",
#endif
                "",
                nullptr
            };
            const char* exts[] = { ".png", ".bmp", nullptr };

            for(int d = 0; search_dirs[d] && !found; d++)
            {
                for(int e = 0; exts[e] && !found; e++)
                {
                    snprintf(tmp, sizeof(tmp), "%s%s%s", search_dirs[d], file, exts[e]);
                    if(FileExists(tmp)) { strcpy(fn, tmp); found = true; }
                }
            }
            if(!found) strcpy(fn, file);
        }

        Image rimg = LoadImage(fn);
        if(rimg.data == nullptr)
        {
            fprintf(stderr, "Couldn't load image: %s\n", fn);
            return false;
        }

        // Convert to match our pixel format
        unsigned bpp_bytes = m_bpp / 8;
        unsigned w = rimg.width;
        unsigned h = rimg.height;

        m_specific->free_buffer(m_specific->m_buf_img[idx]);
        m_specific->m_buf_img[idx] = new unsigned char[w * h * bpp_bytes];

        // Get RGBA data from raylib image
        ImageFormat(&rimg, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        unsigned char* rgba = (unsigned char*)rimg.data;

        // Convert RGBA → AGG's format
        for(unsigned y = 0; y < h; ++y)
        {
            for(unsigned x = 0; x < w; ++x)
            {
                unsigned char r = rgba[(y * w + x) * 4 + 0];
                unsigned char g = rgba[(y * w + x) * 4 + 1];
                unsigned char b = rgba[(y * w + x) * 4 + 2];
                unsigned char a = rgba[(y * w + x) * 4 + 3];
                unsigned char* dst = m_specific->m_buf_img[idx] + (y * w + x) * bpp_bytes;

                switch(m_format)
                {
                case pix_format_rgb24:
                    dst[0] = r; dst[1] = g; dst[2] = b; break;
                case pix_format_bgr24:
                    dst[0] = b; dst[1] = g; dst[2] = r; break;
                case pix_format_rgba32:
                    dst[0] = r; dst[1] = g; dst[2] = b; dst[3] = a; break;
                case pix_format_bgra32:
                    dst[0] = b; dst[1] = g; dst[2] = r; dst[3] = a; break;
                case pix_format_argb32:
                    dst[0] = a; dst[1] = r; dst[2] = g; dst[3] = b; break;
                case pix_format_abgr32:
                    dst[0] = a; dst[1] = b; dst[2] = g; dst[3] = r; break;
                default:
                    dst[0] = r; dst[1] = g; dst[2] = b;
                    if(bpp_bytes > 3) dst[3] = a;
                    break;
                }
            }
        }

        int stride = w * bpp_bytes;
        m_rbuf_img[idx].attach(m_specific->m_buf_img[idx], w, h,
                               m_flip_y ? -stride : stride);

        UnloadImage(rimg);
        return true;
    }

    //------------------------------------------------------------------------
    bool platform_support::save_img(unsigned idx, const char* file)
    {
        if(idx >= max_images || !m_rbuf_img[idx].buf()) return false;

        unsigned w = m_rbuf_img[idx].width();
        unsigned h = m_rbuf_img[idx].height();
        unsigned char* rgba = new unsigned char[w * h * 4];
        unsigned bpp_bytes = m_bpp / 8;
        const unsigned char* src = m_specific->m_buf_img[idx];

        for(unsigned y = 0; y < h; ++y)
        {
            for(unsigned x = 0; x < w; ++x)
            {
                const unsigned char* s = src + (y * w + x) * bpp_bytes;
                unsigned char* d = rgba + (y * w + x) * 4;
                unsigned char r = 0, g = 0, b = 0, a = 255;

                switch(m_format)
                {
                case pix_format_rgb24:  r = s[0]; g = s[1]; b = s[2]; break;
                case pix_format_bgr24:  b = s[0]; g = s[1]; r = s[2]; break;
                case pix_format_rgba32: r = s[0]; g = s[1]; b = s[2]; a = s[3]; break;
                case pix_format_bgra32: b = s[0]; g = s[1]; r = s[2]; a = s[3]; break;
                case pix_format_argb32: a = s[0]; r = s[1]; g = s[2]; b = s[3]; break;
                case pix_format_abgr32: a = s[0]; b = s[1]; g = s[2]; r = s[3]; break;
                default: r = s[0]; g = s[1]; b = s[2]; if(bpp_bytes > 3) a = s[3]; break;
                }
                d[0] = r; d[1] = g; d[2] = b; d[3] = a;
            }
        }

        char fn[1024];
        sprintf(fn, "%s.png", file);
        Image rimg = { 0 };
        rimg.data = rgba;
        rimg.width = (int)w;
        rimg.height = (int)h;
        rimg.mipmaps = 1;
        rimg.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
        bool ok = ExportImage(rimg, fn);
        delete[] rgba;
        return ok;
    }

    //------------------------------------------------------------------------
    bool platform_support::create_img(unsigned idx, unsigned width, unsigned height)
    {
        if(idx >= max_images) return false;
        if(width  == 0) width  = m_specific->m_width;
        if(height == 0) height = m_specific->m_height;

        unsigned bpp_bytes = m_bpp / 8;
        m_specific->free_buffer(m_specific->m_buf_img[idx]);
        m_specific->m_buf_img[idx] = new unsigned char[width * height * bpp_bytes];
        memset(m_specific->m_buf_img[idx], 0, width * height * bpp_bytes);

        int stride = width * bpp_bytes;
        m_rbuf_img[idx].attach(m_specific->m_buf_img[idx], width, height,
                               m_flip_y ? -stride : stride);
        return true;
    }

    //------------------------------------------------------------------------
    void platform_support::start_timer()
    {
        m_specific->m_sw_start = GetTime();
    }

    //------------------------------------------------------------------------
    double platform_support::elapsed_time() const
    {
        return (GetTime() - m_specific->m_sw_start) * 1000.0;
    }

    //------------------------------------------------------------------------
    void platform_support::message(const char* msg)
    {
        fprintf(stderr, "%s\n", msg);
    }

    //------------------------------------------------------------------------
    void platform_support::force_redraw()
    {
        m_specific->m_update_flag = true;
    }

    //------------------------------------------------------------------------
    void* platform_support::raw_display_handler()
    {
        return nullptr;
    }

    //------------------------------------------------------------------------
    void platform_support::on_init() {}
    void platform_support::on_resize(int sx, int sy) {}
    void platform_support::on_idle() {}
    void platform_support::on_mouse_move(int x, int y, unsigned flags) {}
    void platform_support::on_mouse_button_down(int x, int y, unsigned flags) {}
    void platform_support::on_mouse_button_up(int x, int y, unsigned flags) {}
    void platform_support::on_key(int x, int y, unsigned key, unsigned flags) {}
    void platform_support::on_ctrl_change() {}
    void platform_support::on_draw() {}
    void platform_support::on_post_draw(void* raw_handler) {}

}

int agg_main(int argc, char* argv[]);

int main(int argc, char* argv[])
{
    return agg_main(argc, argv);
}
