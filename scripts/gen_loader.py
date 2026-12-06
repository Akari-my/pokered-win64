import re
import sys

gl2 = r"C:/Users/umber/Desktop/pokered-master/vendor/gles2/GLES2/gl2.h"
undef = sys.argv[1]
out = sys.argv[2]

names = [l.strip() for l in open(undef) if l.strip()]
src = open(gl2, encoding="utf-8", errors="replace").read()

decls = {}
for m in re.finditer(
    r"GL_APICALL\s+(.+?)\s+GL_APIENTRY\s+(gl\w+)\s*\(([^;]*?)\)\s*;", src, re.S
):
    ret, name, params = m.group(1).strip(), m.group(2), m.group(3).strip()
    decls[name] = (ret, params)

lines = [
    "/* Generated: resolves GLES2 entry points at runtime via SDL. */",
    "#include <SDL.h>",
    "#include <GLES2/gl2.h>",
    "",
    "static void* gbrt_gl_proc(const char* name) {",
    "    return (void*)SDL_GL_GetProcAddress(name);",
    "}",
    "",
]

missing = []
for name in names:
    if name not in decls:
        missing.append(name)
        continue
    ret, params = decls[name]
    if params == "void" or params == "":
        argnames = []
        param_list = "void"
    else:
        parts = [p.strip() for p in params.split(",")]
        argnames = [re.search(r"([A-Za-z_]\w*)\s*$", p).group(1) for p in parts]
        param_list = params
    args = ", ".join(argnames)
    lines.append("typedef %s (GL_APIENTRY *PFN_%s)(%s);" % (ret, name, param_list))
    lines.append("static PFN_%s p_%s;" % (name, name))
    lines.append("%s GL_APIENTRY %s(%s) {" % (ret, name, param_list))
    lines.append('    if (!p_%s) p_%s = (PFN_%s)gbrt_gl_proc("%s");' % (name, name, name, name))
    if ret == "void":
        lines.append("    p_%s(%s);" % (name, args))
    else:
        lines.append("    return p_%s(%s);" % (name, args))
    lines.append("}")
    lines.append("")

open(out, "w", encoding="utf-8").write("\n".join(lines))
print("generated", len(names) - len(missing), "wrappers")
if missing:
    print("MISSING DECLS:", missing)
