#ifndef BP_CORE_OBJ_H
#define BP_CORE_OBJ_H

typedef struct bp_obj_t bp_obj_t;
typedef struct bp_obj_impl_t bp_obj_impl_t;

/**
 * @brief A `bp_obj_t` will be the core building block of object oriented style code in
 * the Bison Party project.
 *
 * It's designed to supprt __simple__ inheritance chains.
 *
 * Except for in very specific cases, polymorphism/multiple inheritance should really be avoided!
 *
 * __NOTE__ It is totally fine to define structures which do not inherit `bp_obj_t`.
 * Although such structures should just be raw data without a notion of initialization and
 * deinitialization.
 */
struct bp_obj_t {
    const bp_obj_impl_t * const impl;
};

struct bp_obj_impl_t {
    /**
     * OPTIONAL
     *
     * @see bp_obj_deinit
     */
    void (*deinit)(bp_obj_t *obj);
};

/**
 * @brief Initialize the `bp_obj_t` base class.
 *
 * @param obj   The object to initialize. Always Non-NULL.
 * @param impl  The implementation to use. Always Non-NULL.
 */
void bp_obj_init_base(bp_obj_t *obj, const bp_obj_impl_t *impl);

/**
 * @brief Deinitialize a `bp_obj_t`.
 *
 * @param obj   The object to deinitialize. Always Non-NULL.
 */
static inline void bp_obj_deinit(bp_obj_t *obj) {
    if (obj->impl->deinit) {
        obj->impl->deinit(obj);
    }
}

#endif
