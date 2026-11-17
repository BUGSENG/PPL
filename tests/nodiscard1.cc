/* Compiler checks for owning and fallible results, without executing calls.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only.
See <https://www.gnu.org/licenses/>. */

#include <ppl.hh>
#include <memory>

using namespace Parma_Polyhedra_Library;

using Iterator = Linear_Expression_Interface::const_iterator_interface;
using Dense_Expression = Linear_Expression_Impl<Dense_Row>;
using Sparse_Expression = Linear_Expression_Impl<Sparse_Row>;
using Dense_Iterator = Dense_Expression::const_iterator;
using Sparse_Iterator = Sparse_Expression::const_iterator;

// Qualification checks the declaration even when a compiler misses the
// diagnostic through virtual dispatch (GCC PR 84476). Neither form is run.
#ifdef PPL_NODISCARD_QUALIFIED
#define PPL_DISCARD(object, owner, operation) object.owner::operation
#else
#define PPL_DISCARD(object, owner, operation) object.operation
#endif

[[maybe_unused]] static void
check_owning_results(PIP_Tree_Node& node,
                     PIP_Solution_Node& solution,
                     PIP_Decision_Node& decision,
                     Iterator& iterator,
                     Dense_Expression::const_iterator& dense_iterator,
                     Sparse_Expression::const_iterator& sparse_iterator,
                     Linear_Expression_Interface& expression,
                     Dense_Expression& dense,
                     Sparse_Expression& sparse) {
#ifndef PPL_NODISCARD_CASE
  std::unique_ptr<PIP_Tree_Node> a(node.clone());
  std::unique_ptr<PIP_Tree_Node> b(solution.clone());
  std::unique_ptr<PIP_Tree_Node> c(decision.clone());
  std::unique_ptr<Iterator> d(iterator.clone());
  std::unique_ptr<Iterator> e(dense_iterator.clone());
  std::unique_ptr<Iterator> f(sparse_iterator.clone());
  std::unique_ptr<Iterator> g(expression.begin());
  std::unique_ptr<Iterator> h(expression.end());
  std::unique_ptr<Iterator> i(expression.lower_bound(Variable(0)));
  std::unique_ptr<Iterator> j(dense.begin());
  std::unique_ptr<Iterator> k(dense.end());
  std::unique_ptr<Iterator> l(dense.lower_bound(Variable(0)));
  std::unique_ptr<Iterator> m(sparse.begin());
  std::unique_ptr<Iterator> n(sparse.end());
  std::unique_ptr<Iterator> o(sparse.lower_bound(Variable(0)));
  // These views borrow from the node; discarding them does not leak.
  node.as_solution();
  node.as_decision();
#elif PPL_NODISCARD_CASE == 0
  PPL_DISCARD(node, PIP_Tree_Node, clone());
#elif PPL_NODISCARD_CASE == 1
  PPL_DISCARD(solution, PIP_Solution_Node, clone());
#elif PPL_NODISCARD_CASE == 2
  PPL_DISCARD(decision, PIP_Decision_Node, clone());
#elif PPL_NODISCARD_CASE == 3
  PPL_DISCARD(iterator, Iterator, clone());
#elif PPL_NODISCARD_CASE == 4
  PPL_DISCARD(dense_iterator, Dense_Iterator, clone());
#elif PPL_NODISCARD_CASE == 5
  PPL_DISCARD(sparse_iterator, Sparse_Iterator, clone());
#elif PPL_NODISCARD_CASE == 6
  PPL_DISCARD(expression, Linear_Expression_Interface, begin());
#elif PPL_NODISCARD_CASE == 7
  PPL_DISCARD(expression, Linear_Expression_Interface, end());
#elif PPL_NODISCARD_CASE == 8
  PPL_DISCARD(expression, Linear_Expression_Interface, lower_bound(Variable(0)));
#elif PPL_NODISCARD_CASE == 9
  PPL_DISCARD(dense, Dense_Expression, begin());
#elif PPL_NODISCARD_CASE == 10
  PPL_DISCARD(dense, Dense_Expression, end());
#elif PPL_NODISCARD_CASE == 11
  PPL_DISCARD(dense, Dense_Expression, lower_bound(Variable(0)));
#elif PPL_NODISCARD_CASE == 12
  PPL_DISCARD(sparse, Sparse_Expression, begin());
#elif PPL_NODISCARD_CASE == 13
  PPL_DISCARD(sparse, Sparse_Expression, end());
#elif PPL_NODISCARD_CASE == 14
  PPL_DISCARD(sparse, Sparse_Expression, lower_bound(Variable(0)));
#else
#error Invalid nodiscard diagnostic case
#endif
}

using Product = Partially_Reduced_Product<
  C_Polyhedron, Grid, No_Reduction<C_Polyhedron, Grid>>;

[[maybe_unused]] static void
check_exact_update_results(Rational_Box& box, Grid& grid,
                           BD_Shape<mpz_class>& bd,
                           Octagonal_Shape<mpz_class>& octagon,
                           C_Polyhedron& closed, NNC_Polyhedron& nnc,
                           Product& product,
                           Pointset_Powerset<C_Polyhedron>& disjunction) {
#ifndef PPL_NODISCARD_EXACT_CASE
  const bool accepted[] = {
    box.upper_bound_assign_if_exact(box),
    grid.upper_bound_assign_if_exact(grid),
    bd.upper_bound_assign_if_exact(bd),
    bd.integer_upper_bound_assign_if_exact(bd),
    octagon.upper_bound_assign_if_exact(octagon),
    octagon.integer_upper_bound_assign_if_exact(octagon),
    closed.poly_hull_assign_if_exact(closed),
    closed.upper_bound_assign_if_exact(closed),
    nnc.poly_hull_assign_if_exact(nnc),
    nnc.upper_bound_assign_if_exact(nnc),
    product.upper_bound_assign_if_exact(product)
  };
  (void)accepted;
  // Exception/ownership-only tests may explicitly discard an outcome.
  (void)box.upper_bound_assign_if_exact(box);
  // A powerset join always succeeds, so its result need not be checked.
  disjunction.upper_bound_assign_if_exact(disjunction);
#elif PPL_NODISCARD_EXACT_CASE == 0
  box.upper_bound_assign_if_exact(box);
#elif PPL_NODISCARD_EXACT_CASE == 1
  grid.upper_bound_assign_if_exact(grid);
#elif PPL_NODISCARD_EXACT_CASE == 2
  bd.upper_bound_assign_if_exact(bd);
#elif PPL_NODISCARD_EXACT_CASE == 3
  bd.integer_upper_bound_assign_if_exact(bd);
#elif PPL_NODISCARD_EXACT_CASE == 4
  octagon.upper_bound_assign_if_exact(octagon);
#elif PPL_NODISCARD_EXACT_CASE == 5
  octagon.integer_upper_bound_assign_if_exact(octagon);
#elif PPL_NODISCARD_EXACT_CASE == 6
  closed.poly_hull_assign_if_exact(closed);
#elif PPL_NODISCARD_EXACT_CASE == 7
  closed.upper_bound_assign_if_exact(closed);
#elif PPL_NODISCARD_EXACT_CASE == 8
  nnc.poly_hull_assign_if_exact(nnc);
#elif PPL_NODISCARD_EXACT_CASE == 9
  nnc.upper_bound_assign_if_exact(nnc);
#elif PPL_NODISCARD_EXACT_CASE == 10
  product.upper_bound_assign_if_exact(product);
#else
#error Invalid exact-update diagnostic case
#endif
}
