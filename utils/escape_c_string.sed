# Quote substituted configuration values inside C string literals.
:join
$!{
N
b join
}
s/\\/\\\\/g
s/"/\\"/g
s/\n/\\n/g
