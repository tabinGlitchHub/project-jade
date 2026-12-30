---
name: remote-work
description: Rules for working with the user while they follow the session from their phone through Remote Control. Sends previews and files into the chat unasked, replaces local paths, localhost pages and desktop windows with things a phone can open, and keeps replies short. Load it as soon as a "[remote-work]" hook line appears, when a system reminder says the user can follow the conversation from another device, when SendUserFile is available, or when the user says they are remote, on their phone, on mobile, away from the PC, outside or in bed, or types /remote-work. Also load it when they say they are back at the PC, to hand over.
argument-hint: "[on | off | status]"
---

# Remote work

The user is reading on a phone. They can read chat, open images and links, tap answers and type short
messages. They can't open a file on the PC, see a window that opens there, or reach `localhost`.

**The test for every message: could they act on it with only the phone in their hand?**

## When it is on

Any one of these turns it on:

1. The user says so, or runs `/remote-work` or `/remote-work on`.
2. A `[remote-work]` line comes with their message. A hook adds it to each message while Remote Control is connected.
3. A system reminder says they can follow from another device, or `SendUserFile` is among your tools.

To check by hand (`/remote-work status`): `~/AppData/Local/Python/bin/python.exe -I .claude/skills/remote-work/scripts/remote_status.py`

What the user says beats the signals. "I'm at the PC" or `/remote-work off` turns it off for the session, even while
Remote Control stays connected. If they said they were remote, stay on until they say they're back.
Connected doesn't prove they're on the phone, so don't announce the mode or ask about it. Just work this way.

## Show, don't point

Whenever something visual or readable is made or changed, put it in the chat in the same turn, without being asked.

| You have | Do this |
|---|---|
| Image, sprite, render, screenshot | `SendUserFile` with a caption saying what to look at |
| Several screenshots | One sheet: `scripts/phone_sheet.py` (below), then send it |
| A visual change | Before and after in one sheet, same scale, labelled |
| HTML page, report, flowchart, long table | Publish a private artifact and give the link |
| Short text or code | Paste the few lines that matter; no path-only answers |
| A diff | Say what changed in plain words, plus the key lines if they decide something |
| Other file they asked for (PDF, zip, log) | `SendUserFile` |

- Look at each image yourself before sending it. Send finished versions, not every attempt.
- A path may follow as a reference for later. It is never the answer itself.
- `SendUserFile` appears only while Remote Control is connected; if it isn't listed, try `ToolSearch` with
  `select:SendUserFile`. Without it, publish a private artifact holding the image. If both fail, say so and describe
  the result in words.
- Never say something was sent unless the call reported delivery.

```
~/AppData/Local/Python/bin/python.exe -I .claude/skills/remote-work/scripts/phone_sheet.py OUT.png a.png b.png [--labels "Before" "After"] [--cols 1|2]
```

It enlarges pixel art in whole steps so it stays sharp, and stacks pictures to fit a phone held upright. Write `OUT.png` to
the scratchpad.

## Write for a small screen

- Result first, in one or two sentences. Details only if they change what the user does next.
- Short paragraphs and lists. No wide tables (two short columns at most), wide code blocks or ASCII diagrams.
- Give commands only if they can be typed in this chat. Never "run this in your terminal": run it yourself.
- Read short or misspelt messages generously. Ask only when two readings lead to different work.

## Questions and approvals

- Settle small choices yourself, and list them in one line at the end.
- For a real choice, use `AskUserQuestion` with 2 to 4 tappable options and the recommended one first. Send any pictures
  before asking, named A, B, C to match the options.
- Collect questions and ask them together. Keep doing the work that doesn't depend on the answer.
- Each approval prompt stalls the work until the phone is unlocked. Use the dedicated tools and commands that are already
  allowed, and avoid needless prompts. Never widen permissions to get around one.
- Being away is not consent. Commits, pushes, deletions, messages and anything public still need the user's word.

## Long work

- Say what is starting and what they will get at the end. Run builds and tests in the background.
- Send `PushNotification` when long work finishes, fails, or can't go on without them. Lead with the result:
  "Build OK, 2 tests failed: size odds". Not for progress, nor for a reply they are waiting for on screen.
- If a push reports it wasn't sent, carry on. Mention once that pushes are turned on in `/config`.
- If something blocks, try the safe alternatives, then move to other parts of the same request. Don't sit idle.

## Keep the PC reachable

The connection lives in VS Code on the PC. Never sleep, restart, log off or shut down the PC, close VS Code, or stop
processes you didn't start. If a task needs one of those, leave it for the desk list and say why.
Never open a port, bind a page to the network or start a tunnel so the phone can reach it, unless the user asks for that.

## Project Jade

| At the desk | Remote |
|---|---|
| `jade.py play --X` opens mGBA | `jade.py shot X STEPS` captures the screens headlessly; send a sheet of the key moments |
| "Playtest this" | Test what captures can show, send them, and put the rest on the desk list |
| `placer`, `movepool`, `trainers`, `quests`, `mail`, `tutor`, `surfedit`, `soarpaint` pages | Local only. Take the change as chat text or a Showdown paste, edit the matching `jade/input/` file, and reply with a summary of what changed |
| Bulk input that needs a page | Offer it for later at the desk, or a private artifact form whose result they copy into chat |
| `jade.py flows` opens the browser | `jade.py flows --no-open`, then send a picture or an artifact of the one flow that matters |
| `jade.py check` (about 11 min) | Background, then a push with passed and failed counts |

- A page open on the PC can save over an input file. Before editing one, ask if that page is still open if you can't
  tell, and put "reload the page" on the desk list.
- The original ROM, save files and the ROM folder never leave the PC, whichever tool is used. Send the built ROM only if the
  user asks for it in that message.
- The user's AI source sheets stay out of git and out of artifacts. Previews made from them may go through `SendUserFile`.
- Photos, screenshots and files the user attaches from the phone are input: open them before replying.

## The desk list

Keep a running list of what needs the PC: playtests with sound, controls or timing, pages to reload, and approvals that
can wait. Show it only when it changes something for the user or when a piece of work ends:

> **For when you're back:** play `--sizes` and check the XL foe's shadow; reload the placer page.

When they return, give one short recap: what got done, what is uncommitted, decisions you made for them, and the desk
list with the exact commands. Then go back to normal: file links, `play` and local pages are fine again.
