# Copyright (C) 2026 BUGSENG srl (https://bugseng.com)
# GNU Affero General Public License, version 3 only; WITHOUT ANY WARRANTY.
# See <https://www.gnu.org/licenses/>.
# Quote substituted configuration values inside C string literals.
:join
$!{
N
b join
}
s/\\/\\\\/g
s/"/\\"/g
s/\n/\\n/g
