#!/usr/bin/env python3
"""Keep every approach when LeetHub overwrites a solution.

LeetHub writes each accepted submission to the same file, e.g.
`1929-concatenation-of-array/1929-concatenation-of-array.cpp`, so a second
approach replaces the first. This script reads the file's git history and
saves every earlier version as `approach-1.cpp`, `approach-2.cpp`, ... in the
same folder, oldest first. The LeetHub file stays as the latest approach.

It is safe to run any number of times: a version already saved, or the same as
the latest, is not saved again, and existing numbers never change.
Needs the full git history (`actions/checkout` with `fetch-depth: 0`).
"""
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SKIP = {".git", ".github", "scripts"}
APPROACH = re.compile(r"approach-(\d+)$")


def git(*args):
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, check=True).stdout


def norm(data):
    return b"\n".join(line.rstrip() for line in data.strip().splitlines())


def history(rel):
    """Every committed version of a file, oldest first."""
    shas = git("log", "--reverse", "--format=%H", "--", rel).decode().split()
    versions = []
    for sha in shas:
        try:
            versions.append(git("show", f"{sha}:{rel}"))
        except subprocess.CalledProcessError:  # the file was deleted in this commit
            pass
    return versions


def main():
    saved_count = 0
    for folder in sorted(p for p in ROOT.rglob("*") if p.is_dir()):
        rel_parts = folder.relative_to(ROOT).parts
        if SKIP & set(rel_parts) or not re.fullmatch(r"\d+-.+", folder.name):
            continue
        for sol in sorted(folder.iterdir()):
            if (not sol.is_file() or sol.suffix.lower() == ".md"
                    or APPROACH.fullmatch(sol.stem)):
                continue
            # Approach files already saved for this language (same extension).
            existing = {}
            for f in folder.glob(f"approach-*{sol.suffix}"):
                m = APPROACH.fullmatch(f.stem)
                if m:
                    existing[int(m.group(1))] = norm(f.read_bytes())
            known = set(existing.values())
            current = norm(sol.read_bytes())
            n = max(existing, default=0)
            for old in history(sol.relative_to(ROOT).as_posix()):
                key = norm(old)
                if key in known or key == current or not key:
                    continue
                n += 1
                (folder / f"approach-{n}{sol.suffix}").write_bytes(old)
                known.add(key)
                saved_count += 1
                print(f"saved {folder.name}/approach-{n}{sol.suffix}")
    print(f"{saved_count} earlier approach(es) saved")


if __name__ == "__main__":
    main()
