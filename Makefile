CC := cc
AR := ar
TAR := tar
MODE ?= debug
PREFIX ?= /usr/local
INCLUDEDIR := $(PREFIX)/include
LIBDIR := $(PREFIX)/lib

BUILD_DIR := build/$(MODE)
SOURCE_DIR := src
INCLUDE_DIR := include
PUBLIC_INCLUDE_DIR := $(BUILD_DIR)/include
PACKAGE_LIB_DIR := $(BUILD_DIR)/lib
TARGET := $(PACKAGE_LIB_DIR)/libsafemem.a
OBJECTS := $(BUILD_DIR)/obj/secure.o $(BUILD_DIR)/obj/safe_exit.o
PACKAGE_HEADER := $(PUBLIC_INCLUDE_DIR)/safemem/safemem.h
ARCHIVE := $(BUILD_DIR)/safemem.tar.gz

ifeq ($(MODE),release)
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -O2 -DNDEBUG -I$(INCLUDE_DIR)
else ifeq ($(MODE),debug)
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -O0 -g -I$(INCLUDE_DIR)
else
$(error MODE must be either debug or release)
endif

.PHONY: all release clean install

all: $(TARGET) $(PACKAGE_HEADER)

release:
	$(MAKE) MODE=release all

$(TARGET): $(OBJECTS) | $(PACKAGE_LIB_DIR)
	$(AR) rcs $@ $(OBJECTS)

$(PACKAGE_HEADER): $(INCLUDE_DIR)/safemem/safemem.h
	mkdir -p $(dir $@)
	install -m 0644 $< $@

$(BUILD_DIR)/obj $(PACKAGE_LIB_DIR):
	mkdir -p $@

$(BUILD_DIR)/obj/secure.o: $(SOURCE_DIR)/safemem.c $(INCLUDE_DIR)/safemem/safemem.h $(SOURCE_DIR)/safe_exit.h $(SOURCE_DIR)/errors.h | $(BUILD_DIR)/obj
	$(CC) $(CFLAGS) -c $(SOURCE_DIR)/safemem.c -o $@

$(BUILD_DIR)/obj/safe_exit.o: $(SOURCE_DIR)/safe_exit.c $(SOURCE_DIR)/safe_exit.h $(INCLUDE_DIR)/safemem/safemem.h | $(BUILD_DIR)/obj
	$(CC) $(CFLAGS) -c $(SOURCE_DIR)/safe_exit.c -o $@

ifeq ($(MODE),release)
all: $(ARCHIVE)

$(ARCHIVE): $(TARGET) $(PACKAGE_HEADER)
	$(TAR) -czf $@ -C $(BUILD_DIR) include lib
endif

install: $(TARGET) $(PACKAGE_HEADER)
	install -d $(DESTDIR)$(INCLUDEDIR)/safemem $(DESTDIR)$(LIBDIR)
	install -m 0644 $(PACKAGE_HEADER) $(DESTDIR)$(INCLUDEDIR)/safemem/safemem.h
	install -m 0644 $(TARGET) $(DESTDIR)$(LIBDIR)/libsafemem.a

clean:
	rm -rf build
