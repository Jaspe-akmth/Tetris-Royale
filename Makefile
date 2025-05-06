SRCS_TUI= "mainClient menu menuManager displayer chatManager globalState"

SRCS_GUI= "menu menuManager chatManager globalState miniChat displayer mainClientGui button textButton iconButton inputBox screen accountScreen mainScreen friendsScreen addFriendsScreen deleteFriendsScreen  gameMenuScreen gameModeScreen listFriendsScreen leaderboardScreen matchmakingScreen joinGameScreen screenManager resourceManager gameGui "

fake:
	@echo "To make TUI/GUI/Both use:"
	@echo "    make TUI/GUI/Both"

TUI:
	make -f Makefile.JeSaisPasQuoiMettre  SRCS_CLIENT_TEMP=$(SRCS_TUI) TYPE=TUI
GUI:
	make -f Makefile.JeSaisPasQuoiMettre  SRCS_CLIENT_TEMP=$(SRCS_GUI) TYPE=GUI
Both: GUI TUI

.PHONY: clean

clean:
	rm -r ./build
reset_log:
	rm -r ./build/log







