#include "Loader.h"
#include "Material.h"

class Model
{
private:
   unsigned int m_ModelID;
   std::vector<Mesh*> vertices;
   std::unordered_map<std::string , Material*> materials;

public:
   Model(
      const std::vector<Mesh*>& vertexList,
      const std::unordered_map<std::string, Material*>& materialList
   )
      : vertices(vertexList), materials(materialList)
   {
   }

   ~Model() {}

   void draw()
   {
      for (auto& vertex : vertices)
      {
         vertex->mainShader.setMaterial(
               *materials.at(vertex->useMaterial)
         );

         vertex->draw();
      }
   }

};
