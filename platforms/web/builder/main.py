from os.path import join
from SCons.Script import COMMAND_LINE_TARGETS, AlwaysBuild, Default, DefaultEnvironment

env = DefaultEnvironment()

# Remove generic C/C++ tools
for k in ("CC", "CXX"):
    if k in env:
        del env[k]

# Preserve C and C++ build flags
backup_cflags = env.get("CFLAGS", [])
backup_cxxflags = env.get("CXXFLAGS", [])

# Get EMCC compiler
env.Replace(
    CC="emcc",
    CXX="em++",
    LINK="em++",
    AR="emar",
    RANLIB="emranlib",
    PROGSUFFIX=".html",
)

# Reload "compilation_db" tool
if "compiledb" in COMMAND_LINE_TARGETS:
    env.Tool("compilation_db")

# Restore C/C++ build flags as they were overridden by env.Tool
env.Append(CFLAGS=backup_cflags, CXXFLAGS=backup_cxxflags)

project_dir = env.subst("$PROJECT_DIR")
shell_html = join(project_dir, "platforms", "web", "shell.html")
sdcard = join(project_dir, "sdcard")

em_link_flags = [
    "-sWASM=1",
    "-sALLOW_MEMORY_GROWTH=1",
    "-sUSE_GLFW=3",
    "--shell-file", shell_html,
    "--preload-file", f"{sdcard}@sdcard"
]

env.Append(LINKFLAGS=em_link_flags)

#
# Target: Build executable program
#

target_bin = env.BuildProgram()

#
# Target: Execute binary
#

exec_action = env.VerboseAction(
    "$SOURCE $PROGRAM_ARGS", "Executing $SOURCE")

AlwaysBuild(env.Alias("exec", target_bin, exec_action))
AlwaysBuild(env.Alias("upload", target_bin, exec_action))

#
# Target: Print binary size
#

target_size = env.Alias("size", target_bin, env.VerboseAction(
    "$SIZEPRINTCMD", "Calculating size $SOURCE"))
AlwaysBuild(target_size)

#
# Default targets
#

Default([target_bin])
