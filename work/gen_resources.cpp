// Generates placeholder resource images for AGG examples.
// Images: spheres.png, agg.png, compositing.png, 1..9.png
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include "agg_rendering_buffer.h"
#include "agg_rasterizer_scanline_aa.h"
#include "agg_scanline_p.h"
#include "agg_renderer_scanline.h"
#include "agg_renderer_base.h"
#include "agg_pixfmt_rgba.h"
#include "agg_ellipse.h"
#include "agg_rounded_rect.h"
#include "agg_conv_stroke.h"
#include "agg_gsv_text.h"
#include "agg_path_storage.h"
#include "raylib.h"

static void save_rgba_png(const char* path, unsigned char* buf, int w, int h)
{
    Image img = {0};
    img.data = buf;
    img.width = w;
    img.height = h;
    img.mipmaps = 1;
    img.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
    ExportImage(img, path);
    printf("  saved: %s (%dx%d)\n", path, w, h);
}

static void gen_spheres(const char* dir)
{
    const int W = 512, H = 512;
    unsigned char* buf = new unsigned char[W * H * 4];
    memset(buf, 255, W * H * 4);

    agg::rendering_buffer rbuf(buf, W, H, W * 4);
    agg::pixfmt_rgba32 pixf(rbuf);
    agg::renderer_base<agg::pixfmt_rgba32> rb(pixf);
    rb.clear(agg::rgba(0.15, 0.18, 0.25));

    agg::rasterizer_scanline_aa<> ras;
    agg::scanline_p8 sl;

    srand(42);
    for(int i = 0; i < 30; i++)
    {
        double cx = 30 + (rand() % (W - 60));
        double cy = 30 + (rand() % (H - 60));
        double r  = 15 + (rand() % 50);

        for(int ring = (int)r; ring > 0; ring -= 2)
        {
            double t = 1.0 - (double)ring / r;
            agg::ellipse e(cx - r*0.2*t, cy - r*0.2*t, ring, ring, 32);
            ras.add_path(e);
            double cr = 0.2 + 0.8 * t * ((i * 37 + 13) % 5) / 4.0;
            double cg = 0.2 + 0.8 * t * ((i * 53 + 7)  % 5) / 4.0;
            double cb = 0.2 + 0.8 * t * ((i * 71 + 3)  % 5) / 4.0;
            agg::render_scanlines_aa_solid(ras, sl, rb,
                agg::rgba(cr, cg, cb, 0.9));
        }
    }

    char path[512];
    snprintf(path, sizeof(path), "%s/spheres.png", dir);
    save_rgba_png(path, buf, W, H);
    delete[] buf;
}

static void gen_agg_logo(const char* dir)
{
    const int W = 320, H = 320;
    unsigned char* buf = new unsigned char[W * H * 4];

    agg::rendering_buffer rbuf(buf, W, H, W * 4);
    agg::pixfmt_rgba32 pixf(rbuf);
    agg::renderer_base<agg::pixfmt_rgba32> rb(pixf);
    rb.clear(agg::rgba(1, 1, 1));

    agg::rasterizer_scanline_aa<> ras;
    agg::scanline_p8 sl;

    // Draw "AGG" text
    agg::gsv_text txt;
    txt.size(80.0);
    txt.text("AGG");
    txt.start_point(40.0, 130.0);
    agg::trans_affine mtx;
    agg::gsv_text_outline<> txt_o(txt, mtx);
    ras.add_path(txt_o);
    agg::render_scanlines_aa_solid(ras, sl, rb, agg::rgba(0.2, 0.3, 0.7));

    // Decorative circles
    for(int i = 0; i < 12; i++)
    {
        double a = i * agg::pi * 2.0 / 12.0;
        agg::ellipse e(160 + 120*cos(a), 160 + 120*sin(a), 12, 12, 20);
        ras.add_path(e);
        agg::render_scanlines_aa_solid(ras, sl, rb,
            agg::rgba(0.8 * (1+cos(a))/2, 0.4, 0.8 * (1+sin(a))/2, 0.7));
    }

    char path[512];
    snprintf(path, sizeof(path), "%s/agg.png", dir);
    save_rgba_png(path, buf, W, H);
    delete[] buf;
}

static void gen_compositing(const char* dir)
{
    const int W = 600, H = 400;
    unsigned char* buf = new unsigned char[W * H * 4];

    agg::rendering_buffer rbuf(buf, W, H, W * 4);
    agg::pixfmt_rgba32 pixf(rbuf);
    agg::renderer_base<agg::pixfmt_rgba32> rb(pixf);
    rb.clear(agg::rgba(1, 1, 1));

    agg::rasterizer_scanline_aa<> ras;
    agg::scanline_p8 sl;

    // Overlapping colored shapes
    agg::ellipse e1(200, 200, 150, 150, 48);
    ras.add_path(e1);
    agg::render_scanlines_aa_solid(ras, sl, rb, agg::rgba(1, 0, 0, 0.6));

    agg::ellipse e2(350, 200, 150, 150, 48);
    ras.add_path(e2);
    agg::render_scanlines_aa_solid(ras, sl, rb, agg::rgba(0, 0.7, 0, 0.6));

    agg::ellipse e3(275, 300, 150, 150, 48);
    ras.add_path(e3);
    agg::render_scanlines_aa_solid(ras, sl, rb, agg::rgba(0, 0, 1, 0.6));

    char path[512];
    snprintf(path, sizeof(path), "%s/compositing.png", dir);
    save_rgba_png(path, buf, W, H);
    delete[] buf;
}

static void gen_line_pattern(const char* dir, int idx)
{
    // Line pattern images: small tiles for line pattern rendering
    const int W = 64, H = 8;
    unsigned char* buf = new unsigned char[W * H * 4];

    agg::rendering_buffer rbuf(buf, W, H, W * 4);
    agg::pixfmt_rgba32 pixf(rbuf);
    agg::renderer_base<agg::pixfmt_rgba32> rb(pixf);
    rb.clear(agg::rgba(1, 1, 1, 0));

    agg::rasterizer_scanline_aa<> ras;
    agg::scanline_p8 sl;

    // Different patterns for each index
    srand(idx * 17 + 31);
    double hue = idx / 9.0;
    double r = 0.5 + 0.5 * cos(hue * 6.28);
    double g = 0.5 + 0.5 * cos(hue * 6.28 + 2.09);
    double b = 0.5 + 0.5 * cos(hue * 6.28 + 4.19);

    // Draw a dash pattern
    int dash_len = 3 + idx * 2;
    int gap_len  = 2 + idx;
    for(int x = 0; x < W; )
    {
        int end = x + dash_len;
        if(end > W) end = W;
        for(int dx = x; dx < end; dx++)
        {
            for(int y = 1; y < H-1; y++)
            {
                unsigned char* p = buf + (y * W + dx) * 4;
                p[0] = (unsigned char)(r * 255);
                p[1] = (unsigned char)(g * 255);
                p[2] = (unsigned char)(b * 255);
                p[3] = 255;
            }
        }
        x = end + gap_len;
    }

    char path[512];
    snprintf(path, sizeof(path), "%s/%d.png", dir, idx);
    save_rgba_png(path, buf, W, H);
    delete[] buf;
}

int main(int argc, char* argv[])
{
    const char* dir = argc > 1 ? argv[1] : "res";
    printf("Generating AGG resource images in: %s\n", dir);

    // Need raylib for ExportImage (uses stb_image_write internally)
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(1, 1, "gen");

    gen_spheres(dir);
    gen_agg_logo(dir);
    gen_compositing(dir);
    for(int i = 1; i <= 9; i++)
        gen_line_pattern(dir, i);

    CloseWindow();
    printf("Done! %d images generated.\n", 12);
    return 0;
}
