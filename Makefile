CC      = cc
CFLAGS  = -std=c11 -Wall -Wextra -O2

comprimidos: comprimidos.c
	$(CC) $(CFLAGS) -o comprimidos comprimidos.c

clean:
	rm -f comprimidos

.PHONY: clean
