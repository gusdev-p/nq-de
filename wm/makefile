include config.mk

all:
	rm -rf build
	cmake -B build -G Ninja
	cmake --build build
ifeq ($(AUTORUN),1)
		@echo "Auto running NQ-WM..."
		$(MAKE) test
endif

test:
	DISPLAY=$(DISPLAY) ./build/nq-wm $(ARGS)