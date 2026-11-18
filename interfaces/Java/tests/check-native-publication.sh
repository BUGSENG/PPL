#!/bin/sh
# Keep this native exception fixture in Automake's PASS/FAIL/SKIP ledger.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
exec "${PPL_TEST_MAKE:-make}" check-native-publication
