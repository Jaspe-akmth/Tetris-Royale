


TUI:
	make -f Makefile.TUI SRCS_CLIENT_TEMP="mainClient menu menuManager displayer"
GUI:
	make -f Makefile.GUI



.PHONY: clean

clean:
	rm -r ./build
