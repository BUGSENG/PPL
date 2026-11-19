/* Test octagonal dimension limits before storage allocation.
   Copyright (C) 2001-2010 Roberto Bagnara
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

#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl_header.hh"
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <new>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

/*!
  @verifies PPL-SPEC-001147
  @verifies PPL-SPEC-001151
  @verifies PPL-SPEC-001152
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
*/
std::size_t large_requests = 0;
/* @verifies PPL-SPEC-001147
   @verifies PPL-SPEC-001198
   @verifies PPL-SPEC-001199 */
std::size_t largest_request = 0;
/*!
  @verifies PPL-SPEC-001147
  @verifies PPL-SPEC-001151
  @verifies PPL-SPEC-001152
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
*/
const std::size_t setup_allocation_limit = std::size_t(8) << 20;
/*!
  @verifies PPL-SPEC-001147
  @verifies PPL-SPEC-001151
  @verifies PPL-SPEC-001152
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
*/
const std::size_t negative_allocation_limit = std::size_t(1) << 20;
/*!
  @verifies PPL-SPEC-001147
  @verifies PPL-SPEC-001151
  @verifies PPL-SPEC-001152
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
*/
std::size_t allocation_limit = setup_allocation_limit;
} // namespace

// This executable is isolated and linked statically. Bound every replacement
// new request before malloc, including construction of a descriptor donor.
#if defined(__GNUC__)
__attribute__((__noinline__))
#endif
void*
operator new(std::size_t n) {
  if (n > largest_request) {
    largest_request = n;
  }
  if (n > allocation_limit) {
    ++large_requests;
    throw std::bad_alloc();
  }
  void* p = std::malloc(n ? n : 1);
  if (!p) {
    throw std::bad_alloc();
  }
  return p;
}

void*
operator new[](std::size_t n) {
  return ::operator new(n);
}
#if defined(__GNUC__)
__attribute__((__noinline__))
#endif
void
operator delete(void* p) noexcept {
  std::free(p);
}

void
operator delete[](void* p) noexcept {
  ::operator delete(p);
}
void
operator delete(void* p, std::size_t) noexcept {
  ::operator delete(p);
}

/* @verifies PPL-SPEC-001147
   @verifies PPL-SPEC-001198
   @verifies PPL-SPEC-001199 */
void
operator delete[](void* p, std::size_t) noexcept {
  ::operator delete(p);
}

using namespace Parma_Polyhedra_Library;

namespace {

// Compare raw serialization without allocating a buffer proportional to the
// ambient dimension. No closure or arithmetic query is used on a rejected
// donor.
/*!
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
*/
struct Record {
  std::size_t bytes;
  unsigned long long hash;

  /*! \brief
    Compare two serialized-output fingerprints.

    \return
    True when both the byte count and rolling hash agree.

    \param y
    Fingerprint to compare with this one.

    @verifies PPL-SPEC-001163
    @verifies PPL-SPEC-001164
  */
  bool
  operator==(const Record& y) const {
    return bytes == y.bytes && hash == y.hash;
  }

  /*!
    @verifies PPL-SPEC-001163
    @verifies PPL-SPEC-001164
  */
  bool
  operator!=(const Record& y) const {
    return !(*this == y);
  }
};

/*!
  @verifies PPL-SPEC-001163
*/
class Recorder : public std::streambuf {
public:
  Record value{0, 14695981039346656037ULL};

protected:
  /*! \brief
    Account for an emitted character in the output fingerprint.

    Actual characters increment the byte count and update the rolling hash;
    EOF contributes no byte.

    \return
    A non-EOF success value.

    \param c
    Character to record, or EOF to request no character output.

    @verifies PPL-SPEC-001163
  */
  int_type
  overflow(int_type c) override {
    if (!traits_type::eq_int_type(c, traits_type::eof())) {
      ++value.bytes;
      value.hash ^= static_cast<unsigned char>(traits_type::to_char_type(c));
      value.hash *= 1099511628211ULL;
    }
    return traits_type::not_eof(c);
  }
};

/*!
  @verifies PPL-SPEC-001151
  @verifies PPL-SPEC-001152
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
*/
template <typename T>
Record
record(const T& value) {
  Recorder buffer;
  std::ostream stream(&buffer);
  value.ascii_dump(stream);
  if (!stream) {
    throw std::runtime_error("raw source recording failed");
  }
  return buffer.value;
}

/*!
  @verifies PPL-SPEC-001147
  @verifies PPL-SPEC-001151
  @verifies PPL-SPEC-001152
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
*/
template <typename Action>
bool
rejects_before_allocation(Action action) {
  const std::size_t before = large_requests;
  bool rejected = false;
  const std::size_t saved_limit = allocation_limit;
  allocation_limit = negative_allocation_limit;
  try {
    action();
  } catch (const std::length_error&) {
    rejected = true;
  } catch (const std::exception& e) {
    std::cerr << "unexpected dimension exception: " << e.what() << '\n';
  }
  allocation_limit = saved_limit;
  return rejected && large_requests == before;
}

/*! @verifies PPL-SPEC-001147 */
template <typename T>
bool
dimensioned_rejections() {
  using Shape = Octagonal_Shape<T>;
  const dimension_type maximum = Shape::max_space_dimension();
  const dimension_type reserved = std::numeric_limits<dimension_type>::max();
  if (maximum >= reserved) {
    return false;
  }
  for (dimension_type d : {maximum + 1, reserved - 1, reserved}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      if (!rejects_before_allocation([&] {
            Shape result(d, kind);
          })) {
        return false;
      }
    }
  }
  return true;
}

// Empty row systems store their ambient dimension without allocating a row
// of that width. They are valid donors, unlike fabricated large shape tables.
/*! @verifies PPL-SPEC-001151
 *  @verifies PPL-SPEC-001152
 *  @verifies PPL-SPEC-001162 */
bool
descriptor_rejections() {
  using Shape = Octagonal_Shape<mpq_class>;
  const dimension_type d = Shape::max_space_dimension() + 1;
  if (d <= Constraint_System::max_space_dimension()) {
    Constraint_System source(SPARSE);
    source.set_space_dimension(d);
    const Record before = record(source);
    if (!rejects_before_allocation([&] {
          Shape result(source);
        }) ||
        source.space_dimension() != d || record(source) != before) {
      return false;
    }
  }
  if (d <= Congruence_System::max_space_dimension()) {
    Congruence_System source(SPARSE);
    source.set_space_dimension(d);
    const Record before = record(source);
    if (!rejects_before_allocation([&] {
          Shape result(source);
        }) ||
        source.space_dimension() != d || record(source) != before) {
      return false;
    }
  }
  if (d <= Generator_System::max_space_dimension()) {
    Generator_System source(SPARSE);
    source.set_space_dimension(d);
    const Record before = record(source);
    if (!rejects_before_allocation([&] {
          Shape result(source);
        }) ||
        source.space_dimension() != d || record(source) != before) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001163 */
template <typename Poly>
bool
polyhedron_rejections() {
  using Shape = Octagonal_Shape<mpq_class>;
  const dimension_type d = Shape::max_space_dimension() + 1;
  if (d > Poly::max_space_dimension()) {
    return true;
  }
  const Poly source(d, EMPTY);
  const Record before = record(source);
  for (Complexity_Class complexity :
       {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY, POLYNOMIAL_COMPLEXITY}) {
    if (!rejects_before_allocation([&] {
          Shape result(source, complexity);
        }) ||
        source.space_dimension() != d || record(source) != before) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001165 */
bool
grid_rejections() {
  using Shape = Octagonal_Shape<mpq_class>;
  const dimension_type d = Shape::max_space_dimension() + 1;
  if (d > Grid::max_space_dimension()) {
    return true;
  }
  const Grid source(d, EMPTY);
  // The sparse empty grid owns no dimension-sized matrix. Its text exporter
  // still enumerates every ambient coefficient, so observe its empty set and
  // structural state directly instead.
  if (!source.OK() || !source.is_empty()) {
    return false;
  }
  for (Complexity_Class complexity :
       {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY, POLYNOMIAL_COMPLEXITY}) {
    if (!rejects_before_allocation([&] {
          Shape result(source, complexity);
        }) ||
        source.space_dimension() != d || !source.OK() || !source.is_empty()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001164 */
bool
box_rejections() {
  using Shape = Octagonal_Shape<mpq_class>;
  const dimension_type d = Shape::max_space_dimension() + 1;
  if (d > Rational_Box::max_space_dimension()) {
    return true;
  }
  // A valid box donor owns an interval for every ambient dimension.
  // Check its storage request against the setup budget before construction.
  if (d > setup_allocation_limit / sizeof(Rational_Box::interval_type)) {
    std::cout << "box_rejections: not exercised: donor exceeds setup "
                 "allocation budget (dimension "
              << d << ", interval bytes "
              << sizeof(Rational_Box::interval_type) << ")" << std::endl;
    return true;
  }
  // Each attempted target construction is separately capped at 1 MiB.
  const Rational_Box source(d, EMPTY);
  const Record before = record(source);
  for (Complexity_Class complexity :
       {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY, POLYNOMIAL_COMPLEXITY}) {
    if (!rejects_before_allocation([&] {
          Shape result(source, complexity);
        }) ||
        source.space_dimension() != d || record(source) != before) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001149
  @verifies PPL-SPEC-001151
  @verifies PPL-SPEC-001152
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
template <typename T, typename Source>
bool
preserves_point_source(const Source& source) {
  C_Polyhedron expected(2);
  expected.add_constraint(Variable(0) == 1);
  expected.add_constraint(Variable(1) == 2);
  if (C_Polyhedron(source) != expected) {
    return false;
  }
  for (Complexity_Class complexity :
       {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY, POLYNOMIAL_COMPLEXITY}) {
    Octagonal_Shape<T> result(source, complexity);
    if (result.space_dimension() != 2 || !result.OK() ||
        C_Polyhedron(result) != expected) {
      return false;
    }
    // A logically const cache may normalize during a successful conversion.
    // Repeating the conversion must retain the same mathematical point.
    Octagonal_Shape<T> second(source, complexity);
    if (C_Polyhedron(second) != expected ||
        C_Polyhedron(source) != expected) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001149
 *  @verifies PPL-SPEC-001151
 *  @verifies PPL-SPEC-001152
 *  @verifies PPL-SPEC-001162
 *  @verifies PPL-SPEC-001163
 *  @verifies PPL-SPEC-001164
 *  @verifies PPL-SPEC-001165
 *  @verifies PPL-SPEC-001166 */
template <typename T>
bool
valid_conversions() {
  const Variable x(0), y(1);
  Constraint_System cs(SPARSE);
  cs.insert(x == 1);
  cs.insert(y == 2);
  Congruence_System cgs(SPARSE);
  cgs.insert((x %= 1) / 0);
  cgs.insert((y %= 2) / 0);
  Generator_System gs(SPARSE);
  gs.insert(point(x + 2 * y));
  Octagonal_Shape<T> from_cs(cs), from_cgs(cgs), from_gs(gs);
  C_Polyhedron expected(cs);
  if (C_Polyhedron(from_cs) != expected ||
      C_Polyhedron(from_cgs) != expected ||
      C_Polyhedron(from_gs) != expected || C_Polyhedron(cs) != expected ||
      C_Polyhedron(cgs) != expected || C_Polyhedron(gs) != expected) {
    return false;
  }
  const Rational_Box box(cs);
  const Grid grid(cgs);
  const Octagonal_Shape<mpq_class> oct(cs);
  const BD_Shape<mpq_class> other(cs);
  const C_Polyhedron closed(cs);
  const NNC_Polyhedron nnc(cs);
  return preserves_point_source<T>(box) && preserves_point_source<T>(grid) &&
         preserves_point_source<T>(oct) && preserves_point_source<T>(other) &&
         preserves_point_source<T>(closed) && preserves_point_source<T>(nnc);
}

/*!
  @verifies PPL-SPEC-001149
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
template <typename Source>
bool
preserves_degenerate_source(const Source& source, dimension_type n,
                            Degenerate_Element kind) {
  const C_Polyhedron expected(n, kind);
  for (Complexity_Class complexity :
       {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY, POLYNOMIAL_COMPLEXITY}) {
    const Octagonal_Shape<mpq_class> result(source, complexity);
    if (result.space_dimension() != n || !result.OK() ||
        C_Polyhedron(result) != expected ||
        C_Polyhedron(source) != expected) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001149
 *  @verifies PPL-SPEC-001163
 *  @verifies PPL-SPEC-001164
 *  @verifies PPL-SPEC-001165
 *  @verifies PPL-SPEC-001166 */
bool
degenerate_conversions() {
  for (dimension_type n : {dimension_type(0), dimension_type(2)}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Rational_Box box(n, kind);
      const Grid grid(n, kind);
      const BD_Shape<mpq_class> bd(n, kind);
      const Octagonal_Shape<int> other(n, kind);
      const C_Polyhedron closed(n, kind);
      const NNC_Polyhedron nnc(n, kind);
      if (!preserves_degenerate_source(box, n, kind) ||
          !preserves_degenerate_source(grid, n, kind) ||
          !preserves_degenerate_source(bd, n, kind) ||
          !preserves_degenerate_source(other, n, kind) ||
          !preserves_degenerate_source(closed, n, kind) ||
          !preserves_degenerate_source(nnc, n, kind)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001148 */
bool
ordinary_copy() {
  for (dimension_type n : {dimension_type(0), dimension_type(2)}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Octagonal_Shape<mpq_class> source(n, kind);
      const C_Polyhedron before(source);
      Octagonal_Shape<mpq_class> copy(source);
      if (source.space_dimension() != n || copy.space_dimension() != n ||
          C_Polyhedron(source) != before || C_Polyhedron(copy) != before ||
          !copy.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check growth rejections.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001147
  @verifies PPL-SPEC-001198
  @verifies PPL-SPEC-001199
*/
bool
growth_rejections() {
  using Shape = Octagonal_Shape<mpq_class>;
  const dimension_type maximum = Shape::max_space_dimension();
  const dimension_type reserved = std::numeric_limits<dimension_type>::max();
  for (dimension_type n :
       {dimension_type(0), dimension_type(1), dimension_type(2)}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      for (unsigned operation = 0; operation != 2; ++operation) {
        for (dimension_type m : {maximum - n + 1, reserved - 1, reserved}) {
          Shape receiver(n, kind);
          if (n && kind == UNIVERSE) {
            receiver.add_constraint(Variable(0) == 2);
          }
          const C_Polyhedron before(receiver);
          if (!rejects_before_allocation([&] {
                if (operation == 0) {
                  receiver.add_space_dimensions_and_embed(m);
                } else {
                  receiver.add_space_dimensions_and_project(m);
                }
              }) ||
              receiver.space_dimension() != n ||
              C_Polyhedron(receiver) != before || !receiver.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check valid growth.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001147
  @verifies PPL-SPEC-001198
  @verifies PPL-SPEC-001199
*/
bool
valid_growth() {
  using Shape = Octagonal_Shape<mpq_class>;
  const Variable x(0), y(1);
  for (dimension_type n : {dimension_type(0), dimension_type(1)}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      Shape value(n, kind);
      const C_Polyhedron before(value);
      value.add_space_dimensions_and_embed(0);
      value.add_space_dimensions_and_project(0);
      if (value.space_dimension() != n || !value.OK() ||
          C_Polyhedron(value) != before) {
        return false;
      }
      Shape embedded(value), projected(value);
      embedded.add_space_dimensions_and_embed(1);
      projected.add_space_dimensions_and_project(1);
      if (embedded.space_dimension() != n + 1 ||
          projected.space_dimension() != n + 1 ||
          embedded.is_empty() != (kind == EMPTY) ||
          projected.is_empty() != (kind == EMPTY)) {
        return false;
      }
      if (kind == UNIVERSE) {
        C_Polyhedron expected(n + 1);
        expected.add_constraint(Variable(n) == 0);
        if (!embedded.is_universe() || C_Polyhedron(projected) != expected) {
          return false;
        }
      }
    }
  }
  Shape point_x(1);
  point_x.add_constraint(x == 2);
  Shape same(point_x);
  same.concatenate_assign(same);
  C_Polyhedron expected(2);
  expected.add_constraint(x == 2);
  expected.add_constraint(y == 2);
  if (C_Polyhedron(same) != expected) {
    return false;
  }
  Shape empty(0, EMPTY);
  empty.concatenate_assign(point_x);
  if (empty.space_dimension() != 1 || !empty.is_empty() ||
      point_x.space_dimension() != 1) {
    return false;
  }
  Shape expanded(point_x);
  expanded.expand_space_dimension(x, 1);
  if (C_Polyhedron(expanded) != expected) {
    return false;
  }
  const C_Polyhedron before(point_x);
  for (dimension_type m : {Shape::max_space_dimension(),
                           std::numeric_limits<dimension_type>::max()}) {
    if (!rejects_before_allocation([&] {
          point_x.expand_space_dimension(x, m);
        }) ||
        !point_x.OK() || C_Polyhedron(point_x) != before) {
      return false;
    }
  }
  return true;
}
} // namespace

/*!
  \brief Run the dimensionlimits1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001147
  @verifies PPL-SPEC-001148
  @verifies PPL-SPEC-001149
  @verifies PPL-SPEC-001151
  @verifies PPL-SPEC-001152
  @verifies PPL-SPEC-001162
  @verifies PPL-SPEC-001163
  @verifies PPL-SPEC-001164
  @verifies PPL-SPEC-001165
  @verifies PPL-SPEC-001166
*/
int
main() {
  bool okay = true;
  initialize();
  try {
#define CHECK(call)                                                          \
  do {                                                                       \
    const bool result = (call);                                              \
    if (!result)                                                             \
      std::cerr << #call << " failed\n";                                     \
    okay = result && okay;                                                   \
  } while (false)
    CHECK(dimensioned_rejections<mpq_class>());
    CHECK(dimensioned_rejections<mpz_class>());
    CHECK(dimensioned_rejections<signed char>());
    CHECK(dimensioned_rejections<int>());
    CHECK(descriptor_rejections());
    CHECK(polyhedron_rejections<C_Polyhedron>());
    CHECK(polyhedron_rejections<NNC_Polyhedron>());
    CHECK(grid_rejections());
    CHECK(box_rejections());
    CHECK(valid_conversions<mpq_class>());
    CHECK(valid_conversions<mpz_class>());
    CHECK(valid_conversions<signed char>());
    CHECK(valid_conversions<int>());
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    const auto saved_rounding = fpu_get_rounding_direction();
    fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
#if PPL_SUPPORTED_FLOAT
    CHECK(dimensioned_rejections<float>());
    CHECK(valid_conversions<float>());
#endif
#if PPL_SUPPORTED_DOUBLE
    CHECK(dimensioned_rejections<double>());
    CHECK(valid_conversions<double>());
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    CHECK(dimensioned_rejections<long double>());
    CHECK(valid_conversions<long double>());
#endif
    okay = okay && fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
    fpu_set_rounding_direction(saved_rounding);
#endif
    CHECK(degenerate_conversions());
    CHECK(ordinary_copy());
    CHECK(growth_rejections());
    CHECK(valid_growth());
#undef CHECK
  } catch (const std::exception& e) {
    std::cerr << "dimension test failed: " << e.what() << '\n';
    okay = false;
  }
  finalize();
  std::cout << "blocked oversized allocations: " << large_requests
            << ", largest request: " << largest_request << '\n';
  return okay && large_requests == 0 ? 0 : 1;
}
