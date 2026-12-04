#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <limits>

class bad_handle : public std::runtime_error {
   public:
    explicit bad_handle(const std::string& message) : std::runtime_error(message) {};
};

struct EntityHandle {
    // The magic number representing an invalid index number.
    static constexpr std::uint32_t invalidSlot =
        std::numeric_limits<std::uint32_t>::max();

    // References the slot number within the associated Scene.
    std::uint32_t slot = invalidSlot;

    // References the generation number. When an Entity is destroyed, the slot
    // it inhabited will have its generation number incremented. All handles
    // that don't have the correct generation will be ignored. This way, even
    // if a slot is then repopulated, this handle will be invalid.
    std::uint32_t generation = 0;

    explicit operator bool() const {
        return slot != invalidSlot;
    }

    friend bool operator==(const EntityHandle& lhs, const EntityHandle& rhs) {
        return lhs.slot == rhs.slot && lhs.generation == rhs.generation;
    }

    friend bool operator!=(const EntityHandle& lhs, const EntityHandle& rhs) {
        return !(lhs == rhs);
    }
};

