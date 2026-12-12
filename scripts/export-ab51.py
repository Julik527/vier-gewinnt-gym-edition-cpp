#!/usr/bin/env python3
"""Build review copies of the AB51 PowerPoint and printable handout from tracked sources."""
from html import escape
from html.parser import HTMLParser
from pathlib import Path
import re
import hashlib

import fitz
from pptx import Presentation
from pptx.dml.color import RGBColor
from pptx.util import Inches, Pt
from reportlab.lib import colors
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib.enums import TA_LEFT
from reportlab.lib.pagesizes import A4
from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "dist" / "ab51"
NAVY = "0B1528"
GOLD = "C5A05C"

class SlideSource(HTMLParser):
    def __init__(self):
        super().__init__()
        self.slides = []
        self.slide = None
        self.field = None
    def handle_starttag(self, tag, attrs):
        if tag == "section":
            self.slide = {"small": "", "h1": "", "h2": "", "li": []}
        if self.slide is not None and tag in ("small", "h1", "h2", "li"):
            self.field = tag
            if tag == "li":
                self.slide["li"].append("")
    def handle_data(self, data):
        if self.slide is None or self.field is None:
            return
        if self.field == "li":
            self.slide["li"][-1] += data
        else:
            self.slide[self.field] += data
    def handle_endtag(self, tag):
        if tag == self.field:
            self.field = None
        if tag == "section" and self.slide is not None:
            self.slides.append(self.slide)
            self.slide = None

def textbox(slide, x, y, w, h, text, size, color, bold=False):
    box = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    tf = box.text_frame
    tf.word_wrap = True
    p = tf.paragraphs[0]
    p.text = text
    p.font.name = "Arial"
    p.font.size = Pt(size)
    p.font.bold = bold
    p.font.color.rgb = RGBColor.from_string(color)
    return box

def export_slides():
    source = SlideSource()
    source.feed((ROOT / "praesentation/ABSCHLUSS_AB51.html").read_text(encoding="utf-8"))
    if len(source.slides) != 12:
        raise ValueError("Expected 12 slides")
    deck = Presentation()
    deck.slide_width = Inches(13.333)
    deck.slide_height = Inches(7.5)
    for data in source.slides:
        if not all(data.values()) or len(data["li"]) > 4:
            raise ValueError("Incomplete or overly dense slide")
        slide = deck.slides.add_slide(deck.slide_layouts[6])
        fill = slide.background.fill
        fill.solid()
        fill.fore_color.rgb = RGBColor.from_string(NAVY)
        textbox(slide, .65, .35, 12, .5, data["small"], 15, GOLD)
        textbox(slide, .65, 1, 12, 1, data["h1"], 36, "FFFFFF", True)
        textbox(slide, .65, 2, 12, .7, data["h2"], 24, GOLD)
        for i, item in enumerate(data["li"]):
            textbox(slide, .85, 2.85 + .99*i, 11.6, .95, "• " + item, 22, "F5F7FB")
    dest = OUT / "AB51_Abschlusspraesentation.pptx"
    deck.save(dest)
    reopened = Presentation(dest)
    assert len(reopened.slides) == 12
    for slide, data in zip(reopened.slides, source.slides):
        actual = "\n".join(s.text for s in slide.shapes if s.has_text_frame)
        assert all(t in actual for t in [data["h1"], data["h2"], *data["li"]])

def plain_markdown(text):
    text = re.sub(r"\[([^\]]+)\]\(([^)]+)\)", r"\1", text)
    return text.replace("**", "").replace("`", "").replace("→", "->").replace("≠", "!=")

def export_handout():
    source = (ROOT / "docs/schule/HANDOUT_AUFGABENBLATT_51.md").read_text(encoding="utf-8")
    styles = getSampleStyleSheet()
    body = ParagraphStyle("ABBody", parent=styles["BodyText"], fontName="Helvetica", fontSize=10,
                          leading=14, spaceAfter=6, textColor=colors.HexColor("#142035"))
    heading = ParagraphStyle("ABHeading", parent=styles["Heading2"], fontSize=13,
                             leading=16, textColor=colors.HexColor("#142035"), spaceBefore=9, spaceAfter=5)
    title = ParagraphStyle("ABTitle", parent=styles["Title"], alignment=TA_LEFT,
                           fontSize=21, leading=24, textColor=colors.HexColor("#142035"))
    flow = []
    lines = source.splitlines()
    i = 0
    while i < len(lines):
        line = lines[i].strip()
        i += 1
        if not line:
            continue
        if line.startswith("|"):
            rows = []
            while True:
                cells = [c.strip() for c in line.strip("|").split("|")]
                if not all(re.fullmatch(r":?-+:?", c) for c in cells):
                    rows.append([Paragraph(escape(plain_markdown(c)), body) for c in cells])
                if i == len(lines) or not lines[i].strip().startswith("|"):
                    break
                line = lines[i].strip()
                i += 1
            if rows:
                widths = [125, 365] if len(rows[0]) == 2 else [490/len(rows[0])]*len(rows[0])
                t = Table(rows, colWidths=widths, repeatRows=1, hAlign="LEFT")
                t.setStyle(TableStyle([("BACKGROUND",(0,0),(-1,0),colors.HexColor("#E2E9F1")),
                                       ("ROWBACKGROUNDS",(0,1),(-1,-1),[colors.white,colors.HexColor("#F3F6FA")]),
                                       ("VALIGN",(0,0),(-1,-1),"TOP"),
                                       ("BOTTOMPADDING",(0,0),(-1,-1),5)]))
                flow.extend([t,Spacer(1,8)])
        elif line.startswith("#"):
            level = len(line) - len(line.lstrip("#"))
            flow.append(Paragraph(escape(plain_markdown(line.lstrip("#").strip())), title if level == 1 else heading))
        else:
            flow.append(Paragraph(escape(plain_markdown(line)), body))
    dest = OUT / "AB51_Handout.pdf"
    def footer(canvas, doc):
        canvas.setStrokeColor(colors.HexColor("#C5A05C"))
        canvas.line(48, 37, A4[0]-48, 37)
        canvas.setFont("Helvetica", 8)
        canvas.drawString(48, 25, "JK AXIS | Aufgabenblatt 51 | Prüffassung")
        canvas.drawRightString(A4[0]-48, 25, str(doc.page))
    doc = SimpleDocTemplate(str(dest), pagesize=A4, leftMargin=50, rightMargin=50,
                            topMargin=46, bottomMargin=50)
    doc.build(flow, onFirstPage=footer, onLaterPages=footer)
    with fitz.open(dest) as pdf:
        assert 1 <= len(pdf) <= 6
        text = "\n".join(page.get_text() for page in pdf)
        for word in ("Projektziel" if "Projektziel" in source else "Ziel", "Highscore", "GitHub", "KI", "Gewinnprüfung"):
            assert word in text, word
        for page in pdf:
            for x0,y0,x1,y1,*_ in page.get_text("blocks"):
                assert 0 <= x0 <= x1 <= page.rect.width + 1 and 0 <= y0 <= y1 <= page.rect.height + 1

def main():
    OUT.mkdir(parents=True, exist_ok=True)
    export_slides()
    export_handout()
    names = ["AB51_Abschlusspraesentation.pptx", "AB51_Handout.pdf"]
    (OUT / "SHA256SUMS.txt").write_text("".join(
        f"{hashlib.sha256((OUT/name).read_bytes()).hexdigest()}  {name}\n" for name in names), encoding="ascii")
    print("AB51 export: 12 slides, PDF text and SHA-256 verified; visual and personal checks remain open.")

if __name__ == "__main__":
    main()
