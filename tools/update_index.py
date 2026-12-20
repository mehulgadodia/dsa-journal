#!/usr/bin/env python3
"""Rebuild the problem index table inside README.md.

Run from the repo root:

    python3 tools/update_index.py

Every folder in the repo root named like 0001-two-sum is one problem. The
script reads the front-matter block at the top of that folder's notes.md and
rewrites the table between the BEGIN/END markers in README.md, sorted by
problem number. Folders that do not match the naming pattern, or that have no
solution.c yet, are skipped.

Solutions are C now: solution.c is the real thing and gets linked from the
index. A leftover solution.py still counts, so an old Python solution keeps
showing up until it is ported, but the row links whichever file was found.
"""

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
README = ROOT / "README.md"

# Checked in this order: C first, Python kept as a fallback.
SOLUTION_NAMES = ("solution.c", "solution.py")

BEGIN_MARKER = "<!-- BEGIN PROBLEM INDEX -->"
END_MARKER = "<!-- END PROBLEM INDEX -->"

FOLDER_RE = re.compile(r"^(\d{4})-([a-z0-9]+(?:-[a-z0-9]+)*)$")
LEETCODE_URL_RE = re.compile(r"https?://leetcode\.com/problems/[A-Za-z0-9_\-/]+")
SMALL_WORDS = {
    "a", "an", "and", "as", "at", "by", "for", "in", "of", "on", "or",
    "the", "to", "with",
}


def title_from_slug(slug):
    """best-time-to-buy-and-sell-stock -> Best Time to Buy and Sell Stock"""
    words = slug.split("-")
    parts = []
    for index, word in enumerate(words):
        if word in SMALL_WORDS and index > 0:
            parts.append(word)
        else:
            parts.append(word[:1].upper() + word[1:])
    return " ".join(parts)


def parse_front_matter(text):
    """Return the key: value pairs from a --- fenced block at the top of text."""
    lines = text.splitlines()
    index = 0
    while index < len(lines) and not lines[index].strip():
        index += 1
    if index >= len(lines) or lines[index].strip() != "---":
        return {}

    meta = {}
    for line in lines[index + 1:]:
        stripped = line.strip()
        if stripped == "---":
            break
        key, separator, value = stripped.partition(":")
        if separator and key.strip():
            meta[key.strip().lower()] = value.strip()
    return meta


def collect_problems():
    """Scan the repo root and return (problems, warnings)."""
    problems = []
    warnings = []

    for path in sorted(ROOT.iterdir()):
        if not path.is_dir() or path.name.startswith(".") or path.name == "tools":
            continue

        match = FOLDER_RE.match(path.name)
        if not match:
            if any((path / name).exists() for name in SOLUTION_NAMES):
                warnings.append(
                    "skipped %s: folder name should look like 0042-trapping-rain-water"
                    % path.name
                )
            continue

        solution = next(
            (name for name in SOLUTION_NAMES if (path / name).exists()), None
        )
        if solution is None:
            warnings.append("skipped %s: no solution.c yet" % path.name)
            continue

        notes_path = path / "notes.md"
        notes = notes_path.read_text(encoding="utf-8") if notes_path.exists() else ""
        meta = parse_front_matter(notes)

        slug = match.group(2)
        url_match = LEETCODE_URL_RE.search(notes)
        problems.append(
            {
                "number": int(match.group(1)),
                "folder": path.name,
                "title": meta.get("title") or title_from_slug(slug),
                "topic": meta.get("topic", ""),
                "date": meta.get("date", ""),
                "url": meta.get("leetcode") or (url_match.group(0) if url_match else ""),
                "solution": solution,
            }
        )

    problems.sort(key=lambda problem: (problem["number"], problem["folder"]))
    return problems, warnings


def table_cell(value, fallback="-"):
    """Make one value safe for a markdown table cell."""
    text = " ".join(str(value).split())
    if not text:
        return fallback
    return text.replace("|", "\\|")


def render_table(problems):
    lines = [
        "| Number | Problem | Topic | Date | Solution |",
        "| --- | --- | --- | --- | --- |",
    ]
    for problem in problems:
        title = table_cell(problem["title"])
        if problem["url"]:
            problem_cell = "[%s](%s)" % (title, problem["url"])
        else:
            problem_cell = title
        lines.append(
            "| %04d | %s | %s | %s | [%s](%s/%s) |"
            % (
                problem["number"],
                problem_cell,
                table_cell(problem["topic"]),
                table_cell(problem["date"]),
                problem["solution"],
                problem["folder"],
                problem["solution"],
            )
        )
    return "\n".join(lines)


def row_numbers(block):
    """Problem numbers already listed in an existing table block."""
    numbers = set()
    for line in block.splitlines():
        line = line.strip()
        if not line.startswith("|"):
            continue
        first_cell = line.strip("|").split("|")[0].strip()
        if first_cell.isdigit():
            numbers.add(int(first_cell))
    return numbers


def main():
    if not README.exists():
        print("error: %s not found" % README, file=sys.stderr)
        return 2

    problems, warnings = collect_problems()
    for warning in warnings:
        print("warning: %s" % warning, file=sys.stderr)

    text = README.read_text(encoding="utf-8")
    if BEGIN_MARKER not in text or END_MARKER not in text:
        print(
            "error: README.md needs both index markers:\n  %s\n  %s"
            % (BEGIN_MARKER, END_MARKER),
            file=sys.stderr,
        )
        return 2

    start = text.index(BEGIN_MARKER) + len(BEGIN_MARKER)
    try:
        end = text.index(END_MARKER, start)
    except ValueError:
        print("error: END marker comes before BEGIN marker in README.md", file=sys.stderr)
        return 2

    old_block = text[start:end]
    new_block = "\n" + render_table(problems) + "\n"

    print("found %d problem folder%s" % (len(problems), "" if len(problems) == 1 else "s"))
    for problem in problems:
        print("  %04d  %s" % (problem["number"], problem["title"]))

    if old_block.strip() == new_block.strip():
        print("README.md is already up to date, nothing to write")
        return 0

    README.write_text(text[:start] + new_block + text[end:], encoding="utf-8")

    old_numbers = row_numbers(old_block)
    new_numbers = row_numbers(new_block)
    for number in sorted(new_numbers - old_numbers):
        print("  + %04d added to the index" % number)
    for number in sorted(old_numbers - new_numbers):
        print("  - %04d removed from the index" % number)
    if old_numbers & new_numbers:
        print("  %d row%s rewritten in place" % (len(old_numbers & new_numbers), "" if len(old_numbers & new_numbers) == 1 else "s"))

    print(
        "README.md updated: %d row%s in the index"
        % (len(new_numbers), "" if len(new_numbers) == 1 else "s")
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
