/* Row allocation object-size limits.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_header.hh"
#include <algorithm>
#include <cstdio>
#include <cstddef>
#include <cstdint>
#include <limits>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  \brief Check bound-row capacity against the complete object byte limit.
  \tparam T Scalar or control type selected for this verification family.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000652
  @verifies PPL-SPEC-000655
*/
template <typename T>
bool
capacity_respects_object_byte_limit() {
  using Impl = typename DB_Row_Impl_Handler<T>::Impl;
  const dimension_type capacity = DB_Row<T>::max_size();
  const std::uintmax_t header = sizeof(Impl)
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
                                - sizeof(T)
#endif
    ;
  const std::uintmax_t bytes = header + std::uintmax_t(capacity) * sizeof(T);
  const std::uintmax_t limit
    = std::min<std::uintmax_t>(std::numeric_limits<size_t>::max(),
                               std::numeric_limits<ptrdiff_t>::max());
  std::printf(
    "element=%zu header=%ju capacity=%ju bytes=%ju object-limit=%ju\n",
    sizeof(T), header, static_cast<std::uintmax_t>(capacity), bytes, limit);
  return bytes <= limit && limit - bytes < sizeof(T);
}

} // namespace

/*!
  \brief Run the dbrowobjectlimits1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000652
  @verifies PPL-SPEC-000655
*/
int
main() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT
  okay = capacity_respects_object_byte_limit<
           Checked_Number<float, Extended_Number_Policy>>() && okay;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  okay = capacity_respects_object_byte_limit<
           Checked_Number<double, Extended_Number_Policy>>() && okay;
#endif // PPL_SUPPORTED_DOUBLE
  okay = capacity_respects_object_byte_limit<
           Checked_Number<mpz_class, Extended_Number_Policy>>() &&
         okay;
  okay = capacity_respects_object_byte_limit<
           Checked_Number<mpq_class, Extended_Number_Policy>>() &&
         okay;
  return okay ? 0 : 1;
}
