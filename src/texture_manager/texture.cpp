#include "texture.h"

#include <fmt/core.h>
#include <stb_image.h>

#include <iostream>

Texture::Texture(unsigned int texture_handle) : texture_handle_(texture_handle) {}

TextureBuilder::TextureBuilder(std::string_view image_file) : image_file_(image_file) {}

TextureBuilder& TextureBuilder::SetWrapS(int wrap_s) {
    wrap_s_ = wrap_s;
    return *this;
}

TextureBuilder& TextureBuilder::SetWrapT(int wrap_t) {
    wrap_t_ = wrap_t;
    return *this;
}

TextureBuilder& TextureBuilder::SetMinFilter(int min_filter) {
    min_filter_ = min_filter;
    return *this;
}

TextureBuilder& TextureBuilder::SetMagFilter(int mag_filter) {
    mag_filter_ = mag_filter;
    return *this;
}

Texture TextureBuilder::Build() {
    unsigned int texture_handle;
    glGenTextures(1, &texture_handle);
    glBindTexture(GL_TEXTURE_2D, texture_handle);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap_s_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap_t_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, min_filter_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, mag_filter_);

    int width, height, nrChannels;
    unsigned char* data = stbi_load(fmt::format("{}/{}", kImagePath, image_file_).c_str(), &width,
                                    &height, &nrChannels, 0);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, rgb_mode_, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        stbi_image_free(data);
    } else {
        std::cerr << fmt::format("Failed to load image {}", image_file_);
    }

    Texture texture(texture_handle);
    return texture;
}

TextureBuilder& TextureBuilder::SetRGBMode(int rgb_mode) {
    rgb_mode_ = rgb_mode;
    return *this;
}

void Texture::Activate(int index, ShaderProgram shader) {
    glActiveTexture(GL_TEXTURE0 + index);
    glBindTexture(GL_TEXTURE_2D, texture_handle_);
    shader.SetInt(fmt::format("texture{}", index), index);
}