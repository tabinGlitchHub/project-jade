# Project Jade: patches a throwaway copy of the WSL build tree for a headless screen-dump replay (`jade.py shot`).
# usage: python3 patch_shot.py <tree> <boot mode number> <steps file>
# The steps file holds lines "frame action [args]", frames counted from when the player first has control:
#   key <KEY...>     press keys that frame (A, B, START, SELECT, L, R, DPAD_UP/DOWN/LEFT/RIGHT)
#   hold <KEY...>    hold keys that frame
#   dump <tag>       print DISPCNT/BG/blend regs, palettes, OAM and VRAM to the log (render_shot.py makes <tag>.png)
#   bag <POCKET>     open the bag at that pocket, as from the start menu
#   c <C code>       run a C statement that frame (battle.h is included: e.g. gBattleMons[1].hp = 1 wins a battle)
#   exit             stop the emulator
#   repeat <N> <M> <KEY...>   from this frame, press the keys every N frames, M times
#   holdto <F2> <KEY...>      hold the keys every frame from this frame through frame F2
#   lag <F2> [label]          from this frame through F2, print "JLAG <label> <frame> <dropped> <map>" for each frame that
#                             ran over into the next VBlank(s) (a hitch), and "JLAGEND <label>" at the end
#   prof <F2> [label]         from this frame through F2, sample the interrupted PC every 8192 cycles (timer 2 IRQ) and
#                             print it as "JS <hex>" after "JPROF <label>"; prof_report.py turns them into functions
#   load <F2> [label]         from this frame through F2, how much of each frame the game was busy (scanlines from the
#                             loop's top to its VBlank wait): "JLOAD <label> avg% max% frames>90% frames>100% frames"
#   hitch <F2> [label]        as prof, every 4096 cycles, but keeps only the samples of frames that ran over into the
#                             next VBlank: the hitches themselves (prof_report.py; "JPROF <label>@<frame>/<dropped>")
# Lines before the first frame line can be:
#   wait battle      count frames only from the first time the player has control after a battle
#   wait none        count frames from boot (for screens that take control away at once, as the meteor run)
#   auto <N> <KEY>   until the count starts, press KEY every N frames (to get through a boot battle)
import sys
from pathlib import Path
root = Path(sys.argv[1]); mode = sys.argv[2]; script = Path(sys.argv[3]).read_text().split("\n")
NL = "\n"
def rep(rel, old, new):
    p = root / rel; t = p.read_text(encoding="utf-8")
    assert t.count(old) == 1, (rel, old)
    p.write_text(t.replace(old, new), encoding="utf-8", newline=NL)

rep("src/jade_dev.c", "const volatile u8 gJadeDevBootMode = JADE_DEV_BOOT_NONE;", f"const volatile u8 gJadeDevBootMode = {mode};")

steps = []
wait_battle = False
wait_none = False
auto = None
for line in script:
    line = line.split("#")[0].strip()
    if not line:
        continue
    parts = line.split()
    if parts[0] == "wait" and parts[1] == "battle":
        wait_battle = True
        continue
    if parts[0] == "wait" and parts[1] == "none":
        wait_none = True
        continue
    if parts[0] == "auto":
        auto = (int(parts[1]), parts[2] if parts[2].endswith("_BUTTON") or parts[2].startswith("DPAD_") else parts[2] + "_BUTTON")
        continue
    steps.append(parts)

body = []
for s in steps:
    f = int(s[0]); act = s[1]
    if act == "key":
        keys = "|".join(k if k.endswith("_BUTTON") or k.startswith("DPAD_") else k + "_BUTTON" for k in s[2:])
        body.append(f"    if (sF == sBase + {f}) {{ gMain.newKeys |= {keys}; gMain.newAndRepeatedKeys |= {keys}; gMain.heldKeys |= {keys}; }}")
    elif act == "hold":
        keys = "|".join(s[2:])
        body.append(f"    if (sF == sBase + {f}) {{ gMain.heldKeys |= {keys}; }}")
    elif act == "dump":
        body.append(f'    if (sF == sBase + {f}) JadeShot_Dump("{s[2]}");')
    elif act == "bag":
        body.append(f"    if (sF == sBase + {f}) {{ gBagPosition.pocket = {s[2]}; CleanupOverworldWindowsAndTilemaps(); SetMainCallback2(CB2_BagMenuFromStartMenu); }}")
    elif act == "exit":
        body.append(f'    if (sF == sBase + {f}) {{ DebugPrintf("JSHOT done"); asm volatile("swi 0x3"); }}')
    elif act == "repeat":
        n, m = int(s[2]), int(s[3])
        keys = "|".join(k if k.endswith("_BUTTON") or k.startswith("DPAD_") else k + "_BUTTON" for k in s[4:])
        body.append(f"    if (sF >= sBase + {f} && sF < sBase + {f} + {n * m} && (sF - sBase - {f}) % {n} == 0) "
                    f"{{ gMain.newKeys |= {keys}; gMain.newAndRepeatedKeys |= {keys}; gMain.heldKeys |= {keys}; }}")
    elif act == "holdto":
        keys = "|".join(k if k.endswith("_BUTTON") or k.startswith("DPAD_") else k + "_BUTTON" for k in s[3:])
        body.append(f"    if (sF >= sBase + {f} && sF <= sBase + {int(s[2])}) {{ gMain.heldKeys |= {keys}; }}")
    elif act == "lag":
        label = s[3] if len(s) > 3 else "lag"
        body.append(f'    if (sF >= sBase + {f} && sF <= sBase + {int(s[2])}) JadeShot_Lag("{label}", sF - sBase, sF == sBase + {f}, sF == sBase + {int(s[2])});')
    elif act == "prof":
        label = s[3] if len(s) > 3 else "prof"
        body.append(f'    if (sF == sBase + {f}) JadeShot_Prof("{label}", TRUE);')
        body.append(f'    if (sF == sBase + {int(s[2])}) JadeShot_Prof("{label}", FALSE);')
    elif act == "load":
        label = s[3] if len(s) > 3 else "load"
        body.append(f'    if (sF >= sBase + {f} && sF <= sBase + {int(s[2])}) JadeShot_Load("{label}", sF == sBase + {f}, sF == sBase + {int(s[2])});')
    elif act == "hitch":
        label = s[3] if len(s) > 3 else "hitch"
        body.append(f'    if (sF >= sBase + {f} && sF <= sBase + {int(s[2])}) JadeShot_Hitch("{label}", sF - sBase, sF == sBase + {f}, sF == sBase + {int(s[2])});')
    elif act == "c":
        body.append(f"    if (sF == sBase + {f}) {{ {' '.join(s[2:])} }}")

code = r'''
#include "battle.h"
#include "gpu_regs.h"
#include "main.h"
#include "item_menu.h"
#include "overworld.h"
#include "wild_encounter.h"
static const char sHex[] = "0123456789abcdef";
static void JadeShot_Region(const char *tag, char kind, const u8 *src, u32 size)
{
    static char buf[260];
    u32 off, i, n;
    for (off = 0; off < size; off += 112)
    {
        char *p = buf;
        const char *t = tag;
        *p++ = 'J'; *p++ = 'D'; *p++ = ' ';
        while (*t) *p++ = *t++;
        *p++ = ' '; *p++ = kind; *p++ = ' ';
        for (i = 0; i < 5; i++) *p++ = sHex[(off >> (16 - i * 4)) & 0xF];
        *p++ = ' ';
        n = size - off < 112 ? size - off : 112;
        for (i = 0; i < n; i++) { *p++ = sHex[src[off + i] >> 4]; *p++ = sHex[src[off + i] & 0xF]; }
        *p = 0;
        DebugPrintf("%s", buf);
    }
}
static void JadeShot_Dump(const char *tag)
{
    u16 regs[22];
    u32 i;
    regs[0] = GetGpuReg(REG_OFFSET_DISPCNT);
    for (i = 0; i < 4; i++)
    {
        regs[1 + i] = GetGpuReg(REG_OFFSET_BG0CNT + i * 2);
        regs[5 + i * 2] = GetGpuReg(REG_OFFSET_BG0HOFS + i * 4);
        regs[6 + i * 2] = GetGpuReg(REG_OFFSET_BG0VOFS + i * 4);
    }
    regs[13] = GetGpuReg(REG_OFFSET_BLDCNT);
    regs[14] = GetGpuReg(REG_OFFSET_BLDALPHA);
    regs[15] = GetGpuReg(REG_OFFSET_BLDY);
    regs[16] = GetGpuReg(REG_OFFSET_WIN0H);
    regs[17] = GetGpuReg(REG_OFFSET_WIN1H);
    regs[18] = GetGpuReg(REG_OFFSET_WIN0V);
    regs[19] = GetGpuReg(REG_OFFSET_WIN1V);
    regs[20] = GetGpuReg(REG_OFFSET_WININ);
    regs[21] = GetGpuReg(REG_OFFSET_WINOUT);
    JadeShot_Region(tag, 'R', (const u8 *)regs, sizeof(regs));
    JadeShot_Region(tag, 'P', (const u8 *)PLTT, PLTT_SIZE);
    JadeShot_Region(tag, 'O', (const u8 *)OAM, OAM_SIZE);
    JadeShot_Region(tag, 'V', (const u8 *)VRAM, 0x18000);
}
void JadeShot_SampleC(u32 lr)
{
    // the BIOS IRQ entry pushes r0-r3, r12, lr below sp_irq (IWRAM_END - 0x60): that lr is the interrupted PC + 4.
    // IntrMain pushed the interrupted code's own lr on its stack before calling us (the stub passes it): the caller
    // of a leaf function or of a BIOS call (LZ77, CpuSet) that was running
    static char buf[24];
    u32 pc = *(vu32 *)(IWRAM_END - 0x64) - 4, i;
    buf[0] = 'J'; buf[1] = 'S'; buf[2] = ' ';
    for (i = 0; i < 8; i++) buf[3 + i] = sHex[(pc >> (28 - i * 4)) & 0xF];
    buf[11] = ' ';
    for (i = 0; i < 8; i++) buf[12 + i] = sHex[(lr >> (28 - i * 4)) & 0xF];
    buf[20] = 0;
    DebugPrintf("%s", buf);
}
NAKED static void JadeShot_Sample(void)
{
    asm(".thumb\n ldr r0, [sp]\n ldr r1, =JadeShot_SampleC\n bx r1\n .pool");
}
static void JadeShot_Prof(const char *label, bool32 on)
{
    if (on)
    {
        DebugPrintf("JPROF %s", label);
        gIntrTable[7] = JadeShot_Sample;
        REG_TM2CNT_H = 0;
        REG_TM2CNT_L = 0x10000 - 8192;
        REG_TM2CNT_H = TIMER_ENABLE | TIMER_INTR_ENABLE | TIMER_1CLK;
        EnableInterrupts(INTR_FLAG_TIMER2);
    }
    else
    {
        REG_TM2CNT_H = 0;
        DisableInterrupts(INTR_FLAG_TIMER2);
        DebugPrintf("JPROFEND %s", label);
    }
}
static u32 sFrameTopVBlank, sFrameTopLine, sFrameBusy;
void JadeShot_EndFrame(void)
{
    // lines since the VBlank (line 160) that the counter last counted, at the top and here
    u32 vb = gMain.vblankCounter1, line = REG_VCOUNT;
    sFrameBusy = (vb * 228 + (line + 68) % 228) - (sFrameTopVBlank * 228 + (sFrameTopLine + 68) % 228);
}
static void JadeShot_Load(const char *label, bool32 first, bool32 last)
{
    static u32 sSum, sMax, sOver90, sOver100, sN;
    u32 busy = sFrameBusy * 1000 / 228;
    if (first)
        sSum = sMax = sOver90 = sOver100 = sN = 0;
    else
    {
        sSum += busy; sN++;
        if (busy > sMax) sMax = busy;
        if (busy > 900) sOver90++;
        if (busy > 1000) sOver100++;
    }
    if (last)
        DebugPrintf("JLOAD %s %d %d %d %d %d", label, sSum / (sN ? sN : 1), sMax, sOver90, sOver100, sN);
}
#define HITCH_MAX 600
static EWRAM_DATA u32 sHitchBuf[HITCH_MAX][2] = {0};
static EWRAM_DATA u32 sHitchCount = 0;
void JadeShot_HitchSampleC(u32 lr)
{
    if (sHitchCount < HITCH_MAX)
    {
        sHitchBuf[sHitchCount][0] = *(vu32 *)(IWRAM_END - 0x64) - 4;
        sHitchBuf[sHitchCount][1] = lr;
    }
    sHitchCount++;
}
NAKED static void JadeShot_HitchSample(void)
{
    asm(".thumb\n ldr r0, [sp]\n ldr r1, =JadeShot_HitchSampleC\n bx r1\n .pool");
}
static void JadeShot_Hitch(const char *label, u32 frame, bool32 first, bool32 last)
{
    static u32 sLastVBlank;
    static bool8 sPrinted;
    static char buf[24];
    u32 vb = gMain.vblankCounter1, n, i, j;
    if (sPrinted) // the frame after one printed runs late through the printing's own time: not a hitch of the game's
        sPrinted = FALSE;
    else if (!first && vb - sLastVBlank > 1)
    {
        n = sHitchCount < HITCH_MAX ? sHitchCount : HITCH_MAX;
        DebugPrintf("JPROF %s@%d/%d/%d", label, frame, vb - sLastVBlank - 1, sHitchCount);
        for (j = 0; j < n; j++)
        {
            buf[0] = 'J'; buf[1] = 'S'; buf[2] = ' '; buf[11] = ' '; buf[20] = 0;
            for (i = 0; i < 8; i++) buf[3 + i] = sHex[(sHitchBuf[j][0] >> (28 - i * 4)) & 0xF];
            for (i = 0; i < 8; i++) buf[12 + i] = sHex[(sHitchBuf[j][1] >> (28 - i * 4)) & 0xF];
            DebugPrintf("%s", buf);
        }
        DebugPrintf("JPROFEND %s", label);
        sPrinted = TRUE;
    }
    sLastVBlank = vb;
    sHitchCount = 0;
    if (first)
    {
        gIntrTable[7] = JadeShot_HitchSample;
        REG_TM2CNT_H = 0;
        REG_TM2CNT_L = 0x10000 - 4096;
        REG_TM2CNT_H = TIMER_ENABLE | TIMER_INTR_ENABLE | TIMER_1CLK;
        EnableInterrupts(INTR_FLAG_TIMER2);
    }
    if (last)
    {
        REG_TM2CNT_H = 0;
        DisableInterrupts(INTR_FLAG_TIMER2);
    }
}
static void JadeShot_Lag(const char *label, u32 frame, bool32 first, bool32 last)
{
    static u32 sLastVBlank, sLastMap;
    u32 vb = gMain.vblankCounter1;
    u32 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    if (first || map != sLastMap)
        DebugPrintf("JMAP %s %d %d.%d", label, frame, map >> 8, map & 0xFF);
    sLastMap = map;
    if (!first && vb - sLastVBlank > 1)
        DebugPrintf("JLAG %s %d %d %d.%d", label, frame, vb - sLastVBlank - 1,
                    gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum);
    sLastVBlank = vb;
    if (last)
        DebugPrintf("JLAGEND %s", label);
}
void JadeShot_Frame(void)
{
    static u32 sF, sBase;
    sFrameTopVBlank = gMain.vblankCounter1;
    sFrameTopLine = REG_VCOUNT;
    static bool8 sSawBattle;
    sF++;
    if (gMain.inBattle)
        sSawBattle = TRUE;
    if (sBase == 0)
    {
        if (WAIT_NONE || (sF > 300 && gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked() && (sSawBattle || !WAIT_BATTLE)))
            sBase = sF;
        else
        {
AUTO_PRESS
            return;
        }
    }
''' + NL.join(body) + r'''
    if (sF == 20000) { DebugPrintf("JSHOT timeout"); asm volatile("swi 0x3"); }
}
'''
code = code.replace("WAIT_BATTLE", "TRUE" if wait_battle else "FALSE")
code = code.replace("WAIT_NONE", "TRUE" if wait_none else "FALSE")
code = code.replace("AUTO_PRESS", f"            if (sF % {auto[0]} == 0) {{ gMain.newKeys |= {auto[1]}; gMain.newAndRepeatedKeys |= {auto[1]}; gMain.heldKeys |= {auto[1]}; }}" if auto else "")
p = root / "src/jade_dev.c"
p.write_text(p.read_text(encoding="utf-8") + code, encoding="utf-8", newline=NL)
rep("src/main.c", "        MapMusicMain();" + NL + "        WaitForVBlank();" + NL,
    "        MapMusicMain();" + NL + "        { extern void JadeShot_EndFrame(void); JadeShot_EndFrame(); }" + NL + "        WaitForVBlank();" + NL)
rep("src/main.c", "    if (JOY_NEW(gMain.watchedKeysMask))" + NL,
    "    { extern void JadeShot_Frame(void); JadeShot_Frame(); }" + NL + "    if (JOY_NEW(gMain.watchedKeysMask))" + NL)
print("patched")
