/* SWISSEPH

   Crossings of the Sun, the Moon and the planets over a longitude or
   the ecliptic (until 3.01 part of sweph.c)

  Authors: Dieter Koch and Alois Treindl, Astrodienst Zurich

**************************************************************/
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

#include <string.h>
#include "swephexp.h"
#include "sweph.h"
#include "swephlib.h"

#define CROSS_PRECISION (1 / 3600000.0) 	// one milliarc sec
#define CROSS_MAX_ITER 100	// limit of the iterations (since 3.02; they need about 5)

/*************************************************
 * compute Sun'scrossing over some longitude
 * flag covers the following bits as used by swe_calc():
   SEFLG_HELCTR 		0 = geocentric, SUN, 1 = heliocentric, EARTH
   SEFLG_TRUEPOS 	   	0 = apparent positions, 1 = true positions
   SEFLG_NONUT 		0 = do nutation (true equinox of date)
 * returns juldate of the next crossing, with jd > jd_et
 * The returned time is ephemeris time; to get UT we must do
 * jd_ut = jd - deltat(jd) or use swe_solcross_ut.
 * Errors are indicated by returning a jd < jd_et!
 *************************************************/
/* swe_calc() or swe_calc_ut(), for the crossing functions */
static int32 calc_et_ut(struct swe_data *swed, AS_BOOL ut, double tjd, int32 ipl, int32 iflag, double *xx, char *serr)
{
  if (ut)
    return swe_ctx_calc_ut(swed, tjd, ipl, iflag, xx, serr);
  return swe_ctx_calc(swed, tjd, ipl, iflag, xx, serr);
}

/* solcross: ET (ut FALSE) or UT (ut TRUE); until 3.01 two copies */
static double solcross_core(struct swe_data *swed, double x2cross, double jd_start, int flag, AS_BOOL ut, char *serr)
{
  double x[6], xlp, dist;
  double jd;
  int ipl = SE_SUN;
  int niter;
  /*
   * compute the SUN at start date, and then estimate the crossing date
   */
  flag |= SEFLG_SPEED;
  if (calc_et_ut(swed, ut, jd_start, ipl, flag, x, serr) < 0) 
    return jd_start - 1;
  xlp = 360.0 / 365.24;	/* mean solar speed */
  dist = swe_degnorm(x2cross - x[0]);
  jd = jd_start + dist / xlp;
  for (niter = 0; niter < CROSS_MAX_ITER; niter++) {
    if (calc_et_ut(swed, ut, jd, ipl, flag, x, serr) < 0) 
      return jd_start - 1;
    dist = swe_difdeg2n(x2cross, x[0]);
    jd += dist / x[3];
    if (fabs(dist) < CROSS_PRECISION) break;
  } 
  if (niter >= CROSS_MAX_ITER) {
    if (serr != NULL)
      strcpy(serr, "crossing not found: the iteration does not converge");
    return jd_start - 1;
  }
  return jd;
}

double CALL_CONV swe_ctx_solcross(struct swe_data *swed, double x2cross, double jd_et, int flag, char *serr)
{
  return solcross_core(swed, x2cross, jd_et, flag, FALSE, serr);
}

double CALL_CONV swe_solcross(double x2cross, double jd_et, int flag, char *serr)
{
  return swe_ctx_solcross(&swed, x2cross, jd_et, flag, serr);
}


/*************************************************
 * compute Sun'scrossing over some longitude, in UT
 * flag covers the following bits as used by swe_calc():
   SEFLG_HELCTR 		0 = geocentric, SUN, 1 = heliocentric, EARTH
   SEFLG_TRUEPOS 	   	0 = apparent positions, 1 = true positions
   SEFLG_NONUT 		0 = do nutation (true equinox of date)
 * returns juldate of the next crossing, with jd > jd_ut
 * The returned time is universal time;
 * Errors are indicated by returning a jd < jd_ut!
 *************************************************/
double CALL_CONV swe_ctx_solcross_ut(struct swe_data *swed, double x2cross, double jd_ut, int flag, char *serr)
{
  return solcross_core(swed, x2cross, jd_ut, flag, TRUE, serr);
}

double CALL_CONV swe_solcross_ut(double x2cross, double jd_ut, int flag, char *serr)
{
  return swe_ctx_solcross_ut(&swed, x2cross, jd_ut, flag, serr);
}


/*************************************************
 * compute Moon's crossing over some longitude
 * flag covers the following bits as used by swe_calc():
   SEFLG_TRUEPOS 	   	0 = apparent positions, 1 = true positions
   SEFLG_NONUT 		0 = do nutation (true equinox of date)
 * returns juldate of the next crossing, with jd > jd_et
 * The returned time is ephemeris time; to get UT we must do
 * jd_ut = jd - deltat(jd);
 * Errors are indicated by returning a jd < jd_et!
 *************************************************/
/* mooncross: ET (ut FALSE) or UT (ut TRUE); until 3.01 two copies */
static double mooncross_core(struct swe_data *swed, double x2cross, double jd_start, int flag, AS_BOOL ut, char *serr)
{
  double x[6], xlp, dist;
  double jd;
  int ipl = SE_MOON;
  int niter;
  /*
   * compute the SUN at start date, and then estimate the crossing date
   */
  flag |= SEFLG_SPEED;
  if (calc_et_ut(swed, ut, jd_start, ipl, flag, x, serr) < 0) 
    return jd_start - 1;
  xlp = 360.0 / 27.32;	/* mean lunar speed */
  dist = swe_degnorm(x2cross - x[0]);
  jd = jd_start + dist / xlp;
  for (niter = 0; niter < CROSS_MAX_ITER; niter++) {
    if (calc_et_ut(swed, ut, jd, ipl, flag, x, serr) < 0) 
      return jd_start - 1;
    dist = swe_difdeg2n(x2cross, x[0]);
    jd += dist / x[3];
    if (fabs(dist) < CROSS_PRECISION) break;
  } 
  if (niter >= CROSS_MAX_ITER) {
    if (serr != NULL)
      strcpy(serr, "crossing not found: the iteration does not converge");
    return jd_start - 1;
  }
  return jd;
}

double CALL_CONV swe_ctx_mooncross(struct swe_data *swed, double x2cross, double jd_et, int flag, char *serr)
{
  return mooncross_core(swed, x2cross, jd_et, flag, FALSE, serr);
}

double CALL_CONV swe_mooncross(double x2cross, double jd_et, int flag, char *serr)
{
  return swe_ctx_mooncross(&swed, x2cross, jd_et, flag, serr);
}


/*************************************************
 * compute Moon's crossing over some longitude
 * flag covers the following bits as used by swe_calc_ut():
   SEFLG_TRUEPOS 	0 = apparent positions, 1 = true positions
   SEFLG_NONUT 		0 = do nutation (true equinox of date)
   SEFLG_SIDEREAL       0 = do tropical
 * returns juldate of the next crossing, with jd > jd_ut
 * The returned time is UT
 * Errors are indicated by returning a jd < jd_ut!
 * If sidereal is chosen, default mode is Fagan/Bradley. For different aynamshas,
 * swe_set_sid_mode() must be called first.
 *************************************************/
double CALL_CONV swe_ctx_mooncross_ut(struct swe_data *swed, double x2cross, double jd_ut, int flag, char *serr)
{
  return mooncross_core(swed, x2cross, jd_ut, flag, TRUE, serr);
}

double CALL_CONV swe_mooncross_ut(double x2cross, double jd_ut, int flag, char *serr)
{
  return swe_ctx_mooncross_ut(&swed, x2cross, jd_ut, flag, serr);
}


/*************************************************
 * compute next Moon crossing over node, by finding zero latitude crossing
 * returns juldate of the next crossing, with jd > jd_et
 * The returned time is ephemeris time; to get UT we must do
 * jd_ut = jd - deltat(jd);
 * Errors are indicated by returning a jd < jd_et!
 *************************************************/
/* mooncross_node: ET (ut FALSE) or UT (ut TRUE); until 3.01 two copies */
static double mooncross_node_core(struct swe_data *swed, double jd_start, int flag, double *xlon, double *xla, AS_BOOL ut, char *serr)
{
  double x[6], xlat, dist;
  double jd;
  int ipl = SE_MOON;
  int niter;
  flag |= SEFLG_SPEED;
  if (calc_et_ut(swed, ut, jd_start, ipl, flag, x, serr) < 0) 
    return jd_start - 1;
  xlat = x[1];
  jd = jd_start + 1;
  for (niter = 0; niter < CROSS_MAX_ITER; niter++) {	// get to sign change
    if (calc_et_ut(swed, ut, jd, ipl, flag, x, serr) < 0) 
      return jd_start - 1;
    if ((x[1] >= 0 && xlat < 0) || (x[1] < 0 && xlat > 0)) 
      break;
    jd += 1;
  }
  if (niter >= CROSS_MAX_ITER) {
    if (serr != NULL)
      strcpy(serr, "node crossing not found within 100 days");
    return jd_start - 1;
  }
  dist = x[1];
  for (niter = 0; niter < CROSS_MAX_ITER; niter++) {
    jd -= dist / x[4];
    if (calc_et_ut(swed, ut, jd, ipl, flag, x, serr) < 0) 
      return jd_start - 1;
    dist = x[1];
    if (fabs(dist) < CROSS_PRECISION) {
      *xlon = x[0];
      *xla = x[1];
      break;
    }
  } 
  if (niter >= CROSS_MAX_ITER) {
    if (serr != NULL)
      strcpy(serr, "node crossing not found: the iteration does not converge");
    return jd_start - 1;
  }
  return jd;
}

double CALL_CONV swe_ctx_mooncross_node(struct swe_data *swed, double jd_et, int flag, double *xlon, double *xla, char *serr)
{
  return mooncross_node_core(swed, jd_et, flag, xlon, xla, FALSE, serr);
}

double CALL_CONV swe_mooncross_node(double jd_et, int flag, double *xlon, double *xla, char *serr)
{
  return swe_ctx_mooncross_node(&swed, jd_et, flag, xlon, xla, serr);
}

/*************************************************
 * compute next Moon crossing over node in UT, by finding zero latitude crossing
 * returns juldate of the next crossing, with jd > jd_ut
 * The returned time is universal time;
 * Errors are indicated by returning a jd < jd_ut!
 *************************************************/
double CALL_CONV swe_ctx_mooncross_node_ut(struct swe_data *swed, double jd_ut, int flag, double *xlon, double *xla, char *serr)
{
  return mooncross_node_core(swed, jd_ut, flag, xlon, xla, TRUE, serr);
}

double CALL_CONV swe_mooncross_node_ut(double jd_ut, int flag, double *xlon, double *xla, char *serr)
{
  return swe_ctx_mooncross_node_ut(&swed, jd_ut, flag, xlon, xla, serr);
}


/*************************************************
 * compute a planets heliocentric crossing over some longitude
 * returns juldate of the next crossing, with jd > jd_et if dir >= 0,
 * or the previous crossing, if dir < 0.
 * The returned time is ephemeris time.
 * Errors are indicated by returning ERR;
 * This should only be used for rought house entry or exit times.
 *************************************************/
/* helio_cross: ET (ut FALSE) or UT (ut TRUE); until 3.01 two copies */
static int32 helio_cross_core(struct swe_data *swed, int ipl, double x2cross, double jd_start, int iflag, int dir, double *jd_cross, AS_BOOL ut, char *serr)
{
  double x[6], xlp, dist;
  double jd;
  int niter;
  int flag = iflag | SEFLG_SPEED | SEFLG_HELCTR;
  if (ipl == SE_SUN 
    || ipl == SE_MOON 
    || (ipl >= SE_MEAN_NODE && ipl <= SE_OSCU_APOG)
    || (ipl >= SE_INTP_APOG && ipl < SE_NPLANETS)
  ) {
    char snam[AS_MAXCH];
    swe_ctx_get_planet_name(swed, ipl, snam);
    if (serr != NULL) sprintf(serr, "swe_helio_cross: not possible for object %d = %s", ipl, snam);
    return ERR;
  }
  if (calc_et_ut(swed, ut, jd_start, ipl, flag, x, serr) < 0) 
    return ERR;
  xlp = x[3];	
  if (ipl == SE_CHIRON)
    xlp = 0.01971;	// use mean speeed
  dist = swe_degnorm(x2cross - x[0]);
  if (dir >= 0) {
    jd = jd_start + dist / xlp;
  } else {
    dist = 360.0 - dist;
    jd = jd_start - dist / xlp;
  }
  for (niter = 0; niter < CROSS_MAX_ITER; niter++) {
    if (calc_et_ut(swed, ut, jd, ipl, flag, x, serr) < 0) 
      return ERR;
    dist = swe_difdeg2n(x2cross, x[0]);
    jd += dist / x[3];
    if (fabs(dist) < CROSS_PRECISION) break;
  } 
  if (niter >= CROSS_MAX_ITER) {
    if (serr != NULL)
      strcpy(serr, "crossing not found: the iteration does not converge");
    return ERR;
  }
  *jd_cross = jd;
  return OK;
}

int32 CALL_CONV swe_ctx_helio_cross(struct swe_data *swed, int ipl, double x2cross, double jd_et, int iflag, int dir, double *jd_cross, char *serr)
{
  return helio_cross_core(swed, ipl, x2cross, jd_et, iflag, dir, jd_cross, FALSE, serr);
}

int32 CALL_CONV swe_helio_cross(int ipl, double x2cross, double jd_et, int iflag, int dir, double *jd_cross, char *serr)
{
  return swe_ctx_helio_cross(&swed, ipl, x2cross, jd_et, iflag, dir, jd_cross, serr);
}


/*************************************************
 * compute a planets heliocentric crossing over some longitude
 * returns juldate of the next crossing, with jd > jd_ut if dir >= 0,
 * or the previous crossing, if dir < 0.
 * The returned time is Universal time.
 * Errors are indicated by returning ERR;
 * This should only be used for rought house entry or exit times.
 *************************************************/
int32 CALL_CONV swe_ctx_helio_cross_ut(struct swe_data *swed, int ipl, double x2cross, double jd_ut, int iflag, int dir, double *jd_cross, char *serr)
{
  return helio_cross_core(swed, ipl, x2cross, jd_ut, iflag, dir, jd_cross, TRUE, serr);
}

int32 CALL_CONV swe_helio_cross_ut(int ipl, double x2cross, double jd_ut, int iflag, int dir, double *jd_cross, char *serr)
{
  return swe_ctx_helio_cross_ut(&swed, ipl, x2cross, jd_ut, iflag, dir, jd_cross, serr);
}

