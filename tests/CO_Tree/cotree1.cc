/* Test the CO_Tree class.
   Copyright (C) 2001-2010 Roberto Bagnara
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

#include "ppl_test.hh"
#include <initializer_list>
#include <map>
#include <limits>


#include "throw_on_allocation.hh"
#include <vector>
#include <algorithm>
#include <set>

namespace Parma_Polyhedra_Library {

/* @verifies PPL-SPEC-001629
   @verifies PPL-SPEC-000601 */
struct CO_Tree_Test_Access {
  /* @verifies PPL-SPEC-001629
     @verifies PPL-SPEC-000601 */
  static bool compare_positions(CO_Tree& tree,
                                CO_Tree::iterator left,
                                CO_Tree::iterator right,
                                bool expected_equal) {
    const CO_Tree::tree_iterator x(left, tree);
    const CO_Tree::tree_iterator y(right, tree);
    return (x == y) == expected_equal
      && (x != y) == !expected_equal
      && (y != x) == !expected_equal;
  }

  /* @verifies PPL-SPEC-001629
     @verifies PPL-SPEC-000601 */
  static bool const_value(CO_Tree& tree, dimension_type key,
                          Coefficient_traits::const_reference expected) {
    const CO_Tree::tree_iterator node(tree.bisect(key), tree);
    return node.index() == key && *node == expected;
  }
};

} // namespace Parma_Polyhedra_Library

namespace {

/*!
  @verifies PPL-SPEC-000602
  @verifies PPL-SPEC-000603
  @verifies PPL-SPEC-000604
  @verifies PPL-SPEC-000605
  @verifies PPL-SPEC-000609
  @verifies PPL-SPEC-000617
  @verifies PPL-SPEC-000619
  @verifies PPL-SPEC-000620
*/
bool
has_empty_iterators(CO_Tree& tree) {
  const CO_Tree& const_tree = tree;
  const CO_Tree::iterator begin = tree.begin();
  const CO_Tree::const_iterator converted_begin = begin;
  return tree.empty() && tree.size() == 0
    && begin == tree.end() && !(begin != tree.end())
    && const_tree.begin() == const_tree.end()
    && const_tree.cbegin() == const_tree.cend()
    && converted_begin == const_tree.cend();
}

/*! @verifies PPL-SPEC-000602 Checks empty-state observations.
    @verifies PPL-SPEC-000609 Checks mutable and const empty ranges.
*/
bool
empty_tree_has_equal_begin_and_end_iterators() {

  CO_Tree tree;

  for (CO_Tree::iterator i = tree.begin(), i_end = tree.end(); i != i_end; ++i)
    ;

  return has_empty_iterators(tree);
}

/*! @verifies PPL-SPEC-000616 Checks new positions retain explicitly stored zero coefficients.
*/
bool
insert_consecutive_zero_coefficients() {

  CO_Tree tree;

  tree.insert(0, Coefficient_zero());
  tree.insert(1, Coefficient_zero());
  tree.insert(2, Coefficient_zero());
  tree.insert(3, Coefficient_zero());
  tree.insert(4, Coefficient_zero());

  return true;
}

/*! @verifies PPL-SPEC-000619 Checks removal of every ascending inserted key.
*/
bool
ascending_insertions_support_ascending_erasures() {

  // Sequential insertion, sequential erase.

  CO_Tree tree;

  for (unsigned n = 0; n < 500; ++n)
    tree.insert(n, 0);

  for (unsigned n = 0; n < 500; ++n)
    tree.erase(n);

  if (!tree.empty())
    return false;

  return true;
}

/*! @verifies PPL-SPEC-000619 Checks descending removal after ascending insertion.
*/
bool
ascending_insertions_support_descending_erasures() {

  // Sequential insertion, backwards erase.

  CO_Tree tree;

  for (unsigned n = 0; n < 500; ++n)
    tree.insert(n, 0);

  for (unsigned n = 500; n-- > 0; )
    tree.erase(n);

  if (!tree.empty())
    return false;

  return true;
}

/*! @verifies PPL-SPEC-000619 Checks ascending removal after descending insertion.
*/
bool
descending_insertions_support_ascending_erasures() {

  // Backwards insertion, sequential erase.

  CO_Tree tree;

  for (unsigned n = 500; n-- > 0; )
    tree.insert(n, 0);

  for (unsigned n = 0; n < 500; ++n)
    tree.erase(n);

  if (!tree.empty())
    return false;

  return true;
}

/*! @verifies PPL-SPEC-000619 Checks descending insertion/removal histories.
*/
bool
descending_insertions_support_descending_erasures() {

  // Backwards insertion, backwards erase.

  CO_Tree tree;

  for (unsigned n = 500; --n > 0; )
    tree.insert(n, 0);

  for (unsigned n = 500; --n > 0; )
    tree.erase(n);

  if (!tree.empty())
    return false;

  return true;
}

/*! @verifies PPL-SPEC-000619 Checks a long independent erasure permutation.
*/
bool
ascending_insertions_support_permuted_erasures() {

  // Sequential insertion, pseudo-random erase.

  CO_Tree tree;

  for (unsigned n = 0; n < 500; ++n)
    tree.insert(n, 0);

  tree.erase(110);
  tree.erase(290);
  tree.erase(11);
  tree.erase(69);
  tree.erase(209);
  tree.erase(468);
  tree.erase(17);
  tree.erase(293);
  tree.erase(164);
  tree.erase(350);
  tree.erase(115);
  tree.erase(322);
  tree.erase(361);
  tree.erase(2);
  tree.erase(446);
  tree.erase(281);
  tree.erase(400);
  tree.erase(375);
  tree.erase(153);
  tree.erase(116);
  tree.erase(143);
  tree.erase(329);
  tree.erase(420);
  tree.erase(133);
  tree.erase(363);
  tree.erase(192);
  tree.erase(27);
  tree.erase(275);
  tree.erase(104);
  tree.erase(213);
  tree.erase(352);
  tree.erase(427);
  tree.erase(273);
  tree.erase(288);
  tree.erase(396);
  tree.erase(114);
  tree.erase(341);
  tree.erase(413);
  tree.erase(201);
  tree.erase(280);
  tree.erase(66);
  tree.erase(227);
  tree.erase(406);
  tree.erase(79);
  tree.erase(259);
  tree.erase(176);
  tree.erase(106);
  tree.erase(0);
  tree.erase(328);
  tree.erase(270);
  tree.erase(449);
  tree.erase(165);
  tree.erase(163);
  tree.erase(43);
  tree.erase(391);
  tree.erase(202);
  tree.erase(49);
  tree.erase(105);
  tree.erase(149);
  tree.erase(318);
  tree.erase(387);
  tree.erase(389);
  tree.erase(141);
  tree.erase(408);
  tree.erase(486);
  tree.erase(354);
  tree.erase(8);
  tree.erase(33);
  tree.erase(421);
  tree.erase(385);
  tree.erase(25);
  tree.erase(485);
  tree.erase(196);
  tree.erase(31);
  tree.erase(82);
  tree.erase(434);
  tree.erase(423);
  tree.erase(358);
  tree.erase(255);
  tree.erase(287);
  tree.erase(23);
  tree.erase(122);
  tree.erase(489);
  tree.erase(19);
  tree.erase(126);
  tree.erase(44);
  tree.erase(120);
  tree.erase(131);
  tree.erase(332);
  tree.erase(448);
  tree.erase(238);
  tree.erase(264);
  tree.erase(454);
  tree.erase(218);
  tree.erase(157);
  tree.erase(436);
  tree.erase(225);
  tree.erase(437);
  tree.erase(443);
  tree.erase(179);
  tree.erase(265);
  tree.erase(475);
  tree.erase(180);
  tree.erase(487);
  tree.erase(339);
  tree.erase(492);
  tree.erase(395);
  tree.erase(491);
  tree.erase(223);
  tree.erase(113);
  tree.erase(92);
  tree.erase(48);
  tree.erase(61);
  tree.erase(127);
  tree.erase(190);
  tree.erase(67);
  tree.erase(484);
  tree.erase(439);
  tree.erase(355);
  tree.erase(243);
  tree.erase(392);
  tree.erase(159);
  tree.erase(74);
  tree.erase(337);
  tree.erase(151);
  tree.erase(458);
  tree.erase(480);
  tree.erase(334);
  tree.erase(419);
  tree.erase(309);
  tree.erase(301);
  tree.erase(125);
  tree.erase(407);
  tree.erase(496);
  tree.erase(187);
  tree.erase(50);
  tree.erase(368);
  tree.erase(283);
  tree.erase(244);
  tree.erase(170);
  tree.erase(118);
  tree.erase(457);
  tree.erase(181);
  tree.erase(479);
  tree.erase(401);
  tree.erase(494);
  tree.erase(99);
  tree.erase(236);
  tree.erase(240);
  tree.erase(147);
  tree.erase(233);
  tree.erase(172);
  tree.erase(266);
  tree.erase(32);
  tree.erase(210);
  tree.erase(161);
  tree.erase(156);
  tree.erase(178);
  tree.erase(221);
  tree.erase(78);
  tree.erase(85);
  tree.erase(135);
  tree.erase(145);
  tree.erase(356);
  tree.erase(397);
  tree.erase(450);
  tree.erase(276);
  tree.erase(41);
  tree.erase(414);
  tree.erase(14);
  tree.erase(22);
  tree.erase(29);
  tree.erase(34);
  tree.erase(498);
  tree.erase(250);
  tree.erase(36);
  tree.erase(320);
  tree.erase(268);
  tree.erase(195);
  tree.erase(382);
  tree.erase(441);
  tree.erase(235);
  tree.erase(346);
  tree.erase(476);
  tree.erase(217);
  tree.erase(335);
  tree.erase(121);
  tree.erase(94);
  tree.erase(278);
  tree.erase(272);
  tree.erase(207);
  tree.erase(463);
  tree.erase(150);
  tree.erase(432);
  tree.erase(410);
  tree.erase(208);
  tree.erase(70);
  tree.erase(84);
  tree.erase(186);
  tree.erase(6);
  tree.erase(224);
  tree.erase(9);
  tree.erase(60);
  tree.erase(175);
  tree.erase(430);
  tree.erase(128);
  tree.erase(129);
  tree.erase(465);
  tree.erase(459);
  tree.erase(289);
  tree.erase(261);
  tree.erase(26);
  tree.erase(461);
  tree.erase(279);
  tree.erase(245);
  tree.erase(478);
  tree.erase(403);
  tree.erase(45);
  tree.erase(359);
  tree.erase(327);
  tree.erase(393);
  tree.erase(373);
  tree.erase(304);
  tree.erase(83);
  tree.erase(160);
  tree.erase(198);
  tree.erase(103);
  tree.erase(367);
  tree.erase(76);
  tree.erase(73);
  tree.erase(167);
  tree.erase(291);
  tree.erase(215);
  tree.erase(219);
  tree.erase(119);
  tree.erase(456);
  tree.erase(197);
  tree.erase(477);
  tree.erase(222);
  tree.erase(174);
  tree.erase(451);
  tree.erase(214);
  tree.erase(112);
  tree.erase(464);
  tree.erase(262);
  tree.erase(47);
  tree.erase(347);
  tree.erase(111);
  tree.erase(148);
  tree.erase(308);
  tree.erase(340);
  tree.erase(100);
  tree.erase(130);
  tree.erase(323);
  tree.erase(312);
  tree.erase(292);
  tree.erase(35);
  tree.erase(306);
  tree.erase(58);
  tree.erase(353);
  tree.erase(452);
  tree.erase(91);
  tree.erase(319);
  tree.erase(330);
  tree.erase(473);
  tree.erase(488);
  tree.erase(134);
  tree.erase(315);
  tree.erase(253);
  tree.erase(374);
  tree.erase(384);
  tree.erase(95);
  tree.erase(370);
  tree.erase(13);
  tree.erase(183);
  tree.erase(136);
  tree.erase(313);
  tree.erase(307);
  tree.erase(239);
  tree.erase(258);
  tree.erase(405);
  tree.erase(56);
  tree.erase(228);
  tree.erase(455);
  tree.erase(317);
  tree.erase(497);
  tree.erase(102);
  tree.erase(117);
  tree.erase(68);
  tree.erase(234);
  tree.erase(51);
  tree.erase(107);
  tree.erase(349);
  tree.erase(348);
  tree.erase(416);
  tree.erase(88);
  tree.erase(89);
  tree.erase(366);
  tree.erase(109);
  tree.erase(189);
  tree.erase(333);
  tree.erase(3);
  tree.erase(394);
  tree.erase(267);
  tree.erase(269);
  tree.erase(246);
  tree.erase(152);
  tree.erase(173);
  tree.erase(438);
  tree.erase(24);
  tree.erase(15);
  tree.erase(390);
  tree.erase(284);
  tree.erase(360);
  tree.erase(371);
  tree.erase(81);
  tree.erase(65);
  tree.erase(299);
  tree.erase(132);
  tree.erase(98);
  tree.erase(303);
  tree.erase(139);
  tree.erase(453);
  tree.erase(402);
  tree.erase(20);
  tree.erase(54);
  tree.erase(499);
  tree.erase(260);
  tree.erase(285);
  tree.erase(381);
  tree.erase(357);
  tree.erase(248);
  tree.erase(362);
  tree.erase(62);
  tree.erase(203);
  tree.erase(411);
  tree.erase(444);
  tree.erase(388);
  tree.erase(10);
  tree.erase(342);
  tree.erase(229);
  tree.erase(481);
  tree.erase(369);
  tree.erase(378);
  tree.erase(38);
  tree.erase(77);
  tree.erase(415);
  tree.erase(466);
  tree.erase(404);
  tree.erase(90);
  tree.erase(101);
  tree.erase(169);
  tree.erase(435);
  tree.erase(296);
  tree.erase(282);
  tree.erase(63);
  tree.erase(52);
  tree.erase(40);
  tree.erase(231);
  tree.erase(302);
  tree.erase(18);
  tree.erase(383);
  tree.erase(194);
  tree.erase(351);
  tree.erase(254);
  tree.erase(431);
  tree.erase(199);
  tree.erase(80);
  tree.erase(300);
  tree.erase(140);
  tree.erase(324);
  tree.erase(286);
  tree.erase(188);
  tree.erase(386);
  tree.erase(344);
  tree.erase(166);
  tree.erase(4);
  tree.erase(226);
  tree.erase(316);
  tree.erase(158);
  tree.erase(447);
  tree.erase(86);
  tree.erase(398);
  tree.erase(108);
  tree.erase(230);
  tree.erase(310);
  tree.erase(495);
  tree.erase(171);
  tree.erase(380);
  tree.erase(249);
  tree.erase(433);
  tree.erase(16);
  tree.erase(470);
  tree.erase(277);
  tree.erase(21);
  tree.erase(372);
  tree.erase(252);
  tree.erase(424);
  tree.erase(144);
  tree.erase(377);
  tree.erase(59);
  tree.erase(46);
  tree.erase(55);
  tree.erase(429);
  tree.erase(474);
  tree.erase(321);
  tree.erase(399);
  tree.erase(471);
  tree.erase(237);
  tree.erase(442);
  tree.erase(97);
  tree.erase(220);
  tree.erase(445);
  tree.erase(326);
  tree.erase(37);
  tree.erase(336);
  tree.erase(343);
  tree.erase(412);
  tree.erase(409);
  tree.erase(460);
  tree.erase(57);
  tree.erase(168);
  tree.erase(295);
  tree.erase(247);
  tree.erase(482);
  tree.erase(425);
  tree.erase(256);
  tree.erase(96);
  tree.erase(53);
  tree.erase(469);
  tree.erase(162);
  tree.erase(493);
  tree.erase(294);
  tree.erase(177);
  tree.erase(212);
  tree.erase(30);
  tree.erase(5);
  tree.erase(193);
  tree.erase(483);
  tree.erase(124);
  tree.erase(87);
  tree.erase(64);
  tree.erase(490);
  tree.erase(155);
  tree.erase(422);
  tree.erase(191);
  tree.erase(75);
  tree.erase(325);
  tree.erase(1);
  tree.erase(182);
  tree.erase(28);
  tree.erase(364);
  tree.erase(42);
  tree.erase(39);
  tree.erase(376);
  tree.erase(467);
  tree.erase(426);
  tree.erase(205);
  tree.erase(365);
  tree.erase(137);
  tree.erase(297);
  tree.erase(462);
  tree.erase(241);
  tree.erase(123);
  tree.erase(206);
  tree.erase(440);
  tree.erase(216);
  tree.erase(146);
  tree.erase(142);
  tree.erase(72);
  tree.erase(379);
  tree.erase(472);
  tree.erase(305);
  tree.erase(271);
  tree.erase(298);
  tree.erase(232);
  tree.erase(242);
  tree.erase(184);
  tree.erase(138);
  tree.erase(154);
  tree.erase(200);
  tree.erase(71);
  tree.erase(211);
  tree.erase(274);
  tree.erase(263);
  tree.erase(311);
  tree.erase(428);
  tree.erase(331);
  tree.erase(7);
  tree.erase(345);
  tree.erase(185);
  tree.erase(338);
  tree.erase(251);
  tree.erase(417);
  tree.erase(12);
  tree.erase(93);
  tree.erase(204);
  tree.erase(257);
  tree.erase(418);
  tree.erase(314);

  if (!tree.empty())
    return false;

  return true;
}

/*!
  \brief Check permuted insertions support erasures in the same order.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001629
  @verifies PPL-SPEC-000601
*/
bool permuted_insertions_support_erasures_in_the_same_order() {

  // Pseudo-random insertion, pseudo-random erase (in the same order).

  CO_Tree tree;

  tree.insert(110, 0);
  tree.insert(290, 0);
  tree.insert(11, 0);
  tree.insert(69, 0);
  tree.insert(209, 0);
  tree.insert(468, 0);
  tree.insert(17, 0);
  tree.insert(293, 0);
  tree.insert(164, 0);
  tree.insert(350, 0);
  tree.insert(115, 0);
  tree.insert(322, 0);
  tree.insert(361, 0);
  tree.insert(2, 0);
  tree.insert(446, 0);
  tree.insert(281, 0);
  tree.insert(400, 0);
  tree.insert(375, 0);
  tree.insert(153, 0);
  tree.insert(116, 0);
  tree.insert(143, 0);
  tree.insert(329, 0);
  tree.insert(420, 0);
  tree.insert(133, 0);
  tree.insert(363, 0);
  tree.insert(192, 0);
  tree.insert(27, 0);
  tree.insert(275, 0);
  tree.insert(104, 0);
  tree.insert(213, 0);
  tree.insert(352, 0);
  tree.insert(427, 0);
  tree.insert(273, 0);
  tree.insert(288, 0);
  tree.insert(396, 0);
  tree.insert(114, 0);
  tree.insert(341, 0);
  tree.insert(413, 0);
  tree.insert(201, 0);
  tree.insert(280, 0);
  tree.insert(66, 0);
  tree.insert(227, 0);
  tree.insert(406, 0);
  tree.insert(79, 0);
  tree.insert(259, 0);
  tree.insert(176, 0);
  tree.insert(106, 0);
  tree.insert(0, 0);
  tree.insert(328, 0);
  tree.insert(270, 0);
  tree.insert(449, 0);
  tree.insert(165, 0);
  tree.insert(163, 0);
  tree.insert(43, 0);
  tree.insert(391, 0);
  tree.insert(202, 0);
  tree.insert(49, 0);
  tree.insert(105, 0);
  tree.insert(149, 0);
  tree.insert(318, 0);
  tree.insert(387, 0);
  tree.insert(389, 0);
  tree.insert(141, 0);
  tree.insert(408, 0);
  tree.insert(486, 0);
  tree.insert(354, 0);
  tree.insert(8, 0);
  tree.insert(33, 0);
  tree.insert(421, 0);
  tree.insert(385, 0);
  tree.insert(25, 0);
  tree.insert(485, 0);
  tree.insert(196, 0);
  tree.insert(31, 0);
  tree.insert(82, 0);
  tree.insert(434, 0);
  tree.insert(423, 0);
  tree.insert(358, 0);
  tree.insert(255, 0);
  tree.insert(287, 0);
  tree.insert(23, 0);
  tree.insert(122, 0);
  tree.insert(489, 0);
  tree.insert(19, 0);
  tree.insert(126, 0);
  tree.insert(44, 0);
  tree.insert(120, 0);
  tree.insert(131, 0);
  tree.insert(332, 0);
  tree.insert(448, 0);
  tree.insert(238, 0);
  tree.insert(264, 0);
  tree.insert(454, 0);
  tree.insert(218, 0);
  tree.insert(157, 0);
  tree.insert(436, 0);
  tree.insert(225, 0);
  tree.insert(437, 0);
  tree.insert(443, 0);
  tree.insert(179, 0);
  tree.insert(265, 0);
  tree.insert(475, 0);
  tree.insert(180, 0);
  tree.insert(487, 0);
  tree.insert(339, 0);
  tree.insert(492, 0);
  tree.insert(395, 0);
  tree.insert(491, 0);
  tree.insert(223, 0);
  tree.insert(113, 0);
  tree.insert(92, 0);
  tree.insert(48, 0);
  tree.insert(61, 0);
  tree.insert(127, 0);
  tree.insert(190, 0);
  tree.insert(67, 0);
  tree.insert(484, 0);
  tree.insert(439, 0);
  tree.insert(355, 0);
  tree.insert(243, 0);
  tree.insert(392, 0);
  tree.insert(159, 0);
  tree.insert(74, 0);
  tree.insert(337, 0);
  tree.insert(151, 0);
  tree.insert(458, 0);
  tree.insert(480, 0);
  tree.insert(334, 0);
  tree.insert(419, 0);
  tree.insert(309, 0);
  tree.insert(301, 0);
  tree.insert(125, 0);
  tree.insert(407, 0);
  tree.insert(496, 0);
  tree.insert(187, 0);
  tree.insert(50, 0);
  tree.insert(368, 0);
  tree.insert(283, 0);
  tree.insert(244, 0);
  tree.insert(170, 0);
  tree.insert(118, 0);
  tree.insert(457, 0);
  tree.insert(181, 0);
  tree.insert(479, 0);
  tree.insert(401, 0);
  tree.insert(494, 0);
  tree.insert(99, 0);
  tree.insert(236, 0);
  tree.insert(240, 0);
  tree.insert(147, 0);
  tree.insert(233, 0);
  tree.insert(172, 0);
  tree.insert(266, 0);
  tree.insert(32, 0);
  tree.insert(210, 0);
  tree.insert(161, 0);
  tree.insert(156, 0);
  tree.insert(178, 0);
  tree.insert(221, 0);
  tree.insert(78, 0);
  tree.insert(85, 0);
  tree.insert(135, 0);
  tree.insert(145, 0);
  tree.insert(356, 0);
  tree.insert(397, 0);
  tree.insert(450, 0);
  tree.insert(276, 0);
  tree.insert(41, 0);
  tree.insert(414, 0);
  tree.insert(14, 0);
  tree.insert(22, 0);
  tree.insert(29, 0);
  tree.insert(34, 0);
  tree.insert(498, 0);
  tree.insert(250, 0);
  tree.insert(36, 0);
  tree.insert(320, 0);
  tree.insert(268, 0);
  tree.insert(195, 0);
  tree.insert(382, 0);
  tree.insert(441, 0);
  tree.insert(235, 0);
  tree.insert(346, 0);
  tree.insert(476, 0);
  tree.insert(217, 0);
  tree.insert(335, 0);
  tree.insert(121, 0);
  tree.insert(94, 0);
  tree.insert(278, 0);
  tree.insert(272, 0);
  tree.insert(207, 0);
  tree.insert(463, 0);
  tree.insert(150, 0);
  tree.insert(432, 0);
  tree.insert(410, 0);
  tree.insert(208, 0);
  tree.insert(70, 0);
  tree.insert(84, 0);
  tree.insert(186, 0);
  tree.insert(6, 0);
  tree.insert(224, 0);
  tree.insert(9, 0);
  tree.insert(60, 0);
  tree.insert(175, 0);
  tree.insert(430, 0);
  tree.insert(128, 0);
  tree.insert(129, 0);
  tree.insert(465, 0);
  tree.insert(459, 0);
  tree.insert(289, 0);
  tree.insert(261, 0);
  tree.insert(26, 0);
  tree.insert(461, 0);
  tree.insert(279, 0);
  tree.insert(245, 0);
  tree.insert(478, 0);
  tree.insert(403, 0);
  tree.insert(45, 0);
  tree.insert(359, 0);
  tree.insert(327, 0);
  tree.insert(393, 0);
  tree.insert(373, 0);
  tree.insert(304, 0);
  tree.insert(83, 0);
  tree.insert(160, 0);
  tree.insert(198, 0);
  tree.insert(103, 0);
  tree.insert(367, 0);
  tree.insert(76, 0);
  tree.insert(73, 0);
  tree.insert(167, 0);
  tree.insert(291, 0);
  tree.insert(215, 0);
  tree.insert(219, 0);
  tree.insert(119, 0);
  tree.insert(456, 0);
  tree.insert(197, 0);
  tree.insert(477, 0);
  tree.insert(222, 0);
  tree.insert(174, 0);
  tree.insert(451, 0);
  tree.insert(214, 0);
  tree.insert(112, 0);
  tree.insert(464, 0);
  tree.insert(262, 0);
  tree.insert(47, 0);
  tree.insert(347, 0);
  tree.insert(111, 0);
  tree.insert(148, 0);
  tree.insert(308, 0);
  tree.insert(340, 0);
  tree.insert(100, 0);
  tree.insert(130, 0);
  tree.insert(323, 0);
  tree.insert(312, 0);
  tree.insert(292, 0);
  tree.insert(35, 0);
  tree.insert(306, 0);
  tree.insert(58, 0);
  tree.insert(353, 0);
  tree.insert(452, 0);
  tree.insert(91, 0);
  tree.insert(319, 0);
  tree.insert(330, 0);
  tree.insert(473, 0);
  tree.insert(488, 0);
  tree.insert(134, 0);
  tree.insert(315, 0);
  tree.insert(253, 0);
  tree.insert(374, 0);
  tree.insert(384, 0);
  tree.insert(95, 0);
  tree.insert(370, 0);
  tree.insert(13, 0);
  tree.insert(183, 0);
  tree.insert(136, 0);
  tree.insert(313, 0);
  tree.insert(307, 0);
  tree.insert(239, 0);
  tree.insert(258, 0);
  tree.insert(405, 0);
  tree.insert(56, 0);
  tree.insert(228, 0);
  tree.insert(455, 0);
  tree.insert(317, 0);
  tree.insert(497, 0);
  tree.insert(102, 0);
  tree.insert(117, 0);
  tree.insert(68, 0);
  tree.insert(234, 0);
  tree.insert(51, 0);
  tree.insert(107, 0);
  tree.insert(349, 0);
  tree.insert(348, 0);
  tree.insert(416, 0);
  tree.insert(88, 0);
  tree.insert(89, 0);
  tree.insert(366, 0);
  tree.insert(109, 0);
  tree.insert(189, 0);
  tree.insert(333, 0);
  tree.insert(3, 0);
  tree.insert(394, 0);
  tree.insert(267, 0);
  tree.insert(269, 0);
  tree.insert(246, 0);
  tree.insert(152, 0);
  tree.insert(173, 0);
  tree.insert(438, 0);
  tree.insert(24, 0);
  tree.insert(15, 0);
  tree.insert(390, 0);
  tree.insert(284, 0);
  tree.insert(360, 0);
  tree.insert(371, 0);
  tree.insert(81, 0);
  tree.insert(65, 0);
  tree.insert(299, 0);
  tree.insert(132, 0);
  tree.insert(98, 0);
  tree.insert(303, 0);
  tree.insert(139, 0);
  tree.insert(453, 0);
  tree.insert(402, 0);
  tree.insert(20, 0);
  tree.insert(54, 0);
  tree.insert(499, 0);
  tree.insert(260, 0);
  tree.insert(285, 0);
  tree.insert(381, 0);
  tree.insert(357, 0);
  tree.insert(248, 0);
  tree.insert(362, 0);
  tree.insert(62, 0);
  tree.insert(203, 0);
  tree.insert(411, 0);
  tree.insert(444, 0);
  tree.insert(388, 0);
  tree.insert(10, 0);
  tree.insert(342, 0);
  tree.insert(229, 0);
  tree.insert(481, 0);
  tree.insert(369, 0);
  tree.insert(378, 0);
  tree.insert(38, 0);
  tree.insert(77, 0);
  tree.insert(415, 0);
  tree.insert(466, 0);
  tree.insert(404, 0);
  tree.insert(90, 0);
  tree.insert(101, 0);
  tree.insert(169, 0);
  tree.insert(435, 0);
  tree.insert(296, 0);
  tree.insert(282, 0);
  tree.insert(63, 0);
  tree.insert(52, 0);
  tree.insert(40, 0);
  tree.insert(231, 0);
  tree.insert(302, 0);
  tree.insert(18, 0);
  tree.insert(383, 0);
  tree.insert(194, 0);
  tree.insert(351, 0);
  tree.insert(254, 0);
  tree.insert(431, 0);
  tree.insert(199, 0);
  tree.insert(80, 0);
  tree.insert(300, 0);
  tree.insert(140, 0);
  tree.insert(324, 0);
  tree.insert(286, 0);
  tree.insert(188, 0);
  tree.insert(386, 0);
  tree.insert(344, 0);
  tree.insert(166, 0);
  tree.insert(4, 0);
  tree.insert(226, 0);
  tree.insert(316, 0);
  tree.insert(158, 0);
  tree.insert(447, 0);
  tree.insert(86, 0);
  tree.insert(398, 0);
  tree.insert(108, 0);
  tree.insert(230, 0);
  tree.insert(310, 0);
  tree.insert(495, 0);
  tree.insert(171, 0);
  tree.insert(380, 0);
  tree.insert(249, 0);
  tree.insert(433, 0);
  tree.insert(16, 0);
  tree.insert(470, 0);
  tree.insert(277, 0);
  tree.insert(21, 0);
  tree.insert(372, 0);
  tree.insert(252, 0);
  tree.insert(424, 0);
  tree.insert(144, 0);
  tree.insert(377, 0);
  tree.insert(59, 0);
  tree.insert(46, 0);
  tree.insert(55, 0);
  tree.insert(429, 0);
  tree.insert(474, 0);
  tree.insert(321, 0);
  tree.insert(399, 0);
  tree.insert(471, 0);
  tree.insert(237, 0);
  tree.insert(442, 0);
  tree.insert(97, 0);
  tree.insert(220, 0);
  tree.insert(445, 0);
  tree.insert(326, 0);
  tree.insert(37, 0);
  tree.insert(336, 0);
  tree.insert(343, 0);
  tree.insert(412, 0);
  tree.insert(409, 0);
  tree.insert(460, 0);
  tree.insert(57, 0);
  tree.insert(168, 0);
  tree.insert(295, 0);
  tree.insert(247, 0);
  tree.insert(482, 0);
  tree.insert(425, 0);
  tree.insert(256, 0);
  tree.insert(96, 0);
  tree.insert(53, 0);
  tree.insert(469, 0);
  tree.insert(162, 0);
  tree.insert(493, 0);
  tree.insert(294, 0);
  tree.insert(177, 0);
  tree.insert(212, 0);
  tree.insert(30, 0);
  tree.insert(5, 0);
  tree.insert(193, 0);
  tree.insert(483, 0);
  tree.insert(124, 0);
  tree.insert(87, 0);
  tree.insert(64, 0);
  tree.insert(490, 0);
  tree.insert(155, 0);
  tree.insert(422, 0);
  tree.insert(191, 0);
  tree.insert(75, 0);
  tree.insert(325, 0);
  tree.insert(1, 0);
  tree.insert(182, 0);
  tree.insert(28, 0);
  tree.insert(364, 0);
  tree.insert(42, 0);
  tree.insert(39, 0);
  tree.insert(376, 0);
  tree.insert(467, 0);
  tree.insert(426, 0);
  tree.insert(205, 0);
  tree.insert(365, 0);
  tree.insert(137, 0);
  tree.insert(297, 0);
  tree.insert(462, 0);
  tree.insert(241, 0);
  tree.insert(123, 0);
  tree.insert(206, 0);
  tree.insert(440, 0);
  tree.insert(216, 0);
  tree.insert(146, 0);
  tree.insert(142, 0);
  tree.insert(72, 0);
  tree.insert(379, 0);
  tree.insert(472, 0);
  tree.insert(305, 0);
  tree.insert(271, 0);
  tree.insert(298, 0);
  tree.insert(232, 0);
  tree.insert(242, 0);
  tree.insert(184, 0);
  tree.insert(138, 0);
  tree.insert(154, 0);
  tree.insert(200, 0);
  tree.insert(71, 0);
  tree.insert(211, 0);
  tree.insert(274, 0);
  tree.insert(263, 0);
  tree.insert(311, 0);
  tree.insert(428, 0);
  tree.insert(331, 0);
  tree.insert(7, 0);
  tree.insert(345, 0);
  tree.insert(185, 0);
  tree.insert(338, 0);
  tree.insert(251, 0);
  tree.insert(417, 0);
  tree.insert(12, 0);
  tree.insert(93, 0);
  tree.insert(204, 0);
  tree.insert(257, 0);
  tree.insert(418, 0);
  tree.insert(314, 0);

  tree.erase(110);
  tree.erase(290);
  tree.erase(11);
  tree.erase(69);
  tree.erase(209);
  tree.erase(468);
  tree.erase(17);
  tree.erase(293);
  tree.erase(164);
  tree.erase(350);
  tree.erase(115);
  tree.erase(322);
  tree.erase(361);
  tree.erase(2);
  tree.erase(446);
  tree.erase(281);
  tree.erase(400);
  tree.erase(375);
  tree.erase(153);
  tree.erase(116);
  tree.erase(143);
  tree.erase(329);
  tree.erase(420);
  tree.erase(133);
  tree.erase(363);
  tree.erase(192);
  tree.erase(27);
  tree.erase(275);
  tree.erase(104);
  tree.erase(213);
  tree.erase(352);
  tree.erase(427);
  tree.erase(273);
  tree.erase(288);
  tree.erase(396);
  tree.erase(114);
  tree.erase(341);
  tree.erase(413);
  tree.erase(201);
  tree.erase(280);
  tree.erase(66);
  tree.erase(227);
  tree.erase(406);
  tree.erase(79);
  tree.erase(259);
  tree.erase(176);
  tree.erase(106);
  tree.erase(0);
  tree.erase(328);
  tree.erase(270);
  tree.erase(449);
  tree.erase(165);
  tree.erase(163);
  tree.erase(43);
  tree.erase(391);
  tree.erase(202);
  tree.erase(49);
  tree.erase(105);
  tree.erase(149);
  tree.erase(318);
  tree.erase(387);
  tree.erase(389);
  tree.erase(141);
  tree.erase(408);
  tree.erase(486);
  tree.erase(354);
  tree.erase(8);
  tree.erase(33);
  tree.erase(421);
  tree.erase(385);
  tree.erase(25);
  tree.erase(485);
  tree.erase(196);
  tree.erase(31);
  tree.erase(82);
  tree.erase(434);
  tree.erase(423);
  tree.erase(358);
  tree.erase(255);
  tree.erase(287);
  tree.erase(23);
  tree.erase(122);
  tree.erase(489);
  tree.erase(19);
  tree.erase(126);
  tree.erase(44);
  tree.erase(120);
  tree.erase(131);
  tree.erase(332);
  tree.erase(448);
  tree.erase(238);
  tree.erase(264);
  tree.erase(454);
  tree.erase(218);
  tree.erase(157);
  tree.erase(436);
  tree.erase(225);
  tree.erase(437);
  tree.erase(443);
  tree.erase(179);
  tree.erase(265);
  tree.erase(475);
  tree.erase(180);
  tree.erase(487);
  tree.erase(339);
  tree.erase(492);
  tree.erase(395);
  tree.erase(491);
  tree.erase(223);
  tree.erase(113);
  tree.erase(92);
  tree.erase(48);
  tree.erase(61);
  tree.erase(127);
  tree.erase(190);
  tree.erase(67);
  tree.erase(484);
  tree.erase(439);
  tree.erase(355);
  tree.erase(243);
  tree.erase(392);
  tree.erase(159);
  tree.erase(74);
  tree.erase(337);
  tree.erase(151);
  tree.erase(458);
  tree.erase(480);
  tree.erase(334);
  tree.erase(419);
  tree.erase(309);
  tree.erase(301);
  tree.erase(125);
  tree.erase(407);
  tree.erase(496);
  tree.erase(187);
  tree.erase(50);
  tree.erase(368);
  tree.erase(283);
  tree.erase(244);
  tree.erase(170);
  tree.erase(118);
  tree.erase(457);
  tree.erase(181);
  tree.erase(479);
  tree.erase(401);
  tree.erase(494);
  tree.erase(99);
  tree.erase(236);
  tree.erase(240);
  tree.erase(147);
  tree.erase(233);
  tree.erase(172);
  tree.erase(266);
  tree.erase(32);
  tree.erase(210);
  tree.erase(161);
  tree.erase(156);
  tree.erase(178);
  tree.erase(221);
  tree.erase(78);
  tree.erase(85);
  tree.erase(135);
  tree.erase(145);
  tree.erase(356);
  tree.erase(397);
  tree.erase(450);
  tree.erase(276);
  tree.erase(41);
  tree.erase(414);
  tree.erase(14);
  tree.erase(22);
  tree.erase(29);
  tree.erase(34);
  tree.erase(498);
  tree.erase(250);
  tree.erase(36);
  tree.erase(320);
  tree.erase(268);
  tree.erase(195);
  tree.erase(382);
  tree.erase(441);
  tree.erase(235);
  tree.erase(346);
  tree.erase(476);
  tree.erase(217);
  tree.erase(335);
  tree.erase(121);
  tree.erase(94);
  tree.erase(278);
  tree.erase(272);
  tree.erase(207);
  tree.erase(463);
  tree.erase(150);
  tree.erase(432);
  tree.erase(410);
  tree.erase(208);
  tree.erase(70);
  tree.erase(84);
  tree.erase(186);
  tree.erase(6);
  tree.erase(224);
  tree.erase(9);
  tree.erase(60);
  tree.erase(175);
  tree.erase(430);
  tree.erase(128);
  tree.erase(129);
  tree.erase(465);
  tree.erase(459);
  tree.erase(289);
  tree.erase(261);
  tree.erase(26);
  tree.erase(461);
  tree.erase(279);
  tree.erase(245);
  tree.erase(478);
  tree.erase(403);
  tree.erase(45);
  tree.erase(359);
  tree.erase(327);
  tree.erase(393);
  tree.erase(373);
  tree.erase(304);
  tree.erase(83);
  tree.erase(160);
  tree.erase(198);
  tree.erase(103);
  tree.erase(367);
  tree.erase(76);
  tree.erase(73);
  tree.erase(167);
  tree.erase(291);
  tree.erase(215);
  tree.erase(219);
  tree.erase(119);
  tree.erase(456);
  tree.erase(197);
  tree.erase(477);
  tree.erase(222);
  tree.erase(174);
  tree.erase(451);
  tree.erase(214);
  tree.erase(112);
  tree.erase(464);
  tree.erase(262);
  tree.erase(47);
  tree.erase(347);
  tree.erase(111);
  tree.erase(148);
  tree.erase(308);
  tree.erase(340);
  tree.erase(100);
  tree.erase(130);
  tree.erase(323);
  tree.erase(312);
  tree.erase(292);
  tree.erase(35);
  tree.erase(306);
  tree.erase(58);
  tree.erase(353);
  tree.erase(452);
  tree.erase(91);
  tree.erase(319);
  tree.erase(330);
  tree.erase(473);
  tree.erase(488);
  tree.erase(134);
  tree.erase(315);
  tree.erase(253);
  tree.erase(374);
  tree.erase(384);
  tree.erase(95);
  tree.erase(370);
  tree.erase(13);
  tree.erase(183);
  tree.erase(136);
  tree.erase(313);
  tree.erase(307);
  tree.erase(239);
  tree.erase(258);
  tree.erase(405);
  tree.erase(56);
  tree.erase(228);
  tree.erase(455);
  tree.erase(317);
  tree.erase(497);
  tree.erase(102);
  tree.erase(117);
  tree.erase(68);
  tree.erase(234);
  tree.erase(51);
  tree.erase(107);
  tree.erase(349);
  tree.erase(348);
  tree.erase(416);
  tree.erase(88);
  tree.erase(89);
  tree.erase(366);
  tree.erase(109);
  tree.erase(189);
  tree.erase(333);
  tree.erase(3);
  tree.erase(394);
  tree.erase(267);
  tree.erase(269);
  tree.erase(246);
  tree.erase(152);
  tree.erase(173);
  tree.erase(438);
  tree.erase(24);
  tree.erase(15);
  tree.erase(390);
  tree.erase(284);
  tree.erase(360);
  tree.erase(371);
  tree.erase(81);
  tree.erase(65);
  tree.erase(299);
  tree.erase(132);
  tree.erase(98);
  tree.erase(303);
  tree.erase(139);
  tree.erase(453);
  tree.erase(402);
  tree.erase(20);
  tree.erase(54);
  tree.erase(499);
  tree.erase(260);
  tree.erase(285);
  tree.erase(381);
  tree.erase(357);
  tree.erase(248);
  tree.erase(362);
  tree.erase(62);
  tree.erase(203);
  tree.erase(411);
  tree.erase(444);
  tree.erase(388);
  tree.erase(10);
  tree.erase(342);
  tree.erase(229);
  tree.erase(481);
  tree.erase(369);
  tree.erase(378);
  tree.erase(38);
  tree.erase(77);
  tree.erase(415);
  tree.erase(466);
  tree.erase(404);
  tree.erase(90);
  tree.erase(101);
  tree.erase(169);
  tree.erase(435);
  tree.erase(296);
  tree.erase(282);
  tree.erase(63);
  tree.erase(52);
  tree.erase(40);
  tree.erase(231);
  tree.erase(302);
  tree.erase(18);
  tree.erase(383);
  tree.erase(194);
  tree.erase(351);
  tree.erase(254);
  tree.erase(431);
  tree.erase(199);
  tree.erase(80);
  tree.erase(300);
  tree.erase(140);
  tree.erase(324);
  tree.erase(286);
  tree.erase(188);
  tree.erase(386);
  tree.erase(344);
  tree.erase(166);
  tree.erase(4);
  tree.erase(226);
  tree.erase(316);
  tree.erase(158);
  tree.erase(447);
  tree.erase(86);
  tree.erase(398);
  tree.erase(108);
  tree.erase(230);
  tree.erase(310);
  tree.erase(495);
  tree.erase(171);
  tree.erase(380);
  tree.erase(249);
  tree.erase(433);
  tree.erase(16);
  tree.erase(470);
  tree.erase(277);
  tree.erase(21);
  tree.erase(372);
  tree.erase(252);
  tree.erase(424);
  tree.erase(144);
  tree.erase(377);
  tree.erase(59);
  tree.erase(46);
  tree.erase(55);
  tree.erase(429);
  tree.erase(474);
  tree.erase(321);
  tree.erase(399);
  tree.erase(471);
  tree.erase(237);
  tree.erase(442);
  tree.erase(97);
  tree.erase(220);
  tree.erase(445);
  tree.erase(326);
  tree.erase(37);
  tree.erase(336);
  tree.erase(343);
  tree.erase(412);
  tree.erase(409);
  tree.erase(460);
  tree.erase(57);
  tree.erase(168);
  tree.erase(295);
  tree.erase(247);
  tree.erase(482);
  tree.erase(425);
  tree.erase(256);
  tree.erase(96);
  tree.erase(53);
  tree.erase(469);
  tree.erase(162);
  tree.erase(493);
  tree.erase(294);
  tree.erase(177);
  tree.erase(212);
  tree.erase(30);
  tree.erase(5);
  tree.erase(193);
  tree.erase(483);
  tree.erase(124);
  tree.erase(87);
  tree.erase(64);
  tree.erase(490);
  tree.erase(155);
  tree.erase(422);
  tree.erase(191);
  tree.erase(75);
  tree.erase(325);
  tree.erase(1);
  tree.erase(182);
  tree.erase(28);
  tree.erase(364);
  tree.erase(42);
  tree.erase(39);
  tree.erase(376);
  tree.erase(467);
  tree.erase(426);
  tree.erase(205);
  tree.erase(365);
  tree.erase(137);
  tree.erase(297);
  tree.erase(462);
  tree.erase(241);
  tree.erase(123);
  tree.erase(206);
  tree.erase(440);
  tree.erase(216);
  tree.erase(146);
  tree.erase(142);
  tree.erase(72);
  tree.erase(379);
  tree.erase(472);
  tree.erase(305);
  tree.erase(271);
  tree.erase(298);
  tree.erase(232);
  tree.erase(242);
  tree.erase(184);
  tree.erase(138);
  tree.erase(154);
  tree.erase(200);
  tree.erase(71);
  tree.erase(211);
  tree.erase(274);
  tree.erase(263);
  tree.erase(311);
  tree.erase(428);
  tree.erase(331);
  tree.erase(7);
  tree.erase(345);
  tree.erase(185);
  tree.erase(338);
  tree.erase(251);
  tree.erase(417);
  tree.erase(12);
  tree.erase(93);
  tree.erase(204);
  tree.erase(257);
  tree.erase(418);
  tree.erase(314);

  if (!tree.empty())
    return false;

  return true;
}

/*! @verifies PPL-SPEC-000619 Checks interleaved occupied and absent-key removals.
*/
bool
interleave_permuted_insertions_and_absent_key_erasures() {

  // Pseudo-random insertion and erases, pseudo-randomly interleaved.

  CO_Tree tree;

  tree.insert(172261, 5);
  tree.insert(690360, 5);
  tree.erase(228023);
  tree.erase(81);
  tree.erase(903190);
  tree.erase(618996);
  tree.erase(214677);
  tree.insert(730690, 5);
  tree.insert(764524, 5);
  tree.erase(349614);
  tree.insert(328205, 5);
  tree.insert(726312, 5);
  tree.insert(565100, 5);
  tree.insert(602726, 5);
  tree.insert(204916, 5);
  tree.insert(325578, 5);
  tree.erase(528946);
  tree.insert(302647, 5);
  tree.insert(799051, 5);
  tree.insert(799631, 5);
  tree.erase(830857);
  tree.erase(541312);
  tree.insert(439214, 5);
  tree.erase(193512);
  tree.insert(14412, 5);
  tree.erase(909610);
  tree.erase(966189);
  tree.insert(806355, 5);
  tree.erase(356620);
  tree.erase(198987);
  tree.insert(498338, 5);
  tree.insert(487770, 5);
  tree.insert(56856, 5);
  tree.erase(300606);
  tree.insert(125849, 5);
  tree.erase(107205);
  tree.erase(35217);
  tree.insert(34945, 5);
  tree.erase(436873);
  tree.insert(710873, 5);
  tree.erase(804289);
  tree.erase(826607);
  tree.insert(772757, 5);
  tree.insert(334471, 5);
  tree.erase(591100);
  tree.erase(723618);
  tree.insert(58025, 5);
  tree.insert(633074, 5);
  tree.erase(518157);
  tree.erase(3493);
  tree.insert(550270, 5);
  tree.erase(633417);
  tree.erase(275569);
  tree.erase(92622);
  tree.insert(413173, 5);
  tree.erase(196431);
  tree.insert(456682, 5);
  tree.insert(504292, 5);
  tree.erase(205057);
  tree.erase(391521);
  tree.erase(888574);
  tree.erase(401947);
  tree.erase(359231);
  tree.erase(610537);
  tree.insert(485054, 5);
  tree.insert(554098, 5);
  tree.erase(241081);
  tree.insert(653516, 5);
  tree.insert(372231, 5);
  tree.erase(261796);
  tree.insert(582338, 5);
  tree.insert(519218, 5);
  tree.erase(513970);
  tree.insert(784812, 5);
  tree.erase(894977);
  tree.erase(31536);
  tree.insert(324176, 5);
  tree.erase(279207);
  tree.erase(984857);
  tree.insert(593499, 5);
  tree.erase(20127);
  tree.insert(505236, 5);
  tree.insert(367818, 5);
  tree.erase(810563);
  tree.erase(421244);
  tree.erase(41805);
  tree.insert(563291, 5);
  tree.erase(558955);
  tree.insert(133589, 5);
  tree.insert(828993, 5);
  tree.insert(552805, 5);
  tree.insert(844822, 5);
  tree.insert(326717, 5);
  tree.insert(593093, 5);
  tree.insert(530126, 5);
  tree.erase(781486);
  tree.erase(850543);
  tree.insert(327814, 5);
  tree.erase(478179);
  tree.erase(474762);
  tree.erase(727088);
  tree.erase(935710);
  tree.insert(110294, 5);
  tree.erase(400346);
  tree.erase(871137);
  tree.erase(305153);
  tree.erase(122573);
  tree.insert(300925, 5);
  tree.erase(306710);
  tree.insert(277217, 5);
  tree.insert(596963, 5);
  tree.erase(387090);
  tree.insert(378130, 5);
  tree.insert(698571, 5);
  tree.erase(369633);
  tree.erase(304789);
  tree.erase(722604);
  tree.erase(419805);
  tree.insert(767868, 5);
  tree.erase(109485);
  tree.insert(82195, 5);
  tree.erase(62949);
  tree.insert(80967, 5);
  tree.insert(686763, 5);
  tree.erase(290596);
  tree.erase(740865);
  tree.insert(539036, 5);
  tree.erase(367770);
  tree.insert(359211, 5);
  tree.insert(322532, 5);
  tree.insert(272379, 5);
  tree.erase(858270);
  tree.insert(384172, 5);
  tree.erase(344234);
  tree.insert(647283, 5);
  tree.insert(307398, 5);
  tree.insert(901063, 5);
  tree.erase(966950);
  tree.insert(250573, 5);
  tree.insert(886059, 5);
  tree.insert(134047, 5);
  tree.insert(945082, 5);
  tree.erase(271232);
  tree.insert(622954, 5);
  tree.erase(411898);
  tree.insert(875640, 5);
  tree.insert(89159, 5);
  tree.insert(679262, 5);
  tree.erase(561041);
  tree.insert(141723, 5);
  tree.insert(26272, 5);
  tree.insert(454154, 5);
  tree.erase(335821);
  tree.erase(909365);
  tree.erase(591171);
  tree.insert(160269, 5);
  tree.insert(938701, 5);
  tree.erase(914653);
  tree.erase(450907);
  tree.erase(356728);
  tree.insert(515797, 5);
  tree.insert(547084, 5);
  tree.insert(515334, 5);
  tree.insert(110991, 5);
  tree.insert(798898, 5);
  tree.erase(801052);
  tree.erase(218189);
  tree.erase(752506);
  tree.insert(709016, 5);
  tree.insert(173109, 5);
  tree.erase(490000);
  tree.insert(58109, 5);
  tree.erase(955081);
  tree.insert(671338, 5);
  tree.erase(59426);
  tree.erase(785147);
  tree.erase(776787);
  tree.erase(696532);
  tree.insert(591281, 5);
  tree.erase(884850);
  tree.erase(576590);
  tree.insert(215350, 5);
  tree.erase(973813);
  tree.erase(381494);
  tree.erase(146081);
  tree.erase(15720);
  tree.erase(887982);
  tree.erase(97487);
  tree.erase(79296);
  tree.erase(765404);
  tree.insert(796892, 5);
  tree.erase(230297);
  tree.insert(399134, 5);
  tree.erase(898506);
  tree.erase(767057);
  tree.insert(380595, 5);
  tree.erase(501962);
  tree.erase(687483);
  tree.insert(80154, 5);
  tree.erase(191309);
  tree.erase(139932);
  tree.insert(895021, 5);
  tree.insert(313563, 5);
  tree.insert(903682, 5);
  tree.erase(277685);
  tree.insert(564285, 5);
  tree.insert(735990, 5);
  tree.erase(197314);
  tree.insert(754116, 5);
  tree.insert(641892, 5);
  tree.erase(395528);
  tree.erase(897525);
  tree.insert(651136, 5);
  tree.insert(889618, 5);
  tree.erase(170337);
  tree.insert(506582, 5);
  tree.erase(804310);
  tree.erase(370888);
  tree.erase(426815);
  tree.insert(543437, 5);
  tree.erase(460008);
  tree.insert(811783, 5);
  tree.insert(418657, 5);
  tree.erase(363827);
  tree.insert(621269, 5);
  tree.erase(726651);
  tree.erase(60910);
  tree.insert(430639, 5);
  tree.insert(241888, 5);
  tree.insert(992393, 5);
  tree.erase(433890);
  tree.insert(755199, 5);
  tree.insert(416931, 5);
  tree.erase(388777);
  tree.erase(400657);
  tree.insert(580952, 5);
  tree.erase(72641);
  tree.erase(89368);
  tree.insert(918184, 5);
  tree.erase(696776);
  tree.erase(975266);
  tree.insert(588954, 5);
  tree.insert(80308, 5);
  tree.erase(297278);
  tree.erase(372555);
  tree.insert(250774, 5);
  tree.erase(305000);
  tree.erase(560997);
  tree.erase(648412);
  tree.erase(598382);
  tree.erase(914693);
  tree.insert(942439, 5);
  tree.insert(88421, 5);
  tree.erase(994985);
  tree.erase(1354);
  tree.erase(578762);
  tree.insert(631541, 5);
  tree.insert(561852, 5);
  tree.insert(703662, 5);
  tree.insert(550399, 5);
  tree.erase(665154);
  tree.erase(399015);
  tree.insert(839851, 5);
  tree.insert(724790, 5);
  tree.erase(942491);
  tree.insert(570037, 5);
  tree.erase(18859);
  tree.insert(360871, 5);
  tree.insert(576987, 5);
  tree.insert(146590, 5);
  tree.erase(563970);
  tree.insert(587665, 5);
  tree.erase(893069);
  tree.erase(907361);
  tree.erase(41351);
  tree.insert(189300, 5);
  tree.insert(291638, 5);
  tree.erase(709364);
  tree.erase(581032);
  tree.insert(136104, 5);
  tree.erase(273679);
  tree.erase(413412);
  tree.insert(734969, 5);
  tree.insert(916170, 5);
  tree.insert(162844, 5);
  tree.insert(406649, 5);
  tree.insert(304465, 5);
  tree.insert(922326, 5);
  tree.insert(660183, 5);
  tree.erase(826969);
  tree.erase(320152);
  tree.erase(924393);
  tree.insert(637289, 5);
  tree.erase(259631);
  tree.erase(584264);
  tree.erase(774548);
  tree.erase(101877);
  tree.erase(666833);
  tree.insert(994949, 5);
  tree.erase(665155);
  tree.erase(678468);
  tree.insert(400960, 5);
  tree.erase(98823);
  tree.insert(213171, 5);
  tree.insert(185677, 5);
  tree.insert(493245, 5);
  tree.erase(572761);
  tree.insert(150323, 5);
  tree.insert(84100, 5);
  tree.insert(461075, 5);
  tree.insert(322042, 5);
  tree.insert(42659, 5);
  tree.erase(456289);
  tree.insert(293469, 5);
  tree.insert(841551, 5);
  tree.insert(125383, 5);
  tree.erase(63133);
  tree.erase(19304);
  tree.insert(365981, 5);
  tree.erase(953666);
  tree.erase(788967);
  tree.insert(90192, 5);
  tree.erase(380902);
  tree.insert(88131, 5);
  tree.insert(683174, 5);
  tree.erase(649718);
  tree.insert(301183, 5);
  tree.erase(945487);
  tree.insert(434573, 5);
  tree.erase(725062);
  tree.erase(713933);
  tree.erase(312496);
  tree.insert(893141, 5);
  tree.erase(971726);
  tree.insert(596980, 5);
  tree.erase(843485);
  tree.insert(372305, 5);
  tree.insert(264029, 5);
  tree.erase(206898);
  tree.insert(734562, 5);
  tree.insert(417719, 5);
  tree.insert(411641, 5);
  tree.insert(593010, 5);
  tree.insert(992726, 5);
  tree.erase(628789);
  tree.insert(303708, 5);
  tree.erase(600938);
  tree.erase(152493);
  tree.erase(980710);
  tree.insert(785905, 5);
  tree.insert(49613, 5);
  tree.erase(963638);
  tree.insert(79421, 5);
  tree.erase(207829);
  tree.erase(96180);
  tree.erase(209095);
  tree.erase(843024);
  tree.insert(749154, 5);
  tree.insert(10569, 5);
  tree.insert(979969, 5);
  tree.insert(492373, 5);
  tree.insert(498433, 5);
  tree.erase(932587);
  tree.erase(620094);
  tree.erase(291499);
  tree.erase(7339);
  tree.insert(551742, 5);
  tree.insert(312086, 5);
  tree.erase(231349);
  tree.erase(950186);
  tree.erase(495011);
  tree.insert(874133, 5);
  tree.erase(812722);
  tree.erase(806773);
  tree.erase(881519);
  tree.insert(495354, 5);
  tree.insert(103124, 5);
  tree.erase(16259);
  tree.erase(677418);
  tree.erase(981712);
  tree.erase(558705);
  tree.insert(342733, 5);
  tree.erase(992734);
  tree.erase(774315);
  tree.erase(691087);
  tree.erase(100669);
  tree.insert(916487, 5);
  tree.insert(556837, 5);
  tree.insert(598089, 5);
  tree.insert(585205, 5);
  tree.insert(666704, 5);
  tree.erase(402557);
  tree.erase(623403);
  tree.insert(321892, 5);
  tree.erase(571522);
  tree.erase(302443);
  tree.erase(325361);
  tree.insert(273378, 5);
  tree.erase(332700);
  tree.erase(574882);
  tree.erase(804899);
  tree.erase(242589);
  tree.insert(650353, 5);
  tree.insert(966948, 5);
  tree.insert(163036, 5);
  tree.insert(277107, 5);
  tree.insert(665417, 5);
  tree.insert(115921, 5);
  tree.insert(98480, 5);
  tree.insert(105994, 5);
  tree.insert(774123, 5);
  tree.erase(832933);
  tree.insert(86317, 5);
  tree.insert(933931, 5);
  tree.erase(186709);
  tree.erase(959156);
  tree.insert(217069, 5);
  tree.erase(712995);
  tree.insert(1171, 5);
  tree.erase(148569);
  tree.erase(264801);
  tree.insert(26652, 5);
  tree.erase(105340);
  tree.erase(251743);
  tree.insert(613091, 5);
  tree.erase(906527);
  tree.insert(798878, 5);
  tree.insert(3050, 5);
  tree.insert(362124, 5);
  tree.erase(304213);
  tree.insert(478499, 5);
  tree.insert(56794, 5);
  tree.insert(465115, 5);
  tree.erase(79342);
  tree.erase(482437);
  tree.erase(663198);
  tree.insert(169939, 5);
  tree.insert(226513, 5);
  tree.erase(865128);
  tree.erase(511804);
  tree.erase(352346);
  tree.erase(898138);
  tree.erase(190495);
  tree.insert(36421, 5);
  tree.insert(387226, 5);
  tree.insert(134158, 5);
  tree.erase(120356);
  tree.insert(77645, 5);
  tree.insert(993446, 5);
  tree.erase(568111);
  tree.erase(417603);
  tree.erase(255825);
  tree.insert(470216, 5);
  tree.erase(379174);
  tree.insert(960596, 5);
  tree.insert(846267, 5);
  tree.insert(342013, 5);
  tree.erase(980519);
  tree.insert(194650, 5);
  tree.insert(117832, 5);
  tree.insert(390279, 5);
  tree.insert(963953, 5);
  tree.erase(959295);
  tree.insert(96107, 5);
  tree.erase(714937);
  tree.insert(944976, 5);
  tree.insert(444584, 5);
  tree.erase(720083);
  tree.insert(199492, 5);
  tree.erase(766496);
  tree.insert(22939, 5);
  tree.erase(505735);
  tree.insert(389873, 5);
  tree.insert(930164, 5);
  tree.erase(52251);
  tree.erase(682751);
  tree.insert(816339, 5);
  tree.insert(953165, 5);
  tree.insert(688302, 5);
  tree.erase(761079);
  tree.erase(262547);
  tree.erase(568484);
  tree.erase(939561);
  tree.erase(621931);
  tree.erase(420528);
  tree.erase(815494);
  tree.erase(517543);
  tree.erase(841123);
  tree.insert(840187, 5);
  tree.erase(524643);
  tree.insert(851988, 5);
  tree.insert(851320, 5);
  tree.insert(854098, 5);
  tree.insert(993018, 5);
  tree.insert(886463, 5);
  tree.insert(494695, 5);
  tree.insert(976505, 5);
  tree.erase(856142);
  tree.insert(868098, 5);
  tree.erase(571472);

  return true;
}

/*! @verifies PPL-SPEC-000618 Checks occupied/end hints during insertion.
    @verifies PPL-SPEC-000620 Checks iterator erasure returns the following stored key.
*/
bool
hinted_insertions_and_erasures_return_the_next_key() {

  CO_Tree tree;

  CO_Tree::iterator itr = tree.end();

  itr = tree.insert(itr, 1, Coefficient(10));

  itr = tree.end();

  itr = tree.insert(itr, 2, 0);
  itr = tree.insert(itr, 2, 0);
  itr = tree.insert(itr, 4, 0);
  itr = tree.insert(itr, 6, 0);
  itr = tree.insert(itr, 8, 0);
  itr = tree.insert(itr, 10, 0);
  itr = tree.insert(itr, 12, 0);

  if (itr.index() != 12)
    return false;

  --itr;
  --itr;

  itr = tree.insert(itr, 5, 0);
  itr = tree.erase(itr);

  if (itr.index() != 6)
    return false;

  itr = tree.insert(itr, 5, 0);
  itr = tree.erase(itr);

  if (itr.index() != 6)
    return false;

  return true;
}

/*! @verifies PPL-SPEC-000621 Checks removal of the sole coordinate.
    @verifies PPL-SPEC-000622 Checks empty and nonempty suffix addition preserves preceding keys.
*/
bool
increasing_a_key_suffix_preserves_the_prefix() {

  CO_Tree tree;

  tree.insert(1, 10);

  tree.erase_element_and_shift_left(1);

  if (!tree.empty())
    return false;

  tree.increase_keys_from(1, 5);

  if (!tree.empty())
    return false;

  tree.insert(1, 0);
  tree.insert(2, 0);
  tree.insert(3, 0);
  tree.insert(4, 0);

  tree.increase_keys_from(2, 5);

  CO_Tree::iterator itr = tree.begin();

  if (itr.index() != 1)
    return false;

  ++itr;

  if (itr.index() != 7)
    return false;

  ++itr;

  if (itr.index() != 8)
    return false;

  ++itr;

  if (itr.index() != 9)
    return false;

  ++itr;

  if (itr != tree.end())
    return false;

  return true;
}

/*! @verifies PPL-SPEC-000605 Checks clear produces an empty reusable owner.
    @verifies PPL-SPEC-000610 Checks const lookup after clear.
    @verifies PPL-SPEC-000612 Checks mutable/const hinted lookup after clear.
    @verifies PPL-SPEC-000619 Checks absent erasure after clear.
*/
bool
cleared_tree_searches_and_erasures_return_end() {

  CO_Tree tree;

  tree.insert(1, 10);
  tree.insert(2, 10);
  tree.insert(3, 10);

  tree.clear();

  if (!tree.empty())
    return false;

  if (tree.erase(1) != tree.end())
    return false;

  CO_Tree::iterator itr = tree.end();

  if (tree.bisect_near(itr, 1) != tree.end())
    return false;

  CO_Tree::const_iterator citr = tree.cend();

  if (tree.bisect_near(citr, 1) != tree.cend())
    return false;

  if (static_cast<const CO_Tree&>(tree).bisect(1) != tree.end())
    return false;

  return true;
}

/*! @verifies PPL-SPEC-000612 Checks lower exact keys found from later hints.
*/
bool
nearby_bisection_moves_to_lower_exact_keys() {

  CO_Tree tree;

  tree.insert(2, 10);
  tree.insert(2, 10);
  tree.insert(4, 10);
  tree.insert(6, 10);
  tree.insert(8, 10);
  tree.insert(10, 10);
  tree.insert(12, 10);
  tree.insert(14, 10);

  CO_Tree::iterator itr;

  itr = tree.bisect(12);

  if (itr.index() != 12)
    return false;

  itr = tree.bisect_near(itr, 4);

  if (itr.index() != 4)
    return false;

  itr = tree.bisect(12);
  itr = tree.bisect_near(itr, 10);

  if (itr.index() != 10)
    return false;

  return true;
}

/*! @verifies PPL-SPEC-000602 Checks initially empty observations.
    @verifies PPL-SPEC-000609 Checks both empty iterator ranges.
*/
bool
searching_and_erasing_an_empty_tree_is_safe() {

  // Iterating on an empty tree.

  CO_Tree tree;

  if (tree.begin() != tree.end())
    return false;

  if (tree.cbegin() != tree.cend())
    return false;

  tree.erase(1);
  tree.bisect(1);
  static_cast<const CO_Tree&>(tree).bisect(1);

  return true;
}

/*! @verifies PPL-SPEC-000606 Checks swapped mutable/const positions.
    @verifies PPL-SPEC-000607 Checks the corresponding keys and coefficients.
*/
bool
swapping_mutable_and_const_iterators_preserves_values() {

  // Test iterator::swap(), const_iterator::swap(),
  // iterator::operator*() and const_iterator::operator*().

  CO_Tree tree;

  tree.insert(1, 1);
  tree.insert(2, 2);

  CO_Tree::iterator itr1 = tree.bisect(1);
  CO_Tree::iterator itr2 = tree.bisect(2);

  swap(itr1, itr2);

  if (itr2.index() != 1)
    return false;

  if (*itr2 != 1)
    return false;

  if (itr1.index() != 2)
    return false;

  if (*itr1 != 2)
    return false;

  CO_Tree::const_iterator itr3 = tree.bisect(1);
  CO_Tree::const_iterator itr4 = tree.bisect(2);

  swap(itr3, itr4);

  if (itr4.index() != 1)
    return false;

  if (*itr4 != 1)
    return false;

  if (itr3.index() != 2)
    return false;

  if (*itr3 != 2)
    return false;

  return true;
}

/*! @verifies PPL-SPEC-000608 Checks mutable/const postfix movement through ordered entries.
*/
bool
postfix_iterator_steps_follow_key_order() {

  // Test iterators' and const_iterators' postfix increment and decrement
  // operators.

  CO_Tree tree;

  tree.insert(1, 0);
  tree.insert(2, 0);
  tree.insert(3, 0);

  CO_Tree::iterator itr = tree.bisect(1);

  itr++;

  if (itr.index() != 2)
    return false;

  itr++;

  if (itr.index() != 3)
    return false;

  itr--;

  if (itr.index() != 2)
    return false;

  itr--;

  if (itr.index() != 1)
    return false;

  CO_Tree::const_iterator itr2 = tree.bisect(1);

  itr2++;

  if (itr2.index() != 2)
    return false;

  itr2++;

  if (itr2.index() != 3)
    return false;

  itr2--;

  if (itr2.index() != 2)
    return false;

  itr2--;

  if (itr2.index() != 1)
    return false;

  return true;
}

/*! @verifies PPL-SPEC-000603 Checks empty copying/assignment and later reuse.
    @verifies PPL-SPEC-000605 Checks swapped and cleared empty owners.
    @verifies PPL-SPEC-000609 Checks cached ends remain usable after owner changes.
*/
bool
empty_copy_assignment_swap_and_reuse_preserve_iterator_caches() {
  CO_Tree empty;
  CO_Tree copy(empty);
  if (!has_empty_iterators(copy))
    return false;

  CO_Tree tree;
  tree.insert(3, 5);
  tree = empty;
  if (!has_empty_iterators(tree))
    return false;

  tree.m_swap(copy);
  if (!has_empty_iterators(tree) || !has_empty_iterators(copy))
    return false;

  tree.insert(3, 5);
  tree.m_swap(copy);
  if (!has_empty_iterators(tree) || copy.size() != 1
      || copy.begin().index() != 3 || *copy.begin() != 5)
    return false;

  copy.clear();
  if (!has_empty_iterators(copy))
    return false;

  // Reusing a cleared tree must give traversable iterators again.
  copy.insert(7, 11);
  CO_Tree::iterator i = copy.begin();
  CO_Tree::const_iterator ci = copy.cbegin();
  if (i.index() != 7 || *i != 11 || ci.index() != 7 || *ci != 11)
    return false;
  if (++i != copy.end() || ++ci != copy.cend())
    return false;
  if ((--i).index() != 7 || (--ci).index() != 7)
    return false;

  copy.erase(7);
  return has_empty_iterators(copy);
}

/*! @verifies PPL-SPEC-000617 Checks coefficient values through growth and compaction.
    @verifies PPL-SPEC-000619 Checks survivor limb owners through erasure and shrinkage.
*/
bool
growth_compaction_and_shrink_preserve_coefficient_limb_ownership() {
  // Exercise growth, compaction, redistribution, erasure paths and shrinking
  // with independently owned coefficients. Surviving values must retain
  // their GMP limb buffers: even a correct but unnecessary deep copy fails
  // this check. The middle phases reuse holes while other values stay live.
  const unsigned count = 257;
  std::vector<Coefficient> values(count);
  for (unsigned k = 0; k != count; ++k) {
    if (k % 5 == 0)
      continue;
    values[k] = k % 61 + 1;
#if PPL_COEFFICIENT_BITS == 0
    mpz_mul_2exp(values[k].get_mpz_t(), values[k].get_mpz_t(), 1024 + 17*k);
#endif
    if (k % 2 != 0)
      neg_assign(values[k]);
  }

  for (unsigned order = 0; order != 3; ++order) {
    CO_Tree tree;
    std::vector<bool> present(count, false);
    unsigned expected_size = 0;
#if PPL_COEFFICIENT_BITS == 0
    std::vector<const mp_limb_t*> limbs(count, nullptr);
#endif
    for (unsigned phase = 0; phase != 4; ++phase) {
      const bool inserting = phase % 2 == 0;
      for (unsigned n = 0; n != count; ++n) {
        const unsigned k = inserting
          ? (order == 0 ? n : order == 1 ? count - 1 - n : (97*n) % count)
          : (order == 0 ? (53*n) % count : order == 1 ? n : count - 1 - n);
        if ((phase == 1 || phase == 2) && k % 2 != 0)
          continue;
        if (inserting) {
          tree.insert(k, values[k]);
#if PPL_COEFFICIENT_BITS == 0
          Coefficient& value = *tree.bisect(k);
          if (values[k] == 0) {
            // Also transfer zeros that still own a previously allocated
            // buffer; checking only nonzero values would miss these owners.
            value = values[k + 1];
            value = 0;
          }
          limbs[k] = mpz_limbs_read(value.get_mpz_t());
#endif
          ++expected_size;
        }
        else {
          tree.erase(k);
          --expected_size;
        }
        present[k] = inserting;

        CO_Tree::const_iterator i = tree.begin();
        for (unsigned j = 0; j != count; ++j) {
          if (!present[j])
            continue;
          if (i == tree.end() || i.index() != j || *i != values[j]) {
            nout << "value changed during relocation: order=" << order
                 << ", phase=" << phase << ", key=" << k << endl;
            return false;
          }
#if PPL_COEFFICIENT_BITS == 0
          if (mpz_limbs_read((*i).get_mpz_t()) != limbs[j]) {
            nout << "limb buffer changed during relocation: order=" << order
                 << ", phase=" << phase << ", key=" << k << endl;
            return false;
          }
#endif
          ++i;
        }
        if (i != tree.end() || tree.size() != expected_size)
          return false;
      }
    }
    if (!has_empty_iterators(tree))
      return false;
  }
  return true;
}


// A separate ordered dictionary checks values, explicit stored zeroes, and
// both traversal directions after every structural update.
/*!
  @verifies PPL-SPEC-000604
  @verifies PPL-SPEC-000609
*/
using Dictionary = std::map<dimension_type, Coefficient>;

/*!
  @verifies PPL-SPEC-000604
  @verifies PPL-SPEC-000609
*/
bool
has_dictionary(CO_Tree& tree, const Dictionary& expected) {
  if (tree.size() != expected.size() || tree.empty() != expected.empty())
    return false;
  const CO_Tree& view = tree;
  auto e = expected.begin();
  auto i = tree.begin();
  auto c = view.cbegin();
  for (; e != expected.end(); ++e, ++i, ++c) {
    if (i == tree.end() || c == view.cend()
        || i.index() != e->first || c.index() != e->first
        || *i != e->second || *c != e->second)
      return false;
    const CO_Tree::const_iterator converted = i;
    if (converted != c)
      return false;
  }
  if (i != tree.end() || c != view.cend())
    return false;
  auto r = expected.rbegin();
  auto back = view.cend();
  for (; r != expected.rend(); ++r) {
    --back;
    if (back.index() != r->first || *back != r->second)
      return false;
  }
  return expected.empty() || back == view.cbegin();
}

/*!
  @verifies PPL-SPEC-000617
  @verifies PPL-SPEC-000619
  @verifies PPL-SPEC-000620
*/
bool
is_dictionary_successor(const CO_Tree::iterator& i, const CO_Tree& tree,
                        const Dictionary& expected, dimension_type key) {
  const auto e = expected.upper_bound(key);
  const CO_Tree::const_iterator converted = i;
  return e == expected.end() ? converted == tree.end()
    : converted != tree.end() && i.index() == e->first && *i == e->second;
}

/*! @verifies PPL-SPEC-000616 Checks default insertion against independent map values.
    @verifies PPL-SPEC-000617 Checks explicit creation and replacement.
    @verifies PPL-SPEC-000618 Checks hinted creation and replacement.
*/
bool
dictionary_insert_overwrite_and_hints() {
  CO_Tree tree;
  Dictionary expected;
  for (dimension_type key : {8, 2, 14, 5, 0, 11, 17}) {
    const Coefficient value = Coefficient(key) - 8;
    const auto i = tree.insert(tree.end(), key, value);
    expected[key] = value;
    if (i.index() != key || *i != value || !has_dictionary(tree, expected))
      return false;
  }
  // Inserting a key without data preserves its existing value; explicit data
  // replaces it. Fresh hints are acquired after each invalidating insertion.
  const auto existing = tree.insert(tree.begin(), 14);
  if (*existing != 6)
    return false;
  tree.insert(tree.begin(), 14, Coefficient(-9));
  expected[14] = -9;
  tree.insert(tree.end(), 4);
  expected[4] = 0;
  tree.insert(tree.begin(), 8, Coefficient(0));
  expected[8] = 0;
  return has_dictionary(tree, expected);
}

/*! @verifies PPL-SPEC-000619 Checks key erasure and exact strict successors.
    @verifies PPL-SPEC-000620 Checks occupied iterator erasure and exact strict successors.
*/
bool
dictionary_erase_successors_and_holes() {
  CO_Tree tree;
  Dictionary expected;
  for (dimension_type key : {1, 4, 7, 10, 13}) {
    tree.insert(key, Coefficient(key + 1));
    expected[key] = key + 1;
  }
  for (dimension_type key : {0, 7, 8, 13, 1, 4, 10, 20}) {
    const auto next = tree.erase(key);
    expected.erase(key);
    if (!is_dictionary_successor(next, tree, expected, key)
        || !has_dictionary(tree, expected))
      return false;
  }
  tree.insert(3, Coefficient(-2));
  tree.insert(6, Coefficient(5));
  const auto next = tree.erase(tree.begin());
  expected = {{6, Coefficient(5)}};
  if (!is_dictionary_successor(next, tree, expected, 3)
      || !has_dictionary(tree, expected))
    return false;
  tree.erase(tree.begin());
  return has_empty_iterators(tree);
}

/*! @verifies PPL-SPEC-000621 Checks remove/decrement coordinate histories.
    @verifies PPL-SPEC-000622 Checks suffix-addition histories.
    @verifies PPL-SPEC-000623 Checks fast left-gap key replacement.
*/
bool
dictionary_key_shift_history() {
  CO_Tree tree;
  Dictionary expected = {{1, Coefficient(2)}, {4, Coefficient(-3)},
                         {7, Coefficient(0)}, {10, Coefficient(5)}};
  for (const auto& e : expected)
    tree.insert(e.first, e.second);
  tree.increase_keys_from(4, 3);
  expected = {{1, Coefficient(2)}, {7, Coefficient(-3)},
              {10, Coefficient(0)}, {13, Coefficient(5)}};
  if (!has_dictionary(tree, expected))
    return false;
  // Erasing a hole still shifts all larger keys by one.
  tree.erase_element_and_shift_left(6);
  expected = {{1, Coefficient(2)}, {6, Coefficient(-3)},
              {9, Coefficient(0)}, {12, Coefficient(5)}};
  if (!has_dictionary(tree, expected))
    return false;
  tree.erase_element_and_shift_left(9);
  expected = {{1, Coefficient(2)}, {6, Coefficient(-3)},
              {11, Coefficient(5)}};
  if (!has_dictionary(tree, expected))
    return false;
  auto moved = tree.bisect(6);
  if (moved.index() != 6)
    return false;
  tree.fast_shift(3, moved);
  expected = {{1, Coefficient(2)}, {3, Coefficient(-3)},
              {11, Coefficient(5)}};
  return moved.index() == 3 && *moved == -3
    && has_dictionary(tree, expected);
}

/*!
  @verifies PPL-SPEC-000610
  @verifies PPL-SPEC-000611
  @verifies PPL-SPEC-000612
  @verifies PPL-SPEC-000621
  @verifies PPL-SPEC-000622
  @verifies PPL-SPEC-000623
*/
bool
is_adjacent_key(dimension_type actual, const Dictionary& expected,
                dimension_type key) {
  const auto upper = expected.lower_bound(key);
  if (upper != expected.end() && upper->first == key)
    return actual == key;
  if (upper != expected.end() && upper->first == actual)
    return true;
  if (upper != expected.begin()) {
    auto lower = upper;
    --lower;
    return lower->first == actual;
  }
  return false;
}

/*! @verifies PPL-SPEC-000610 Checks whole-tree exact/adjacent candidates.
    @verifies PPL-SPEC-000611 Checks candidates in inclusive windows.
    @verifies PPL-SPEC-000612 Checks valid hints retain whole-tree candidate semantics.
*/
bool
dictionary_nearest_and_window_queries() {
  CO_Tree tree;
  const Dictionary expected = {{2, Coefficient(4)}, {5, Coefficient(-1)},
                               {9, Coefficient(0)}, {15, Coefficient(7)},
                               {22, Coefficient(-8)}};
  for (const auto& e : expected)
    tree.insert(e.first, e.second);
  const CO_Tree& view = tree;
  // Missing keys may choose either neighboring stored element. The contract
  // does not prescribe the lower_bound choice.
  for (dimension_type key : {0, 2, 3, 5, 8, 9, 14, 15, 21, 22, 25}) {
    const auto a = tree.bisect(key);
    const auto b = view.bisect(key);
    const auto c = tree.bisect_near(tree.end(), key);
    const auto d = view.bisect_near(view.end(), key);
    if (!is_adjacent_key(a.index(), expected, key)
        || !is_adjacent_key(b.index(), expected, key)
        || !is_adjacent_key(c.index(), expected, key)
        || !is_adjacent_key(d.index(), expected, key))
      return false;
  }
  const auto first = tree.bisect(5);
  const auto last = tree.bisect(15);
  const Dictionary window = {{5, Coefficient(-1)}, {9, Coefficient(0)},
                             {15, Coefficient(7)}};
  for (dimension_type key : {5, 6, 9, 12, 15}) {
    const auto a = tree.bisect_in(first, last, key);
    const auto b = view.bisect_in(CO_Tree::const_iterator(first),
                                 CO_Tree::const_iterator(last), key);
    if (!is_adjacent_key(a.index(), window, key)
        || !is_adjacent_key(b.index(), window, key))
      return false;
  }
  return has_dictionary(tree, expected);
}

/*! @verifies PPL-SPEC-000617 Checks independently modeled values through growth and compaction.
    @verifies PPL-SPEC-000619 Checks removal histories preserve every surviving association.
*/
bool
dictionary_growth_and_compaction_history() {
  CO_Tree tree;
  Dictionary expected;
  // A fixed permutation produces both interior and exterior insertions.
  for (dimension_type step = 0; step < 37; ++step) {
    const dimension_type key = 3 * ((17 * step) % 37);
    const Coefficient value = Coefficient(step) - 18;
    tree.insert(key, value);
    expected[key] = value;
    if (!has_dictionary(tree, expected))
      return false;
  }
  for (dimension_type residue : {1, 0, 2}) {
    for (dimension_type step = residue; step < 37; step += 3) {
      const dimension_type key = 3 * step;
      const auto next = tree.erase(key);
      expected.erase(key);
      if (!is_dictionary_successor(next, tree, expected, key)
          || !has_dictionary(tree, expected))
        return false;
    }
  }
  tree.insert(0, Coefficient(12));
  expected[0] = 12;
  return has_dictionary(tree, expected);
}

/*! @verifies PPL-SPEC-000603 Checks independent copied and assigned maps.
    @verifies PPL-SPEC-000604 Checks complete and prefix counted-range copies.
    @verifies PPL-SPEC-000605 Checks complete-owner swap and clear histories.
*/
bool
dictionary_copy_swap_and_clear_history() {
  CO_Tree original;
  const Dictionary values = {{0, Coefficient(-7)}, {3, Coefficient(0)},
                             {8, Coefficient(11)}, {20, Coefficient(2)}};
  for (const auto& e : values)
    original.insert(e.first, e.second);
  const CO_Tree& source = original;
  CO_Tree copied(source.cbegin(), source.size());
  CO_Tree prefix(source.cbegin(), 2);
  const Dictionary first_two = {{0, Coefficient(-7)}, {3, Coefficient(0)}};
  if (!has_dictionary(copied, values) || !has_dictionary(prefix, first_two))
    return false;
  CO_Tree assigned;
  assigned = copied;
  copied.erase(8);
  const Dictionary shortened = {{0, Coefficient(-7)}, {3, Coefficient(0)},
                                {20, Coefficient(2)}};
  if (!has_dictionary(copied, shortened)
      || !has_dictionary(original, values)
      || !has_dictionary(assigned, values))
    return false;
  swap(prefix, assigned);
  if (!has_dictionary(prefix, values) || !has_dictionary(assigned, first_two))
    return false;
  prefix.clear();
  prefix = assigned;
  CO_Tree empty;
  swap(empty, prefix);
  return has_empty_iterators(prefix) && has_dictionary(empty, first_two)
    && has_dictionary(original, values);
}


// Exercise self-row references across actual insertion/rebalancing rather
// than supplying an independent coefficient object to every insert.
/*! @verifies PPL-SPEC-000617 Checks borrowed coefficient insertion across layout changes.
    @verifies PPL-SPEC-000618 Checks borrowed coefficients through hinted insertion.
*/
bool
dictionary_alias_insertions_across_layout_changes() {
  for (dimension_type count : {2, 3, 6, 7, 14, 15, 28, 29}) {
    for (unsigned position = 0; position != 3; ++position) {
      CO_Tree tree;
      Dictionary expected;
      for (dimension_type i = 0; i != count; ++i) {
        Coefficient value = Coefficient(i % 13) - 6;
#if PPL_COEFFICIENT_BITS == 0
        if (i == 0) {
          value = Coefficient("340282366920938463463374607431768211507");
        }
#endif // PPL_COEFFICIENT_BITS == 0
        tree.insert(2*i + 1, value);
        expected[2*i + 1] = value;
      }
      const dimension_type donor_key = position == 0 ? 1
        : position == 1 ? 2*count - 1 : 2*(count/2) + 1;
      const dimension_type new_key = position == 0 ? 0
        : position == 1 ? 2*count + 2 : 2*(count/2);
      const Coefficient expected_value = expected.find(donor_key)->second;
      const auto donor = tree.bisect(donor_key);
      const Coefficient& aliased = *donor;
      auto inserted = tree.insert(position == 0 ? tree.end()
                                                     : tree.begin(),
                                        new_key, aliased);
      // Do not read donor/aliased after the structural update invalidates them.
      expected[new_key] = expected_value;
      if (inserted.index() != new_key || *inserted != expected_value
          || !has_dictionary(tree, expected)) {
        return false;
      }
      *inserted += Coefficient(1);
      expected[new_key] += Coefficient(1);
      if (!has_dictionary(tree, expected)) {
        return false;
      }
    }
  }
  return true;
}

// Independent coefficient donors must remain independent of the stored value,
// including after insertion grows the tree and after the donor is destroyed.
/*! @verifies PPL-SPEC-000617 Checks stored values survive external argument changes/destruction.
    @verifies PPL-SPEC-000618 Checks independent argument lifetime with hinted insertion.
*/
bool
dictionary_external_coefficient_lifetimes() {
  for (dimension_type count : {0, 1, 2, 3, 6, 7, 14, 15, 28, 29}) {
    for (unsigned hint = 0; hint != 3; ++hint) {
      for (unsigned storage = 0; storage != 3; ++storage) {
        CO_Tree tree;
        Dictionary expected;
        for (dimension_type i = 0; i != count; ++i) {
          const Coefficient value = Coefficient(i) - 14;
          tree.insert(2*i + 1, value);
          expected[2*i + 1] = value;
        }
        const dimension_type key = 0;
        const Coefficient value = Coefficient(count) + 61;
        auto insert_and_replace = [&](Coefficient& donor) {
          donor = value;
          for (unsigned replacement = 0; replacement != 2; ++replacement) {
            const auto inserted = hint == 0 ? tree.insert(key, donor)
              : tree.insert(hint == 1 ? tree.end() : tree.begin(), key, donor);
            expected[key] = replacement == 0 ? value : -value;
            if (inserted.index() != key || *inserted != expected[key]
                || !has_dictionary(tree, expected)) {
              return false;
            }
            donor = replacement == 0 ? -value : Coefficient(0);
            if (!has_dictionary(tree, expected)) {
              return false;
            }
          }
          return true;
        };
        if (storage == 0) {
          Coefficient donor;
          if (!insert_and_replace(donor)) return false;
        }
        else if (storage == 1) {
          std::vector<Coefficient> donors(1);
          if (!insert_and_replace(*donors.begin())) return false;
        }
        else {
          CO_Tree donor_tree;
          donor_tree.insert(11, Coefficient(0));
          if (!insert_and_replace(*donor_tree.begin())) return false;
        }
        // The donor and its storage have now been destroyed.
        if (!has_dictionary(tree, expected)) return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000612 Checks hinted boundary-key adjacent candidates.
    @verifies PPL-SPEC-000621 Checks valid remove/decrement at extreme keys.
    @verifies PPL-SPEC-000622 Checks representable boundary suffix additions.
    @verifies PPL-SPEC-000623 Checks valid extreme-key fast shifts.
*/
bool
dictionary_largest_valid_key_windows_and_shifts() {
  const dimension_type sentinel = std::numeric_limits<dimension_type>::max();
  CO_Tree tree;
  Dictionary expected{{0, Coefficient(-3)}, {1, Coefficient(0)},
                      {sentinel - 11, Coefficient(7)},
                      {sentinel - 4, Coefficient(-5)}};
  for (const auto& item : expected) {
    tree.insert(item.first, item.second);
  }
  const CO_Tree& view = tree;
  for (dimension_type key : {dimension_type(0), dimension_type(1),
                            dimension_type(2), sentinel - 12, sentinel - 11,
                            sentinel - 10, sentinel - 4, sentinel - 3,
                            sentinel - 1}) {
    const auto a = tree.bisect_near(tree.begin(), key);
    const auto b = view.bisect_near(view.cend(), key);
    if (!is_adjacent_key(a.index(), expected, key)
        || !is_adjacent_key(b.index(), expected, key)) {
      return false;
    }
  }
  tree.increase_keys_from(sentinel - 11, 3);
  expected = {{0, Coefficient(-3)}, {1, Coefficient(0)},
              {sentinel - 8, Coefficient(7)},
              {sentinel - 1, Coefficient(-5)}};
  if (!has_dictionary(tree, expected)) {
    return false;
  }
  tree.erase_element_and_shift_left(sentinel - 6);
  expected.erase(sentinel - 1);
  expected[sentinel - 2] = -5;
  auto moved = tree.bisect(sentinel - 8);
  tree.fast_shift(sentinel - 10, moved);
  expected.erase(sentinel - 8);
  expected[sentinel - 10] = 7;
  tree.increase_keys_from(0, 0);
  if (!has_dictionary(tree, expected)) {
    return false;
  }
  tree.erase(sentinel - 2);
  expected.erase(sentinel - 2);
  tree.insert(sentinel - 1, Coefficient(9));
  expected[sentinel - 1] = 9;
  return has_dictionary(tree, expected);
}

/*! @verifies PPL-SPEC-000609 Checks owner-resident mutable/const end references across mutation.
*/
bool
dictionary_cached_end_references_across_mutation() {
  CO_Tree tree;
  const CO_Tree& view = tree;
  const CO_Tree::iterator& cached_end = tree.end();
  const CO_Tree::const_iterator& cached_const_end = view.cend();
  Dictionary expected;
  for (dimension_type key = 0; key != 17; ++key) {
    tree.insert(3*key, Coefficient(key % 9) - 4);
    expected[3*key] = Coefficient(key % 9) - 4;
    auto i = tree.begin();
    auto c = view.cbegin();
    for (const auto& item : expected) {
      if (i == cached_end || c == cached_const_end
          || i.index() != item.first || c.index() != item.first
          || *i != item.second || *c != item.second) {
        return false;
      }
      ++i;
      ++c;
    }
    if (i != cached_end || c != cached_const_end) {
      return false;
    }
  }
  CO_Tree other;
  other.insert(99, Coefficient(-7));
  tree.m_swap(other);
  auto i = tree.begin();
  auto c = view.cbegin();
  if (i == cached_end || c == cached_const_end
      || i.index() != 99 || *i != -7
      || c.index() != 99 || *c != -7
      || ++i != cached_end || ++c != cached_const_end) {
    return false;
  }
  tree.clear();
  return tree.begin() == cached_end && view.cbegin() == cached_const_end
    && has_dictionary(other, expected);
}

/*! @verifies PPL-SPEC-000604 Checks counted increasing-key construction across capacity boundaries.
*/
bool
dictionary_sequence_constructor_capacity_boundaries() {
  for (dimension_type count = 0; count <= 65; ++count) {
    CO_Tree source;
    Dictionary expected;
    for (dimension_type i = 0; i != count; ++i) {
      const Coefficient value = Coefficient(i % 11) - 5;
      source.insert(5*i, value);
      expected[5*i] = value;
    }
    const CO_Tree& input = source;
    CO_Tree constructed(input.cbegin(), count);
    if (!has_dictionary(constructed, expected)
        || !has_dictionary(source, expected)) {
      return false;
    }
    constructed.insert(5*count + 1, Coefficient(3));
    expected[5*count + 1] = 3;
    if (!has_dictionary(constructed, expected)) {
      return false;
    }
  }
  return true;
}


// A valid finite input sequence with zero coefficients and distinct keys.
// Its size does not determine the amount of storage used by the input.
/*!
  @verifies PPL-SPEC-000602
*/
class Indexed_Zero_Sequence {
public:
  typedef std::input_iterator_tag iterator_category;
  typedef Coefficient value_type;
  typedef std::ptrdiff_t difference_type;
  typedef const Coefficient* pointer;
  typedef const Coefficient& reference;

  /*!
    @verifies PPL-SPEC-000602
  */
  explicit Indexed_Zero_Sequence(dimension_type current = 0)
    : current_(current), zero_(0) { }
  /*!
    @verifies PPL-SPEC-000602
  */
  reference operator*() const { return zero_; }
  /*!
    @verifies PPL-SPEC-000602
  */
  pointer operator->() const { return &zero_; }
  /*!
    @verifies PPL-SPEC-000602
  */
  Indexed_Zero_Sequence& operator++() { ++current_; return *this; }
  /*!
    @verifies PPL-SPEC-000602
  */
  Indexed_Zero_Sequence operator++(int) {
    const Indexed_Zero_Sequence result(*this);
    ++(*this);
    return result;
  }
  /*!
    @verifies PPL-SPEC-000602
  */
  dimension_type index() const { return current_; }
  /*!
    @verifies PPL-SPEC-000602
  */
  bool operator==(const Indexed_Zero_Sequence& other) const {
    return current_ == other.current_;
  }
  /*!
    @verifies PPL-SPEC-000602
  */
  bool operator!=(const Indexed_Zero_Sequence& other) const {
    return !(*this == other);
  }
private:
  dimension_type current_;
  Coefficient zero_;
};

/*! @verifies PPL-SPEC-000602 Checks the advertised element-count bound against complete-tree/allocation limits.
*/
bool
advertised_maximum_sequence_count() {
  Indexed_Zero_Sequence probe;
  const Indexed_Zero_Sequence first = probe++;
  if (first.index() != 0 || probe.index() != 1 || !(first != probe)
      || first.operator->() != &*first || *first != 0)
    return false;
  const dimension_type count = CO_Tree::max_size();
  nout << "maximum advertised element count: " << count << endl;
  // Refuse any backing allocation: only capacity arithmetic is exercised.
  Test_Allocation::countdown = 0;
  try {
    const CO_Tree tree(Indexed_Zero_Sequence(), count);
    Test_Allocation::countdown = -1;
    return false;
  }
  catch (const std::bad_alloc&) {
    Test_Allocation::countdown = -1;
    return true;
  }
  catch (...) {
    Test_Allocation::countdown = -1;
    throw;
  }
}


/*!
  @verifies PPL-SPEC-000614
*/
class Scoped_Tree_Diagnostic {
  std::streambuf* original;
public:
  /*!
    @verifies PPL-SPEC-000614
  */
  explicit Scoped_Tree_Diagnostic(std::ostream& output)
    : original(std::cout.rdbuf(output.rdbuf())) {
  }
  /*! \brief
    Restore the standard-output stream buffer after capturing tree
    diagnostics.

    @verifies PPL-SPEC-000614
  */
  ~Scoped_Tree_Diagnostic() {
    std::cout.rdbuf(original);
  }
};

/*! @verifies PPL-SPEC-000614 Checks diagnostic output includes exactly the current stored pairs.
*/
bool
tree_debug_dump_tracks_literal_support_after_erase() {
  CO_Tree tree;
  std::ostringstream empty;
  {
    Scoped_Tree_Diagnostic capture(empty);
    tree.dump_tree();
  }
  if (empty.str() != "(empty tree)\n") {
    return false;
  }
  tree.insert(1, 7);
  tree.insert(4, -3);
  tree.insert(9, 0);
  std::ostringstream inserted;
  {
    Scoped_Tree_Diagnostic capture(inserted);
    tree.dump_tree();
  }
  if (inserted.str().find("pair (1,7)") == std::string::npos
      || inserted.str().find("pair (4,-3)") == std::string::npos
      || inserted.str().find("pair (9,0)") == std::string::npos) {
    return false;
  }
  tree.erase(4);
  std::ostringstream erased;
  {
    Scoped_Tree_Diagnostic capture(erased);
    tree.dump_tree();
  }
  if (erased.str().find("pair (1,7)") == std::string::npos
      || erased.str().find("pair (9,0)") == std::string::npos
      || erased.str().find("pair (4,") != std::string::npos
      || tree.size() != 2) {
    return false;
  }
  CO_Tree::const_iterator i = tree.begin();
  if (i == tree.end() || i.index() != 1 || *i != 7) {
    return false;
  }
  ++i;
  if (i == tree.end() || i.index() != 9 || *i != 0) {
    return false;
  }
  return ++i == tree.end();
}

/*!
  \brief Check private tree iterator comparison tracks actual positions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001629
  @verifies PPL-SPEC-000601
*/
bool
private_tree_iterator_comparison_tracks_actual_positions() {
  CO_Tree tree;
  tree.insert(1, 7);
  tree.insert(4, -3);
  tree.insert(9, 0);
  for (CO_Tree::iterator i = tree.begin(); i != tree.end(); ++i) {
    for (CO_Tree::iterator j = tree.begin(); j != tree.end(); ++j) {
      if (!CO_Tree_Test_Access::compare_positions(tree, i, j,
                                                 i.index() == j.index())) {
        return false;
      }
    }
  }
  CO_Tree copied(tree);
  return CO_Tree_Test_Access::compare_positions(copied, copied.begin(),
                                               copied.begin(), true);
}

/*!
  \brief Check private const tree dereference observes stored coefficients.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001629
  @verifies PPL-SPEC-000601
*/
bool
private_const_tree_dereference_observes_stored_coefficients() {
  CO_Tree tree;
  tree.insert(1, 7);
  tree.insert(4, -3);
  tree.insert(9, 0);
  if (!CO_Tree_Test_Access::const_value(tree, 1, Coefficient(7))
      || !CO_Tree_Test_Access::const_value(tree, 4, Coefficient(-3))
      || !CO_Tree_Test_Access::const_value(tree, 9, Coefficient(0))) {
    return false;
  }
  *tree.bisect(4) = 11;
  if (!CO_Tree_Test_Access::const_value(tree, 4, Coefficient(11))) {
    return false;
  }
  CO_Tree copied(tree);
  tree.erase(4);
  tree.insert(4, -7);
  // Reacquire each private iterator after structural mutation.
  return CO_Tree_Test_Access::const_value(tree, 4, Coefficient(-7))
    && CO_Tree_Test_Access::const_value(copied, 4, Coefficient(11));
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_tree_has_equal_begin_and_end_iterators);
  DO_TEST(insert_consecutive_zero_coefficients);
  DO_TEST(ascending_insertions_support_ascending_erasures);
  DO_TEST(ascending_insertions_support_descending_erasures);
  DO_TEST(descending_insertions_support_ascending_erasures);
  DO_TEST(descending_insertions_support_descending_erasures);
  DO_TEST(ascending_insertions_support_permuted_erasures);
  DO_TEST(permuted_insertions_support_erasures_in_the_same_order);
  DO_TEST(interleave_permuted_insertions_and_absent_key_erasures);
  DO_TEST(hinted_insertions_and_erasures_return_the_next_key);
  DO_TEST(increasing_a_key_suffix_preserves_the_prefix);
  DO_TEST(cleared_tree_searches_and_erasures_return_end);
  DO_TEST(nearby_bisection_moves_to_lower_exact_keys);
  DO_TEST(searching_and_erasing_an_empty_tree_is_safe);
  DO_TEST(swapping_mutable_and_const_iterators_preserves_values);
  DO_TEST(postfix_iterator_steps_follow_key_order);
  DO_TEST(empty_copy_assignment_swap_and_reuse_preserve_iterator_caches);
  DO_TEST(growth_compaction_and_shrink_preserve_coefficient_limb_ownership);
  DO_TEST(dictionary_insert_overwrite_and_hints);
  DO_TEST(dictionary_erase_successors_and_holes);
  DO_TEST(dictionary_key_shift_history);
  DO_TEST(dictionary_nearest_and_window_queries);
  DO_TEST(dictionary_growth_and_compaction_history);
  DO_TEST(dictionary_copy_swap_and_clear_history);
  DO_TEST(dictionary_alias_insertions_across_layout_changes);
  DO_TEST(dictionary_external_coefficient_lifetimes);
  DO_TEST(dictionary_largest_valid_key_windows_and_shifts);
  DO_TEST(dictionary_cached_end_references_across_mutation);
  DO_TEST(dictionary_sequence_constructor_capacity_boundaries);
  DO_TEST(advertised_maximum_sequence_count);
  DO_TEST(tree_debug_dump_tracks_literal_support_after_erase);
  DO_TEST(private_tree_iterator_comparison_tracks_actual_positions);
  DO_TEST(private_const_tree_dereference_observes_stored_coefficients);
END_MAIN
