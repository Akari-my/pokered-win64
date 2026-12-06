/* Generated: resolves GLES2 entry points at runtime via SDL. */
#include <SDL.h>
#include <GLES2/gl2.h>

static void* gbrt_gl_proc(const char* name) {
    return (void*)SDL_GL_GetProcAddress(name);
}

typedef void (GL_APIENTRY *PFN_glActiveTexture)(GLenum texture);
static PFN_glActiveTexture p_glActiveTexture;
void GL_APIENTRY glActiveTexture(GLenum texture) {
    if (!p_glActiveTexture) p_glActiveTexture = (PFN_glActiveTexture)gbrt_gl_proc("glActiveTexture");
    p_glActiveTexture(texture);
}

typedef void (GL_APIENTRY *PFN_glAttachShader)(GLuint program, GLuint shader);
static PFN_glAttachShader p_glAttachShader;
void GL_APIENTRY glAttachShader(GLuint program, GLuint shader) {
    if (!p_glAttachShader) p_glAttachShader = (PFN_glAttachShader)gbrt_gl_proc("glAttachShader");
    p_glAttachShader(program, shader);
}

typedef void (GL_APIENTRY *PFN_glBindBuffer)(GLenum target, GLuint buffer);
static PFN_glBindBuffer p_glBindBuffer;
void GL_APIENTRY glBindBuffer(GLenum target, GLuint buffer) {
    if (!p_glBindBuffer) p_glBindBuffer = (PFN_glBindBuffer)gbrt_gl_proc("glBindBuffer");
    p_glBindBuffer(target, buffer);
}

typedef void (GL_APIENTRY *PFN_glBlendEquation)(GLenum mode);
static PFN_glBlendEquation p_glBlendEquation;
void GL_APIENTRY glBlendEquation(GLenum mode) {
    if (!p_glBlendEquation) p_glBlendEquation = (PFN_glBlendEquation)gbrt_gl_proc("glBlendEquation");
    p_glBlendEquation(mode);
}

typedef void (GL_APIENTRY *PFN_glBlendEquationSeparate)(GLenum modeRGB, GLenum modeAlpha);
static PFN_glBlendEquationSeparate p_glBlendEquationSeparate;
void GL_APIENTRY glBlendEquationSeparate(GLenum modeRGB, GLenum modeAlpha) {
    if (!p_glBlendEquationSeparate) p_glBlendEquationSeparate = (PFN_glBlendEquationSeparate)gbrt_gl_proc("glBlendEquationSeparate");
    p_glBlendEquationSeparate(modeRGB, modeAlpha);
}

typedef void (GL_APIENTRY *PFN_glBlendFuncSeparate)(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha);
static PFN_glBlendFuncSeparate p_glBlendFuncSeparate;
void GL_APIENTRY glBlendFuncSeparate(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha) {
    if (!p_glBlendFuncSeparate) p_glBlendFuncSeparate = (PFN_glBlendFuncSeparate)gbrt_gl_proc("glBlendFuncSeparate");
    p_glBlendFuncSeparate(sfactorRGB, dfactorRGB, sfactorAlpha, dfactorAlpha);
}

typedef void (GL_APIENTRY *PFN_glBufferData)(GLenum target, GLsizeiptr size, const void *data, GLenum usage);
static PFN_glBufferData p_glBufferData;
void GL_APIENTRY glBufferData(GLenum target, GLsizeiptr size, const void *data, GLenum usage) {
    if (!p_glBufferData) p_glBufferData = (PFN_glBufferData)gbrt_gl_proc("glBufferData");
    p_glBufferData(target, size, data, usage);
}

typedef void (GL_APIENTRY *PFN_glBufferSubData)(GLenum target, GLintptr offset, GLsizeiptr size, const void *data);
static PFN_glBufferSubData p_glBufferSubData;
void GL_APIENTRY glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const void *data) {
    if (!p_glBufferSubData) p_glBufferSubData = (PFN_glBufferSubData)gbrt_gl_proc("glBufferSubData");
    p_glBufferSubData(target, offset, size, data);
}

typedef void (GL_APIENTRY *PFN_glCompileShader)(GLuint shader);
static PFN_glCompileShader p_glCompileShader;
void GL_APIENTRY glCompileShader(GLuint shader) {
    if (!p_glCompileShader) p_glCompileShader = (PFN_glCompileShader)gbrt_gl_proc("glCompileShader");
    p_glCompileShader(shader);
}

typedef GLuint (GL_APIENTRY *PFN_glCreateProgram)(void);
static PFN_glCreateProgram p_glCreateProgram;
GLuint GL_APIENTRY glCreateProgram(void) {
    if (!p_glCreateProgram) p_glCreateProgram = (PFN_glCreateProgram)gbrt_gl_proc("glCreateProgram");
    return p_glCreateProgram();
}

typedef GLuint (GL_APIENTRY *PFN_glCreateShader)(GLenum type);
static PFN_glCreateShader p_glCreateShader;
GLuint GL_APIENTRY glCreateShader(GLenum type) {
    if (!p_glCreateShader) p_glCreateShader = (PFN_glCreateShader)gbrt_gl_proc("glCreateShader");
    return p_glCreateShader(type);
}

typedef void (GL_APIENTRY *PFN_glDeleteBuffers)(GLsizei n, const GLuint *buffers);
static PFN_glDeleteBuffers p_glDeleteBuffers;
void GL_APIENTRY glDeleteBuffers(GLsizei n, const GLuint *buffers) {
    if (!p_glDeleteBuffers) p_glDeleteBuffers = (PFN_glDeleteBuffers)gbrt_gl_proc("glDeleteBuffers");
    p_glDeleteBuffers(n, buffers);
}

typedef void (GL_APIENTRY *PFN_glDeleteProgram)(GLuint program);
static PFN_glDeleteProgram p_glDeleteProgram;
void GL_APIENTRY glDeleteProgram(GLuint program) {
    if (!p_glDeleteProgram) p_glDeleteProgram = (PFN_glDeleteProgram)gbrt_gl_proc("glDeleteProgram");
    p_glDeleteProgram(program);
}

typedef void (GL_APIENTRY *PFN_glDeleteShader)(GLuint shader);
static PFN_glDeleteShader p_glDeleteShader;
void GL_APIENTRY glDeleteShader(GLuint shader) {
    if (!p_glDeleteShader) p_glDeleteShader = (PFN_glDeleteShader)gbrt_gl_proc("glDeleteShader");
    p_glDeleteShader(shader);
}

typedef void (GL_APIENTRY *PFN_glDetachShader)(GLuint program, GLuint shader);
static PFN_glDetachShader p_glDetachShader;
void GL_APIENTRY glDetachShader(GLuint program, GLuint shader) {
    if (!p_glDetachShader) p_glDetachShader = (PFN_glDetachShader)gbrt_gl_proc("glDetachShader");
    p_glDetachShader(program, shader);
}

typedef void (GL_APIENTRY *PFN_glDisableVertexAttribArray)(GLuint index);
static PFN_glDisableVertexAttribArray p_glDisableVertexAttribArray;
void GL_APIENTRY glDisableVertexAttribArray(GLuint index) {
    if (!p_glDisableVertexAttribArray) p_glDisableVertexAttribArray = (PFN_glDisableVertexAttribArray)gbrt_gl_proc("glDisableVertexAttribArray");
    p_glDisableVertexAttribArray(index);
}

typedef void (GL_APIENTRY *PFN_glEnableVertexAttribArray)(GLuint index);
static PFN_glEnableVertexAttribArray p_glEnableVertexAttribArray;
void GL_APIENTRY glEnableVertexAttribArray(GLuint index) {
    if (!p_glEnableVertexAttribArray) p_glEnableVertexAttribArray = (PFN_glEnableVertexAttribArray)gbrt_gl_proc("glEnableVertexAttribArray");
    p_glEnableVertexAttribArray(index);
}

typedef void (GL_APIENTRY *PFN_glGenBuffers)(GLsizei n, GLuint *buffers);
static PFN_glGenBuffers p_glGenBuffers;
void GL_APIENTRY glGenBuffers(GLsizei n, GLuint *buffers) {
    if (!p_glGenBuffers) p_glGenBuffers = (PFN_glGenBuffers)gbrt_gl_proc("glGenBuffers");
    p_glGenBuffers(n, buffers);
}

typedef GLint (GL_APIENTRY *PFN_glGetAttribLocation)(GLuint program, const GLchar *name);
static PFN_glGetAttribLocation p_glGetAttribLocation;
GLint GL_APIENTRY glGetAttribLocation(GLuint program, const GLchar *name) {
    if (!p_glGetAttribLocation) p_glGetAttribLocation = (PFN_glGetAttribLocation)gbrt_gl_proc("glGetAttribLocation");
    return p_glGetAttribLocation(program, name);
}

typedef void (GL_APIENTRY *PFN_glGetProgramInfoLog)(GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog);
static PFN_glGetProgramInfoLog p_glGetProgramInfoLog;
void GL_APIENTRY glGetProgramInfoLog(GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog) {
    if (!p_glGetProgramInfoLog) p_glGetProgramInfoLog = (PFN_glGetProgramInfoLog)gbrt_gl_proc("glGetProgramInfoLog");
    p_glGetProgramInfoLog(program, bufSize, length, infoLog);
}

typedef void (GL_APIENTRY *PFN_glGetProgramiv)(GLuint program, GLenum pname, GLint *params);
static PFN_glGetProgramiv p_glGetProgramiv;
void GL_APIENTRY glGetProgramiv(GLuint program, GLenum pname, GLint *params) {
    if (!p_glGetProgramiv) p_glGetProgramiv = (PFN_glGetProgramiv)gbrt_gl_proc("glGetProgramiv");
    p_glGetProgramiv(program, pname, params);
}

typedef void (GL_APIENTRY *PFN_glGetShaderInfoLog)(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog);
static PFN_glGetShaderInfoLog p_glGetShaderInfoLog;
void GL_APIENTRY glGetShaderInfoLog(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog) {
    if (!p_glGetShaderInfoLog) p_glGetShaderInfoLog = (PFN_glGetShaderInfoLog)gbrt_gl_proc("glGetShaderInfoLog");
    p_glGetShaderInfoLog(shader, bufSize, length, infoLog);
}

typedef void (GL_APIENTRY *PFN_glGetShaderiv)(GLuint shader, GLenum pname, GLint *params);
static PFN_glGetShaderiv p_glGetShaderiv;
void GL_APIENTRY glGetShaderiv(GLuint shader, GLenum pname, GLint *params) {
    if (!p_glGetShaderiv) p_glGetShaderiv = (PFN_glGetShaderiv)gbrt_gl_proc("glGetShaderiv");
    p_glGetShaderiv(shader, pname, params);
}

typedef GLint (GL_APIENTRY *PFN_glGetUniformLocation)(GLuint program, const GLchar *name);
static PFN_glGetUniformLocation p_glGetUniformLocation;
GLint GL_APIENTRY glGetUniformLocation(GLuint program, const GLchar *name) {
    if (!p_glGetUniformLocation) p_glGetUniformLocation = (PFN_glGetUniformLocation)gbrt_gl_proc("glGetUniformLocation");
    return p_glGetUniformLocation(program, name);
}

typedef void (GL_APIENTRY *PFN_glGetVertexAttribPointerv)(GLuint index, GLenum pname, void **pointer);
static PFN_glGetVertexAttribPointerv p_glGetVertexAttribPointerv;
void GL_APIENTRY glGetVertexAttribPointerv(GLuint index, GLenum pname, void **pointer) {
    if (!p_glGetVertexAttribPointerv) p_glGetVertexAttribPointerv = (PFN_glGetVertexAttribPointerv)gbrt_gl_proc("glGetVertexAttribPointerv");
    p_glGetVertexAttribPointerv(index, pname, pointer);
}

typedef void (GL_APIENTRY *PFN_glGetVertexAttribiv)(GLuint index, GLenum pname, GLint *params);
static PFN_glGetVertexAttribiv p_glGetVertexAttribiv;
void GL_APIENTRY glGetVertexAttribiv(GLuint index, GLenum pname, GLint *params) {
    if (!p_glGetVertexAttribiv) p_glGetVertexAttribiv = (PFN_glGetVertexAttribiv)gbrt_gl_proc("glGetVertexAttribiv");
    p_glGetVertexAttribiv(index, pname, params);
}

typedef GLboolean (GL_APIENTRY *PFN_glIsProgram)(GLuint program);
static PFN_glIsProgram p_glIsProgram;
GLboolean GL_APIENTRY glIsProgram(GLuint program) {
    if (!p_glIsProgram) p_glIsProgram = (PFN_glIsProgram)gbrt_gl_proc("glIsProgram");
    return p_glIsProgram(program);
}

typedef void (GL_APIENTRY *PFN_glLinkProgram)(GLuint program);
static PFN_glLinkProgram p_glLinkProgram;
void GL_APIENTRY glLinkProgram(GLuint program) {
    if (!p_glLinkProgram) p_glLinkProgram = (PFN_glLinkProgram)gbrt_gl_proc("glLinkProgram");
    p_glLinkProgram(program);
}

typedef void (GL_APIENTRY *PFN_glShaderSource)(GLuint shader, GLsizei count, const GLchar *const*string, const GLint *length);
static PFN_glShaderSource p_glShaderSource;
void GL_APIENTRY glShaderSource(GLuint shader, GLsizei count, const GLchar *const*string, const GLint *length) {
    if (!p_glShaderSource) p_glShaderSource = (PFN_glShaderSource)gbrt_gl_proc("glShaderSource");
    p_glShaderSource(shader, count, string, length);
}

typedef void (GL_APIENTRY *PFN_glUniform1f)(GLint location, GLfloat v0);
static PFN_glUniform1f p_glUniform1f;
void GL_APIENTRY glUniform1f(GLint location, GLfloat v0) {
    if (!p_glUniform1f) p_glUniform1f = (PFN_glUniform1f)gbrt_gl_proc("glUniform1f");
    p_glUniform1f(location, v0);
}

typedef void (GL_APIENTRY *PFN_glUniform1i)(GLint location, GLint v0);
static PFN_glUniform1i p_glUniform1i;
void GL_APIENTRY glUniform1i(GLint location, GLint v0) {
    if (!p_glUniform1i) p_glUniform1i = (PFN_glUniform1i)gbrt_gl_proc("glUniform1i");
    p_glUniform1i(location, v0);
}

typedef void (GL_APIENTRY *PFN_glUniform2f)(GLint location, GLfloat v0, GLfloat v1);
static PFN_glUniform2f p_glUniform2f;
void GL_APIENTRY glUniform2f(GLint location, GLfloat v0, GLfloat v1) {
    if (!p_glUniform2f) p_glUniform2f = (PFN_glUniform2f)gbrt_gl_proc("glUniform2f");
    p_glUniform2f(location, v0, v1);
}

typedef void (GL_APIENTRY *PFN_glUniformMatrix4fv)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
static PFN_glUniformMatrix4fv p_glUniformMatrix4fv;
void GL_APIENTRY glUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value) {
    if (!p_glUniformMatrix4fv) p_glUniformMatrix4fv = (PFN_glUniformMatrix4fv)gbrt_gl_proc("glUniformMatrix4fv");
    p_glUniformMatrix4fv(location, count, transpose, value);
}

typedef void (GL_APIENTRY *PFN_glUseProgram)(GLuint program);
static PFN_glUseProgram p_glUseProgram;
void GL_APIENTRY glUseProgram(GLuint program) {
    if (!p_glUseProgram) p_glUseProgram = (PFN_glUseProgram)gbrt_gl_proc("glUseProgram");
    p_glUseProgram(program);
}

typedef void (GL_APIENTRY *PFN_glVertexAttribPointer)(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer);
static PFN_glVertexAttribPointer p_glVertexAttribPointer;
void GL_APIENTRY glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer) {
    if (!p_glVertexAttribPointer) p_glVertexAttribPointer = (PFN_glVertexAttribPointer)gbrt_gl_proc("glVertexAttribPointer");
    p_glVertexAttribPointer(index, size, type, normalized, stride, pointer);
}
