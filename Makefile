
GIT_TOP := $(shell git rev-parse --show-toplevel)
BP_BUILD := $(GIT_TOP)/deps/bp-build

MODS := $(GIT_TOP)/bp-test-common \
		$(GIT_TOP)/bp-test-posix

include $(BP_BUILD)/colors.mk
include $(BP_BUILD)/make-c/project.mk


BP_TEST_COMMON_TEST_BIN := $(BUILD_DIR)/test-common-test
$(BP_TEST_COMMON_TEST_BIN): $(MOD_LIBS) $(MOD_TEST_LIBS)
	@echo "$(HLINE)"
	$(call LINK_MSG,$@)
	$Q$(COMPILER) -Wl,--start-group $^ -Wl,--end-group -o $@

.PHONY: test-common-test 
test-common-test: $(BP_TEST_COMMON_TEST_BIN)

