# Issue 'Multiple include guards may be useful for:'
# Run from the (util) project root.
# Usage bash project_include_guard_warning_test.sh | postprocess.awk
set -o pipefail
tmpdir=$(mktemp -d "$PWD/.guard-probe.XXXXXX") || exit 1
cleanup() {
  rm -f -- "$tmpdir/probe.cpp" "$tmpdir/probe.hpp"
  rmdir -- "$tmpdir"
}
trap cleanup EXIT

cat > "$tmpdir/probe.hpp" <<'EOF'
inline constexpr int probe_value = 42;
EOF

cat > "$tmpdir/probe.cpp" <<'EOF'
#include "probe.hpp"
int main() { return probe_value == 42 ? 0 : 1; }
EOF

printf '\n--- %s ---\n' "$tmpdir/probe.cpp"
cat -- "$tmpdir/probe.cpp"
printf '\n--- %s ---\n' "$tmpdir/probe.hpp"
cat -- "$tmpdir/probe.hpp"
printf '\n--- GCC include trace and diagnostics ---\n'
printf '\nCompiling source: %s\n' "$tmpdir/probe.cpp"
printf '\tIncluded header: %s\n\n' "$tmpdir/probe.hpp"

g++ -std=gnu++26 -H -fsyntax-only "$tmpdir/probe.cpp" 2>&1 