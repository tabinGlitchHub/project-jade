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
    elif act == "c":
        body.append(f"    if (sF == sBase + {f}) {{ {' '.join(s[2:])} }}")

code = r'''
#include "battle.h"
#include "gpu_regs.h"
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
void JadeShot_Frame(void)
{
    static u32 sF, sBase;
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
rep("src/main.c", "    if (JOY_NEW(gMain.watchedKeysMask))" + NL,
    "    { extern void JadeShot_Frame(void); JadeShot_Frame(); }" + NL + "    if (JOY_NEW(gMain.watchedKeysMask))" + NL)
print("patched")
