#include "Props.hpp"


Props::Props(const Terrain& groundRef)
    : ground(groundRef)
{
}


size_t Props::addType(const std::string propTypeName, const std::vector<PropPartSpec>& specs)
{
    PropType propType;
    propType.name = propTypeName;

    for (const PropPartSpec& spec : specs)
    {
        std::unique_ptr<PropPart> propPart = std::make_unique<PropPart>(spec.meshFile);

        propPart->material.albedo = loadTexture(spec.albedoFile);

        if (!spec.normalFile.empty())
        {
            propPart->material.normalMap = loadTexture(spec.normalFile);
        }

        propType.propParts.push_back(std::move(propPart));
    }

    types.push_back(std::move(propType));
    return types.size() - 1;
}


void Props::place(size_t propType, float x, float z, float scale, const glm::vec3& rotation)
{
    if (propType >= types.size())
    {
        std::cerr << "Props::place called with unknown prop type " << propType << ".\n";
        return;
    }

    glm::mat4 model(1.0f);

    if (types[propType].name == "palmTree") model = glm::translate(model, glm::vec3(x, ground.getHeightAt(x, z) - 0.2f, z));
    else model = glm::translate(model, glm::vec3(x, ground.getHeightAt(x, z), z));

    model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));

    model = glm::scale(model, glm::vec3(scale));

    instances.push_back({propType, model});
}


void Props::drawDepth(const Shader& shader) const
{
    for (const PropInstance& instance : instances)
    {
        shader.setModel(instance.model);

        for (const std::unique_ptr<PropPart>& propPart : types[instance.propType].propParts)
        {
            propPart->mesh.draw();
        }
    }
}


void Props::drawLit(const Shader& shader, GLuint albedoUnit, GLuint normalUnit) const
{
    for (const PropInstance& instance : instances)
    {
        shader.setModel(instance.model);

        for (const std::unique_ptr<PropPart>& propPart : types[instance.propType].propParts)
        {
            const Material& material = propPart->material;

            bindTexture(albedoUnit, material.albedo);

            bool hasNormalMap = (material.normalMap != 0);
            shader.setBool("useNormalMap", hasNormalMap);

            if (hasNormalMap) 
            {
                bindTexture(normalUnit, material.normalMap);
            }

            propPart->mesh.draw();
        }
    }
}
