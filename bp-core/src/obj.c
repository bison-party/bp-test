#include "bp-core/obj.h"

void bp_obj_init_base(bp_obj_t *obj, const bp_obj_impl_t *impl) {
    *(const bp_obj_impl_t **)&(obj->impl) = impl;
}
