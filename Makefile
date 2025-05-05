SRCS_TUI= "mainClient menu menuManager displayer chatManager globalState"


SRCS_GUI= "menu menuManager chatManager globalState miniChat displayer mainClientGui button textButton iconButton inputBox screen accountScreen mainScreen friendsScreen addFriendsScreen deleteFriendsScreen  gameMenuScreen gameModeScreen listFriendsScreen leaderboardScreen matchmakingScreen joinGameScreen screenManager resourceManager gameGui playerOrObserverScreen"

TUI:
	make -f Makefile.JeSaisPasQuoiMettre SRCS_CLIENT_TEMP=$(SRCS_TUI)
GUI:
	make -f Makefile.JeSaisPasQuoiMettre SRCS_CLIENT_TEMP=$(SRCS_GUI)

.PHONY: clean

clean:
	rm -r ./build
reset_log:
	rm -r ./build/log







