APP := ../../application
CC ?= cc
CFLAGS := -std=c11 -O2 -Wall -Wextra -Werror -pedantic -I$(APP)/include

.PHONY: all clean
all: test_navigation
	./test_navigation

test_navigation: test_navigation.c $(APP)/source/user_interface/radioGuideNavigation.c
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f test_navigation
