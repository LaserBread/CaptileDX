#pragma once

#include <string>
#include "entity.hpp"
#include "entity_handle.hpp"

namespace Log{
    void entityCreated(const EntityHandle& handle, const Scene* scn);
    void entityCreated(const EntityHandle& handle, const EntityHandle& pHandle, const Scene* scn);
    void entityDeparented(const EntityHandle& handle, const EntityHandle& pHandle, const Scene* scn);
    void entityDestroyed(const EntityHandle& handle, const Scene* scn);
    void entityDestroyQueued(const EntityHandle& handle, const Scene* scn);
    void entityDeparented(const std::string& eName, const std::string& pName);
}