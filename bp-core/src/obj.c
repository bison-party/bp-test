#include "bp-core/obj.h"
#include "stddef.h"

void bp_obj_init_base(bp_obj_t *obj, const bp_obj_impl_t *impl) {
    *(const bp_obj_impl_t **)&(obj->impl) = impl;
}

void bp_obj_deinit_base(bp_obj_t *obj) {
    (void)obj;
}

const bp_obj_impl_t _BP_OBJ_NULL_IMPL = {
    .deinit = NULL
};
const bp_obj_impl_t * const BP_OBJ_NULL_IMPL = &_BP_OBJ_NULL_IMPL;
