#!/usr/bin/env python3
"""Rebuild the problem index table inside README.md.

Run from the repo root:

    python3 tools/update_index.py

Every folder in the repo root that holds a solution is one problem. A folder
named like 0001-two-sum is a LeetCode problem and is sorted by its number. A
folder with any other kebab-case name (knapsack-01) is a standalone problem,
not from LeetCode: it is listed after the numbered ones, sorted by folder name,
with "-" in the Number column. The script reads the front-matter block at the
top of that folder's notes.md and rewrites the table between the BEGIN/END
markers in README.md. Folders that have no solution file are skipped.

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
# A standalone problem: the same kebab-case slug, with no leading number.
STANDALONE_RE = re.compile(r"^[a-z0-9]+(?:-[a-z0-9]+)*$")
SEPARATOR_RE = re.compile(r"^:?-{3,}:?$")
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
        if match:
            number = int(match.group(1))
            slug = match.group(2)
        elif STANDALONE_RE.match(path.name):
            # Not from LeetCode: no number, the folder name is the slug.
            number = None
            slug = path.name
        else:
            if any((path / name).exists() for name in SOLUTION_NAMES):
                warnings.append(
                    "skipped %s: folder name should look like 0042-trapping-rain-water"
                    " or knapsack-01"
                    % path.name
                )
            continue

        solution = next(
            (name for name in SOLUTION_NAMES if (path / name).exists()), None
        )
        if solution is None:
            # A numbered folder is a problem that is not solved yet, which is
            # worth saying out loud. A plain folder without a solution is not a
            # problem at all (build/ lives here too), so it is skipped quietly.
            if match:
                warnings.append("skipped %s: no solution.c yet" % path.name)
            continue

        notes_path = path / "notes.md"
        notes = notes_path.read_text(encoding="utf-8") if notes_path.exists() else ""
        meta = parse_front_matter(notes)

        url_match = LEETCODE_URL_RE.search(notes)
        problems.append(
            {
                "number": number,
                "folder": path.name,
                "title": meta.get("title") or title_from_slug(slug),
                "topic": meta.get("topic", ""),
                "date": meta.get("date", ""),
                "url": meta.get("leetcode") or (url_match.group(0) if url_match else ""),
                "solution": solution,
            }
        )

    # Numbered problems first, by number; standalone problems after them, by
    # folder name.
    problems.sort(
        key=lambda problem: (
            problem["number"] is None,
            problem["number"] or 0,
            problem["folder"],
        )
    )
    return problems, warnings


def table_cell(value, fallback="-"):
    """Make one value safe for a markdown table cell."""
    text = " ".join(str(value).split())
    if not text:
        return fallback
    return text.replace("|", "\\|")


def problem_label(problem):
    """0001 for a numbered problem, the folder name for a standalone one."""
    if problem["number"] is None:
        return problem["folder"]
    return "%04d" % problem["number"]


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
        # A standalone problem has no number: "-" in the Number column.
        number_cell = "-" if problem["number"] is None else "%04d" % problem["number"]
        lines.append(
            "| %s | %s | %s | %s | [%s](%s/%s) |"
            % (
                number_cell,
                problem_cell,
                table_cell(problem["topic"]),
                table_cell(problem["date"]),
                problem["solution"],
                problem["folder"],
                problem["solution"],
            )
        )
    return "\n".join(lines)


def row_labels(block):
    """The label of every problem row already listed in a table block.

    Numbered rows are labelled by their number; a standalone row shows "-" in
    the Number column, so it is labelled by its problem name instead.
    """
    labels = set()
    for line in block.splitlines():
        line = line.strip()
        if not line.startswith("|"):
            continue
        cells = [cell.strip() for cell in line.strip("|").split("|")]
        if not cells or cells[0] == "Number" or SEPARATOR_RE.match(cells[0]):
            continue
        if cells[0] == "-" and len(cells) > 1:
            labels.add(cells[1])
        else:
            labels.add(cells[0])
    return labels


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
        print("  %-12s %s" % (problem_label(problem), problem["title"]))

    if old_block.strip() == new_block.strip():
        print("README.md is already up to date, nothing to write")
        return 0

    README.write_text(text[:start] + new_block + text[end:], encoding="utf-8")

    old_labels = row_labels(old_block)
    new_labels = row_labels(new_block)
    for label in sorted(new_labels - old_labels):
        print("  + %s added to the index" % label)
    for label in sorted(old_labels - new_labels):
        print("  - %s removed from the index" % label)
    if old_labels & new_labels:
        print("  %d row%s rewritten in place" % (len(old_labels & new_labels), "" if len(old_labels & new_labels) == 1 else "s"))

    print(
        "README.md updated: %d row%s in the index"
        % (len(new_labels), "" if len(new_labels) == 1 else "s")
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
