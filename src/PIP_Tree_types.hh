/* Copyright (C) 2001-2010 Roberto Bagnara
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is free software; as a special exception the author gives
unlimited permission to copy and/or distribute it, with or without
modifications, as long as this notice is preserved.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE. */

#ifndef PPL_PIP_TREE_TYPES_HH
#define PPL_PIP_TREE_TYPES_HH 1

namespace Parma_Polyhedra_Library {

class PIP_Tree_Node;
class PIP_Solution_Node;
class PIP_Decision_Node;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Names the returned borrowed parametric solution-tree type.
  @satisfies PPL-SPEC-001490
*/
#endif
/* @satisfies PPL-SPEC-001490 */
typedef const PIP_Tree_Node* PIP_Tree;

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_PIP_TREE_TYPES_HH)
