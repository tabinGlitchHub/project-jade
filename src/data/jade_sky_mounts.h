// Project Jade (G13-o): the Sky Trainers' rides on the soaring map. Written by `py jade/tools/sky_mounts.py --apply`
// from jade/input/sky_edits.json (`jade.py surfedit`, the /sky page). Do not edit by hand.
// Each ace: eight 32x32 frames (down, up, left, right; wings up, wings down) in its own overworld palette, and where
// the trainer's 16x32 frame stands in the ace's frame per direction (behind it facing down, in front otherwise).

static const u32 sSkyMountGfx_Altaria[] = INCGFX_U32("graphics/jade_soar/sky_mounts/altaria.png", ".4bpp", "-mwidth 4 -mheight 4");
static const u16 sSkyMountPal_Altaria[] = INCGFX_U16("graphics/jade_soar/sky_mounts/altaria.png", ".gbapal");
static const u32 sSkyMountGfx_Honchkrow[] = INCGFX_U32("graphics/jade_soar/sky_mounts/honchkrow.png", ".4bpp", "-mwidth 4 -mheight 4");
static const u16 sSkyMountPal_Honchkrow[] = INCGFX_U16("graphics/jade_soar/sky_mounts/honchkrow.png", ".gbapal");
static const u32 sSkyMountGfx_Mantine[] = INCGFX_U32("graphics/jade_soar/sky_mounts/mantine.png", ".4bpp", "-mwidth 4 -mheight 4");
static const u16 sSkyMountPal_Mantine[] = INCGFX_U16("graphics/jade_soar/sky_mounts/mantine.png", ".gbapal");
static const u32 sSkyMountGfx_Misdreavus[] = INCGFX_U32("graphics/jade_soar/sky_mounts/misdreavus.png", ".4bpp", "-mwidth 4 -mheight 4");
static const u16 sSkyMountPal_Misdreavus[] = INCGFX_U16("graphics/jade_soar/sky_mounts/misdreavus.png", ".gbapal");
static const u32 sSkyMountGfx_Mismagius[] = INCGFX_U32("graphics/jade_soar/sky_mounts/mismagius.png", ".4bpp", "-mwidth 4 -mheight 4");
static const u16 sSkyMountPal_Mismagius[] = INCGFX_U16("graphics/jade_soar/sky_mounts/mismagius.png", ".gbapal");
static const u32 sSkyMountGfx_Murkrow[] = INCGFX_U32("graphics/jade_soar/sky_mounts/murkrow.png", ".4bpp", "-mwidth 4 -mheight 4");
static const u16 sSkyMountPal_Murkrow[] = INCGFX_U16("graphics/jade_soar/sky_mounts/murkrow.png", ".gbapal");
static const u32 sSkyMountGfx_Staraptor[] = INCGFX_U32("graphics/jade_soar/sky_mounts/staraptor.png", ".4bpp", "-mwidth 4 -mheight 4");
static const u16 sSkyMountPal_Staraptor[] = INCGFX_U16("graphics/jade_soar/sky_mounts/staraptor.png", ".gbapal");
static const u32 sSkyMountGfx_Staravia[] = INCGFX_U32("graphics/jade_soar/sky_mounts/staravia.png", ".4bpp", "-mwidth 4 -mheight 4");
static const u16 sSkyMountPal_Staravia[] = INCGFX_U16("graphics/jade_soar/sky_mounts/staravia.png", ".gbapal");
static const u32 sSkyMountGfx_Swablu[] = INCGFX_U32("graphics/jade_soar/sky_mounts/swablu.png", ".4bpp", "-mwidth 4 -mheight 4");
static const u16 sSkyMountPal_Swablu[] = INCGFX_U16("graphics/jade_soar/sky_mounts/swablu.png", ".gbapal");

static const struct JadeSkyMount sJadeSkyMounts[] =
{
    {SPECIES_ALTARIA, sSkyMountGfx_Altaria, sSkyMountPal_Altaria, {8, 8, 8, 8}, {-19, -19, -19, -19}},
    {SPECIES_HONCHKROW, sSkyMountGfx_Honchkrow, sSkyMountPal_Honchkrow, {8, 8, 8, 8}, {-19, -19, -19, -19}},
    {SPECIES_MANTINE, sSkyMountGfx_Mantine, sSkyMountPal_Mantine, {8, 8, 8, 8}, {-19, -19, -19, -19}},
    {SPECIES_MISDREAVUS, sSkyMountGfx_Misdreavus, sSkyMountPal_Misdreavus, {8, 8, 8, 8}, {-19, -19, -19, -19}},
    {SPECIES_MISMAGIUS, sSkyMountGfx_Mismagius, sSkyMountPal_Mismagius, {8, 8, 8, 8}, {-19, -19, -19, -19}},
    {SPECIES_MURKROW, sSkyMountGfx_Murkrow, sSkyMountPal_Murkrow, {8, 8, 8, 8}, {-19, -19, -19, -19}},
    {SPECIES_STARAPTOR, sSkyMountGfx_Staraptor, sSkyMountPal_Staraptor, {8, 8, 8, 8}, {-19, -19, -19, -19}},
    {SPECIES_STARAVIA, sSkyMountGfx_Staravia, sSkyMountPal_Staravia, {8, 8, 8, 8}, {-19, -19, -19, -19}},
    {SPECIES_SWABLU, sSkyMountGfx_Swablu, sSkyMountPal_Swablu, {8, 8, 8, 8}, {-19, -19, -19, -19}},
};

static const u16 sSkyTrainerPalM[16] = {RGB(14, 24, 20), RGB(31, 26, 22), RGB(31, 24, 18), RGB(27, 18, 14), RGB(15, 8, 8), RGB(29, 24, 17), RGB(25, 18, 11), RGB(16, 10, 5), RGB(12, 20, 29), RGB(5, 11, 22), RGB(2, 5, 13), RGB(19, 12, 9), RGB(13, 6, 6), RGB(2, 3, 7), RGB(22, 25, 30), RGB(0, 0, 0)};
static const u16 sSkyTrainerPalF[16] = {RGB(14, 24, 20), RGB(31, 26, 22), RGB(31, 24, 18), RGB(27, 18, 14), RGB(15, 8, 8), RGB(28, 29, 31), RGB(18, 24, 29), RGB(7, 12, 19), RGB(22, 28, 31), RGB(13, 22, 29), RGB(5, 12, 22), RGB(19, 12, 9), RGB(13, 6, 6), RGB(6, 0, 3), RGB(31, 31, 31), RGB(0, 0, 0)};
