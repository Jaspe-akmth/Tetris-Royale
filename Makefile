SRCS_TUI= "mainClient menu menuManager displayer"

SRCS_GUI= "menu menuManager displayer mainClientGui button textButton inputBox screen accountScreen mainScreen gameScreen friendsScreen addFriendsScreen deleteFriendsScreen screenManager resourceManager"


TUI:
	make -f Makefile.JeSaisPasQuoiMettre SRCS_CLIENT_TEMP=$(SRCS_TUI)
GUI:
	make -f Makefile.JeSaisPasQuoiMettre SRCS_CLIENT_TEMP=$(SRCS_GUI)



.PHONY: clean

clean:
	rm -r ./build
reset_log:
	rm -r ./build/log







