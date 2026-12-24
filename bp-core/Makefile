######################################## CONFIG_HDR Inputs #########################################

######################################## CONFIG_MK Inputs ##########################################

####################################################################################################

ifdef CONFIG_MK
include $(CONFIG_MK)
endif

GIT_TOP := $(shell git rev-parse --show-toplevel)
BP_BUILD := $(GIT_TOP)/deps/bp-build

C_SRC_NAMES := obj

C_TEST_SRC_NAMES := test

CFLAGS := -Wall -Wextra -Wpedantic -Werror

include $(BP_BUILD)/colors.mk
include $(BP_BUILD)/make-c/module.mk
