import os
import pathlib
import subprocess
import shutil
import sys
import argparse
from enum import Enum

class CompileConfiguration(Enum):
  Debug = 0
  Release = 1

class CompileSettings():
  def __init__(self, optimise: bool, configuration: CompileConfiguration):
    self.optimise = optimise
    self.configuration = configuration

buildtargets = {}
compilers = {}
compile_settings = CompileSettings(optimise=False, configuration=CompileConfiguration.Debug)
output_folder = "build"
intermediates_folder = os.path.join(output_folder, "intermediates")
selected_compiler = None

resource_compiler = "tools/RC/RC.exe"

global_additional_preprocessor_definitions = []
global_additional_include_dirs = ["src/shared"]
global_additional_link_dirs = [output_folder]


build_arch = "x86"
build_checking_accuracy = False


class BuildTarget():
  def __init__(self, name: str, type: str, source_folder: str, target_dependencies: list[str], additional_include_directories: list[str] = None, additional_link_directories: list[str] = None, additional_link_binaries: list[str] = None):
    self.name = name
    self.output_type = type
    self.source_folder = source_folder
    self.target_dependencies = target_dependencies

    if additional_include_directories is None:
      additional_include_directories = []
    if additional_link_directories is None:
      additional_link_directories = []
    if additional_link_binaries is None:
      additional_link_binaries = []

    self.include_dirs = additional_include_directories + [source_folder]
    self.link_dirs = additional_link_directories
    self.additional_links = additional_link_binaries

    self.source_files = []
    self.resource_files = []

    files = [os.path.join(dp, f) for dp, dn, filenames in os.walk(self.source_folder) for f in filenames]
    for f in files:
      f = f.replace("\\", "/")
      if f.endswith(".cpp"):
        self.source_files.append(f)
      elif f.endswith(".rc"):
        self.resource_files.append(f)

    files = [os.path.join(dp, f) for dp, dn, filenames in os.walk("src/shared") for f in filenames]
    for f in files:
      f = f.replace("\\", "/")
      if f.endswith(".cpp"):
        self.source_files.append(f)

class Compiler():
  def __init__(self, name: str, compiler_root_path: str, relative_cl: str, relative_link: str, additional_include_directories: list[str], additional_link_directories: list[str]):
    self.name = name
    self.root_path = compiler_root_path
    self.cpp_compiler = os.path.join(compiler_root_path, relative_cl)
    self.cpp_linker = os.path.join(compiler_root_path, relative_link)
    self.features = []

    if additional_include_directories is None:
      additional_include_directories = []
    if additional_link_directories is None:
      additional_link_directories = []
    self.include_dirs = additional_include_directories + [os.path.join(compiler_root_path, "include")]
    self.link_dirs = additional_link_directories + [os.path.join(compiler_root_path, "lib"), os.path.join(compiler_root_path, f"lib/{build_arch}")]

  def construct_compiler_args_with_seperator(self, dirs: list[str], separator: str):
    s = ""
    for d in dirs:
      s += f"{separator}\"{d}\" "
    return s.strip()
  
  def get_out_object(self, input_file: str) -> str:
    return os.path.join(intermediates_folder, input_file.replace(".cpp", ".obj").replace(".rc", ".res"))

  def get_out_file(self, target: BuildTarget) -> str:
    return f"{output_folder}/{target.name}.{target.output_type}"

  # returns the path of the compiled object
  def compile_source_file(self, input_file: str, include_dirs: list[str] = None) -> str:
    if include_dirs is None:
      include_dirs = []

    includes = self.construct_compiler_args_with_seperator(include_dirs + self.include_dirs + global_additional_include_dirs, "/I")

    preprocess = ["WIN32", "_WINDOWS"]
    if "nullptr" not in self.features:
      preprocess.append("nullptr=0")

    if compile_settings.configuration == CompileConfiguration.Release:
      preprocess.append("NDEBUG")
    elif compile_settings.configuration == CompileConfiguration.Debug:
      preprocess.append("_DEBUG")
    else:
      print(f"Unknown configuration {str(compile_settings.configuration)}")
    preprocessor = self.construct_compiler_args_with_seperator(global_additional_preprocessor_definitions + preprocess, "/D")

    extra_compiler_args = ""
    if compile_settings.optimise:
      extra_compiler_args += "/O2 "
    
    if "gx" in self.features and build_checking_accuracy:
      extra_compiler_args += "/GX "

    out_obj = self.get_out_object(input_file)

    if not os.path.exists(pathlib.Path(out_obj).parent):
      os.makedirs(pathlib.Path(out_obj).parent)

    compile_command = f'"{self.cpp_compiler}" /nologo {extra_compiler_args} /Zi /Fd"{intermediates_folder}/" /MT /c {preprocessor} {includes} /Fo"{out_obj}" "{input_file}"'

    #print(compile_command)

    subprocess.call(compile_command)
    return out_obj

  def compile_resource_file(self, input_file: str) -> str:

    out_obj = self.get_out_object(input_file)

    compile_command = f'"{resource_compiler}" /fo"{out_obj}" {input_file}'

    subprocess.call(compile_command)

    return out_obj


  def link_target(self, objects: list[str], out_file: str, type: str, link_dirs: list[str] = None) -> str:

    linkdirectories = self.construct_compiler_args_with_seperator(link_dirs + self.link_dirs + global_additional_link_dirs, "/LIBPATH:")
    objs = self.construct_compiler_args_with_seperator(objects, "")

    extra_linker_args = ""
    if type == "dll":
      extra_linker_args += "/dll "

    if build_checking_accuracy:
      extra_linker_args += "/subsystem:windows "
    else:
      extra_linker_args += "/subsystem:console "

    link_command = f'"{self.cpp_linker}" /nologo /debug /fixed {extra_linker_args} /out:"{out_file}" {linkdirectories} {objs}'

    #print(link_command)

    subprocess.call(link_command)
    return out_file

  def build_target(self, target: BuildTarget):
    objects = []

    target_dependencies_source_dirs = []

    for dep in target.target_dependencies:
      target_dependencies_source_dirs.append(os.path.join("src", dep))

    for source in target.source_files:
      objects.append(self.compile_source_file(source, target.include_dirs + target_dependencies_source_dirs))

    for resource in target.resource_files:
      objects.append(self.compile_resource_file(resource))

    target_link_objects = []

    for dep in target.target_dependencies:
      target_link_objects.append(f"{dep}.lib")

    self.link_target(objects + target.additional_links + target_link_objects, self.get_out_file(target), target.output_type, target.link_dirs)

  def clean_target(self, target: BuildTarget):
    if os.path.exists(os.path.join(intermediates_folder, target.name)):
      shutil.rmtree(os.path.join(intermediates_folder, target.name))

    out_file = self.get_out_file(target)

    extension = out_file.split(".")[-1]

    candidates_to_delete = []
    candidates_to_delete.append(out_file)
    candidates_to_delete.append(out_file.replace(extension, "ilk"))
    candidates_to_delete.append(out_file.replace(extension, "lib"))
    candidates_to_delete.append(out_file.replace(extension, "pdb"))
    candidates_to_delete.append(out_file.replace(extension, "exp"))
    for candidate in candidates_to_delete:
      if os.path.exists(candidate):
        os.remove(candidate)

def register_compiler(name: str, compiler_root_path: str, relative_cl: str, relative_link: str, additional_include_directories: list[str], additional_link_directories: list[str]):
  compilers[name] = Compiler(name, compiler_root_path, relative_cl, relative_link, additional_include_directories, additional_link_directories)


def create_build_target(name: str, type: str, target_dependencies: list[str], additional_include_directories: list[str] = None, additional_link_directories: list[str] = None, additional_link_binaries: list[str] = None):
  buildtargets[name] = BuildTarget(name, type, os.path.join("src", name), target_dependencies, additional_include_directories, additional_link_directories, additional_link_binaries)

cleaned_this_exec = []
def clean_target(name: str):
  target = buildtargets[name]

  for dep in target.target_dependencies:
    if dep not in cleaned_this_exec:
      clean_target(dep)
  selected_compiler.clean_target(target)
  cleaned_this_exec.append(name)

built_this_exec = []
def build_target(name: str):
  target = buildtargets[name]

  for dep in target.target_dependencies:
    if dep not in built_this_exec:
      build_target(dep)
  selected_compiler.build_target(target)
  built_this_exec.append(name)

register_compiler("vs1998", "tools/VC98", "Bin/cl", "Bin/link", [], [])
register_compiler("vs2022", "D:/Program Files/Microsoft Visual Studio/2022/Community/VC/Tools/MSVC/14.44.35207", "Bin/Hostx64/x86/cl", "Bin/Hostx64/x86/link", [
  "C:/Program Files (x86)/Windows Kits/10/Include/10.0.26100.0/um",
  "C:/Program Files (x86)/Windows Kits/10/Include/10.0.26100.0/shared",
  "C:/Program Files (x86)/Windows Kits/10/Include/10.0.26100.0/ucrt",
], [
  "C:/Program Files (x86)/Windows Kits/10/Lib/10.0.26100.0/um/x86",
  "C:/Program Files (x86)/Windows Kits/10/Lib/10.0.26100.0/shared/x86",
  "C:/Program Files (x86)/Windows Kits/10/Lib/10.0.26100.0/ucrt/x86",
])
compilers["vs1998"].features = ["gx"]
compilers["vs2022"].features = ["nullptr"]

create_build_target("jpeg", "dll", [])
create_build_target("logger", "dll", [])
create_build_target("file", "dll", ["logger"])
create_build_target("crash", "dll", [])
create_build_target("core", "dll", ["file", "logger"])
create_build_target("gfx2d", "dll", ["file", "core"])
create_build_target("ui2", "dll", ["file", "core", "logger"])
create_build_target("snd3d", "dll", ["logger", "core"])
create_build_target("testprogram", "exe", ["file", "core"])
create_build_target("luxor", "exe", ["file", "core", "logger", "crash", "gfx2d", "ui2", "snd3d"], additional_include_directories=[
  "thirdparty/dxsdk/sdk/inc"
], additional_link_directories=[
  "thirdparty/dxsdk/sdk/lib"
])


def run_build_tool():
  global compilers
  global selected_compiler
  global compile_settings
  global build_checking_accuracy

  args_parser = argparse.ArgumentParser()

  args_parser.add_argument('action', choices=["build", "clean"])

  args_parser.add_argument('-c', '--compiler', choices=compilers.keys(), default="vs2022")
  args_parser.add_argument('--configuration', choices=["debug", "release"], default="debug")
  args_parser.add_argument("--for-reccmp", action='store_true', default=False)

  args = args_parser.parse_args()

  selected_compiler = compilers[args.compiler]

  if args.configuration == "debug":
    compile_settings.configuration = CompileConfiguration.Debug
    compile_settings.optimise = False
  elif args.configuration == "release":
    compile_settings.configuration = CompileConfiguration.Release
    compile_settings.optimise = True

  build_checking_accuracy = args.for_reccmp
  
  if build_checking_accuracy:
    global_additional_preprocessor_definitions.append("DECOMP_ACCURACY_TESTING=1")
  else:
    global_additional_preprocessor_definitions.append("DECOMP_ACCURACY_TESTING=0")

  clean_target("luxor")

  if args.action == "build":
    build_target("luxor")

if __name__ == "__main__":
  run_build_tool()

#if len(sys.argv) > 1:
  #if sys.argv[1] == "clean":
    #clean_target("luxor")
#else:
  #clean_target("luxor")
  #build_target("luxor")

#clean_target("core")