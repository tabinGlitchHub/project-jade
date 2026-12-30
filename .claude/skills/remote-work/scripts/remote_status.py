"""Is Remote Control connected to this Claude Code session?

Claude Code keeps one JSON file per running session in ~/.claude/sessions. It holds "bridgeSessionId" while Remote
Control is connected and drops it on disconnect. That is undocumented (seen in 2.1.358), so an update may change it;
the skill's other signals still work then.

  remote_status.py          print on, off or unknown for this session
  remote_status.py --hook   UserPromptSubmit hook: one line of context while connected, otherwise nothing
"""
import json
import os
import sys
from pathlib import Path

LINE = ("[remote-work] Remote Control is connected, so the user may be on their phone. Follow the remote-work skill "
        "(load it if it isn't loaded), unless the user has said they are at the PC.")


def status(session_id):
    base = Path(os.environ.get("CLAUDE_CONFIG_DIR") or Path.home() / ".claude")
    found = False
    for path in (base / "sessions").glob("*.json"):
        try:
            data = json.loads(path.read_text(encoding="utf-8"))
        except (OSError, ValueError):
            continue
        if session_id and data.get("sessionId") == session_id:
            found = True
            if data.get("bridgeSessionId"):
                return "on"
    return "off" if found else "unknown"


def main():
    if "--hook" not in sys.argv:
        print(status(os.environ.get("CLAUDE_CODE_SESSION_ID")))
        return
    # A hook must never get in the way of the user's message: any failure means silence.
    try:
        if status(json.load(sys.stdin).get("session_id")) == "on":
            print(LINE)
    except Exception:
        pass


if __name__ == "__main__":
    main()
