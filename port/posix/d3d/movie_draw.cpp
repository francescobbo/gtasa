// Draws one intro movie frame (platform/movie.cpp) over the whole window: a texture on a full-screen triangle.
// It runs on the GL context of the game's window and leaves the GL state as it found it (librw and the D3D9
// device cache theirs; invalidateGlState makes librw look again).
#include "../platform/platform.h"
#include "src/gl/glad/glad.h"
#include <SDL3/SDL.h>
#include <stdio.h>

namespace rw { namespace gl3 { void invalidateGlState(void); } }

namespace {

GLuint gProg, gVao, gTex;

bool Init() {
    if (gProg)
        return true;
    const char* vs =
        "#version 150\n"
        "out vec2 uv;\n"
        "void main(){ vec2 p = vec2(float((gl_VertexID << 1) & 2), float(gl_VertexID & 2));\n"
        "  uv = vec2(p.x, 1.0 - p.y); gl_Position = vec4(p * 2.0 - 1.0, 0.0, 1.0); }\n";
    const char* fs =
        "#version 150\n"
        "in vec2 uv; out vec4 color; uniform sampler2D tex;\n"
        "void main(){ color = vec4(texture(tex, uv).rgb, 1.0); }\n";
    GLuint v = glCreateShader(GL_VERTEX_SHADER), f = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(v, 1, &vs, nullptr);
    glCompileShader(v);
    glShaderSource(f, 1, &fs, nullptr);
    glCompileShader(f);
    gProg = glCreateProgram();
    glAttachShader(gProg, v);
    glAttachShader(gProg, f);
    glLinkProgram(gProg);
    GLint ok = 0;
    glGetProgramiv(gProg, GL_LINK_STATUS, &ok);
    glDeleteShader(v);
    glDeleteShader(f);
    if (!ok) {
        fprintf(stderr, "[port] movie: shader link failed\n");
        glDeleteProgram(gProg);
        gProg = 0;
        return false;
    }
    glGenVertexArrays(1, &gVao);
    glGenTextures(1, &gTex);
    glBindTexture(GL_TEXTURE_2D, gTex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glUseProgram(gProg);
    glUniform1i(glGetUniformLocation(gProg, "tex"), 0);
    return true;
}

void Draw(const unsigned char* rgba, int w, int h) {
    SDL_Window* win = SDL_GL_GetCurrentWindow();
    if (!win || !Init())
        return;
    int pw, ph;
    SDL_GetWindowSizeInPixels(win, &pw, &ph);

    GLint prog, vao, tex, fbo, vp[4], unit, unpack;
    GLboolean depth = glIsEnabled(GL_DEPTH_TEST), blend = glIsEnabled(GL_BLEND), cull = glIsEnabled(GL_CULL_FACE),
              scissor = glIsEnabled(GL_SCISSOR_TEST);
    glGetIntegerv(GL_CURRENT_PROGRAM, &prog);
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &vao);
    glGetIntegerv(GL_ACTIVE_TEXTURE, &unit);
    glActiveTexture(GL_TEXTURE0);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &tex);
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &fbo);
    glGetIntegerv(GL_VIEWPORT, vp);
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &unpack);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);
    glDisable(GL_SCISSOR_TEST);
    glViewport(0, 0, pw, ph);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glBindTexture(GL_TEXTURE_2D, gTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    glUseProgram(gProg);
    glBindVertexArray(gVao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    SDL_GL_SwapWindow(win);

    glBindVertexArray(vao);
    glUseProgram(prog);
    glBindTexture(GL_TEXTURE_2D, tex);
    glActiveTexture(unit);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glViewport(vp[0], vp[1], vp[2], vp[3]);
    glPixelStorei(GL_UNPACK_ALIGNMENT, unpack);
    if (depth) glEnable(GL_DEPTH_TEST);
    if (blend) glEnable(GL_BLEND);
    if (cull) glEnable(GL_CULL_FACE);
    if (scissor) glEnable(GL_SCISSOR_TEST);
    rw::gl3::invalidateGlState();
}

struct Register {
    Register() { port::MovieDrawHook = &Draw; }
} gRegister;

}  // namespace
