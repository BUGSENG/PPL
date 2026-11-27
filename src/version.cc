/* Definition of functions providing version and licensing information.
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

#include "ppl-config.h"
#include "version.hh"

namespace PPL = Parma_Polyhedra_Library;

namespace {

/*!
  \brief Retains the null-terminated version and banner metadata returned by
    the configured version queries.
  @satisfies PPL-SPEC-001578
*/
const char version_string[] = PPL_PACKAGE_VERSION;

/*!
  \brief Retains the null-terminated version and banner metadata returned by
    the configured version queries.
  @satisfies PPL-SPEC-001578
*/
const char banner_string[] =
"This is " PPL_PACKAGE_NAME " (PPL) version " PPL_PACKAGE_VERSION ".\n"
"Copyright (C) 2001-2010 Roberto Bagnara\n"
"Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)\n"
"\n"
"The PPL is free software; see the source for copying conditions.\n"
"There is NO warranty; not even for MERCHANTABILITY or FITNESS FOR A\n"
"PARTICULAR PURPOSE.\n"
"\n"
#if defined(__INTEL_LLVM_COMPILER)
"Compiled by " __VERSION__ ".\n"
#elif defined(__clang__)
"Compiled by the Clang C++ compiler version " __clang_version__ ".\n"
#elif defined(__GNUC__)
"Compiled by the GNU C++ compiler version " __VERSION__ ".\n"
#else
"Compiled by an unknown compiler.\n"
#endif
"\n"
"Report bugs to " PPL_PACKAGE_BUGREPORT "."
"  For the most up-to-date information\n"
"see the Parma Polyhedra Library site: https://bugseng.com/ppl .\n"
"\n"
"Contributors:\n"
"Roberto Bagnara, Patricia M. Hill, Enea Zaffanella, Abramo Bagnara,\n"
"Elisa Ricci, Andrea Cimino, Marco Poletti, Alessandro Zaccagnini,\n"
"Roberto Amadini, Irene Bacchi, Massimo Benerecetti, Fabio Biselli,\n"
"Fabio Bossi, Danilo Bonardi, Sara Bonini, Luca Ciucci, Katy Dobson,\n"
"Marco Faella, Giordano Fracasso, Maxim Gaina, Francois Galea,\n"
"Maximiliano Marchesi, Elena Mazzi, David Merchat, Stefano Minopoli,\n"
"Matthew Mundell, Paulo Cesar Pereira de Andrade, Andrea Pescetti,\n"
"Patrik Pomelli, Barbara Quartieri, Enric Rodriguez Carbonell,\n"
"Angela Stazzone, Fabio Trabucchi, Claudio Trento, Nicola Vetrini,\n"
"Tatiana Zolo.\n"
"\n"
"Special thanks to:\n"
"Lucia Alessandrini, Frederic Besson, Tevfik Bultan, Manuel Carro,\n"
"Marco Comini, Goran Frehse, Denis Gopan, Martin Guy, Bruno Haible,\n"
"Bertrand Jeannet, Herve Le Verge, Francesco Logozzo, Kenneth MacKenzie,\n"
"Costantino Medori, Fred Mesnard, Ken Mixter, Jose Morales, Sebastian Pop,\n"
"Thomas Reps, Mooly Sagiv, Sriram Sankaranarayanan, Axel Simon,\n"
"Fausto Spoto, Basile Starynkevitch, Pedro Vasconcelos, Ralf Wildenhues.";

} // namespace

unsigned
PPL::version_major() {
  return PPL_VERSION_MAJOR;
}

unsigned
PPL::version_minor() {
  return PPL_VERSION_MINOR;
}

unsigned
PPL::version_revision() {
  return PPL_VERSION_REVISION;
}

unsigned
PPL::version_beta() {
  return PPL_VERSION_BETA;
}

const char*
PPL::version() {
  return version_string;
}

const char*
PPL::banner() {
  return banner_string;
}
