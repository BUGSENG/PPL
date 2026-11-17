/* Test Direct_Product<nnc_ph, gr> ascii_dump() and ascii_load().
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

#include "ppl_test.hh"
#include <sstream>
#include <initializer_list>

#include "files.hh"
#include <string>
#include <fstream>

using std::string;
using std::fstream;
using std::ios_base;

/*!
  @verifies PPL-SPEC-001464
*/
typedef Domain_Product<Grid, NNC_Polyhedron>::Direct_Product
No_Reduction_Product;

namespace {

// Universe.
/*!
 * @verifies PPL-SPEC-001464
 */
bool
roundtrip_universe_direct_product() {
  const char* my_file = "ascii_dump_load1.dat";

  No_Reduction_Product dp1(3);

  fstream f;
  open(f, my_file, ios_base::out);
  dp1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  No_Reduction_Product dp2(3);
  dp2.ascii_load(f);
  close(f);

  bool ok = (dp1 == dp2);

  return ok;
}

// Congruence.
/*!
 * @verifies PPL-SPEC-001464
 */
bool
roundtrip_direct_product_with_congruence() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);

  No_Reduction_Product dp1(3);
  dp1.refine_with_congruence((2*A %= 3) / 3);

  fstream f;
  open(f, my_file, ios_base::out);
  dp1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  No_Reduction_Product dp2(3);
  dp2.ascii_load(f);
  close(f);

  bool ok = (dp1 == dp2);

  return ok;
}

// Constraint.
/*!
 * @verifies PPL-SPEC-001464
 */
bool
roundtrip_direct_product_with_strict_constraint() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);

  No_Reduction_Product dp1(3);
  dp1.refine_with_constraint(3*A > 2);

  fstream f;
  open(f, my_file, ios_base::out);
  dp1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  No_Reduction_Product dp2(3);
  dp2.ascii_load(f);
  close(f);

  bool ok = (dp1 == dp2);

  return ok;
}

// Congruence and constraint.
/*!
 * @verifies PPL-SPEC-001464
 */
bool
roundtrip_direct_product_with_constraint_and_congruence() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);
  Variable B(1);

  No_Reduction_Product dp1(3);
  dp1.refine_with_constraint(3*B > 2);
  dp1.refine_with_congruence((A %= 0) / 2);

  fstream f;
  open(f, my_file, ios_base::out);
  dp1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  No_Reduction_Product dp2(3);
  dp2.ascii_load(f);
  close(f);

  bool ok = (dp1 == dp2);

  return ok;
}

// Many dimensions.
/*!
 * @verifies PPL-SPEC-001464
 */
bool
roundtrip_multidimensional_relational_direct_product() {
  const char* my_file = "ascii_dump_load1.dat";
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  No_Reduction_Product dp1(4);
  dp1.refine_with_constraint(3*A + D > 2);
  dp1.refine_with_congruence((A - 3*C %= 0) / 2);

  fstream f;
  open(f, my_file, ios_base::out);
  dp1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  No_Reduction_Product dp2(4);
  dp2.ascii_load(f);
  close(f);

  bool ok = (dp1 == dp2);

  return ok;
}

// Empty.
/*!
 * @verifies PPL-SPEC-001464
 */
bool
roundtrip_empty_direct_product() {
  const char* my_file = "ascii_dump_load1.dat";

  No_Reduction_Product dp1(7, EMPTY);

  fstream f;
  open(f, my_file, ios_base::out);
  dp1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  No_Reduction_Product dp2(3);
  dp2.ascii_load(f);
  close(f);

  bool ok = (dp1 == dp2);

  return ok;
}

// Zero-dimension empty.
/*!
 * @verifies PPL-SPEC-001464
 */
bool
roundtrip_zero_dimensional_empty_direct_product() {
  const char* my_file = "ascii_dump_load1.dat";

  No_Reduction_Product dp1(0, EMPTY);

  fstream f;
  open(f, my_file, ios_base::out);
  dp1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  No_Reduction_Product dp2(3);
  dp2.ascii_load(f);
  close(f);

  bool ok = (dp1 == dp2);

  return ok;
}

// Zero-dimension universe.
/*!
 * @verifies PPL-SPEC-001464
 */
bool
roundtrip_zero_dimensional_universe_direct_product() {
  const char* my_file = "ascii_dump_load1.dat";

  No_Reduction_Product dp1(0);

  fstream f;
  open(f, my_file, ios_base::out);
  dp1.ascii_dump(f);
  close(f);

  open(f, my_file, ios_base::in);
  No_Reduction_Product dp2(3);
  dp2.ascii_load(f);
  close(f);

  bool ok = (dp1 == dp2);

  return ok;
}

/*!
  @verifies PPL-SPEC-001464
*/
typedef Domain_Product<NNC_Polyhedron, Grid>::Direct_Product
Reversed_No_Reduction_Product;

/*!
  @verifies PPL-SPEC-001464
*/
bool
literal_product_components(const Grid& grid, const NNC_Polyhedron& polyhedron,
                           const Grid& expected_grid,
                           const NNC_Polyhedron& expected_polyhedron) {
  return grid == expected_grid && polyhedron == expected_polyhedron;
}

/*!
  @verifies PPL-SPEC-001464
*/
bool
literal_product_components(const NNC_Polyhedron& polyhedron, const Grid& grid,
                           const Grid& expected_grid,
                           const NNC_Polyhedron& expected_polyhedron) {
  return literal_product_components(grid, polyhedron, expected_grid,
                                    expected_polyhedron);
}

/*!
  @verifies PPL-SPEC-001464
*/
template <typename Product>
void
populate_fractional_product(Product& product) {
  const Variable A(0), B(1);
  product.refine_with_congruence((2*A %= 1) / 4);
  product.refine_with_constraint(3*B - 3*A == 1);
  product.refine_with_constraint(A > 0);
  product.refine_with_constraint(A < 3);
}

/*!
  @verifies PPL-SPEC-001464
*/
Grid
literal_fractional_lattice(bool cut_phase) {
  const Variable A(0), B(1), C(2);
  Grid_Generator_System generators;
  generators.insert(grid_point((cut_phase ? 15 : 3)*A
                               + (cut_phase ? 17 : 5)*B + 0*C, 6));
  generators.insert(parameter((cut_phase ? 4 : 2)*A
                              + (cut_phase ? 4 : 2)*B));
  generators.insert(grid_line(C));
  return Grid(generators);
}

/*!
  @verifies PPL-SPEC-001464
*/
NNC_Polyhedron
literal_fractional_strip(bool cut_phase) {
  const Variable A(0), B(1);
  NNC_Polyhedron expected(3);
  expected.add_constraint(3*B - 3*A == 1);
  expected.add_constraint(A > (cut_phase ? 1 : 0));
  expected.add_constraint(A < 3);
  return expected;
}

/*!
  @verifies PPL-SPEC-001464
*/
template <typename Product>
bool
check_fractional_product(Product& product, bool cut_phase = false) {
  const Variable A(0), B(1), C(2);
  if (!product.OK() || product.space_dimension() != 3 || product.is_empty()
      || !literal_product_components(product.domain1(), product.domain2(),
                                     literal_fractional_lattice(cut_phase),
                                     literal_fractional_strip(cut_phase)))
    return false;
  const Generator first = point(3*A + 5*B + 0*C, 6);
  const Generator second = point(15*A + 17*B + 0*C, 6);
  const Generator free_coordinate = point(15*A + 17*B - 6*C, 6);
  const Generator wrong_phase = point(9*A + 11*B + 0*C, 6);
  const Generator wrong_equation = point(15*A + 18*B + 0*C, 6);
  const Generator outside_strip = point(27*A + 29*B + 0*C, 6);
  const Poly_Gen_Relation inside = Poly_Gen_Relation::subsumes();
  const Poly_Gen_Relation outside = Poly_Gen_Relation::nothing();
  return product.relation_with(first) == (cut_phase ? outside : inside)
    && product.relation_with(second) == inside
    && product.relation_with(free_coordinate) == inside
    && product.relation_with(wrong_phase) == outside
    && product.relation_with(wrong_equation) == outside
    && product.relation_with(outside_strip) == outside
    && product.relation_with(line(C)) == inside
    && product.relation_with(ray(A + B + 0*C)) == outside;
}

/*!
  @verifies PPL-SPEC-001464
*/
template <typename Product>
bool
fractional_product_roundtrip() {
  // Querying the source before dumping is optional: both the unreduced and
  // reduced public states have the same independently specified components.
  for (const bool queried : {false, true}) {
    Product original(3);
    populate_fractional_product(original);
    if (queried && !check_fractional_product(original))
      return false;
    std::ostringstream out;
    original.ascii_dump(out);
    std::istringstream in(out.str());
    Product restored(0);
    if (!restored.ascii_load(in) || !check_fractional_product(restored))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001464
*/
bool
fractional_lattice_strip_roundtrip() {
  return fractional_product_roundtrip<No_Reduction_Product>();
}

/*!
  @verifies PPL-SPEC-001464
*/
bool
reversed_fractional_lattice_strip_roundtrip() {
  return fractional_product_roundtrip<Reversed_No_Reduction_Product>();
}

/*!
 * @verifies PPL-SPEC-001464
 */
bool
loaded_product_cut_and_phase_history() {
  const Variable A(0);
  No_Reduction_Product original(3);
  populate_fractional_product(original);
  std::ostringstream out;
  original.ascii_dump(out);
  std::istringstream in(out.str());
  No_Reduction_Product restored(0);
  if (!restored.ascii_load(in) || !check_fractional_product(restored))
    return false;
  restored.refine_with_constraint(A > 1);
  restored.refine_with_congruence((2*A %= 5) / 8);
  return check_fractional_product(restored, true);
}

/*!
 * @verifies PPL-SPEC-001464
 */
bool
incompatible_lattice_component_roundtrip() {
  const Variable A(0);
  No_Reduction_Product original(3);
  populate_fractional_product(original);
  // A=1/2+2Z and A=1+2Z are disjoint.  The convex component alone
  // retains the nonempty open strip; No_Reduction does not smash it.
  original.refine_with_congruence((2*A %= 2) / 4);
  std::ostringstream out;
  original.ascii_dump(out);
  std::istringstream in(out.str());
  No_Reduction_Product restored(0);
  return restored.ascii_load(in) && restored.OK()
    && restored.space_dimension() == 3 && restored.is_empty()
    && restored.domain1().is_empty() && !restored.domain2().is_empty()
    && restored.domain2() == literal_fractional_strip(false);
}

/*!
  @verifies PPL-SPEC-001464
*/
template <typename Product>
bool
product_serialization_control(string& valid) {
  Product original(3);
  populate_fractional_product(original);
  std::ostringstream out;
  original.ascii_dump(out);
  valid = out.str();
  std::istringstream in(valid);
  Product restored(0);
  return restored.ascii_load(in) && check_fractional_product(restored);
}

/*!
  @verifies PPL-SPEC-001464
*/
template <typename Product>
bool
reject_product_at(const string& valid, string::size_type pos,
                  string::size_type length, const char* replacement) {
  if (pos == string::npos || pos + length > valid.size())
    return false;
  // The failed destination has no promised observable state.  Check only
  // ascii_load's bool and allow normal destruction of the fresh object.
  std::istringstream truncated(valid.substr(0, pos));
  Product missing(0);
  if (missing.ascii_load(truncated))
    return false;
  string malformed(valid);
  malformed.replace(pos, length, replacement);
  std::istringstream in(malformed);
  Product rejected(0);
  return !rejected.ascii_load(in);
}

/*!
  @verifies PPL-SPEC-001464
*/
bool
product_header_marker_rejections() {
  string valid;
  if (!product_serialization_control<No_Reduction_Product>(valid))
    return false;
  const char* const tokens[] = {"Partially_Reduced_Product", "Domain", "1:",
                                "Domain 2:", "2:"};
  bool ok = true;
  for (const char* token : tokens)
    ok &= reject_product_at<No_Reduction_Product>(
      valid, valid.find(token), string(token).size(), "unexpected_token");
  return ok;
}

/*!
  @verifies PPL-SPEC-001464
*/
bool
product_reduction_flag_rejections() {
  string valid;
  if (!product_serialization_control<No_Reduction_Product>(valid))
    return false;
  const string::size_type pos = valid.find('\n') + 1;
  const string::size_type end = valid.find('\n', pos);
  if (end == string::npos)
    return false;
  const char* const malformed[] = {"?reduced", "+broken", "-broken", "+"};
  bool ok = true;
  for (const char* token : malformed)
    ok &= reject_product_at<No_Reduction_Product>(valid, pos, end - pos, token);
  return ok;
}

/*!
  @verifies PPL-SPEC-001464
*/
template <typename Product>
bool
product_component_marker_rejections(unsigned component) {
  string valid;
  if (!product_serialization_control<Product>(valid))
    return false;
  const string marker = component == 1 ? "Domain 1:" : "Domain 2:";
  const string::size_type domain = valid.find(marker);
  if (domain == string::npos)
    return false;
  const string::size_type pos
    = valid.find_first_not_of(" \t\r\n", domain + marker.size());
  const string::size_type end = valid.find_first_of(" \t\r\n", pos);
  if (pos == string::npos || end == string::npos)
    return false;
  return reject_product_at<Product>(valid, pos, end - pos, "unexpected_token");
}

/*!
  @verifies PPL-SPEC-001464
*/
bool
product_first_component_load_rejections() {
  return product_component_marker_rejections<No_Reduction_Product>(1)
    && product_component_marker_rejections<Reversed_No_Reduction_Product>(1);
}

/*!
  @verifies PPL-SPEC-001464
*/
bool
product_second_component_load_rejections() {
  return product_component_marker_rejections<No_Reduction_Product>(2)
    && product_component_marker_rejections<Reversed_No_Reduction_Product>(2);
}

} // namespace

BEGIN_MAIN
  DO_TEST(roundtrip_universe_direct_product);
  DO_TEST(roundtrip_direct_product_with_congruence);
  DO_TEST(roundtrip_direct_product_with_strict_constraint);
  DO_TEST(roundtrip_direct_product_with_constraint_and_congruence);
  DO_TEST(roundtrip_multidimensional_relational_direct_product);
  DO_TEST(roundtrip_empty_direct_product);
  DO_TEST(roundtrip_zero_dimensional_empty_direct_product);
  DO_TEST(roundtrip_zero_dimensional_universe_direct_product);
  DO_TEST(fractional_lattice_strip_roundtrip);
  DO_TEST(reversed_fractional_lattice_strip_roundtrip);
  DO_TEST(loaded_product_cut_and_phase_history);
  DO_TEST(incompatible_lattice_component_roundtrip);
  DO_TEST(product_header_marker_rejections);
  DO_TEST(product_reduction_flag_rejections);
  DO_TEST(product_first_component_load_rejections);
  DO_TEST(product_second_component_load_rejections);
END_MAIN
