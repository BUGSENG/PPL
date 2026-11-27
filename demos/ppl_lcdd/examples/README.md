# Polyhedron input examples

Most examples were imported from
[cddlib 0.93c](https://people.inf.ethz.ch/~fukudak/cdd_home/Cddtarfiles_pub/)
by Komei Fukuda and
[lrslib 4.2](https://cgm.cs.mcgill.ca/~avis/C/lrslib/archive/)
by David Avis and contributors, as recorded in the source history. The
upstream packages carry the GNU General Public License, version 2 or
later. The imported examples are kept under the upstream terms. See
`COPYING.GPL-2` and the original attributions in the examples.

The adaptations remove commands outside `ppl_lcdd`'s input format, revise
comments, and replace some floating-point coefficients with integers or
rationals. These variants usually add `_m` before the extension. The
`dcube*.ext` dual hypercubes were added by PPL.

The inputs `1d.ine` and `1da.ine` were recorded in the lrslib import.
Their copies in the available upstream archives could not be confirmed.
Release archives omit these two inputs. A Git checkout with the inputs
present still checks both.
