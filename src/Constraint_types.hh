/* Copyright (C) 2001-2010 Roberto Bagnara
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE. */

#ifndef PPL_CONSTRAINT_TYPES_HH
#define PPL_CONSTRAINT_TYPES_HH 1

namespace Parma_Polyhedra_Library {

class Constraint;

/*! \brief A common iterator that supplies readable constraint input.

    Requires implicit copying of a traversal lvalue, reading as
    <CODE>const Constraint&</CODE>, prefix increment and a boolean inequality
    test. Does not require default construction or a postfix result.

    @satisfies PPL-SPEC-001469
    @satisfies PPL-SPEC-001484
*/
template <typename In>
concept Constraint_Input_Iterator = requires(In& first, In& last) {
  // Argument initialization checks the implicit copy and reference binding.
  // Avoid iterator_traits: deduced pointer types can instantiate client code
  // before its normal use and alter optimized function layout.
  [](In) {}(first);
  [](const Constraint&) {}(*first);
  ++first;
  bool(first != last);
};

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CONSTRAINT_TYPES_HH)
