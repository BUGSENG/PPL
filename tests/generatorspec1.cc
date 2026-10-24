/* Public generator and generator-system contracts.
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include <algorithm>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

using Coordinates = std::vector<int>;
const Representation representations[] = {DENSE, SPARSE};
const Generator::Type kinds[] = {Generator::LINE, Generator::RAY,
                                 Generator::POINT, Generator::CLOSURE_POINT};

mpz_class
integer_value(Coefficient_traits::const_reference value) {
#ifdef PPL_GMP_INTEGERS
  return value;
#else
  return mpz_class(std::to_string(value.raw_value()));
#endif
}

Linear_Expression
expression(const Coordinates& coordinates, int constant = 0, Representation r = SPARSE) {
  Linear_Expression e(r);
  e.set_space_dimension(coordinates.size());
  e.set_inhomogeneous_term(Coefficient(constant));
  for (dimension_type i = 0; i < coordinates.size(); ++i)
    e.set_coefficient(Variable(i), Coefficient(coordinates[i]));
  return e;
}

Generator
generator(Generator::Type kind, const Coordinates& coordinates,
          int divisor = 1, Representation r = SPARSE, int constant = 0) {
  const Linear_Expression e = expression(coordinates, constant, r);
  switch (kind) {
  case Generator::LINE: return Generator::line(e, r);
  case Generator::RAY: return Generator::ray(e, r);
  case Generator::POINT: return Generator::point(e, Coefficient(divisor), r);
  case Generator::CLOSURE_POINT: return Generator::closure_point(e, Coefficient(divisor), r);
  }
  throw std::logic_error("Invalid test generator kind.");
}

bool
matches_geometry(const Generator& actual, Generator::Type kind,
                 const Coordinates& expected, int divisor = 1) {
  if (actual.type() != kind || actual.space_dimension() != expected.size() || !actual.OK()) return false;
  if (kind == Generator::POINT || kind == Generator::CLOSURE_POINT) {
    if (actual.divisor() <= 0) return false;
    for (dimension_type i = 0; i < expected.size(); ++i) {
      mpq_class observed(integer_value(actual.coefficient(Variable(i))), integer_value(actual.divisor()));
      mpq_class wanted(expected[i], divisor);
      observed.canonicalize(); wanted.canonicalize();
      if (observed != wanted) return false;
    }
    return true;
  }
  auto pivot = std::find_if(expected.begin(), expected.end(), [](int value) { return value != 0; });
  if (pivot == expected.end()) return false;
  const dimension_type index = pivot - expected.begin();
  mpq_class ratio(integer_value(actual.coefficient(Variable(index))), mpz_class(*pivot));
  ratio.canonicalize();
  if (ratio == 0 || (kind == Generator::RAY && ratio < 0)) return false;
  for (dimension_type i = 0; i < expected.size(); ++i)
    if (mpq_class(integer_value(actual.coefficient(Variable(i)))) != ratio * expected[i]) return false;
  return true;
}

bool
same_fields(const Generator& a, const Generator& b) {
  if (a.type() != b.type() || a.space_dimension() != b.space_dimension()) return false;
  if (!a.is_line_or_ray() && a.divisor() != b.divisor()) return false;
  for (dimension_type i = 0; i < a.space_dimension(); ++i)
    if (a.coefficient(Variable(i)) != b.coefficient(Variable(i))) return false;
  return true;
}

/*! @verifies PPL-SPEC-000181 Checks kinds and exact rational/directional meaning.
    @verifies PPL-SPEC-000182 Checks directional construction, ignored constants and zero rejection. */
bool
line_and_ray_construction() {
  for (Representation r : representations)
    for (const Coordinates& coordinates : {Coordinates{0, -4, 2, 0}, Coordinates{2, 0, -6}}) {
      const Linear_Expression e = expression(coordinates, 7, r);
      const Generator forms[] = {Generator::line(e, r), line(e, r), Generator::ray(e, r), ray(e, r)};
      for (unsigned i = 0; i < 4; ++i)
        if (!matches_geometry(forms[i], i < 2 ? Generator::LINE : Generator::RAY, coordinates)
            || forms[i].representation() != r) return false;
      if (forms[0].coefficient(Variable(coordinates[0] == 0 ? 1 : 0)) <= 0
          || e.inhomogeneous_term() != 7) return false;
    }
  for (Representation r : representations)
    for (const Coordinates& coordinates : {Coordinates{}, Coordinates{0, 0, 0}}) {
      const Linear_Expression zero = expression(coordinates, 7, r);
      for (bool is_line : {false, true}) {
        try { const Generator invalid = is_line ? line(zero, r) : ray(zero, r); return false; }
        catch (const std::invalid_argument&) {}
      }
    }
  return true;
}

/*! @verifies PPL-SPEC-000183 Checks rational factories, divisor signs/defaults and input aliases.
    @verifies PPL-SPEC-000184 Checks default and shared zero-dimensional origins. */
bool
rational_point_and_closure_factories() {
  static_assert(Generator::default_representation == SPARSE);
  if (!matches_geometry(Generator::zero_dim_point(), Generator::POINT, Coordinates{})
      || !matches_geometry(Generator::zero_dim_closure_point(), Generator::CLOSURE_POINT, Coordinates{})) return false;
  for (Representation r : representations) {
    const Coordinates coordinates{2, 0, -6, 0};
    const Linear_Expression e = expression(coordinates, 4, r);
    for (int divisor : {-4, -1, 1, 4}) {
      const Generator forms[] = {Generator::point(e, Coefficient(divisor), r), point(e, Coefficient(divisor), r),
        Generator::closure_point(e, Coefficient(divisor), r), closure_point(e, Coefficient(divisor), r)};
      for (unsigned i = 0; i < 4; ++i)
        if (!matches_geometry(forms[i], i < 2 ? Generator::POINT : Generator::CLOSURE_POINT, coordinates, divisor)
            || forms[i].representation() != r) return false;
    }
    const Generator unit[] = {Generator::point(e, r), point(e, r),
                              Generator::closure_point(e, r), closure_point(e, r)};
    for (unsigned i = 0; i < 4; ++i)
      if (!matches_geometry(unit[i], i < 2 ? Generator::POINT : Generator::CLOSURE_POINT, coordinates)) return false;
    const Generator origins[] = {Generator(r), Generator::point(r), point(r),
                                 Generator::closure_point(r), closure_point(r)};
    for (unsigned i = 0; i < 5; ++i)
      if (!matches_geometry(origins[i], i < 3 ? Generator::POINT : Generator::CLOSURE_POINT, Coordinates{})) return false;
    const Generator borrowed = point(e, e.inhomogeneous_term(), r);
    if (!matches_geometry(borrowed, Generator::POINT, coordinates, 4) || e.inhomogeneous_term() != 4) return false;
    for (bool closure : {false, true}) {
      try { const Generator bad = closure ? closure_point(e, Coefficient(0), r) : point(e, Coefficient(0), r); return false; }
      catch (const std::invalid_argument&) {}
    }
  }
  return matches_geometry(point(), Generator::POINT, Coordinates{})
    && matches_geometry(closure_point(), Generator::CLOSURE_POINT, Coordinates{});
}

/*! @verifies PPL-SPEC-000185 Checks owned copies, assignment and swaps.
    @verifies PPL-SPEC-000186 Checks exact fields across storage conversions.
    @verifies PPL-SPEC-000190 Checks public kind predicates, bounds and borrowed views. */
bool
generator_values_storage_and_views() {
  const Coordinates coordinates{2, 0, -3, 0};
  for (Generator::Type kind : kinds)
    for (Representation r : representations)
      for (Representation s : representations) {
        Generator source = generator(kind, coordinates, 2, r), copy(source), changed(source, s), assigned;
        if (!same_fields(source, copy) || !same_fields(source, changed)
            || copy.representation() != r || changed.representation() != s || &(assigned = source) != &assigned) return false;
        Generator& alias = assigned;
        if (&(assigned = alias) != &assigned) return false;
        Generator moved(std::move(source));
        if (!same_fields(source, moved) || &(assigned = std::move(source)) != &assigned || !same_fields(source, assigned)) return false;
        if (source.is_line() != (kind == Generator::LINE) || source.is_ray() != (kind == Generator::RAY)
            || source.is_point() != (kind == Generator::POINT)
            || source.is_closure_point() != (kind == Generator::CLOSURE_POINT)
            || source.is_line_or_ray() != (kind == Generator::LINE || kind == Generator::RAY)) return false;
        if (source.is_line_or_ray()) {
          try { (void) source.divisor(); return false; }
          catch (const std::invalid_argument&) {}
        }
        const auto view = source.expression();
        Linear_Expression materialized(view);
        if (materialized.inhomogeneous_term() != 0 || materialized.space_dimension() != 4) return false;
        for (dimension_type i = 0; i < 4; ++i)
          if (materialized.coefficient(Variable(i)) != source.coefficient(Variable(i))) return false;
        for (dimension_type index : {dimension_type(4), dimension_type(8)}) {
          try { (void) source.coefficient(Variable(index)); return false; }
          catch (const std::invalid_argument&) {}
        }
        source.set_representation(s); source.set_representation(s);
        if (!same_fields(source, copy) || source.representation() != s) return false;
        source.set_space_dimension(2);
        if (copy.space_dimension() != 4 || materialized.space_dimension() != 4) return false;
        source.m_swap(copy); swap(source, copy); source.m_swap(source); swap(source, source);
        std::unique_ptr<Generator> survivor;
        { Generator owner(copy); survivor.reset(new Generator(owner)); }
        if (!same_fields(*survivor, copy)) return false;
      }
  return true;
}

/*! @verifies PPL-SPEC-000187 Checks dimensioned copies and valid resizing.
    @verifies PPL-SPEC-000188 Checks permutations and inserted zero coordinates.
    @verifies PPL-SPEC-000189 Checks coordinate removal and collapsed directions. */
bool
generator_coordinate_transformations() {
  const Coordinates original{2, 0, -3, 1, 0};
  for (Generator::Type kind : kinds)
    for (Representation r : representations) {
      const Generator source = generator(kind, original, 2, r);
      Generator resized(source, dimension_type(2)), extended(source, dimension_type(7), r);
      if (!matches_geometry(resized, kind, Coordinates{2, 0}, 2)
          || !matches_geometry(extended, kind, Coordinates{2, 0, -3, 1, 0, 0, 0}, 2)) return false;
      resized.set_space_dimension(5);
      if (!matches_geometry(resized, kind, Coordinates{2, 0, 0, 0, 0}, 2)) return false;
      Generator changed(source);
      changed.swap_space_dimensions(Variable(0), Variable(3));
      if (!matches_geometry(changed, kind, Coordinates{1, 0, -3, 2, 0}, 2)) return false;
      changed = source;
      changed.permute_space_dimensions({Variable(0), Variable(2), Variable(3)});
      if (!matches_geometry(changed, kind, Coordinates{1, 0, 2, -3, 0}, 2)) return false;
      changed.permute_space_dimensions({}); changed.permute_space_dimensions({Variable(1)});
      for (dimension_type insertion : {dimension_type(0), dimension_type(2), dimension_type(5)}) {
        changed = source; changed.shift_space_dimensions(Variable(insertion), 2);
        Coordinates expected = original; expected.insert(expected.begin() + insertion, 2, 0);
        if (!matches_geometry(changed, kind, expected, 2)) return false;
      }
      changed = source;
      if (!changed.remove_space_dimensions(Variables_Set())) return false;
      Variables_Set remove; remove.insert(Variable(1)); remove.insert(Variable(3));
      if (!changed.remove_space_dimensions(remove)
          || !matches_geometry(changed, kind, Coordinates{2, -3, 0}, 2)) return false;
      remove = Variables_Set(Variable(0), Variable(2));
      const bool survived = changed.remove_space_dimensions(remove);
      if (kind == Generator::LINE || kind == Generator::RAY) {
        if (survived || !matches_geometry(changed, Generator::POINT, Coordinates{})) return false;
      }
      else if (!survived || !matches_geometry(changed, kind, Coordinates{}, 2)) return false;
    }
  return Generator::max_space_dimension() == Linear_Expression::max_space_dimension();
}

/*! @verifies PPL-SPEC-000191 Checks geometric equivalence and stored identity with rational oracles. */
bool
generator_equivalence_and_identity() {
  const Coordinates a{2, 0, -3}, scaled{4, 0, -6}, negative{-2, 0, 3};
  for (Generator::Type kind : kinds) {
    const Generator first = generator(kind, a, 2), copy(first, DENSE);
    const Generator equivalent = generator(kind, scaled, 4);
    const Generator different = generator(kind, Coordinates{2, 1, -3}, 2);
    const Generator dimensioned(first, dimension_type(4));
    if (!first.is_equivalent_to(copy) || !first.is_equal_to(copy) || !(first == equivalent)
        || first != equivalent || first.is_equivalent_to(different) || first.is_equivalent_to(dimensioned)) return false;
    if (kind == Generator::LINE || kind == Generator::RAY) {
      const Generator opposite = generator(kind, negative);
      if (first.is_equivalent_to(opposite) != (kind == Generator::LINE)) return false;
    }
  }
  const Generator included = point(Variable(0)), closure = closure_point(Variable(0));
  return !included.is_equivalent_to(closure);
}

bool
interval_membership(const Generator_System& gs, bool open, bool lower_bounded_only = false) {
  const NNC_Polyhedron polyhedron(gs);
  const Variable x(0);
  for (int numerator = -2; numerator <= 6; ++numerator) {
    const Generator query = point(numerator*x, 2);
    const mpq_class coordinate(numerator, 2);
    const bool expected = lower_bounded_only ? coordinate >= 0
      : open ? coordinate > 0 && coordinate < 2 : coordinate >= 0 && coordinate <= 2;
    if (polyhedron.relation_with(query).implies(Poly_Gen_Relation::subsumes()) != expected) return false;
  }
  return true;
}

Generator_System
open_segment(Representation r) {
  const Variable x(0);
  Generator_System gs(r);
  gs.insert(closure_point(0*x)); gs.insert(point(x)); gs.insert(closure_point(2*x));
  return gs;
}

/*! @verifies PPL-SPEC-000195 Checks independent closed/open hull and supporting-point examples.
    @verifies PPL-SPEC-000197 Checks insertion, copied-source preservation and recycled ownership.
    @verifies PPL-SPEC-000198 Checks container emptiness, dimensions and collapsed directions. */
bool
generator_system_hulls_and_insertion() {
  static_assert(Generator_System::default_representation == SPARSE);
  const Variable x(0), z(2);
  if (Generator_System::zero_dim_univ().empty() || Generator_System::zero_dim_univ().space_dimension() != 0) return false;
  for (Representation r : representations) {
    Generator_System empty(r);
    if (!empty.empty() || empty.space_dimension() != 0) return false;
    empty.set_space_dimension(4);
    if (!empty.empty() || empty.space_dimension() != 4) return false;
    Generator_System closed(r); closed.insert(point(0*x)); closed.insert(point(2*x));
    if (!interval_membership(closed, false)) return false;
    Generator_System open = open_segment(r);
    if (!interval_membership(open, true)) return false;
    Generator copied = point(x, 2);
    open.insert(copied); open.insert(*open.begin());
    if (!matches_geometry(copied, Generator::POINT, Coordinates{1}, 2) || !interval_membership(open, true)) return false;
    Generator recycled = point(x, 2);
    open.insert(recycled, Recycle_Input());
    if (!interval_membership(open, true)) return false;
    Generator_System halfline(ray(x), r);
    if (halfline.empty()) return false;
    halfline.insert(point(0*x));
    if (!interval_membership(halfline, false, true)) return false;
    Generator_System shrink(r); shrink.insert(point(2*x + z, 2)); shrink.insert(ray(z)); shrink.insert(line(z));
    shrink.set_space_dimension(1);
    for (auto i = shrink.begin(); i != shrink.end(); ++i)
      if (!i->is_point() || !matches_geometry(*i, Generator::POINT, Coordinates{2}, 2)) return false;
    shrink.set_space_dimension(0);
    if (shrink.empty() || !shrink.begin()->is_point() || shrink.begin()->space_dimension() != 0) return false;
    open.clear();
    if (!open.empty() || open.space_dimension() != 0 || open.representation() != r) return false;
  }
  return Generator_System::max_space_dimension() == Generator::max_space_dimension();
}

/*! @verifies PPL-SPEC-000196 Checks system owning values, swaps and representation conversion.
    @verifies PPL-SPEC-000199 Checks independent forward iterator positions and public geometry. */
bool
generator_system_values_and_iterators() {
  for (Representation r : representations)
    for (Representation s : representations) {
      Generator_System source = open_segment(r), copied(source), changed(source, s), assigned;
      if (!interval_membership(copied, true) || !interval_membership(changed, true)
          || copied.representation() != r || changed.representation() != s || &(assigned = source) != &assigned) return false;
      Generator_System& alias = assigned;
      if (&(assigned = alias) != &assigned) return false;
      Generator_System moved(std::move(source));
      if (!interval_membership(moved, true) || !interval_membership(source, true)
          || &(assigned = std::move(source)) != &assigned) return false;
      source.set_representation(s); source.set_representation(s);
      if (!interval_membership(source, true) || source.representation() != s) return false;
      auto first = source.begin(), copy(first);
      Generator_System::const_iterator empty, empty_copy(empty);
      if (&(empty_copy = first) != &empty_copy || empty_copy != first || &*first != first.operator->()) return false;
      auto old = first++;
      if (old != copy || first == old || &++old != &old || old != first) return false;
      for (auto i = source.begin(); i != source.end(); ++i)
        if (i->space_dimension() != 1 || i->representation() != s) return false;
      std::unique_ptr<Generator_System> survivor;
      { Generator_System owner(source); survivor.reset(new Generator_System(owner)); }
      source.clear(); source.m_swap(copied); swap(source, copied); source.m_swap(source); swap(source, source);
      if (!source.empty() || !interval_membership(copied, true) || !interval_membership(*survivor, true)) return false;
    }
  return true;
}

class Error_Output {
public:
  explicit Error_Output(std::ostream& sink) : saved(std::cerr.rdbuf(sink.rdbuf())) {}
  ~Error_Output() { std::cerr.rdbuf(saved); }
private:
  std::streambuf* saved;
};

/*! @verifies PPL-SPEC-000192 Checks all-kind generator reloads and ordinary malformed rejection.
    @verifies PPL-SPEC-000200 Checks system reload with NNC hull and encoded representation. */
bool
reloadable_generators_and_systems() {
  for (Representation r : representations)
    for (Representation s : representations) {
      for (Generator::Type kind : kinds) {
        const Generator original = generator(kind, Coordinates{2, 0, -3, 0}, 2, r);
        std::ostringstream output, error;
        original.ascii_dump(output);
        { Error_Output redirect(error); original.ascii_dump(); }
        if (error.str() != output.str()) return false;
        Generator loaded(s);
        std::istringstream input(output.str() + " trailing");
        std::string trailing;
        if (!loaded.ascii_load(input) || !same_fields(loaded, original)
            || loaded.representation() != s || !(input >> trailing) || trailing != "trailing") return false;
      }
      for (bool populated : {false, true}) {
        Generator_System original(r);
        if (populated) original = open_segment(r); else original.set_space_dimension(3);
        std::ostringstream output, error;
        original.ascii_dump(output);
        { Error_Output redirect(error); original.ascii_dump(); }
        if (output.str() != error.str()) return false;
        Generator_System loaded(s);
        std::istringstream input(output.str());
        if (!loaded.ascii_load(input) || loaded.space_dimension() != original.space_dimension()
            || loaded.representation() != r) return false;
        if (populated ? !interval_membership(loaded, true) : !loaded.empty()) return false;
      }
    }
  for (const char* invalid : {"", "size", "size 2 1", "size 1 1 bad (C)", "size 1 1 P bad", "size 1 1 C (C)"}) {
    Generator target;
    std::istringstream input(invalid);
    if (target.ascii_load(input)) return false;
    std::istringstream replacement("size 2 2 1 P (C)");
    if (!target.ascii_load(replacement) || !matches_geometry(target, Generator::POINT, Coordinates{1}, 2)) return false;
  }
  for (const char* invalid : {"", "bad", "topology bad", "topology NECESSARILY_CLOSED", "topology NECESSARILY_CLOSED 0 wrong"}) {
    Generator_System target;
    std::istringstream input(invalid);
    if (target.ascii_load(input)) return false;
    const Generator_System original = open_segment(SPARSE);
    std::ostringstream output; original.ascii_dump(output);
    std::istringstream replacement(output.str());
    if (!target.ascii_load(replacement) || !interval_membership(target, true)) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000192 Checks expression rejection before generator
    kind/topology parsing and complete replacement after failures. */
bool
failed_expression_stops_generator_reload() {
  for (Representation r : representations) {
    for (const char* prefix : {"nonsense", "size 0"}) {
      Generator target = generator(Generator::POINT, Coordinates{1}, 2, r);
      std::istringstream input(std::string(prefix) + " P (C) trailing");
      if (target.ascii_load(input)) return false;
      std::string kind, topology, trailing;
      if (!(input >> kind >> topology >> trailing) || kind != "P"
          || topology != "(C)" || trailing != "trailing") return false;
      std::istringstream good("size 2 2 1 P (C)");
      if (!target.ascii_load(good) || target.representation() != r
          || !matches_geometry(target, Generator::POINT, Coordinates{1}, 2))
        return false;
    }
    for (const char* invalid : {"size 2 bad 1 P (C)",
                                "size 2 2 1 P broken"}) {
      Generator target(r);
      std::istringstream input(invalid);
      if (target.ascii_load(input)) return false;
      // Failure can leave partial fields. Inspect only after full replacement.
      std::istringstream good("size 2 2 1 P (C)");
      if (!target.ascii_load(good) || target.representation() != r
          || !matches_geometry(target, Generator::POINT, Coordinates{1}, 2))
        return false;
    }
  }
  return true;
}

void
indexed_formatter(std::ostream& stream, Variable variable) { stream << 'v' << variable.id(); }
class Coordinate_Formatter {
public:
  Coordinate_Formatter() : saved(Variable::get_output_function()) { Variable::set_output_function(indexed_formatter); }
  ~Coordinate_Formatter() { Variable::set_output_function(saved); }
private:
  Variable::output_function_type* saved;
};

/*! @verifies PPL-SPEC-000193 Checks literal all-kind/type displays and system separators.
    @verifies PPL-SPEC-000194 Checks invariant/memory queries and unchanged geometry. */
bool
generator_output_and_diagnostics() {
  Coordinate_Formatter names;
  const Coordinates coordinates{2, 0, -3};
  const char* text[] = {"l(2*v0 - 3*v2)", "r(2*v0 - 3*v2)", "p((2*v0 - 3*v2)/2)", "c((2*v0 - 3*v2)/2)"};
  const char* types[] = {"LINE", "RAY", "POINT", "CLOSURE_POINT"};
  for (Representation r : representations) {
    for (unsigned i = 0; i < 4; ++i) {
      const Generator g = generator(kinds[i], coordinates, 2, r);
      std::ostringstream output, type, error;
      if (&IO_Operators::operator<<(output, g) != &output || output.str() != text[i]
          || &IO_Operators::operator<<(type, g.type()) != &type || type.str() != types[i]) return false;
      { Error_Output redirect(error); g.print(); }
      if (error.str() != text[i] || !g.OK()
          || g.total_memory_in_bytes() != sizeof(g) + g.external_memory_in_bytes()) return false;
    }
    Generator_System gs(r);
    std::ostringstream empty;
    if (&IO_Operators::operator<<(empty, gs) != &empty || empty.str() != "false") return false;
    gs = open_segment(r);
    std::ostringstream output, expected, error;
    bool first = true;
    for (auto i = gs.begin(); i != gs.end(); ++i) {
      if (!first) expected << ", "; first = false;
      IO_Operators::operator<<(expected, *i);
    }
    IO_Operators::operator<<(output, gs);
    { Error_Output redirect(error); gs.print(); }
    if (output.str() != expected.str() || error.str() != expected.str() || !gs.OK()
        || gs.total_memory_in_bytes() != sizeof(gs) + gs.external_memory_in_bytes()) return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(line_and_ray_construction);
  DO_TEST(rational_point_and_closure_factories);
  DO_TEST(generator_values_storage_and_views);
  DO_TEST(generator_coordinate_transformations);
  DO_TEST(generator_equivalence_and_identity);
  DO_TEST(generator_system_hulls_and_insertion);
  DO_TEST(generator_system_values_and_iterators);
  DO_TEST(reloadable_generators_and_systems);
  DO_TEST(generator_output_and_diagnostics);
  DO_TEST(failed_expression_stops_generator_reload);
END_MAIN
