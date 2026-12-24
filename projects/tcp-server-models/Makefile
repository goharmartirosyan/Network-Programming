CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O0 -g
PROGRAMS := server poll_server server_optional

.PHONY: all clean

all: $(addprefix build/,$(PROGRAMS))

build/%: src/%.c
	mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

clean:
	$(RM) $(addprefix build/,$(PROGRAMS))
	$(RM) -r $(addsuffix .dSYM,$(addprefix build/,$(PROGRAMS)))
