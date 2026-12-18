/*
  swectx.c	Example of the context API (since 3.01.00), chapter 20 of the
		programmer's manual: the Moon for an observer in Zurich
		(tropical) and one in Delhi (sidereal, Lahiri), each with its
		own context. Programs without contexts need no change.

  Build: make swectx
*/
/* Copyright (C) 1997 - 2026 Astrodienst AG, Switzerland.  All rights reserved.

  License conditions
  ------------------

  This file is part of Swiss Ephemeris.

  Swiss Ephemeris is distributed with NO WARRANTY OF ANY KIND.  No author
  or distributor accepts any responsibility for the consequences of using it,
  or for whether it serves any particular purpose or works at all, unless he
  or she says so in writing.  

  Swiss Ephemeris is made available by its authors under a dual licensing
  system. The software developer, who uses any part of Swiss Ephemeris
  in his or her software, must choose between one of the two license models,
  which are
  a) GNU Affero General Public License (AGPL)
  b) Swiss Ephemeris Professional License

  The choice must be made before the software developer distributes software
  containing parts of Swiss Ephemeris to others, and before any public
  service using the developed software is activated.

  If the developer choses the AGPL software license, he or she must fulfill
  the conditions of that license, which includes the obligation to place his
  or her whole software project under the AGPL or a compatible license.
  See https://www.gnu.org/licenses/agpl-3.0.html

  If the developer choses the Swiss Ephemeris Professional license,
  he must follow the instructions as found in http://www.astro.com/swisseph/ 
  and purchase the Swiss Ephemeris Professional Edition from Astrodienst
  and sign the corresponding license contract.

  The License grants you the right to use, copy, modify and redistribute
  Swiss Ephemeris, but only under certain conditions described in the License.
  Among other things, the License requires that the copyright notices and
  this notice be preserved on all copies.

  Authors of the Swiss Ephemeris: Dieter Koch and Alois Treindl

  The authors of Swiss Ephemeris have no control or influence over any of
  the derived works, i.e. over software or services created by other
  programmers which use Swiss Ephemeris functions.

  The names of the authors or of the copyright holder (Astrodienst) must not
  be used for promoting any software, product or service which uses or contains
  the Swiss Ephemeris. This copyright notice is the ONLY place where the
  names of the authors can legally appear, except in cases where they have
  given special permission in writing.

  The trademarks 'Swiss Ephemeris' and 'Swiss Ephemeris inside' may be used
  for promoting such software, products or services.
*/
#include <stdio.h>
#include "swephexp.h"
int main(void)
{
  double tjd_ut, xz[6], xd[6];
  char serr[AS_MAXCH];
  int day;
  swe_ctx *zurich = swe_ctx_new();
  swe_ctx *delhi = swe_ctx_new();
  if (zurich == NULL || delhi == NULL)
    return 1;
  swe_ctx_set_ephe_path(zurich, NULL);
  swe_ctx_set_topo(zurich, 8.55, 47.37, 400);
  swe_ctx_set_ephe_path(delhi, NULL);
  swe_ctx_set_topo(delhi, 77.21, 28.61, 216);
  swe_ctx_set_sid_mode(delhi, SE_SIDM_LAHIRI, 0, 0);
  for (day = 1; day <= 3; day++) {
    tjd_ut = swe_julday(2027, 1, day, 0, SE_GREG_CAL);
    if (swe_ctx_calc_ut(zurich, tjd_ut, SE_MOON, SEFLG_SPEED | SEFLG_TOPOCTR, xz, serr) < 0)
      printf("error: %s\n", serr);
    if (swe_ctx_calc_ut(delhi, tjd_ut, SE_MOON, SEFLG_SPEED | SEFLG_TOPOCTR | SEFLG_SIDEREAL, xd, serr) < 0)
      printf("error: %s\n", serr);
    printf("%d Jan 2027: Zurich %11.7f, Delhi %11.7f\n", day, xz[0], xd[0]);
  }
  swe_ctx_free(zurich);
  swe_ctx_free(delhi);
  return 0;
}
