# Copyright (C) 2026 BUGSENG srl (https://bugseng.com)
# GNU Affero General Public License, version 3 only; WITHOUT ANY WARRANTY.
# See <https://www.gnu.org/licenses/>.
# Preserve variable references, escaping characters special in flag fields.
s/\\/\\\\/g
s/[[:space:]"'#]/\\&/g
