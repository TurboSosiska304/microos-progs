# The repository of programs (ADR 0024).
#
#   make index   rebuild index.json from the files here and sign it
#   make check   verify every digest and both signatures, change nothing
#   make serve   the repository over HTTP for a guest of QEMU
#
# The key never enters the tree; it lives in ~/.config/microos/keys and the
# public half is keys/microos-progs.pub.

KEY ?= $(HOME)/.config/microos/keys/microos-progs.key
SIGN ?= $(shell command -v microos_sign 2>/dev/null || echo ../Micro_OS/build-host/tools/microos_sign)

.PHONY: index check serve

index:
	./tools/mkindex.py --key $(KEY) --sign-tool $(SIGN)

check:
	./tools/mkindex.py --check --sign-tool $(SIGN)

serve:
	@echo "http://127.0.0.1:8000/ - a QEMU guest reaches it as http://10.0.2.2:8000/"
	@python3 -m http.server 8000
