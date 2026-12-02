from __future__ import annotations

import re
import subprocess
from collections import defaultdict
from datetime import date, timedelta
from pathlib import Path
from statistics import median
from urllib.parse import quote

REPO_ROOT = Path(__file__).resolve().parent
README_PATH = REPO_ROOT / "README.md"
NOTES_DIR = REPO_ROOT / "notes"
NOTES_README_PATH = NOTES_DIR / "README.md"

BADGES_START = "<!-- BADGES:START -->"
BADGES_END = "<!-- BADGES:END -->"
STATS_START = "<!-- STATS:START -->"
STATS_END = "<!-- STATS:END -->"
NOTES_START = "<!-- NOTES:START -->"
NOTES_END = "<!-- NOTES:END -->"

# Folder name -> Display name (add more sites here anytime)
SITES: dict[str, str] = {
    "advent-of-code": "Advent of Code",
    "atcoder": "AtCoder",
    "codeforces": "Codeforces",
    "cses": "CSES",
    "kattis": "Kattis",
    "project-euler": "Project Euler",
}

# File extension -> Display name
LANGUAGES: dict[str, str] = {
    ".cpp": "C++",
    ".py": "Python",
    ".c": "C",
}

IGNORED_DIRS = {"inputs", "__pycache__", ".cph", ".vscode", "notes"}


def is_solution_file(rel_path: Path) -> bool:
    if len(rel_path.parts) < 2:
        return False
    if rel_path.parts[0] not in SITES:
        return False
    if rel_path.suffix not in LANGUAGES:
        return False
    return not any(part in IGNORED_DIRS for part in rel_path.parts)


def collect_counts() -> tuple[dict[str, dict[str, int]], int]:
    counts: dict[str, dict[str, int]] = defaultdict(lambda: defaultdict(int))
    total = 0

    for site_dir in SITES:
        site_path = REPO_ROOT / site_dir
        if not site_path.is_dir():
            continue
        for file_path in site_path.rglob("*"):
            if not file_path.is_file():
                continue
            rel_path = file_path.relative_to(REPO_ROOT)
            if is_solution_file(rel_path):
                lang = LANGUAGES[rel_path.suffix]
                counts[site_dir][lang] += 1
                total += 1

    return counts, total


def get_git_activity(limit: int = 5) -> tuple[dict[date, int], list[tuple[date, Path]]]:
    result = subprocess.run(
        ["git", "log", "--diff-filter=A", "--format=DATE:%cs", "--name-only"],
        cwd=REPO_ROOT,
        capture_output=True,
        text=True,
        check=True,
    )

    solves_per_day: dict[date, int] = defaultdict(int)
    recent_solves: list[tuple[date, Path]] = []
    seen_files: set[Path] = set()
    current_date: date | None = None

    for line in result.stdout.splitlines():
        line = line.strip()
        if not line:
            continue
        if line.startswith("DATE:"):
            current_date = date.fromisoformat(line.removeprefix("DATE:"))
        elif current_date is not None:
            rel_path = Path(line)
            if is_solution_file(rel_path):
                solves_per_day[current_date] += 1
                if (
                    len(recent_solves) < limit
                    and rel_path not in seen_files
                    and (REPO_ROOT / rel_path).is_file()
                ):
                    seen_files.add(rel_path)
                    recent_solves.append((current_date, rel_path))

    return solves_per_day, recent_solves


def compute_streaks(active_dates: set[date]) -> tuple[int, int]:
    if not active_dates:
        return 0, 0

    sorted_dates = sorted(active_dates)

    longest = 1
    run = 1
    for i in range(1, len(sorted_dates)):
        if sorted_dates[i] - sorted_dates[i - 1] == timedelta(days=1):
            run += 1
            longest = max(longest, run)
        else:
            run = 1

    today = date.today()
    anchor = today if today in active_dates else today - timedelta(days=1)
    current = 0
    while anchor in active_dates:
        current += 1
        anchor -= timedelta(days=1)

    return current, longest


def badge(label: str, value: str, color: str) -> str:
    safe_label = quote(label.replace("-", "--"))
    safe_value = quote(value.replace("-", "--"))
    return f"![{label}](https://img.shields.io/badge/{safe_label}-{safe_value}-{color})"


def extract_title(md_path: Path) -> str:
    for line in md_path.read_text(encoding="utf-8").splitlines():
        stripped = line.strip()
        if stripped.startswith("# "):
            return stripped.removeprefix("# ").strip()
    return md_path.stem.replace("-", " ").title()


def build_notes_index() -> tuple[str, int]:
    if not NOTES_DIR.is_dir():
        return "_No notes yet._", 0

    top_level: list[Path] = []
    by_topic: dict[str, list[Path]] = defaultdict(list)

    for md_path in sorted(NOTES_DIR.rglob("*.md")):
        if md_path == NOTES_README_PATH:
            continue
        rel = md_path.relative_to(NOTES_DIR)
        if len(rel.parts) == 1:
            top_level.append(md_path)
        else:
            by_topic[rel.parts[0]].append(md_path)

    notes_count = len(top_level) + sum(len(files) for files in by_topic.values())
    sections: list[str] = []

    if top_level:
        lines = ["### General"]
        for p in top_level:
            rel = p.relative_to(NOTES_DIR).as_posix()
            lines.append(f"* [{extract_title(p)}]({rel})")
        sections.append("\n".join(lines))

    for topic in sorted(by_topic):
        heading = topic.replace("-", " ").title()
        lines = [f"### {heading}"]
        for p in sorted(by_topic[topic]):
            rel = p.relative_to(NOTES_DIR).as_posix()
            lines.append(f"* [{extract_title(p)}]({rel})")
        sections.append("\n".join(lines))

    index_md = "\n\n".join(sections) if sections else "_No notes yet._"
    return index_md, notes_count


def build_stats_markdown(
    counts: dict[str, dict[str, int]],
    total: int,
    solves_per_day: dict[date, int],
    recent_solves: list[tuple[date, Path]],
    notes_count: int,
) -> tuple[str, str]:
    current_streak, longest_streak = compute_streaks(set(solves_per_day))
    med_per_day = median(solves_per_day.values()) if solves_per_day else 0

    badges_md = " ".join(
        [
            badge("Total Solved", str(total), "brightgreen"),
            badge("Current Streak", f"{current_streak}d", "orange"),
            badge("Longest Streak", f"{longest_streak}d", "blue"),
            badge("Median / Active Day", f"{med_per_day:g}", "purple"),
            f"[{badge('Notes', str(notes_count), 'teal')}](notes/README.md)",
        ]
    )

    langs = list(LANGUAGES.values())
    header = "| Site | " + " | ".join(langs) + " | Total |"
    sep = "| :--- | " + " | ".join(":---:" for _ in langs) + " | :---: |"

    rows = [header, sep]
    lang_totals: dict[str, int] = defaultdict(int)

    for site_dir, site_name in SITES.items():
        if site_dir not in counts:
            continue
        site_total = sum(counts[site_dir].values())
        cells = []
        for lang in langs:
            val = counts[site_dir].get(lang, 0)
            lang_totals[lang] += val
            cells.append(str(val))
        rows.append(f"| {site_name} | " + " | ".join(cells) + f" | **{site_total}** |")

    total_cells = [f"**{lang_totals[lang]}**" for lang in langs]
    rows.append("| **Total** | " + " | ".join(total_cells) + f" | **{total}** |")

    stats_sections = ["\n".join(rows)]

    if recent_solves:
        recent_rows = [
            "### Recent Solves",
            "",
            "| Date | Site | Problem | Language |",
            "| :--- | :--- | :--- | :---: |",
        ]
        for solve_date, rel_path in recent_solves:
            site = SITES[rel_path.parts[0]]
            lang = LANGUAGES[rel_path.suffix]
            link = f"[`{rel_path.stem}`]({rel_path.as_posix()})"
            recent_rows.append(
                f"| {solve_date.isoformat()} | {site} | {link} | {lang} |"
            )
        stats_sections.append("\n".join(recent_rows))

    return badges_md, "\n\n".join(stats_sections)


def replace_section(content: str, start: str, end: str, body: str) -> str:
    pattern = re.compile(rf"{re.escape(start)}.*?{re.escape(end)}", re.DOTALL)
    if not pattern.search(content):
        raise ValueError(f"Markers {start} / {end} not found")
    return pattern.sub(f"{start}\n{body}\n{end}", content)


def update_readme(badges_md: str, table_md: str) -> None:
    content = README_PATH.read_text(encoding="utf-8")
    content = replace_section(content, BADGES_START, BADGES_END, badges_md)
    content = replace_section(content, STATS_START, STATS_END, table_md)
    README_PATH.write_text(content, encoding="utf-8")


def update_notes_readme(index_md: str) -> None:
    if not NOTES_README_PATH.is_file():
        return
    content = NOTES_README_PATH.read_text(encoding="utf-8")
    updated = replace_section(content, NOTES_START, NOTES_END, index_md)
    NOTES_README_PATH.write_text(updated, encoding="utf-8")


def main() -> None:
    counts, total = collect_counts()
    solves_per_day, recent_solves = get_git_activity()
    index_md, notes_count = build_notes_index()
    badges_md, stats_md = build_stats_markdown(
        counts, total, solves_per_day, recent_solves, notes_count
    )
    update_readme(badges_md, stats_md)
    update_notes_readme(index_md)


if __name__ == "__main__":
    main()
