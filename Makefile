# Cross compiler real path is $(PATH)/gcc. Mine is usr/bin/gcc
CC = gcc

# Compiler flags
CFLAGS = -Wall

# First target in makefile. make chooses first target (all)
# Then we write dependencies, which should be made before making target
# den_shell -> den_ls -> den_cat -> den_nice -> den_killall -> all is done!
# Dependencies are made if new versions should compile, otherwise they are just skipped
all: den_shell den_ls den_cat den_nice den_killall

# True if den_shell,c is newer than den_shell
den_shell: den_shell.c utils.o
# Line after tab shows command which should be made, if the requirement is met
	$(CC) $(CFLAGS) -o den_shell den_shell.c utils.o
	
den_ls: den_ls.c utils.o
	$(CC) $(CFLAGS) -o den_ls den_ls.c utils.o

den_cat: den_cat.c utils.o
	$(CC) $(CFLAGS) -o den_cat den_cat.c utils.o

den_nice: den_nice.c utils.o
	$(CC) $(CFLAGS) -o den_nice den_nice.c utils.o

den_killall: den_killall.c utils.o
	$(CC) $(CFLAGS) -o den_killall den_killall.c utils.o

utils.o: utils.c utils.h
	$(CC) -c utils.c

clean:
# -f - force
	rm -f den_shell den_ls den_cat den_nice den_killall	utils.o