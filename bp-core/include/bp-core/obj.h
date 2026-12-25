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
 * A structure which wants to inherit from `bp_obj_t` __MUST__ declare it as its first field!
 * This is to allow for direct casting from a concrete class pointer to a `bp_obj_t` pointer.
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
void bp_obj_init(bp_obj_t *obj, const bp_obj_impl_t *impl);

/**
 * @brief Deinitialize the base object fields.
 *
 * @param obj The object to deinitialize.
 *
 * __NOTE__ This is a no-op, it is here more for conceptual reasons.
 *
 * `bp_obj_deinit` is the __virtual__ destructor. It should be provided by the final concrete
 * derrived class in an inheritance hiearchy.
 *
 * ```
 * struct bp_obj_t
 *   struct derrived_abstract
 *      struct derrived_concrete
 * ```
 *
 * For example, in the above hiearchy, where `derrived_abstract` inherits from `bp_obj_t` and 
 * `derrived_concrete` inherits from `derrived_abstract`, the virtual `deinit` handler should 
 * be specified by `derrived_concrete`.
 *
 * ```c
 * void deinit_derrived_concrete(derrived_concrete *dc) {
 *      deinit direct fields of dc;
 *      deinit_derrived_abstract((derrived_abstract *)dc);
 * }
 * 
 * void deinit_derrived_abstract(derrived_abstract *da) {
 *      deinit direct fields of da;
 *      bp_obj_deinit_base((bp_obj_t *)da);
 * }
 * ```
 *
 * When initializing your `derrived_concrete` structure, `deinit_derrived_concrete` should be 
 * provided as the virtual deinitializer. 
 */
void bp_obj_deinit_static(bp_obj_t *obj);

/**
 * @brief Deinitialize a `bp_obj_t`.
 *
 * @param obj   The object to deinitialize. Always Non-NULL.
 *
 * Note that unlike `bp_obj_deinit_static` this will use the virtual `deinit` handler!
 */
static inline void bp_obj_deinit(bp_obj_t *obj) {
    if (obj->impl->deinit) {
        obj->impl->deinit(obj);
    }
}

/**
 * @brief You may have a derrived class which actually doesn't need any specific deinitialization
 * behvavoir. If so, use this object implementation. It has no `deinit` handler, which is ok!
 */
extern const bp_obj_impl_t * const BP_OBJ_NULL_IMPL;

#endif
