#include <iostream>
#include <vector>
#include <string>

class Texture
{
    private:
    std::string path;

    public:
    Texture() : path("") {}
    Texture(const std::string& path) : path(path) {}
    ~Texture() {}
    void Draw() {std::cout << "PNG with path" << this->path << "has drown" << std::endl;}
};

class TextureManager
{
    private:
    std::map<std::string, std::shared_ptr<Texture>> mappp;

    public:
    std::shared_ptr<Texture> Load(const std::string& path) 
    {
        std::map<std::string, std::shared_ptr<Texture>>::iterator it = mappp.find(path);
        if (it == mappp.end())
        {
            std::shared_ptr<Texture> texture = std::make_shared<Texture>(path);
            mappp[path] = texture;
            return texture;
        }
        else return it->second;
    }
}