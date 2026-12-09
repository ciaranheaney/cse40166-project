#include "Shader.hpp"

Shader::Shader(const std::string& vertFilepath, const std::string& fragFilepath, GLuint matricesBindingPoint)
{
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, readFile(vertFilepath), vertFilepath);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, readFile(fragFilepath), fragFilepath);

    program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success)
    {
        char log[1024];
        glGetProgramInfoLog(program, 1024, NULL, log);
        std::cerr << "Shader program linking failed (" << vertFilepath << ", " << fragFilepath << "):\n" << log << '\n';
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    GLuint blockIndex = glGetUniformBlockIndex(program, "Matrices");
    if (blockIndex != GL_INVALID_INDEX)
    {
        glUniformBlockBinding(program, blockIndex, matricesBindingPoint);
    }
}


Shader::~Shader()
{
    if (program != 0) glDeleteProgram(program);
}


std::string Shader::readFile(const std::string& filepath)
{
    std::string contents, line;
    std::ifstream file{filepath};

    if (!file)
    {
        std::cerr << "Failed to open file: " << filepath << '\n';
        return "";
    }

    while (std::getline(file, line))
    {
        contents += line + '\n';
    }

    return contents;
}


GLuint Shader::compileShader(GLenum type, const std::string& source, const std::string& label)
{
    const char* code = source.c_str();
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &code, NULL);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char log[1024];
        glGetShaderInfoLog(shader, 1024, NULL, log);
        std::cerr << label << " shader compilation failed:\n" << log << '\n';
    }

    return shader;
}


bool Shader::bind() const
{
    glUseProgram(program);
    return true;
}


void Shader::unbind() const
{
    glUseProgram(0);
}


void Shader::draw(const Mesh& mesh, const glm::mat4& model) const
{
    setModel(model);
    mesh.draw();
}


GLint Shader::getUniformLocation(const std::string& name) const
{
    GLint location = glGetUniformLocation(program, name.c_str());
    uniforms[name] = location;

    return location;
}


void Shader::setInt(const std::string& name, int value) const
{
    glUniform1i(getUniformLocation(name), value);
}


void Shader::setBool(const std::string& name, bool value) const
{
    glUniform1i(getUniformLocation(name), value ? 1 : 0);
}


void Shader::setFloat(const std::string& name, float value) const
{
    glUniform1f(getUniformLocation(name), value);
}


void Shader::setVec3(const std::string& name, const glm::vec3& value) const
{
    glUniform3fv(getUniformLocation(name), 1, glm::value_ptr(value));
}


void Shader::setMat4(const std::string& name, const glm::mat4& value) const
{
    glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
}
