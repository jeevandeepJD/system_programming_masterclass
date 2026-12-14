#!/usr/bin/env python3
"""Render interview/intel-os-dec9/intel-os-dec9.md into the full PDF and one PDF per day."""
import re, pathlib, markdown
from weasyprint import HTML, CSS

base = pathlib.Path(__file__).resolve().parent.parent / "interview" / "intel-os-dec9"
md = (base / "intel-os-dec9.md").read_text()

css = CSS(string="""
@page { size: A4; margin: 16mm 15mm 18mm 15mm;
  @bottom-center { content: "Intel OS interview · 18 Dec 2026 · " counter(page);
    font-family: "DejaVu Serif"; font-size: 7.5pt; color: #888; } }
body { font-family: "DejaVu Sans"; font-size: 8.6pt; line-height: 1.45; color: #222; }
h1 { color: #1f4e8c; font-size: 15pt; border-bottom: 2px solid #1f4e8c; padding-bottom: 3pt; margin: 0 0 8pt; }
h2 { color: #1f4e8c; font-size: 10.5pt; border-bottom: 0.5pt solid #ccc; padding-bottom: 2pt; margin: 12pt 0 5pt; }
p, li { margin: 0 0 5pt; }
ul { padding-left: 14pt; margin: 0 0 6pt; }
code { font-family: "DejaVu Sans Mono"; font-size: 7.2pt; background: #f0f0f0; padding: 0 2pt; border-radius: 2pt; }
blockquote { margin: 4pt 0 6pt; padding: 3pt 8pt; border-left: 2pt solid #1f4e8c; background: #f5f8fc; }
hr { display: none; }
h3 { color: #1f4e8c; font-size: 9.2pt; margin: 9pt 0 4pt; }
pre { background: #f4f4f4; border-left: 2pt solid #999; padding: 4pt 6pt; margin: 4pt 0 7pt; white-space: pre-wrap; }
pre code { background: none; padding: 0; font-size: 7pt; }
table { border-collapse: collapse; margin: 4pt 0 8pt; width: 100%; }
th, td { border: 0.5pt solid #bbb; padding: 2pt 4pt; text-align: left; vertical-align: top; }
th { background: #e8eef6; }
""")


def fix_lists(t):
    out, lr = [], re.compile(r"^\s*([-*+]|\d+\.)\s+")
    for line in t.split("\n"):
        if lr.match(line) and out and out[-1].strip() and not lr.match(out[-1]):
            out.append("")
        out.append(line)
    return "\n".join(out)


def render(text, name, out=None):
    body = markdown.markdown(fix_lists(text), extensions=["extra", "sane_lists"])
    html = f'<!DOCTYPE html><html><head><meta charset="utf-8"><title>{name}</title></head><body>{body}</body></html>'
    if out is None:
        out = base / f"{name}.pdf" if name == "intel-os-dec9" else base / "daily" / f"{name}.pdf"
    HTML(string=html).write_pdf(out, stylesheets=[css])


parts = [p for p in re.split(r"(?m)^(?=# )", md) if p.strip()]
names = ["00-how-to-use", "01-wed-2-dec-os-fundamentals", "02-thu-3-dec-c-and-kernel", "03-fri-4-dec-debugging",
         "04-sat-5-dec-sev-snp", "05-sun-6-dec-pstate", "06-mon-7-dec-memory", "07-tue-8-dec-mock",
         "08-thu-10-dec-diagnostic", "09-fri-11-dec-his-domain", "10-sat-12-dec-repair-1", "11-sun-13-dec-repair-2-mock-2",
         "12-mon-14-dec-his-commits", "13-tue-15-dec-intel-rehearsal", "14-wed-16-dec-last-repairs", "15-thu-17-dec-light", "16-three-stories"]
assert len(parts) == len(names), len(parts)
for text, name in zip(parts, names):
    render(text.strip().rstrip("-").strip() + "\n", name)
render(md, "intel-os-dec9")
for note in sorted((base / "notes").glob("*.md")):
    render(note.read_text(), note.stem, note.with_suffix(".pdf"))
print("ok")
