# Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
# Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
#
# This file is free software; as a special exception the author gives
# unlimited permission to copy and/or distribute it, with or without
# modifications, as long as this notice is preserved.
#
# This program is distributed in the hope that it will be useful, but
# WITHOUT ANY WARRANTY, to the extent permitted by law; without even the
# implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
# PURPOSE.

The YAP Prolog interface to the PPL is available as a dynamically
linked module.  Only YAP version 5.1.1 and following are supported.

With --enable-shared, consult the installed script in pkgdatadir, normally
<prefix>/share/ppl:

    :- consult('<pkgdatadir>/ppl_yap.pl').

The native module is in pkglibdir, normally <libdir>/ppl. The generated script
resolves its actual platform filename relative to the loader's directory,
including custom --libdir/--datadir layouts. Keep that relative layout when
relocating the installation; DESTDIR is not embedded in the loader.

The module invokes ppl_initialize/0 automatically. Call ppl_finalize/0 when
the application no longer needs the library. The operating-system loader must
also be able to locate libppl and GMP. Run installcheck with the YAP runtime to
exercise the installed script and native predicates.
