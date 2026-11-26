# Preserve variable references, escaping characters special in flag fields.
s/\\/\\\\/g
s/[[:space:]"'#]/\\&/g
