from datetime import datetime
from pathlib import Path
import re
from shutil import copy2

Import("env")


def read_firmware_version(project_dir: Path) -> str:
    header_path = project_dir / "include" / "firmware_version.h"
    default_version = "0.0.0"
    try:
        content = header_path.read_text(encoding="utf-8")
    except OSError as error:
        print(f"[export_bin] Warn: cannot read {header_path}: {error}")
        return default_version

    match = re.search(r'#define\s+VERSION_FIRMWARE\s+"([^"]+)"', content)
    if not match:
        print(f"[export_bin] Warn: VERSION_FIRMWARE not found in {header_path}")
        return default_version

    raw_version = match.group(1).strip()
    if not raw_version:
        return default_version
    safe_version = re.sub(r"[^0-9A-Za-z._-]+", "-", raw_version)
    return safe_version or default_version


def export_firmware_bin(source, target, env):
    project_dir = Path(env["PROJECT_DIR"])
    build_dir = Path(env.subst("$BUILD_DIR"))
    source_bin = build_dir / "firmware.bin"
    if not source_bin.exists():
        print(f"[export_bin] Skip: missing {source_bin}")
        return

    out_dir = project_dir / "output" / "ota"
    out_dir.mkdir(parents=True, exist_ok=True)

    timestamp = datetime.now().strftime("%H%M%S_%d%m%y")
    version = read_firmware_version(project_dir)
    release_path = out_dir / f"vibration_{timestamp}_v{version}.bin"
    latest_path = out_dir / "firmware-latest.bin"

    copy2(source_bin, release_path)
    copy2(source_bin, latest_path)
    print(f"[export_bin] Copied -> {release_path}")
    print(f"[export_bin] Updated -> {latest_path}")


env.AddPostAction("$BUILD_DIR/${PROGNAME}.bin", export_firmware_bin)
