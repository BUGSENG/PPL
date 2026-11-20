/* CO_Tree class declaration.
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

#ifndef PPL_CO_TREE_DEFS_HH
#define PPL_CO_TREE_DEFS_HH 1

#include "CO_Tree_types.hh"

#include "Coefficient_defs.hh"
#include <memory>
#include <cstddef>
#include <type_traits>
#include <vector>

#ifndef PPL_CO_TREE_EXTRA_DEBUG
#ifdef PPL_ABI_BREAKING_EXTRA_DEBUG
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief
  Enables extra debugging information for class CO_Tree.

  \ingroup PPL_CXX_interface
  When <CODE>PPL_CO_TREE_EXTRA_DEBUG</CODE> evaluates to <CODE>true</CODE>,
  each CO_Tree iterator and const_iterator carries a pointer to the associated
  tree; this enables extra consistency checks to be performed.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
#define PPL_CO_TREE_EXTRA_DEBUG 1
#else // !defined(PPL_ABI_BREAKING_EXTRA_DEBUG)
#define PPL_CO_TREE_EXTRA_DEBUG 0
#endif // !defined(PPL_ABI_BREAKING_EXTRA_DEBUG)
#endif // !defined(PPL_CO_TREE_EXTRA_DEBUG)


namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  A cache-oblivious binary search tree of pairs.

  \ingroup PPL_CXX_interface
  This class implements a binary search tree with keys of dimension_type type
  and data of Coefficient type, laid out in a dynamically-sized array.

  The array-based layout saves calls to new/delete (to insert \f$n\f$ elements
  only \f$O(\log n)\f$ allocations are performed) and, more importantly, is
  much more cache-friendly than a standard (pointer-based) tree, because the
  elements are stored sequentially in memory (leaving some holes to allow
  fast insertion of new elements).
  The downside of this representation is that all iterators are invalidated
  when an element is added or removed, because the array could have been
  enlarged or shrunk. This is partially addressed by providing references to
  internal end iterators that are updated when needed.

  B-trees are cache-friendly too, but the cache size is fixed (usually at
  compile-time). This raises two problems: firstly the cache size must be
  known in advance and those data structures do not perform well with other
  cache sizes and, secondly, even if the cache size is known, the
  optimizations target only one level of cache. This kind of data structures
  are called cache aware. This implementation, instead, is cache oblivious:
  it performs well with every cache size, and thus exploits all of the
  available caches.

  Assuming \p n is the number of elements in the tree and \p B is the number
  of (dimension_type, Coefficient) pairs that fit in a cache line, the
  time and cache misses complexities are the following:

  - Insertions/Queries/Deletions: \f$O(\log^2 n)\f$ time,
                                  \f$O(\log \frac{n}{B}))\f$ cache misses.
  - Tree traversal from begin() to end(), using an %iterator: \f$O(n)\f$ time,
         \f$O(\frac{n}{B})\f$  cache misses.
  - Queries with a hint: \f$O(\log k)\f$ time and \f$O(\log \frac{k}{B})\f$
    cache misses, where k is the distance between the given %iterator and the
    searched element (or the position where it would have been).

  The binary search tree is embedded in a (slightly bigger) complete tree,
  that is enlarged and shrunk when needed. The complete tree is laid out
  in an in-order DFS layout in two arrays: one for the keys and one for the
  associated data.
  The indexes and values are stored in different arrays to reduce
  cache-misses during key queries.

  The maximum supported number of elements is returned by max_size().
  It accounts for complete-tree capacities, density computations, and
  representable allocation sizes.  Available memory can impose a lower limit.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000601 Owns the ordered key-to-coefficient map independently of physical holes. */
class CO_Tree {

public:
  class const_iterator;
  class iterator;

private:
  //! This is used for node heights and depths in the tree.
  typedef unsigned height_t;

  static_assert(C_Integer<height_t>::max
                >= sizeof_to_bits(sizeof(dimension_type)),
                "height_t is too small to store depths.");

  template <bool Const>
  class basic_tree_iterator;
  using tree_iterator = basic_tree_iterator<false>;
  using const_tree_iterator = basic_tree_iterator<true>;

  // Allows focused tests of the private tree-iterator contract.
  friend struct CO_Tree_Test_Access;

  // This must be declared here, because it is a friend of const_iterator.
  /*! \brief
    Returns the index of the current element in the DFS layout of the
    complete tree.

    \return
    the index of the current element in the DFS layout of the complete
            tree.

    \param itr
    the iterator that points to the desired element.
  @satisfies PPL-SPEC-001629
  */
  dimension_type dfs_index(const_iterator itr) const;

  // This must be declared here, because it is a friend of iterator.
  /*! \brief
    Returns the index of the current element in the DFS layout of the
    complete tree.

    \return
    the index of the current element in the DFS layout of the complete
            tree.

    \param itr
    the iterator that points to the desired element.
  @satisfies PPL-SPEC-001629
  */
  dimension_type dfs_index(iterator itr) const;

public:

  /*! \brief
    The type of the data elements associated with keys.

    If this is changed, occurrences of Coefficient_zero() in the CO_Tree
    implementation have to be replaced with constants of the correct type.
  */
  typedef Coefficient data_type;
  typedef Coefficient_traits::const_reference data_type_const_reference;

  /*! \brief
    A const %iterator on the tree elements, ordered by key.

    Iterator increment and decrement operations are \f$O(1)\f$ time.
    These iterators are invalidated by operations that add or remove elements
    from the tree.
  */
  /*!
    @satisfies PPL-SPEC-000606 Holds a borrowed const_iterator position and its conversion/lifetime operations. */
  class const_iterator {
  private:
  public:

    typedef std::bidirectional_iterator_tag iterator_category;
    typedef const data_type value_type;
    typedef std::ptrdiff_t difference_type;
    typedef value_type* pointer;
    typedef data_type_const_reference reference;

    /*! \brief
      Constructs an invalid const_iterator.

      This constructor takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000606 Constructs an unbound borrowed position. */
    explicit const_iterator();

    /*! \brief
      Constructs an %iterator pointing to the first element of the tree.

      \param source_tree
      The tree that the new %iterator will point to.

      This constructor takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000609 Borrows the first entry or the empty end. */
    explicit const_iterator(const CO_Tree& source_tree);
    /*! @satisfies PPL-SPEC-000609 Rejects a temporary backing owner. */
    const_iterator(const CO_Tree&&) = delete;

    /*! \brief
      Constructs a const_iterator pointing to the i-th node of the tree.

      \param source_tree
      The tree that the new %iterator will point to.

      \param i
      The index of the element in \p source_tree to which the %iterator will point
      to.

      The i-th node must be a node with a value or end().

      This constructor takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000615 Borrows an occupied physical slot or the true end slot. */
    const_iterator(const CO_Tree& source_tree, dimension_type i);
    /*! @satisfies PPL-SPEC-000615 Rejects a temporary backing owner. */
    const_iterator(const CO_Tree&&, dimension_type) = delete;

    /*! \brief
      The copy constructor.

      \param itr
      The %iterator that will be copied.

      This constructor takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000606 Copies the complete borrowed const position. */
    const_iterator(const const_iterator& itr);

    /*! \brief
      Converts an iterator into a const_iterator.

      \param itr
      The iterator that will be converted into a const_iterator.

      This constructor takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000606 Converts a mutable position to its const view. */
    const_iterator(const iterator& itr);

    /*! \brief
      Swaps itr with *this.

      \param itr
      The %iterator that will be swapped with *this.

      This method takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000606 Exchanges complete borrowed const positions. */
    void m_swap(const_iterator& itr) noexcept;

    /*! \brief
      Assigns \p itr to *this .

      \param itr
      The %iterator that will be assigned into *this.

      This method takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000606 Assigns the borrowed const position.

      \return
      A reference to \p *this after the update.
    */
    const_iterator& operator=(const const_iterator& itr) &;

    /*! \brief
      Assigns \p itr to *this .

      \param itr
      The %iterator that will be assigned into *this.

      This method takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000606 Assigns a mutable position to its const view.

      \return
      A reference to \p *this after the update.
    */
    const_iterator& operator=(const iterator& itr) &;

    /*! \brief
      Navigates to the next element.

      This method takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000608 Advances to the next stored key or end.

      \return
      A reference to the updated iterator.
    */
    const_iterator& operator++() &;

    /*! \brief
      Navigates to the previous element.

      This method takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000608 Moves to the preceding occupied entry.

      \return
      A reference to the updated iterator.
    */
    const_iterator& operator--() &;

    /*! \brief
      Navigates to the next element.

      This method takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000608 Advances while returning the preceding position.

      \return
      The iterator value before the update.
    */
    const_iterator operator++(int);

    /*! \brief
      Navigates to the previous element.

      This method takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000608 Retreats while returning the preceding position.

      \return
      The iterator value before the update.
    */
    const_iterator operator--(int);

    /*! \brief
      Returns the current element.

      @satisfies PPL-SPEC-000607 Reads the coefficient at the occupied position.

      \return
      The current element.
    */
    data_type_const_reference operator*() const;

    /*! \brief
      Returns the index of the element pointed to by \c *this.

      \return
      the index of the element pointed to by \c *this.
    */
    /*!
      @satisfies PPL-SPEC-000607 Reads the logical key at the occupied position. */
    dimension_type index() const;

    /*! \brief
      Compares \p *this with x .

      \param x
      The %iterator that will be compared with *this.
    */
    /*!
      @satisfies PPL-SPEC-000606 Compares compatible borrowed const positions.

      \return
      \c true if the operands compare equal; \c false otherwise.
    */
    bool operator==(const const_iterator& x) const;

    /*! \brief
      Compares \p *this with x .

      \param x
      The %iterator that will be compared with *this.
    */
    /*!
      @satisfies PPL-SPEC-000606 Negates compatible-position equality.

      \return
      \c true if the operands compare unequal; \c false otherwise.
    */
    bool operator!=(const const_iterator& x) const;

  private:
    //! Checks the internal invariants, in debug mode only.
    bool OK() const;

    //! A pointer to the corresponding element of the tree's indexes[] array.
    const dimension_type* current_index;

    //! A pointer to the corresponding element of the tree's data[] array.
    const data_type* current_data;

#if PPL_CO_TREE_EXTRA_DEBUG
    //! A pointer to the corresponding tree, used for debug purposes only.
    const CO_Tree* tree;
#endif

    friend dimension_type CO_Tree::dfs_index(const_iterator itr) const;
  };

  /*! \brief
    An %iterator on the tree elements, ordered by key.

    Iterator increment and decrement operations are \f$O(1)\f$ time.
    These iterators are invalidated by operations that add or remove elements
    from the tree.
  */
  /*!
    @satisfies PPL-SPEC-000606 Holds a borrowed iterator position and its conversion/lifetime operations. */
  class iterator {
  public:

    typedef std::bidirectional_iterator_tag iterator_category;
    typedef data_type value_type;
    typedef std::ptrdiff_t difference_type;
    typedef value_type* pointer;
    typedef value_type& reference;

    /*! \brief
      Constructs an invalid iterator.

      This constructor takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000606 Constructs an unbound borrowed position. */
    iterator();

    /*! \brief
      Constructs an %iterator pointing to first element of the tree.

      \param source_tree
      The tree to which the new %iterator will point to.

      This constructor takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000609 Borrows the first entry or the empty end. */
    explicit iterator(CO_Tree& source_tree);

    /*! \brief
      Constructs an %iterator pointing to the i-th node.

      \param source_tree
      The tree to which the new %iterator will point to.

      \param i
      The index of the element in \p source_tree to which the new %iterator will
      point to.

      The i-th node must be a node with a value or end().

      This constructor takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000615 Borrows an occupied physical slot or the true end slot. */
    iterator(CO_Tree& source_tree, dimension_type i);

    /*! \brief
      The constructor from a tree_iterator.

      \param itr
      The tree_iterator that will be converted into an iterator.

      This is meant for use by CO_Tree only.
      This is not private to avoid the friend declaration.

      This constructor takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000615 Converts the live internal node position. */
    explicit iterator(const tree_iterator& itr);

    /*! \brief
      The copy constructor.

      \param itr
      The %iterator that will be copied.

      This constructor takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000606 Copies the complete borrowed mutable position. */
    iterator(const iterator& itr);

    /*! \brief
      Swaps itr with *this.

      \param itr
      The %iterator that will be swapped with *this.

      This method takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000606 Exchanges complete borrowed mutable positions. */
    void m_swap(iterator& itr) noexcept;

    /*! \brief
      Assigns \p itr to *this .

      \param itr
      The %iterator that will be assigned into *this.

      This method takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000606 Assigns the borrowed mutable position.

      \return
      A reference to \p *this after the update.
    */
    iterator& operator=(const iterator& itr) &;

    /*! \brief
      Assigns \p itr to *this .

      \param itr
      The %iterator that will be assigned into *this.

      This method takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000615 Assigns the live internal node position.

      \return
      A reference to \p *this after the update.
    */
    iterator& operator=(const tree_iterator& itr) &;

    /*! \brief
      Navigates to the next element in the tree.

      This method takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000608 Advances to the next stored key or end.

      \return
      A reference to the updated iterator.
    */
    iterator& operator++() &;

    /*! \brief
      Navigates to the previous element in the tree.

      This method takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000608 Moves to the preceding occupied entry.

      \return
      A reference to the updated iterator.
    */
    iterator& operator--() &;

    /*! \brief
      Navigates to the next element in the tree.

      This method takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000608 Advances while returning the preceding position.

      \return
      The iterator value before the update.
    */
    iterator operator++(int);

    /*! \brief
      Navigates to the previous element in the tree.

      This method takes \f$O(1)\f$ time.
    */
    /*!
      @satisfies PPL-SPEC-000608 Retreats while returning the preceding position.

      \return
      The iterator value before the update.
    */
    iterator operator--(int);

    /*! \brief
      Returns the current element.

      Constness of the cursor does not make its coefficient const.
      Use const_iterator for read-only access.

      @satisfies PPL-SPEC-000607 Borrows the occupied coefficient for direct value updates.

      \return
      The current element.
    */
    data_type& operator*() const;

    /*! \brief
      Returns the index of the element pointed to by \c *this.

      \return
      the index of the element pointed to by \c *this.
    */
    /*!
      @satisfies PPL-SPEC-000607 Reads the logical key at the occupied position. */
    dimension_type index() const;

    /*! \brief
      Compares \p *this with x .

      \param x
      The %iterator that will be compared with *this.
    */
    /*!
      @satisfies PPL-SPEC-000606 Compares compatible borrowed mutable positions.

      \return
      \c true if the operands compare equal; \c false otherwise.
    */
    bool operator==(const iterator& x) const;

    /*! \brief
      Compares \p *this with x .

      \param x
      The %iterator that will be compared with *this.
    */
    /*!
      @satisfies PPL-SPEC-000606 Negates compatible-position equality.

      \return
      \c true if the operands compare unequal; \c false otherwise.
    */
    bool operator!=(const iterator& x) const;

  private:
    //! Checks the internal invariants, in debug mode only.
    bool OK() const;

    //! A pointer to the corresponding element of the tree's indexes[] array.
    const dimension_type* current_index;

    //! A pointer to the corresponding element of the tree's data[] array.
    data_type* current_data;

#if PPL_CO_TREE_EXTRA_DEBUG
    //! A pointer to the corresponding tree, used for debug purposes only.
    CO_Tree* tree;
#endif

    friend const_iterator::const_iterator(const iterator&);
    friend const_iterator& const_iterator::operator=(const iterator&) &;
    friend dimension_type CO_Tree::dfs_index(iterator itr) const;
  };

  /*! \brief
    Constructs an empty tree.

    This constructor takes \f$O(1)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000602 Constructs the empty map and its cached ends. */
  CO_Tree();

  /*! \brief
    The copy constructor.

    \param y
    The tree that will be copied.

    This constructor takes \f$O(n)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000603 Copies the complete independently owned coefficient map. */
  CO_Tree(const CO_Tree& y);

  /*! \brief Transfers the complete storage and leaves y empty.

    Does not allocate or throw. Element iterators are invalidated; references
    to transferred elements follow their storage to the new owner.
    References to cached ends remain bound to their original owners and
    observe the refreshed end positions.
    @satisfies PPL-SPEC-000603
  */
  CO_Tree(CO_Tree&& y) noexcept;

  /*! \brief
    A constructor from a sequence of \p n elements.

    \param i
    An iterator that points to the first element of the sequence.

    \param n
    The number of elements in the [i, i_end) sequence.
    It must not exceed max_size().

    i must be an input iterator on a sequence of data_type elements,
    sorted by index.
    Objects of Iterator type must have an index() method that returns the
    index with which the element pointed to by the iterator must be inserted.

    This constructor takes \f$O(n)\f$ time, so it is more efficient than
    the construction of an empty tree followed by n insertions, that would
    take \f$O(n*\log^2 n)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000604 Consumes the counted increasing-key input and cleans incomplete construction. */
  template <typename Iterator>
  CO_Tree(Iterator i, dimension_type n);

  /*! \brief
    The assignment operator.

    \param y
    The tree that will be assigned to *this.

    This method takes \f$O(n)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000603 Replaces the target by a source-preserving copy or a reusable empty failure state. */
  CO_Tree& operator=(const CO_Tree& y) &;

  /*! \brief Exchanges storage with y without allocation or exceptions.

    The source receives the preceding target value and remains reusable.
    Self-move preserves the value and storage. Element iterators are
    invalidated; references to elements follow their exchanged storage.
    @satisfies PPL-SPEC-000603
  */
  CO_Tree& operator=(CO_Tree&& y) & noexcept;

  /*! \brief
    Removes all elements from the tree.

    This method takes \f$O(n)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000605 Releases entries and backing arrays and refreshes empty cached ends. */
  void clear();

  /*! \brief
    The destructor.

    This destructor takes \f$O(n)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000603 Releases the complete owned tree storage. */
  ~CO_Tree();

  /*! \brief
    Returns \p true if the tree has no elements.

    This method takes \f$O(1)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000602 Reports whether no entries are stored. */
  bool empty() const;

  /*! \brief
    Returns the number of elements stored in the tree.

    This method takes \f$O(1)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000602 Reports all stored entries including zero coefficients. */
  dimension_type size() const;

  /*! \brief
    Returns the size() of the largest possible CO_Tree.

    @satisfies PPL-SPEC-000602 Reports the supported count limit independently of key magnitude.
  */
  static dimension_type max_size();

  /*! \brief
    Dumps the tree to stdout, for debugging purposes.

    @satisfies PPL-SPEC-000614 Displays the current tree pairs and physical diagnostic layout.
  */
  void dump_tree() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    This method takes \f$O(n)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000613 Accounts for backing arrays, sentinels and live coefficient payloads. */
  dimension_type external_memory_in_bytes() const;

  /*! \brief
    Inserts an element in the tree.

    \returns
    An %iterator that points to the inserted pair.

    \param key
    The key that will be inserted into the tree, associated with the default
    data.

    If such a pair already exists, an %iterator pointing to that pair is
    returned.

    This operation invalidates existing iterators.

    This method takes \f$O(\log n)\f$ time if the element already exists, and
    \f$O(\log^2 n)\f$ amortized time otherwise.
  */
  /*!
    @satisfies PPL-SPEC-000616 Retains an existing coefficient or creates an explicit zero entry.
      @satisfies PPL-SPEC-000624 Preserves the prior map if replacement-array allocation fails.
  */
  iterator insert(dimension_type key) &;

  /*! @satisfies PPL-SPEC-000616 Requires a live lvalue owner for the borrowed result. */
  iterator insert(dimension_type key) && = delete;

  /*! \brief
    Inserts an element in the tree.

    \returns
    An %iterator that points to the inserted element.

    \param key
    The key that will be inserted into the tree..

    \param value
    The data that will be inserted into the tree.

    The stored coefficient value is independent of \p value: no reference to
    the argument is retained.  The argument may refer to a coefficient in
    this tree, provided the reference is valid on entry.  If a new element
    is added, old references to coefficients must not be used after the call.

    If an element with the specified key already exists, its associated data
    is set to \p value and an %iterator pointing to that pair is returned.

    This operation invalidates existing iterators.

    This method takes \f$O(\log n)\f$ time if the element already exists, and
    \f$O(\log^2 n)\f$ amortized time otherwise.amortized
  */
  /*!
    @satisfies PPL-SPEC-000617 Stores the coefficient argument value from entry, including a live borrowed donor.
      @satisfies PPL-SPEC-000624 Preserves the prior map if replacement-array allocation fails.
  */
  iterator insert(dimension_type key, data_type_const_reference value) &;

  /*! @satisfies PPL-SPEC-000617 Requires a live lvalue owner for the borrowed result. */
  iterator insert(dimension_type key, data_type_const_reference value) && = delete;

  /*! \brief
    Inserts an element in the tree.

    \return
    An %iterator that points to the inserted element.

    \param itr
    The %iterator used as hint

    \param key
    The key that will be inserted into the tree, associated with the default
    data.

    This will be faster if \p itr points near to the place where the new
    element will be inserted (or where is already stored).
    However, the value of \p itr does not affect the result of this
    method, as long it is a valid %iterator for this tree. \p itr may even be
    end().

    If an element with the specified key already exists, an %iterator pointing
    to that pair is returned.

    This operation invalidates existing iterators.

    This method takes \f$O(\log n)\f$ time if the element already exists, and
    \f$O(\log^2 n)\f$ amortized time otherwise.
  */
  /*!
    @satisfies PPL-SPEC-000618 Uses a live hint without changing default-insertion semantics.
      @satisfies PPL-SPEC-000624 Preserves the prior map if replacement-array allocation fails.
  */
  iterator insert(iterator itr, dimension_type key) &;

  /*! @satisfies PPL-SPEC-000618 Requires a live lvalue owner for the borrowed result. */
  iterator insert(iterator itr, dimension_type key) && = delete;

  /*! \brief
    Inserts an element in the tree.

    \return
    An iterator that points to the inserted element.

    \param itr
    The iterator used as hint

    \param key
    The key that will be inserted into the tree.

    \param value
    The data that will be inserted into the tree.

    The stored coefficient value is independent of \p value: no reference to
    the argument is retained.  The argument may refer to a coefficient in
    this tree, provided the reference is valid on entry.  If a new element
    is added, old references to coefficients must not be used after the call.

    This will be faster if \p itr points near to the place where the new
    element will be inserted (or where is already stored).
    However, the value of \p itr does not affect the result of this
    method, as long it is a valid iterator for this tree. \p itr may even be
    end().

    If an element with the specified key already exists, its associated data
    is set to \p value and an iterator pointing to that pair is returned.

    This operation invalidates existing iterators.

    This method takes \f$O(\log n)\f$ time if the element already exists,
    and \f$O(\log^2 n)\f$ amortized time otherwise.
  */
  /*!
    @satisfies PPL-SPEC-000618 Uses a live hint without changing explicit-value insertion semantics.
      @satisfies PPL-SPEC-000624 Preserves the prior map if replacement-array allocation fails.
  */
  iterator insert(iterator itr, dimension_type key,
                  data_type_const_reference value) &;

  /*! @satisfies PPL-SPEC-000618 Requires a live lvalue owner for the borrowed result. */
  iterator insert(iterator itr, dimension_type key,
                  data_type_const_reference value) && = delete;

  /*! \brief
    Erases the element with key \p key from the tree.

    This operation invalidates existing iterators.

    \return
    an iterator to the next element (or end() if there are no
             elements with key greater than \p key ).

    \param key
    The key of the element that will be erased from the tree.

    This method takes \f$O(\log n)\f$ time if the element already exists,
    and \f$O(\log^2 n)\f$ amortized time otherwise.
  */
  /*!
    @satisfies PPL-SPEC-000619 Removes a stored key and returns its strict remaining successor.
      @satisfies PPL-SPEC-000624 Preserves the prior map if replacement-array allocation fails.
  */
  iterator erase(dimension_type key) &;

  /*! @satisfies PPL-SPEC-000619 Requires a live lvalue owner for the borrowed result. */
  iterator erase(dimension_type key) && = delete;

  /*! \brief
    Erases the element pointed to by \p itr from the tree.

    This operation invalidates existing iterators.

    \return
    an iterator to the next element (or end() if there are no
             elements with key greater than \p key ).

    \param itr
    An iterator pointing to the element that will be erased from the tree.

    This method takes \f$O(\log n)\f$ time if the element already exists, and
    \f$O(\log^2 n)\f$ amortized time otherwise.
  */
  /*!
    @satisfies PPL-SPEC-000620 Removes the occupied entry and returns its strict remaining successor.
      @satisfies PPL-SPEC-000624 Preserves the prior map if replacement-array allocation fails.
  */
  iterator erase(iterator itr) &;

  /*! @satisfies PPL-SPEC-000620 Requires a live lvalue owner for the borrowed result. */
  iterator erase(iterator itr) && = delete;

  /*!
    \brief Removes the element with key \p key (if it exists) and decrements
           by 1 all elements' keys that were greater than \p key.

    \param key
    The key of the element that will be erased from the tree.

    This operation invalidates existing iterators.

    This method takes \f$O(k+\log^2 n)\f$ expected time, where k is the number
    of elements with keys greater than \p key.
  */
  /*!
    @satisfies PPL-SPEC-000621 Removes the selected coordinate and decrements every later stored key.
      @satisfies PPL-SPEC-000624 Preserves the prior map if replacement-array allocation fails.
  */
  void erase_element_and_shift_left(dimension_type key);
  /*! \brief
    Removes entries mapped to not_a_dimension() and renumbers survivors.

    index_map must cover every stored key. Its surviving images must be
    valid, strictly increasing keys. Values, including stored zeroes, are
    preserved. Iterators and coefficient references must be reacquired.
    An allocation failure during erasure leaves a valid, possibly partially
    erased map with its original keys; reindexing itself cannot throw.

    @satisfies PPL-SPEC-000621
  */
  void erase_and_reindex(const std::vector<dimension_type>& index_map);

  /*! \brief
    Adds \p n to all keys greater than or equal to \p key.

    \param key
    The key of the first element whose key will be increased.

    \param n
    Specifies how much the keys will be increased.

    This method takes \f$O(k+\log n)\f$ expected time, where k is the number
    of elements with keys greater than or equal to \p key.
  */
  /*!
    @satisfies PPL-SPEC-000622 Adds the coordinate offset to the selected suffix while retaining live positions.
  */
  void increase_keys_from(dimension_type key, dimension_type n);

  /*! \brief
    Sets to \p i the key of *itr.

    Assumes that i<=itr.index() and that there are no elements with keys in
    [i,itr.index()).

    All existing iterators remain valid.

    This method takes \f$O(1)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000623 Replaces one key within its empty left gap while retaining all live positions.
  */
  void fast_shift(dimension_type i, iterator itr);

  /*! \brief
    Swaps x with *this.

    \param x
    The tree that will be swapped with *this.

    This operation invalidates existing iterators.

    This method takes \f$O(1)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000605 Exchanges complete owners while refreshing each cached end. */
  void m_swap(CO_Tree& x) noexcept;

  /*! \brief
    Returns an iterator that points at the first element.

    This method takes \f$O(1)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000609 Returns the first mutable entry or empty end. */
  iterator begin() &;

  /*! @satisfies PPL-SPEC-000609 Requires a live lvalue owner for the borrowed result. */
  iterator begin() && = delete;

  /*! \brief
    Returns an iterator that points after the last element.

    This method always returns a reference to the same internal %iterator,
    that is updated at each operation that modifies the structure.
    Client code can keep a const reference to that %iterator instead of
    keep updating a local %iterator.

    This method takes \f$O(1)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000609 Returns the owner-stable mutable cached end object. */
  const iterator& end() &;

  /*! \brief
    Equivalent to cbegin().

    @satisfies PPL-SPEC-000609 Returns the first const entry or empty end.
  */
  const_iterator begin() const &;

  /*! @satisfies PPL-SPEC-000609 Requires a live lvalue owner for the borrowed result. */
  const_iterator begin() const && = delete;

  /*! \brief
    Equivalent to cend().

    @satisfies PPL-SPEC-000609 Returns the owner-stable const cached end object.
  */
  const const_iterator& end() const &;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-000609 */
  const const_iterator& end() const && = delete;

  /*! \brief
    Returns a const_iterator that points at the first element.

    This method takes \f$O(1)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000609 Returns the first const entry or empty end. */
  const_iterator cbegin() const &;

  /*! @satisfies PPL-SPEC-000609 Requires a live lvalue owner for the borrowed result. */
  const_iterator cbegin() const && = delete;

  /*! \brief
    Returns a const_iterator that points after the last element.

    This method always returns a reference to the same internal %iterator,
    that is updated at each operation that modifies the structure.
    Client code can keep a const reference to that %iterator instead of
    keep updating a local %iterator.

    This method takes \f$O(1)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000609 Returns the same owner-stable const cached end object. */
  const const_iterator& cend() const &;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-000609 */
  const const_iterator& cend() const && = delete;

  /*! \brief
    Searches an element with key \p key using bisection.

    \param key
    The key that will be searched for.

    If the element is found, an %iterator pointing to that element is
    returned; otherwise, the returned %iterator refers to the immediately
    preceding or succeeding value.
    If the tree is empty, end() is returned.

    This method takes \f$O(\log n)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000610 Returns an exact key or an adjacent mutable candidate. */
  iterator bisect(dimension_type key) &;

  /*! @satisfies PPL-SPEC-000610 Requires a live lvalue owner for the borrowed result. */
  iterator bisect(dimension_type key) && = delete;

  /*! \brief
    Searches an element with key \p key using bisection.

    \param key
    The key that will be searched for.

    If the element is found, an %iterator pointing to that element is
    returned; otherwise, the returned %iterator refers to the immediately
    preceding or succeeding value.
    If the tree is empty, end() is returned.

    This method takes \f$O(\log n)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000610 Returns an exact key or an adjacent const candidate. */
  const_iterator bisect(dimension_type key) const &;

  /*! @satisfies PPL-SPEC-000610 Requires a live lvalue owner for the borrowed result. */
  const_iterator bisect(dimension_type key) const && = delete;

  /*! \brief
    Searches an element with key \p key in [first, last] using bisection.

    \return
    If the specified key is found, an %iterator pointing to that element is
    returned; otherwise, the returned %iterator refers to the immediately
    preceding or succeeding value.
    If the tree is empty, end() is returned.

    This method takes \f$O(\log(last - first + 1))\f$ time.

    \param first
    An %iterator pointing to the first element in the range.
    It must not be end().

    \param last
    An %iterator pointing to the last element in the range.
    Note that this is included in the search.
    It must not be end().

    \param key
    The key that will be searched for.
  */
  /*!
    @satisfies PPL-SPEC-000611 Searches the nonempty inclusive occupied-entry window. */
  iterator bisect_in(iterator first, iterator last, dimension_type key) &;

  /*! @satisfies PPL-SPEC-000611 Requires a live lvalue owner for the borrowed result. */
  iterator bisect_in(iterator first, iterator last, dimension_type key) && = delete;

  /*! \brief
    Searches an element with key \p key in [first, last] using bisection.

    \return
    If the specified key is found, an %iterator pointing to that element is
    returned; otherwise, the returned %iterator refers to the immediately
    preceding or succeeding value.
    If the tree is empty, end() is returned.

    This method takes \f$O(\log(last - first + 1))\f$ time.

    \param first
    An %iterator pointing to the first element in the range.
    It must not be end().

    \param last
    An %iterator pointing to the last element in the range.
    Note that this is included in the search.
    It must not be end().

    \param key
    The key that will be searched for.
  */
  /*!
    @satisfies PPL-SPEC-000611 Searches the nonempty inclusive const-entry window. */
  const_iterator bisect_in(const_iterator first, const_iterator last,
                           dimension_type key) const &;

  /*! @satisfies PPL-SPEC-000611 Requires a live lvalue owner for the borrowed result. */
  const_iterator bisect_in(const_iterator first, const_iterator last,
                           dimension_type key) const && = delete;

  /*! \brief
    Searches an element with key \p key near \p hint.

    \param hint
    An %iterator used as a hint.

    \param key
    The key that will be searched for.

    If the element is found, the returned %iterator points to that element;
    otherwise, it points to the immediately preceding or succeeding value.
    If the tree is empty, end() is returned.

    The value of \p itr does not affect the result of this method, as long it
    is a valid %iterator for this tree. \p itr may even be end().

    This method takes \f$O(\log n)\f$ time. If the distance between the
    returned position and \p hint is \f$O(1)\f$ it takes \f$O(1)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000612 Uses any live hint while retaining the whole-tree candidate guarantee. */
  iterator bisect_near(iterator hint, dimension_type key) &;

  /*! @satisfies PPL-SPEC-000612 Requires a live lvalue owner for the borrowed result. */
  iterator bisect_near(iterator hint, dimension_type key) && = delete;

  /*! \brief
    Searches an element with key \p key near \p hint.

    \param hint
    An %iterator used as a hint.

    \param key
    The key that will be searched for.

    If the element is found, the returned %iterator points to that element;
    otherwise, it points to the immediately preceding or succeeding value.
    If the tree is empty, end() is returned.

    The value of \p itr does not affect the result of this method, as long it
    is a valid %iterator for this tree. \p itr may even be end().

    This method takes \f$O(\log n)\f$ time. If the distance between the
    returned position and \p hint is \f$O(1)\f$ it takes \f$O(1)\f$ time.
  */
  /*!
    @satisfies PPL-SPEC-000612 Uses any live const hint while retaining the whole-tree candidate guarantee. */
  const_iterator bisect_near(const_iterator hint, dimension_type key) const &;

  /*! @satisfies PPL-SPEC-000612 Requires a live lvalue owner for the borrowed result. */
  const_iterator bisect_near(const_iterator hint, dimension_type key) const && = delete;

private:

  //! Smallest allocated tree: one root and its two child slots.
  static constexpr dimension_type minimum_capacity = 3;

  //! Percentage denominator used by the density thresholds.
  static constexpr dimension_type percentage_scale = 100;

  /*!
    \brief Actions used by the explicit subtree-traversal stack.

    @satisfies PPL-SPEC-000604
  */
  enum class Traversal_Operation : signed char {
    //! Move to the parent and discard this frame.
    PARENT,
    //! Move left, then process the pending subtree.
    LEFT_CHILD,
    //! Move right, then process the pending subtree.
    RIGHT_CHILD,
    //! Process the subtree at the current node.
    VISIT
  };

  //! A descent appends right-subtree, root, parent and left-subtree frames.
  static constexpr dimension_type new_frames_per_descent = 4;

  //! The left-subtree frame follows the other three appended frames.
  static constexpr dimension_type left_subtree_frame_offset
    = new_frames_per_descent - 1;

  //! At most four pending frames are retained for each level.
  static constexpr dimension_type maximum_pending_frames_per_level = 4;

  /*! \brief
    Searches an element with key \p key in [first, last] using bisection.

    \return
    If the element is found, the index of that element is returned; otherwise,
    the returned index refers to the immediately preceding or succeeding
    value.

    This method takes \f$O(\log n)\f$ time.

    \param first
    The index of the first element in the range.
    It must be the index of an element with a value.

    \param last
    The index of the last element in the range.
    It must be the index of an element with a value.
    Note that this is included in the search.

    \param key
    The key that will be searched for.
  */
  dimension_type bisect_in(dimension_type first, dimension_type last,
                           dimension_type key) const &;

  /*! @satisfies PPL-SPEC-000611 Requires a live lvalue owner for the borrowed result. */
  dimension_type bisect_in(dimension_type first, dimension_type last,
                           dimension_type key) const && = delete;

  /*! \brief
    Searches an element with key \p key near \p hint.

    \return
    If the element is found, the index of that element is returned; otherwise,
    the returned index refers to the immediately preceding or succeeding
    value.

    This uses a binary progression and then a bisection, so this method is
    \f$O(\log n)\f$, and it is \f$O(1)\f$ if the distance between the returned
    position and \p hint is \f$O(1)\f$.

    This method takes \f$O(\log n)\f$ time. If the distance between the
    returned position and \p hint is \f$O(1)\f$ it takes \f$O(1)\f$ time.

    \param hint
    An index used as a hint.
    It must be the index of an element with a value.

    \param key
    The key that will be searched for.
    @satisfies PPL-SPEC-000612
  */
  dimension_type bisect_near(dimension_type hint, dimension_type key) const &;

  /*! @satisfies PPL-SPEC-000612 Requires a live lvalue owner for the borrowed result. */
  dimension_type bisect_near(dimension_type hint, dimension_type key) const && = delete;

  /*! \brief
    Inserts an element in the tree.

    If there is already an element with key \p key in the tree, its
    associated data is set to \p value.

    This operation invalidates existing iterators.

    \return
    An %iterator that points to the inserted element.

    \param key
    The key that will be inserted into the tree.

    \param value
    The data that will be associated with \p key.

    \param itr
    It must point to the element in the tree with key \p key or, if no such
    element exists, it must point to the node that would be his parent.

    This method takes \f$O(1)\f$ time if the element already exists, and
    \f$O(\log^2 n)\f$ amortized time otherwise.
  */
  tree_iterator insert_precise(dimension_type key,
                               data_type_const_reference value,
                               tree_iterator itr);

  /*! \brief
    Inserts a new key after the caller has stabilized its coefficient value.

    The tree must be nonempty, key must be valid and absent, and itr must
    be its prospective parent. value must not borrow the tree's coefficient
    storage: growth or redistribution may relocate it. Grow backing arrays
    if global density requires it, then use an empty child or rebalance
    the affected subtree. Return the newly occupied node.
  */
  tree_iterator insert_precise_aux(dimension_type key,
                                   data_type_const_reference value,
                                   tree_iterator itr);

  /*! \brief
    Inserts an element in the tree.

    \param key
    The key that will be inserted into the tree.

    \param value
    The data that will be associated with \p key.

    The tree must be empty.

    This operation invalidates existing iterators.

    This method takes \f$O(1)\f$ time.
  @satisfies PPL-SPEC-000617
  */
  void insert_in_empty_tree(dimension_type key,
                            data_type_const_reference value);

  /*! \brief
    Erases from the tree the element pointed to by \p itr .

    This operation invalidates existing iterators.

    \returns
    An %iterator to the next element (or end() if there are no elements with
    key greater than \p key ).

    \param itr
    An %iterator pointing to the element that will be erased.

    This method takes \f$O(\log^2 n)\f$ amortized time.
    @satisfies PPL-SPEC-000620
  */
  iterator erase(tree_iterator itr) &;

  /*! @satisfies PPL-SPEC-000620 Requires a live lvalue owner for the borrowed result. */
  iterator erase(tree_iterator itr) && = delete;

  /*! \brief
    Initializes a tree with reserved size at least \p n .

    \param n
    A lower bound on the tree's desired reserved size.

    This method takes \f$O(n)\f$ time.
  */
  void init(dimension_type n);

  /*! \brief
    Deallocates the tree's dynamic arrays.

    After this call, the tree fields are uninitialized, so init() must be
    called again before using the tree.

    This method takes \f$O(n)\f$ time.
  */
  void destroy();

  /*! \brief Checks allocation, shape, reachability, key order and cached ends.

    This check deliberately omits density thresholds so it also admits the
    temporary layouts used while rebuilding the tree. It does not inspect
    every coefficient's numerical validity.
  */
  bool structure_OK() const;

  /*! \brief Checks the tree structure, live-entry count and global density.

    The minimum-size three-slot layout admits its stated density exception.
    This does not establish every coefficient's numerical validity.
  */
  bool OK() const;

  /*! \brief
    Returns the floor of the base-2 logarithm of \p n .

    \param n
    It must be greater than zero.

    This method takes \f$O(\log n)\f$ time.
  */
  static unsigned integer_log2(dimension_type n);

  /*! \brief Tests whether numer/denom is strictly less than ratio/100.

    Cross multiplication must be representable: numer and denom must not
    exceed unused_index/100, denom must be positive, and ratio <= 100.

    \param numer
    Numerator of the tested fraction.

    \param denom
    Positive denominator of the tested fraction.

    \param ratio
    Percentage threshold, between zero and 100 inclusive.
  @satisfies PPL-SPEC-000601
  */
  static bool is_less_than_ratio(dimension_type numer, dimension_type denom,
                                 dimension_type ratio);

  /*! \brief Tests whether numer/denom is strictly greater than ratio/100.

    Cross multiplication must be representable: numer and denom must not
    exceed unused_index/100, denom must be positive, and ratio <= 100.

    \param numer
    Numerator of the tested fraction.

    \param denom
    Positive denominator of the tested fraction.

    \param ratio
    Percentage threshold, between zero and 100 inclusive.
  @satisfies PPL-SPEC-000601
  */
  static bool is_greater_than_ratio(dimension_type numer, dimension_type denom,
                                    dimension_type ratio);

  /*! \brief
    Dumps the subtree rooted at \p itr to stdout, for debugging purposes.

    \param itr
    A tree_iterator pointing to the root of the desired subtree.
  */
  static void dump_subtree(const_tree_iterator itr);

  /*! \brief
    Increases the tree's reserved size.

    This is called when the density is about to exceed the maximum density
    (specified by max_density_percent).

    This method takes \f$O(n)\f$ time.
  */
  void rebuild_bigger_tree();

  /*! \brief
    Decreases the tree's reserved size.

    This is called when the density is about to become less than the minimum
    allowed density (specified by min_density_percent).

    \p reserved_size must be greater than 3 (otherwise the tree can just be
    cleared).

    This method takes \f$O(n)\f$ time.
  @satisfies PPL-SPEC-000601
    @satisfies PPL-SPEC-000613
  */
  void rebuild_smaller_tree();

  /*! \brief
    Re-initializes the cached iterators.

    This method must be called when the indexes[] and data[] vector are
    reallocated.

    This method takes \f$O(1)\f$ time.
  @satisfies PPL-SPEC-000609
  */
  void refresh_cached_iterators();

  /*! \brief
    Rebalances the tree.

    For insertions, it adds the pair (key, value) in the process.

    This operation invalidates existing iterators that point to nodes in the
    rebalanced subtree.

    \return
    an %iterator pointing to the root of the subtree that was
             rebalanced.

    \param itr
    It points to the node where the new element has to be inserted or where an
    element has just been deleted.

    \param key
    The index that will be inserted in the tree (for insertions only).

    \param value
    The value that will be inserted in the tree (for insertions only).

    This method takes \f$O(\log^2 n)\f$ amortized time.
  */
  tree_iterator rebalance(tree_iterator itr, dimension_type key,
                          data_type_const_reference value);

  /*! \brief
    Moves all elements of a subtree to the rightmost end.

    \returns
    The index of the rightmost unused node in the subtree after the process.

    \param last_in_subtree
    It is the index of the last element in the subtree.

    \param subtree_size
    It is the number of valid elements in the subtree.
    It must be greater than zero.

    \param key
    The key that may be added to the tree if add_element is \c true.

    \param value
    The value that may be added to the tree if add_element is \c true.

    \param add_element
    If it is true, it tries to add an element with key \p key and value
    \p value in the process (but it may not).

    This method takes \f$O(k)\f$ time, where k is \p subtree_size.
  */
  dimension_type compact_elements_in_the_rightmost_end(
    dimension_type last_in_subtree, dimension_type subtree_size,
    dimension_type key, data_type_const_reference value,
    bool add_element);

  /*! \brief
    Redistributes the elements in the subtree rooted at \p root_index.

    The subtree's elements must be compacted to the rightmost end.

    \param root_index
    The index of the subtree's root node.

    \param subtree_size
    It is the number of used elements in the subtree.
    It must be greater than zero.

    \param last_used
    It points to the leftmost element with a value in the subtree.

    \param add_element
    If it is true, this method adds an element with the specified key and
    value in the process.

    \param key
    The key that will be added to the tree if \p add_element is \c true.

    \param value
    The data that will be added to the tree if \p add_element is \c true.

    This method takes \f$O(k)\f$ time, where k is \p subtree_size.
  */
  void redistribute_elements_in_subtree(dimension_type root_index,
                                        dimension_type subtree_size,
                                        dimension_type last_used,
                                        dimension_type key,
                                        data_type_const_reference value,
                                        bool add_element);

  /*! \brief
    Moves all data in the tree \p tree into *this.

    \param tree
    The tree from which the element will be moved into *this.

    *this must be empty and big enough to contain all of tree's data without
    exceeding max_density.

    This method takes \f$O(n)\f$ time.
  */
  void move_data_from(CO_Tree& tree);

  /*! \brief
    Copies all data in the tree \p tree into *this.

    \param tree
    The tree from which the element will be copied into *this.

    *this must be empty and must have the same reserved size of \p tree.
    this->OK() may return false before this method is called, but
    this->structure_OK() must return true.

    This method takes \f$O(n)\f$ time.
  */
  void copy_data_from(const CO_Tree& tree);

  /*! \brief
    Counts the number of used elements in the subtree rooted at itr.

    \param itr
    An %iterator pointing to the root of the desired subtree.

    This method takes \f$O(k)\f$ time, where k is the number of elements in
    the subtree.
  */
  static dimension_type count_used_in_subtree(const_tree_iterator itr);

  /*! \brief
    Relocates the coefficient at \p from into the storage at \p to.

    \param from
    It must point to a valid, unconsumed coefficient.

    \param to
    It must point to suitably aligned storage for a coefficient, distinct
    from \p from. The destination must be unconstructed or previously
    consumed storage.

    The destination takes ownership of the source value without copying
    GMP limbs. The source is consumed: it must not be accessed or destroyed.
    Its storage may only be reused by constructing another coefficient in
    it, or released without invoking its destructor.

    This method takes \f$O(1)\f$ time and does not allocate or throw.
  @satisfies PPL-SPEC-001640
  */
  static void move_data_element(data_type* to, data_type* from) noexcept;

  /*! \brief
    The maximum density of used nodes.

    This must be greater than or equal to 50 and lower than 100.
  */
  static constexpr dimension_type max_density_percent = 91;

  /*! \brief
    The minimum density of used nodes.

    Must be strictly lower than the half of max_density_percent.
  */
  static constexpr dimension_type min_density_percent = 38;

  /*! \brief
    The minimum density at the leaves' depth.

    Must be greater than zero and strictly lower than min_density_percent.

    Increasing the value is safe but leads to time inefficiencies
    (measured against ppl_lpsol on 24 August 2010), because it forces trees to
    be more balanced, increasing the cost of rebalancing.
  */
  static constexpr dimension_type min_leaf_density_percent = 1;

  /*! \brief
    An index used as a marker for unused nodes in the tree.

    This must not be used as a key.
  */
  static constexpr dimension_type unused_index = C_Integer<dimension_type>::max;

  /*! \brief
    The %iterator returned by end().

    It is updated when needed, to keep it valid.
  */
  iterator cached_end;

  /*! \brief
    The %iterator returned by the const version of end().

    It is updated when needed, to keep it valid.
  */
  const_iterator cached_const_end;

  //! The depth of the leaves in the complete tree.
  height_t max_depth;

  /*! \brief
    The vector that contains the keys in the tree.

    If an element of this vector is \p unused_index , it means that that
    element and the corresponding element of data[] are not used.

    Its size is reserved_size + 2, because the first and the last elements
    are used as markers for iterators.
  */
  dimension_type* indexes;

  //! The allocator used to allocate/deallocate data.
  std::allocator<data_type> data_allocator;

  /*! \brief
    The vector that contains the data of the keys in the tree.

    If index[i] is \p unused_index, data[i] is unused.
    Otherwise, data[i] contains the data associated to the indexes[i] key.

    Its size is reserved_size + 1, because the first element is not used (to
    allow using the same index in both indexes[] and data[] instead of
    adding 1 to access data[]).
  */
  data_type* data;

  /*! \brief
    The number of nodes in the complete tree.

    It is one less than a power of 2.
    If this is 0, data and indexes are set to nullptr.
  */
  dimension_type reserved_size;

  //! The number of values stored in the tree.
  dimension_type size_;
};

/*! @satisfies PPL-SPEC-001629 */
template <bool Const>
class CO_Tree::basic_tree_iterator {

public:
  using tree_type = std::conditional_t<Const, const CO_Tree, CO_Tree>;


  /*!
    \brief Constructs a basic_tree_iterator pointing at the root node of the
           specified tree

    \param source_tree
    The tree to which the new %iterator will point to.
    It must not be empty.
  */
  explicit basic_tree_iterator(tree_type& source_tree);
  /*! @satisfies PPL-SPEC-001629 Rejects a temporary backing owner. */
  basic_tree_iterator(const CO_Tree&&) = delete;

  /*! \brief
    Constructs a basic_tree_iterator pointing at the specified node of the
    tree.

    \param source_tree
    The tree to which the new %iterator will point to.
    It must not be empty.

    \param node_index
    The index of the element in \p source_tree to which the new %iterator will point
    to.
  */
  basic_tree_iterator(tree_type& source_tree, dimension_type node_index);
  /*! @satisfies PPL-SPEC-001629 Rejects a temporary backing owner. */
  basic_tree_iterator(const CO_Tree&&, dimension_type) = delete;

  //! Converts a writable position into a read-only position.
  /* @satisfies PPL-SPEC-000615 */
  template <bool Other>
    requires (Const && !Other)
  explicit basic_tree_iterator(const basic_tree_iterator<Other>& itr);

  //! Copy constructor.
  basic_tree_iterator(const basic_tree_iterator& itr);

  /*! \brief
    Constructs a basic_tree_iterator from an iterator.

    \param itr
    The iterator that will be converted into a basic_tree_iterator.
    It must not be end().

    \param source_tree
    The tree to which the new %iterator will point to.
    It must not be empty.
  */
  basic_tree_iterator(const iterator& itr, tree_type& source_tree);
  /*! @satisfies PPL-SPEC-001629 Rejects a temporary backing owner. */
  basic_tree_iterator(const iterator&, const CO_Tree&&) = delete;

  /*! \brief
    The assignment operator.

    \param itr
    The %iterator that will be assigned into *this.
  */
  basic_tree_iterator& operator=(const basic_tree_iterator& itr) &;

  /*! \brief
    The assignment operator from an iterator.

    \param itr
    The iterator that will be assigned into *this.
  */
  basic_tree_iterator& operator=(const iterator& itr) &;

  /*! \brief
    Compares *this with \p itr.

    \param itr
    The %iterator that will compared with *this.
  */
  bool operator==(const basic_tree_iterator& itr) const;

  /*! \brief
    Compares *this with \p itr.

    \param itr
    The %iterator that will compared with *this.
  */
  bool operator!=(const basic_tree_iterator& itr) const;

  /*! \brief
    Makes the %iterator point to the root of \p tree.

    The values of all fields (beside tree) are overwritten.

    This method takes \f$O(1)\f$ time.
  */
  void get_root();

  /*! \brief
    Makes the %iterator point to the left child of the current node.

    This method takes \f$O(1)\f$ time.
  */
  void get_left_child();

  /*! \brief
    Makes the %iterator point to the right child of the current node.

    This method takes \f$O(1)\f$ time.
  */
  void get_right_child();

  /*! \brief
    Makes the %iterator point to the parent of the current node.

    This method takes \f$O(1)\f$ time.
  */
  void get_parent();

  /*!
    \brief Searches for an element with key \p key in the subtree rooted at
           \p *this.

    \param key
    The searched for key.

    After this method, *this points to the found node (if it exists) or to
    the node that would be his parent (otherwise).

    This method takes \f$O(\log n)\f$ time.
  */
  void go_down_searching_key(dimension_type key);

  /*! \brief
    Selects the occupied minimum-key node of the current complete subtree.

    The current node must be occupied. Scan inward from the subtree's
    physical left boundary until an occupied slot is found, then restore
    the offset from that slot's least significant set bit. No map entry
    changes, and the selected node can be the starting node itself.
  */
  void follow_left_children_with_value();

  /*! \brief
    Selects the occupied maximum-key node of the current complete subtree.

    The current node must be occupied. Scan inward from the subtree's
    physical right boundary until an occupied slot is found, then restore
    the offset from that slot's least significant set bit. No map entry
    changes, and the selected node can be the starting node itself.
  */
  void follow_right_children_with_value();

  /*! \brief
    Returns true if the pointed node is the root node.

    This method takes \f$O(1)\f$ time.
  */
  bool is_root() const;

  /*! \brief
    Returns true if the pointed node has a parent and is its right child.

    This method takes \f$O(1)\f$ time.
  */
  bool is_right_child() const;

  /*! \brief
    Returns true if the pointed node is a leaf of the complete tree.

    This method takes \f$O(1)\f$ time.
  */
  bool is_leaf() const;

  //! Returns the key and value of the current node.
  data_type& operator*() requires (!Const);

  //! Returns the key and value of the current node.
  Coefficient_traits::const_reference operator*() const;

  /*! \brief
    Returns a reference to the index of the element pointed to by \c *this.

    \return
    a reference to the index of the element pointed to by \c *this.
  */
  dimension_type& index() requires (!Const);

  /*! \brief
    Returns the index of the element pointed to by \c *this.

    \return
    the index of the element pointed to by \c *this.
  */
  dimension_type index() const;

  /*! \brief
    Returns the index of the node pointed to by \c *this.

    \return
    the key of the node pointed to by \c *this, or unused_index if
    the current node does not contain a valid element.
  @satisfies PPL-SPEC-000607
  */
  dimension_type key() const;

  //! The tree containing the element pointed to by this %iterator.
  tree_type& tree;

  /*!
    \brief Returns the index of the current node in the DFS layout of the
           complete tree.
  */
  dimension_type dfs_index() const;

  /*!
    \brief Returns 2^h, with h the height of the current node in the tree,
           counting from 0.

    Thus leaves have offset 1.
    This is faster than depth(), so it is useful to compare node depths.

    This method takes \f$O(1)\f$ time.
  */
  dimension_type get_offset() const;

  /*! \brief
    Returns the depth of the current node in the complete tree.

    This method takes \f$O(\log n)\f$ time.
  */
  height_t depth() const;

private:
  template <bool>
  friend class basic_tree_iterator;

  //! Checks the internal invariant.
  bool OK() const;

  //! The index of the current node in the DFS layout of the complete tree.
  dimension_type i;

  /*!
    \brief This is 2^h, with h the height of the current node in the tree,
           counting from 0.

    Thus leaves have offset 1.
    This is equal to (i & -i), and is only stored to increase performance.
  */
  dimension_type offset;
};

extern template bool CO_Tree::basic_tree_iterator<false>::OK() const;
extern template bool CO_Tree::basic_tree_iterator<true>::OK() const;
extern template void CO_Tree::basic_tree_iterator<false>::go_down_searching_key(dimension_type key);
extern template void CO_Tree::basic_tree_iterator<true>::go_down_searching_key(dimension_type key);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Swaps \p x with \p y.

  \relates CO_Tree
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000605 Exchanges complete coefficient-map owners. */
void swap(CO_Tree& x, CO_Tree& y) noexcept;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Swaps \p x with \p y.

  \relates CO_Tree::const_iterator
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000606 Exchanges complete borrowed const positions. */
void swap(CO_Tree::const_iterator& x, CO_Tree::const_iterator& y) noexcept;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Swaps \p x with \p y.

  \relates CO_Tree::iterator
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000606 Exchanges complete borrowed mutable positions. */
void swap(CO_Tree::iterator& x, CO_Tree::iterator& y) noexcept;

} // namespace Parma_Polyhedra_Library

#include "CO_Tree_inlines.hh"
#include "CO_Tree_templates.hh"

#endif // !defined(PPL_CO_TREE_DEFS_HH)
