SRCS_TUI= "mainClient menu menuManager displayer"

SRCS_GUI= "menu menuManager displayer mainClientGui button textButton inputBox screen accountScreen mainScreen friendsScreen addFriendsScreen deleteFriendsScreen  gameMenuScreen gameModeScreen listFriendsScreen sendChatMenuScreen manageChatScreen leaderboardScreen screenManager  resourceManager"


TUI:
	make -f Makefile.JeSaisPasQuoiMettre SRCS_CLIENT_TEMP=$(SRCS_TUI)
GUI:
	make -f Makefile.JeSaisPasQuoiMettre SRCS_CLIENT_TEMP=$(SRCS_GUI)



.PHONY: clean

clean:
	rm -r ./build
reset_log:
	rm -r ./build/log







