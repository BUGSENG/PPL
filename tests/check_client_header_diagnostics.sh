#!/bin/sh
#/** @file
# Client diagnostics of the generated ppl.hh with GCC-compatible compilers.
# */
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
#
# This file is part of the Parma Polyhedra Library (PPL).
# The PPL is free software; you can redistribute it and/or modify it under
# the terms of the GNU Affero General Public License as published by the Free
# Software Foundation; version 3 of the License only. The PPL is distributed
# WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
# or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
# for more details. See COPYING or <https://www.gnu.org/licenses/>.
#
# The installed header must compile without warnings in -Wall -Wextra
# -Wpedantic -Wshadow clients (C++20 and, where available, C++23), and
# it must reject pre-C++20 modes with a clear diagnostic.

: "${GREP:=grep}"
: "${FGREP:=$GREP -F}"
: "${PPL_CLIENT_CXX:?}"
workdir=check-client-header-diagnostics.$$
(umask 077 && mkdir "$workdir") || exit 1
trap 'rm -rf "$workdir"' 0
trap 'exit 1' 1 2 3 15
LC_ALL=C
export LC_ALL

cat >"$workdir/probe.cc" <<'EOF'
int main() { return 0; }
EOF
compile() {
  # shellcheck disable=SC2086
  $PPL_CLIENT_CXX $PPL_CLIENT_CPPFLAGS "$@" -fsyntax-only \
    >"$workdir/output" 2>&1
}
if ! compile -std=c++20 -Wall -Wextra -Wpedantic "$workdir/probe.cc"; then
  echo "SKIP: the compiler does not accept GCC-style C++20 warning options"
  exit 77
fi

# Instantiate the templates that used to warn: the octagon congruence
# relation (GCC -Wdangling-reference), DB rows (zero-length array under
# -Wpedantic) and the C++23 numeric_limits deprecations.
cat >"$workdir/client.cc" <<'EOF'
#include <ppl.hh>
using namespace Parma_Polyhedra_Library;
int main() {
  Variable A(0), B(1);
  // Instantiate both hidden-last visitor modes in the public-header client.
  Linear_Expression expression(A + B);
  const Expression_Hide_Last<Linear_Expression> visible(expression, false);
  const Expression_Hide_Last<Linear_Expression> hidden(expression, true);
  const dimension_type visible_dim
    = visible.visit_nonzero_coefficients([](auto coefficients) {
        return coefficients.space_dimension();
      });
  const dimension_type hidden_dim
    = hidden.visit_nonzero_coefficients([](auto coefficients) {
        return coefficients.space_dimension();
      });
  Octagonal_Shape<mpq_class> o(2);
  o.refine_with_constraint(A - B <= 3);
  Poly_Con_Relation r = o.relation_with((A - B %= 1) / 2);
  BD_Shape<double> b(2);
  b.refine_with_constraint(A <= 1);
  C_Polyhedron p(2);
  p.add_constraint(A + B <= 4);
  return r.implies(Poly_Con_Relation::is_included()) && !b.is_empty()
    && !p.is_empty() && visible_dim == 2 && hidden_dim == 1 ? 0 : 1;
}
EOF
for standard in c++20 c++23; do
  if test "$standard" = c++23 \
     && ! compile -std=c++23 "$workdir/probe.cc"; then
    continue
  fi
  if ! compile -std=$standard -Wall -Wextra -Wpedantic -Wshadow \
       "$workdir/client.cc" \
     || $GREP -i 'warning' "$workdir/output" >/dev/null; then
    echo "ppl.hh is not warning-free with -std=$standard -Wall -Wextra -Wpedantic -Wshadow:" >&2
    cat "$workdir/output" >&2
    exit 1
  fi
done

# Pre-C++20 modes must fail at once with the explanatory #error.
if compile -std=c++17 "$workdir/probe.cc"; then
  if compile -std=c++17 "$workdir/client.cc"; then
    echo "ppl.hh was accepted in C++17 mode" >&2
    exit 1
  fi
  if ! $FGREP 'The PPL requires C++20' "$workdir/output" >/dev/null; then
    echo "C++17 compilation did not report the C++20 requirement:" >&2
    cat "$workdir/output" >&2
    exit 1
  fi
fi
echo 'Client header diagnostics passed.'
