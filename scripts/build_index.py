#!/usr/bin/env python3
"""Rebuild README.md: NeetCode 250 progress, grouped by NeetCode topic.

Solutions are found by folder name, e.g. `0217-contains-duplicate/` (the
format LeetHub uses). A folder anywhere in the repo counts as solved when its
name, minus the leading number, matches a NeetCode 250 problem's LeetCode slug.
"""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PROBLEMS = json.loads((ROOT / "scripts" / "neetcode250.json").read_text())
SKIP = {".git", ".github", "scripts"}
DIFF = {"Easy": "🟢 Easy", "Medium": "🟡 Medium", "Hard": "🔴 Hard"}


def find_solutions():
    found = {}
    for path in sorted(ROOT.rglob("*")):
        if not path.is_dir() or SKIP & set(path.relative_to(ROOT).parts):
            continue
        m = re.fullmatch(r"\d+-(.+)", path.name)
        files = [f for f in path.iterdir() if f.is_file() and f.suffix.lower() != ".md"]
        if m and files:
            found.setdefault(m.group(1).lower(), (path.relative_to(ROOT), len(files)))
    return found


def bar(done, total, width=20):
    filled = round(width * done / total) if total else 0
    return "█" * filled + "░" * (width - filled)


def main():
    solved = find_solutions()
    topics = {}
    for p in PROBLEMS:
        topics.setdefault(p["pattern"], []).append(p)

    def is_solved(p):
        return p["link"].strip("/").lower() in solved

    done = sum(is_solved(p) for p in PROBLEMS)
    out = [
        "# NeetCode 250",
        "",
        "My solutions to the [NeetCode 250](https://neetcode.io/practice/practice/neetcode250), "
        "grouped by topic. Solutions are pushed from LeetCode by "
        "[LeetHub](https://github.com/arunbhardwaj/LeetHub-2.0); this index is rebuilt "
        "automatically on every push. When I submit another approach to a problem, the "
        "earlier ones are kept as `approach-1`, `approach-2`, … in its folder.",
        "",
        f"**Progress: {done} / {len(PROBLEMS)}** `{bar(done, len(PROBLEMS))}` "
        f"{100 * done // len(PROBLEMS)}%",
        "",
        "| Topic | Solved |",
        "|---|---|",
    ]
    for topic, items in topics.items():
        n = sum(is_solved(p) for p in items)
        anchor = re.sub(r"[^a-z0-9 -]", "", topic.lower()).replace(" ", "-")
        out.append(f"| [{topic}](#{anchor}) | {n} / {len(items)} {'✅' if n == len(items) else ''} |")

    for topic, items in topics.items():
        n = sum(is_solved(p) for p in items)
        out += ["", f"## {topic}", "", f"{n} / {len(items)} solved", "",
                "| | Problem | Difficulty | Solution |", "|---|---|---|---|"]
        for p in items:
            slug = p["link"].strip("/")
            sol = solved.get(slug.lower())
            link = ""
            if sol:
                folder, count = sol
                link = f"[Code]({folder.as_posix()}/)" + (f" · {count} approaches" if count > 1 else "")
            out.append(f"| {'✅' if sol else '⬜'} | [{p['problem']}](https://leetcode.com/problems/{slug}/) "
                       f"| {DIFF.get(p['difficulty'], p['difficulty'])} | {link} |")

    (ROOT / "README.md").write_text("\n".join(out) + "\n")
    print(f"README.md: {done}/{len(PROBLEMS)} solved")


if __name__ == "__main__":
    main()
