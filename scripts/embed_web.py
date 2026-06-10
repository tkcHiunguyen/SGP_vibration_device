from pathlib import Path

Import("env")


def _make_raw_delimiter(content: str) -> str:
    delimiter = "WEB_HTML"
    while f"){delimiter}\"" in content:
        delimiter += "_X"
    return delimiter


def generate_web_header() -> None:
    project_dir = Path(env["PROJECT_DIR"])
    html_file = project_dir / "web" / "index.html"
    css_file = project_dir / "web" / "style.css"
    js_file = project_dir / "web" / "app.js"
    vendor_dir = project_dir / "web" / "vendor"
    out_header = project_dir / "include" / "web_page.h"

    if not html_file.exists():
        raise FileNotFoundError(f"Missing source HTML: {html_file}")
    if not css_file.exists():
        raise FileNotFoundError(f"Missing source CSS: {css_file}")
    if not js_file.exists():
        raise FileNotFoundError(f"Missing source JS: {js_file}")

    html = html_file.read_text(encoding="utf-8")
    css = css_file.read_text(encoding="utf-8").strip()
    js = js_file.read_text(encoding="utf-8").strip()
    vendor_css_parts = []
    vendor_js_parts = []
    if vendor_dir.exists():
        for css_path in sorted(vendor_dir.glob("*.css")):
            vendor_css_parts.append(css_path.read_text(encoding="utf-8").strip())
        for js_path in sorted(vendor_dir.glob("*.js")):
            vendor_js_parts.append(js_path.read_text(encoding="utf-8").strip())
    vendor_css = "\n".join(part for part in vendor_css_parts if part)
    vendor_js = "\n".join(part for part in vendor_js_parts if part)

    if "/*__INLINE_CSS__*/" not in html or "/*__INLINE_JS__*/" not in html:
        raise ValueError("index.html is missing inline placeholders for CSS/JS")

    html = html.replace("/*__INLINE_CSS__*/", css)
    if "/*__INLINE_VENDOR_CSS__*/" in html:
        html = html.replace("/*__INLINE_VENDOR_CSS__*/", vendor_css or "/* vendor css not embedded */")
    if "/*__INLINE_VENDOR_JS__*/" in html:
        html = html.replace("/*__INLINE_VENDOR_JS__*/", vendor_js or "// vendor js not embedded")
    html = html.replace("/*__INLINE_JS__*/", js)
    delimiter = _make_raw_delimiter(html)

    header = (
        "#pragma once\n\n"
        "// Auto-generated from web/index.html + web/style.css + web/app.js by scripts/embed_web.py\n"
        f"static const char kWebPage[] PROGMEM = R\"{delimiter}(\n"
        f"{html}\n"
        f"){delimiter}\";\n"
    )
    out_header.write_text(header, encoding="utf-8")
    print(f"[embed_web] Generated {out_header}")


generate_web_header()
