# The repository of programs (ADR 0024).
#
#   make index      rebuild index.json from the files here and sign it
#   make check      verify every digest and both signatures, change nothing
#   make check-ci   what .github/workflows/check.yml does, here
#   make sign-tool  build (or find) the microos_sign of the kernel tree
#   make serve      the repository over HTTP for a guest of QEMU
#
# The key never enters the tree; it lives in ~/.config/microos/keys and the
# public half is keys/microos-progs.pub.

# The kernel is a sibling checkout by default; the CI clones it instead.
KERNEL ?= ../Micro_OS
SIGN ?= $(KERNEL)/build-host/tools/microos_sign
KEY ?= $(HOME)/.config/microos/keys/microos-progs.key

.PHONY: index check check-ci sign-tool serve

index:
	./tools/mkindex.py --key $(KEY) --sign-tool $(SIGN)

check:
	./tools/mkindex.py --check --sign-tool $(SIGN)

# The same two jobs as the workflow: the layout and the digests without the
# key (a pull request from a fork runs that), then the signatures with the
# tool of the kernel tree.
check-ci: sign-tool
	python3 -m py_compile tools/mkindex.py
	./tools/mkindex.py --check --unsigned
	./tools/mkindex.py --check --sign-tool $(SIGN)

sign-tool:
	@set -e; \
	sign="$(SIGN)"; \
	if [ ! -x "$$sign" ]; then \
	    echo "sign-tool: $$sign is not there, building the host build of $(KERNEL)"; \
	    if [ -f "$(KERNEL)/build-host/CMakeCache.txt" ]; then \
	        cmake -B "$(KERNEL)/build-host" -S "$(KERNEL)" -G Ninja; \
	    else \
	        cmake -B "$(KERNEL)/build-host" -S "$(KERNEL)" -G Ninja -DCMAKE_BUILD_TYPE=Release; \
	    fi; \
	    cmake --build "$(KERNEL)/build-host" --target microos_sign; \
	fi; \
	if [ ! -x "$$sign" ]; then \
	    echo "sign-tool: the tool is $(KERNEL)/build-host/tools/microos_sign and SIGN=$$sign" >&2; \
	    exit 1; \
	fi; \
	usage=$$("$$sign" 2>&1 || true); \
	case "$$usage" in \
	    *sign-file*) echo "sign-tool: $$sign" ;; \
	    *) echo "sign-tool: $$sign does not know sign-file: the kernel at" \
	            "$(KERNEL) is older than the tool this repository signs with" >&2; \
	       echo "sign-tool: rebuild it, or point KERNEL= at a newer checkout" >&2; \
	       exit 1 ;; \
	esac

serve:
	@echo "http://127.0.0.1:8000/ - a QEMU guest reaches it as http://10.0.2.2:8000/"
	@python3 -m http.server 8000
