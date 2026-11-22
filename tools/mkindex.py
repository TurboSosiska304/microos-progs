#!/usr/bin/env python3
"""Build and sign the index of the repository of programs (ADR 0024 §1).

The index is what `pkg` reads: a name, a version, a machine, an ABI, a size
and a digest per program, and a signature over the whole document. This tool
derives every field it can from the files themselves, so an index cannot
disagree with the programs beside it, and `--check` proves it in a CI or
before a release.

  tools/mkindex.py                 rebuild index.json and index.json.sig
  tools/mkindex.py --check         verify the digests, the signatures and the
                                   document against the files, change nothing
  tools/mkindex.py --unsigned      rebuild without a key (a local repository)

The limits are the ones of the client: a name of 32 bytes, a version of 24, a
file of 64, a summary of 64, and at most 32 packages in one index
(components/pkg/include/pkg/pkg.h).
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import pathlib
import re
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
META = ROOT / "meta"
INDEX = ROOT / "index.json"
SIGNATURE = ROOT / "index.json.sig"

# The limits of components/pkg/include/pkg/pkg.h.
LIMITS = {"name": 32, "version": 24, "machine": 16, "file": 64, "summary": 64}
INDEX_MAX = 32

# NAME-VERSION-MACHINE.mox, the name `pkg` derives when the entry has no file.
FILE_RE = re.compile(
    r"^(?P<name>[a-z0-9][a-z0-9._+-]*)-"
    r"(?P<version>[0-9][0-9A-Za-z._+-]*)-"
    r"(?P<machine>[a-z0-9]+(?:_[a-z0-9]+)*)\.mox$"
)

# The key of this repository is never in the tree; this is where it lives on
# the machine that cuts a release.
DEFAULT_KEY = "~/.config/microos/keys/microos-progs.key"

# Where a checkout of the kernel keeps the tool when it is not installed.
SIGN_CANDIDATES = (
    "microos_sign",
    "../Micro_OS/build-host/tools/microos_sign",
    "../Micro_OS/build-x86-net/microos_sign",
    "../Micro_OS_p7/build-x86/microos_sign",
)


def fail(message: str) -> "NoReturn":
    print(f"mkindex: {message}", file=sys.stderr)
    raise SystemExit(1)


def digest(path: pathlib.Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for block in iter(lambda: f.read(1 << 16), b""):
            h.update(block)
    return h.hexdigest()


def check_text(field: str, value: str) -> str:
    if not isinstance(value, str) or not value:
        fail(f"{field} is not a non-empty string")
    raw = len(value.encode("utf-8"))
    if raw > LIMITS[field]:
        fail(f"{field} '{value}' is {raw} bytes, the limit is {LIMITS[field]}")
    return value


def load_meta(path: pathlib.Path) -> dict:
    if not path.exists():
        return {}
    try:
        meta = json.loads(path.read_text(encoding="utf-8"))
    except json.JSONDecodeError as exc:
        fail(f"{path.name}: {exc}")
    if not isinstance(meta, dict):
        fail(f"{path.name} is not an object")
    return meta


def find_sign_tool(explicit: str | None) -> str | None:
    if explicit:
        return explicit if pathlib.Path(explicit).exists() or shutil.which(explicit) else fail(
            f"the sign tool {explicit} is not there"
        )
    chosen = os.environ.get("MICROOS_SIGN")
    if chosen:
        return chosen
    for candidate in SIGN_CANDIDATES:
        if pathlib.Path(candidate).exists() or shutil.which(candidate):
            return candidate
    return None


def collect(machine: str, abi: int) -> list[dict]:
    packages = []
    seen = {}

    for path in sorted(ROOT.glob("*.mox")):
        match = FILE_RE.match(path.name)
        if not match:
            fail(f"{path.name} is not NAME-VERSION-MACHINE.mox")
        name, version, machine = match.group("name", "version", "machine")
        check_text("name", name)
        check_text("version", version)
        check_text("machine", machine)
        check_text("file", path.name)

        if name in seen:
            fail(f"{name} is named twice: {seen[name]} and {path.name}")
        seen[name] = path.name

        signature = path.with_name(path.name + ".sig")
        if not signature.exists():
            fail(f"{path.name} has no signature ({signature.name})")

        meta = load_meta(META / (path.name + ".json"))
        entry = {
            "name": name,
            "version": version,
            "machine": meta.get("machine", machine),
            "abi": int(meta.get("abi", abi)),
            "size": path.stat().st_size,
            "sha256": digest(path),
            "file": path.name,
        }
        summary = meta.get("summary")
        if summary is not None:
            entry["summary"] = check_text("summary", summary)
        for field in ("license", "source", "source_sha256", "homepage"):
            if meta.get(field):
                entry[field] = meta[field]
        if entry["machine"] != machine and meta.get("machine"):
            fail(f"{path.name} names {machine} and {entry['machine']} at once")
        packages.append(entry)

    if len(packages) > INDEX_MAX:
        fail(f"{len(packages)} packages, the index holds {INDEX_MAX}")

    packages.sort(key=lambda e: (e["name"], e["version"]))
    return packages


def build_document(repository: str, machine: str, abi: int) -> tuple[str, list[dict]]:
    packages = collect(machine, abi)
    document = {
        "repository": repository,
        "machine": machine,
        "abi": abi,
        "packages": packages,
    }
    return json.dumps(document, indent=2, ensure_ascii=False) + "\n", packages


def sign(tool: str, key: str, path: pathlib.Path, signature: pathlib.Path) -> None:
    if not pathlib.Path(key).expanduser().exists():
        fail(f"the key {key} is not there (--unsigned builds without one)")
    result = subprocess.run(
        [tool, "sign-file", "--key", os.path.expanduser(key), "--in", str(path),
         "--sig", str(signature)],
        capture_output=True,
        text=True,
    )
    if result.returncode != 0:
        fail(f"signing {path.name}: {result.stderr.strip() or result.stdout.strip()}")


def verify(tool: str, pub: str, path: pathlib.Path, signature: pathlib.Path) -> None:
    result = subprocess.run(
        [tool, "verify-file", "--pub", pub, "--sig", str(signature), str(path)],
        capture_output=True,
        text=True,
    )
    if result.returncode != 0:
        fail(f"{path.name}: {result.stderr.strip() or result.stdout.strip() or 'the signature is not the one'}")


def command_check(args: argparse.Namespace, tool: str | None) -> int:
    if not INDEX.exists():
        fail("index.json is not there; run mkindex.py first")
    expected, packages = build_document(args.repository, args.machine, args.abi)
    actual = INDEX.read_text(encoding="utf-8")
    if actual != expected:
        fail("index.json is not what the files say; run mkindex.py")

    if tool is None:
        fail("no microos_sign: the signatures cannot be checked (--sign-tool)")
    if not SIGNATURE.exists():
        fail("index.json.sig is not there")

    key = str(ROOT / "keys" / "microos-progs.pub")
    if not pathlib.Path(key).exists():
        fail(f"{key} is not there")
    served = ROOT / "microos-progs.pub"
    if not served.exists():
        fail(f"{served.name} is not at the root: the machine cannot wget it")
    if served.read_bytes() != pathlib.Path(key).read_bytes():
        fail(f"{served.name} and keys/{served.name} are not the same key")
    verify(tool, key, INDEX, SIGNATURE)
    for entry in packages:
        path = ROOT / entry["file"]
        verify(tool, key, path, path.with_name(entry["file"] + ".sig"))

    print(f"mkindex: {len(packages)} package(s), the digests and the signatures agree")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description="build and sign the index of the repository")
    parser.add_argument("--repository", default="microos-progs")
    parser.add_argument("--machine", default="x86_64")
    parser.add_argument("--abi", type=int, default=2, help="K_EXEC_VERSION of the kernel")
    parser.add_argument("--key", default=os.environ.get("MICROOS_PROGS_KEY", DEFAULT_KEY))
    parser.add_argument("--sign-tool", default=None)
    parser.add_argument("--unsigned", action="store_true", help="build an index without a signature")
    parser.add_argument("--check", action="store_true", help="verify, change nothing")
    args = parser.parse_args()

    tool = find_sign_tool(args.sign_tool)
    if args.check:
        return command_check(args, tool)

    text, packages = build_document(args.repository, args.machine, args.abi)
    INDEX.write_text(text, encoding="utf-8")

    if args.unsigned:
        if SIGNATURE.exists():
            SIGNATURE.unlink()
        print(f"mkindex: {len(packages)} package(s), unsigned")
        return 0

    if tool is None:
        fail("no microos_sign: pass --sign-tool or set MICROOS_SIGN")
    sign(tool, args.key, INDEX, SIGNATURE)
    print(f"mkindex: {len(packages)} package(s), index.json signed")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
