/* SHADER REGISTRY (Source)
 * DESCRIPTION:
 * Loads and owns the shared shader instances used by the engine.
 */

#include "shader.hpp"

ShaderRegistry shaderRegistry;

void ShaderRegistry::loadShaders() {
    phongShader = std::make_unique<PhongShader>();
    gouraudShader = std::make_unique<GouraudShader>();
    flatShader = std::make_unique<FlatShader>();
}
