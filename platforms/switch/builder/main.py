import os
import sys
import subprocess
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

# Paths
devkitpro = os.environ.get("DEVKITPRO")
if not devkitpro:
    raise RuntimeError("DEVKITPRO environment variable is not set.")

ext = ".exe" if sys.platform == "win32" else ""
bin_dir = join(devkitpro, "devkitA64", "bin")
project_dir = env.subst("$PROJECT_DIR")
libnx_dir = join(devkitpro, "libnx")
switch_specs = join(libnx_dir, "switch.specs")#.replace("\\", "/")

libnx_lib = join(libnx_dir, "lib")
portlibs_lib = join(devkitpro, "portlibs", "switch", "lib")

gcc = f"{bin_dir}/aarch64-none-elf-gcc{ext}"

try:
    gcc_version = subprocess.check_output([gcc, "-dumpfullversion"], text=True).strip()
except Exception:
    gcc_version = subprocess.check_output([gcc, "-dumpversion"], text=True).strip()

# Get DEVKITPRO compiler
env.Replace(
    CC=gcc,
    CXX=f"{bin_dir}/aarch64-none-elf-g++{ext}",
    AR=f"{bin_dir}/aarch64-none-elf-gcc-ar{ext}",
    AS=f"{bin_dir}/aarch64-none-elf-as{ext}",
    RANLIB=f"{bin_dir}/aarch64-none-elf-gcc-ranlib{ext}",
    LD=f"{bin_dir}/aarch64-none-elf-g++{ext}",
    OBJCOPY=f"{bin_dir}/aarch64-none-elf-objcopy{ext}",
    SIZE=f"{bin_dir}/aarch64-none-elf-size{ext}",
    PROGSUFFIX=".elf"
)

# Reload "compilation_db" tool
if "compiledb" in COMMAND_LINE_TARGETS:
    env.Tool("compilation_db")

# Restore C/C++ build flags as they were overridden by env.Tool
env.Append(CFLAGS=backup_cflags, CXXFLAGS=backup_cxxflags)

link_flags = [
    "-march=armv8-a+crc+crypto",
    "-mtune=cortex-a57",
    "-mtp=soft",
    "-fPIE",
    "-ffunction-sections",
    f"-specs={switch_specs}"
]

env.Append(LINKFLAGS=link_flags)

cc_flags = [
    "-march=armv8-a+crc+crypto",
    "-mtune=cortex-a57",
    "-mtp=soft",
    "-fPIE",
    "-ffunction-sections"
]

cxx_flags = [
    "-fno-exceptions",
    "-fno-rtti",
    f"-isystem{devkitpro}/devkitA64/aarch64-none-elf/include/c++/{gcc_version}",
    f"-isystem{devkitpro}/devkitA64/aarch64-none-elf/include/c++/{gcc_version}/aarch64-none-elf"
]

env.Append(CCFLAGS=cc_flags)
env.Append(CXXFLAGS=cxx_flags)

env.Append(LIBPATH=[libnx_lib, portlibs_lib])
env.Append(LIBS=["nx", "GLESv2", "EGL", "glapi", "drm_nouveau"])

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
