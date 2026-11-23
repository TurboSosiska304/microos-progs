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
  tools/mkindex.py --check --unsigned
                                   verify the layout and the digests only, with
                                   no microos_sign: what a pull request from a
                                   fork can run (the key is never there)
  tools/mkindex.py --unsigned      rebuild without a key (a local repository)

The limits are the ones of the client: a name of 32 bytes, a version of 24, a
file of 64, a summary of 64, and at most 32 packages in one index
(components/pkg/include/pkg/pkg.h).
"""

from __future__ import annotations

import argparse
import hashlib
import html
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
PAGE = ROOT / "index.html"

# The limits of components/pkg/include/pkg/pkg.h.
LIMITS = {"name": 32, "version": 24, "machine": 16, "file": 64, "summary": 64,
          "license": 64, "source": 128}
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


# The families `pkg` calls copyleft (components/pkg/src/pkg.c). A package of
# one of them is refused by the installer when it names no source, and refused
# here when the source it names is not the tarball in this tree.
COPYLEFT = ("gpl-", "lgpl-", "agpl-", "cddl-")
HEX64 = re.compile(r"^[0-9a-fA-F]{64}$")


def check_source_offer(entry: dict) -> None:
    """The source of a copyleft package, in the tree and not only in a field.

    ADR 0025 makes the exact source a condition of the install: `pkg` asks the
    index for `source` and a 64-digit `source_sha256`, and this repository asks
    the same question one step earlier and answers it with the bytes - the
    tarball under `sources/` is the file the package was built from, and the
    digest in `meta/` has to be its own (`docs/porting-gpl.md` §1 and §3 of the
    kernel tree).
    """
    license_text = str(entry.get("license", ""))
    if not license_text.lower().startswith(COPYLEFT):
        return

    if not entry.get("source"):
        fail(f"{entry['file']} is {license_text} and names no source")

    named = str(entry.get("source_sha256", ""))
    if not HEX64.match(named):
        fail(f"{entry['file']} is {license_text} and source_sha256 is not 64 hexadecimal digits")

    tarball = ROOT / "sources" / f"{entry['name']}-{entry['version']}.tar.gz"
    if not tarball.exists():
        fail(f"{entry['file']} names the source {named[:12]}... and {tarball.relative_to(ROOT)} "
             f"is not there: the source of a copyleft package is a file of this tree")

    actual = digest(tarball)
    if actual != named.lower():
        fail(f"{tarball.name} is {actual}, and {entry['file']} names {named}")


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
        for field in ("source_sha256", "homepage"):
            if meta.get(field):
                entry[field] = meta[field]
        # The two the client keeps in a fixed buffer: a longer string would be
        # cut by `pkg` and the machine would print half of it.
        for field in ("license", "source"):
            if meta.get(field):
                entry[field] = check_text(field, str(meta[field]))
        if entry["machine"] != machine and meta.get("machine"):
            fail(f"{path.name} names {machine} and {entry['machine']} at once")
        check_source_offer(entry)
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


def human_size(size: int) -> str:
    if size < 1024:
        return f"{size} B"
    if size < 1024 * 1024:
        return f"{size / 1024:.1f} KiB"
    return f"{size / (1024 * 1024):.1f} MiB"


PAGE_STYLE = """
    :root { color-scheme: dark; }
    * { box-sizing: border-box; }
    body {
        margin: 0; background: #0b0d10; color: #d6dde4;
        font: 16px/1.55 ui-sans-serif, system-ui, -apple-system, "Segoe UI", sans-serif;
    }
    main { max-width: 62rem; margin: 0 auto; padding: 3rem 1.25rem 4rem; }
    h1 { font-size: 1.55rem; margin: 0 0 0.3rem; letter-spacing: 0.01em; }
    h1 code { background: none; border: 0; padding: 0; font-size: 1em; }
    .sub { color: #8b98a5; margin: 0 0 2rem; }
    a { color: #7cc4ff; text-decoration: none; }
    a:hover { text-decoration: underline; }
    code, pre {
        font-family: ui-monospace, "SFMono-Regular", Menlo, Consolas, monospace;
        font-size: 0.92em;
    }
    code { background: #14181d; border: 1px solid #20262e; border-radius: 4px; padding: 0.05em 0.35em; }
    pre { background: #12161b; border: 1px solid #20262e; border-radius: 6px; padding: 0.9rem 1rem; overflow-x: auto; }
    pre code { background: none; border: 0; padding: 0; }
    table { width: 100%; border-collapse: collapse; margin: 1.5rem 0 0.5rem; font-size: 0.95rem; }
    th, td { text-align: left; padding: 0.6rem 0.6rem; border-bottom: 1px solid #1c2229; vertical-align: top; }
    th { color: #8b98a5; font-weight: 600; font-size: 0.78rem; text-transform: uppercase; letter-spacing: 0.07em; }
    td.num { text-align: right; font-variant-numeric: tabular-nums; white-space: nowrap; }
    td.sha { color: #6f7c89; white-space: nowrap; }
    .summary { color: #8b98a5; font-size: 0.9rem; }
    .empty { color: #8b98a5; padding: 2rem 0; }
    footer { margin-top: 3rem; padding-top: 1.25rem; border-top: 1px solid #1c2229; color: #8b98a5; font-size: 0.9rem; }
    @media (max-width: 44rem) { th.hide, td.hide { display: none; } }
"""


def render_page(document: dict, url: str) -> str:
    """The human side of the repository: the list `pkg` reads, as a page."""
    repository = html.escape(document["repository"])
    machine = html.escape(document["machine"])
    base = html.escape(url.rstrip("/"))
    packages = document["packages"]
    count = len(packages)
    example = html.escape(packages[0]["name"]) if packages else "NAME"

    rows = []
    for entry in packages:
        name = html.escape(entry["name"])
        version = html.escape(entry["version"])
        digest = html.escape(entry["sha256"])
        license_text = html.escape(entry.get("license", "")) or '<span class="summary">-</span>'
        source = entry.get("source")
        source_cell = (
            f'<a href="{html.escape(source)}">source</a>' if source else '<span class="summary">-</span>'
        )
        summary = entry.get("summary")
        summary_html = f'<div class="summary">{html.escape(summary)}</div>' if summary else ""
        title = html.escape(f"{entry['file']}  sha256 {entry['sha256']}")
        rows.append(
            f"      <tr>\n"
            f'        <td><code>{name}</code>{summary_html}</td>\n'
            f'        <td class="num">{version}</td>\n'
            f'        <td class="num hide">{html.escape(entry["machine"])}</td>\n'
            f'        <td class="num">{human_size(entry["size"])}</td>\n'
            f"        <td>{license_text}</td>\n"
            f'        <td class="sha" title="{title}">{digest[:12]}&hellip;</td>\n'
            f"        <td>{source_cell}</td>\n"
            f"      </tr>"
        )

    if rows:
        table = (
            "    <table>\n"
            "      <thead>\n"
            "      <tr><th>package</th><th>version</th><th class=\"hide\">machine</th>"
            "<th>size</th><th>license</th><th>sha-256</th><th>source</th></tr>\n"
            "      </thead>\n"
            "      <tbody>\n" + "\n".join(rows) + "\n      </tbody>\n"
            "    </table>\n"
        )
    else:
        table = '    <p class="empty">No package yet. The index is valid and empty: a repository\n    answers <code>0 package(s) in the index</code>, which is not an error.</p>\n'

    return f"""<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>{repository} - programs for Micro OS</title>
  <style>{PAGE_STYLE}  </style>
</head>
<body>
  <main>
    <h1><code>{repository}</code></h1>
    <p class="sub">
      The repository of programs for <a href="https://github.com/TurboSosiska304/Micro_OS">Micro OS</a>:
      {count} package(s) for {machine}, ABI {document['abi']}.
    </p>

    <p>
      A program is a file of <code>MOX1</code>. The index and every program carry an
      Ed25519 signature, and <code>pkg</code> verifies both before a byte reaches
      <code>/usr/bin</code>: a mirror, a proxy or a certificate cannot install a program
      that is not signed.
    </p>

    <p>Install one from the machine:</p>
<pre><code>wget {base}/{repository}.pub /etc/pkg/keys/{repository}.pub
pkg repo add {base}/
pkg sync
pkg install {example}</code></pre>

{table}
    <footer>
      The machine reads <a href="index.json">index.json</a> and
      <a href="index.json.sig">index.json.sig</a>; this page is generated from the same
      document by <code>tools/mkindex.py</code>, so it cannot disagree with what
      <code>pkg</code> installs. The key is <a href="{repository}.pub">{repository}.pub</a>.
      <br>
      Copyleft lives here and not in the kernel tree: every package names its license,
      carries its texts, and a copyleft one ships its exact source. See
      <a href="https://github.com/TurboSosiska304/microos-progs#licensing-why-this-tree-exists">the repository</a>.
    </footer>
  </main>
</body>
</html>
"""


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

    page_expected = render_page(json.loads(expected), args.url)
    page_actual = PAGE.read_text(encoding="utf-8") if PAGE.exists() else ""
    if page_actual != page_expected:
        fail("index.html is not what the files say; run mkindex.py")

    # The public half is checked even without the tool: a repository whose root
    # key is not the one under keys/ serves a key it does not sign with. So is
    # the presence of a signature per program, which collect() has just done.
    key = str(ROOT / "keys" / "microos-progs.pub")
    if not pathlib.Path(key).exists():
        fail(f"{key} is not there")
    served = ROOT / "microos-progs.pub"
    if not served.exists():
        fail(f"{served.name} is not at the root: the machine cannot wget it")
    if served.read_bytes() != pathlib.Path(key).read_bytes():
        fail(f"{served.name} and keys/{served.name} are not the same key")

    if args.unsigned:
        print(f"mkindex: {len(packages)} package(s), the layout and the digests agree "
              f"(no signature checked)")
        return 0

    if tool is None:
        fail("no microos_sign: the signatures cannot be checked (--sign-tool)")
    if not SIGNATURE.exists():
        fail("index.json.sig is not there")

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
    parser.add_argument("--url", default="https://turbososiska304.github.io/microos-progs",
                        help="the base URL of the repository, printed on the page")
    parser.add_argument("--key", default=os.environ.get("MICROOS_PROGS_KEY", DEFAULT_KEY))
    parser.add_argument("--sign-tool", default=None)
    parser.add_argument("--unsigned", action="store_true",
                        help="build an index without a signature; with --check, verify only the "
                             "layout and the digests")
    parser.add_argument("--check", action="store_true", help="verify, change nothing")
    args = parser.parse_args()

    tool = find_sign_tool(args.sign_tool)
    if args.check:
        return command_check(args, tool)

    text, packages = build_document(args.repository, args.machine, args.abi)
    INDEX.write_text(text, encoding="utf-8")
    PAGE.write_text(render_page(json.loads(text), args.url), encoding="utf-8")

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
