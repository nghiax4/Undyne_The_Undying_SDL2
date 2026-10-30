"""
Stop hook: block stopping once if any project file is newer than progress.md.

Reads the hook input as JSON on stdin. Prints a "block" decision to make Claude
update progress.md, or prints nothing to allow the stop. Compares timestamps
only, and never runs git.
"""

import json
import os
import pathlib
import sys

EXCLUDED_DIRECTORIES = {".git", "build", "__pycache__"}
MAX_FILES_TO_LIST = 5

def find_files_newer_than(root: pathlib.Path, reference_time: float):
    newer_files = []
    for directory, subdirectories, filenames in os.walk(root):
        subdirectories[:] = [name for name in subdirectories if name not in EXCLUDED_DIRECTORIES]
        for filename in filenames:
            path = pathlib.Path(directory) / filename
            if path.stat().st_mtime > reference_time:
                newer_files.append(path.relative_to(root).as_posix())
    return sorted(newer_files)

def block(reason: str):
    print(json.dumps({"decision": "block", "reason": reason}))

def main():
    hook_input = json.load(sys.stdin)

    # Already blocked once this stop, so let it through instead of looping
    if hook_input.get("stop_hook_active"):
        return

    root = pathlib.Path(os.environ.get("CLAUDE_PROJECT_DIR", ".")).resolve()
    progress_file = root / "progress.md"

    if not progress_file.exists():
        block("progress.md is missing. Create it with a Handoff section and a Session log section, as CLAUDE.md describes, before stopping.")
        return

    newer_files = find_files_newer_than(root, progress_file.stat().st_mtime)
    if not newer_files:
        return

    listed = ", ".join(newer_files[:MAX_FILES_TO_LIST])
    remaining = len(newer_files) - MAX_FILES_TO_LIST
    if remaining > 0:
        listed += f", and {remaining} more"

    block(
        f"These files are newer than progress.md: {listed}. "
        "Before stopping, rewrite the Handoff section so it's accurate and add a dated entry to the top of the Session log. "
        "Don't change existing log entries."
    )

if __name__ == "__main__":
    main()
