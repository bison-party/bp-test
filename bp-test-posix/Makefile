######################################## CONFIG_HDR Inputs #########################################

######################################## CONFIG_MK Inputs ##########################################

####################################################################################################

ifdef CONFIG_MK
include $(CONFIG_MK)
endif

GIT_TOP := $(shell git rev-parse --show-toplevel)
BP_BUILD := $(GIT_TOP)/deps/bp-build

DEPS := $(GIT_TOP)/bp-test-common

C_SRC_NAMES := posix_exec

C_TEST_SRC_NAMES :=

CFLAGS := -Wall -Wextra -Werror -std=c11

include $(BP_BUILD)/colors.mk
include $(BP_BUILD)/make-c/module.mk
