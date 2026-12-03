/* MODE (Header) - Ethan Jones - CaptileDX
 * DESCRIPTION:
 *
 * DEPENDENCIES:
 */

/*======== GUARDS ===========================================================*/
// These are generated on file creation.  Don't change them.
#ifndef MODE_H
#define MODE_H
/*===========================================================================*/

/*======== HEADERS ==========================================================*/
#include <memory>
#include <queue>
#include <vector>

#include "entity.hpp"
#include "entity_handle.hpp"
#include "ui.hpp"
/*===========================================================================*/

/*%%%SCENE%%%*/
// A Scene is the most basic form of logic the engine runs in. A Scene defines
// series of `Entity`s, UI elements, and the gameplay loop for the scene it
// manages.
class Scene {
    /*%%SCENE SLOT%%*/
    struct Slot {
        std::unique_ptr<Entity> entity;
        std::uint32_t generation = 1;
    };
    /*%%%%*/
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
    std::vector<Slot> _slots;
    std::vector<std::uint32_t> _freeSlots;
    std::vector<EntityHandle> _roots;

    std::queue<EntityHandle> destroyRequests;
    HUD* hud = nullptr;

    bool shouldUnload = false; // Set to true when the scene should unload.
    /*-----------------------------------------------------------------------*/

    /*-------- MEMBER FUNCTION PROTOTYPES -----------------------------------*/
   private:
    void destroy(EntityHandle handle);

   protected:
    virtual void _logic(double currentTime) = 0;

   public:
   ~Scene();
    EntityHandle add(std::unique_ptr<Entity> entity,
                     EntityHandle parent = {});

    template<class T, class... Args>
    EntityHandle create(Args&&... args) {
        static_assert(std::is_base_of_v<Entity, T>);
        return add(std::make_unique<T>(std::forward<Args>(args)...));
    }

    template<class T, class... Args>
    EntityHandle createChild(EntityHandle parent, Args&&... args) {
        static_assert(std::is_base_of_v<Entity, T>);
        return add(std::make_unique<T>(std::forward<Args>(args)...), parent);
    }

    Entity* get(EntityHandle handle);
    const Entity* get(EntityHandle handle) const;

    Entity* assert_get(EntityHandle handle);
    const Entity* assert_get(EntityHandle handle) const;

    void requestDestroy(EntityHandle handle);
    void flushDestroyRequests();

    void runLogic(double currentTime);
    void draw(double currentTime);
    /*-----------------------------------------------------------------------*/

    /*%%DISABLE COPYING%%*/
    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;
    /*%%%%*/
};
/*===========================================================================*/

/*======== OTHER FUNCTION PROTOTYPES ========================================*/

/*===========================================================================*/

#endif
