# Source this on the build console
#  source build_environment.sh
# Util development support

# Commands shall be designed such 
#  that they function independend
#   of current working directory.

unset   BUILD_HOME 2>/dev/null
unalias bu 2>/dev/null
unset   utkd 2>/dev/null

BUILD_HOME="$HOME/Projects/Kdevelop/util"

# build util
alias bu='clear;/home/michel/Projects/Kdevelop/util/build.sh'

# test util and check the result
utkd () ( 
	cd "$BUILD_HOME";
    build/demos > t;
    kdiff3 t demos-output-reference.asc
)

# TODO: alias bx to build cpx
