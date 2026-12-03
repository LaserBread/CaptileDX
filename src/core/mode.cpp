/* MODE (Source) - Ethan Jones - CaptileDX
 * DESCRIPTION:
 *
 */

/*======== HEADERS ==========================================================*/
#include "mode.hpp"

#include <iostream>

#include "ui.hpp"
/*===========================================================================*/

/*%%%SCENE: DESTRUCTOR%%%*/
Scene::~Scene() {
    if (hud) {
        delete hud;
        hud = nullptr;
    }
}
/*%%%%%%*/

/*%%%SCENE: ADD ENTITY%%%*/
EntityHandle Scene::add(std::unique_ptr<Entity> entity,
                        EntityHandle parent) {
    if (!entity)
        throw std::invalid_argument("Cannot create a null entity");

    if (parent && !get(parent))
        throw bad_handle("Parent handle is not valid");

    std::uint32_t index;

    if (!_freeSlots.empty()) {
        index = _freeSlots.back();
        _freeSlots.pop_back();
    } else {
        index = static_cast<std::uint32_t>(_slots.size());
        _slots.emplace_back();
    }

    Slot& slot = _slots[index];
    slot.entity = std::move(entity);

    const EntityHandle handle{index, slot.generation};
    slot.entity->_handle = handle;
    slot.entity->_parent = parent;

    if (parent)
        get(parent)->_children.push_back(handle);
    else
        _roots.push_back(handle);

    // Re-fetch by handle: onCreate may create more entities and grow slots_.
    get(handle)->onCreate(*this);
    return handle;
}
/*%%%%%%*/

/*%%%SCENE: GET ENTITY%%%*/
// Attempts to retrieve an Entity from this Scene by its EntityHandle.
// @param handle The EntityHandle refering to the target Entity.
// @returns A pointer to the entity if such an entity exists, or nullptr if
// it can't be found.
Entity* Scene::get(EntityHandle handle) {
    // Rule out the Invalid Handle
    if (!handle)
        return nullptr;

    // Find the slot in our slot.
    try {
        if (handle.generation != _slots.at(handle.slot).generation)
            return nullptr;
        return _slots.at(handle.slot).entity.get();
    } catch (const std::out_of_range& e) {
        return nullptr;
    }
}

// Attempts to retrieve an Entity from this Scene by its EntityHandle.
// @param handle The EntityHandle refering to the target Entity.
// @returns A pointer to the entity if such an entity exists, or nullptr if
// it can't be found.
const Entity* Scene::get(EntityHandle handle) const {
    // Rule out the Invalid Handle
    if (!handle)
        return nullptr;

    // Find the slot in our slot.
    try {
        if (handle.generation != _slots.at(handle.slot).generation)
            return nullptr;
        return _slots.at(handle.slot).entity.get();
    } catch (const std::out_of_range& e) {
        return nullptr;
    }
}
/*%%%%%%*/

/*%%%SCENE: GET ENTITY WITH ASSERTION%%%*/
// Attempts to retrieve an Entity from this Scene by its EntityHandle,
// asserting that such an Entity exists. Useful for debugging.
// @param handle The EntityHandle refering to the target Entity.
// @returns A pointer to the entity if such an entity exists.
// @throws `bad_handle` if the handle doesn't refer to an entity in this
// scene.
Entity* Scene::assert_get(EntityHandle handle) {
    // Rule out the Invalid Handle
    if (!handle)
        throw(bad_handle("EntityHandle is invalid."));

    // Find the slot in our slot.
    try {
        if (handle.generation != _slots.at(handle.slot).generation)
            throw("EntityHandle is of incorrect generation.");
        Entity* ent = _slots.at(handle.slot).entity.get();
        if (ent)
            return ent;
    } catch (const std::out_of_range& e) {
    }

    throw(bad_handle("No entity exists in this slot."));
}

// Attempts to retrieve an Entity from this Scene by its EntityHandle,
// asserting that such an Entity exists. Useful for debugging.
// @param handle The EntityHandle refering to the target Entity.
// @returns A pointer to the entity if such an entity exists.
// @throws `bad_handle` if the handle doesn't refer to an entity in this
// scene.
const Entity* Scene::assert_get(EntityHandle handle) const {
    // Rule out the Invalid Handle
    if (!handle)
        throw(bad_handle("EntityHandle is invalid."));

    // Find the slot in our slot.
    try {
        if (handle.generation != _slots.at(handle.slot).generation)
            throw("EntityHandle is of incorrect generation.");
        Entity* ent = _slots.at(handle.slot).entity.get();
        if (ent)
            return ent;
    } catch (const std::out_of_range& e) {
    }

    throw(bad_handle("No entity exists in this slot."));
}
/*%%%%%%*/

/*%%%SCENE: REQUEST ENTITY DESTRUCTION%%%*/
// Request an Entity belonging to this scene to be destroyed. Destruction is
// deferred until `Scene::flushDestroyRequests()` is run. Non-existent handles
// and repeated requests for the same Entity will be ignored.
void Scene::requestDestroy(EntityHandle handle){
    if(get(handle)){
        destroyRequests.push(handle);
    }
}
/*%%%%%%*/