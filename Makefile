.PHONY: all basalt lava run clean ecl-check

all:

basalt:

lava:

run:

clean:


ecl-check:
	@command -v ecl-config >/dev/null 2>&1 && ecl --version || \
		{ echo "Error: ECL (Embeddable Common Lisp) or ecl-config is not installed."; exit 1; }
