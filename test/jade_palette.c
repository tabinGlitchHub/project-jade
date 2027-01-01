#include "global.h"
#include "test/test.h"
#include "malloc.h"
#include "palette.h"
#include "bg.h"
#include "gpu_regs.h"
#include "constants/rgb.h"

// Project Jade (S-12): TimeMixPalettes remembers each palette's last mix for the whole buffers (unfaded into faded).
// Any other source takes the plain path: the results must be the same.

static void ExpectSameAsFreshMix(struct BlendSettings *b0, struct BlendSettings *b1, u16 weight)
{
    u16 *src = Alloc(PLTT_SIZE), *ref = Alloc(PLTT_SIZE);

    TimeMixPalettes(PALETTES_ALL, gPlttBufferUnfaded, gPlttBufferFaded, b0, b1, weight);
    memcpy(src, gPlttBufferUnfaded, PLTT_SIZE);
    TimeMixPalettes(PALETTES_ALL, src, ref, b0, b1, weight);
    for (u32 i = 0; i < PLTT_BUFFER_SIZE; i++)
        EXPECT_EQ(gPlttBufferFaded[i], ref[i]);
    Free(src);
    Free(ref);
}

TEST("Time mix: remembered palettes give what a fresh mix gives")
{
    struct BlendSettings night = {.blendColor = 0x8C6450, .isTint = TRUE, .coeff = 0};
    struct BlendSettings evening = {.blendColor = RGB(28, 20, 10), .isTint = FALSE, .coeff = 4};

    for (u32 i = 0; i < PLTT_BUFFER_SIZE; i++)
        gPlttBufferUnfaded[i] = (i * 7919 + 13) & 0xFFFF; // some with the alt-blend bit (15) set
    ExpectSameAsFreshMix(&night, &evening, 100);
    ExpectSameAsFreshMix(&night, &evening, 100); // all remembered
    gPlttBufferUnfaded[37] ^= 0x1F;              // palette 2 changed
    gPlttBufferUnfaded[16 * 20 + 5] ^= 0x3E0;    // and sprite palette 4
    ExpectSameAsFreshMix(&night, &evening, 100);
    ExpectSameAsFreshMix(&night, &evening, 200); // other settings
    ExpectSameAsFreshMix(&evening, &night, 200);
}

// Project Jade (S-12): WriteSequenceToBgTilemapBuffer works out each entry's place itself; it must write what the
// expansion's GetTileMapIndexFromCoords + CopyTileMapEntry wrote, on every screen size.
TEST("Tilemaps: sequences and fills land where they did, on every screen size")
{
    static const u8 sRects[][8] = { // x, y, width, height, palette, delta (s8), first tile hi, lo
        {0, 0, 32, 64, 17, 0, 0x00, 0x00},  // ClearBattleAnimBg
        {5, 3, 40, 10, 3, 1, 0x01, 0x23},   // across the 32-column edge, a sequence
        {60, 30, 10, 8, 16, 0, 0xFC, 0x15}, // wrapping past the right and bottom ends, palette kept
        {28, 28, 9, 9, 17, 2, 0x52, 0x03},
        {1, 1, 3, 2, 15, 0, 0x0A, 0xBC},
    };
    u16 *buf = Alloc(64 * 64 * 2), *ref = Alloc(64 * 64 * 2);

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0);
    for (u32 size = 0; size < 4; size++)
    {
        struct BgTemplate template = {.bg = 1, .charBaseIndex = 0, .mapBaseIndex = 24, .screenSize = size, .paletteMode = 0, .priority = 0, .baseTile = 0};
        u32 width = (size == 1 || size == 3) ? 64 : 32, height = (size >= 2) ? 64 : 32;

        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, &template, 1);
        SetBgTilemapBuffer(1, buf);
        for (u32 r = 0; r < ARRAY_COUNT(sRects); r++)
        {
            const u8 *t = sRects[r];
            u16 tile = (t[6] << 8) | t[7];

            for (u32 i = 0; i < 64 * 64; i++)
                buf[i] = ref[i] = (i * 40503u) >> 3;
            WriteSequenceToBgTilemapBuffer(1, tile, t[0], t[1], t[2], t[3], t[4], (s8)t[5]);
            for (u32 j = t[1]; j < t[1] + t[3]; j++)
            {
                for (u32 i = t[0]; i < t[0] + t[2]; i++)
                {
                    CopyTileMapEntry(&tile, &ref[(u16)GetTileMapIndexFromCoords(i, j, size, width, height)], t[4], 0, 0);
                    tile = (tile & 0xFC00) + ((tile + (s8)t[5]) & 0x3FF);
                }
            }
            for (u32 i = 0; i < 64 * 64; i++)
                EXPECT_EQ(buf[i], ref[i]);
        }
    }
    Free(buf);
    Free(ref);
}
