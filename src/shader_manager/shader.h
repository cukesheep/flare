#ifndef SHADER_H
#define SHADER_H
// clang-format off
#include <glm/vec4.hpp>
#include "shader_loader.h"
#include <string>
#include <string_view>
#include <glad/glad.h>
// clang-format on
class Shader {
   private:
    unsigned int shader_handle_;
    bool is_valid_ = true;

    std::string getShaderTypeString(ShaderType shader_type);

   public:
    Shader(std::string_view filename, ShaderType shader_type);
    ~Shader();
    Shader() = delete;
    Shader(Shader& other) = delete;
    Shader& operator=(Shader& other) = delete;
    Shader(Shader&& other);
    Shader& operator=(Shader&& other);

    friend class ShaderProgram;
};

class ShaderProgram {
   private:
    unsigned int shader_program_handle_;

    inline static unsigned int kCurrentShaderProgram = 0;

    bool checkCurrentShaderProgram();

   public:
    ShaderProgram(Shader&& vertex_shader, Shader&& fragment_shader,
                  std::optional<Shader> compute_shader = std::nullopt);

    void Use();

    void SetVec4(std::string_view key, glm::vec4 value);

    void SetInt(std::string_view key, int value);
};
#endif