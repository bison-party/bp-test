######################################## CONFIG_HDR Inputs #########################################

# BP_TEST_COMMON_CTX_MAP_CAP (Optional)
#  	The capcity of the static key value map within a `bp_test_context_t`.
#
# BP_TEST_COMMON_LOGF_BUFFER_CAP (Optional)
#  	Static buffer size used within test logging function.

######################################## CONFIG_MK Inputs ##########################################

# None

####################################################################################################

ifdef CONFIG_MK
include $(CONFIG_MK)
endif

GIT_TOP := $(shell git rev-parse --show-toplevel)
BP_BUILD := $(GIT_TOP)/deps/bp-build

C_SRC_NAMES := context cookie deps exec logger seq
C_TEST_SRC_NAMES := 

CFLAGS := -Wall -Wextra -Wpedantic -Werror

include $(BP_BUILD)/colors.mk
include $(BP_BUILD)/make-c/module.mk
