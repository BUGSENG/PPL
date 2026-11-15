/* Installed bounded-difference interval and text interfaces.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_BD_FILTER_TEXT_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace Parma_Polyhedra_Library;

namespace {

using Shape = BD_Shape<mpq_class>;

template <typename T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

Shape
source_shape() {
  const Variable x(0), y(1);
  Shape value(2);
  value.add_constraint(x >= 1);
  value.add_constraint(x <= 2);
  value.add_constraint(x - y == 1);
  return value;
}

struct Destination {
  dimension_type dimension;
  bool empty = false, called_after_empty = false;
  unsigned calls = 0;
  std::vector<mpq_class> lower, upper;

  explicit Destination(dimension_type n)
    : dimension(n), lower(n, -10), upper(n, 10) {
  }

  dimension_type
  space_dimension() const {
    return dimension;
  }

  void
  set_empty() {
    empty = true;
    ++calls;
  }

  bool
  restrict_lower(dimension_type i, const mpq_class& v) {
    ++calls;
    if (empty) {
      called_after_empty = true;
    }
    if (lower[i] < v) {
      lower[i] = v;
    }
    empty = lower[i] > upper[i];
    return !empty;
  }

  bool
  restrict_upper(dimension_type i, const mpq_class& v) {
    ++calls;
    if (empty) {
      called_after_empty = true;
    }
    if (upper[i] > v) {
      upper[i] = v;
    }
    empty = lower[i] > upper[i];
    return !empty;
  }
};

/*! @verifies PPL-SPEC-001136 */
bool
callback_coordinate_bounds() {
  const Shape source = source_shape(), saved(source);
  Destination dest(3);
  dest.lower[2] = 7;
  dest.upper[2] = 8;
  source.export_interval_constraints(dest);
  if (dest.empty || dest.called_after_empty || dest.lower[0] != 1 ||
      dest.upper[0] != 2 || dest.lower[1] != 0 || dest.upper[1] != 1 ||
      dest.lower[2] != 7 || dest.upper[2] != 8) {
    return false;
  }
  Destination incompatible(1);
  bool rejected = false;
  try {
    source.export_interval_constraints(incompatible);
  } catch (const std::invalid_argument&) {
    rejected = true;
  }
  if (!rejected || incompatible.calls != 0 || incompatible.empty) {
    return false;
  }
  Destination conflict(2);
  conflict.lower[1] = 3;
  conflict.upper[1] = 4;
  source.export_interval_constraints(conflict);
  if (!conflict.empty || conflict.called_after_empty) {
    return false;
  }
  const Shape empty(2, EMPTY);
  Destination erased(2);
  empty.export_interval_constraints(erased);
  if (!erased.empty || erased.called_after_empty) {
    return false;
  }
  Destination untouched(2);
  const Shape universe(2);
  universe.export_interval_constraints(untouched);
  return !untouched.empty &&
         untouched.lower == std::vector<mpq_class>(2, -10) &&
         untouched.upper == std::vector<mpq_class>(2, 10) &&
         source == saved && source.OK();
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
#if PPL_SUPPORTED_DOUBLE
using Native = double;
#elif PPL_SUPPORTED_FLOAT
using Native = float;
#else
using Native = long double;
#endif
using Native_Shape = BD_Shape<Native>;

struct Native_Info_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
};

using Native_Info = Interval_Info_Bitset<unsigned int, Native_Info_Policy>;
using Interval_Type = Interval<Native, Native_Info>;
using Form = Linear_Form<Interval_Type>;

struct Rounding {
  fpu_rounding_control_word_type saved;

  Rounding() : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  ~Rounding() {
    fpu_restore_rounding_direction(saved);
  }
};

Native_Shape
native_source() {
  const Variable x(0), y(1);
  Native_Shape value(2);
  value.add_constraint(x >= 0);
  value.add_constraint(x <= 3);
  value.add_constraint(y == 1);
  return value;
}

bool
native_includes(const Native_Shape& value, int coordinate) {
  const Variable x(0), y(1);
  return value.relation_with(point(coordinate * x + y))
    .implies(Poly_Gen_Relation::subsumes());
}
#endif
/*! @verifies PPL-SPEC-001133 */
bool
direct_interval_filter() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding rounding;
  const Variable x(0);
  const Native_Shape source = native_source();
  Native_Shape value(source);
  const Form left{x}, right{Interval_Type(Native(2))};
  const auto saved_left = record(left), saved_right = record(right);
  value.refine_with_linear_form_inequality(left, right);
  if (!value.OK() || !source.contains(value) || !native_includes(value, 0) ||
      !native_includes(value, 2) || record(left) != saved_left ||
      record(right) != saved_right) {
    return false;
  }
  const Form oversized{Variable(2)};
  const Native_Shape before(value);
  bool rejected = false;
  try {
    value.refine_with_linear_form_inequality(oversized, right);
  } catch (const std::invalid_argument&) {
    rejected = true;
  }
  if (!rejected || value != before || !value.OK()) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-001134 */
bool
named_interval_comparisons() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding rounding;
  const Variable x(0);
  const Native_Shape source = native_source();
  const Form left{x}, right{Interval_Type(Native(2))};
  const auto saved_left = record(left), saved_right = record(right);
  const Relation_Symbol relations[] = {LESS_THAN,    LESS_OR_EQUAL,
                                       EQUAL,        GREATER_OR_EQUAL,
                                       GREATER_THAN, NOT_EQUAL};
  const int witnesses[] = {1, 1, 2, 3, 3, 1};
  for (unsigned i = 0; i != 6; ++i) {
    Native_Shape value(source);
    value.generalized_refine_with_linear_form_inequality(left, right,
                                                         relations[i]);
    if (!value.OK() || !source.contains(value) ||
        !native_includes(value, witnesses[i]) || record(left) != saved_left ||
        record(right) != saved_right) {
      return false;
    }
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-001135 */
bool
native_box_store() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Rounding rounding;
  const Variable x(0), y(1);
  const Native_Shape source = native_source(), saved(source);
  Box<Interval_Type> store(2), expected(2);
  store.add_constraint(x >= 1);
  store.add_constraint(x <= 4);
  store.add_constraint(y <= 2);
  expected.add_constraint(x >= 1);
  expected.add_constraint(x <= 3);
  expected.add_constraint(y == 1);
  source.refine_fp_interval_abstract_store(store);
  if (!store.OK() || store != expected || source != saved || !source.OK()) {
    return false;
  }
#endif
  return true;
}

struct Capture_Cerr {
  std::ostringstream stream;
  std::streambuf* previous;

  Capture_Cerr() : previous(std::cerr.rdbuf(stream.rdbuf())) {
  }

  ~Capture_Cerr() {
    std::cerr.rdbuf(previous);
  }
};

/*! @verifies PPL-SPEC-001137 */
bool
readable_stream_and_print() {
  using IO_Operators::operator<<;
  const Shape empty(2, EMPTY), universe(2);
  std::ostringstream e, u;
  e << empty;
  u << universe;
  if (e.str() != "false" || u.str() != "true") {
    return false;
  }
  const Shape value = source_shape(), saved(value);
  std::ostringstream expected;
  expected << value;
  std::string printed;
  {
    Capture_Cerr capture;
    value.print();
    printed = capture.stream.str();
  }
  return !expected.str().empty() && printed == expected.str() &&
         value == saved && value.OK();
}

/*! @verifies PPL-SPEC-001138 */
bool
machine_record_outputs() {
  const Shape value = source_shape(), saved(value);
  const auto stream_record = record(value);
  std::string stderr_record;
  {
    Capture_Cerr capture;
    value.ascii_dump();
    stderr_record = capture.stream.str();
  }
  return !stream_record.empty() && stderr_record == stream_record &&
         value == saved && value.OK();
}

/*! @verifies PPL-SPEC-001139 */
bool
compatible_record_load() {
  const Shape value = source_shape(), saved(value);
  const auto encoded = record(value);
  Shape decoded(3, EMPTY);
  std::istringstream input(encoded + "\ntrailing");
  if (!decoded.ascii_load(input) || decoded.space_dimension() != 2 ||
      decoded != value || !decoded.OK()) {
    return false;
  }
  std::string trailing;
  input >> trailing;
  if (trailing != "trailing") {
    return false;
  }
  Shape partial(1);
  std::istringstream bad("not-a-record");
  if (partial.ascii_load(bad)) {
    return false;
  }
  partial = Shape(0, EMPTY);
  return partial.OK() && partial.is_empty() && value == saved && value.OK();
}

/*! @verifies PPL-SPEC-001140 */
bool
owned_storage_accounting() {
  const Shape value = source_shape(), saved(value);
  const memory_size_type external = value.external_memory_in_bytes();
  if (value.total_memory_in_bytes() != sizeof(value) + external) {
    return false;
  }
  Shape copied(value);
  (void)copied.minimized_constraints();
  const memory_size_type copied_external = copied.external_memory_in_bytes();
  return copied.total_memory_in_bytes() == sizeof(copied) + copied_external &&
         copied == value && value == saved && copied.OK() && value.OK();
}

/*! @verifies PPL-SPEC-001141 */
bool
valid_object_invariants() {
  const Variable x(0);
  for (auto kind : {EMPTY, UNIVERSE}) {
    for (unsigned n : {0U, 2U}) {
      Shape value(n, kind);
      if (!value.OK()) {
        return false;
      }
    }
  }
  Shape value = source_shape(), saved(value);
  (void)value.constraints();
  if (!value.OK()) {
    return false;
  }
  (void)value.minimized_constraints();
  if (!value.OK() || value != saved) {
    return false;
  }
  value.add_constraint(x <= 0);
  return value.is_empty() && value.OK();
}

template <typename Bound>
bool
public_bd_records_reject_unsupported_matrix_extents_type() {
  using Boundary_Shape = BD_Shape<Bound>;
  for (dimension_type small : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Boundary_Shape source(small, kind);
      std::ostringstream output;
      source.ascii_dump(output);
      const std::string valid = output.str();
      const std::string::size_type first = valid.find('\n');
      const std::string::size_type inner = first + 1;
      const std::string::size_type end = valid.find_first_not_of("0123456789", inner);
      if (first == std::string::npos || inner >= valid.size() || end == inner) {
        return false;
      }
      std::string malformed = valid;
      malformed.replace(inner, end - inner, std::to_string(not_a_dimension()));
      Boundary_Shape target(2, UNIVERSE);
      std::istringstream input(malformed);
      if (target.ascii_load(input)) {
        return false;
      }
      std::istringstream replacement(valid + " END");
      std::string suffix;
      if (!target.ascii_load(replacement) || !target.OK()
          || target.space_dimension() != small || target != source
          || !(replacement >> suffix) || suffix != "END") {
        return false;
      }
      std::ostringstream restored;
      target.ascii_dump(restored);
      if (restored.str() != valid) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001139 Keep the outer representation valid and reject
 * an unsupported nested matrix extent; check complete reload and framing.
 */
bool
public_bd_records_reject_unsupported_matrix_extents() {
  bool ok = public_bd_records_reject_unsupported_matrix_extents_type<mpq_class>()
    && public_bd_records_reject_unsupported_matrix_extents_type<long long>();
#if PPL_SUPPORTED_DOUBLE
  ok = public_bd_records_reject_unsupported_matrix_extents_type<double>() && ok;
#endif
  return ok;
}

} // namespace

int
main() {
#ifdef PPL_BD_FILTER_TEXT_MANUAL_INITIALIZATION
  initialize();
#endif
  const bool result = public_bd_records_reject_unsupported_matrix_extents()
                      && callback_coordinate_bounds() &&
                      direct_interval_filter() &&
                      named_interval_comparisons() && native_box_store() &&
                      readable_stream_and_print() &&
                      machine_record_outputs() && compatible_record_load() &&
                      owned_storage_accounting() && valid_object_invariants();
#ifdef PPL_BD_FILTER_TEXT_MANUAL_INITIALIZATION
  finalize();
#endif
  if (!result) {
    std::cerr
      << "Installed bounded-difference interval/text interfaces failed.\n";
  }
  return result ? 0 : 1;
}
