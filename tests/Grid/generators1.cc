/* Test Grid::generators().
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
#include <utility>

#include <array>

namespace {

// Empty grid.
/*!
  \brief Check roundtrip empty grid through generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_empty_grid_through_generators() {
  Grid gr1(7, EMPTY);

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.grid_generators();

  Grid gr2(gs);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// Universe grid.
/*!
  \brief Check roundtrip universe grid through generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_universe_grid_through_generators() {
  Grid gr1(7);

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.grid_generators();

  Grid gr2(gs);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// Zero dimension empty grid.
/*!
  \brief Check roundtrip empty zero dimensional grid through generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_empty_zero_dimensional_grid_through_generators() {
  Grid gr1(0, EMPTY);

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.grid_generators();

  Grid gr2(gs);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// Zero dimension universe grid.
/*!
  \brief Check roundtrip zero dimensional universe through generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_zero_dimensional_universe_through_generators() {
  Grid gr1(0);

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.grid_generators();

  Grid gr2(gs);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// Skew grid in 3D.
/*!
  \brief Check roundtrip skew grid through generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_skew_grid_through_generators() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(3*B));
  gr1.add_grid_generator(grid_point(5*A + 2*B));
  gr1.add_grid_generator(grid_point(7*B));
  gr1.add_grid_generator(grid_line(C));

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.grid_generators();

  Grid gr2(gs);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// 3D rectilinear grid defined by congruences.
/*!
  \brief Check roundtrip rectilinear congruence grid through generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_rectilinear_congruence_grid_through_generators() {
  Variable A(0);
  Variable B(1);

  Grid gr1(3);
  gr1.add_congruence((A %= 0) / 10);
  gr1.add_congruence((B %= 10) / 0);

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.grid_generators();

  Grid gr2(gs);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// Get a reference to the empty generators, add a point, use the
// reference to create a new grid.
/*!
  \brief Check borrowed generators track first point insertion.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
borrowed_generators_track_first_point_insertion() {
  Grid gr1(3, EMPTY);

  const Grid_Generator_System& gs = gr1.grid_generators();

  // Add a point.  The idea is to check that `gs' still refers to a
  // generator system that matches the grid.
  gr1.add_grid_generator(grid_point());

  Grid known_gr = gr1;

  Grid gr2(gs);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// In zero dimensions get a reference to the universe generators,
// empty the grid, and then use the reference to create a new grid.
/*!
  \brief Check borrowed zero dimensional generators track emptiness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
borrowed_zero_dimensional_generators_track_emptiness() {
  Grid gr1(0);

  const Grid_Generator_System& gs = gr1.grid_generators();

  // Empty the grid.  The idea is to check that `gs' still refers to a
  // generator system that matches the grid.
  gr1.add_congruence(Congruence::zero_dim_false());

  Grid known_gr = gr1;

  Grid gr2(gs);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// Empty grid, where updating the generators finds the grid empty.
/*!
  \brief Check generator conversion discovers latent empty grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
generator_conversion_discovers_latent_empty_grid() {
  Variable A(0);

  Grid gr1(7);
  gr1.add_constraint(A == 1);
  gr1.add_constraint(A == 0);

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.grid_generators();

  Grid gr2(gs);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// Skew grid in 3D defined with generators with a non-integral parameter.
/*!
  \brief Check roundtrip rational anchor and parameter grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_rational_anchor_and_parameter_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(3*B, 2));
  gr1.add_grid_generator(grid_point(5*A + 2*B));
  gr1.add_grid_generator(parameter(11*B, 2));
  gr1.add_grid_generator(grid_line(C));

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.grid_generators();

  Grid gr2(gs);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// Grid defined with an integral point but non-integral parameter.
/*!
  \brief Check roundtrip integral anchor with rational parameter.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_integral_anchor_with_rational_parameter() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(3*B));
  gr1.add_grid_generator(grid_point(5*A + 2*B));
  gr1.add_grid_generator(parameter(11*B, 2));
  gr1.add_grid_generator(grid_line(C));

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.grid_generators();

  Grid gr2(gs);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// Grid defined with an integral point and parameter.
/*!
  \brief Check roundtrip integral anchor and parameter grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_integral_anchor_and_parameter_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(3*B));
  gr1.add_grid_generator(grid_point(5*A + 2*B));
  gr1.add_grid_generator(parameter(11*B));
  gr1.add_grid_generator(grid_line(C));

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.grid_generators();

  Grid gr2(gs);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// inserted generator system has more space dimensions that
// the old generator system.
/*!
  \brief Check insert larger dimensional generator system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
insert_larger_dimensional_generator_system() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(3*A, 2));

  Grid_Generator_System gs1;
  gs1.insert(grid_point(5*A + 2*B, 3));
  gs1.insert(parameter(11*C, 2));

  gs.insert(std::move(gs1));

  Grid gr(gs);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(3*A, 2));
  known_gr.add_grid_generator(grid_point(5*A + 2*B, 3));
  known_gr.add_grid_generator(parameter(11*C, 2));

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr ***");

  return ok;
}

// test clear() for nonempty generator system.
/*!
  \brief Check clear nonempty generator system yields zero dimensional empty
  grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
clear_nonempty_generator_system_yields_zero_dimensional_empty_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(3*A, 2));
  gs.insert(grid_point(5*A + 2*B, 3));
  gs.insert(parameter(11*C, 2));

  print_generators(gs, "*** gs ***");

  gs.clear();

  Grid gr(gs);

  Grid known_gr(0, EMPTY);

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr ***");
  nout << "gr.space_dimension = " << gr.space_dimension() << endl;

  return ok;
}

// test clear() for empty generator system.
// This test showed a bug in the code for clear() in
// Grid_Generator_System_inlines.hh which is now corrected.
/*!
  \brief Check clear empty generator system yields zero dimensional empty
  grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
clear_empty_generator_system_yields_zero_dimensional_empty_grid() {
  Grid_Generator_System gs;

  print_generators(gs, "*** gs ***");

  gs.clear();

  Grid gr(gs);

  Grid known_gr(0, EMPTY);

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr ***");
  nout << "gr.space_dimension = " << gr.space_dimension() << endl;

  return ok;
}

// space_dimension
/*!
  \brief Check generator system reports ambient dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
generator_system_reports_ambient_dimension() {
  Variable A(3);
  Variable B(7);
  Variable C(4);

  Grid_Generator_System ggs(grid_point(A - 3*B + 21*C, 21));

  bool ok = (ggs.space_dimension() == 8);

  print_generators(ggs, "*** ggs ***");

  return ok;
}

// Recycling_insert
/*!
  \brief Check recycle parameter and line generator system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
recycle_parameter_and_line_generator_system() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System ggs1;
  ggs1.insert(parameter(11*B));
  ggs1.insert(grid_line(C));
  ggs1.insert(grid_point(3*B));

  Grid_Generator_System ggs;
  ggs.insert(std::move(ggs1));
  print_generators(ggs, "*** ggs ***");

  Grid gr(ggs);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(3*B));
  known_gr.add_grid_generator(parameter(11*B));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr(ggs} ***");

  return ok;
}

// Comparing Systems with different space dimensions
/*!
  \brief Check different generator system dimensions define different grids.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
different_generator_system_dimensions_define_different_grids() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable E(4);

  Grid_Generator_System ggs;
  ggs.insert(grid_point(3*B));
  ggs.insert(grid_line(E));
  print_generators(ggs, "*** ggs ***");

  Grid gr(ggs);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(3*B));
  known_gr.add_grid_generator(parameter(11*B));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr != known_gr);

  print_generators(gr, "*** gr(ggs} ***");

  return ok;
}


// A recycled zero parameter contributes a dimension, but no direction.
/*!
  \brief Check zero recycled parameter extends dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
zero_recycled_parameter_extends_dimension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Grid_Generator_System ggs;
  ggs.insert(grid_point(3*A + 2*B, 6));
  ggs.insert(parameter(2*A + B, 3));
  ggs.insert(grid_line(C));
  const Grid_Generator_System saved(ggs);
  Grid_Generator zero = parameter(0*D, 15);
  ggs.insert(std::move(zero));

  Grid expected(4);
  expected.add_congruence((6*A - 12*B %= -1) / 0);
  expected.add_congruence((3*B %= 0) / 1);
  expected.add_congruence((D %= 0) / 0);
  Grid original(3);
  original.add_congruence((6*A - 12*B %= -1) / 0);
  original.add_congruence((3*B %= 0) / 1);
  Grid actual(ggs);
  bool ok = ggs.space_dimension() == 4 && ggs.OK();
  ok &= actual == expected && actual.OK();
  ok &= Grid(saved) == original && saved.OK();
  print_generators(actual, "*** zero-parameter dimension extension ***");
  return ok;
}

// Combining rational steps 2/3 and 5/3 yields step 1/3 on one affine line.
/*!
  \brief Check recycled rational step system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
recycled_rational_step_system() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Grid_Generator_System receiver;
  receiver.insert(grid_point(A + 2*B, 3));
  receiver.insert(parameter(2*A + 4*B, 3));
  const Grid_Generator_System saved(receiver);
  Grid_Generator_System donor;
  donor.insert(parameter(5*A + 10*B, 3));
  donor.insert(grid_line(C));
  Grid_Generator zero = parameter(0*D);
  donor.insert(std::move(zero));
  bool ok = donor.space_dimension() == 4 && donor.OK();
  receiver.insert(std::move(donor));

  Grid expected(4);
  expected.add_congruence((3*A %= 0) / 1);
  expected.add_congruence((B - 2*A %= 0) / 0);
  expected.add_congruence((D %= 0) / 0);
  Grid original(2);
  original.add_congruence((3*A %= 1) / 2);
  original.add_congruence((B - 2*A %= 0) / 0);
  Grid actual(receiver);
  ok &= receiver.space_dimension() == 4 && receiver.OK();
  ok &= actual == expected && actual.OK();
  ok &= Grid(saved) == original && saved.OK();
  print_generators(actual, "*** recycled rational steps ***");
  return ok;
}

// An empty donor system still carries the dimensions of discarded zeros.
/*!
  \brief Check empty recycled system preserves zero extension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
empty_recycled_system_preserves_zero_extension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Grid_Generator_System receiver;
  receiver.insert(grid_point(3*A - 2*B, 6));
  receiver.insert(parameter(A, 2));
  const Grid_Generator_System saved(receiver);
  Grid_Generator_System donor;
  Grid_Generator zero_c = parameter(0*C);
  Grid_Generator zero_e = parameter(0*E);
  donor.insert(std::move(zero_c));
  donor.insert(std::move(zero_e));
  bool ok = donor.empty() && donor.space_dimension() == 5 && donor.OK();
  receiver.insert(std::move(donor));

  Grid expected(5);
  expected.add_congruence((2*A %= 0) / 1);
  expected.add_congruence((3*B %= -1) / 0);
  expected.add_congruence((C %= 0) / 0);
  expected.add_congruence((D %= 0) / 0);
  expected.add_congruence((E %= 0) / 0);
  Grid original(2);
  original.add_congruence((2*A %= 0) / 1);
  original.add_congruence((3*B %= -1) / 0);
  Grid actual(receiver);
  ok &= receiver.space_dimension() == 5 && receiver.OK();
  ok &= actual == expected && actual.OK();
  ok &= Grid(saved) == original && saved.OK();
  print_generators(actual, "*** empty recycled dimension donor ***");
  return ok;
}

// An affine rational lattice with a continuous third coordinate is
// (1/2,-1/3,0) + n*(2,1,0) + t*(0,0,1), n in Z, t in R.
/*!
  \brief Check grid generator system representation preserves skew lattice.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
grid_generator_system_representation_preserves_skew_lattice() {
  const Variable A(0), B(1), C(2);
  Grid expected(3);
  expected.add_congruence((3*B %= -1) / 3);
  expected.add_congruence((6*A - 12*B %= 7) / 0);
  for (Representation initial : {DENSE, SPARSE}) {
    Grid_Generator_System source(initial);
    source.insert(grid_point(3*A - 2*B, 6));
    source.insert(parameter(2*A + B));
    source.insert(grid_line(C));
    const Grid_Generator_System saved(source);
    const Representation other = initial == DENSE ? SPARSE : DENSE;
    for (Representation rep : {initial, other, other, initial}) {
      source.set_representation(rep);
      if (source.representation() != rep || source.space_dimension() != 3
          || source.empty() || !source.OK() || Grid(source) != expected)
        return false;
      unsigned points = 0, parameters = 0, lines = 0;
      for (const Grid_Generator& row : source) {
        if (row.representation() != rep || row.space_dimension() != 3
            || !row.OK())
          return false;
        points += row.is_point();
        parameters += row.is_parameter();
        lines += row.is_line();
      }
      if (points != 1 || parameters != 1 || lines != 1)
        return false;
    }
    if (saved.representation() != initial || !saved.OK()
        || Grid(saved) != expected)
      return false;
  }
  return true;
}

/*!
  \brief Check grid generator represented copy is independent.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
grid_generator_represented_copy_is_independent() {
  const Variable A(0), B(1), C(2);
  Grid expected(3);
  expected.add_congruence((3*B %= -1) / 3);
  expected.add_congruence((6*A - 12*B %= 7) / 0);
  for (Representation rep : {DENSE, SPARSE}) {
    Grid_Generator_System donor(rep);
    donor.insert(grid_point(3*A - 2*B, 6));
    donor.insert(parameter(2*A + B));
    donor.insert(grid_line(C));
    const Representation other = rep == DENSE ? SPARSE : DENSE;
    Grid_Generator_System copy(donor, other);
    donor.clear();
    donor.insert(grid_point());
    copy.set_representation(rep);
    const Grid_Generator_System& alias = copy;
    copy = alias;
    if (!copy.OK() || copy.representation() != rep
        || copy.space_dimension() != 3 || Grid(copy) != expected
        || donor.space_dimension() != 0 || !donor.OK()
        || Grid(donor).is_empty())
      return false;
  }
  return true;
}

/*!
  \brief Check empty grid generator conversion preserves dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
empty_grid_generator_conversion_preserves_dimension() {
  const Variable E(4);
  for (Representation initial : {DENSE, SPARSE}) {
    Grid_Generator_System source(dimension_type(3), initial);
    for (Representation rep : {initial, initial == DENSE ? SPARSE : DENSE}) {
      source.set_representation(rep);
      if (source.representation() != rep || !source.empty()
          || source.begin() != source.end() || source.space_dimension() != 3
          || !source.OK() || !Grid(source).is_empty())
        return false;
    }
    source.insert(parameter(0*E));
    source.set_representation(initial);
    if (!source.empty() || source.space_dimension() != 5 || !source.OK())
      return false;
    Grid empty(source);
    if (!empty.is_empty() || empty.space_dimension() != 5)
      return false;
    source.clear();
    if (!source.empty() || source.space_dimension() != 0
        || source.representation() != initial || !source.OK())
      return false;
  }
  return true;
}


/*!
  \brief Check grid generator coefficient rejection retains generator.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
grid_generator_coefficient_rejection_retains_generator() {
  const Variable A(0), B(1), C(2);
  const std::array<Grid_Generator, 3> generators
    = {{grid_point(2*A - 3*B, 5), parameter(2*A - 3*B, 5),
        grid_line(2*A - 3*B)}};
  for (const Grid_Generator& generator : generators) {
    std::ostringstream before;
    generator.ascii_dump(before);
    bool rejected = false;
    try {
      (void) generator.coefficient(C);
    }
    catch (const std::invalid_argument& error) {
      const std::string message(error.what());
      rejected = message.find("Grid_Generator::coefficient(v)")
                   != std::string::npos
        && message.find("space_dimension() == 2") != std::string::npos
        && message.find("space_dimension() == 3") != std::string::npos;
    }
    std::ostringstream after;
    generator.ascii_dump(after);
    if (!rejected || before.str() != after.str()
        || generator.coefficient(A) != 2 || generator.coefficient(B) != -3
        || !generator.OK()) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check grid public status histories roundtrip.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
grid_public_status_histories_roundtrip() {
  const Variable A(0), B(1);
  Grid current(0, EMPTY);
  Grid restored(3);
  for (unsigned phase = 0; phase != 5; ++phase) {
    if (phase == 1) {
      current = Grid(0);
    }
    else if (phase == 2) {
      current = Grid(2);
    }
    else if (phase == 3) {
      current.add_congruence((A %= 2) / 0);
      current.add_congruence((B %= -3) / 0);
    }
    else if (phase == 4) {
      current.add_congruence((A %= 0) / 0);
    }
    (void) current.minimized_congruences();
    (void) current.minimized_grid_generators();
    std::ostringstream output;
    current.ascii_dump(output);
    std::istringstream input(output.str());
    if (!restored.ascii_load(input) || !current.OK() || !restored.OK()
        || restored.space_dimension() != (phase <= 1 ? 0 : 2)
        || restored.is_empty() != (phase == 0 || phase == 4)
        || restored.is_universe() != (phase == 1 || phase == 2)) {
      return false;
    }
    if (phase == 3
        && (restored.affine_dimension() != 0
            || restored.relation_with(grid_point(2*A - 3*B))
                 != Poly_Gen_Relation::subsumes()
            || restored.relation_with(grid_point(2*A - 2*B))
                 != Poly_Gen_Relation::nothing())) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check empty grid generator streams keep literal false across
  dimension changes.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001250
*/
bool
empty_grid_generator_streams_keep_literal_false_across_dimension_changes() {
  using IO_Operators::operator<<;
  const Variable E(4);
  for (Representation representation : {DENSE, SPARSE}) {
    Grid_Generator_System generators(dimension_type(3), representation);
    for (unsigned phase = 0; phase != 3; ++phase) {
      if (phase == 1)
        generators.insert(parameter(0*E));
      else if (phase == 2)
        generators.clear();
      std::ostringstream output;
      output << generators;
      if (output.str() != "false" || !generators.empty() || !generators.OK()
          || generators.space_dimension() != (phase == 0 ? 3 : phase == 1 ? 5 : 0))
        return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(roundtrip_empty_grid_through_generators);
  DO_TEST(roundtrip_universe_grid_through_generators);
  DO_TEST(roundtrip_empty_zero_dimensional_grid_through_generators);
  DO_TEST(roundtrip_zero_dimensional_universe_through_generators);
  DO_TEST(roundtrip_skew_grid_through_generators);
  DO_TEST(roundtrip_rectilinear_congruence_grid_through_generators);
  DO_TEST(borrowed_generators_track_first_point_insertion);
  DO_TEST(borrowed_zero_dimensional_generators_track_emptiness);
  DO_TEST(generator_conversion_discovers_latent_empty_grid);
  DO_TEST(roundtrip_rational_anchor_and_parameter_grid);
  DO_TEST(roundtrip_integral_anchor_with_rational_parameter);
  DO_TEST(roundtrip_integral_anchor_and_parameter_grid);
  DO_TEST(insert_larger_dimensional_generator_system);
  DO_TEST(clear_nonempty_generator_system_yields_zero_dimensional_empty_grid);
  DO_TEST(clear_empty_generator_system_yields_zero_dimensional_empty_grid);
  DO_TEST(generator_system_reports_ambient_dimension);
  DO_TEST(recycle_parameter_and_line_generator_system);
  DO_TEST(different_generator_system_dimensions_define_different_grids);
  DO_TEST(zero_recycled_parameter_extends_dimension);
  DO_TEST(recycled_rational_step_system);
  DO_TEST(empty_recycled_system_preserves_zero_extension);
  DO_TEST(grid_generator_system_representation_preserves_skew_lattice);
  DO_TEST(grid_generator_represented_copy_is_independent);
  DO_TEST(empty_grid_generator_conversion_preserves_dimension);
  DO_TEST(grid_generator_coefficient_rejection_retains_generator);
  DO_TEST(grid_public_status_histories_roundtrip);
  DO_TEST(empty_grid_generator_streams_keep_literal_false_across_dimension_changes);
END_MAIN
