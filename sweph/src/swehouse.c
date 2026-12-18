
/*******************************************************
module swehouse.c
house and (simple) aspect calculation 

************************************************************/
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

//#include "sweodef.h"
#include "swephexp.h"
#include "sweph.h"
#include "swephlib.h"
#include "swehouse.h"
#include <string.h>

#define MILLIARCSEC 	(1.0 / 3600000.0)
#define SOLAR_YEAR   365.24219893
#define ARMCS ((SOLAR_YEAR+1) / SOLAR_YEAR * 360)

static double Asc1(double, double, double, double);
static double AscDash(double, double, double, double);
static double Asc2(double, double, double, double);
/* VERY_SMALL is an angular tolerance in degrees, and it is the wrong thing to
 * compare a denominator against. Sums of squares, products of cosines and the
 * like reach 1e-10 at perfectly ordinary configurations without the cusp being
 * degenerate, and refusing there reports a moving cusp as standing still. A
 * denominator is only unusable when dividing by it would overflow, so the
 * derivative code below tests against this instead. Guards that protect the
 * domain of asin() or sqrt() keep VERY_SMALL, where a real tolerance belongs. */
#define VERY_SMALL_DENOM 1e-200

/* Units used by the cusp speed code below.
 * Every cusp_speed[] and *_speed field is degrees of ecliptic longitude per
 * day, and ARMCS, the rate of armc, is the only place a per-day factor enters.
 * The helpers keep to one of two shapes:
 *   - AscDash(), apc_sector_speed() and plac_speed() already carry the ARMCS
 *     factor and return degrees per day directly. Note that AscDashPole(),
 *     despite the name, belongs to the other group: it is the partial of
 *     Asc1() in the pole height and carries no ARMCS;
 *   - pullen_sr_slopes(), makransky_slope_w(), AscDashPole() and
 *     plac_pole_slope() return a dimensionless degrees per degree, which is
 *     multiplied by ARMCS, or by an existing per-day speed, exactly once at
 *     the point of use. Case 'U' belongs to neither group: swe_cotrans_sp()
 *     is handed rates that already carry ARMCS, so it returns degrees per day
 *     throughout and no factor is applied at the end.
 * Angles are in degrees throughout except inside apc_sector_speed(), which
 * follows apc_sector() in taking radians; its result is a ratio of radians to
 * radians, hence dimensionless, and is scaled by ARMCS like the rest. */

/* Where each house system's cusp speeds come from.
 *
 *   A E D V     every cusp moves with the Ascendant or with the MC
 *   C R T H     AscDash(), closed form, unchanged by this patch
 *   P G         plac_speed(): AscDash() corrected by the implicit function
 *               theorem, because the pole height follows the cusp
 *   K           AscDash() times the rate of its own first argument; ad3 is
 *               differentiated through the MC
 *   O L S       chain rule from ac_speed and mc_speed through the quadrant
 *               size acmc
 *   Q           the same, but through the sector ratio r, which is
 *               differentiated implicitly from the quadrant identity
 *   X M         closed form through the ecliptic/equator conversion; armc is
 *               the only thing that moves. The two use different relations and
 *               so have different formulae, see the comments there
 *   F           ac_speed scaled by the ratio of the two conversion factors,
 *               the cos(eps) cancelling
 *   B           AscDash() times the rate of its first argument; the semi-
 *               diurnal arc is differentiated through the Ascendant
 *   U           the rotations are carried by swe_cotrans_sp(), which moves a
 *               velocity with its position; the conversions are closed form
 *   Y           apc_sector() differentiated in closed form; cusps 1 4 7 10 are
 *               not apc_sector()'s and take the Ascendant's and MC's speeds.
 *               Opposite cusps are not 180 degrees apart in this system, so
 *               all twelve are computed and the mirroring is skipped
 *   I i         treindl: AscDash() is exact, the pole height does not move.
 *               makransky: closed form, with cos(m) and sin(m) taken from
 *               sqrt(cos^2 w + tan^2 pole) rather than from m.
 *               As with Y, opposite cusps are not 180 degrees apart
 *   W N         zero. The cusps stand still between sign ingresses and jump
 *               when the Ascendant changes sign
 *
 * All of these are d(cusp)/d(armc) * ARMCS with the obliquity, and for
 * Sunshine the solar declination, held fixed. That is the same convention the
 * interpolation used: it handed the centre eps and sundec to both of its
 * offset samples. Callers wanting a total d/dt would have to add the terms in
 * d(eps)/dt and d(sundec)/dt themselves. The eps term is small next to
 * armc's rate. The sundec term is not always small for Sunshine: near the
 * polar circle the total d/dt was found to differ from these speeds by up to
 * 18 degrees per day, at a cusp moving about 6000 degrees per day (0.3 per
 * cent; test of 2026-11-13).
 * setest 22.1 compares these speeds with the total d/dt: the Sunshine cusps
 * differ by up to 0.70 deg/day at latitude 60, 0.23 at 50 and 0.07 at 30
 * (2000 - 2020); the derivative with sundec and eps held fixed agrees within
 * 2e-4 deg/day (test of 2026-11-27). Not changed (decision of 2026-11-27).
 * In sidereal mode the motion of the sidereal frame is included: the rate
 * of the ayanamsa in the traditional mode (sidereal_houses_trad()), the rates
 * of the auxiliary frame in the ECL_T0 and SSY_PLANE modes
 * (sidereal_frame_speeds()).
 *
 * Seven places below hold a formula and its derivative as separate code, with
 * nothing to make them agree. Change one and the other has to change too:
 *
 *   Asc1()                     AscDash(), in its first argument
 *   Asc1()                     AscDashPole(), in the pole height
 *   plac_pole()                plac_pole_slope()
 *   apc_sector()               apc_sector_speed()
 *   makransky_cusp_from_w()    makransky_slope_w()
 *   ad3 in case 'K'            the dad3 block just below it
 *   sda in case 'B'            the dsda block just below it
 *
 * and in case 'Q' the mapping from sector widths to cusps is written out once
 * for the positions and again for the speeds.
 *
 * Sources for the definitions the derivatives below rest on. Each is also
 * named at the case that uses it.
 *
 *   B   Alcabitius   diurnal arc of the Ascendant in six, meridian circles
 *   F   Carter       poli-equatorial, 12 meridians 30 deg apart from the Asc
 *   L Q Pullen       W. D. Pullen, "Sinusoidal House Systems",
 *                    https://www.astrolog.org/astrolog/astsine.htm
 *   M   Morinus      equator in twelve, projected from the ecliptic pole
 *   X   Meridian     equator in twelve, projected from the equatorial pole
 *   Y   APC          diurnal and nocturnal arcs of the Ascendant in six
 *   I i Sunshine     B. Makransky, "Primary Directions: A Primer of
 *                    Calculation", 1988: diurnal and nocturnal arcs of the
 *                    Sun in six, projected with house circles
 *   B F M X Y and the two Sunshine variants are described by Astrodienst,
 *   "Tables of Houses for Astrology",
 *   https://www.astro.com/swisseph/sweph_ht_e.htm
 *   P G K O S W N are classical and are described in any of the above.
 *
 * Two of those definitions are checkable against the library itself rather
 * than against a difference quotient, and both agree:
 *   - Meridian cusp 1 is the equatorial ascendant. Its speed here matches
 *     ascmc_speed[SE_EQUASC], computed by a different route, to 2e-13.
 *   - Krusinski cusp 10 falls out of its chain of rotations, yet equals the
 *     MC, and its speed equals mc_speed to 4e-14 relative.
 */
static double apc_sector_speed(int n, double ph, double e, double az);
static void pullen_sr_sectors(double q, double *x, double *xr, double *xr3, double *xr4, double *r);
static void pullen_sr_slopes(double q, double r, double x, double xr, double xr3,
			     double *dx, double *dxr, double *dxr3, double *dxr4);
static double plac_pole(double cusp, double tanfi, double fac, double sine, int *ok);
static double plac_pole_slope(double cusp, double tanfi, double fac, double sine, int *ok);
static double AscDashPole(double x, double f, double sine, double cose);
static double plac_speed(double rectasc, double cusp, double f, double tanfi, double fac, double sine, double cose);
static int CalcH(double th, double fi, double ekl, char hsy, struct houses *hsp);
static int sidereal_houses_frame(struct swe_data *swed, int ssypl, double tjde, 
			   int32 iflag,
                           double armc, 
                           double eps, 
                           double *nutlo, 
                           double lat, 
			   int hsys, 
                           double *cusp, 
                           double *ascmc,
			   double *cusp_speed,
			   double *ascmc_speed,
			   char *serr);
static void ecl_t0_frame(struct swe_data *swed, double tjde, double eps, double *nutlo, double *dvpx, double *epsx, double *dvpxe);
static void ssypl_frame(struct swe_data *swed, double tjde, double eps, double *nutlo, double *dvpx, double *epsx, double *dvpxe);
static void sidereal_frame_speeds(struct swe_data *swed, int ssypl, double tjde, int32 iflag, int hsys, int ito, double *cusp_speed, double *ascmc_speed);
static int sidereal_houses_trad(struct swe_data *swed, double tjde, 
			   int32 iflag,
                           double armc, 
                           double eps, 
                           double nutl, 
                           double lat, 
			   int hsys, 
                           double *cusp, 
                           double *ascmc,
			   double *cusp_speed,
			   double *ascmc_speed,
			   char *serr);
static int sunshine_solution_makransky(double ramc, double lat, double ecl, struct houses *hsp);
static double makransky_cusp_from_w(double w, double pole, double ecl, int ih, double lat);
static double makransky_slope_w(double w, double pole, double ecl, int ih, double lat);
static int sunshine_solution_treindl(double ramc, double lat, double ecl, struct houses *hsp);

/* housasp.c 
 * cusps are returned in double cusp[13],
 *                           or cusp[37] with house system 'G'.
 * cusp[1...12]	houses 1 - 12
 * additional points are returned in ascmc[10].
 * ascmc[0] = ascendant
 * ascmc[1] = mc
 * ascmc[2] = armc
 * ascmc[3] = vertex
 * ascmc[4] = equasc		* "equatorial ascendant" *
 * ascmc[5] = coasc1		* "co-ascendant" (W. Koch) *
 * ascmc[6] = coasc2		* "co-ascendant" (M. Munkasey) *
 * ascmc[7] = polasc		* "polar ascendant" (M. Munkasey) *
 */
int CALL_CONV swe_ctx_houses(struct swe_data *swed, double tjd_ut,
				double geolat,
				double geolon,
				int hsys,
				double *cusp,
				double *ascmc)
{
  int i, retc = 0;
  double armc, eps, nutlo[2];
  double tjde = tjd_ut + swe_ctx_deltat_ex(swed, tjd_ut, -1, NULL);
  eps = swi_epsiln(swed, tjde, 0) * RADTODEG;
  swi_nutation(swed, tjde, 0, nutlo);
  for (i = 0; i < 2; i++)
    nutlo[i] *= RADTODEG;
  armc = swe_degnorm(swe_ctx_sidtime0(swed, tjd_ut, eps + nutlo[1], nutlo[0]) * 15 + geolon);
  if (toupper(hsys) ==  'I') {	// compute sun declination for sunshine houses
    int flags = SEFLG_SPEED| SEFLG_EQUATORIAL;
    double xp[6];
    int result = swe_ctx_calc_ut(swed, tjd_ut, SE_SUN, flags, xp, NULL);
    if (result < 0) {
      // in case of failure, Porphyry houses
      result = swe_ctx_houses_armc_ex2(swed, armc, geolat, eps + nutlo[1], 'O', cusp, ascmc, NULL, NULL, NULL);
      return ERR;
    }
    ascmc[9] = xp[1];	// declination in ascmc[9];
  }
  retc = swe_ctx_houses_armc_ex2(swed, armc, geolat, eps + nutlo[1], hsys, cusp, ascmc, NULL, NULL, NULL);
  return retc;
}

int CALL_CONV swe_houses(double tjd_ut,
				double geolat,
				double geolon,
				int hsys,
				double *cusp,
				double *ascmc)
{
  return swe_ctx_houses(&swed, tjd_ut, geolat, geolon, hsys, cusp, ascmc);
}


// For explanation see function swe_houses_ex2() below.
int CALL_CONV swe_ctx_houses_ex(struct swe_data *swed, double tjd_ut,
                                int32 iflag, 
				double geolat,
				double geolon,
				int hsys,
				double *cusp,
				double *ascmc)
{
  return swe_ctx_houses_ex2(swed, tjd_ut, iflag, geolat, geolon, hsys, cusp, ascmc, NULL, NULL, NULL);
}

int CALL_CONV swe_houses_ex(double tjd_ut,
                                int32 iflag, 
				double geolat,
				double geolon,
				int hsys,
				double *cusp,
				double *ascmc)
{
  return swe_ctx_houses_ex(&swed, tjd_ut, iflag, geolat, geolon, hsys, cusp, ascmc);
}


/* 
 * Function returns OK or ERR.
 * cusps are returned in double cusp[13],
 *                           or cusp[37] with house system 'G'.
 * cusp[1...12]	  houses 1 - 12
 * ascmc[0...10]  additional points:
 *                ascmc[0] = ascendant
 *                ascmc[1] = mc
 *                ascmc[2] = armc
 *                ascmc[3] = vertex
 *                ascmc[4] = equasc		* "equatorial ascendant" *
 *                ascmc[5] = coasc1		* "co-ascendant" (W. Koch) *
 *                ascmc[6] = coasc2		* "co-ascendant" (M. Munkasey) *
 *                ascmc[7] = polasc		* "polar ascendant" (M. Munkasey) *
 * cusp_speed[1...12]  speeds (daily motions) of the cusps.
 * ascmc_speed[0...10] speeds (daily motions) of the additional points.
 * serr           error message or warning
 */
int CALL_CONV swe_ctx_houses_ex2(struct swe_data *swed, double tjd_ut,
                                int32 iflag, 
				double geolat,
				double geolon,
				int hsys,
				double *cusp,
				double *ascmc,
			        double *cusp_speed,
				double *ascmc_speed,
				char *serr)
{
  int i, retc = 0;
  double armc, eps_mean, nutlo[2];
  double tjde = tjd_ut + swe_ctx_deltat_ex(swed, tjd_ut, iflag, NULL);
  struct sid_data *sip = &swed->sidd;
  double xp[6];
  int retc_makr = 0;
  int ito;
  if (toupper(hsys) == 'G')
    ito = 36;
  else
    ito = 12;
  if ((iflag & SEFLG_SIDEREAL) && !swed->ayana_is_set)
    swe_ctx_set_sid_mode(swed, SE_SIDM_FAGAN_BRADLEY, 0, 0);
  eps_mean = swi_epsiln(swed, tjde, 0) * RADTODEG;
  swi_nutation(swed, tjde, 0, nutlo);
  for (i = 0; i < 2; i++)
    nutlo[i] *= RADTODEG;
  if (iflag & SEFLG_NONUT) {
    for (i = 0; i < 2; i++)
      nutlo[i] = 0;
  }
    /*houses_to_sidereal(tjde, geolat, hsys, eps, cusp, ascmc, iflag);*/
  armc = swe_degnorm(swe_ctx_sidtime0(swed, tjd_ut, eps_mean + nutlo[1], nutlo[0]) * 15 + geolon);
//fprintf(stderr, "armc=%f, iflag=%d\n", armc, iflag);
  if (toupper(hsys) ==  'I') {	// compute sun declination for sunshine houses
    int flags = SEFLG_SPEED| SEFLG_EQUATORIAL;
    retc_makr = swe_ctx_calc_ut(swed, tjd_ut, SE_SUN, flags, xp, NULL);
    if (retc_makr < 0) {
      // in case of failure, provide Porphyry houses
      hsys = (int) 'O';
    }
    ascmc[9] = xp[1];	// declination in ascmc[9];
  }
  if (iflag & SEFLG_SIDEREAL) { 
    if (sip->sid_mode & SE_SIDBIT_ECL_T0)
      retc = sidereal_houses_frame(swed, 0, tjde, iflag, armc, eps_mean + nutlo[1], nutlo, geolat, hsys, cusp, ascmc, cusp_speed, ascmc_speed, serr);
    else if (sip->sid_mode & SE_SIDBIT_SSY_PLANE)
      retc = sidereal_houses_frame(swed, 1, tjde, iflag, armc, eps_mean + nutlo[1], nutlo, geolat, hsys, cusp, ascmc, cusp_speed, ascmc_speed, serr);
    else
      retc = sidereal_houses_trad(swed, tjde, iflag, armc, eps_mean + nutlo[1], nutlo[0], geolat, hsys, cusp, ascmc, cusp_speed, ascmc_speed, serr);
  } else {
    retc = swe_ctx_houses_armc_ex2(swed, armc, geolat, eps_mean + nutlo[1], hsys, cusp, ascmc, cusp_speed, ascmc_speed, serr);
    if (toupper(hsys) ==  'I') 	
      ascmc[9] = xp[1];	// declination in ascmc[9];
  }
  if (iflag & SEFLG_RADIANS) {
    for (i = 1; i <= ito; i++)
      cusp[i] *= DEGTORAD;
    for (i = 0; i < SE_NASCMC; i++)
      ascmc[i] *= DEGTORAD;
    /* The speeds are angles per day and belong in the same unit as the angles
     * they accompany. Without this a SEFLG_RADIANS caller was handed radian
     * positions beside degree per day speeds, so anything that added a speed
     * to a position, or compared the two, was out by a factor of 57.3. The
     * omission predates this patch and mattered less while nine house systems
     * returned interpolated speeds nobody could rely on; now that every system
     * returns a real derivative, callers will use it. */
    if (cusp_speed != NULL)
      for (i = 1; i <= ito; i++)
        cusp_speed[i] *= DEGTORAD;
    if (ascmc_speed != NULL)
      for (i = 0; i < SE_NASCMC; i++)
        ascmc_speed[i] *= DEGTORAD;
  }
  if (retc_makr < 0)
    return retc_makr;
  return retc;
}

int CALL_CONV swe_houses_ex2(double tjd_ut,
                                int32 iflag, 
				double geolat,
				double geolon,
				int hsys,
				double *cusp,
				double *ascmc,
			        double *cusp_speed,
				double *ascmc_speed,
				char *serr)
{
  return swe_ctx_houses_ex2(&swed, tjd_ut, iflag, geolat, geolon, hsys, cusp, ascmc, cusp_speed, ascmc_speed, serr);
}


/*
 * houses to sidereal
 * ------------------
 * there are two methods: 
 * a) the traditional one
 *    houses are computed tropically, then nutation and the ayanamsa
 *    are subtracted.
 * b) the projection on the ecliptic of t0
 *    The house computation is then as follows:
 *
 * Be t the birth date and t0 the epoch at which ayanamsa = 0.
 * 1. Compute the angle between the mean ecliptic at t0 and 
 *    the true equator at t.
 *    The intersection point of these two circles we call the 
 *    "auxiliary vernal point", and the angle between them the 
 *    "auxiliary obliquity".
 * 2. Compute the distance of the auxiliary vernal point from the 
 *    vernal point at t. (this is a section on the equator)
 * 3. subtract this value from the armc of t = aux. armc.
 * 4. Compute the axes and houses for this aux. armc and aux. obliquity.
 * 5. Compute the distance between the auxiliary vernal point and the
 *    vernal point at t0 (this is the ayanamsa at t, measured on the
 *    ecliptic of t0)
 * 6. subtract this distance from all house cusps.
 * 7. subtract ayanamsa_t0 from all house cusps.
 */
/* Sidereal houses in the ECL_T0 (ssypl == 0) and SSY_PLANE (ssypl == 1)
 * modes, the procedures described above and below (until 3.01 two functions
 * sidereal_houses_ecl_t0() and sidereal_houses_ssypl() with the same
 * skeleton). */
static int sidereal_houses_frame(struct swe_data *swed, int ssypl, double tjde, 
			   int32 iflag,
                           double armc, 
                           double eps, 
                           double *nutlo, 
                           double lat, 
			   int hsys, 
                           double *cusp, 
                           double *ascmc,
			   double *cusp_speed,
			   double *ascmc_speed,
			   char *serr)
{
  int i, retc = OK;
  double x0[6];
  double epsx, eps2000 = 0, dvpx, dvpxe, x00 = 0;
  double armcx;
  struct sid_data *sip = &swed->sidd;
  int ito;
  int ihs = toupper(hsys);
  int ihs2 = hsys;
  if (ihs == 'G')
    ito = 36;
  else
    ito = 12;
  // whole sign houses: computed as equal houses, cut to the sidereal sign
  // boundaries below (since 3.02, as in sidereal_houses_trad())
  if (ihs == 'W')
    ihs2 = 'E';
  /* steps 1, 2 and 5: auxiliary obliquity, distance dvpx of the auxiliary
   * vernal point from the vernal point at t (ECL_T0) or from the mean vernal
   * point at t (SSY_PLANE), distance dvpxe of the auxiliary vernal point from
   * the vernal point of t0 (ECL_T0) or from the sidereal zero point of 2000
   * (SSY_PLANE) */
  if (ssypl) {
    eps2000 = swi_epsiln(swed, J2000, 0);
    ssypl_frame(swed, tjde, eps, nutlo, &dvpx, &epsx, &dvpxe);
  } else {
    ecl_t0_frame(swed, tjde, eps, nutlo, &dvpx, &epsx, &dvpxe);
  }
  /* auxiliary armc */
  armcx = swe_degnorm(armc - dvpx);        /* 3 */
  /* compute axes and houses: */
  retc = swe_ctx_houses_armc_ex2(swed, armcx, lat, epsx, ihs2, cusp, ascmc, cusp_speed, ascmc_speed, serr);  /* 4 */
  /* On failure only the twelve Porphyry cusps exist, and swe_houses_armc_ex2()
   * has cleared 13 to 36. The loops below would otherwise subtract the ayanamsa
   * from those cleared elements and hand the caller values that look like
   * ordinary cusps rather than the "not computed" they are. */
  if (retc < 0)
    ito = 12;
  if (ssypl) {
    /* ayanamsa between t0 and J2000, measured on solar system plane: */
    /* position of zero point of t0 */
    x0[0] = 1; 
    x0[1] = x0[2] = 0; 
    /* zero point of t0 in J2000 system */
    if (sip->t0 != J2000)
      swi_precess(swed, x0, sip->t0, 0, J_TO_J2000);
    /* zero point to ecliptic 2000 */
    swi_coortrf(x0, x0, eps2000);
    /* to solar system plane */
    swi_cartpol(x0, x0); 
    x0[0] -= SSY_PLANE_NODE_E2000;
    swi_polcart(x0, x0);
    swi_coortrf(x0, x0, SSY_PLANE_INCL);
    swi_cartpol(x0, x0);
    x0[0] += SSY_PLANE_NODE;
    x00 = x0[0] * RADTODEG;                       /* 7 */
  }
  // ECL_T0: steps 6, 7 (x00 = 0); SSY_PLANE: steps 6, 8, 9
  for (i = 1; i <= ito; i++) {
    cusp[i] = swe_degnorm(cusp[i] - dvpxe - sip->ayan_t0 - x00);
    if (ihs == 'W')  // whole sign houses
      cusp[i] -= fmod(cusp[i], 30);
  }
  // ascmc[8], ascmc[9] stay 0 (until 3.01 "<= SE_NASCMC" shifted ascmc[8])
  for (i = 0; i < SE_NASCMC; i++) {
    if (i == 2)	/* armc */
      continue;
    ascmc[i] = swe_degnorm(ascmc[i] - dvpxe - sip->ayan_t0 - x00);
  }
  if (ihs == 'N') { /* 1 = 0° Aries; also 'n' since 3.02 */
    for (i = 1; i <= ito; i++) {
      cusp[i] = (i - 1) * 30;
    }
  }
  if (cusp_speed != NULL || ascmc_speed != NULL)
    sidereal_frame_speeds(swed, ssypl, tjde, iflag, ihs, ito, cusp_speed, ascmc_speed);
  // whole sign and 0 Aries cusps stand still in the sidereal frame
  if ((ihs == 'W' || ihs == 'N') && cusp_speed != NULL) {
    for (i = 1; i <= ito; i++)
      cusp_speed[i] = 0;
  }
  return retc;
}

/* Common part of ecl_t0_frame() and ssypl_frame() (until 3.01 a copy in
 * each): x[0..5] is the zero point of the sidereal plane and its motion, on
 * the mean equator of tjde; to the true equator, auxiliary obliquity epsx,
 * auxiliary vernal point, its distance dvpx from the vernal point on the
 * equator and dvpxe from the zero point on the sidereal plane. */
static void aux_vernal_point(double *x, double eps, double *nutlo, double *dvpx, double *epsx, double *dvpxe)
{
  int j;
  double xvpx[6], x2[6], xnorm[6];
  double rxy, rxyz, c2, sgn, fac;
  // to true equator of tjde
  swi_coortrf(x, x, (eps - nutlo[1]) * DEGTORAD);
  swi_coortrf(x+3, x+3, (eps - nutlo[1]) * DEGTORAD);
  swi_cartpol_sp(x, x);
  x[0] += nutlo[0] * DEGTORAD;
  swi_polcart_sp(x, x);
  swi_coortrf(x, x, -eps * DEGTORAD);
  swi_coortrf(x+3, x+3, -eps * DEGTORAD);
  /* now, we have the moving point precessed to tjd_et.
   * next, we compute the auxiliary epsilon: */
  swi_cross_prod(x, x+3, xnorm);
  rxy =  xnorm[0] * xnorm[0] + xnorm[1] * xnorm[1];
  c2 = (rxy + xnorm[2] * xnorm[2]);
  rxyz = sqrt(c2);
  rxy = sqrt(rxy);
  *epsx = asin(rxy / rxyz) * RADTODEG;           /* 1a */
  /* auxiliary vernal point */
  if (fabs(x[5]) < 1e-15)
    x[5] = 1e-15;
  fac = x[2] / x[5];
  sgn = x[5] / fabs(x[5]);
  for (j = 0; j <= 2; j++)
    xvpx[j] = (x[j] - fac * x[j+3]) * sgn;      /* 1b */
  /* distance of the auxiliary vernal point from 
   * the (mean) vernal point at tjd_et (a section on the equator): */
  swi_cartpol(xvpx, x2);
  *dvpx = x2[0] * RADTODEG;                      /* 2 */
  // distance from the zero point of the sidereal plane (a section on it)
  *dvpxe = swi_vec_angle(x, xvpx) * RADTODEG;  /* 5 */
}

/* Frame of the ECL_T0 mode at tjde (steps 1, 2 and 5 of the procedure
 * above): the distance dvpx of the auxiliary vernal point from the vernal
 * point at tjde, on the equator; the auxiliary obliquity epsx; the distance
 * dvpxe of the auxiliary vernal point from the vernal point of t0, on the
 * ecliptic of t0. eps is the true obliquity and nutlo the nutation of tjde,
 * in degrees. */
static void ecl_t0_frame(struct swe_data *swed, double tjde, double eps, double *nutlo, double *dvpx, double *epsx, double *dvpxe)
{
  double x[6], epst0;
  struct sid_data *sip = &swed->sidd;
  /* epsilon at t0 */
  epst0 = swi_epsiln(swed, sip->t0, 0);
  /* cartesian coordinates of an imaginary moving body on the
   * the mean ecliptic of t0; we take the vernal point: */
  x[0] = x[4] = 1; 
  x[1] = x[2] = x[3] = x[5] = 0;
  /* to equator */
  swi_coortrf(x, x, -epst0);
  swi_coortrf(x+3, x+3, -epst0);
  /* to tjd_et */
  swi_precess(swed, x, sip->t0, 0, J_TO_J2000);
  swi_precess(swed, x, tjde, 0, J2000_TO_J);
  swi_precess(swed, x+3, sip->t0, 0, J_TO_J2000);
  swi_precess(swed, x+3, tjde, 0, J2000_TO_J);
  aux_vernal_point(x, eps, nutlo, dvpx, epsx, dvpxe);
  if (tjde < sip->t0)
    *dvpxe = -*dvpxe;
}

/*
 * Be t the birth date and t0 the epoch at which ayanamsa = 0.
 * 1. Compute the angle between the solar system rotation plane and 
 *    the true equator at t.
 *    The intersection point of these two circles we call the 
 *    "auxiliary vernal point", and the angle between them the 
 *    "auxiliary obliquity".
 * 2. Compute the distance of the auxiliary vernal point from the 
 *    zero point at t. (this is a section on the equator)
 * 3. subtract this value from the armc of t = aux. armc.
 * 4. Compute the axes and houses for this aux. armc and aux. obliquity.
 * 5. Compute the distance between the auxiliary vernal point at t
 *    and the zero point of the solar system plane J2000
 *    (a section measured on the solar system plane)
 * 6. subtract this distance from all house cusps.
 * 7. compute the ayanamsa of J2000 on the solar system plane, 
 *    referred to t0
 * 8. subtract ayanamsa_t0 from all house cusps.
 * 9. subtract ayanamsa_2000 from all house cusps.
 */

/* Frame of the SSY_PLANE mode at tjde (steps 1, 2 and 5 of the procedure
 * above): the distance dvpx of the auxiliary vernal point from the mean
 * vernal point at tjde, on the equator; the auxiliary obliquity epsx; the
 * distance dvpxe of the auxiliary vernal point from the sidereal zero point
 * of 2000, on the solar system plane. eps is the true obliquity and nutlo
 * the nutation of tjde, in degrees. */
static void ssypl_frame(struct swe_data *swed, double tjde, double eps, double *nutlo, double *dvpx, double *epsx, double *dvpxe)
{
  double x[6], eps2000;
  eps2000 = swi_epsiln(swed, J2000, 0);
  /* cartesian coordinates of the zero point on the
   * the solar system rotation plane */
  x[0] = x[4] = 1; 
  x[1] = x[2] = x[3] = x[5] = 0;
  /* to ecliptic 2000 */
  swi_coortrf(x, x, -SSY_PLANE_INCL);
  swi_coortrf(x+3, x+3, -SSY_PLANE_INCL);
  swi_cartpol_sp(x, x);
  x[0] += SSY_PLANE_NODE_E2000;
  swi_polcart_sp(x, x);
  /* to equator 2000 */
  swi_coortrf(x, x, -eps2000);
  swi_coortrf(x+3, x+3, -eps2000);
  /* to mean equator of t */
  swi_precess(swed, x, tjde, 0, J2000_TO_J);
  swi_precess(swed, x+3, tjde, 0, J2000_TO_J);
  aux_vernal_point(x, eps, nutlo, dvpx, epsx, dvpxe);
                /* (always positive for dates after 5400 bc) */
  *dvpxe -= SSY_PLANE_NODE * RADTODEG;
}

/* Speeds in the ECL_T0 (ssypl == 0) and SSY_PLANE (ssypl == 1) modes.
 * There the cusps are f(armc - dvpx, epsx) - dvpxe - const, and the speeds
 * that swe_houses_armc_ex2() returns are df/d(armcx) * ARMCS. As everywhere
 * the obliquity, here epsx, is held fixed; what is added is the motion of the
 * frame: armcx moves at ARMCS - d(dvpx)/dt, and the frame turns at
 * d(dvpxe)/dt on the sidereal plane. This takes the place of the ayanamsa
 * rate that sidereal_houses_trad() subtracts; copying that rate would be
 * wrong here, because these modes compute the houses on another plane and
 * their cusps are not the tropical ones shifted by the ayanamsa.
 * The rates are central differences over 0.2 day, with obliquity and
 * nutation of the neighbouring dates computed as in swe_houses_ex2(). In the
 * ECL_T0 mode dvpxe changes sign at t0 (see ecl_t0_frame()), and with
 * nutation the cusps jump there (by about 25 arcsec for SE_SIDM_J2000 at
 * lat 47.4); within 0.1 day of t0 the difference is therefore taken on the
 * side of tjde, the side whose positions sidereal_houses_frame() returns.
 * armc (ascmc[2]) is armcx in these modes and gets ARMCS - d(dvpx)/dt;
 * 0 Aries cusps ('N') stand still. Before 2026-11-13 these modes returned the
 * speeds without the frame terms, about 4e-5 degrees per day too large. */
static void sidereal_frame_speeds(struct swe_data *swed, int ssypl, double tjde, int32 iflag, int hsys, int ito, double *cusp_speed, double *ascmc_speed)
{
  int i, k;
  double t, t1 = tjde - 0.1, t2 = tjde + 0.1;
  double epsm, nut[2], dvpx[2], epsx, dvpxe[2], ddvpx, ddvpxe, fac;
  struct sid_data *sip = &swed->sidd;
  if (!ssypl) {
    if (tjde >= sip->t0 && t1 < sip->t0) {
      t1 = tjde;
      t2 = tjde + 0.2;
    } else if (tjde < sip->t0 && t2 >= sip->t0) {
      t1 = tjde - 0.2;
      t2 = tjde;
    }
  }
  for (k = 0; k < 2; k++) {
    t = (k == 0) ? t1 : t2;
    epsm = swi_epsiln(swed, t, 0) * RADTODEG;
    swi_nutation(swed, t, 0, nut);
    for (i = 0; i < 2; i++)
      nut[i] *= RADTODEG;
    if (iflag & SEFLG_NONUT)
      nut[0] = nut[1] = 0;
    if (ssypl)
      ssypl_frame(swed, t, epsm + nut[1], nut, &dvpx[k], &epsx, &dvpxe[k]);
    else
      ecl_t0_frame(swed, t, epsm + nut[1], nut, &dvpx[k], &epsx, &dvpxe[k]);
  }
  ddvpx = swe_difdeg2n(dvpx[1], dvpx[0]) / (t2 - t1);	/* degrees per day */
  ddvpxe = swe_difdeg2n(dvpxe[1], dvpxe[0]) / (t2 - t1);
  fac = 1 - ddvpx / ARMCS;
  if (cusp_speed != NULL && hsys != 'N')
    for (i = 1; i <= ito; i++)
      cusp_speed[i] = cusp_speed[i] * fac - ddvpxe;
  if (ascmc_speed != NULL)
    for (i = 0; i < SE_NASCMC; i++)
      ascmc_speed[i] = ascmc_speed[i] * fac - ((i == 2) ? 0 : ddvpxe);
}

/* common simplified procedure */
static int sidereal_houses_trad(struct swe_data *swed, double tjde,
			   int32 iflag,
                           double armc, 
                           double eps, 
                           double nutl, 
                           double lat, 
			   int hsys, 
                           double *cusp, 
                           double *ascmc,
			   double *cusp_speed,
			   double *ascmc_speed,
			   char *serr)
{
  int i, retc = OK;
  double ay, dayan = 0;
  int ito;
  int ihs = toupper(hsys);
  int ihs2 = ihs;
// ay = swe_get_ayanamsa(tjde);
//fprintf(stderr, "ay=%f\n", ay);
  retc = swe_ctx_get_ayanamsa_ex(swed, tjde, iflag, &ay, NULL);
  /* and its rate, for the speeds. Two extra evaluations of a function
   * that is smooth over a day; no house computation is involved. */
  if (cusp_speed != NULL || ascmc_speed != NULL) {
    double ay1, ay2;
    /* The Sunshine declination check inside swe_houses_armc_ex2(), reachable
     * from here with SEFLG_MOSEPH at dates where the obliquity passes 24
     * degrees, returns ERR with all four arrays set to zero. The zeros here
     * are a second safeguard, so that the rate loops at the bottom of this
     * function never read what the caller had in the speed arrays; every
     * other path overwrites them before they are read. */
    if (cusp_speed != NULL)
      for (i = 0; i <= ((ihs == 'G') ? 36 : 12); i++)
	cusp_speed[i] = 0;
    if (ascmc_speed != NULL)
      for (i = 0; i < SE_NASCMC; i++)
	ascmc_speed[i] = 0;
    if (swe_ctx_get_ayanamsa_ex(swed, tjde - 0.1, iflag, &ay1, NULL) >= 0
     && swe_ctx_get_ayanamsa_ex(swed, tjde + 0.1, iflag, &ay2, NULL) >= 0)
      dayan = swe_difdeg2n(ay2, ay1) / 0.2;	/* degrees per day */
  }
//fprintf(stderr, "ay=%f\n", ay);
//fprintf(stderr, "nutl=%f\n", nutl);
  if (ihs == 'G')
    ito = 36;
  else
    ito = 12;
  if (ihs == 'W')  /* whole sign houses: treat as 'E' and fix later */
    ihs2 = 'E';
//fprintf(stderr, "armc=%f\n", armc);
//if (hsys == 'P') fprintf(stderr, "ay=%f, t=%f %c", ay, tjde, (char) hsys);
  retc = swe_ctx_houses_armc_ex2(swed, armc, lat, eps, ihs2, cusp, ascmc, cusp_speed, ascmc_speed, serr);
  /* On failure only the twelve Porphyry cusps exist, and swe_houses_armc_ex2()
   * has cleared 13 to 36. The loops below would otherwise subtract the ayanamsa
   * from those cleared elements and hand the caller values that look like
   * ordinary cusps rather than the "not computed" they are. */
  if (retc < 0)
    ito = 12;
//if (hsys == 'P') fprintf(stderr, "  h1=%f", cusp[1]);
  for (i = 1; i <= ito; i++) {
    //cusp[i] = swe_degnorm(cusp[i] - ay - nutl);
    cusp[i] = swe_degnorm(cusp[i] - ay);
    if (ihs == 'W') /* whole sign houses */
      cusp[i] -= fmod(cusp[i], 30);
  }
  if (ihs == 'N') { /* 1 = 0° Aries */
    for (i = 1; i <= ito; i++) {
      cusp[i] = (i - 1) * 30;
    }
  }
  /* Whole sign and 0 Aries cusps sit on sign boundaries and stand still
   * between ingresses. Case 'W' in CalcH() zeroes their speeds, but it is
   * never reached from here: 'W' is computed as equal houses through ihs2
   * above and the sign boundaries are imposed afterwards, so without this the
   * equal house speeds would survive on cusps the truncation has just pinned,
   * which is the defect this patch removes on the tropical path. 'N' is
   * already zero and is included so the two cannot drift apart. */
  if ((ihs == 'W' || ihs == 'N') && cusp_speed != NULL) {
    for (i = 1; i <= ito; i++)
      cusp_speed[i] = 0;
  }
  for (i = 0; i < SE_NASCMC; i++) {
    if (i == 2)	/* armc */
      continue;
    //ascmc[i] = swe_degnorm(ascmc[i] - ay - nutl);
    ascmc[i] = swe_degnorm(ascmc[i] - ay);
  }
//if (hsys == 'P') fprintf(stderr, " => %f\n", cusp[1]);
  /* Every longitude above has had the ayanamsa subtracted from it and no
   * speed has had its rate subtracted, so a sidereal call returned exactly
   * the tropical speeds beside sidereal positions. The term is the rate of
   * the ayanamsa, about 0.145 arc seconds per day for Fagan/Bradley, which
   * is 4.0e-5 degrees and shows in the last digits swetest prints. armc is
   * not shifted and keeps its tropical rate. Whole sign
   * and 0 Aries cusps are excluded: they are pinned to sidereal sign
   * boundaries, which do not move in the sidereal frame at all. */
  /* Not conditioned on retc. Inside the polar circle several systems fall
   * back to Porphyry and return ERR having written every element, and the
   * loop above has already taken the ayanamsa off those positions; skipping
   * the speeds there would leave exactly the inconsistency this patch exists
   * to remove, on every date at such latitudes. On the Sunshine declination
   * check swe_houses_armc_ex2() returns ERR with all arrays set to zero, and
   * the speed arrays are also zeroed before the call above, so these loops
   * read defined values on that path too. */
  if (dayan != 0) {
    /* The whole sign and 0 Aries carve-out is about cusps: those sit on
     * sidereal sign boundaries and do not move in the sidereal frame at all.
     * ascmc is not a house system quantity, the loop above shifts it by the
     * ayanamsa for every letter including W and N, and its speeds need the
     * rate for every letter too. */
    if (cusp_speed != NULL && ihs != 'W' && ihs != 'N')
      for (i = 1; i <= ito; i++)
	cusp_speed[i] -= dayan;
    if (ascmc_speed != NULL)
      for (i = 0; i < SE_NASCMC; i++)
	if (i != 2)	/* armc */
	  ascmc_speed[i] -= dayan;
  }
  return retc;
}

// For explanation see function swe_houses_armc_ex2() below.
int CALL_CONV swe_ctx_houses_armc(struct swe_data *swed, 
				double armc,
				double geolat,
				double eps,
				int hsys,
				double *cusp,
				double *ascmc)
{
  return swe_ctx_houses_armc_ex2(swed, armc, geolat, eps, hsys, cusp, ascmc, NULL, NULL, NULL);
}

int CALL_CONV swe_houses_armc(
				double armc,
				double geolat,
				double eps,
				int hsys,
				double *cusp,
				double *ascmc)
{
  return swe_ctx_houses_armc(&swed, armc, geolat, eps, hsys, cusp, ascmc);
}


/* 
 * Function returns OK or ERR.
 * this function is required for very special computations
 * where no date is given for house calculation,
 * e.g. for composite charts or progressive charts.
 * cusps are returned in double cusp[13],
 *                           or cusp[37] with house system 'G'.
 * cusp[1...12]	  houses 1 - 12
 * ascmc[0...10]  additional points:
 *                ascmc[0] = ascendant
 *                ascmc[1] = mc
 *                ascmc[2] = armc
 *                ascmc[3] = vertex
 *                ascmc[4] = equasc		* "equatorial ascendant" *
 *                ascmc[5] = coasc1		* "co-ascendant" (W. Koch) *
 *                ascmc[6] = coasc2		* "co-ascendant" (M. Munkasey) *
 *                ascmc[7] = polasc		* "polar ascendant" (M. Munkasey) *
 * cusp_speed[1...12]  speeds (daily motions) of the cusps.
 * ascmc_speed[0...10] speeds (daily motions) of the additional points.
 * serr           error message or warning
 */
int CALL_CONV swe_ctx_houses_armc_ex2(struct swe_data *swed, 
				double armc,
				double geolat,
				double eps,
				int hsys,
				double *cusp,
				double *ascmc,
				double *cusp_speed,
				double *ascmc_speed,
				char *serr)
{
  struct houses h, hm1, hp1;
  int i, retc = 0, rm1, rp1;
  int ito;
  if (toupper(hsys) == 'G')
    ito = 36;
  else
    ito = 12;
  armc = swe_degnorm(armc);
  h.do_speed = FALSE;
  h.do_hspeed = FALSE;
  if (ascmc_speed != NULL || cusp_speed != NULL)
    h.do_speed = TRUE;	// is needed if cusp_speed wanted
  if (cusp_speed != NULL)
    h.do_hspeed = TRUE;
  if (toupper(hsys) ==  'I') {	// declination for sunshine houses
    swi_init_swed_if_start(swed);	// swed.saved_sundec must survive the first initialisation
    if (ascmc[9] == 99) {
      h.sundec = 0;
      if (swed->saved_sundec != 99) h.sundec = swed->saved_sundec;
    } else {
      h.sundec = ascmc[9];
      swed->saved_sundec = h.sundec;
    }
    if (h.sundec < -24 || h.sundec > 24) {
      if (serr != NULL)
        sprintf(serr, "House system I (Sunshine) needs valid Sun declination in ascmc[9]");
      /* Every other return from this function writes the caller's arrays;
       * this one returned with all four untouched, and the sidereal wrappers
       * then subtract the ayanamsa from whatever the caller had there and
       * hand it back through swe_degnorm() looking like a longitude. Zeros
       * instead. ascmc[9] is the caller's own input and is left as passed. */
      cusp[0] = 0;
      for (i = 1; i <= ito; i++)
        cusp[i] = 0;
      if (cusp_speed != NULL) {
        cusp_speed[0] = 0;
        for (i = 1; i <= ito; i++)
          cusp_speed[i] = 0;
      }
      for (i = 0; i < 9; i++)
        ascmc[i] = 0;
      if (ascmc_speed != NULL) {
        for (i = 0; i < 10; i++)
          ascmc_speed[i] = 0;
      }
      return ERR;
    }
  }
  retc = CalcH(armc, geolat, eps, (char)hsys, &h);
  cusp[0] = 0;
  if (h.do_hspeed) cusp_speed[0] = 0;
  // on failure, we only have 12 Porphyry cusps
  if (retc < 0) {
    /* The caller sized the array for the house system it asked for, and
     * for Gauquelin sectors that is cusp[37]. Copying only the twelve
     * Porphyry cusps leaves 13 to 36 holding whatever the caller had
     * there, which for a fresh automatic array is uninitialised stack.
     * They are cleared before ito is clamped, so that a failure returns
     * a defined value in every element it is documented to fill. */
    for (i = 13; i <= ito; i++) {
      cusp[i] = 0;
      if (h.do_hspeed) cusp_speed[i] = 0;
    }
    ito = 12;
    if (serr != NULL) strcpy(serr, h.serr);
  }
  for (i = 1; i <= ito; i++) {
    cusp[i] = h.cusp[i];
    if (h.do_hspeed) cusp_speed[i] = h.cusp_speed[i];   
  }
  ascmc[0] = h.ac;        /* Asc */    
  ascmc[1] = h.mc;        /* Mid */    
  ascmc[2] = armc;   
  ascmc[3] = h.vertex;
  ascmc[4] = h.equasc;
  ascmc[5] = h.coasc1;	/* "co-ascendant" (W. Koch) */
  ascmc[6] = h.coasc2;	/* "co-ascendant" (M. Munkasey) */
  ascmc[7] = h.polasc;	/* "polar ascendant" (M. Munkasey) */
  for (i = SE_NASCMC; i < 10; i++)
    ascmc[i] = 0;
  if (toupper(hsys) ==  'I') 	// declination for sunshine houses
    ascmc[9] = h.sundec ;
  if (h.do_speed && ascmc_speed != NULL) {
    ascmc_speed[0] = h.ac_speed;        /* Asc */    
    ascmc_speed[1] = h.mc_speed;        /* Mid */    
    ascmc_speed[2] = h.armc_speed;   
    ascmc_speed[3] = h.vertex_speed;
    ascmc_speed[4] = h.equasc_speed;
    ascmc_speed[5] = h.coasc1_speed;	/* "co-ascendant" (W. Koch) */
    ascmc_speed[6] = h.coasc2_speed;	/* "co-ascendant" (M. Munkasey) */
    ascmc_speed[7] = h.polasc_speed;	/* "polar ascendant" (M. Munkasey) */
    for (i = SE_NASCMC; i < 10; i++)
      ascmc_speed[i] = 0;
  }
  /* The house systems now compute cusp_speed in their own case blocks, so
   * do_interpol is normally clear. It is still honoured, and is also raised
   * here if any analytic speed came back non-finite, so that the generic
   * interpolation below remains available as a fallback rather than letting
   * a NaN or an infinity reach the caller. It exists so that a future house
   * system, or an input outside what has been examined, degrades to the old
   * behaviour instead of returning garbage.
   * The cusp itself is tested as well, because a finite speed beside a
   * non-finite position is not a usable answer either, and the analytic code
   * does produce one: AscDash() decides on d > VERY_SMALL, which is false for
   * a NaN, and so returns 0 rather than propagating it. Sunshine house system
   * 'I' leaves a NaN in some cusps at latitudes beyond about 70 degrees, and
   * reporting those cusps as standing still would hide it. Interpolating a
   * NaN position gives a NaN speed, which is what the caller saw before this
   * patch. */
  if (h.do_hspeed && ! h.do_interpol) {
    for (i = 1; i <= ito; i++) {
      if (! (cusp_speed[i] > -1e300 && cusp_speed[i] < 1e300)
       || ! (cusp[i] > -1e300 && cusp[i] < 1e300)) {
	h.do_interpol = TRUE;
	break;
      }
    }
  }
  if (h.do_interpol) {	// must compute cusp_speed via interpolation
    double dt = 1.0 / 86400;
    double darmc = dt * ARMCS;
    hm1.do_speed = FALSE;
    hm1.do_hspeed = FALSE;
    hp1.do_speed = FALSE;
    hp1.do_hspeed = FALSE;
    if (toupper(hsys) ==  'I') {
      hm1.sundec = h.sundec;
      hp1.sundec = h.sundec;
    }
    rm1 = CalcH(armc - darmc, geolat, eps, (char)hsys, &hm1);
    rp1 = CalcH(armc + darmc, geolat, eps, (char)hsys, &hp1);
    if (rp1 >= 0 && rm1 >=0) {
      if (fabs(swe_difdeg2n(hp1.ac, h.ac)) > 90) {
	hp1 = h;	// use only upper interval
	dt = dt / 2;
      } else if (fabs(swe_difdeg2n(hm1.ac, h.ac)) > 90) {
	hm1 = h;	// use only lower interval
	dt = dt / 2;
      }
      /* ito, not 12. With Gauquelin sectors there are 36 cusps and the guard
       * above scans all 36, so filling only 12 here would leave the bad speed
       * in place in exactly the case that raised do_interpol. ito is 36 only
       * when CalcH returned OK, and the rp1/rm1 test above covers the two
       * offset samples, so all 36 are known good whenever this runs. */
      for (i = 1; i <= ito; i++) {
	double dx = swe_difdeg2n(hp1.cusp[i], hm1.cusp[i]);
	cusp_speed[i] = dx / 2 / dt ;
      }
    }
  }
  return retc;
}

int CALL_CONV swe_houses_armc_ex2(
				double armc,
				double geolat,
				double eps,
				int hsys,
				double *cusp,
				double *ascmc,
				double *cusp_speed,
				double *ascmc_speed,
				char *serr)
{
  return swe_ctx_houses_armc_ex2(&swed, armc, geolat, eps, hsys, cusp, ascmc, cusp_speed, ascmc_speed, serr);
}


/* for APC houses */
/* n  number of house
 * ph geographic latitude 
 * e  ecliptic obliquity
 * az armc
 */
/* Derivative of apc_sector() with respect to az, scaled by ARMCS to give
 * degrees per day. Mirrors apc_sector() line for line; if that changes, this
 * has to change with it.
 * APC, introduced by L. Knegt and used by the Dutch Werkgemeenschap van
 * Astrologen, divides the diurnal and nocturnal arcs of the Ascendant into
 * equal segments and carries great circles from the north point through them
 * (astro.com/swisseph/sweph_ht_e.htm), so
 * cusp 1 is the Ascendant and cusp 10 the MC exactly, and those two take
 * ac_speed and mc_speed rather than this function. Cusps 12-6, 11-5, 2-8 and
 * 3-9 are not exactly opposite in this system, which is why case 'Y' is
 * excluded from the mirroring below and each of the twelve is computed here. Differentiating
 *   kv = atan(T cos az / (1 + T sin az)),  T = tan(ph) tan(e)
 * gives the compact
 *   dkv/daz = -T (sin az + T) / (1 + T^2 + 2 T sin az),
 * and the rest follows by the chain rule through sin(kv), a and the final
 * atan2.
 * Being analytic, this stays correct where the Ascendant turns arbitrarily
 * fast, which is exactly where differencing the position fails. */
static double apc_sector_speed(int n, double ph, double e, double az)
{
   int k, is_below_hor = 0;
   double kv, dkv = 0, T, den, a, da, skv, dskv, P, N, D, dN, dD;
   /* CalcH() clamps fi to exactly 90 - VERY_SMALL before the switch, so for a
    * valid latitude this test is never true; it catches latitudes outside
    * +-90. Kept to match apc_sector(), which guards the same way. */
   if (fabs(ph * RADTODEG) > 90 - VERY_SMALL) {
     kv = 0;
   } else {
     T = tan(ph) * tan(e);
     kv = atan(T * cos(az) / (1 + T * sin(az)));
     /* A sum of squares rather than 1 + T*T + 2*T*sin(az). The two are the
     * same number, but the second is a difference of near-equal quantities
     * when |T| approaches 1 with sin(az) near -1, and it can round to exactly
     * zero there. The guard below then fires and reports twelve moving cusps
     * as stationary, which is worse than the interpolation it replaces. This
     * form cannot cancel and cannot come out negative. */
    den = (1 + T * sin(az)) * (1 + T * sin(az)) + (T * cos(az)) * (T * cos(az));
     if (fabs(den) < VERY_SMALL_DENOM)
       return 0;
     dkv = -T * (sin(az) + T) / den;
   }
   /* apc_sector() uses the declination of the Ascendant only through the
    * product tan(dasc) * tan(ph), which the ascensional difference relation
    * makes equal to sin(kv). Differentiating that form rather than the round
    * trip through dasc keeps this function defined on the equator, where the
    * round trip is 0/0. Upstream apc_sector() breaks that tie with a constant
    * and returns wrong cusps within 1e-10 degrees of the equator; this
    * derivative follows the corrected form, so in that band it will not agree
    * with an unpatched apc_sector(). Everywhere else the two forms agree to a
    * few units in the last place and it makes no difference. */
   skv = sin(kv);
   dskv = cos(kv) * dkv;
   if (n < 8) {
     is_below_hor = 1;
     k = n - 1;
   } else {
     k = n - 13;
   }
   if (is_below_hor) {
     a = kv + az + PI/2 + k * (PI/2 - kv) / 3;
     da = dkv * (1 - k / 3.0) + 1;
   } else {
     a = kv + az + PI/2 + k * (PI/2 + kv) / 3;
     da = dkv * (1 + k / 3.0) + 1;
   }
   a = swe_radnorm(a);
   P = tan(ph);
   N = skv * sin(az) + sin(a);
   D = cos(e) * (skv * cos(az) + cos(a)) + sin(e) * P * sin(az - a);
   dN = dskv * sin(az) + skv * cos(az) + cos(a) * da;
   dD = cos(e) * (dskv * cos(az) - skv * sin(az) - sin(a) * da)
      + sin(e) * P * cos(az - a) * (1 - da);
   if (N * N + D * D < VERY_SMALL_DENOM)	/* atan2() has no direction */
     return 0;
   return (dN * D - N * dD) / (N * N + D * D) * ARMCS;
}

static double apc_sector(int n, double ph, double e, double az)
{
   int k, is_below_hor = 0;
   double kv, a, skv, dret;
   /* kv: ascensional difference of the ascendant */
   if (fabs(ph * RADTODEG) > 90 - VERY_SMALL) {
     kv = 0;
   } else {
     kv   = atan(tan(ph) * tan(e) * cos(az)/(1 + tan(ph) * tan(e) * sin(az)));
   }
   /* The declination of the ascendant, dasc, only ever entered this function
    * as the product tan(dasc) * tan(ph), and the ascensional difference
    * relation sin(kv) = tan(ph) * tan(dasc) says that product is sin(kv).
    * Forming dasc = atan(sin(kv) / tan(ph)) and multiplying by tan(ph) again
    * is a round trip that is 0/0 on the equator, where both sin(kv) and
    * tan(ph) vanish. The old code broke the tie there with a constant dasc,
    * which made the product some 2e12 times too large and returned cusps that
    * were not the ascendant and descendant at all. Taking sin(kv) directly
    * removes the round trip and the special case together, and agrees with
    * the old form to a few units in the last place wherever it was defined. */
   skv = sin(kv);
   /* note, at polar circles, when the mc sinks below the horizon,
    * kv, and with it skv, changes sign in the above formula.
    * this is what we need, because the ascendand jumps by 180 deg */
   /* printf("%f, %f\n", kv*RADTODEG, skv); */
   if (n < 8) {
     is_below_hor = 1;  /* 1 and 7 are included here */
     k = n - 1;
   } else {
     k = n - 13;
   }
   /* az + PI/2 + kv = armc + 90 + asc. diff. = right ascension of ascendant
    * PI/2 +- kv = semi-diurnal or seminocturnal arc of ascendant 
    * a = right ascension of house cusp on apc circle (ascendant-parallel
    * circle), whose declination is the ascendant's */
   if (is_below_hor) {
     a = kv + az + PI/2 + k * (PI/2 - kv) / 3;
   } else {
     a = kv + az + PI/2 + k * (PI/2 + kv) / 3;
   }
   a = swe_radnorm(a);
   dret = atan2(skv * sin(az) + sin(a),
      cos(e) * (skv * cos(az) + cos(a)) + sin(e) * tan(ph) * sin(az - a));
   dret = swe_degnorm(dret * RADTODEG);
   return dret;
}

const char *CALL_CONV swe_house_name(int hsys)
{
  int h = hsys;
  if (h != 'i') h = toupper(h);
  switch (h) {
  case 'A': return "equal";
  case 'B': return "Alcabitius";
  case 'C': return "Campanus";
  case 'D': return "equal (MC)";
  case 'E': return "equal";
  case 'F': return "Carter poli-equ.";
  case 'G': return "Gauquelin sectors";
  case 'H': return "horizon/azimut";
  case 'I': return "Sunshine";
  case 'i': return "Sunshine/alt.";
  case 'J': return "Savard-A";
  case 'K': return "Koch";
  case 'L': return "Pullen SD";
  case 'M': return "Morinus";
  case 'N': return "equal/1=Aries";
  case 'O': return "Porphyry";
  case 'Q': return "Pullen SR";
  case 'R': return "Regiomontanus";
  case 'S': return "Sripati";
  case 'T': return "Polich/Page";
  case 'U': return "Krusinski-Pisa-Goelzer";
  case 'V': return "equal/Vehlow";
  case 'W': return "equal/ whole sign";
  case 'X': return "axial rotation system/Meridian houses";
  case 'Y': return "APC houses";
  default: return "Placidus";
  }
}

// How to deal with Sunshine houses if the southern crossing point of Equator
// and Ecliptic is under the horizon:
// We follow the proposal by Dieter Koch, who wants to keep it in analogy with
// Regiomontanus, where we keep the MC above the horizon, by switching it to the north.
// This results in an clockwise sequence of house cusps in the chart.
//
// One can argue that the MC should be kept south, even when it is under the horizon.
// This would keep the sequence of houses in the chart counterclockwise as usual.
// To achieve it, the offsets on the diurnal arcs must be inverted.
#define SUNSHINE_KEEP_MC_SOUTH	0		// must be 0 or 1

double swi_armc_to_mc(double armc, double eps)
{
  double tant, mc;
  if (fabs(armc - 90) > VERY_SMALL
      && fabs(armc - 270) > VERY_SMALL) {
    tant = tand(armc);
    mc = atand(tant / cosd(eps));
    if (armc > 90 && armc <= 270)
      mc = swe_degnorm(mc + 180);
  } else {
    if (fabs(armc - 90) <= VERY_SMALL)
      mc = 90;
    else
      mc = 270;
  } /*  if */
  return mc;
}

#define VERY_SMALL_PLAC_ITER (1.0 / 360000.0 )
/* Placidus or Gauquelin cusp ih by iteration of the pole height (until
 * 3.01 six copies in CalcH). rectasc: right ascension of the cusp's hour
 * circle, fh: pole height for the first approximation, pole arc =
 * asind(tanfi * tant) * mul / div, kfrac: fraction of the semi-arc (for the
 * speed and for the case tan(declination) = 0). Sets hsp->cusp[ih] and,
 * with do_hspeed, hsp->cusp_speed[ih]; ERR if it does not converge. */
static int plac_cusp_iter(struct houses *hsp, int ih, double rectasc, double fh, double mul, double div, double kfrac, double tanfi, double sine, double cose, int niter_max)
{
  double tant, f, cuspsv;
  int i;
  int tant_small;  /* the |tant| < VERY_SMALL branch fired and has already set
		    * the speed, so plac_speed() must not overwrite it with a
		    * pole height from an earlier iterate */
  tant = tand(asind(sine * sind(Asc1(rectasc, fh, sine, cose))));
  if (fabs(tant) < VERY_SMALL) {
    hsp->cusp[ih] = rectasc;
    if (hsp->do_hspeed) hsp->cusp_speed[ih] = AscDash(rectasc, atand(kfrac * tanfi), sine, cose);
    return OK;
  }
  /* pole height */
  f = atand(sind(asind(tanfi * tant) * mul / div) / tant);
  hsp->cusp[ih] = Asc1(rectasc, f, sine, cose);
  cuspsv = 0;
  tant_small = 0;
  for (i = 1; i <= niter_max; i++) {
    tant = tand(asind(sine * sind(hsp->cusp[ih])));
    if (fabs(tant) < VERY_SMALL) {
      hsp->cusp[ih] = rectasc;
      if (hsp->do_hspeed) hsp->cusp_speed[ih] = AscDash(rectasc, atand(kfrac * tanfi), sine, cose);
      tant_small = 1;
      break;
    }
    /* pole height */
    f = atand(sind(asind(tanfi * tant) * mul / div) / tant);
    hsp->cusp[ih] = Asc1(rectasc, f, sine, cose);
    if (i > 1 && fabs(swe_difdeg2n(hsp->cusp[ih], cuspsv)) < VERY_SMALL_PLAC_ITER)
      break;
    cuspsv = hsp->cusp[ih];
  }
  if (i >= niter_max)
    return ERR;
  if (hsp->do_hspeed && ! tant_small) hsp->cusp_speed[ih] = plac_speed(rectasc, hsp->cusp[ih], f, tanfi, kfrac, sine, cose);
  return OK;
}

/* local variables of CalcH(), shared with the functions of the house systems
 * (until 3.01 one function of 1300 lines) */
struct calch_vars {
  double th, fi, ekl;
  char hsy;
  double tane, tanfi, cosfi, sinfi, tant, sina, cosa, th2, mc0;
  double a, c, f, fh1, fh2, xh1, xh2, xs1, xs2, rectasc, ad3, acmc, vemc;
  int i, ih, ih2, retc;
  double sine, cose;
  double x[3], krHorizonLon; /* BK 14.02.2006 */
  int niter_max;
};
#define CALCH_OK 0
#define CALCH_PORPHYRY 1	/* switch to Porphyry houses */
static int calch_O(struct houses *hsp, struct calch_vars *v);

/* house system 'A', 'E', part of CalcH() */
static int calch_A(struct houses *hsp, struct calch_vars *v)
{
/* equal houses */
  v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
  if (v->acmc < 0) {
    /* within polar circle we swap AC/DC if AC is on wrong side */
    hsp->ac = swe_degnorm(hsp->ac + 180);
    hsp->cusp[1] = hsp->ac;
  }
  for (v->i = 2; v->i <=12; v->i++) {
    hsp->cusp[v->i] = swe_degnorm(hsp->cusp[1] + (v->i-1) * 30);
  }
  if (hsp->do_hspeed) {
    for (v->i = 1; v->i <=12; v->i++) {
	hsp->cusp_speed[v->i] = hsp->ac_speed;
    }
  }
  return CALCH_OK;
}

/* house system 'D', part of CalcH() */
static int calch_D(struct houses *hsp, struct calch_vars *v)
{
/* equal, begin  at MC */
  v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
  if (v->acmc < 0) {
    /* within polar circle we swap AC/DC if AC is on wrong side */
    hsp->ac = swe_degnorm(hsp->ac + 180);
  }
  hsp->cusp[10] = hsp->mc;
  for (v->i = 11; v->i <= 12; v->i++) 
    hsp->cusp[v->i] = swe_degnorm(hsp->cusp[10] + (v->i-10) * 30);
  for (v->i = 1; v->i <= 9; v->i++) 
    hsp->cusp[v->i] = swe_degnorm(hsp->cusp[10] + (v->i + 2) * 30);
  if (hsp->do_hspeed) {
    for (v->i = 1; v->i <=12; v->i++) {
	hsp->cusp_speed[v->i] = hsp->mc_speed;
    }
  }
  return CALCH_OK;
}

/* house system 'C', part of CalcH() */
static int calch_C(struct houses *hsp, struct calch_vars *v)
{
// Campanus houses:
  // Prime vertical is divided into 3 parts of 30° each, great circles from
  // north point to south point go through these points and intersect ecliptic.
  // pole height = shortest distance of plane from North pole,
  // measured along declination circle.
  // NP = North Pole, N = north point, P11 = house 11 point in prime vertical
  // triangle NP - N - P11 , angle 30 at N, side fi between NP and N
  // sin fh1 = sin fi * sin 30°,
  v->fh1 = asind(sind (v->fi) / 2);
  // triangle NP - N - P12 , angle 60 at N, side fi between NP and N
  // sin fh2 = sin fi * sin 60°,
  v->fh2 = asind(sqrt (3.0) / 2 * sind(v->fi)); 
  v->cosfi = cosd(v->fi);
  if (fabs(v->cosfi) == 0) {	/* '==' should be save! */ 
    if (v->fi > 0)
	v->xh1 = v->xh2 = 90; /* cosfi = VERY_SMALL; */
    else
	v->xh1 = v->xh2 = 270; /* cosfi = -VERY_SMALL; */
  } else {
    // triangle formed by equator, prime vertical, great circle 
    // through P11, S and N
    // with right angle between prime vertical and great circle
    // side length xh1 on equ, 60 on prime vertical, angle fi between
    // tan xh1 = tan 60 / cos fi = √3 / cos fi
    v->xh1 = atand(sqrt (3.0) / v->cosfi);	
    // side length xh2 on equ, 30° on prime vertical, angle fi between
    // tan xh2 = tan 30 / cos fi = 1/√3 / cos fi
    v->xh2 = atand(1 / sqrt (3.0) / v->cosfi);
  }
  hsp->cusp[11] = Asc1(v->th + 90 - v->xh1, v->fh1, v->sine, v->cose);
  hsp->cusp[12] = Asc1(v->th + 90 - v->xh2, v->fh2, v->sine, v->cose);
  hsp->cusp[2] = Asc1(v->th + 90 + v->xh2, v->fh2, v->sine, v->cose);
  hsp->cusp[3] = Asc1(v->th + 90 + v->xh1, v->fh1, v->sine, v->cose);
  if (hsp->do_hspeed) {
    hsp->cusp_speed[11] = AscDash(v->th + 90 - v->xh1, v->fh1, v->sine, v->cose);
    hsp->cusp_speed[12] = AscDash(v->th + 90 - v->xh2, v->fh2, v->sine, v->cose);
    hsp->cusp_speed[2] = AscDash(v->th + 90 + v->xh2, v->fh2, v->sine, v->cose);
    hsp->cusp_speed[3] = AscDash(v->th + 90 + v->xh1, v->fh1, v->sine, v->cose);
  }
  /* within polar circle, when mc sinks below horizon and 
	 * ascendant changes to western hemisphere, all cusps
   * must be added 180 degrees. 
   * houses will be in clockwise direction */
  if (fabs(v->fi) >= 90 - v->ekl) {  /* within polar circle */
    v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
    if (v->acmc < 0) {
      hsp->ac = swe_degnorm(hsp->ac + 180);
      hsp->mc = swe_degnorm(hsp->mc + 180);
	for (v->i = 1; v->i <= 12; v->i++) {
	  if (v->i >= 4 && v->i < 10) continue;
	  hsp->cusp[v->i] = swe_degnorm(hsp->cusp[v->i] + 180);
      }
    }
  }
  return CALCH_OK;
}

/* house system 'H', part of CalcH() */
static int calch_H(struct houses *hsp, struct calch_vars *v)
{
/* Horizon or Azimut system, similar to Campanus calulation */
  if (v->fi > 0)
    v->fi = 90 - v->fi;
  else
    v->fi = -90 - v->fi;
  /* equator */
  if (fabs(fabs(v->fi) - 90) < VERY_SMALL) {
    if (v->fi < 0)
	v->fi = -90 + VERY_SMALL;
    else
	v->fi = 90 - VERY_SMALL;
  } 
  v->th = swe_degnorm(v->th + 180);
  v->fh1 = asind(sind (v->fi) / 2);
  v->fh2 = asind(sqrt (3.0) / 2 * sind(v->fi)); 
  v->cosfi = cosd(v->fi);
  if (fabs(v->cosfi) == 0) {	/* '==' should be save! */ 
    if (v->fi > 0)
	v->xh1 = v->xh2 = 90; /* cosfi = VERY_SMALL; */
    else
	v->xh1 = v->xh2 = 270; /* cosfi = -VERY_SMALL; */
  } else {
    // triangle formed by equator, prime vertical, declination circle,
    // with right angle between equator and declination circle:
    // side length xh1 on equ, 60 on prime vertical, angle fi between
    // tan xh1 = tan 60 / cos fi = √3 / cos fi
    v->xh1 = atand(sqrt (3.0) / v->cosfi);	
    // side length xh2 on equ, 30° on prime vertical, angle fi between
    // tan xh2 = tan 30 / cos fi = 1/√3 / cos fi
    v->xh2 = atand(1 / sqrt (3.0) / v->cosfi);
  }
  hsp->cusp[11] = Asc1(v->th + 90 - v->xh1, v->fh1, v->sine, v->cose);
  hsp->cusp[12] = Asc1(v->th + 90 - v->xh2, v->fh2, v->sine, v->cose);
  hsp->cusp[1] = Asc1(v->th + 90, v->fi, v->sine, v->cose);
  hsp->cusp[2] = Asc1(v->th + 90 + v->xh2, v->fh2, v->sine, v->cose);
  hsp->cusp[3] = Asc1(v->th + 90 + v->xh1, v->fh1, v->sine, v->cose);
  if (hsp->do_hspeed) {
    hsp->cusp_speed[11] = AscDash(v->th + 90 - v->xh1, v->fh1, v->sine, v->cose);
    hsp->cusp_speed[12] = AscDash(v->th + 90 - v->xh2, v->fh2, v->sine, v->cose);
    hsp->cusp_speed[1] = AscDash(v->th + 90, v->fi, v->sine, v->cose);
    hsp->cusp_speed[2] = AscDash(v->th + 90 + v->xh2, v->fh2, v->sine, v->cose);
    hsp->cusp_speed[3] = AscDash(v->th + 90 + v->xh1, v->fh1, v->sine, v->cose);
  }
  /* cusp 1 must lie in the east (hour angle 180 - 360 degrees; th was
   * increased by 180 above, the cusps are turned by 180 below). Within
   * the tropics the transformed fi is >= 90 - ekl, and Asc1() can return
   * the western intersection of the prime vertical with the ecliptic;
   * then the cusps 1 - 3, 11, 12 are turned by 180 degrees. (Until Nov.
   * 2026 the polar circle rule of the other systems stood here; with the
   * transformed fi it did not catch this case: at the equator cusp 1 was
   * in the west for half of all ARMC.) */
  {
    double c1 = swe_degnorm(hsp->cusp[1] + 180);
    double ra = swe_degnorm(atan2(sind(c1) * v->cose, cosd(c1)) * RADTODEG);
    double ha = swe_degnorm(v->th - 180 - ra);
    if (ha > 0 && ha < 180) {
	for (v->i = 1; v->i <= 12; v->i++) {
	  if (v->i >= 4 && v->i < 10) continue;
	  hsp->cusp[v->i] = swe_degnorm(hsp->cusp[v->i] + 180);
	}
    }
  }
  for (v->i = 1; v->i <= 3; v->i++)
    hsp->cusp[v->i] = swe_degnorm(hsp->cusp[v->i] + 180);
  for (v->i = 11; v->i <= 12; v->i++)
    hsp->cusp[v->i] = swe_degnorm(hsp->cusp[v->i] + 180);
  /* restore fi and th */
  if (v->fi > 0)
    v->fi = 90 - v->fi;
  else
    v->fi = -90 - v->fi;
  v->th = swe_degnorm(v->th + 180);
  v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
  if (v->acmc < 0) {
    hsp->ac = swe_degnorm(hsp->ac + 180);
  }
  return CALCH_OK;
/* Sunshine houses, invented by Bob Makransky and published in 1988 in
 * "Primary Directions: A Primer of Calculation". Two solutions of the same
 * definition: Treindl for 'I', Makransky for 'i'. */
}

/* house system 'I', 'i', part of CalcH() */
static int calch_I(struct houses *hsp, struct calch_vars *v)
{
/* Sunshine houses, solution Treindl */
/* Sunshine houses, solution Makranski */
  v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
  if (v->acmc < 0) {
    /* we shift axes */
    hsp->ac = swe_degnorm(hsp->ac + 180);
    hsp->cusp[1] = hsp->ac;
    if (! SUNSHINE_KEEP_MC_SOUTH && v->hsy == 'I') {
	hsp->mc = swe_degnorm(hsp->mc + 180);
	hsp->cusp[10] = hsp->mc;
    }
  }
  hsp->cusp[4] = swe_degnorm(hsp->cusp[10] + 180);
  hsp->cusp[7] = swe_degnorm(hsp->cusp[1] + 180);
  /* Cusps 1 and 10 are the Ascendant and the MC and already have their
   * speeds from before the switch; 4 and 7 are their opposites and share
   * them. The sunshine solution below fills in the other eight, skipping
   * exactly these four. */
  if (hsp->do_hspeed) {
    hsp->cusp_speed[4] = hsp->cusp_speed[10];
    hsp->cusp_speed[7] = hsp->cusp_speed[1];
  }
  if (v->hsy == 'I') {
    /* Sunshine, invented by Bob Makransky and published in 1988 in
     * "Primary Directions: A Primer of Calculation", divides the Sun's
     * diurnal and nocturnal arcs into six each and projects the division
     * points with house circles. Cusp 1 is therefore the Ascendant and
     * cusp 10 the MC exactly, which is why they are assigned above rather
     * than solved for, while cusps 11 12 2 3 are not opposite 5 6 8 9 and
     * the mirroring below is skipped.
     * The cusps depend on the Sun's declination as well as on armc, but
     * this function receives that declination as a bare number in
     * ascmc[9] with no rate attached, so the speeds below hold it fixed,
     * exactly as the interpolation they replace did. The omitted term
     * d(cusp)/d(sundec) * d(sundec)/dt reaches about 0.14 deg/day at
     * latitude 35, 0.6 at latitude 52, and under half a percent of the
     * reported speed as far as latitude 70. A caller wanting the total
     * derivative has to add it. */
    v->retc = sunshine_solution_treindl(v->th, v->fi, v->ekl, hsp);
  } else {
    v->retc = sunshine_solution_makransky(v->th, v->fi, v->ekl, hsp);
  }
  if (v->retc == ERR) {	// only Makransky version does this
    strcpy(hsp->serr, "within polar circle, switched to Porphyry"); 
    v->hsy = 'O';
    return CALCH_PORPHYRY;
  }
  return CALCH_OK;
}

/* house system 'J', part of CalcH() */
static int calch_J(struct houses *hsp, struct calch_vars *v)
{
/* Savard's supposed Albategnius houses */
  // house 11: latitude circle at 2/3 fi intersects prime meridian at p11.
  // house 12: latitude circle at fi / 3 intersects prime meridian at p12.
  // triangle X-p12-E formed by equator, prime vertical, declination circle,
  // side length xs1 or xs2 on prime vertical, 2/3 fi or fi/3  on declination circle,
  // angle fi between prime vertical and equator at E, right angle between equator
  // and declination circle.
  // sin b = sin B sin c, with b = 1/3 or 2/3 fi, B = fi
  v->sinfi = sind(v->fi);
  v->cosfi = cosd(v->fi);
  if (fabs(v->fi) < VERY_SMALL) {	
    v->xs2 = 1 / 3.0;
    v->xs1 = 2 / 3.0;
  } else {
    v->xs2 = sind(v->fi / 3) / v->sinfi;	
    v->xs1 = sind(2 * v->fi / 3) / v->sinfi;
  }
  v->xs2 = asind(v->xs2);
  v->xs1 = asind(v->xs1);
  // now consider triangle great circle through h11, equ, prime vertical, with
  // right angle between prime vertical and great circle
  // side length xh1 on equ, xs1 on prime vertical, angle fi between
  // tan xh1 = tan xs1 / cos fi 
  if (v->cosfi == 0) {
    if (v->fi > 0)
	v->xh1 = v->xh2 = 90; 
    else
	v->xh1 = v->xh2 = 270;
  } else {
    v->xh1 = atand(tand(v->xs1) / v->cosfi);	
    v->xh2 = atand(tand(v->xs2) / v->cosfi);	
  }
  // Pole height:
  // great circle S - p11 - N has angle 90 - xs1 on North or South point,
  // north point to south point go through these points and intersect ecliptic.
  // pole height = shortest distance of plane from North pole,
  // measured along declination circle.
  // NP = North Pole, N = north point, H11 = house 11 point in prime vertical
  // triangle NP - N - h11 , angle xs1 at N, side fi between NP and N
  // sin fh1 = sin fi * sin (90 - xs1),
  v->fh1 = asind(sind (v->fi) * sind(90 - v->xs1));
  v->fh2 = asind(sind (v->fi) * sind(90 - v->xs2));
  hsp->cusp[12] = Asc1(v->th + 90 - v->xh2, v->fh2, v->sine, v->cose);
  hsp->cusp[11] = Asc1(v->th + 90 - v->xh1, v->fh1, v->sine, v->cose);
  hsp->cusp[2] = Asc1(v->th + 90 + v->xh2, v->fh2, v->sine, v->cose);
  hsp->cusp[3] = Asc1(v->th + 90 + v->xh1, v->fh1, v->sine, v->cose);
  if (hsp->do_hspeed) {
    hsp->cusp_speed[11] = AscDash(v->th + 90 - v->xh1, v->fh1, v->sine, v->cose);
    hsp->cusp_speed[12] = AscDash(v->th + 90 - v->xh2, v->fh2, v->sine, v->cose);
    hsp->cusp_speed[3] = AscDash(v->th + 90 + v->xh1, v->fh1, v->sine, v->cose);
    hsp->cusp_speed[2] = AscDash(v->th + 90 + v->xh2, v->fh2, v->sine, v->cose);
  }
  /* within polar circle, when mc sinks below horizon and 
	 * ascendant changes to western hemisphere, all cusps
   * must be added 180 degrees. 
   * houses will be in clockwise direction */
  if (fabs(v->fi) >= 90 - v->ekl) {  /* within polar circle */
    v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
    if (v->acmc < 0) {
      hsp->ac = swe_degnorm(hsp->ac + 180);
      hsp->mc = swe_degnorm(hsp->mc + 180);
	for (v->i = 1; v->i <= 12; v->i++) {
	  if (v->i >= 4 && v->i < 10) continue;
	  hsp->cusp[v->i] = swe_degnorm(hsp->cusp[v->i] + 180);
      }
    }
  }
  return CALCH_OK;
}

/* house system 'K', part of CalcH() */
static int calch_K(struct houses *hsp, struct calch_vars *v)
{
/* Koch houses */
  if (fabs(v->fi) >= 90 - v->ekl) {  /* within polar circle */
    v->retc = ERR;
    strcpy(hsp->serr, "within polar circle, switched to Porphyry"); 
    return CALCH_PORPHYRY;
  }
  v->mc0 = hsp->mc;
  v->sina = sind(hsp->mc) * v->sine / cosd(v->fi);
  if (v->sina > 1) v->sina = 1;
  if (v->sina < -1) v->sina = -1;
  v->cosa = sqrt(1 - v->sina * v->sina);		/* always >> 0 */
  v->c = atand(v->tanfi / v->cosa);
  v->ad3 = asind(sind(v->c) * v->sina) / 3.0;
  hsp->cusp[11] = Asc1(v->th + 30 - 2 * v->ad3, v->fi, v->sine, v->cose);
  hsp->cusp[12] = Asc1(v->th + 60 - v->ad3, v->fi, v->sine, v->cose);
  hsp->cusp[2] = Asc1(v->th + 120 + v->ad3, v->fi, v->sine, v->cose);
  hsp->cusp[3] = Asc1(v->th + 150 + 2 * v->ad3, v->fi, v->sine, v->cose);
  if (hsp->do_hspeed) {
    /* Derivative of the four Asc1() calls just above. If the ad3 or sina
     * expressions above change, this block has to change with them.
     * Koch trisects the semi-arc of the MC rather than of each cusp, which
     * is why one ascensional difference ad3 serves all four and why the
     * derivative is a single chain through the MC. Like Placidus it is
     * undefined beyond the polar circles, and the case bails to Porphyry
     * there before reaching this block.
     * ad3 is a third of the ascensional difference of the MC, so it moves
     * as the MC does and the arguments of Asc1() below advance at a rate
     * different from armc's. AscDash() supplies the derivative with respect
     * to its first argument, already scaled by ARMCS, so it needs only the
     * factor by which that argument actually moves.
     * Differentiating ad3 = asind(sind(c) * sina) / 3 through
     * c = atand(tanfi / cosa) and sina = sind(mc) * sine / cosd(fi):  */
    double dad3 = 0, kk;
    /* Neither test can fail as the code stands: the polar circle bailout
     * above keeps cos(fi) above sin(ekl), so sina stays strictly inside
     * +-1, cosa strictly above 0, and uu = sind(c) * sina with it. They
     * guard the asind() and the division, and cost one comparison. */
    if (v->cosa > VERY_SMALL) {
	double uu = sind(v->c) * v->sina;
	if (fabs(uu) < 1) {
	  double dsina_dmc = cosd(v->mc0) * DEGTORAD * v->sine / cosd(v->fi);
	  double dcosa_dsina = -v->sina / v->cosa;
	  double dc_dcosa = (1 / DEGTORAD) * (-v->tanfi / (v->cosa * v->cosa))
			  / (1 + (v->tanfi / v->cosa) * (v->tanfi / v->cosa));
	  double du_dmc = (cosd(v->c) * DEGTORAD * v->sina * dc_dcosa * dcosa_dsina
			   + sind(v->c)) * dsina_dmc;
	  dad3 = du_dmc / (3 * DEGTORAD * sqrt(1 - uu * uu)) * hsp->mc_speed;
	}
    }
    kk = dad3 / ARMCS;
    hsp->cusp_speed[11] = AscDash(v->th + 30 - 2 * v->ad3, v->fi, v->sine, v->cose) * (1 - 2 * kk);
    hsp->cusp_speed[12] = AscDash(v->th + 60 - v->ad3, v->fi, v->sine, v->cose) * (1 - kk);
    hsp->cusp_speed[2] = AscDash(v->th + 120 + v->ad3, v->fi, v->sine, v->cose) * (1 + kk);
    hsp->cusp_speed[3] = AscDash(v->th + 150 + 2 * v->ad3, v->fi, v->sine, v->cose) * (1 + 2 * kk);
  }
  return CALCH_OK;
}

/* house system 'L', part of CalcH() */
static int calch_L(struct houses *hsp, struct calch_vars *v)
{
/* Pullen SD sinusoidal delta, ex Neo-Porphyry */
  {
    double d, q1;
    v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
    if (v->acmc < 0) {
	/* within polar circle we swap AC/DC if AC is on wrong side */
	hsp->ac = swe_degnorm(hsp->ac + 180);
	hsp->cusp[1] = hsp->ac;
	v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
    } 
    q1 = 180 - v->acmc;
    d = (v->acmc - 90) / 4.0;
    if (v->acmc <= 30) {	// is quadrant <= 30, house 11 = zero width.
	hsp->cusp[11] = hsp->cusp[12] = swe_degnorm(hsp->mc + v->acmc / 2);
    } else {
	hsp->cusp[11] = swe_degnorm(hsp->mc + 30 + d);
	hsp->cusp[12] = swe_degnorm(hsp->mc + 60 + 3 * d);
    }
    d = (q1 - 90) / 4.0;
    if (q1 <= 30) {	// is quadrant <= 30, house 2 = zero width.
	hsp->cusp[2] = hsp->cusp[3] = swe_degnorm(hsp->ac + q1 / 2);
    } else {
	hsp->cusp[2] = swe_degnorm(hsp->ac + 30 + d);
	hsp->cusp[3] = swe_degnorm(hsp->ac + 60 + 3 * d);
    }
    /* Every cusp above is the Ascendant or the MC plus a term that depends
     * on the quadrant size acmc only, so the speeds follow by the chain rule
     * from ac_speed and mc_speed. dq is the rate at which the 4th quadrant
     * grows; the 1st quadrant q1 = 180 - acmc grows at -dq.
     * The zero-width branches have their own derivative and are handled
     * separately, as their cusps depend on acmc with a different factor.
     * The switch at 30 degrees is part of the definition, not a numerical
     * guard: Pullen (astrolog.org/astrolog/astsine.htm) states that below a
     * 30 degree quadrant the middle house
     * is pinned at zero width and the quadrant is simply bisected. The
     * position is continuous there but its slope is not, so the two branches
     * here must track the two branches above exactly. */
    if (hsp->do_hspeed) {
	double dq = hsp->ac_speed - hsp->mc_speed;
	if (v->acmc <= 30) {
	  hsp->cusp_speed[11] = hsp->cusp_speed[12] = hsp->mc_speed + dq / 2;
	} else {
	  hsp->cusp_speed[11] = hsp->mc_speed + dq / 4;
	  hsp->cusp_speed[12] = hsp->mc_speed + dq * 3 / 4;
	}
	if (q1 <= 30) {
	  hsp->cusp_speed[2] = hsp->cusp_speed[3] = hsp->ac_speed - dq / 2;
	} else {
	  hsp->cusp_speed[2] = hsp->ac_speed - dq / 4;
	  hsp->cusp_speed[3] = hsp->ac_speed - dq * 3 / 4;
	}
    }
  }
  return CALCH_OK;
/* Whole signs from 0 Aries: the cusps are the twelve sign boundaries and do
 * not depend on armc at all, so every speed is zero. The code before this
 * patch left ac_speed on cusp 1 and mc_speed on cusp 10, and the mirroring
 * carried them to 7 and 4, describing a motion these cusps do not have. */
}

/* house system 'N', part of CalcH() */
static int calch_N(struct houses *hsp, struct calch_vars *v)
{
/* whole signs, begin at 0° Aries */
  v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
  if (v->acmc < 0) {
    /* within polar circle we swap AC/DC if AC is on wrong side */
    hsp->ac = swe_degnorm(hsp->ac + 180);
  }
  for (v->i = 1; v->i <= 12; v->i++) 
    hsp->cusp[v->i] = (v->i - 1) * 30.0;
  /* These cusps are constants, they do not move at all. Without this the
   * Ascendant and MC speeds set before the switch would be reported for
   * cusps 1 and 10 (and, through the mirroring below, for 4 and 7). */
  if (hsp->do_hspeed)
    for (v->i = 1; v->i <= 12; v->i++)
	hsp->cusp_speed[v->i] = 0;
  return CALCH_OK;
}

/* house system 'O', part of CalcH() */
static int calch_O(struct houses *hsp, struct calch_vars *v)
{
/* Porphyry houses */

  v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
  if (v->acmc < 0) {
    /* within polar circle we swap AC/DC if AC is on wrong side */
    hsp->ac = swe_degnorm(hsp->ac + 180);
    hsp->cusp[1] = hsp->ac;
    v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
  }
  hsp->cusp[1] = hsp->ac;  // may have been destroyed if defaulting from Gauquelin
  hsp->cusp[10] = hsp->mc; // dito
  hsp->cusp[2] = swe_degnorm(hsp->ac + (180 - v->acmc) / 3);
  hsp->cusp[3] = swe_degnorm(hsp->ac + (180 - v->acmc) / 3 * 2);
  hsp->cusp[11] = swe_degnorm(hsp->mc + v->acmc / 3);
  hsp->cusp[12] = swe_degnorm(hsp->mc + v->acmc / 3 * 2);
  /* Porphyry trisects each ecliptic quadrant equally, so every cusp is the
   * Ascendant or the MC plus a fixed fraction of the quadrant acmc and the
   * speeds follow directly. Cusps 11 and 12 are offsets from the MC and
   * grow from mc_speed; before this patch they grew from ac_speed, which
   * was wrong. */
  if (hsp->do_hspeed) {
    double q1_speed = hsp->ac_speed - hsp->mc_speed;	// rate of growth of quadrant 1
    // double q4_speed = hsp->mc_speed - hsp->ac_speed;	// rate of growth of quadrant 4
    hsp->cusp_speed[1] = hsp->ac_speed;  // may have been destroyed if defaulting from Gauquelin
    hsp->cusp_speed[10] = hsp->mc_speed; // dito
    hsp->cusp_speed[2] = hsp->ac_speed  - q1_speed / 3;
    hsp->cusp_speed[3] = hsp->ac_speed  - q1_speed / 3 * 2;
    /* cusps 11 and 12 are offsets from the MC, not from the Ascendant,
     * so they grow from mc_speed. q1_speed is d(acmc)/dt. */
    hsp->cusp_speed[11] = hsp->mc_speed  + q1_speed / 3;
    hsp->cusp_speed[12] = hsp->mc_speed  + q1_speed / 3 * 2;
  }
  return CALCH_OK;
}

/* house system 'Q', part of CalcH() */
static int calch_Q(struct houses *hsp, struct calch_vars *v)
{
/* Pullen sinusoidal ratio */
  {
    double q, x, xr, xr3, xr4, rr = 0;
    v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
    if (v->acmc < 0) {
    /* within polar circle we swap AC/DC if AC is on wrong side */
     hsp->ac = swe_degnorm(hsp->ac + 180);
     hsp->cusp[1] = hsp->ac;
     v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
    }
    q = v->acmc;
    if (q > 90) q = 180 - q;
    pullen_sr_sectors(q, &x, &xr, &xr3, &xr4, &rr);
    if (v->acmc > 90) {
	hsp->cusp[11] = swe_degnorm(hsp->mc + xr3);	// house 10 and 12 size xr^3
	hsp->cusp[12] = swe_degnorm(hsp->cusp[11] + xr4);	// house 11 size xr^4
	hsp->cusp[2] = swe_degnorm(hsp->ac + xr);	// house 1 and 3 size xr
	hsp->cusp[3] = swe_degnorm(hsp->cusp[2] + x);	// house 2 size x
    } else {
	hsp->cusp[11] = swe_degnorm(hsp->mc + xr);	// house 10 and 12 size xr
	hsp->cusp[12] = swe_degnorm(hsp->cusp[11] + x);	// house 11 size x
	hsp->cusp[2] = swe_degnorm(hsp->ac + xr3);	// house 1 and 3 size xr^3
	hsp->cusp[3] = swe_degnorm(hsp->cusp[2] + xr4);	// house 2 size xr^4
    }
    /* The two branches below repeat the width-to-cusp mapping of the two
     * branches just above. Keep the pairs in step.
     * The sector widths depend on the quadrant size q alone, and q on the
     * Ascendant and MC, so the speeds follow by the chain rule. The widths
     * are a root of a quartic in q and unpleasant to differentiate as the
     * radicals above are written, so pullen_sr_slopes() differentiates the
     * two defining equations implicitly instead. That is exact, and it is
     * defined at q = 90, where a difference taken in q would have to turn
     * one-sided. Nothing here differences the cusp positions with respect to
     * armc, which is what the interpolation this patch replaces did,
     * straight through the direction in which they can jump. */
    if (hsp->do_hspeed) {
	double dq = hsp->ac_speed - hsp->mc_speed;	// rate of growth of acmc
	double dxdq, dxrdq, dxr3dq, dxr4dq;
	if (q < 1e-4) {
	  /* The quadrant is collapsing, as it does at the geographic pole where
	   * the Ascendant and the MC coincide. r runs away there, so the term is
	   * dropped and the cusps move with the Ascendant and the MC alone. */
	  dxdq = dxrdq = dxr3dq = dxr4dq = 0;
	} else {
	  pullen_sr_slopes(q, rr, x, xr, xr3, &dxdq, &dxrdq, &dxr3dq, &dxr4dq);
	}
	/* q = acmc below 90 degrees, q = 180 - acmc above it */
	if (v->acmc > 90) dq = -dq;
	if (v->acmc > 90) {
	  hsp->cusp_speed[11] = hsp->mc_speed + dxr3dq * dq;
	  hsp->cusp_speed[12] = hsp->cusp_speed[11] + dxr4dq * dq;
	  hsp->cusp_speed[2] = hsp->ac_speed + dxrdq * dq;
	  hsp->cusp_speed[3] = hsp->cusp_speed[2] + dxdq * dq;
	} else {
	  hsp->cusp_speed[11] = hsp->mc_speed + dxrdq * dq;
	  hsp->cusp_speed[12] = hsp->cusp_speed[11] + dxdq * dq;
	  hsp->cusp_speed[2] = hsp->ac_speed + dxr3dq * dq;
	  hsp->cusp_speed[3] = hsp->cusp_speed[2] + dxr4dq * dq;
	}
    }
  }
  return CALCH_OK;
}

/* house system 'R', part of CalcH() */
static int calch_R(struct houses *hsp, struct calch_vars *v)
{
/* Regiomontanus houses */
  v->fh1 = atand (v->tanfi * 0.5);
  v->fh2 = atand (v->tanfi * cosd(30));
  hsp->cusp[11] = Asc1(30 + v->th, v->fh1, v->sine, v->cose); 
  hsp->cusp[12] = Asc1(60 + v->th, v->fh2, v->sine, v->cose); 
  hsp->cusp[2] = Asc1(120 + v->th, v->fh2, v->sine, v->cose);
  hsp->cusp[3] = Asc1(150 + v->th, v->fh1, v->sine, v->cose); 
  if (hsp->do_hspeed) {
    hsp->cusp_speed[11] = AscDash(30 + v->th, v->fh1, v->sine, v->cose); 
    hsp->cusp_speed[12] = AscDash(60 + v->th, v->fh2, v->sine, v->cose); 
    hsp->cusp_speed[2] = AscDash(120 + v->th, v->fh2, v->sine, v->cose);
    hsp->cusp_speed[3] = AscDash(150 + v->th, v->fh1, v->sine, v->cose); 
  }
  /* within polar circle, when mc sinks below horizon and 
   * ascendant changes to western hemisphere, all cusps
   * must be added 180 degrees.
   * houses will be in clockwise direction */
  if (fabs(v->fi) >= 90 - v->ekl) {  /* within polar circle */
    v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
    if (v->acmc < 0) {
      hsp->ac = swe_degnorm(hsp->ac + 180);
      hsp->mc = swe_degnorm(hsp->mc + 180);
	for (v->i = 1; v->i <= 12; v->i++) {
	  if (v->i >= 4 && v->i < 10) continue;
	  hsp->cusp[v->i] = swe_degnorm(hsp->cusp[v->i] + 180);
      }
    }
  }
  return CALCH_OK;
}

/* house system 'S', part of CalcH() */
static int calch_S(struct houses *hsp, struct calch_vars *v)
{
/* Sripati houses */
  /* uses Porphyry sectors, but then takes middle of sectors as cusps */
  {
    double s1, s4, q1;
    v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);	// size of 4th quadrant
    if (v->acmc < 0) {
	/* within polar circle we swap AC/DC if AC is on wrong side */
	hsp->ac = swe_degnorm(hsp->ac + 180);
	v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
    }
    q1 = 180 - v->acmc;	// size of 1st quadrant
    s1 = q1 / 3.0;
    s4 = v->acmc / 3.0;
    hsp->cusp[1] = swe_degnorm(hsp->ac - s4 * 0.5);
    hsp->cusp[2] = swe_degnorm(hsp->ac + s1 * 0.5);
    hsp->cusp[3] = swe_degnorm(hsp->ac + s1 * 1.5);
    hsp->cusp[10] = swe_degnorm(hsp->mc - s1 * 0.5);
    hsp->cusp[11] = swe_degnorm(hsp->mc + s4 * 0.5);
    hsp->cusp[12] = swe_degnorm(hsp->mc + s4 * 1.5);
    /* As with Porphyry above, the cusps are the Ascendant or the MC plus a
     * multiple of a sector width, and the sector widths depend only on the
     * quadrant size acmc, which grows at dq = ac_speed - mc_speed.
     * So s4 grows at dq/3 and s1 at -dq/3, and the speeds follow directly.
     * Sripati shifts the Porphyry cusps back by half a sector, so cusp 1
     * is not the Ascendant for this house system, it is
     * half a sector before it, so it does not have ac_speed. */
    if (hsp->do_hspeed) {
	double dq = hsp->ac_speed - hsp->mc_speed;
	hsp->cusp_speed[1] = hsp->ac_speed - dq / 6;
	hsp->cusp_speed[2] = hsp->ac_speed - dq / 6;
	hsp->cusp_speed[3] = hsp->ac_speed - dq / 2;
	hsp->cusp_speed[10] = hsp->mc_speed + dq / 6;
	hsp->cusp_speed[11] = hsp->mc_speed + dq / 6;
	hsp->cusp_speed[12] = hsp->mc_speed + dq / 2;
    }
  }
  return CALCH_OK;
}

/* house system 'T', part of CalcH() */
static int calch_T(struct houses *hsp, struct calch_vars *v)
{
/* 'topocentric' houses */
  v->fh1 = atand (v->tanfi / 3.0);
  v->fh2 = atand (v->tanfi * 2.0 / 3.0);
  hsp->cusp[11] =  Asc1(30 + v->th, v->fh1, v->sine, v->cose); 
  hsp->cusp[12] =  Asc1(60 + v->th, v->fh2, v->sine, v->cose);
  hsp->cusp[2] =  Asc1(120 + v->th, v->fh2, v->sine, v->cose); 
  hsp->cusp[3] =  Asc1(150 + v->th, v->fh1, v->sine, v->cose);
  if (hsp->do_hspeed) {
    hsp->cusp_speed[11] =  AscDash(30 + v->th, v->fh1, v->sine, v->cose); 
    hsp->cusp_speed[12] =  AscDash(60 + v->th, v->fh2, v->sine, v->cose);
    hsp->cusp_speed[2] =  AscDash(120 + v->th, v->fh2, v->sine, v->cose); 
    hsp->cusp_speed[3] =  AscDash(150 + v->th, v->fh1, v->sine, v->cose);
  }
  /* within polar circle, when mc sinks below horizon and 
   * ascendant changes to western hemisphere, all cusps
   * must be added 180 degrees.
	 * houses will be in clockwise direction */
  if (fabs(v->fi) >= 90 - v->ekl) {  /* within polar circle */
    v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
    if (v->acmc < 0) {
      hsp->ac = swe_degnorm(hsp->ac + 180);
	hsp->mc = swe_degnorm(hsp->mc + 180);
	/* cusps 1-3, 10-12; 4-9 are set below as their opposites */
	for (v->i = 1; v->i <= 12; v->i++)
	  if (v->i <= 3 || v->i >= 10)
	    hsp->cusp[v->i] = swe_degnorm(hsp->cusp[v->i] + 180);
    }
  }
  return CALCH_OK;
}

/* house system 'V', part of CalcH() */
static int calch_V(struct houses *hsp, struct calch_vars *v)
{
/* equal houses after Vehlow */
  v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
  if (v->acmc < 0) {
    /* within polar circle we swap AC/DC if AC is on wrong side */
    hsp->ac = swe_degnorm(hsp->ac + 180);
  }
  hsp->cusp[1] = swe_degnorm(hsp->ac - 15);
  for (v->i = 2; v->i <=12; v->i++)
    hsp->cusp[v->i] = swe_degnorm(hsp->cusp[1] + (v->i-1) * 30);
  if (hsp->do_hspeed) {
    for (v->i = 1; v->i <=12; v->i++) {
	hsp->cusp_speed[v->i] = hsp->ac_speed;
    }
  }
  return CALCH_OK;
}

/* house system 'W', part of CalcH() */
static int calch_W(struct houses *hsp, struct calch_vars *v)
{
/* equal, whole-sign houses */
  v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
  if (v->acmc < 0) {
    /* within polar circle we swap AC/DC if AC is on wrong side */
    hsp->ac = swe_degnorm(hsp->ac + 180);
    hsp->cusp[1] = hsp->ac;
  }
  /* Whole sign houses: the cusps sit on sign boundaries and do not move
   * between ingresses, so every speed is zero. The derivative does not
   * exist at an ingress and is zero everywhere else; reporting ac_speed
   * here, as the code did before, described a motion the cusps do not
   * have. */
  hsp->cusp[1] = hsp->ac - fmod(hsp->ac, 30);
  for (v->i = 2; v->i <=12; v->i++)
    hsp->cusp[v->i] = swe_degnorm(hsp->cusp[1] + (v->i-1) * 30);
  /* The cusps are the start of the Ascendant's sign and fixed multiples of
   * 30 degrees from it. They stand still while the Ascendant crosses a sign
   * and jump when it enters the next one, so the derivative is zero
   * everywhere it exists. */
  if (hsp->do_hspeed)
    for (v->i = 1; v->i <= 12; v->i++)
	hsp->cusp_speed[v->i] = 0;
  return CALCH_OK;
}

/* house system 'X', part of CalcH() */
static int calch_X(struct houses *hsp, struct calch_vars *v)
{
{
  /*
   * Meridian or axial rotation system:
   * ecliptic points whose rectascensions
   * are armc + n * 30
   */
  int j;
  double a = v->th;
  for (v->i = 1; v->i <= 12; v->i++) {
    j = v->i + 10;
    if (j > 12) j -= 12;
    a = swe_degnorm(a + 30);
	  if (fabs(a - 90) > VERY_SMALL
      && fabs(a - 270) > VERY_SMALL) {
      v->tant = tand(a);
      hsp->cusp[j] = atand(v->tant / v->cose);
      if (a > 90 && a <= 270) 
        hsp->cusp[j] = swe_degnorm(hsp->cusp[j] + 180);
    } else {
      if (fabs(a - 90) <= VERY_SMALL)
        hsp->cusp[j] = 90;
      else 
		  hsp->cusp[j] = 270;
    } /*  if */
	  hsp->cusp[j] = swe_degnorm(hsp->cusp[j]);
  }
  /* Each cusp is the ecliptic point whose right ascension is armc plus a
   * fixed multiple of 30 degrees, so that right ascension advances at
   * exactly the rate of armc. Differentiating tan(lon) = tan(a) / cos(eps)
   * gives d(lon)/da = (cos^2 lon + cos^2 eps sin^2 lon) / cos(eps), which is
   * never zero or singular.
   * Nothing here depends on geographic latitude, and neither do the cusps,
   * as the definition requires (astro.com/swisseph/sweph_ht_e.htm). Cusp 10 is the MC and takes mc_speed to the
   * last bit, but cusp 1 is the equatorial ascendant, not the Ascendant, so
   * it does not take ac_speed; the loop overwrites the value set before the
   * switch. */
  if (hsp->do_hspeed) {
    for (v->i = 1; v->i <= 12; v->i++) {
	double cl = cosd(hsp->cusp[v->i]), sl = sind(hsp->cusp[v->i]);
	hsp->cusp_speed[v->i] = ARMCS * (cl * cl + v->cose * v->cose * sl * sl) / v->cose;
    }
  }
  v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
  if (v->acmc < 0) {
    hsp->ac = swe_degnorm(hsp->ac + 180);
  }
  return CALCH_OK; }
}

/* house system 'M', part of CalcH() */
static int calch_M(struct houses *hsp, struct calch_vars *v)
{
{
  /* 
   * Morinus
   * points of the equator (armc + n * 30) are transformed
   * into the ecliptic coordinate system
   */
  int j;
  double a = v->th;
  double x[3];
  for (v->i = 1; v->i <= 12; v->i++) {
    j = v->i + 10;
    if (j > 12) j -= 12;
    a = swe_degnorm(a + 30);
    x[0] = a;
    x[1] = 0;
    swe_cotrans(x, x, v->ekl);
    hsp->cusp[j] = x[0];
  }
  /* As with the meridian system above, each cusp comes from a point of the
   * equator whose right ascension advances with armc, so only the conversion
   * to the ecliptic has to be differentiated. Here swe_cotrans() carries the
   * equatorial point into the ecliptic the other way round, giving
   * tan(lon) = cos(eps) tan(a) and hence
   * d(lon)/da = (cos^2 eps cos^2 lon + sin^2 lon) / cos(eps).
   * Morinus projects from the pole of the ecliptic rather than the pole of
   * the equator (astro.com/swisseph/sweph_ht_e.htm), so neither the cusps
   * nor these speeds depend on geographic
   * latitude. Cusp 1 is not the Ascendant and cusp 10 is not quite the MC,
   * so all twelve are taken from the formula and neither ac_speed nor
   * mc_speed survives from before the switch. */
  if (hsp->do_hspeed) {
    for (v->i = 1; v->i <= 12; v->i++) {
	double cl = cosd(hsp->cusp[v->i]), sl = sind(hsp->cusp[v->i]);
	hsp->cusp_speed[v->i] = ARMCS * (v->cose * v->cose * cl * cl + sl * sl) / v->cose;
    }
  }
  v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
  if (v->acmc < 0) {
    hsp->ac = swe_degnorm(hsp->ac + 180);
  }
  return CALCH_OK; }
}

/* house system 'F', part of CalcH() */
static int calch_F(struct houses *hsp, struct calch_vars *v)
{
{
  /* 
  * Carter poli-equatorial
  * Rectascension a of ascendant is the starting point.
  * house cusps nh on the ecliptic are the points where
  * great circles through points of the equator (a + (nh -1) * 30) 
  * and the poles intersect it.
  */
  double a, ra;
  double x[3];
  v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
  if (v->acmc < 0) {
    /* within polar circle we swap AC/DC if AC is on wrong side */
    hsp->ac = swe_degnorm(hsp->ac + 180);
    hsp->cusp[1] = hsp->ac;
  }
  x[0] = hsp->ac;
  x[1] = 0;
  swe_cotrans(x, x, -v->ekl);
  a = x[0];   /* rectascension of ascendant */
  for (v->i = 2; v->i <= 12; v->i++) {
    if (v->i <= 3 || v->i >= 10) {
      ra = swe_degnorm(a + (v->i - 1) * 30);
	if (fabs(ra - 90) > VERY_SMALL
	  && fabs(ra - 270) > VERY_SMALL) {
	  v->tant = tand(ra);
	  hsp->cusp[v->i] = atand(v->tant / v->cose);
	  if (ra > 90 && ra <= 270) 
	    hsp->cusp[v->i] = swe_degnorm(hsp->cusp[v->i] + 180);
	} else {
	  if (fabs(ra - 90) <= VERY_SMALL)
	    hsp->cusp[v->i] = 90;
	  else 
	    hsp->cusp[v->i] = 270;
	} /*  if */
	hsp->cusp[v->i] = swe_degnorm(hsp->cusp[v->i]);
    }
  }
  /* Every cusp is the ecliptic longitude whose right ascension is the
   * Ascendant's plus a fixed multiple of 30 degrees, so all of them move
   * because the Ascendant does. With
   *   dRA/dlon = cos(eps) / (cos^2 lon + cos^2 eps * sin^2 lon)
   * the chain rule through RA gives
   *   speed[i] = ac_speed * w(cusp[i]) / w(ac),  w(L) = cos^2 L + cos^2 eps * sin^2 L,
   * the cos(eps) factors cancelling. w is never zero, so this is safe
   * everywhere, including where the cusp formula above takes its
   * ra = 90 or 270 branch.
   * The loop starts at 2 because cusp 1 is the Ascendant in this system and
   * already carries ac_speed. Cusp 10 is not the MC
   * (astro.com/swisseph/sweph_ht_e.htm), and is covered by the loop like
   * the rest. */
  if (hsp->do_hspeed) {
    double wac = cosd(hsp->ac) * cosd(hsp->ac)
               + v->cose * v->cose * sind(hsp->ac) * sind(hsp->ac);
    for (v->i = 2; v->i <= 12; v->i++) {
	if (v->i <= 3 || v->i >= 10) {
	  double wc = cosd(hsp->cusp[v->i]) * cosd(hsp->cusp[v->i])
	            + v->cose * v->cose * sind(hsp->cusp[v->i]) * sind(hsp->cusp[v->i]);
	  hsp->cusp_speed[v->i] = hsp->ac_speed * wc / wac;
	}
    }
  }
  return CALCH_OK; }
}

/* house system 'B', part of CalcH() */
static int calch_B(struct houses *hsp, struct calch_vars *v)
{
{	/* Alcabitius */
    // created by Alois 17-sep-2000, followed example in Matrix
    // electrical library. The code reproduces the example!
    // This corresponds to Munkasey 'The Alcibitius Semiarc House System'
    // as described in his Astrological House Formulae'
    double dek, r, sna, sda, sn3, sd3;
    v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
    if (v->acmc < 0) {
	hsp->ac = swe_degnorm(hsp->ac + 180);
	hsp->cusp[1] = hsp->ac;
	v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
    }
    dek = asind(sind(hsp->ac) * v->sine);	/* declination of Ascendant */
    // triangle horizon - decl circle - equator, right angle between equ and 
    // decl circle, angle 90 - fi between horizon and equator A, decl = a
    // tan a = sin b tan A, sin b = tan decl * cot (90-fi) = tan decl * tan fi
    // We want semidiurnal circle  90 + b; cos (90 + b) = - sin b = r = -tan decl * tan fi
    // sda = arccos r
    // case fi == 90 or -90 is dealt with at entry into function
    r = -v->tanfi * tand(dek);
    // must treat the case of abs(r) > 1; happens very rarely
    // because dek becomes smaller when fi is large, as ac is close to
    // zero Aries/Libra in that case.
    if (r > 1) r = 1;
    if (r < -1) r = -1;
    sda = acosd(r);	// semidiurnal arc, measured on equator 
    sna = 180 - sda;	// complement, seminocturnal arc
    sd3 = sda / 3;
    sn3 = sna / 3;
    v->rectasc = swe_degnorm(v->th + sd3);	/* cusp 11 */
    // project rectasc onto eclipitic with pole height 0, i.e. along the
    // declination circle 
    hsp->cusp[11] = Asc1(v->rectasc, 0, v->sine, v->cose);
    v->rectasc = swe_degnorm(v->th + 2 * sd3);	/* cusp 12 */
    hsp->cusp[12] = Asc1(v->rectasc, 0, v->sine, v->cose);
    v->rectasc = swe_degnorm(v->th + 180 - 2 * sn3);	/* cusp 2 */
    hsp->cusp[2] = Asc1(v->rectasc, 0, v->sine, v->cose);
    v->rectasc = swe_degnorm(v->th + 180 -  sn3);	/* cusp 3 */
    hsp->cusp[3] = Asc1(v->rectasc, 0, v->sine, v->cose);
    /* Derivative of the four Asc1() calls just above. If the sda, sd3 or
     * sn3 expressions above change, this block has to change with them.
     * Alcabitius trisects the diurnal arc of the Ascendant per quadrant and
     * draws meridian circles through the division points
     * (astro.com/swisseph/sweph_ht_e.htm), so sda below is
     * the Ascendant's semidiurnal arc and moves with the Ascendant alone.
     * The opposite cusps are exactly 180 degrees away, so the mirroring
     * below applies and their speeds are equal.
     * Each cusp is Asc1() of an equatorial point that moves with th and, in
     * addition, with the semidiurnal arc sda, which depends on the
     * declination of the Ascendant and so on the Ascendant itself.
     * Differentiating sda = acos(-tan(fi) * tan(dek)) with
     * dek = asin(sin(ac) * sin(eps)) gives
     *   d(sda)/dt = tan(fi)*cos(ac)*sin(eps) / (sqrt(1-r^2)*cos(dek)^3) * ac_speed,
     * the degree conversions cancelling. AscDash() supplies the derivative
     * of Asc1() with respect to its first argument, already scaled by ARMCS,
     * so all it needs is the factor by which that argument moves faster than
     * th itself.
     * If r was clamped, the arc is at an extreme and no longer responds to
     * the Ascendant, so the sda term is dropped. */
    if (hsp->do_hspeed) {
	double dsda = 0, k;
	if (fabs(r) < 1) {
	  double cdek = cosd(dek);
	  dsda = v->tanfi * cosd(hsp->ac) * v->sine
	       / (sqrt(1 - r * r) * cdek * cdek * cdek) * hsp->ac_speed;
	}
	k = dsda / (3 * ARMCS);
	hsp->cusp_speed[11] = AscDash(swe_degnorm(v->th + sd3), 0, v->sine, v->cose) * (1 + k);
	hsp->cusp_speed[12] = AscDash(swe_degnorm(v->th + 2 * sd3), 0, v->sine, v->cose) * (1 + 2 * k);
	hsp->cusp_speed[2] = AscDash(swe_degnorm(v->th + 180 - 2 * sn3), 0, v->sine, v->cose) * (1 + 2 * k);
	hsp->cusp_speed[3] = AscDash(swe_degnorm(v->th + 180 - sn3), 0, v->sine, v->cose) * (1 + k);
    }
  }
  return CALCH_OK;
}

/* house system 'G', part of CalcH() */
static int calch_G(struct houses *hsp, struct calch_vars *v)
{
/* 36 Gauquelin sectors */
  for (v->i = 1; v->i <= 36; v->i++) {
    hsp->cusp[v->i] = 0;
    hsp->cusp_speed[v->i] = 0;
  }
  if (fabs(v->fi) >= 90 - v->ekl) {  /* within polar circle */
    v->retc = ERR;
    strcpy(hsp->serr, "within polar circle, switched to Porphyry"); 
    v->hsy = (int) 'O';
    return CALCH_PORPHYRY;
  }
  /*************** forth/second quarter ***************/
  /* note: Gauquelin sectors are counted in clockwise direction */
  v->a = asind(tand(v->fi) * v->tane);
  for (v->ih = 2; v->ih <= 9; v->ih++) {
    v->ih2 = 10 - v->ih;
    v->fh1 = atand(sind(v->a * v->ih2 / 9) / v->tane);
    v->rectasc = swe_degnorm((90 / 9) * v->ih2 + v->th);
    if (plac_cusp_iter(hsp, v->ih, v->rectasc, v->fh1, v->ih2, 9, v->ih2 / 9.0, v->tanfi, v->sine, v->cose, v->niter_max) == ERR) {
	v->retc = ERR;
	v->hsy = (int) 'O';
	strcpy(hsp->serr, "very close to polar circle, switched to Porphyry"); 
	return CALCH_PORPHYRY;
    }
    hsp->cusp[v->ih+18] = swe_degnorm(hsp->cusp[v->ih] + 180);
    if (hsp->do_hspeed) hsp->cusp_speed[v->ih + 18] = hsp->cusp_speed[v->ih];
  }
  /*************** first/third quarter ***************/
  for (v->ih = 29; v->ih <= 36; v->ih++) {
    v->ih2 = v->ih - 28;
    v->fh1 = atand(sind(v->a * v->ih2 / 9) / v->tane);
    v->rectasc = swe_degnorm(180 - v->ih2 * 90 / 9 + v->th);
    if (plac_cusp_iter(hsp, v->ih, v->rectasc, v->fh1, v->ih2, 9, v->ih2 / 9.0, v->tanfi, v->sine, v->cose, v->niter_max) == ERR) {
	v->retc = ERR;
	v->hsy = (int) 'O';
	strcpy(hsp->serr, "very close to polar circle, switched to Porphyry"); 
	return CALCH_PORPHYRY;
    }
    hsp->cusp[v->ih-18] = swe_degnorm(hsp->cusp[v->ih] + 180);
    if (hsp->do_hspeed) hsp->cusp_speed[v->ih - 18] = hsp->cusp_speed[v->ih];
  }
  hsp->cusp[1] = hsp->ac;
  hsp->cusp[10] = hsp->mc;
  hsp->cusp[19] = swe_degnorm(hsp->ac + 180);
  hsp->cusp[28] = swe_degnorm(hsp->mc + 180);
  if (hsp->do_hspeed) {
    hsp->cusp_speed[1] = hsp->ac_speed;
    hsp->cusp_speed[10] = hsp->mc_speed;
    hsp->cusp_speed[19] = hsp->ac_speed;
    hsp->cusp_speed[28] = hsp->mc_speed;
  }
  return CALCH_OK;
}

/* house system 'U', part of CalcH() */
static int calch_U(struct houses *hsp, struct calch_vars *v)
{
/* Krusinski-Pisa */
  /*
   * The following code was written by Bogdan Krusinski in 2006.
   * bogdan@astrologia.pl
   *
   * Definition:
   * "Krusinski - house system based on the great circle passing through 
   * ascendant and zenith. This circle is divided into 12 equal parts 
   * (1st cusp is ascendent, 10th cusp is zenith), then the resulting 
   * points are projected onto the ecliptic through meridian circles.
   * The house cusps in space are half-circles perpendicular to the equator
   * and running from the north to the south celestial pole through the
   * resulting cusp points on the house circle. The points where they 
   * cross the ecliptic mark the ecliptic house cusps."
   *
   * Description of the algorithm:
   * Transform into great circle running through Asc and zenit (where arc 
   * between Asc and zenith is always 90 deg), and then return with 
   * house cusps into ecliptic. Eg. solve trigonometrical triangle 
   * with three transformations and two rotations starting from ecliptic. 
   * House cusps in space are meridian circles. 
   *
   * Notes:
   * 1. In this definition we assume MC on ecliptic as point where
   *    half-meridian (from north to south pole) cuts ecliptic,
   *    so MC may be below horizon in arctic regions.
   * 2. Houses could be calculated in all latitudes except the poles 
   *    themselves (-90,90) and points on arctic circle in cases where 
   *    ecliptic is equal to horizon and then ascendant is undefined. 
   *    But ascendant when 'horizon=ecliptic' could be deduced as limes 
   *    from both sides of that point and houses with that provision can 
   *    be computed also there.
   *
   * Starting values for calculations:
   *	   - Asc ecliptic longitude
   *	   - right ascension of MC (RAMC)
   *	   - geographic latitude.
   */
  /*
   * within polar circle we swap AC/DC if AC is on wrong side
   */
  v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
  if (v->acmc < 0) {
    hsp->ac = swe_degnorm(hsp->ac + 180);
  }
  /* A0. Start point - ecliptic coords of ascendant */
  v->x[0] = hsp->ac; /* Asc longitude   */
  v->x[1] = 0.0;     /* Asc declination */
  v->x[2] = 1.0;     /* Radius to test validity of subsequent transformations. */
  swe_cotrans(v->x, v->x, -v->ekl);      /* A1. Transform into equatorial coords */
  v->x[0] = v->x[0] - (v->th-90);        /* A2. Rotate                           */
  swe_cotrans(v->x, v->x, -(90-v->fi));  /* A3. Transform into horizontal coords */
  v->krHorizonLon = v->x[0];          /* ...save asc lon on horizon to get back later with house cusp */
  v->x[0] = v->x[0] - v->x[0];           /* A4. Rotate                           */
  swe_cotrans(v->x, v->x, -90);       /* A5. Transform into this house system great circle (asc-zenith) */
  /* As it is house circle now, simple add 30 deg increments... */
  for(v->i = 0; v->i < 6; v->i++) {
    /* B0. Set 'n-th' house cusp. 
     *     Note that IC/MC are also calculated here to check 
     *     if really this is the asc-zenith great circle. */
    v->x[0] = 30.0*v->i;
    v->x[1] = 0.0;
    swe_cotrans(v->x, v->x, 90);                 /* B1. Transform back into horizontal coords */
    v->x[0] = v->x[0] + v->krHorizonLon;            /* B2. Rotate back.                          */
    swe_cotrans(v->x, v->x, 90-v->fi);              /* B3. Transform back into equatorial coords */
    v->x[0] = swe_degnorm(v->x[0] + (v->th-90));    /* B4. Rotate back -> RA of house cusp as result. */
    /* B5. Where's this house cusp on ecliptic? */
    /* ... so last but not least - get ecliptic longitude of house cusp: */
    hsp->cusp[v->i+1] = atand(tand(v->x[0])/cosd(v->ekl));
    if (v->x[0] > 90 && v->x[0] <= 270)
	hsp->cusp[v->i+1] = swe_degnorm(hsp->cusp[v->i+1] + 180);
    hsp->cusp[v->i+1] = swe_degnorm(hsp->cusp[v->i+1]);
    hsp->cusp[v->i+7] = swe_degnorm(hsp->cusp[v->i+1]+180);
  }
  /* The cusps come out of a chain of rotations rather than a closed
   * formula, but the chain is still differentiable. Only two things move:
   * armc itself, and the Ascendant, which enters through its right
   * ascension and its declination.
   *   u    = RA(ac) - (th - 90)
   *   kr   = longitude of (u, dec(ac)) rotated by -(90 - fi)
   *   RA_i = longitude of (30i, 0) rotated by 90, shifted by kr, rotated
   *          by (90 - fi), plus (th - 90)
   *   cusp = ecliptic longitude having right ascension RA_i
   * The two rotations are carried by swe_cotrans_sp(), which moves a
   * velocity along with its position, so nothing here is differenced; the
   * ecliptic/equator conversions are differentiated in closed form
   * through dRA/dlon = cos(eps) / (cos^2 lon + cos^2 eps sin^2 lon).
   * The singular direction enters only through ac_speed, which is
   * AscDash()'s and is already correct at the horizon tangency. */
  if (hsp->do_hspeed) {
    double de, dde, u, du, kr, dkr, wac;
    double xa[6];
    xa[0] = hsp->ac; xa[1] = 0.0; xa[2] = 1.0;
    swe_cotrans(xa, xa, -v->ekl);
    de = xa[1];
    wac = cosd(hsp->ac) * cosd(hsp->ac) + v->cose * v->cose * sind(hsp->ac) * sind(hsp->ac);
    dde = cosd(hsp->ac) * v->sine / cosd(de) * hsp->ac_speed;
    u = swe_degnorm(xa[0] - (v->th - 90));
    du = v->cose / wac * hsp->ac_speed - ARMCS;
    {
	/* swe_cotrans_sp() rotates a position and its velocity together, so the
	 * rotation needs no differencing: hand it (u, de) moving at (du, dde) and
	 * read the rotated longitude and its rate straight back out. */
	double xb[6];
	xb[0] = u; xb[1] = de; xb[2] = 1.0;
	xb[3] = du; xb[4] = dde; xb[5] = 0.0;
	swe_cotrans_sp(xb, xb, -(90 - v->fi));
	kr = xb[0];
	dkr = xb[3];
    }
    for (v->i = 0; v->i < 6; v->i++) {
	double xc[6], dRAi, wc;
	xc[0] = 30.0 * v->i; xc[1] = 0.0; xc[2] = 1.0;
	xc[3] = 0.0; xc[4] = 0.0; xc[5] = 0.0;
	swe_cotrans_sp(xc, xc, 90);
	xc[0] += kr; xc[3] = dkr;
	swe_cotrans_sp(xc, xc, 90 - v->fi);
	dRAi = xc[3] + ARMCS;
	wc = cosd(hsp->cusp[v->i+1]) * cosd(hsp->cusp[v->i+1])
	   + v->cose * v->cose * sind(hsp->cusp[v->i+1]) * sind(hsp->cusp[v->i+1]);
	hsp->cusp_speed[v->i+1] = dRAi * wc / v->cose;
	hsp->cusp_speed[v->i+7] = hsp->cusp_speed[v->i+1];
    }
  }
  return CALCH_OK;
}

/* house system 'Y', part of CalcH() */
static int calch_Y(struct houses *hsp, struct calch_vars *v)
{
/* APC houses */
  for (v->i = 1; v->i <= 12; v->i++) {
    hsp->cusp[v->i] = apc_sector(v->i, v->fi * DEGTORAD, v->ekl * DEGTORAD, v->th * DEGTORAD);
  }
  //hsp->ac = hsp->cusp[1];
  //hsp->mc = hsp->cusp[10];
  /* note the MC provided by apc_sector() near latitude 90 is not accurate */
  hsp->cusp[10] = hsp->mc;
  hsp->cusp[4] = swe_degnorm(hsp->mc + 180);
  if (hsp->do_hspeed) {
    for (v->i = 1; v->i <= 12; v->i++)
	hsp->cusp_speed[v->i] = apc_sector_speed(v->i, v->fi * DEGTORAD, v->ekl * DEGTORAD, v->th * DEGTORAD);
    /* cusps 4 and 10 are taken from the generic MC above, not from
     * apc_sector(), so their speeds come from the MC as well; cusps 1 and 7
     * are the Ascendant and Descendant and use AscDash(), which is defined
     * at the horizon tangency where apc_sector() itself is not.
     * In the released code that identity failed within 1e-10 degrees of
     * the equator, where apc_sector() replaced the declination of the
     * Ascendant by the constant 90 - VERY_SMALL. The product
     * tan(dasc) * tan(ph) then swept from 0 to about 10 across that band
     * and the cusps it returned were not the Ascendant and Descendant at
     * all: just inside 1e-10 degrees of latitude cusp 1 was 48 degrees from
     * the Ascendant and cusps 1 and 7 were 95 degrees away from opposite.
     * This file repairs that defect in apc_sector() by using sin(kv) in
     * place of the round trip through dasc, which moves positions inside
     * that band only (e.g. lat 5e-11, armc 242: cusp 1 was 303.139, is now
     * the Ascendant 329.906). apc_sector_speed() differentiates the
     * corrected form. Cusps 1 and 7 now agree with the Ascendant and
     * Descendant to about 1e-11 degrees at every latitude (test of
     * 2026-11-13). The band is about a fiftieth of a millimetre wide on the
     * ground. */
    hsp->cusp_speed[10] = hsp->mc_speed;
    hsp->cusp_speed[4] = hsp->mc_speed;
    hsp->cusp_speed[1] = hsp->ac_speed;
    hsp->cusp_speed[7] = hsp->ac_speed;
  }
  /* within polar circle, when mc sinks below horizon and 
   * ascendant changes to western hemisphere, all cusps
   * must be added 180 degrees. 
   * houses will be in clockwise direction */
  if (fabs(v->fi) >= 90 - v->ekl) {  /* within polar circle */
    v->acmc = swe_difdeg2n(hsp->ac, hsp->mc);
    if (v->acmc < 0) {
      hsp->ac = swe_degnorm(hsp->ac + 180);
      hsp->mc = swe_degnorm(hsp->mc + 180);
	for (v->i = 1; v->i <= 12; v->i++)
	  hsp->cusp[v->i] = swe_degnorm(hsp->cusp[v->i] + 180);
    }
  }
  return CALCH_OK;
}

/* house system Placidus (default), part of CalcH() */
static int calch_P(struct houses *hsp, struct calch_vars *v)
{
/* Placidus houses */
  if (fabs(v->fi) >= 90 - v->ekl) {  /* within polar circle */
    v->retc = ERR;
    strcpy(hsp->serr, "within polar circle, switched to Porphyry"); 
    return CALCH_PORPHYRY;
  } 
  v->a = asind(tand(v->fi) * v->tane);
  v->fh1 = atand(sind(v->a / 3) / v->tane);
  v->fh2 = atand(sind(v->a * 2 / 3) / v->tane);
  /* ************  house 11 ******************** */
  if (plac_cusp_iter(hsp, 11, swe_degnorm(30 + v->th), v->fh1, 1, 3, 1.0 / 3, v->tanfi, v->sine, v->cose, v->niter_max) == ERR) {
    v->retc = ERR;
    strcpy(hsp->serr, "very close to polar circle, switched to Porphyry"); 
    return CALCH_PORPHYRY;
  }
  /* ************  house 12 ******************** */
  if (plac_cusp_iter(hsp, 12, swe_degnorm(60 + v->th), v->fh2, 1, 1.5, 2.0 / 3, v->tanfi, v->sine, v->cose, v->niter_max) == ERR) {
    v->retc = ERR;
    strcpy(hsp->serr, "very close to polar circle, switched to Porphyry"); 
    return CALCH_PORPHYRY;
  }
  /* ************  house  2 ******************** */
  if (plac_cusp_iter(hsp, 2, swe_degnorm(120 + v->th), v->fh2, 1, 1.5, 2.0 / 3, v->tanfi, v->sine, v->cose, v->niter_max) == ERR) {
    v->retc = ERR;
    strcpy(hsp->serr, "very close to polar circle, switched to Porphyry"); 
    return CALCH_PORPHYRY;
  }
  /* ************  house  3 ******************** */
  if (plac_cusp_iter(hsp, 3, swe_degnorm(150 + v->th), v->fh1, 1, 3, 1.0 / 3, v->tanfi, v->sine, v->cose, v->niter_max) == ERR) {
    v->retc = ERR;
    strcpy(hsp->serr, "very close to polar circle, switched to Porphyry"); 
    return CALCH_PORPHYRY;
  }
  return CALCH_OK;
}

static int CalcH(
	double th, double fi, double ekl, char hsy, struct houses *hsp)
/* *********************************************************
 *  Arguments: th = sidereal time (angle 0..360 degrees
 *             hsy = letter code for house system;
 *                   A  equal
 *                   E  equal
 *                   B  Alcabitius
 *                   C  Campanus
 *                   D  equal (MC)
 *                   F  Carter "Poli-Equatorial"
 *                   G  36 Gauquelin sectors
 *                   H  horizon / azimut
 *                   I  Sunshine solution Treindl
 *                   i  Sunshine solution Makransky
 *                   J  Savard-A
 *                   K  Koch
 *                   L  Pullen SD "sinusoidal delta", ex Neo-Porphyry
 *                   M  Morinus
 *                   N	equal/1=Aries
 *                   O  Porphyry
 *                   P  Placidus
 *                   Q  Pullen SR "sinusoidal ratio"
 *                   R  Regiomontanus
 *                   S	Sripati
 *                   T  Polich/Page ("topocentric")
 *                   U  Krusinski-Pisa-Goelzer
 *                   V  equal Vehlow
 *                   W  equal, whole sign
 *                   X  axial rotation system/ Meridian houses
 *                   Y  APC houses
 *             fi = geographic latitude
 *             ekl = obliquity of the ecliptic
 * *********************************************************
 *  Koch and Placidus don't work in the polar circle.
 *  We swap MC/IC so that MC is always before AC in the zodiac
 *  We then divide the quadrants into 3 equal parts, ie apply Porphyry.
 * *********************************************************
 *  All angles are expressed in degrees.
 *  Special trigonometric functions sind, cosd etc. are
 *  implemented for arguments in degrees.
 ***********************************************************/
{
  struct calch_vars cv, *v = &cv;
  int rc;
  v->th = th; v->fi = fi; v->ekl = ekl; v->hsy = hsy;
  v->retc = OK;
  v->niter_max = 100; // maximum iterations allowed with Placidus
  *hsp->serr = '\0';
  hsp->do_interpol = 0;
  v->cose  = cosd(v->ekl);
  v->sine  = sind(v->ekl);
  v->tane  = tand(v->ekl);
  /* north and south poles */
  if (fabs(fabs(v->fi) - 90) < VERY_SMALL) {
    if (v->fi < 0)
      v->fi = -90 + VERY_SMALL;
    else
      v->fi = 90 - VERY_SMALL;
  }
  v->tanfi = tand(v->fi);
  // mc (until 3.01 a copy of the code of swi_armc_to_mc())
  hsp->mc = swe_degnorm(swi_armc_to_mc(v->th, v->ekl));
  if (hsp->do_speed) hsp->mc_speed = AscDash(v->th, 0, v->sine, v->cose); 
  // ascendant
  // In case of ascendant, the great circle is the horizon, which has pole height latitude.
  // intersection equator horizon is at th + 90, reactasce 90° east of meridian.
  hsp->ac = Asc1(v->th + 90, v->fi, v->sine, v->cose);
  if (hsp->do_speed) 
    hsp->ac_speed = AscDash(v->th + 90, v->fi, v->sine, v->cose);
  if (hsp->do_hspeed) {
    for (v->i = 0; v->i <= 12; v->i++)
      hsp->cusp_speed[v->i] = 0;
  }
  hsp->armc_speed = ARMCS;
  // these cusp[1] and cusp[10] values may be changed further down for some house systems
  hsp->cusp[1] = hsp->ac;
  hsp->cusp[10] = hsp->mc;
  if (hsp->do_hspeed) {	
    hsp->cusp_speed[1] = hsp->ac_speed;
    hsp->cusp_speed[10] = hsp->mc_speed;
  }
  /* we respect smaller case letter for i, otherwise they are deprecated */
  if (v->hsy > 95 && v->hsy != 'i') {
    sprintf(hsp->serr, "use of lower case letters like %c for house systems is deprecated", v->hsy);
    v->hsy = (char) (v->hsy - 32);/* translate into capital letter */
  }
  switch (v->hsy) {
  case 'A': case 'E':
    rc = calch_A(hsp, v);
    break;
  case 'D':
    rc = calch_D(hsp, v);
    break;
  case 'C':
    rc = calch_C(hsp, v);
    break;
  case 'H':
    rc = calch_H(hsp, v);
    break;
  case 'I': case 'i':
    rc = calch_I(hsp, v);
    break;
  case 'J':
    rc = calch_J(hsp, v);
    break;
  case 'K':
    rc = calch_K(hsp, v);
    break;
  case 'L':
    rc = calch_L(hsp, v);
    break;
  case 'N':
    rc = calch_N(hsp, v);
    break;
  case 'O':
    rc = calch_O(hsp, v);
    break;
  case 'Q':
    rc = calch_Q(hsp, v);
    break;
  case 'R':
    rc = calch_R(hsp, v);
    break;
  case 'S':
    rc = calch_S(hsp, v);
    break;
  case 'T':
    rc = calch_T(hsp, v);
    break;
  case 'V':
    rc = calch_V(hsp, v);
    break;
  case 'W':
    rc = calch_W(hsp, v);
    break;
  case 'X':
    rc = calch_X(hsp, v);
    break;
  case 'M':
    rc = calch_M(hsp, v);
    break;
  case 'F':
    rc = calch_F(hsp, v);
    break;
  case 'B':
    rc = calch_B(hsp, v);
    break;
  case 'G':
    rc = calch_G(hsp, v);
    break;
  case 'U':
    rc = calch_U(hsp, v);
    break;
  case 'Y':
    rc = calch_Y(hsp, v);
    break;
  default:
    rc = calch_P(hsp, v);
    break;
  } /* end switch */
  if (rc == CALCH_PORPHYRY)
    (void) calch_O(hsp, v);
  if (v->hsy != 'G' && v->hsy != 'Y' && toupper(v->hsy) != 'I' ) {
    hsp->cusp[4] = swe_degnorm(hsp->cusp[10] + 180);
    hsp->cusp[5] = swe_degnorm(hsp->cusp[11] + 180);
    hsp->cusp[6] = swe_degnorm(hsp->cusp[12] + 180);
    hsp->cusp[7] = swe_degnorm(hsp->cusp[1] + 180);
    hsp->cusp[8] = swe_degnorm(hsp->cusp[2] + 180);
    hsp->cusp[9] = swe_degnorm(hsp->cusp[3] + 180);
    if (hsp->do_hspeed && ! hsp->do_interpol) {
      hsp->cusp_speed[4] = hsp->cusp_speed[10];
      hsp->cusp_speed[5] = hsp->cusp_speed[11];
      hsp->cusp_speed[6] = hsp->cusp_speed[12];
      hsp->cusp_speed[7] = hsp->cusp_speed[1];
      hsp->cusp_speed[8] = hsp->cusp_speed[2];
      hsp->cusp_speed[9] = hsp->cusp_speed[3];
    }
  }
  /* vertex */
  if (v->fi >= 0)
    v->f = 90 - v->fi;
  else
    v->f = -90 - v->fi;
  hsp->vertex = Asc1(v->th - 90, v->f, v->sine, v->cose);
  if (hsp->do_speed) hsp->vertex_speed = AscDash(v->th - 90, v->f, v->sine, v->cose);
  /* with tropical latitudes, the vertex behaves strange, 
   * in a similar way as the ascendant within the polar
   * circle. we keep it always on the western hemisphere.*/
  if (fabs(v->fi) <= v->ekl) {
	v->vemc = swe_difdeg2n(hsp->vertex, hsp->mc);
    if (v->vemc > 0)
      hsp->vertex = swe_degnorm(hsp->vertex + 180);
  }
  /* 
   * some strange points:
   */
  /* equasc (equatorial ascendant) */
  v->th2 = swe_degnorm(v->th + 90);
  // until 3.01 a copy of the code of swi_armc_to_mc()
  hsp->equasc = swe_degnorm(swi_armc_to_mc(v->th2, v->ekl));
  if (hsp->do_speed) hsp->equasc_speed = AscDash(v->th + 90, 0, v->sine, v->cose); 
  /* "co-ascendant" W. Koch */
  hsp->coasc1 = swe_degnorm(Asc1(v->th - 90, v->fi, v->sine, v->cose) + 180);
  if (hsp->do_speed) hsp->coasc1_speed = AscDash(v->th - 90, v->fi, v->sine, v->cose);
  /* "co-ascendant" M. Munkasey */
  if (v->fi >= 0) {
    hsp->coasc2 = Asc1(v->th + 90, 90 - v->fi, v->sine, v->cose);
    if (hsp->do_speed) hsp->coasc2_speed = AscDash(v->th + 90, 90 - v->fi, v->sine, v->cose);
  } else { /* southern hemisphere */
    hsp->coasc2 = Asc1(v->th + 90, -90 - v->fi, v->sine, v->cose);
    if (hsp->do_speed) hsp->coasc2_speed = AscDash(v->th + 90, -90 - v->fi, v->sine, v->cose);
  }
  /* "polar ascendant" M. Munkasey */
  hsp->polasc = Asc1(v->th - 90, v->fi, v->sine, v->cose);
  if (hsp->do_speed) hsp->polasc_speed = AscDash(v->th - 90, v->fi, v->sine, v->cose);
  return v->retc;
} /* procedure houses */

/*****
 * oblique triangle formed by: great circle with pole height f, ecliptic and equator,
 * x = intersection equator - great circle, measured along equator.
 * return crossing of ecliptic with great circle.
 * Prepare quadrants before doing the work in Asc2.
 */
static double Asc1(double x1, double f, double sine, double cose) 
{ 
  int n;
  double ass;
  x1 = swe_degnorm(x1);
  n  = (int) ((x1 / 90) + 1);	// n is quadrant 1..4
  if (fabs(90 - f) < VERY_SMALL) { // near north pole
    return 180;
  }
  if (fabs(90 + f) < VERY_SMALL) { // near south pole
    return 0;
  }
  if (n == 1)
    ass = ( Asc2(x1, f, sine, cose));
  else if (n == 2) 
    ass = (180 - Asc2(180 - x1, - f, sine, cose));
  else if (n == 3)
    ass = (180 + Asc2(x1 - 180, - f, sine, cose));
  else
    ass = (360 - Asc2(360- x1,  f, sine, cose));
  ass = swe_degnorm(ass);
  if (fabs(ass - 90) < VERY_SMALL)	/* rounding, e.g.: if */
	ass = 90;				/* fi = 0 & st = 0, ac = 89.999... */
  if (fabs(ass - 180) < VERY_SMALL)
    ass = 180;
  if (fabs(ass - 270) < VERY_SMALL)	/* rounding, e.g.: if */
    ass = 270;				/* fi = 0 & st = 0, ac = 89.999... */
  if (fabs(ass - 360) < VERY_SMALL)
    ass = 0;
  return ass;
}  /* Asc1 */


/*
 * x in range 0..90
 * f in range -90 .. +90
 * sine, cose around e=23°
 * oblique triangle formed by: great circle with pole height f, ecliptic and equator,
 * In case of ascendant, the great circle is the horizon, which has pole height latitude.
 * x = intersection equator - great circle, measured along equator.
 * return crossing of ecliptic with great circle.
 */
static double Asc2(double x, double f, double sine, double cose) 
{
  double ass, sinx;
  // from https://en.wikipedia.org/wiki/Spherical_trigonometry CT5
  // cot c sin a = cot C sin B + cos a cos B, with B = ecl, a = x, C = 90 +f
  // cot 90 + f = - tan f
  ass = - tand(f) * sine + cose * cosd(x);
  if (fabs(ass) < VERY_SMALL)
    ass = 0;
  sinx = sind(x);
  if (fabs(sinx) < VERY_SMALL)
    sinx = 0;
  if (sinx == 0) {
    if (ass < 0)
      ass = -VERY_SMALL;
    else
      ass = VERY_SMALL;
  } else if (ass == 0) {
    if (sinx < 0)
      ass = -90;
    else
      ass = 90;
  } else {
    // resolve ass = sin x cot c; cot c = ass / sini x; tan c = sin x / ass
    ass = atand(sinx / ass);
  }
  if (ass < 0)
    ass = 180 + ass;
  return (ass);
} /* Asc2 */

/* Pole height used by Placidus and by the Gauquelin sectors: the cusp's own
 * declination sets it, so it moves as the cusp moves. fac is 1/3 or 2/3 for
 * Placidus and ih2/9 for the Gauquelin sectors. */
/* The cusp sitting on an equinox is the degenerate case: the declination and
 * with it tant go to zero, and the pole height becomes 0/0. Its limit is
 * finite and independent of the cusp, atand(fac * tanfi), which is what the
 * callers use for the speed in that branch; here it is reported through *ok
 * so that plac_speed() skips the correction rather than differencing across it.
 * *ok is a separate flag rather than a magic return value because 0 is also a
 * perfectly good pole height: on the equator tanfi is 0 and every cusp has
 * pole 0, which is not a degeneracy but the correct answer. */
static double plac_pole(double cusp, double tanfi, double fac, double sine, int *ok)
{
  double tant = tand(asind(sine * sind(cusp)));
  double v;
  *ok = 0;
  if (fabs(tant) < VERY_SMALL)
    return 0;
  v = tanfi * tant;
  if (v > 1 || v < -1)
    return 0;
  *ok = 1;
  return atand(sind(asind(v) * fac) / tant);
}

/* Partial derivative of Asc1() with respect to the pole height, the companion
 * to AscDash(), which differentiates the first argument instead. Asc1() is
 *   Asc = atan(sin x / c),   c = cos(e) cos x - tan f sin(e),
 * mapped into the right quadrant, and the mapping leaves this derivative
 * unchanged in all four of them, so one expression covers the circle.
 * Both variables are in degrees and the conversion factors cancel. */
static double AscDashPole(double x, double f, double sine, double cose)
{
  double sinx = sind(x), cosf = cosd(f);
  double c = cose * cosd(x) - tand(f) * sine;
  double d = sinx * sinx + c * c;
  /* The two tests are not equally reachable. cos(f) cannot get small: f comes
   * from atand() and would need |tant| below any usable tolerance, which
   * plac_pole() already refuses. d can, in principle: it vanishes when x is
   * near 0 and
   * tan(f) approaches cot(eps), that is a pole height near 90 - eps, which is
   * a real Placidus configuration near the polar circle. It did not occur in
   * 1.4e7 sampled calls, but it is not impossible the way the other one is. */
  if (d < VERY_SMALL_DENOM || fabs(cosf) < VERY_SMALL_DENOM)
    return 0;
  return sinx * sine / (cosf * cosf * d);
}

/* Derivative of plac_pole() with respect to the cusp, following the same chain
 *   dek  = asin(sin(e) sin(cusp)),   T = tan(dek),
 *   pole = atan(sin(fac * asin(tanfi T)) / T).
 * *ok clears on the degeneracies plac_pole() itself reports, and additionally
 * in a thin band where |tanfi T| approaches 1 and this derivative runs away
 * although plac_pole() itself is still fine. The caller has already refused
 * |tanfi T| > 1 and switched to Porphyry, so the band is only reachable within
 * about 1e-5 of the polar circle; plac_speed() falls back to AscDash() there,
 * as it did before. */
static double plac_pole_slope(double cusp, double tanfi, double fac, double sine, int *ok)
{
  double s = sine * sind(cusp), rs = 1 - s * s;
  double dek, cdek, tt, ddek, dtt, v, rv, dv, a, da, n, dn, q;
  *ok = 0;
  if (rs < VERY_SMALL_DENOM)
    return 0;
  dek = asind(s);
  cdek = cosd(dek);
  tt = tand(dek);
  if (fabs(tt) < VERY_SMALL_DENOM)
    return 0;
  ddek = sine * cosd(cusp) / sqrt(rs);
  dtt = DEGTORAD * ddek / (cdek * cdek);
  v = tanfi * tt;
  rv = 1 - v * v;
  if (rv < VERY_SMALL_DENOM)
    return 0;
  dv = tanfi * dtt;
  a = asind(v) * fac;
  da = fac * RADTODEG / sqrt(rv) * dv;
  n = sind(a);
  dn = DEGTORAD * cosd(a) * da;
  q = n / tt;
  *ok = 1;
  return RADTODEG / (1 + q * q) * (dn * tt - n * dtt) / (tt * tt);
}

/* True derivative of a cusp that is only defined implicitly, by
 *   cusp = Asc1(rectasc, f(cusp)),
 * as in Placidus and the Gauquelin sectors, where the iteration above has
 * already converged on the cusp. Placidus trisects the diurnal and nocturnal
 * semi-arcs of each ecliptic degree, so every cusp carries its own pole
 * height, and that pole height is what makes the derivative implicit. Beyond
 * the polar circles the trisection has nothing to divide and the system is
 * undefined; falling back to Porphyry there is what the caller already does
 * and is standard practice across programs, so no speed is produced for those
 * latitudes by this function. AscDash() is the partial derivative with
 * respect to rectasc alone, but the pole height follows the cusp, so
 *   dcusp/dth = A_x / (1 - A_f * df/dcusp).
 * Both partials are closed form, AscDashPole() and plac_pole_slope(). If
 * either leaves its domain the correction is skipped rather than guessed. */
static double plac_speed(double rectasc, double cusp, double f, double tanfi,
			 double fac, double sine, double cose)
{
  double dA_df, df_dc, denom, ad, fc;
  int k, ok;
  /* The caller's cusp comes out of a loop that stops at VERY_SMALL_PLAC_ITER,
   * a hundredth of an arcsecond, and its f belongs to the iterate before that.
   * Both are far more accurate than the cusp needs to be, but they set a floor
   * on the derivative, which depends on the pole height through the correction
   * below, so the fixed point is refined here before differentiating.
   *
   * The loop runs to a tolerance rather than a fixed number of steps, and that
   * matters. A version that took exactly one step was tried, because at
   * ordinary latitudes one is enough: below 60 degrees it agreed with a fully
   * converged reference to 4.7e-11 relative and ran Placidus at 1.33 times the
   * unpatched cost instead of 1.60. It is wrong near the polar circle. The
   * map's contraction factor approaches 1 as |tanfi tant| approaches 1, so one
   * step barely moves the iterate and the implicit function correction is then
   * evaluated at a pair that is not a fixed point. At latitude 66.5, armc
   * 268.7, Placidus cusp 2 came out 743.729633 against a true 743.729661, and
   * Gauquelin sector 2 at 66.5606 was out by 3.3 arcseconds a day. The onset is
   * around latitude 65, which is inhabited. Fixed step counts are therefore
   * not safe here whatever the count.
   *
   * 1e-9 degrees rather than the 1e-12 tried first: at 1e-9 the returned speed
   * already agrees with a reference built at VERY_SMALL_PLAC_ITER = 1e-14 and
   * niter_max = 2000 to 7.5e-11 relative at the worst point near the polar
   * circle, and tightening to 1e-11 moves it by 3e-8 degrees per day, which
   * nothing downstream can use. The composed map cannot settle below about
   * 1e-13 degrees on cusps near 100 degrees anyway, so a target below that only
   * makes the loop exit by exhaustion instead of by convergence. */
  for (k = 0; k < 20; k++) {
    fc = plac_pole(cusp, tanfi, fac, sine, &ok);
    if (! ok)
      break;
    f = fc;
    fc = Asc1(rectasc, f, sine, cose);
    if (fabs(swe_difdeg2n(fc, cusp)) < 1e-9)
      break;
    cusp = fc;
  }
  ad = AscDash(rectasc, f, sine, cose);
  /* f comes out of atand(), so it is always strictly inside +-90 and this
   * never fires. It is kept because the expression below divides by cos(f)
   * through Asc1(), and a future change to how f is formed should not be able
   * to reach that division silently. */
  if (fabs(f) > 90 - VERY_SMALL)
    return ad;
  dA_df = AscDashPole(rectasc, f, sine, cose);
  df_dc = plac_pole_slope(cusp, tanfi, fac, sine, &ok);
  if (! ok)			/* degenerate, see plac_pole() */
    return ad;
  denom = 1 - dA_df * df_dc;
  if (fabs(denom) < VERY_SMALL_DENOM)
    return ad;
  return ad / denom;
}

/* Pullen SR sector widths for a quadrant of size q, factored out of case 'Q'
 * so that the same code can be evaluated at neighbouring q when the cusp
 * speeds are wanted. */
static void pullen_sr_sectors(double q, double *x, double *xr, double *xr3, double *xr4, double *rp)
{
  double c, csq, ccr, cqx, r, r1, r2;
  double third = 1.0 / 3.0;
  double two23 = pow(2.0 * 2.0, third);        // 2^(2/3)
  if (q < 1e-30) {    // degenerate case of quadrant = zer0
    *x = *xr = *xr3 = 0;
    *xr4 = 180;
    if (rp != NULL) *rp = 0;
    return;
  }
  c = (180 - q) / q;
  csq = c * c;
  ccr = pow(csq - c, third);          // cuberoot(c^2 -c)
  cqx = sqrt(two23 * ccr + 1.0);      // sqrt{2^(2/3)*cuberoot(c^2-c) + 1}
  r1 = 0.5 * cqx;
  r2 = 0.5 * sqrt(-2*(1-2*c) / cqx - two23 * ccr + 2);
  r = r1 + r2 - 0.5;
  *x = q / (2 * r + 1);
  *xr = r * *x;
  *xr3 = *xr * r * r;
  *xr4 = *xr3 * r;
  if (rp != NULL) *rp = r;
}

/* Sector widths differentiated with respect to the quadrant size q.
 * r is a root of a quartic and the radicals above are unpleasant to
 * differentiate, but r never has to be differentiated in that form. Pullen
 * (https://www.astrolog.org/astrolog/astsine.htm) defines the system by two
 * equations, rx + x + rx = q and
 * xr^3 + xr^4 + xr^3 = 180 - q, so the two quadrants add up:
 *   q = x (1 + 2r),   180 - q = x r^3 (2 + r),
 * and eliminating x leaves
 *   F(r, q) = q r^3 (2 + r) - (180 - q)(1 + 2r) = 0.
 * Implicit differentiation of F gives dr/dq, and the widths follow by the
 * product rule. This is exact, and it is defined at q = 90, where a difference
 * taken in q would have to turn one-sided. r running away as q goes to zero is
 * the intended behaviour, not a numerical accident: Pullen notes that in the
 * degenerate case Asc = MC, x goes to 0 and r goes to infinity, which is what
 * the q < 1e-4 guard in case 'Q' stands in for. */
static void pullen_sr_slopes(double q, double r, double x, double xr, double xr3,
			     double *dx, double *dxr, double *dxr3, double *dxr4)
{
  double dFdr = q * (4 * r * r * r + 6 * r * r) - 2 * (180 - q);
  double dFdq = r * r * r * (2 + r) + (1 + 2 * r);
  double dr, den = 2 * r + 1;
  /* dFdr cannot vanish on the constraint surface. Setting it to zero gives
   * q r^2 (3 + 2r) = 180 - q, and substituting the two defining equations
   * leaves (1 + 2r)(3 + 2r) = r(2 + r), that is (r + 1)^2 = 0. r is positive
   * throughout, so this guard is defensive only. */
  if (fabs(dFdr) < VERY_SMALL_DENOM) {
    *dx = *dxr = *dxr3 = *dxr4 = 0;
    return;
  }
  dr = -dFdq / dFdr;
  *dx = 1 / den - q * 2 * dr / (den * den);
  *dxr = dr * x + r * *dx;
  *dxr3 = *dxr * r * r + xr * 2 * r * dr;
  *dxr4 = *dxr3 * r + xr3 * dr;
}

// derivative of Asc1, computes speed
// code contributed by Graham Dawson
static double AscDash(double x, double f, double sine, double cose)
{
  double cosx = cosd(x);
  double sinx = sind(x);
  double sinx2 = sinx * sinx;
  double c = cose * cosx - tand(f) * sine;
  double d = sinx2 + c * c;
  double dudt;
  if (d > VERY_SMALL) {
      dudt = (cosx * c + cose * sinx2) / d;
  } else {
      dudt = 0.0; //  When we are on axis of ecliptic
  }
  return dudt * ARMCS;	// 360.985647366;
}

/* if ascendant is on western half of horizon, add 180° */
static double fix_asc_polar(double asc, double armc, double eps, double geolat)
{
  double demc = atand(sind(armc) * tand(eps));
  if (geolat >= 0 && 90 - geolat + demc < 0)
    asc = swe_degnorm(asc + 180);
  if (geolat < 0 && -90 - geolat + demc > 0)
    asc = swe_degnorm(asc + 180);
  return asc;
}

/* Computes the house position of a planet or another point,
 * in degrees: 0 - 30 = 1st house, 30 - 60 = 2nd house, etc.
 * armc 	sidereal time in degrees
 * geolat	geographic latitude
 * eps		true ecliptic obliquity
 * hsys		house system character
 * xpin		array of 6 doubles:
 * 		only the first two of them are used: ecl. long., lat.
 * serr		error message area
 *
 * House position is returned by function.
 * Currently, geometrically correct house positions are provided 
 * for the following house methods:
 * A/E Equal, V Vehlow, W Whole Signs, D Equal/MC, N Equal/Zodiac,
 * O Porphyry, B Alcabitius, X Meridian, F Carter, M Morinus,
 * P Placidus, K Koch, C Campanus, R Regiomontanus, U Krusinski, 
 * T Topocentric, H Horizon, G Gauquelin.
 *
 * A simplified house position (distance_from_cusp / house_size)
 * is currently provided for the following house methods:
 * Y APC houses, L Pullen SD, Q Pullen SR, I Sunshine, S Sripati.
 *
 * IMPORTANT: This function should NOT be used for sidereal astrology.
 * If you cannot avoid doing so, please note:
 * - The input longitudes (xpin) MUST always be tropical, even if you 
 *   are a siderealist.
 * - Sidereal and tropical house positions are identical for most house
 *   systems, if a traditional definition of the sidereal zodiac is used 
 *   (sid = trop - ayanamsa).
 * - The function does NOT provide correct positions for Whole Sign houses.
 * - The function does NOT provide correct positions, if you use a 
 *   non-traditional sidereal method (where the sidereal plane is not 
 *   identical to the ecliptic of date) with a house system whose definition 
 *   is dependent on the ecliptic, such as: 
 *   equal, Porphyry, Alcabitius, Koch, Krusinski (all others should work).
 * The Swiss Ephemeris currently does not handle these cases.
 */
/* local variables and parameters of swe_house_pos(), shared with the
 * functions of the house systems (until 3.01 one function of 660 lines) */
struct hpos_vars {
  struct swe_data *swed;
  double armc, geolat, eps;
  int hsys;
  double *xpin;
  char *serr;
  double xp[6], xeq[6], ra, de, mdd, mdn, sad, san;
  double hpos, sinad, ad, a, admc, adp, samc, asc, mc, acmc, tant;
  double fh, ra0, tanfi, sinfi, fac, dfac, tanx;
  double x[3], xasc[3], xs1, xs2, raep, raaz, oblaz, xtemp; /* BK 21.02.2006 */
  double hcusp[37], ascmc[10];
  double sine, cose;
  double c1, c2, d, hsize;
  int i, j, nloop;
  double dsun, darmc, harmc, y, sinpsi, sa;
  AS_BOOL is_western_half;
  AS_BOOL is_above_hor, is_invalid, is_circumpolar;
};

/* house position for the house system(s) 'N', part of swe_house_pos() */
static void hpos_N(struct hpos_vars *v)
{
// equal (1=Aries)
  v->xp[0] = v->xpin[0];
  v->hpos = v->xp[0] / 30.0 + 1;
  return;
}

/* house position for the house system(s) 'A', 'E', 'D', 'V', 'W', part of swe_house_pos() */
static void hpos_A(struct hpos_vars *v)
{
// equal
// equal
// equal (MC)
// Vehlow
// whole signs
  v->asc = Asc1(swe_degnorm(v->armc + 90), v->geolat, v->sine, v->cose);
  v->mc = swe_degnorm(swi_armc_to_mc(v->armc, v->eps));  // until 3.01 own copy armc_to_mc() (other rounding)
  v->asc = fix_asc_polar(v->asc, v->armc, v->eps, v->geolat);
  v->xp[0] = swe_degnorm(v->xpin[0] - v->asc);
  if (v->hsys == 'V')
	v->xp[0] = swe_degnorm(v->xp[0] + 15);
  if (v->hsys == 'W')
	v->xp[0] = swe_degnorm(v->xp[0] + fmod(v->asc, 30));
  if (v->hsys == 'D')
	v->xp[0] = swe_degnorm(v->xpin[0] - v->mc - 90);
  /* to make sure that a call with a house cusp position returns
   * a value within the house, 0.001" is added */
  v->xp[0] = swe_degnorm(v->xp[0] + MILLIARCSEC);
  v->hpos = v->xp[0] / 30.0 + 1;
  return;
}

/* house position for the house system(s) 'O', 'B', 'S', part of swe_house_pos() */
static void hpos_O(struct hpos_vars *v)
{
/* Porphyry */
/* Alcabitius */
/* Sripati */
  v->asc = Asc1(swe_degnorm(v->armc + 90), v->geolat, v->sine, v->cose);
  /* mc */
  v->mc = swe_degnorm(swi_armc_to_mc(v->armc, v->eps));  // until 3.01 own copy armc_to_mc() (other rounding)
  /* while MC is always south,
   * Asc must always be in eastern hemisphere */
  v->asc = fix_asc_polar(v->asc, v->armc, v->eps, v->geolat);
  if (v->hsys ==  'O' || v->hsys == 'S') {
	v->xp[0] = swe_degnorm(v->xpin[0] - v->asc);
	/* to make sure that a call with a house cusp position returns
	 * a value within the house, 0.001" is added */
	v->xp[0] = swe_degnorm(v->xp[0] + MILLIARCSEC);
	if (v->xp[0] < 180)
	  v->hpos = 1;
	else {
	  v->hpos = 7;
	  v->xp[0] -= 180;
	}
	v->acmc = swe_difdeg2n(v->asc, v->mc);
	if (v->xp[0] < 180 - v->acmc)
	  v->hpos += v->xp[0] * 3 / (180 - v->acmc);
	else
	  v->hpos += 3 + (v->xp[0] - 180 + v->acmc) * 3 / v->acmc;
    if (v->hsys == 'S') {
	  v->hpos += 0.5;
	  if (v->hpos > 12) v->hpos = 1;
	}
  } else { /* Alcabitius */
	double dek, r, sna, sda;
	dek = asind(sind(v->asc) * v->sine);	/* declination of Ascendant */
	/* must treat the case fi == 90 or -90 */
	v->tanfi = tand(v->geolat);
	r = -v->tanfi * tand(dek);
	/* must treat the case of abs(r) > 1; probably does not happen
	 * because dek becomes smaller when fi is large, as ac is close to
	 * zero Aries/Libra in that case.
	 */
	sda = acos(r) * RADTODEG;	/* semidiurnal arc, measured on equator */
	sna = 180 - sda;		/* complement, seminocturnal arc */
	if (v->mdd > 0) {
	  if (v->mdd < sda) 
	    v->hpos = v->mdd * 90 / sda;
	  else
	    v->hpos = 90 + (v->mdd - sda) * 90 / sna;
	} else {
	  if (v->mdd > -sna) 
	    v->hpos = 360 + v->mdd * 90 / sna;
	  else
	    v->hpos = 270 + (v->mdd + sna) * 90 / sda;
	}
	v->hpos = swe_degnorm(v->hpos - 90) / 30.0 + 1.0;
	if (v->hpos >= 13.0) v->hpos -= 12;
  }
  return;
}

/* house position for the house system(s) 'X', part of swe_house_pos() */
static void hpos_X(struct hpos_vars *v)
{
/* Meridian or axial rotation system */
  v->hpos = swe_degnorm(v->mdd - 90) / 30.0 + 1.0;
  return;
}

/* house position for the house system(s) 'F', part of swe_house_pos() */
static void hpos_F(struct hpos_vars *v)
{
/* Carter poli-equatorial */
  v->x[0] = Asc1(swe_degnorm(v->armc + 90), v->geolat, v->sine, v->cose);
  v->x[0] = fix_asc_polar(v->x[0], v->armc, v->eps, v->geolat);
  v->x[1] = 0;
  swe_cotrans(v->x, v->x, -v->eps);
  v->hpos = swe_degnorm(v->ra - v->x[0]) / 30.0 + 1;
  return;
}

/* house position for the house system(s) 'M', part of swe_house_pos() */
static void hpos_M(struct hpos_vars *v)
{
{ /* Morinus */
  double a = v->xpin[0];
  if (fabs(a - 90) > VERY_SMALL
    && fabs(a - 270) > VERY_SMALL) {
    v->tant = tand(a);
	v->hpos = atand(v->tant / v->cose);
    if (a > 90 && a <= 270) 
      v->hpos = swe_degnorm(v->hpos + 180);
  } else {
	if (fabs(a - 90) <= VERY_SMALL)
      v->hpos = 90;
    else 
      v->hpos = 270;
  } /*  if */
  v->hpos = swe_degnorm(v->hpos - v->armc - 90);
  v->hpos = v->hpos / 30.0 + 1;
}
  return;
/* version of Koch method: do calculations within circumpolar circle,
 * if possible; make sure house positions 4 - 9 only appear on western
 * hemisphere */
}

/* house position for the house system(s) 'K', part of swe_house_pos() */
static void hpos_K(struct hpos_vars *v)
{
// Koch
  //demc = atand(sind(armc) * tand(eps));
  v->is_invalid = FALSE;
  v->is_circumpolar = FALSE;
  /* object is within a circumpolar circle */
  if (90 - v->geolat < v->de || -90 - v->geolat > v->de) {
    v->adp = 90;
	v->is_circumpolar = TRUE;
  }
  /* object is within a circumpolar circle, southern hemisphere */
  else if (v->geolat - 90 > v->de || v->geolat + 90 < v->de) {
    v->adp = -90;
	v->is_circumpolar = TRUE;
  }
  /* object does rise and set */
  else {
	v->adp = asind(tand(v->geolat) * tand(v->de));
  }
  v->admc = tand(v->eps) * tand(v->geolat) * sind(v->armc);
  /* midheaven is circumpolar */
  if (fabs(v->admc) > 1) {
	if (v->admc > 1)
	  v->admc = 1;
	else
	  v->admc = -1;
	v->is_circumpolar = TRUE;
  }
  v->admc = asind(v->admc);
  v->samc = 90 + v->admc;
  if (v->samc == 0)
    v->is_invalid = TRUE;
  if (fabs(v->samc) > 0) {
	if (v->mdd >= 0) { /* east */
	  v->dfac = (v->mdd - v->adp + v->admc) / v->samc;
	  v->xp[0] = swe_degnorm((v->dfac - 1) * 90);
	  v->xp[0] = swe_degnorm(v->xp[0] + MILLIARCSEC);
	  /* eastern object has longer SA than midheaven */
	  if (v->dfac > 2 || v->dfac < 0)
	    v->is_invalid = TRUE; /* if this is omitted, funny things happen */
	} else {
	  v->dfac = (v->mdd + 180 + v->adp + v->admc) / v->samc;
	  v->xp[0] = swe_degnorm((v->dfac + 1) * 90);
	  v->xp[0] = swe_degnorm(v->xp[0] + MILLIARCSEC);
	  /* western object has longer SA than midheaven */
	  if (v->dfac > 2 || v->dfac < 0)
	    v->is_invalid = TRUE; /* if this is omitted, funny things happen */
	}
  }
  if (v->is_invalid) {
    v->xp[0] = 0;
	v->hpos = 0;
	if (v->serr != NULL)
      strcpy(v->serr, "Koch house position failed in circumpolar area");
	return;
  }
  if (v->is_circumpolar) {
	if (v->serr != NULL)
      strcpy(v->serr, "Koch house position, doubtful result in circumpolar area");
  }
  /* to make sure that a call with a house cusp position returns
   * a value within the house, 0.001" is added */
  v->hpos = v->xp[0] / 30.0 + 1;
  return;
}

/* house position for the house system(s) 'C', part of swe_house_pos() */
static void hpos_C(struct hpos_vars *v)
{
// Campanus
  v->xeq[0] = swe_degnorm(v->mdd - 90);
  // we measure on equator from east point towards IC.
  // transformation to prime vertical, with these coordinate references
  // EP = 0, nadir = 90, WP = 180, Zenith = 270
  swe_cotrans(v->xeq, v->xp, -v->geolat);
  /* to make sure that a call with a house cusp position returns
   * a value within the house, 0.001" is added */
  v->xp[0] = swe_degnorm(v->xp[0] + MILLIARCSEC);
  v->hpos = v->xp[0] / 30.0 + 1;
  return;
}

/* house position for the house system(s) 'J', part of swe_house_pos() */
static void hpos_J(struct hpos_vars *v)
{
// Savard-A
  v->sinfi = sind(v->geolat);
  if (fabs(v->geolat) < VERY_SMALL) {	
	v->xs2 = 1 / 3.0;
	v->xs1 = 2 / 3.0;
  } else {
	v->xs2 = sind(v->geolat / 3) / v->sinfi;	
	v->xs1 = sind(2 * v->geolat / 3) / v->sinfi;
  }
  v->xs2 = asind(v->xs2);
  v->xs1 = asind(v->xs1);
  // xs1 and xs2 always in >= 0 < 90
  // house borders on prime vertical are, measured from EP downwards
  // h1 = 0, h4 = 90, h7 = 180, h10 = 270
  // h2 = xs2, h3 = xs1, h12 = 360 - xs2, h11 = 360 - xs1
  // h5 = h11 - 180, h6 = h12 - 180, h8 = h2 + 180, h9 = h3 + 180
  v->hcusp[1] = 0;
  v->hcusp[2] = v->xs2;
  v->hcusp[3] = v->xs1;
  v->hcusp[4] = 90;
  v->hcusp[5] = 180 - v->xs1;
  v->hcusp[6] = 180 - v->xs2;
  v->hcusp[7] = 180;
  v->hcusp[8] = 180 + v->xs2;
  v->hcusp[9] = 180 + v->xs1;
  v->hcusp[10] = 270;
  v->hcusp[11] = 360 - v->xs1;
  v->hcusp[12] = 360 - v->xs2;
  v->xeq[0] = swe_degnorm(v->mdd - 90);
  swe_cotrans(v->xeq, v->xp, -v->geolat);
  v->a = v->xp[0];
  if (swe_difdeg2n(v->hcusp[6], v->hcusp[1]) > 0) {
	v->d = swe_degnorm(v->a - v->hcusp[1]);
	for (v->i = 1; v->i <= 12; v->i++) {
	  v->j = v->i + 1;
	  if (v->j > 12) 
	    v->c2 = 360;
	  else 
	    v->c2 = swe_degnorm(v->hcusp[v->j] - v->hcusp[1]);
	  if (v->d < v->c2) break;
	}
	v->c1 = swe_degnorm(v->hcusp[v->i] - v->hcusp[1]);
  } else {  // houses retrograde
	v->d = swe_degnorm(v->hcusp[1] - v->a);
	for (v->i = 1; v->i <= 12; v->i++) {
	  v->j = v->i + 1;
	  if (v->j > 12) 
	    v->c2 = 360;
	  else 
	    v->c2 = swe_degnorm(v->hcusp[1] - v->hcusp[v->j]);
	  if (v->d < v->c2) break;
	}
	v->c1 = swe_degnorm(v->hcusp[1] - v->hcusp[v->i]);
  }
  v->hsize = v->c2 - v->c1;
  if (v->hsize == 0) {
	v->hpos = v->i;
  } else {
	v->hpos = v->i + (v->d - v->c1) / v->hsize;
  }
  return;
}

/* house position for the house system(s) 'U', part of swe_house_pos() */
static void hpos_U(struct hpos_vars *v)
{
/* Krusinski-Pisa-Goelzer */
  if (fabs(v->geolat) < VERY_SMALL) {	/* code below does not like geolat 0 */
    v->geolat = (v->geolat >= 0) ? VERY_SMALL : -VERY_SMALL;
  }
  /* Purpose: find point where planet's house circle (meridian)
   *   cuts house plane, giving exact planet's house position.
   * Input data: ramc, geolat, asc.
   */
  v->asc = Asc1(swe_degnorm(v->armc + 90), v->geolat, v->sine, v->cose);
  /* while MC is always south, 
   * Asc must always be in eastern hemisphere */
  v->asc = fix_asc_polar(v->asc, v->armc, v->eps, v->geolat);
  /*
   * Descr: find the house plane 'asc-zenith' - where it intersects 
   * with equator and at what angle, and then simple find arc 
   * from asc on that plane to planet's meridian intersection 
   * with this plane.
   */
  /* I. find plane of 'asc-zenith' great circle relative to equator: 
   *   solve spherical triangle 'EP-asc-intersection of house circle with equator' */
  /* Ia. Find intersection of house plane with equator: */
  v->x[0] = v->asc; v->x[1] = 0.0; v->x[2] = 1.0;          /* 1. Start with ascendent on ecliptic     */
  swe_cotrans(v->x, v->x, -v->eps);                     /* 2. Transform asc into equatorial coords */
  v->raep = swe_degnorm(v->armc + 90);               /* 3. RA of east point                     */
  v->x[0] = swe_degnorm(v->raep - v->x[0]);             /* 4. Rotation - found arc raas-raep      */
  swe_cotrans(v->x, v->x, -(90-v->geolat));             /* 5. Transform into horizontal coords - arc EP-asc on horizon */
  v->tanx = tand(v->x[0]);
  if (v->geolat == 0) {
    v->xtemp = (v->tanx >= 0) ? 90 : -90;
  } else {
	v->xtemp = atand(v->tanx/cosd((90-v->geolat))); /* 6. Rotation from horizon on circle perpendicular to equator */
  }
  if (v->x[0] > 90 && v->x[0] <= 270)
	v->xtemp = swe_degnorm(v->xtemp + 180);
  v->x[0] = swe_degnorm(v->xtemp);        
  v->raaz = swe_degnorm(v->raep - v->x[0]); /* result: RA of intersection 'asc-zenith' great circle with equator */
  /* Ib. Find obliquity to equator of 'asc-zenith' house plane: */
  v->x[0] = v->raaz; v->x[1] = 0.0; 
  v->x[0] = swe_degnorm(v->raep - v->x[0]);  /* 1. Rotate start point relative to EP   */
  swe_cotrans(v->x, v->x, -(90-v->geolat));  /* 2. Transform into horizontal coords    */
  v->x[1] = v->x[1] + 90;                 /* 3. Add 90 deg do decl - so get the point on house plane most distant from equ. */
  swe_cotrans(v->x, v->x, 90-v->geolat);     /* 4. Rotate back to equator              */
  v->oblaz = v->x[1];                     /* 5. Obliquity of house plane to equator */
  /* II. Next find asc and planet position on house plane, 
   *     so to find relative distance of planet from 
   *     coords beginning. */
  /* IIa. Asc on house plane relative to intersection 
   *      of equator with 'asc-zenith' plane. */
  v->xasc[0] = v->asc; v->xasc[1] = 0.0; v->xasc[2] = 1.0;
  swe_cotrans(v->xasc, v->xasc, -v->eps);
  v->xasc[0] = swe_degnorm(v->xasc[0] - v->raaz);
  v->xtemp = atand(tand(v->xasc[0])/cosd(v->oblaz));
  if (v->xasc[0] > 90 && v->xasc[0] <= 270)
      v->xtemp = swe_degnorm(v->xtemp + 180);
  v->xasc[0] = swe_degnorm(v->xtemp);
  /* IIb. Planet on house plane relative to intersection 
   *      of equator with 'asc-zenith' plane */
  v->xp[0] = swe_degnorm(v->xeq[0] - v->raaz);        /* Rotate on equator  */
  v->xtemp = atand(tand(v->xp[0])/cosd(v->oblaz));    /* Find arc on house plane from equator */
  if (v->xp[0] > 90 && v->xp[0] <= 270)
	v->xtemp = swe_degnorm(v->xtemp + 180);
  v->xp[0] = swe_degnorm(v->xtemp);
  v->xp[0] = swe_degnorm(v->xp[0]-v->xasc[0]); /* find arc between asc and planet, and get planet house position  */
  /* IIc. Distance from planet to house plane on declination circle: */
  v->x[0] = v->xeq[0];
  v->x[1] = v->xeq[1];
  swe_cotrans(v->x, v->x, v->oblaz);
  v->xp[1] = v->xeq[1] - v->x[1]; /* How many degrees is the point on declination circle from house circle */
  /* to make sure that a call with a house cusp position returns
   * a value within the house, 0.001" is added */
  v->xp[0] = swe_degnorm(v->xp[0] + MILLIARCSEC);
  v->hpos = v->xp[0] / 30.0 + 1;
  return;
}

/* house position for the house system(s) 'H', part of swe_house_pos() */
static void hpos_H(struct hpos_vars *v)
{
// horizon / azimuth
  v->xeq[0] = swe_degnorm(v->mdd - 90);
  swe_cotrans(v->xeq, v->xp, 90 - v->geolat);
  /* to make sure that a call with a house cusp position returns
   * a value within the house, 0.001" is added */
  v->xp[0] = swe_degnorm(v->xp[0] + MILLIARCSEC);
  v->hpos = v->xp[0] / 30.0 + 1;
  return;
}

/* house position for the house system(s) 'R', part of swe_house_pos() */
static void hpos_R(struct hpos_vars *v)
{
// Regiomontanus
  if (fabs(v->mdd) < VERY_SMALL)
	v->xp[0] = 270;
  else if (180 - fabs(v->mdd) < VERY_SMALL)
    v->xp[0] = 90; 
  else {
    if (90 - fabs(v->geolat) < VERY_SMALL) {
      if (v->geolat > 0)
	    v->geolat = 90 - VERY_SMALL;
      else
	    v->geolat = -90 + VERY_SMALL;
    }
    if (90 - fabs(v->de) < VERY_SMALL) {
      if (v->de > 0)
        v->de = 90 - VERY_SMALL;
      else
	    v->de = -90 + VERY_SMALL;
    }
    v->a = tand(v->geolat) * tand(v->de) + cosd(v->mdd);
    v->xp[0] = swe_degnorm(atand(-v->a / sind(v->mdd)));
    if (v->mdd < 0)
      v->xp[0] += 180;
    v->xp[0] = swe_degnorm(v->xp[0]);
	/* to make sure that a call with a house cusp position returns
	 * a value within the house, 0.001" is added */
    v->xp[0] = swe_degnorm(v->xp[0] + MILLIARCSEC);
  }  
  v->hpos = v->xp[0] / 30.0 + 1;
  return;
/* with Sunshine and APC houses, the method is the same,
 * except that Sunshine users dsun = (declination of Sun),
 * whereas APC uses dsun = (declination of ascendant). 
 * The Sunshine method has more problems within the polar
 * circles, if the Sun is circumpolar. The ascendant is never
 * circumpolar except if it coincides with the MC or the IC.
 */
}

/* house position for the house system(s) 'I', 'i', 'Y', part of swe_house_pos() */
static void hpos_I(struct hpos_vars *v)
{
// sunshine houses (Makransky)
// APC houses (Knegt)
  if (v->geolat > 90 - MILLIARCSEC)
    v->geolat = 90 - MILLIARCSEC;
  if (v->geolat < -90 + MILLIARCSEC)
    v->geolat = -90 + MILLIARCSEC;
//fprintf(stdout, "in=%f, mdd=%f\n", xpin[0], mdd);
  if (90 - fabs(v->de) < VERY_SMALL) {
	if (v->de > 0)
	  v->de = 90 - VERY_SMALL;
	else
	  v->de = -90 + VERY_SMALL;
  }
  v->a = tand(v->geolat) * tand(v->de) + cosd(v->mdd);
  v->xp[0] = swe_degnorm(atand(-v->a / sind(v->mdd)));
  if (v->mdd < 0)
	v->xp[0] += 180;
  v->xp[0] = swe_degnorm(v->xp[0]); // house position with hsys = 'R'
  /* is object above horizon? */
  v->sinad = tand(v->de) * tand(v->geolat);
  v->a = v->sinad + cosd(v->mdd);
  if (v->a >= 0)    
	v->is_above_hor = TRUE;
  /* height of armc above horizon */
  v->harmc = 90 - v->geolat;    
  if (v->geolat < 0)
	v->harmc = 90 + v->geolat;
  /* meridian distance of crossing of house position line with equator */
  v->darmc = swe_degnorm(v->xp[0] - 270);
  if (v->darmc > 180) {
	v->is_western_half = TRUE;
	v->darmc = (360 - v->darmc);
  }
  /* semi-diurnal arc of sun */
  v->sinad = tand(v->dsun) * tand(v->geolat);
  if (v->sinad >= 1) 
	v->ad = 90;
	//ad = 90 - VERY_SMALL;
  else if (v->sinad <= -1)
	v->ad = -90;
	//ad = -(90 - VERY_SMALL);
  else 
	v->ad = asind(v->sinad);
  v->sad = 90 + v->ad;
  v->san = 90 - v->ad;
  //fprintf(stdout, "in=%f, above=%d, sad=%f, san=%f, sinad=%f\n", xpin[0], (int) is_above_hor, sad, san, sinad);
  /* circumpolar sun has diurnal arc = 0 and object is above the horizon:
   * house position = 10 (270°) */
  if (v->sad == 0 && v->is_above_hor) {
	v->xp[0] = 270;
  /* circumpolar sun has nocturnal arc = 0 and object is below the horizon:
   * house position = 4 (90°) */
  } else if (v->san == 0 && !v->is_above_hor) {
	v->xp[0] = 90;
  /* otherwise we can calculate the house position */
  } else {
	v->sa = v->sad;
	if (!v->is_above_hor) {
	  v->dsun = -v->dsun;
	  v->sa = v->san;
	  v->darmc = 180 - v->darmc;
	  v->is_western_half = !v->is_western_half;
	}
	/* length of position line between south point and equator */
	v->a = acosd(cosd(v->harmc) * cosd(v->darmc));
	if (v->a < VERY_SMALL) 
	  v->a = VERY_SMALL;
	/* sine of angle between position line and equator */
	v->sinpsi = sind(v->harmc) / sind(v->a);
	if (v->sinpsi > 1) v->sinpsi = 1;
	if (v->sinpsi < -1) v->sinpsi = -1;
	/* meridian distance of crossing of house position line with solar diurnal arc */
	v->y = sind(v->dsun) / v->sinpsi;
	if (v->y > 1)
	  v->y = 90 - VERY_SMALL;
	else if (v->y < -1)
	  v->y = - (90 - VERY_SMALL);
	else
	  v->y = asind(v->y);
	v->d = acosd(cosd(v->y) / cosd(v->dsun));
	if (v->dsun < 0) v->d = -v->d;
	if (v->geolat < 0) v->d = -v->d;
	v->darmc += v->d;
	if (v->is_western_half) 
	  v->xp[0] = 270 - (v->darmc / v->sa) * 90;
	else
	  v->xp[0] = 270 + (v->darmc / v->sa) * 90;
	if (!v->is_above_hor)
	  v->xp[0] = swe_degnorm(v->xp[0] + 180);
  }
  /* to make sure that a call with a house cusp position returns
   * a value within the house, 0.001" is added */
  v->xp[0] = swe_degnorm(v->xp[0] + MILLIARCSEC);
  v->hpos = v->xp[0] / 30.0 + 1;
  return;
}

/* house position for the house system(s) 'T', part of swe_house_pos() */
static void hpos_T(struct hpos_vars *v)
{
// Polich-Page ("topocentric")
  v->fh = v->geolat;
  if (v->fh > 89.999)
	v->fh = 89.999;
  if (v->fh < -89.999)
	v->fh = -89.999;
  v->mdd = swe_degnorm(v->mdd);
  if (v->de > 90 - VERY_SMALL)
	v->de = 90 - VERY_SMALL;
  if (v->de < -90 + VERY_SMALL)
	v->de = -90 + VERY_SMALL;
  v->sinad = tand(v->de) * tand(v->fh);
  if (v->sinad > 1.0) v->sinad = 1.0;
  if (v->sinad < -1.0) v->sinad = -1.0;
  v->a = v->sinad + cosd(v->mdd);
  if (v->a >= 0)
    v->is_above_hor = TRUE;
  /* mirror everything below the horizon to the opposite point
   * above the horizon */
  if (!v->is_above_hor) {
	v->ra = swe_degnorm(v->ra + 180);
	v->de = -v->de;
	v->mdd = swe_degnorm(v->mdd + 180);
  }
  /* mirror everything on western hemisphere to eastern hemisphere */  
  if (v->mdd > 180) {
	v->ra = swe_degnorm(v->armc - v->mdd);
  }
  /* binary search for "topocentric" position line of body */
  v->tanfi = tand(v->fh);
  v->ra0 = swe_degnorm(v->armc + 90);
  v->xp[1] = 1;
  v->xeq[1] = v->de;
  v->fac = 2;
  v->nloop = 0;
  while (fabs(v->xp[1]) > 0.000001 && v->nloop < 1000) {
	if (v->xp[1] > 0) {
	  v->fh = atand(tand(v->fh) - v->tanfi / v->fac);
	  v->ra0 -= 90 / v->fac;
	} else {
	  v->fh = atand(tand(v->fh) + v->tanfi / v->fac);
	  v->ra0 += 90 / v->fac;
	}
	v->xeq[0] = swe_degnorm(v->ra - v->ra0);
    swe_cotrans(v->xeq, v->xp, 90 - v->fh);
	v->fac *= 2;
	v->nloop++;
  }
  v->hpos = swe_degnorm(v->ra0 - v->armc);
  /* mirror back to west */
  if (v->mdd > 180)
	    v->hpos = swe_degnorm(-v->hpos);
  /* mirror back to below horizon */
  if (!v->is_above_hor)
	v->hpos = swe_degnorm(v->hpos + 180);
  v->hpos = swe_degnorm(v->hpos - 90) / 30 + 1;
  return;
}

/* house position for the house system(s) 'P', 'G', part of swe_house_pos() */
static void hpos_P(struct hpos_vars *v)
{
// Placidus
// Gauquelin
   /* circumpolar region */
  if (90 - fabs(v->de) <= fabs(v->geolat)) {
    if (v->de * v->geolat < 0)  
      v->xp[0] = swe_degnorm(90 + v->mdn / 2);
    else
      v->xp[0] = swe_degnorm(270 + v->mdd / 2);
	if (v->serr != NULL)
      strcpy(v->serr, "Otto Ludwig procedure within circumpolar regions.");
  } else {
    v->sinad = tand(v->de) * tand(v->geolat);
    v->ad = asind(v->sinad);
    v->a = v->sinad + cosd(v->mdd);
    if (v->a >= 0)
      v->is_above_hor = TRUE;
    v->sad = 90 + v->ad;
    v->san = 90 - v->ad;
    if (v->is_above_hor)
      v->xp[0] =  (v->mdd / v->sad + 3) * 90;
    else
      v->xp[0] = (v->mdn / v->san + 1) * 90;
	/* to make sure that a call with a house cusp position returns
	 * a value within the house, 0.001" is added */
    v->xp[0] = swe_degnorm(v->xp[0] + MILLIARCSEC);
  }
  if (v->hsys == 'G') {
    v->xp[0] = 360 - v->xp[0]; /* Gauquelin sectors are in clockwise direction */
    v->hpos = v->xp[0] / 10.0 + 1;
  } else {
    v->hpos = v->xp[0] / 30.0 + 1;
  }
return;
}

/* house position for the house system(s) other systems (default), part of swe_house_pos() */
static void hpos_default(struct hpos_vars *v)
{
v->hpos = 0;
if (swe_ctx_houses_armc_ex2(v->swed, v->armc, v->geolat, v->eps, v->hsys, v->hcusp, v->ascmc, NULL, NULL, v->serr) == ERR) {
  if (v->serr != NULL)
	sprintf(v->serr, "swe_house_pos(): failed for system %c", v->hsys);
  return;
}
if (swe_difdeg2n(v->hcusp[6], v->hcusp[1]) > 0) {
  v->d = swe_degnorm(v->xpin[0] - v->hcusp[1]);
  for (v->i = 1; v->i <= 12; v->i++) {
	v->j = v->i + 1;
	if (v->j > 12) 
	  v->c2 = 360;
	else 
	  v->c2 = swe_degnorm(v->hcusp[v->j] - v->hcusp[1]);
	if (v->d < v->c2) break;
  }
  v->c1 = swe_degnorm(v->hcusp[v->i] - v->hcusp[1]);
} else {  // houses retrograde
  v->d = swe_degnorm(v->hcusp[1] - v->xpin[0]);
  for (v->i = 1; v->i <= 12; v->i++) {
	v->j = v->i + 1;
	if (v->j > 12) 
	  v->c2 = 360;
	else 
	  v->c2 = swe_degnorm(v->hcusp[1] - v->hcusp[v->j]);
	if (v->d < v->c2) break;
  }
  v->c1 = swe_degnorm(v->hcusp[1] - v->hcusp[v->i]);
}
v->hsize = v->c2 - v->c1;
if (v->hsize == 0) {
  v->hpos = v->i;
} else {
  v->hpos = v->i + (v->d - v->c1) / v->hsize;
}
if (v->serr != NULL)
  sprintf(v->serr, "swe_house_pos(): using simplified algorithm for system %c\n", v->hsys);
return;
}

double CALL_CONV swe_ctx_house_pos(struct swe_data *swed, 
	double armc, double geolat, double eps, int hsys, double *xpin, char *serr)
{
  struct hpos_vars hv, *v = &hv;
  v->swed = swed; v->armc = armc; v->geolat = geolat; v->eps = eps;
  v->hsys = hsys; v->xpin = xpin; v->serr = serr;
  v->sine = sind(eps);
  v->cose = cosd(eps);
  v->dsun = 0;
  v->is_western_half = FALSE;
  v->hsys = toupper(v->hsys);
  if (1) {
    /* input is a house cusp: no calculation is required */
    v->ascmc[9] = 99;// dirty hack. Sunshine house system needs sun declination
		  // which we do not know. If it sees ascmc[9] == 99, it uses
		  // the one is saved from last call. can lead to bugs, but can 
		  // also solve many problems.
    if (swe_ctx_houses_armc_ex2(v->swed, v->armc, v->geolat, v->eps, v->hsys, v->hcusp, v->ascmc, NULL, NULL, v->serr) == ERR) {
      if (v->serr != NULL)
	sprintf(v->serr, "swe_house_pos(): failed for system %c", v->hsys);
    } else {
      v->hpos = 0;
      for (v->i = 1; v->i <= 12; v->i++) {
	if (fabs(swe_difdeg2n(v->xpin[0], v->hcusp[v->i])) < MILLIARCSEC && v->xpin[1] == 0) {
	  v->hpos = (double) v->i;
	}
      }
      for (v->i = 1; v->i <= 12; v->i += 3) {
	if (fabs(swe_difdeg2n(v->xpin[0], v->hcusp[v->i])) < MILLIARCSEC && v->xpin[1] == 0) {
	  v->xp[0] = (double) v->i;
	}
      }
      if (v->hpos > 0)
	return v->hpos;
      // for Sunshine houses: declination of Sun
      if (v->hsys == 'I')
	v->dsun = v->ascmc[9];  
      // for APC houses: declination of ascendant into dsun
      if (v->hsys == 'Y') {
	v->xeq[0] = v->ascmc[0];
	v->xeq[1] = 0;
	v->xeq[2] = 1;
	swe_cotrans(v->xeq, v->xeq, -v->eps);
	v->dsun = v->xeq[1]; 
      }
    }
  }
  v->is_above_hor = FALSE;
  v->is_invalid = FALSE;
  v->is_circumpolar = FALSE;
  if (v->serr != NULL)
    *v->serr = '\0';
  v->xeq[0] = v->xpin[0];
  v->xeq[1] = v->xpin[1];
  v->xeq[2] = 1;
  swe_cotrans(v->xeq, v->xeq, -v->eps);
  v->ra = v->xeq[0];
  v->de = v->xeq[1];
  v->mdd = swe_degnorm(v->ra - v->armc);
  v->mdn = swe_degnorm(v->mdd + 180);
  if (v->mdd >= 180)
    v->mdd -= 360;
  if (v->mdn >= 180)
    v->mdn -= 360;
  /* xp[0] will contain the house position, a value between 0 and 360 */
  switch(v->hsys) {
    case 'N':
      hpos_N(v);
      break;
    case 'A': case 'E': case 'D': case 'V': case 'W':
      hpos_A(v);
      break;
    case 'O': case 'B': case 'S':
      hpos_O(v);
      break;
    case 'X':
      hpos_X(v);
      break;
    case 'F':
      hpos_F(v);
      break;
    case 'M':
      hpos_M(v);
      break;
    case 'K':
      hpos_K(v);
      break;
    case 'C':
      hpos_C(v);
      break;
    case 'J':
      hpos_J(v);
      break;
    case 'U':
      hpos_U(v);
      break;
    case 'H':
      hpos_H(v);
      break;
    case 'R':
      hpos_R(v);
      break;
    case 'I': case 'i': case 'Y':
      hpos_I(v);
      break;
    case 'T':
      hpos_T(v);
      break;
    case 'P': case 'G':
      hpos_P(v);
      break;
    default:
      hpos_default(v);
      break;
  }
  return v->hpos;
}

double CALL_CONV swe_house_pos(
	double armc, double geolat, double eps, int hsys, double *xpin, char *serr)
{
  return swe_ctx_house_pos(&swed, armc, geolat, eps, hsys, xpin, serr);
}


static int sunshine_init(double lat, double dec, double xh[])
{
  double ad, nsa, dsa, arg;
  // ascensional difference: sin ad = tan dec tan lat
  // or near +- 90 if Sun circumpolar
  arg = tand(dec) * tand(lat);
  if (arg >= 1) {
    ad = 90 - VERY_SMALL;
  } else if (arg <= -1) {
    ad = -90 + VERY_SMALL;
  } else {         
    ad = asind(arg);
  } 
  nsa = 90 - ad;
  dsa = 90 + ad;
  xh[2] = -2 * nsa / 3;
  xh[3] = -1 * nsa / 3;
  xh[5] = 1 * nsa / 3;
  xh[6] = 2 * nsa / 3;
  xh[8] = -2 * dsa / 3;
  xh[9] = -1 * dsa / 3;
  xh[11] = 1 * dsa / 3;
  xh[12] = 2 * dsa / 3;
  if (fabs(arg) >= 1)
    return ERR;
  return OK;
}

/* The last stage of the Makransky sunshine solution: the cusp as a function of
 * w, the house circle's position measured from the meridian, with the pole
 * height held fixed. Factored out of sunshine_solution_makransky(), so that it
 * can also be evaluated at neighbouring w when the speeds are wanted. Against
 * the released code it has three fixes, each commented below: southern charts
 * at exactly w == 90 or 270, w == 180 exactly (w >= 180 instead of w > 180),
 * and the result normalised to 0 .. 360 (no cusp of exactly 360). */
static double makransky_cusp_from_w(double w, double pole, double ecl, int ih, double lat)
{
  double r = 0, cu, z = 0, sinecl = sind(ecl);
  if (w == 90 || w == 270) {
    /* Which meridian side w names depends on the hemisphere. Southern charts
     * have already had rah turned by 180, so the side this frame calls w == 90
     * is the one a northern chart calls w == 270. The general branch below gets
     * that right by way of its own 180 shift; these two had their own formulae
     * and no shift, so a southern chart landing exactly on 90 or 270 came back
     * on the wrong side of the meridian. */
    int at90 = (w == 90);
    if (lat < 0) at90 = !at90;
    r = atand(sinecl * tand(pole));
    if (at90) {
      if (ih <= 3 || ih >= 11) cu = 90 + r; else cu = 90 - r;
    } else {
      if (ih <= 3 || ih >= 11) cu = 270 - r; else cu = 270 + r;
    }
  } else {
    double m;
    m = atand(fabs(tand(pole) / cosd(w)));
    if (ih <= 3 || ih >= 11) {
      if (w > 90 && w < 270)
	z = m - ecl;
      else
	z = m + ecl;
    } else {
      if (w > 90 && w < 270)
	z = m + ecl;
      else
	z = m - ecl;
    }
    if (z == 90) {
      if (w < 180)
	cu = 90;
      else
	cu = 270;
    } else {
      // r is between 0 and 90
      r = atand(fabs(cosd(m) * tand(w) / cosd(z)));
      if (w < 90)
	cu = r;
      else if (w > 90 && w < 180)
	cu = 180 - r;
      else if (w >= 180 && w < 270)
	cu = 180 + r;
      else
	cu = 360 - r;
    }
    if (z > 90) {
      // i am not sure if I understood the remark 'value will fall away from cancer..
      // on page 146 correctly.
      if (w < 90)
	cu = 180 - r;
      else if (w > 90 && w < 180)
	cu = + r;
      else if (w >= 180 && w < 270)
	cu = 360 - r;
      else
	cu = 180 + r;
    }
    if (lat < 0)	// Makransky deals with southern latitude this way
      cu = swe_degnorm(cu + 180);
  }
  /* the z > 90 chain returns 360 - r, and r is 0 at w == 180, so without this
   * a northern chart can be handed a cusp of exactly 360 */
  return swe_degnorm(cu);
}

/* Derivative of makransky_cusp_from_w() with respect to w, in degrees per
 * degree. The cusp is a chain of atand() calls,
 *   m = atan|tan(pole)/cos(w)|,  z = m -+ ecl,
 *   r = atan|cos(m) tan(w)/cos(z)|,  cusp = -+r plus a multiple of 180,
 * and the quadrant of w and the side of z = 90 fix only the sign in front of
 * r, so one expression with a sign covers all of them.
 *
 * Two quantities in that chain must not be evaluated the way the position
 * code writes them. Near w = 90 and 270, m comes within a fraction of a
 * degree of 90, and cos(m) formed from m loses almost all of its digits:
 * m carries about 1e-14 degrees of absolute error, which is a relative error
 * of 1e-10 in 90 - m. The product cos(m) tan(w) is then a small number times
 * a large one. Both have exact closed forms. With
 *   S = sqrt(cos^2 w + tan^2 pole)
 * the definition of m gives cos(m) = |cos w| / S and sin(m) = |tan pole| / S
 * directly, so that
 *   cos(m) tan(w) = sgn(cos w) sin(w) / S,
 * with no cancellation and no 0 x infinity, and cos(z) follows from cos(m)
 * and sin(m) by the addition formula without forming m at all. A version
 * written in terms of m instead was tried first and was wrong by 3e-5 at
 * w within 2e-4 of 90; this one is right there and needs no step size, so
 * the differences and the one-sided handling near the bounds are both gone. */
static double makransky_slope_w(double w, double pole, double ecl, int ih, double lat)
{
  double cw = cosd(w), sw = sind(w), tp = tand(pole);
  double ce = cosd(ecl), se = sind(ecl);
  double S, cm, sm, cz, sz, dS, sdcz, den, sig, sgn;
  double sgncw, sgnsw, sgncz;
  /* lat enters makransky_cusp_from_w() only through the constant 180 degree
   * shift it applies at southern latitudes, which the derivative does not
   * see. The parameter is kept so that the two functions take the same
   * arguments and stay easy to compare. */
  (void) lat;
  S = sqrt(cw * cw + tp * tp);
  if (S == 0)		/* w on 90 or 270 and the pole on the equator */
    return 0;
  sgncw = (cw < 0) ? -1 : 1;
  sgnsw = (w > 180) ? -1 : 1;	/* not from sw; see the note at sgn below */
  cm = fabs(cw) / S;	/* cos(m) and sin(m) from the definition of m, */
  sm = fabs(tp) / S;	/* never from m itself */
  if (ih <= 3 || ih >= 11)
    sig = (w > 90 && w < 270) ? -1 : 1;
  else
    sig = (w > 90 && w < 270) ?  1 : -1;
  cz = cm * ce - sig * sm * se;		/* cos(z), sin(z), z = m + sig * ecl */
  sz = sm * ce + sig * cm * se;
  sgncz = (cz < 0) ? -1 : 1;
  dS   = -sgncw * cm * sw * DEGTORAD;
  sdcz = -sgncw * sw * DEGTORAD * sm * sz;	/* S times d(cos z)/dw */
  /* Writing D = S |cos z|, the slope is
   *   [ sgn(sin w) cos(w) D - |sin w| (dS |cos z| + sgn(cos z) S dcz) ]
   *     divided by  D^2 + sin^2 w,
   * which never needs S, cos(z) or sin(w) in a denominator of its own. Each
   * of those does reach zero at ordinary configurations, cos(z) whenever m
   * reaches 90 - ecl and S when the pole meets the equator with w on 90, and
   * the slope stays finite at all of them; guarding them separately reported
   * a moving cusp as standing still. Only the sum below can vanish, and only
   * where the cusp itself is undefined. */
  den = S * S * cz * cz + sw * sw;
  if (den < VERY_SMALL_DENOM)
    return 0;
  /* The quadrant of w and the side of z = 90 fix only the sign in front of r;
   * sgn * sgn(cos z) is the same either side of z = 90, so this is continuous
   * across it.
   *
   * Every bound here is <=, so that w landing exactly on 90, 180 or 270 takes
   * the branch below it rather than the one above. Those three values are
   * reachable and not rare: w is the house circle's position measured from the
   * meridian, and on the equator the ascensional difference vanishes, so the
   * diurnal and nocturnal arcs are exactly 90 degrees and the house circles sit
   * at exact multiples of 30. Every armc that is a multiple of 30 then lands
   * three of the twelve cusps on one of them. The slope is continuous through
   * all three: evaluated a millionth of a degree either side it agrees to the
   * digits printed, so the boundary value is simply the neighbouring one and
   * there is no limit to choose. With a strict < it came out negated instead.
   *
   * sgnsw is taken from the quadrant rather than from sw for the same reason.
   * sin(180 degrees) is not zero in double precision but about 1.2e-16, and
   * positive, so a test on its sign silently uses the convention for w below
   * 180 while sgn uses the one above, and the two disagree by a factor of -1
   * at exactly that point. Reading the sign off w instead settles it without
   * depending on which way a particular libm rounds sin near pi. Everywhere
   * else the two agree, sw being of the sign the quadrant implies. */
  if (cz >= 0)
    sgn = (w <= 90) ? 1 : (w <= 180) ? -1 : (w <= 270) ? 1 : -1;
  else
    sgn = (w <= 90) ? -1 : (w <= 180) ? 1 : (w <= 270) ? -1 : 1;
  return sgn * RADTODEG
       * (sgnsw * cw * DEGTORAD * S * fabs(cz)
          - fabs(sw) * (dS * fabs(cz) + sgncz * sdcz)) / den;
}


static int sunshine_solution_makransky(double ramc, double lat, double ecl, struct houses *hsp)
{
  double xh[13];
  double md;
  double zd;	// zenith distance of house circle, along prime vertical
  double pole, q, w, a, b, c, f, cu, rah;
  double sinlat, coslat, tanlat, tandec;
  double dec = hsp->sundec;
  sinlat = sind(lat);
  coslat = cosd(lat);
  tanlat = tand(lat);
  tandec = tand(dec);
  int ih;
  // if (90 - fabs(lat) <= ecl) {
  //   strcpy(hsp->serr, "Sunshine in polar circle not allowed");
  //   return ERR;
  // }
  if (sunshine_init(lat, dec, xh) == ERR)
    return ERR;
  for (ih = 1; ih <= 12; ih++) {
    if ((ih - 1) % 3 == 0) continue;	// skip 1,4,7,10
    md = fabs(xh[ih]);
    if (ih <= 6)
      rah = swe_degnorm(ramc + 180 + xh[ih]);
    else
      rah = swe_degnorm(ramc + xh[ih]);
    if (lat < 0) {	// Makransky deals with southern latitude this way
      rah = swe_degnorm(180 + rah);
    }
    // HP is the house point on the semidiurnal arc
    // CP = intersection house meridian with prime vertical
    // MP = intersection house meridian with equator
    // XP = intersection house circle with prime meridian
    if (md == 90) {
      // CP = east point (or west point),
      // HP is on meridian east point - north pole
      // use triangle CP - HP - XP with long side dec
      // and angle 90 - lat. 
      // use tan b = cos alph tan c = sin lat tan dec
      zd = 90.0 - atand(sinlat * tandec);
    } else {
      if (md < 90) {
	// triangle 1) CP, Zenith, north pole: side 90-lat, angle md at
	// north pole.
	// tan a = cos lat * tan md
	// a is distance of CP from zenith on prime vertical
	a = atand(coslat * tand(md));
      } else {
	// triangle 1) MP - east point - CP : side b = 90-md, angle lat
	// at east point
	// tan c = tan md / cos lat
	// a is distance of CP from zenith on prime vertical
	a = atand(tand(md - 90) / coslat);	// lat = 90 not allowed
      }
      // triangle 2) CP, MP, east point: side 90 - md, angle lat
      // tan b = tan lat * cos md
      // b is distance of CP from equator
      b = atand(tanlat * cosd(md));
      // c is distance of HP house point from CP, along its meridian.
      if (ih <= 6)
	c = b + dec;
      else
	c = b - dec;
      // triangle 3) HP - CP - XP, side c, angle from triangle 1)
      // tan f = sin lat * sin md * tan c;
      // f is the distance from CP to XP
      f = atand(sinlat * sind(md) * tand(c));
      // a + f give zd, the zenith distance
      // of house circle measured on prime vertical.
      zd = a + f;
    }
    pole = asind(sind(zd) * sinlat);
    q = asind(tandec * tand(pole));
    if (ih <= 3 || ih >= 11)
      w = swe_degnorm(rah - q);
    else
      w = swe_degnorm(rah + q);
    cu = makransky_cusp_from_w(w, pole, ecl, ih, lat);
    hsp->cusp[ih] = cu;
    /* Of everything above, only rah and therefore w depend on ramc, and they
     * follow it one for one: xh[], md, zd, pole and q are set by the latitude
     * and the Sun's declination alone. So the cusp is a function of w only,
     * d(cusp)/d(ramc) = d(cusp)/dw, and makransky_slope_w() gives that in
     * closed form. The Sun's declination is held fixed; see case 'I'. */
    if (hsp->do_hspeed)
      hsp->cusp_speed[ih] = makransky_slope_w(w, pole, ecl, ih, lat) * ARMCS;
  } 
  return OK;
}

static int sunshine_solution_treindl(double ramc, double lat, double ecl, struct houses *hsp)
{
  double xh[13];
  double mcdec, sinlat, coslat, cosdec, tandec, sinecl, cosecl;
  double xhs, pole, a, cosa, alph, alpha2, c, cosc, b, sinzd, zd, rax, hc;
  int ih, retval = OK;
  AS_BOOL mc_under_horizon;
  double dec = hsp->sundec;
  // if (90 - fabs(lat) <= ecl) {
  //   strcpy(hsp->serr, "Sunshine in polar circle not allowed");
  //   return ERR;
  // }
  sinlat = sind(lat);
  coslat = cosd(lat);
  cosdec = cosd(dec);
  tandec = tand(dec);
  sinecl = sind(ecl);
  cosecl = cosd(ecl);
  sunshine_init(lat, dec, xh); 
  // find out if MC under horizon
  mcdec = atand(sind(ramc) * tand(ecl));
  mc_under_horizon = fabs(lat - mcdec) > 90;
  if (mc_under_horizon && SUNSHINE_KEEP_MC_SOUTH) {
    // we have switched ac/mc, invert offsets on diurnal arcs
    for (ih = 2; ih <= 12; ih++) {
      xh[ih] = -xh[ih];
    }
  }
  //if (sunshine_init(lat, dec, xh) == ERR)
  //  return ERR;
  // HP is the house point on the semidiurnal arc
  // CP = intersection house meridian with prime vertical
  // MP = intersection house meridian with equator
  // XP = intersection house circle with prime vertical
  // EP = intersection house circle with equator
  // MP0 = intersection semiarc with meridian
  for (ih = 1; ih <= 12; ih++) {
    if ((ih - 1) % 3 == 0) continue;	// skip 1,4,7,10
    xhs = 2 * asind(cosdec * sind(xh[ih] / 2));	// x'  great-circle length of x
    // compute triangle north pole - mp0 -hp
    // we have two sides 90 - dec, base xhs, ange at pole x
    // derive from cosine rule
    cosa = tandec * tand(xhs / 2); 
    alph = acosd(cosa);
    // compute triangle south point - mp0 - hp
    // we have: side x', side b = 90 - lat + dec, angle alpha2 between the sides.
    // we want: angle zd at south point.
    // we compute first the other side with Seitencosinus-Satz
    // cos c = cos x' cos b + sin x' sin b cos alpha2
    // for nocturnal side: use alpha, side b = 90 - lat - dec;
    // zd will be angle at north point.
    if (ih > 7) {
      // complementary angle
      alpha2 = 180 - alph;
      b = 90 - lat + dec;
    } else {	// nocturnal side
      alpha2 = alph;
      b = 90 - lat - dec;
    }
    // b can be zero, xhs can 90, c can get small.
    cosc = cosd(xhs) * cosd(b) + sind(xhs) * sind(b) * cosd(alpha2);
    c = acosd(cosc);
    // now Sinussatz
    if (c < 1e-6) {
      sprintf(hsp->serr, "Sunshine house %d c=%le very small", ih, c);
      retval = ERR;
    }
    sinzd = sind(xhs) * sind(alpha2) / sind(c);
    zd = asind(sinzd);
    // compute intersection house circle with equator, point rax 
    // day side triangle south point - meridian point - EP
    // night side: triangle north point
    // sides: 90 - lat, angle zd
    rax = atand(coslat * tand(zd));
    // compute pole height (distance of house circle pole from equator
    // with triangle at west point
    pole = asind(sinzd * sinlat);
    if (ih <= 6) {
      pole = -pole;
      a = swe_degnorm(rax + ramc + 180);
    } else {
      a = swe_degnorm(ramc + rax);
    }
    // with pole and a = rectascension of equator intersection, we use Asc1()
    // like with many other house systems, to intersect house circle with eclitpic
    hc = Asc1(a, pole, sinecl, cosecl);
    hsp->cusp[ih] = hc;
    /* pole and rax depend on the latitude and the solar declination only, so
     * as armc advances, a advances with it at the same rate and the pole
     * height stays put. AscDash() is therefore the exact derivative.
     * The declination is held fixed here, which is the same convention the
     * interpolation this replaces already used: it passed the centre value of
     * sundec to both of its offset samples. */
    if (hsp->do_hspeed)
      hsp->cusp_speed[ih] = AscDash(a, pole, sinecl, cosecl);
  }
  if (mc_under_horizon && ! SUNSHINE_KEEP_MC_SOUTH) {
    for (ih = 2; ih <= 12; ih++) {
      if ((ih - 1) % 3 == 0) continue;	// skip 1,4,7,10
      hsp->cusp[ih] = swe_degnorm(hsp->cusp[ih] + 180);
    }
  }
  return retval;
}
