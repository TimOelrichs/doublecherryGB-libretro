#pragma once

static void rotate_framebuffer_180(
    const uint8_t* src,
    uint8_t* dst,
    int width,
    int height,
    int pitch,
    int bytes_per_pixel
)
{
    for (int y = 0; y < height; y++)
    {
        const uint8_t* src_row = src + y * pitch;
        uint8_t* dst_row = dst + (height - 1 - y) * pitch;

        for (int x = 0; x < width; x++)
        {
            const uint8_t* sp = src_row + x * bytes_per_pixel;
            uint8_t* dp = dst_row + (width - 1 - x) * bytes_per_pixel;

            for (int b = 0; b < bytes_per_pixel; b++)
                dp[b] = sp[b];
        }
    }
}
static void rotate_framebuffer_90(
    const uint8_t* src,
    uint8_t* dst,
    int width,
    int height,
    int src_pitch,
    int dst_pitch,
    int bytes_per_pixel
)
{
    for (int y = 0; y < height; y++)
    {
        const uint8_t* src_row = src + y * src_pitch;

        for (int x = 0; x < width; x++)
        {
            const uint8_t* sp = src_row + x * bytes_per_pixel;

            int dx = x;
            int dy = height - 1 - y;

            uint8_t* dp = dst + dx * dst_pitch + dy * bytes_per_pixel;

            for (int b = 0; b < bytes_per_pixel; b++)
                dp[b] = sp[b];
        }
    }
}

static void rotate_framebuffer_270(
    const uint8_t* src,
    uint8_t* dst,
    int width,
    int height,
    int src_pitch,
    int dst_pitch,
    int bytes_per_pixel
)
{
    for (int y = 0; y < height; y++)
    {
        const uint8_t* src_row = src + y * src_pitch;

        for (int x = 0; x < width; x++)
        {
            const uint8_t* sp = src_row + x * bytes_per_pixel;

            int dx = y;
            int dy = width - 1 - x;

            uint8_t* dp = dst + dy * dst_pitch + dx * bytes_per_pixel;

            for (int b = 0; b < bytes_per_pixel; b++)
                dp[b] = sp[b];
        }
    }
}