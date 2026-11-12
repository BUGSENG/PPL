/* CO_Tree class implementation: non-inline template functions.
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

#ifndef PPL_CO_TREE_TEMPLATES_HH
#define PPL_CO_TREE_TEMPLATES_HH 1

#include <memory>

namespace Parma_Polyhedra_Library {

template <typename Iterator>
CO_Tree::CO_Tree(Iterator i, const dimension_type n) {

  if (n == 0) {
    init(dimension_type{0});
    PPL_ASSERT(OK());
    return;
  }

  const dimension_type new_max_depth
    = static_cast<dimension_type>(integer_log2(n) + 1);
  reserved_size = (static_cast<dimension_type>(1) << new_max_depth) - 1;

  if (is_greater_than_ratio(n, reserved_size, max_density_percent)
      && (reserved_size != minimum_capacity)) {
    reserved_size = (reserved_size*2) + 1;
  }

  init(reserved_size);

  tree_iterator root(*this);

  // This is static and with static allocation, to improve performance.
  // sizeof_to_bits(sizeof(dimension_type)) is the maximum k such that
  // 2^k-1 is a dimension_type, so it is the maximum tree height.
  // For each node level, the stack may contain up to 4 elements: two elements
  // with operation PARENT, one element with operation RIGHT_CHILD and one element
  // with operation VISIT. An additional element with operation LEFT_CHILD can be at the
  // top of the tree.
  static PPL_TLS std::pair<dimension_type, Traversal_Operation>
    stack[(maximum_pending_frames_per_level
           * sizeof_to_bits(sizeof(dimension_type))) + 1U];

  dimension_type stack_first_empty = 0;

  // A pair (n, operation) in the stack means:
  //
  // * Go to the parent, if operation is PARENT.
  // * Go to the left child, then fill the current tree with n elements, if
  //   operation is LEFT_CHILD.
  // * Go to the right child, then fill the current tree with n elements, if
  //   operation is RIGHT_CHILD.
  // * Fill the current tree with n elements, if operation is VISIT.

  stack[0].first = n;
  stack[0].second = Traversal_Operation::VISIT;
  ++stack_first_empty;

  while (stack_first_empty != 0) {

    // Implement
    //
    // <CODE>
    //   top_n         = stack.top().first;
    //   top_operation = stack.top().second;
    // </CODE>
    const dimension_type top_n = stack[stack_first_empty - 1].first;
    const Traversal_Operation top_operation = stack[stack_first_empty - 1].second;

    switch (top_operation) {

    case Traversal_Operation::PARENT:
      root.get_parent();
      --stack_first_empty;
      continue;

    case Traversal_Operation::LEFT_CHILD:
      root.get_left_child();
      break;

    case Traversal_Operation::RIGHT_CHILD:
      root.get_right_child();
      break;
    case Traversal_Operation::VISIT:
      break;

    default:
#ifndef NDEBUG
      PPL_UNREACHABLE;
#else
      // Other operation codes leave navigation to the pending visit below.
      break;
#endif
    }

    // We now visit the current tree

    if (top_n == 0) {
      --stack_first_empty;
    }
    else {
      if (top_n == 1) {
        PPL_ASSERT(root.index() == unused_index);
        try {
          const dimension_type key = i.index();
          std::construct_at(data + root.dfs_index(), *i);
          // Mark the slot live only after construction has succeeded.
          root.index() = key;
          ++i;
        }
        catch (...) {
          destroy();
          throw;
        }
        --stack_first_empty;
      }
      else {
        PPL_ASSERT(stack_first_empty + left_subtree_frame_offset < sizeof(stack)/sizeof(stack[0]));

        const dimension_type half = (top_n + 1) / 2;
        stack[stack_first_empty - 1].second = Traversal_Operation::PARENT;
        stack[stack_first_empty    ] = std::make_pair(top_n - half, Traversal_Operation::RIGHT_CHILD);
        stack[stack_first_empty + 1] = std::make_pair(dimension_type{1}, Traversal_Operation::VISIT);
        stack[stack_first_empty + 2].second = Traversal_Operation::PARENT;
        stack[stack_first_empty + left_subtree_frame_offset] = std::make_pair(half - 1, Traversal_Operation::LEFT_CHILD);
        stack_first_empty += new_frames_per_descent;
      }
    }
  }
  size_ = n;
  PPL_ASSERT(OK());
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CO_TREE_TEMPLATES_HH)
