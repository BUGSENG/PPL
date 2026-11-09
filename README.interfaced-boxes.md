Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

See below for the copying conditions.

# Interval domains offered by the bindings

The common interface registry selects the following `Box<Interval<...>>`
instantiations. A configured C, Java, OCaml or Prolog interface exports the
selected subset through its generated interface. Availability of the compiler
format and the requested instantiations must both be checked; a row in this
table does not mean that every package installs every alias.

| Box alias | Endpoint storage | Open endpoints | Unbounded-endpoint encoding |
| --- | --- | --- | --- |
| `Rational_Box` | canonical GMP rationals (`mpq_class`) | Yes | Interval metadata |
| `Z_Box` | GMP integers (`mpz_class`) | No | Interval metadata |
| `Int8_Box`, `Int16_Box`, `Int32_Box`, `Int64_Box` | signed native integers of the stated width | No | Interval metadata |
| `Uint8_Box`, `Uint16_Box`, `Uint32_Box`, `Uint64_Box` | unsigned native integers of the stated width | No | Interval metadata |
| `Float_Box` | `float` | Yes | Native infinity |
| `Double_Box` | `double` | Yes | Native infinity |
| `Long_Double_Box` | `long double` | Yes | Native infinity |

The aliases and their policies are in `interfaces/interfaced_boxes.hh`;
`Rational_Box` uses the core rational interval preset. The common registry is
`interfaces/ppl_interface_generator_common_dat.m4`. Floating aliases are
eligible only when configure admits their respective `PPL_SUPPORTED_*` format.
`--disable-fpmath` omits them. There is currently no interfaced native `int128`
box alias. The library's optional 128-bit integer facilities are separate.

All these intervals describe sets of **real numbers**. Integer endpoint storage
does not turn a box into a domain of machine integers, nor introduce wrapping
arithmetic. For example, outward conversion of a nonintegral rational must
enclose that rational. Unsigned boundaries must also enclose negative inputs,
using the interval's unbounded-endpoint representation where necessary.

The aliases store raw endpoint values, rather than `Checked_Number` objects.
For the result-returning numerical functions, a raw destination of type `B`
selects `Check_Overflow_Policy<B>` and a raw source of type `S` selects
`Checked_Number_Transparent_Policy<S>`. An explicitly checked operand retains
its own policy. The interval boundary layer interprets the returned result and
rounding relation. This is distinct from automatic result handling by an
explicit `Checked_Number` and from the configured global `Coefficient` type.

The three binding policies cache emptiness and singleton status, permit empty
intervals, exclude infinity as an element and do not cache normalization.
Their `check_empty_result` and `check_inexact` policy flags are false. These
flags do not authorize inward rounding or silently wrapping interval bounds.
The interval operations use their directed arithmetic and special-boundary
protocol. Do not inspect the inactive numerical payload of an endpoint encoded
as special by metadata.

Floating bounds require a supported format, initialized numerical facilities
and the PPL rounding environment. Rational and GMP integer endpoints can grow
as needed; native endpoints have bounded range and may lose precision or
become unbounded. Checked-number and result-relation policies used internally
must not be confused with the project's separately configured global
`Coefficient` type. Changing `--enable-coefficients` does not change the
endpoint type of an alias in this table.

The generator distinguishes `Rational_Box` from its uncertified box group.
In particular, the other aliases do not acquire certified powerset widening
support merely by being selected as a box instantiation. Consult each
operation's admitted coefficient and precision conditions before selecting an
alias for an application.

`tests/interfacedboxpolicies1.cc` checks every admitted alias with exact rational
inputs, including fractions, signed/unsigned range crossings and magnitudes
through 2^130. It checks enclosure, intersection with a distinct equal box and
join with an empty box, empty/zero-dimensional cases and rejected dimension
mismatches. Its oracle converts finite active endpoints to exact
GMP rationals. The test also checks endpoint-policy selection. Run it in each
supported coefficient configuration and in the restricted numerical profiles
described in `README.configure.md`.

---

Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This document describes the Parma Polyhedra Library (PPL).

Permission is granted to copy, distribute and/or modify this document
under the terms of the GNU Free Documentation License, Version 1.2
or any later version published by the Free Software Foundation;
with no Invariant Sections, no Front-Cover Texts, and no Back-Cover Texts.
The license is included, in various formats, in the `doc` subdirectory
of each distribution of the PPL in files named `fdl.*`.

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.  The license is included, in various
formats, in the `doc` subdirectory of each distribution of the PPL in
files named `agpl.*`.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
License for more details.

If you have not received a copy of one or both the above mentioned
licenses along with the PPL, write to the Free Software Foundation,
Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02111-1307, USA.

For the most up-to-date information see the Parma Polyhedra Library
site: <https://bugseng.com/ppl>.
