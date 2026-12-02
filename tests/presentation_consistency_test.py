#!/usr/bin/env python3
# Projekt: Vier Gewinnt | Gym Edition
# Datei:   tests/presentation_consistency_test.py
# Autor:   Julian Krauß
# Schule:  Bernd-Blindow-Schule Ravensburg
# Klasse:  ITA25/9
# Fach:    Programmiertechnik (C++)
# Lehrer:  Dr. Litera
# Stand:   12.11.2026 (Dokumentation)
# Aufgabe: Prüft die Konsistenz der Präsentationsunterlagen.
# ------------------------------------------------------------

"""Cross-check the current 8-slide milestone PPTX and PDF.

The files are independently generated from one slide definition. This test
checks that both carry the same visible text and contiguous 10-minute timings.
It does not claim to measure a spoken presentation or verify classroom display.
"""
from __future__ import annotations

from pathlib import Path
import re
import sys
import unicodedata

import fitz
from pptx import Presentation

ROOT = Path(__file__).resolve().parents[1]
PRESENTATION = ROOT / "praesentation/Vier_Gewinnt_Meilenstein_10_Minuten.pptx"
PDF = ROOT / "praesentation/Vier_Gewinnt_Meilenstein_10_Minuten.pdf"
SELECTED = ROOT / "milestones/2026-12-02/Vier_Gewinnt_Einzelpraesentation_2026-12-02_V7.2.pptx"
TIME = re.compile(r"(\d{2}):(\d{2})\s*[–-]\s*(\d{2}):(\d{2})")


def compact(text: str) -> str:
    return " ".join(unicodedata.normalize("NFKC", text).split())


def minutes_and_seconds(mm: str, ss: str) -> int:
    sec = int(ss)
    if sec >= 60:
        raise AssertionError("Invalid slide timing seconds")
    return int(mm) * 60 + sec


def validate_selected() -> None:
    import zipfile
    with zipfile.ZipFile(SELECTED) as archive:
        if archive.testzip() is not None:
            raise AssertionError("V7.2: invalid ZIP member")
    deck = Presentation(SELECTED)
    if len(deck.slides) != 10:
        raise AssertionError("V7.2: expected 10 core slides including agenda and KI prompts")
    for i, slide in enumerate(deck.slides, 1):
        visible = " ".join(shape.text for shape in slide.shapes if shape.has_text_frame)
        if "19.11.2026" in visible or "17.11.2026" in visible:
            raise AssertionError(f"V7.2: stale date on slide {i}")
        notes = slide.notes_slide.notes_text_frame
        if notes is None or not notes.text.strip():
            raise AssertionError(f"V7.2: missing notes on slide {i}")
        if i == 1 and ("02.12.2026" not in visible or "Herr Funke" not in visible):
            raise AssertionError("V7.2: missing confirmed date or teacher")
        if i == 2 and ("Agenda" not in visible or "Live-Demo" not in visible or "Objektorientierter Aufbau" not in visible):
            raise AssertionError("V7.2: agenda must directly follow cover")
        if i == 5 and ("return nextRow_[column];" not in visible or "for (int row = rows_ - 1" in visible):
            raise AssertionError("V7.2: gravity slide must match current cached next-row algorithm")
        expected_times = ["00:00–00:30","00:30–00:50","00:50–02:10","02:10–03:05","03:05–04:00","04:00–04:55","04:55–05:40","05:40–07:50","07:50–08:25","08:25–08:50"]
        if i <= 10 and expected_times[i - 1] not in notes.text:
            raise AssertionError(f"V7.2: incorrect speaker timing on {i}")
        required = {1: ("M1 + M2 + M3",), 3: ("Meilenstein 1", "Product Backlog", "UML", "GitHub", "Menü-Prototyp"), 4: ("Klassenentwurf", "Grundversion"), 6: ("GEWINNERKENNUNG", "vollem Feld"), 7: ("REMIS", "isFull()", "42"), 8: ("MENÜ (M1)", "M3-TEST", "42 legale Züge", "Originaltests"), 9: ("KI-PROMPTS", "FR-16", "P-06", "P-04", "Originalauszug", "rekonstruiert"), 10: ("M1", "M2", "M3", "Remis")}
        if any(term not in visible for term in required.get(i, ())):
            raise AssertionError(f"V7.2 M1/M2/M3: missing content on slide {i}")
        if i <= 10 and f"{i:02d} / 10" not in visible:
            raise AssertionError(f"V7.2: invalid slide numbering on slide {i}")
        if "FEEDBACK · OPTIONAL" in visible:
            raise AssertionError("Optional feedback must not appear in the active deck")
    print("Selected V7.2: ZIP integrity, date, teacher, agenda, 10 slides and notes verified.")


def validate_motion() -> None:
    import zipfile
    import xml.etree.ElementTree as ET

    p = "http://schemas.openxmlformats.org/presentationml/2006/main"
    mc = "http://schemas.openxmlformats.org/markup-compatibility/2006"
    p14 = "http://schemas.microsoft.com/office/powerpoint/2010/main"
    p159 = "http://schemas.microsoft.com/office/powerpoint/2015/09/main"
    r = "http://schemas.openxmlformats.org/officeDocument/2006/relationships"
    rel = "http://schemas.openxmlformats.org/package/2006/relationships"
    expected = [
        ("fade", 700), ("morph", 1100), ("morph", 850), ("morph", 950),
        ("wipe", 650), ("morph", 900), ("morph", 850), ("push", 700),
        ("morph", 850), ("morph", 1100),
    ]
    with zipfile.ZipFile(SELECTED) as archive:
        presentation = ET.fromstring(archive.read("ppt/presentation.xml"))
        rels = ET.fromstring(archive.read("ppt/_rels/presentation.xml.rels"))
        targets = {node.attrib["Id"]: node.attrib["Target"]
                   for node in rels.findall(f"{{{rel}}}Relationship")}
        ids = presentation.find(f"{{{p}}}sldIdLst")
        if ids is None or len(ids) != len(expected):
            raise AssertionError("V7.2 motion: incorrect slide order/count")
        for i, (entry, (effect, duration)) in enumerate(zip(ids, expected), 1):
            target = targets[entry.attrib[f"{{{r}}}id"]]
            root = ET.fromstring(archive.read("ppt/" + target))
            alt = root.findall(f"{{{mc}}}AlternateContent")
            if len(alt) != 1:
                raise AssertionError(f"V7.2 motion: missing transition on slide {i}")
            choice = alt[0].find(f"{{{mc}}}Choice")
            fallback = alt[0].find(f"{{{mc}}}Fallback")
            if choice is None or fallback is None:
                raise AssertionError(f"V7.2 motion: invalid compatibility wrapper on {i}")
            modern = choice.find(f"{{{p}}}transition")
            legacy = fallback.find(f"{{{p}}}transition")
            if modern is None or legacy is None:
                raise AssertionError(f"V7.2 motion: missing transition branch on {i}")
            if modern.get(f"{{{p14}}}dur") != str(duration):
                raise AssertionError(f"V7.2 motion: incorrect duration on {i}")
            for transition in (modern, legacy):
                if transition.get("advClick") != "1" or "advTm" in transition.attrib:
                    raise AssertionError(f"V7.2 motion: slide {i} must advance manually")
            if effect == "morph":
                morph = modern.find(f"{{{p159}}}morph")
                if morph is None or morph.get("option") != "byObject" or legacy.find(f"{{{p}}}fade") is None:
                    raise AssertionError(f"V7.2 motion: invalid morph/fallback on {i}")
            else:
                for transition in (modern, legacy):
                    node = transition.find(f"{{{p}}}{effect}")
                    if node is None:
                        raise AssertionError(f"V7.2 motion: missing {effect} on {i}")
                    if effect == "wipe" and node.get("dir") != "d":
                        raise AssertionError("V7.2 motion: incorrect wipe direction")
                    if effect == "push" and node.get("dir") != "l":
                        raise AssertionError("V7.2 motion: incorrect push direction")
            logo_names = [el.get("name") for el in root.iter(f"{{{p}}}cNvPr")]
            if logo_names.count("!!Bernd-Blindow-Schullogo ORIGINAL") != 1:
                raise AssertionError(f"V7.2 motion: morph logo match missing on {i}")
    print("Selected V7.2: 10 transitions, seven native Morph effects with fade fallback, manual advance, logo match verified.")


def validate_navigation_and_support() -> None:
    import zipfile
    import xml.etree.ElementTree as ET
    a = "http://schemas.openxmlformats.org/drawingml/2006/main"
    r = "http://schemas.openxmlformats.org/officeDocument/2006/relationships"
    rel = "http://schemas.openxmlformats.org/package/2006/relationships"
    with zipfile.ZipFile(SELECTED) as archive:
        # Keep every original image byte-identical.
        media = {"ppt/media/image1.png":1343250844,"ppt/media/image3.png":3712876746,"ppt/media/image2.png":575745818}
        for path, crc in media.items():
            assert archive.getinfo(path).CRC == crc, path
        assert "ppt/slides/slide9.xml" not in archive.namelist(), "Obsolete feedback slide still packaged"
        for num in (1, 2, 3, 4, 5, 6, 7, 8, 10, 11):
            root = ET.fromstring(archive.read(f"ppt/slides/slide{num}.xml"))
            relationships = ET.fromstring(archive.read(f"ppt/slides/_rels/slide{num}.xml.rels"))
            targets = {node.attrib["Id"]: node.attrib["Target"] for node in relationships}
            jumps = [node for node in root.iter(f"{{{a}}}hlinkClick") if node.get("action") == "ppaction://hlinksldjump"]
            expected = ["slide2.xml", "slide3.xml", "slide4.xml", "slide5.xml", "slide7.xml", "slide11.xml"] if num == 10 else ["slide10.xml"]
            assert [targets[node.attrib[f"{{{r}}}id"]] for node in jumps] == expected, num
            if num == 11:
                prompt_links = [node for node in root.iter(f"{{{a}}}hlinkClick") if node.get(f"{{{r}}}id") == "rId98"]
                assert len(prompt_links) == 1 and targets["rId98"].endswith("/docs/schule/KI_PROMPT_DOKUMENTATION.md"), "KI register link missing"
    support = SELECTED.parent / "unterlagen"
    for name, count, keywords in (
        ("01_Sprechkarten.pdf", 4, ("M1", "Product Backlog", "Remis", "05:40", "P-06", "08:25")),
        ("02_Klassenhandout.pdf", 1, ("M1", "Product Backlog", "M2", "M3", "Remis", "42", "FR-16", "P-06")),
        ("03_Codeerklaerung_Fachgespraech.pdf", 4, ("M1", "Product Backlog", "TurnResult::Draw", "isFull()", "42", "P-06")),
        ("04_Live_Demo_Checkliste.pdf", 1, ("05:40", "07:50", "08:25", "M1", "M3", "KI-Folie")),
    ):
        with fitz.open(support / name) as doc:
            assert len(doc) == count, name
            combined = compact(" ".join(page.get_text() for page in doc))
            missing = [keyword for keyword in keywords if compact(keyword) not in combined]
            assert not missing, f"{name}: missing {missing}"
            for page in doc:
                assert page.get_images(), f"School logo missing: {name}"
                for block in page.get_text("blocks"):
                    if block[6] == 0:
                        assert 0 <= block[0] <= block[2] <= page.rect.width + 1, (name, block)
                        assert 0 <= block[1] <= block[3] <= page.rect.height + 1, (name, block)
    print("M1/M2/M3: clickable agenda, return navigation, original media and four synchronized PDFs verified.")


def validate() -> None:
    validate_selected()
    validate_motion()
    validate_navigation_and_support()
    slides = Presentation(PRESENTATION)
    with fitz.open(PDF) as pdf:
        if len(slides.slides) != 8 or len(pdf) != 8:
            raise AssertionError("Current presentation must have exactly eight slides/pages")
        end_previous = 0
        slide_count = 0
        for index, (slide, page) in enumerate(zip(slides.slides, pdf), 1):
            slide_count += 1
            text_items = [compact(shape.text) for shape in slide.shapes
                          if shape.has_text_frame and shape.text.strip()]
            pdf_text = compact(page.get_text("text"))
            if len(text_items) < 6 or len(pdf_text) < 100:
                raise AssertionError(f"Slide {index}: unexpectedly little visible content")
            for item in text_items:
                if item not in pdf_text:
                    raise AssertionError(
                        f"Slide {index}: PPTX text missing from PDF: {item[:90]!r}"
                    )
            notes_frame = slide.notes_slide.notes_text_frame
            if notes_frame is None or len(notes_frame.text.strip()) < 120:
                raise AssertionError(f"Slide {index}: speaker notes missing or too short")
            timing_matches = [TIME.search(t) for t in text_items]
            timing_matches = [m for m in timing_matches if m is not None]
            if len(timing_matches) != 1:
                raise AssertionError(f"Slide {index}: expected one clear time range")
            mm_start, ss_start, mm_end, ss_end = timing_matches[0].groups()
            start = minutes_and_seconds(mm_start, ss_start)
            end = minutes_and_seconds(mm_end, ss_end)
            if start != end_previous or end <= start:
                raise AssertionError(f"Slide {index}: discontinuous or invalid timing")
            end_previous = end
            for shape in slide.shapes:
                if shape.left < 0 or shape.top < 0:
                    raise AssertionError(f"Slide {index}: negative position")
                if shape.left + shape.width > slides.slide_width + 20000:
                    raise AssertionError(f"Slide {index}: text or graphic extends right")
                if shape.top + shape.height > slides.slide_height + 20000:
                    raise AssertionError(f"Slide {index}: text or graphic extends below")
            for block in page.get_text("blocks"):
                if block[6] != 0:  # text blocks only
                    continue
                x0, y0, x1, y1 = block[:4]
                if x0 < -1 or y0 < -1 or x1 > page.rect.width + 1 or y1 > page.rect.height + 1:
                    raise AssertionError(f"Slide {index}: PDF text outside page")
        if slide_count != 8 or end_previous != 600:
            raise AssertionError(f"Expected 600 seconds in 8 consecutive slides, got {end_previous}")
        print("PPTX/PDF: eight content-matched slides, speaker notes, "
              "no off-page objects, and contiguous timing from 00:00 to 10:00.")


if __name__ == "__main__":
    try:
        validate()
    except Exception as error:
        print(f"Presentation consistency failed: {error}", file=sys.stderr)
        raise SystemExit(1)
