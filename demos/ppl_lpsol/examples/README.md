# Sample models and legacy benchmarks

`ex1.mps` and `unboundedmin.mps` are PPL examples. `sample.mps` and
`mip.mps` reproduce the models in sections 1.3.1 (Brief example) and B.11
(Integer variables) of Andrew Makhorin's
[GLPK Reference Manual](https://www.gnu.org/software/glpk/).
Copyright (C) 2000-2020 Free Software Foundation, Inc. The GLPK manual
grants copying, distribution and modification under the GNU Free
Documentation License, version 1.3 or later. The MPS adaptations
are distributed under those terms. See `COPYING.FDL-1.3`.

The remaining historical examples listed in `checkout_only.txt` are used
when present in a Git checkout. Release archives omit those inputs. The
legacy comparison still checks every bundled example against its expected
transcript and status, and the focused solver regressions construct their
fixtures locally.

- [Netlib LP](https://netlib.org/lp/) provides `adlittle`, `afiro`,
  `bgprtr`, `blend`, `boeing1`, `boeing2`, `kb2`, `sc105`, `sc50a`,
  `sc50b` and `ship08l`. `bgprtr` is from its infeasible set.
- [MIPLIB 3.0](https://www.cmor-faculty.rice.edu/~bixby/miplib/miplib.html)
  and [MIPLIB 2003](https://miplib2010.zib.de/miplib2003/) provide
  `egout`, `lseu`, `markshare1`, `markshare2`, `mas74`, `mas76`,
  `modglob`, `noswot`, `opt1217`, `p0033`, `pk1` and `rout`.
- The PPL import records an additional source at Polytechnique Montréal.
  `ex12.mps` was imported with that group. Its source and terms are
  unconfirmed.
