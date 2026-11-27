/* Compiler-instrumented test build identification.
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

#ifndef PPL_TEST_SANITIZERS_HH
#define PPL_TEST_SANITIZERS_HH 1

// The compiler defines these for the current translation unit. No run-time
// option is needed to select the compatible test cases.
#if defined(__clang__)
#define PPL_TEST_ADDRESS_SANITIZER __has_feature(address_sanitizer)
#define PPL_TEST_THREAD_SANITIZER __has_feature(thread_sanitizer)
#else
#if defined(__SANITIZE_ADDRESS__)
#define PPL_TEST_ADDRESS_SANITIZER 1
#else
#define PPL_TEST_ADDRESS_SANITIZER 0
#endif
#if defined(__SANITIZE_THREAD__)
#define PPL_TEST_THREAD_SANITIZER 1
#else
#define PPL_TEST_THREAD_SANITIZER 0
#endif
#endif

#endif // !defined(PPL_TEST_SANITIZERS_HH)
