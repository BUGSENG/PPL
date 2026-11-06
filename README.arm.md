Copyright (C) 2001-2010 Roberto Bagnara \<bagnara@cs.unipr.it\>

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

See below for the copying conditions.

# Configuration of the Parma Polyhedra Library on the ARM

The conservative rounding-control override applies to 32-bit ARM targets
that define \_\_arm\_\_. Such targets disable the affected floating-point
support unless PPL\_ARM\_CAN\_CONTROL\_FPU is enabled at configuration time.
Use that override only for hardware and runtimes whose directed rounding
behavior has been checked:

```
CPPFLAGS="-DPPL_ARM_CAN_CONTROL_FPU=1" .../configure ...
```

AArch64 targets use the ordinary per-type floating-point capability probes.
They do not need this override. Availability still depends on the compiler,
ABI, floating-point type and runtime; inspect the configure results rather
than assuming that every floating-point type is supported.

---

Copyright (C) 2001-2010 Roberto Bagnara \<bagnara@cs.unipr.it\>

Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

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
site: <https://support.bugseng.com/ppl/>.
