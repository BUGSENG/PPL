/* Installed public watchdog construction and cancellation.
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
site: http://bugseng.com/products/ppl/ . */

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_WATCHDOG_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <csignal>
#include <stdexcept>
#include <type_traits>
namespace PPL=Parma_Polyhedra_Library;
namespace {
volatile std::sig_atomic_t callbacks=0;
void callback(){callbacks=1;}
struct Flag{int priority()const noexcept{return 1;}};
/*! @verifies PPL-SPEC-000871 Uses the installed platform-conditional watchdog interface.
    @verifies PPL-SPEC-000872 Constructs/cancels the public flag form without notification.
    @verifies PPL-SPEC-000873 Constructs/cancels the public function form without notification.
    @verifies PPL-SPEC-000874 Checks public duration failure channels.
    @verifies PPL-SPEC-000875 Checks unavailable copy/move operations in the timer-capable interface.
    @verifies PPL-SPEC-000879 Exercises supported positive-lifetime cancellation.
    @verifies PPL-SPEC-000881 Uses a signal-safe function and serial owner lifetimes.
*/
bool installed_watchdog_interface(){
  Flag flag;const Flag* volatile holder=nullptr;
#if PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK
  static_assert(!std::is_copy_constructible<PPL::Watchdog>::value);
  static_assert(!std::is_move_constructible<PPL::Watchdog>::value);
  static_assert(!std::is_copy_assignable<PPL::Watchdog>::value);
  static_assert(!std::is_move_assignable<PPL::Watchdog>::value);
  static_assert(std::is_nothrow_destructible<PPL::Watchdog>::value);
  for(long duration:{0L,-1L}){
    bool caught=false;
    try{PPL::Watchdog invalid(duration,callback);}catch(const std::invalid_argument&){caught=true;}
    if(!caught||callbacks||holder)return false;
    caught=false;
    try{PPL::Watchdog invalid(duration,holder,flag);}catch(const std::invalid_argument&){caught=true;}
    if(!caught||callbacks||holder)return false;
  }
  {PPL::Watchdog first(60000,callback);PPL::Watchdog second(60001,holder,flag);}
  return !callbacks&&!holder;
#else
  bool function=false,flag_form=false;
  try{PPL::Watchdog invalid(1,callback);}catch(const std::logic_error&){function=true;}
  try{PPL::Watchdog invalid(1,holder,flag);}catch(const std::logic_error&){flag_form=true;}
  return function&&flag_form&&!callbacks&&!holder;
#endif
}
}
int main(){
#ifdef PPL_WATCHDOG_MANUAL_INITIALIZATION
  PPL::initialize();
#endif
  const bool result=installed_watchdog_interface();
#ifdef PPL_WATCHDOG_MANUAL_INITIALIZATION
  PPL::finalize();
#endif
  if(!result)std::cerr<<"Installed watchdog interface failed.\n";
  return result?0:1;
}
