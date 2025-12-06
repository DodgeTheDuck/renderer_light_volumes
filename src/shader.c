#include "shader.h"
#include "err.h"

bool shader_create(Shader *shader, const char *vertex_src, const char *fragment_src)
{
    if (!shader || !vertex_src || !fragment_src)
        return false;

    shader->program_id = 0;

    // compile vertex shader
    GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader, 1, &vertex_src, NULL);
    glCompileShader(vertex_shader);    


    GLint success;
    glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char info_log[512];
        glGetShaderInfoLog(vertex_shader, 512, NULL, info_log);
        fprintf(stderr, "Vertex Shader compilation failed: %s\n", info_log);
        glDeleteShader(vertex_shader);
        return false;
    }

    // compile fragment shader
    GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader, 1, &fragment_src, NULL);
    glCompileShader(fragment_shader);
    
    glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char info_log[512];
        glGetShaderInfoLog(fragment_shader, 512, NULL, info_log);
        fprintf(stderr, "Fragment Shader compilation failed: %s\n", info_log);
        glDeleteShader(vertex_shader);
        glDeleteShader(fragment_shader);
        return false;
    }

    // link shader program
    GLuint shader_program = glCreateProgram();
    glAttachShader(shader_program, vertex_shader);
    glAttachShader(shader_program, fragment_shader);
    glLinkProgram(shader_program);
    
    glGetProgramiv(shader_program, GL_LINK_STATUS, &success);
    if (!success)
    {
        char info_log[512];
        glGetProgramInfoLog(shader_program, 512, NULL, info_log);
        fprintf(stderr, "Shader link failed: %s\n", info_log);
        glDeleteShader(vertex_shader);
        glDeleteShader(fragment_shader);
        glDeleteProgram(shader_program);
        return false;
    }

    // resulting shader object
    shader->program_id = shader_program;
    // cleanup
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    ASSERT_NO_GL_ERROR();

    return true;
}

void shader_bind(Shader *shader)
{
    if(!shader) return;
    glUseProgram(shader->program_id);
}

void shader_unbind(Shader *shader)
{
    (void)shader;
    glUseProgram(0);
}

void shader_set_int(Shader *shader, const char *name, int value)
{
    if(!shader) return;
    GLint location = glGetUniformLocation(shader->program_id, name);
    glUniform1i(location, value);
}

void shader_destroy(Shader *shader)
{
    if(!shader || shader->program_id == 0) return;
    glDeleteProgram(shader->program_id);
    shader->program_id = 0;
}
