# Convert bibtex2html's table markup using portable sed expressions.
s|<table[^>]*>|<DL>|
/<tr[^>]*>/ {
:loop
	      /<\/tr[^>]*>/! {
	      N
	      b loop
	      }
}
s|\[&nbsp;<a href="https://doi.org/\([^"]*\)">DOI</a>&nbsp;]|DOI: <a href="https://doi.org/\1">\1</a>.|g
s|\[&nbsp;<a href[^>]*>[^<]*</a[^>]*>&nbsp;]||g
s|<tr[^>]*>.*<td[^>]*>.*\[<a name="\([^"]*\)">\(.*\)</a[^>]*>].*</td[^>]*>.*<td[^>]*>\(.*\)</td[^>]*>.*</tr[^>]*>|<DT>[\2]</DT>\
<DD>\
\\anchor \2\3</DD>|
s|\[<a href="#\([^"]*\)">\([^<]*\)</a>]|\\ref \2 "[\2]"|g
s/[ab]2002/2002/g
s|\(\\anchor [^ ]*\)<sup>+</sup>|\1etal|
s|\(\\ref [^ ]*\)<sup>+</sup>|\1etal|
/<\/table/ i\
</DL>
/<\/table/,$ d
