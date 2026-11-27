# This file is part of the Parma Polyhedra Library (PPL).
#
# The PPL is free software; you can redistribute it and/or modify it
# under the terms of the GNU Affero General Public License as published by
# the Free Software Foundation; version 3 of the License only.
#
# The PPL is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public
# License for more details.
#
# You should have received a copy of the GNU Affero General Public License
# along with this program. See COPYING or <https://www.gnu.org/licenses/>.

s/<PPL_SED_ALIASES>/"extref{2}=\\ref \\1 \\"\\2\\""/
s/<PPL_SED_ENABLED_SECTIONS>/PPL_HTML_Tag_Documentation_of_Interfaces/
s/<PPL_SED_GENERATE_HTML>/YES/
s/<PPL_SED_GENERATE_LATEX>/NO/
$a\
GENERATE_REQUIREMENTS = NO
