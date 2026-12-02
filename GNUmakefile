BUILD ?= debug
CC    ?= cc
AR    ?= ar

rwildcard = $(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))

CLIENT_SRC := $(call rwildcard,src/client,*.c)
SERVER_SRC := $(call rwildcard,src/server,*.c)

CLIENT_OBJ := $(patsubst %.c,build/client/%.o,$(CLIENT_SRC))
SERVER_OBJ := $(patsubst %.c,build/server/%.o,$(SERVER_SRC))

CLIENT_A := veto_client.a
SERVER_A := veto_server.a

CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -ffp-contract=off -Iinclude -Isrc
ifeq ($(BUILD),release)
  CFLAGS += -O2
else
  CFLAGS += -O0 -g -DDEBUG
endif

.PHONY: all client server clean

all: client server
client: $(CLIENT_A)
server: $(SERVER_A)

$(CLIENT_A): $(CLIENT_OBJ)
	$(AR) rcs $@ $^

$(SERVER_A): $(SERVER_OBJ)
	$(AR) rcs $@ $^

build/client/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

build/server/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf build $(CLIENT_A) $(SERVER_A)

-include $(CLIENT_OBJ:.o=.d) $(SERVER_OBJ:.o=.d)
