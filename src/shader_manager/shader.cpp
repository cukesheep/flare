// clang-format off

#include <fmt/core.h>

#include "shader_loader.h"
#include "shader.h"
// clang-format on

Shader::Shader(std::string_view filename, ShaderType shader_type) {
    ShaderLoader shader_loader;
    std::string shader_source_str = shader_loader.getShaderSource(filename, shader_type);
    const char* shader_source = shader_source_str.c_str();

    switch (shader_type) {
        case kVertex:
            shader_handle_ = glCreateShader(GL_VERTEX_SHADER);
            break;
        case kFragment:
            shader_handle_ = glCreateShader(GL_FRAGMENT_SHADER);
            break;
        case kGeometry:
            shader_handle_ = glCreateShader(GL_GEOMETRY_SHADER);
    }
    glShaderSource(shader_handle_, 1, &shader_source, nullptr);
    glCompileShader(shader_handle_);

    int success;
    char info_log[512];
    glGetShaderiv(shader_handle_, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader_handle_, 512, nullptr, info_log);
        std::cerr << fmt::format("Error occured when compiling shader file {} :{}\n", filename,
                                 info_log);
    }
}

std::string Shader::getShaderTypeString(ShaderType shader_type) {
    switch (shader_type) {
        case kVertex:
            return "Vertex";
        case kFragment:
            return "Fragment";
        case kGeometry:
            return "Geometry";
    }
}

Shader::Shader(Shader&& other) {
    shader_handle_ = other.shader_handle_;
    other.shader_handle_ = 0;
    other.is_valid_ = false;
}

Shader& Shader::operator=(Shader&& other) {
    shader_handle_ = other.shader_handle_;
    other.shader_handle_ = 0;
    other.is_valid_ = false;
    return *this;
}

Shader::~Shader() {
    if (is_valid_) {
        glDeleteShader(shader_handle_);
    }
}

ShaderProgram::ShaderProgram(Shader&& vertex_shader, Shader&& fragment_shader,
                             std::optional<Shader> geometry_shader) {
    shader_program_handle_ = glCreateProgram();
    glAttachShader(shader_program_handle_, vertex_shader.shader_handle_);
    glAttachShader(shader_program_handle_, fragment_shader.shader_handle_);
    if (geometry_shader.has_value())
        glAttachShader(shader_program_handle_, geometry_shader->shader_handle_);
    glLinkProgram(shader_program_handle_);
    int success;
    char info_log[512];
    glGetProgramiv(shader_program_handle_, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shader_program_handle_, 512, nullptr, info_log);
        std::cerr << fmt::format("Failed to link shaders :{}", info_log);
    }
}

void ShaderProgram::Use() {
    glUseProgram(shader_program_handle_);
    kCurrentShaderProgram = shader_program_handle_;
}

void ShaderProgram::SetVec4(std::string_view key, glm::vec4 value) {
    if (!checkCurrentShaderProgram()) return;
    int location = glGetUniformLocation(shader_program_handle_, key.data());
    glUniform4f(location, value.x, value.y, value.z, value.w);
}

bool ShaderProgram::checkCurrentShaderProgram() {
    if (kCurrentShaderProgram == shader_program_handle_) return true;
    std::cerr << fmt::format(
        "Error::Current using shader ID:{} is not the shader ID:{} calling this function",
        kCurrentShaderProgram, shader_program_handle_);
    return false;
}

void ShaderProgram::SetInt(std::string_view key, int value) {
    if (!checkCurrentShaderProgram()) return;
    int location = glGetUniformLocation(shader_program_handle_, key.data());
    glUniform1i(location, value);
}
