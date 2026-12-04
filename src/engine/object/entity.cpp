/* ENTITY (Source) - Ethan Jones - entity
 * DESCRIPTION:
 *
 */

/*======== HEADERS ==========================================================*/
#include "entity.hpp"

#include <functional>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>
#include <stack>
#include <stdexcept>
#include <string>
#include <vector>

#include "light.hpp"
/*===========================================================================*/

/*======== GLOBALS ==========================================================*/

/*===========================================================================*/

/// @brief Move this Entity to an absolute position.
/// @note If this Entity has a parent, its displayed position will be
/// determined as an offset of its parent's position.
/// @param pos The absolute position to move to.
void Entity::setPosition(const glm::vec3& pos) {
    modelMatrix[3] = glm::vec4(pos, 1.0f);
}

/// @brief Move this Entity a specified distance in a certian direction.
/// @param direction The direction to move along. Will automatically be
/// normalized
/// @param distance The distance to move along the vector defined in direction
void Entity::moveAlong(const glm::vec3& direction, const float distance){
    translate(glm::normalize(direction) * distance);
}

/// @brief Move 
/// @param delta 
void Entity::translate(const glm::vec3& delta) {
    modelMatrix = glm::translate(modelMatrix, delta);
}

void Entity::rotate(float degrees, const glm::vec3& axis) {
    modelMatrix = glm::rotate(modelMatrix, glm::radians(degrees), axis);
}

void Entity::scale(const glm::vec3& s) {
    modelMatrix = glm::scale(modelMatrix, s);
}

void Entity::scale(float s) {
    modelMatrix = glm::scale(modelMatrix, glm::vec3(s));
}

void Entity::resetTransform() {
    modelMatrix = glm::mat4(1.0f);
}

Entity::~Entity() {
    assert(_children.empty());  // ENTITY SHOULD NOT HAVE ANY CHILDREN AT THIS POINT!

    // DO NOT MODIFY THIS FUNCTION TO DELETE CHILDREN. THE SCENE THIS ENTITY
    // BELONGS TO IS SUPPOSED TO DO THAT.
}

void Entity::_do_draw(double currentTime, const glm::mat4& view, const glm::mat4& projection, const PointLight& light, const glm::mat4& stk) {
    draw(currentTime, view, projection, light, stk);
    for (EntityHandle child : _children) {
        scene.assert_get(child)->_do_draw(currentTime, view, projection, light, stk);
    }
}

void Entity::_do_logic(double currentTime, double frameDelta) {
    // Run the children's logic first in case the parent needs to check something about the children.
    for (EntityHandle child : _children) {
        scene.assert_get(child)->_do_logic(currentTime, frameDelta);
    }
    logic(currentTime,frameDelta);
}