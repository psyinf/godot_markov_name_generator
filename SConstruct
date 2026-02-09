#!/usr/bin/env python
import os
import sys

if sys.platform == "linux" or sys.platform == "linux2":
    default_platform = "linux"
elif sys.platform == "darwin":
    default_platform = "macos"
elif sys.platform == "win32":
    default_platform = "windows"
else:
    default_platform = ""

env = SConscript("godot-cpp/SConscript")

opts = Variables([], ARGUMENTS)

opts.Add(EnumVariable(
    key="platform",
    help="Target platform",
    default=env.get("platform", default_platform),
    allowed_values=("linux", "macos", "windows", "android", "ios", "web"),
))
opts.Add(EnumVariable(
    key="target",
    help="Compilation target",
    default=env.get("target", "template_debug"),
    allowed_values=("editor", "template_release", "template_debug"),
))
opts.Add(
    PathVariable(
        key="target_path",
        help="The path where the library will be placed.",
        default=env.get("target_path", "demo/addons/markov_names/bin/"),
    )
)
opts.Add(
    PathVariable(
        key="target_name",
        help="The library name.",
        default=env.get("target_name", "libmarkov_names"),
    )
)

opts.Update(env)

# Source files  - separate internal C++ from Godot wrappers
internal_sources = Glob("src/internal/*.cpp")
wrapper_sources = Glob("src/wrappers/*.cpp")
register_sources = Glob("src/*.cpp")

sources = internal_sources + wrapper_sources + register_sources

# Build the library
if env["platform"] == "macos":
    library = env.SharedLibrary(
        "{0}/{1}.{2}.{3}.framework/{1}.{2}.{3}".format(
            env["target_path"],
            env["target_name"],
            env["platform"],
            env["target"],
        ),
        source=sources,
    )
else:
    library = env.SharedLibrary(
        "{}/{}.{}.{}.{}{}".format(
            env["target_path"],
            env["target_name"],
            env["platform"],
            env["target"],
            env["arch"],
            env["SHLIBSUFFIX"],
        ),
        source=sources,
    )

Default(library)
Help(opts.GenerateHelpText(env))
