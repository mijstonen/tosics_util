#!/usr/bin/env bash
set -uo pipefail
readonly POSTPROCESS="/home/michel/Projects/Kdevelop/util/postprocess.awk"
readonly ANSI_ESCAPE=$'\033'
readonly ANSI_BRIGHT_RED="${ANSI_ESCAPE}[1;91m"
readonly ANSI_YELLOW="${ANSI_ESCAPE}[1;93m"
readonly ANSI_RESET="${ANSI_ESCAPE}[0m"

#
# Build with CMake generated makefile.
#
# VERBOSE=1 causes the makefile outputting the compilation command.
# That is used sometimes to replay the compilation from the console.
# Mostly to substitute some options by -E so we get the preprocessing output.
# This because sometimes compile errors can only be understood with all
# preprocessor macros expanded.
#
# Ofcause and in general   it is nice not to depend on a IDE for compilation.
# So when the repo is cloned, you can build that easily too.
# cmake and make suffices and this script lets you issue a customized
# build from the command line.
#
#

# Locate this script's directory (project root) and its sibling build directory.
script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)"
prj_dir_name=$(basename "$script_dir")
prj_build_dir="${script_dir}/../build/${prj_dir_name}"

bells() {
  local repeats=$1 interval=$2
  for ((i = 0; i < repeats; i++)); do
    printf '\a' > /dev/tty
    sleep "$interval"
  done
}

build_in_other_dir()
(
  cd "$prj_build_dir" || return 1
  echo "Compiling in $(pwd -P) ......"
  local compile_log ninja_status
  compile_log=$(mktemp "$HOME/tmp/${prj_dir_name}_compile.XXXXXX") || return 1

  VERBOSE=1 ninja -v -j1 -k1 "$@" >"$compile_log" 2>&1
  ninja_status=$?
  "$POSTPROCESS" "$compile_log"
  if (( ninja_status == 0 )); then
    date
    ls -lrth --full-time --color=always
    printf '\n%s\n' "${ANSI_YELLOW}Compilation succeeded${ANSI_RESET}"
    bells 1 0.0
  else
    printf '\n%s\n' "${ANSI_BRIGHT_RED}Compilation failed${ANSI_RESET}"
    # long nasty bells
    bells 8 0.03 ; bells 11 0.05; bells 6 0.1; bells 3 0.2
  fi
  rm -f -- "$compile_log"
  # echo -n "Back in " ; cd -
  return "$ninja_status"
)

build_in_other_dir "$@" 2>&1



