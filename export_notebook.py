import re
import textwrap
from html import escape
from pathlib import Path


ROOT = Path(__file__).parent
OUTPUT = ROOT / "icpc_notebook.html"
SECTIONS = [
    ("00_base_template", "Base template"),
    ("01_MATH_NUMBER_THEORY", "Math & Number Theory"),
    ("02_DATA_STRUCTURES", "Data Structures"),
    ("03_GRAPHS", "Graphs"),
    ("04_STRING_ALGORITHMS", "String Algorithms"),
    ("05_ADVANCED_TOPICS", "Advanced Topics"),
]

# Patterns to detect algorithm header comments inside .cpp files:
#   // N. ALGORITHM NAME           (e.g. "// 1. DSU (DISJOINT SET UNION)")
#   // ---------- Name ----------  (e.g. "// ---------- Sieve ----------")
#   // ========== Name ==========  (e.g. "// ==================== Fenwick Tree (BIT) ====================")
HEADER_PATTERNS = [
    re.compile(r"^\s*//\s*\d+\.\s*(.+?)\s*$"),
    re.compile(r"^\s*//\s*-{3,}\s*(.+?)\s*-{3,}\s*$"),
    re.compile(r"^\s*//\s*={3,}\s*(.+?)\s*={3,}\s*$"),
]


def is_header(line: str) -> str | None:
    """If *line* is an algorithm header comment, return the algorithm name."""
    for pat in HEADER_PATTERNS:
        m = pat.match(line)
        if m:
            name = m.group(1).strip()
            if len(name) < 2:
                return None
            lower = name.lower()
            if any(kw in lower for kw in ("ví dụ", "vi du", "cách gọi", "cach goi", "example")):
                return None
            return name
    return None


def render_code_with_badges(code: str, counter: int) -> tuple[str, list[str], int]:
    """Split source code at header comments, inserting numbered badges.

    Returns (html_string, list_of_algorithm_names, next_counter).
    """
    lines = code.splitlines(keepends=True)
    algorithms: list[str] = []
    seen: set[str] = set()
    chunks: list[str] = []  # list of HTML fragments
    buf: list[str] = []     # current accumulator of plain code lines

    def flush_buf():
        if buf:
            rendered_lines = []
            for line in "".join(buf).splitlines():
                if len(line) <= 80:
                    rendered_lines.append(line)
                    continue
                leading = re.match(r"^\s*", line).group()
                wrapped = textwrap.wrap(
                    line,
                    width=80,
                    initial_indent="",
                    subsequent_indent=leading + "    ",
                    break_long_words=True,
                    break_on_hyphens=False,
                )
                rendered_lines.extend(wrapped or [""])
            chunks.append(f'<pre><code>{escape(chr(10).join(rendered_lines))}</code></pre>')
            buf.clear()

    for line in lines:
        name = is_header(line)
        if name and name not in seen:
            seen.add(name)
            # flush any code before this header
            flush_buf()
            algo_id = f"algo-{counter}"
            chunks.append(
                f'<div class="algo-badge" id="{algo_id}">'
                f'<span class="badge-num">{counter}</span>'
                f'</div>'
            )
            algorithms.append(name)
            counter += 1
            buf.append(line)  # the comment line itself stays in the code
        else:
            buf.append(line)

    flush_buf()
    return "\n".join(chunks), algorithms, counter


def make_section(folder: str, title: str, counter: int) -> tuple[str, list[str], int]:
    """Build HTML for one section.

    Returns (html, list_of_algorithm_names, next_counter).
    """
    source = ROOT / folder
    files = sorted(source.glob("*.cpp"))
    section_id = folder.lower().replace("_", "-")
    all_algorithms: list[str] = []
    blocks = [
        f'<section class="section" id="{section_id}"><h1>{escape(title)}</h1>'
    ]
    for file in files:
        file_id = f"{section_id}-{file.stem.lower()}"
        code = file.read_text(encoding="utf-8")
        blocks.append(f'<h2 id="{file_id}">{escape(file.name)}</h2>')
        rendered, algos, counter = render_code_with_badges(code, counter)
        blocks.append(rendered)
        all_algorithms.extend(algos)
    blocks.append("</section>")
    return "\n".join(blocks), all_algorithms, counter


def main() -> None:
    section_html = []
    appendix_data: list[tuple[str, list[str]]] = []
    counter = 1

    for folder, title in SECTIONS:
        html, algos, counter = make_section(folder, title, counter)
        section_html.append(html)
        if algos:
            appendix_data.append((title, algos))

    # Build appendix index grouped by section, numbered sequentially
    appendix_parts = []
    num = 1
    for title, algorithms in appendix_data:
        items = []
        for algo in algorithms:
            items.append(
                f'<li>'
                f'<span class="idx-num">{num}</span>'
                f'<a href="#algo-{num}">{escape(algo)}</a>'
                f'</li>'
            )
            num += 1
        appendix_parts.append(
            f"<h2>{escape(title)}</h2>\n<ul class=\"algo-list\">{''.join(items)}</ul>"
        )
    appendix_html = "\n".join(appendix_parts)
    sections = "\n".join(section_html)

    html = f"""<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<title>ICPC Team Notebook</title>
<style>
@page {{
  size: A4 landscape;
  margin: 8mm;
}}
* {{ box-sizing: border-box; }}
body {{
  color: #111;
  font-family: "Cascadia Mono", "Consolas", monospace;
  font-size: 10pt;
  line-height: 1.12;
  margin: 0;
  -webkit-print-color-adjust: exact;
  print-color-adjust: exact;
}}
.section {{
  column-count: 2;
  column-gap: 7mm;
}}
h1 {{
  background: #000;
  color: #fff;
  column-span: all;
  font-size: 14pt;
  margin: 0 0 3mm;
  padding: 2mm;
  border-left: 12mm solid #000;
  font-family: Arial, sans-serif;
}}
h2 {{
  break-after: avoid;
  font-size: 10pt;
  margin: 4mm 0 1.5mm;
  background: #fff;
  color: #000;
  padding: 1.5mm 2mm;
  border-left: 4mm solid #000;
  font-family: Arial, sans-serif;
}}
a {{
  color: #111;
  text-decoration: none;
}}

/* ── Algorithm badge (inline in code) ── */
.algo-badge {{
  break-after: avoid;
  margin: 2.5mm 0 0;
  padding: 0;
  line-height: 1;
}}
.badge-num {{
  display: inline-block;
  background: #000;
  color: #fff;
  font-family: Arial, sans-serif;
  font-size: 11pt;
  font-weight: 900;
  min-width: 7mm;
  text-align: center;
  padding: 1mm 2mm;
  border-radius: 1mm;
}}

/* ── Appendix index ── */
.appendix {{
  break-before: page;
  column-count: 3;
  column-gap: 5mm;
  font-family: Arial, sans-serif;
  font-size: 9pt;
}}
.appendix h1 {{
  column-span: all;
  border-left: none;
  background: transparent;
  color: #111;
  border-bottom: 2px solid #111;
  font-size: 14pt;
  margin-bottom: 3mm;
}}
.appendix h2 {{
  font-size: 10pt;
  margin-top: 3mm;
  background: transparent;
  border: none;
  padding: 0;
  font-weight: bold;
}}
.algo-list {{
  list-style: none;
  margin: 1mm 0 2mm;
  padding-left: 0;
  line-height: 1.6;
}}
.algo-list li {{
  padding: 0.3mm 0;
  display: flex;
  align-items: baseline;
  gap: 1.5mm;
}}
.idx-num {{
  display: inline-block;
  background: #000;
  color: #fff;
  font-family: Arial, sans-serif;
  font-size: 8pt;
  font-weight: 900;
  min-width: 5.5mm;
  text-align: center;
  padding: 0.3mm 1mm;
  border-radius: 0.8mm;
  flex-shrink: 0;
}}

pre {{
  margin: 0;
  white-space: pre;
  overflow-x: visible;
}}
@media print {{
  .section + .section {{
    break-before: page;
  }}
  pre {{
    font: 8pt/1.1 "Cascadia Mono", "Consolas", monospace;
  }}
  pre code {{
    font: inherit;
  }}
}}
</style>
</head>
<body>
{sections}
<aside class="appendix">
<h1>Algorithm Index</h1>
{appendix_html}
</aside>
</body>
</html>
"""
    OUTPUT.write_text(html, encoding="utf-8")
    print(f"Generated: {OUTPUT}")
    print("Open the file in a browser, press Ctrl+P, choose 'Save as PDF'.")


if __name__ == "__main__":
    main()
