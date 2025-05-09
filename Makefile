SRCS_TUI= "mainClient menu menuManager displayer chatManager globalState"

SRCS_GUI= "chatManager globalState miniChat mainClientGui button textButton iconButton inputBox screen accountScreen mainScreen friendsScreen addFriendsScreen deleteFriendsScreen  gameMenuScreen gameModeScreen listFriendsScreen leaderboardScreen matchmakingScreen joinGameScreen screenManager resourceManager gameGui "

fake:
	@echo "To make TUI/GUI/Both use:"
	@echo "    make TUI/GUI/Both"

TUI:
	@echo "Making TUI Version"
	@make --no-print-directory -f Makefile.JeSaisPasQuoiMettre  SRCS_CLIENT_TEMP=$(SRCS_TUI) TYPE=TUI --no-print-directory
GUI:
	@echo "Making GUI Version"
	@make --no-print-directory -f Makefile.JeSaisPasQuoiMettre  SRCS_CLIENT_TEMP=$(SRCS_GUI) TYPE=GUI 
Both: GUI TUI

.PHONY: clean

clean:
	rm -r ./build
reset_log:
	rm -r ./build/log
