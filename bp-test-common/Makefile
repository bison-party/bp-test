######################################## CONFIG_HDR Inputs #########################################

# BP_TEST_COMMON_CTX_MAP_CAP (Optional)
#  	The capcity of the static key value map within a `bp_test_context_t`.
#
# BP_TEST_COMMON_LOGF_BUFFER_CAP (Optional)
#  	Static buffer size used within test logging function.

######################################## CONFIG_MK Inputs ##########################################

# BP_TEST_COMMON_WITH_LIBC_MAIN (Optional)
# 	If provided, the test archive will have `test/main.c` compiled in.
#   This is a main function which runs the test-common test suite assuming a libc implementation.

####################################################################################################

ifdef CONFIG_MK
include $(CONFIG_MK)
endif

GIT_TOP := $(shell git rev-parse --show-toplevel)
BP_BUILD := $(GIT_TOP)/deps/bp-build

DEPS := $(GIT_TOP)/bp-core

C_SRC_NAMES := context cookie deps exec logger seq

C_TEST_SRC_NAMES := seq context exec

ifdef BP_TEST_COMMON_WITH_LIBC_MAIN
C_TEST_SRC_NAMES += main
endif

CFLAGS := -Wall -Wextra -Wpedantic -Werror

include $(BP_BUILD)/colors.mk
include $(BP_BUILD)/make-c/module.mk
