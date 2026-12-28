"""Project Jade (G19-b): Nurse Joy asleep on the floor of the great tree's hollow, from her own overworld sprite.

Her bow frame (eyes closed) turned a quarter, head to the left, in a 32x32 frame: graphics/object_events/pics/people/
jade_nurse_lying.png, with the nurse's own palette (OBJ_EVENT_PAL_TAG_NPC_1).
"""
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[4]
src = Image.open(ROOT / "graphics/object_events/pics/people/nurse.png")
front = src.crop((48, 0, 64, 32))  # the bow frame: her eyes are closed
lying = front.rotate(90, expand=True)  # 32 wide, 16 tall; the head on the left
px = lying.load()

out = Image.new("P", (32, 32), 0)
out.putpalette(src.getpalette())
out.paste(lying, (-5, 14))  # her 22 pixels centred in the frame
out.save(ROOT / "graphics/object_events/pics/people/jade_nurse_lying.png")
big = out.convert("RGBA").resize((192, 192), Image.NEAREST)
big.save(Path(__file__).parent / "nurse_lying_preview.png")
