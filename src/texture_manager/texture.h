#ifndef TEXTURE_H
#define TEXTURE_H
#include <glad/glad.h>

#include <string>
#include <string_view>

#include "../shader_manager/shader.h"

class Texture {
   public:
    friend class TextureBuilder;

    /**
    @param index the index of texture array, start from 0
     */
    void Activate(int index, ShaderProgram shader);

   private:
    Texture(unsigned int texture_handle);
    unsigned int texture_handle_;
};

class TextureBuilder {
   public:
    TextureBuilder(std::string_view image_file);
    TextureBuilder& SetWrapS(int wrap_s);
    TextureBuilder& SetWrapT(int wrap_t);
    TextureBuilder& SetMagFilter(int mag_filter);
    TextureBuilder& SetMinFilter(int min_filter);
    TextureBuilder& SetRGBMode(int rgb_mode);

    Texture Build();

   private:
    const std::string kImagePath = "/Users/cukesheep/flare/assets/images";
    std::string image_file_;
    int wrap_s_ = GL_REPEAT;
    int wrap_t_ = GL_REPEAT;
    int min_filter_ = GL_LINEAR_MIPMAP_LINEAR;
    int mag_filter_ = GL_LINEAR;
    int rgb_mode_ = GL_RGB;
};
#endif