#ifndef SHADER_LOADER_H
#define SHADER_LOADER_H
#include <fmt/format.h>

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

enum ShaderType { kVertex, kFragment, kGeometry };

class ShaderLoader {
   private:
    const std::string kShaderPath = "/Users/cukesheep/flare/shader";

    std::string getFileExtension(std::string_view filename) {
        size_t pos = filename.find_last_of('.');
        if (pos == std::string::npos) {
            return "";
        }
        return std::string(filename).substr(pos + 1);
    }

   public:
    std::string getShaderSource(std::string_view filename, ShaderType shader_type) {
        // check the type and shader file prefix
        std::string extension = getFileExtension(filename);
        switch (shader_type) {
            case kVertex:
                if (extension != "vert")
                    throw std::runtime_error(
                        "Failed to create vertex shader because wrong prefix file");
                break;
            case kFragment:
                if (extension != "frag")
                    throw std::runtime_error(
                        "Failed to create fragment shader because wrong prefix file");
                break;
            case kGeometry:
                if (extension != "comp")
                    throw std::runtime_error(
                        "Failed to create compute shader because wrong prefix file");
        }

        std::string file_path = fmt::format("{}/{}", kShaderPath, filename);
        std::ifstream file(file_path, std::ios::binary | std::ios::ate);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open file " + file_path);
        }
        std::streamsize size = file.tellg();
        file.seekg(0, std::ios::beg);

        std::string buffer(size, '\0');
        if (file.read(buffer.data(), size)) {
            return buffer;
        }
        throw std::runtime_error("Failed to read file " + file_path);
    }
};
#endif