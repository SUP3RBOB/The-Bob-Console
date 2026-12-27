import os
import subprocess
import sys
from os.path import join

Import("env")

devkitpro = os.environ.get("DEVKITPRO")
if not devkitpro:
    raise RuntimeError("DEVKITPRO environment variable is not set.")

ext = ".exe" if sys.platform == "win32" else ""
tools_bin = join(devkitpro, "tools", "bin")
elf2nro = join(tools_bin, f"elf2nro{ext}")

project_dir = env.subst("$PROJECT_DIR")
build_dir = env.subst("$BUILD_DIR")
prog_name = env.subst("$PROGNAME")
romfs_dir = join(project_dir, "sdcard")
nacp_dir = join(project_dir, "platforms", "switch", "bobconsole.nacp")

def build_nro(source, target, env):
    elf_path = join(build_dir, f"{prog_name}.elf")
    out_nro = join(build_dir, f"{prog_name}.nro")

    cmd = [elf2nro, elf_path, out_nro]
    cmd.append(f"--nacp={nacp_dir}")
    cmd.append(f"--romfsdir={romfs_dir}")

    subprocess.run(cmd, check=True)
    print(f"[nro] wrote {out_nro} ({os.path.getsize(out_nro)} bytes)")


elf_target = join(build_dir, f"{prog_name}.elf")
env.AddPostAction(elf_target, build_nro)