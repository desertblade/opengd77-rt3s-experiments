CC                = gcc
OBJS              = languages_builder.o
SRCS              = languages_builder.c
TARGET            = languages_builder
BASE_TARGET       = languages_builder_base

DIST_FILE         = Languages.zip

CFLAGS            = -Wall -O2
LDFLAGS           =
INCLUDES          = -I../
LDLIBS            =

# The language tables contain legacy radio character encodings, not UTF-8.
# Apple Clang warns while parsing those intentional source bytes.
ifneq (,$(findstring clang,$(shell $(CC) --version 2>/dev/null)))
CFLAGS += -Wno-invalid-source-encoding
endif

.PHONY: all clean check dist dist-clean

.SUFFIXES: .o .c

%.o: %.c
	@echo "Compiling $< ..."
	$(CC) $(CFLAGS) $(INCLUDES) -DRADIO_GUIDE_LANGUAGE_PACK -c $<


$(TARGET): $(OBJS)
	@echo "Linking $(OBJS) to $(TARGET) ..."
	$(CC) $(LDFLAGS) -o $(TARGET) $(OBJS) $(LDLIBS)


$(BASE_TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(INCLUDES) $(LDFLAGS) -o $@ $< $(LDLIBS)

all: $(OBJS) $(TARGET) $(BASE_TARGET)


dist: clean $(TARGET) $(BASE_TARGET)
	@echo "Running $(TARGET) ..."
	@rm -rf languages; mkdir -p languages
	(cd languages ; ../$(TARGET))
	@rm -rf languages-base; mkdir -p languages-base
	(cd languages-base ; ../$(BASE_TARGET))
	@rm -f $(DIST_FILE)
	@echo "Compressing language packs to $(DIST_FILE) ..."
	zip -r9 $(DIST_FILE) languages languages-base


check: clean all
	python3 ../radio_guide/generate.py --check
	./$(TARGET) --check-languages
	./$(BASE_TARGET) --check-languages
	python3 check_packs.py


dist-clean: clean
	rm -rf languages languages-base


clean:
	rm -rf *~ *.o *.gla *.zip $(TARGET) $(BASE_TARGET)
