/* SWISSEPH

   Ephemeris computations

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
#include <ctype.h>
#ifdef _WIN32
#  include <tchar.h>
#  include <windows.h>
#endif
#include "swejpl.h"
#include "swephexp.h"
#include "sweph.h"
#include "swephlib.h"

/* value of SEFLG_MOSEPH in SE 1 and 2; the Moshier ephemeris was removed in
 * SE3, where SEFLG_MOSEPH is SEFLG_SWIEPH. Programs and language bindings
 * that still pass the value 4 get the Swiss Ephemeris, and the bit is not
 * returned (see swe_calc(), swi_plaus_iflag()). */
#define SEFLG_MOSEPH_SE2	4
#define SEFLG_COORDSYS  (SEFLG_EQUATORIAL | SEFLG_XYZ | SEFLG_RADIANS)

/****************
 * global stuff *
 ****************/
TLS struct swe_data swed = {FALSE,	/* ephe_path_is_set = FALSE */
                            FALSE,	/* jpl_file_is_open = FALSE */
                            NULL,	/* fixfp, fixed stars file pointer */
			    "",		/* ephepath, ephemeris path */
			    "",		/* jplfnam, JPL file name, default */
			    0,		/* jpldenum */
			    0,          /* last_epheflag */
			    FALSE,	/* geopos_is_set, for topocentric */
			    FALSE,	/* ayana_is_set, ayanamsa is set */
			    FALSE,	/* is_old_starfile, fixstars.cat is used (default is sefstars.txt) */
			    0.0, 0.0, 0.0, 0.0, /* eop_tjd_... */
			    0,          /* eop_dpsi_loaded */
			    0.0, 	/* tid_acc */
			    FALSE,	/* is_tid_acc_manual */
			    FALSE,	/* init_dt_done */
			    FALSE,	/* swed_is_initialised */
			    FALSE,	/* delta_t_userdef_is_set */
			    0.0,	/* delta_t_userdef */
			    0.0,	/* ast_G */
			    0.0,	/* ast_H */
			    0.0,	/* ast_diam */
			    "",		/* astelem[] */
			    0, 		/* i_saved_planet_name */
			    "",		/* saved_planet_name[] */
			    NULL,	/* dpsi */
			    NULL,	/* deps */
			    0,		/* timeout */
			    {0,0,0,0,0,0,0,0,}, /* astro_models */
			    .lapse_rate = SE_LAPSE_RATE, /* lapse rate for refraction */
			    .saved_sundec = 99, /* Sun declination for Sunshine houses, 99 = none */
			    .ecl_hor_save = -1, /* swi_check_ecliptic() */
			    .nut_hor_save = -1, /* swi_check_nutation() */
			    };

/*************
 * constants *
 *************/

static const int pnoint2jpl[]   = PNOINT2JPL;

static const int pnoext2int[] = {SEI_SUN, SEI_MOON, SEI_MERCURY, SEI_VENUS, SEI_MARS, SEI_JUPITER, SEI_SATURN, SEI_URANUS, SEI_NEPTUNE, SEI_PLUTO, 0, 0, 0, 0, SEI_EARTH, SEI_CHIRON, SEI_PHOLUS, SEI_CERES, SEI_PALLAS, SEI_JUNO, SEI_VESTA, };

static int main_planet(struct swe_data *swed, double tjd, int ipli, int iplmoon, int32 epheflag, int32 iflag,
		       char *serr);
static int swemoon(struct swe_data *swed, double tjd, int32 iflag, AS_BOOL do_save, double *xp, char *serr);
static int jplplan(struct swe_data *swed, double tjd, int ipli, int32 iflag, AS_BOOL do_save,
		   double *xp, double *xpe, double *xps, char *serr);
extern int swi_plan_for_osc_elem(struct swe_data *swed, int32 iflag, double tjd, double *xx);
static void swi_close_keep_topo_etc(struct swe_data *swed); 
static void nut_matrix(struct nut *nu, struct epsilon *oec); 
static int lunar_osc_elem(struct swe_data *swed, double tjd, int ipl, int32 iflag, char *serr);
static int intp_apsides(struct swe_data *swed, double tjd, int ipl, int32 iflag, char *serr); 
static void denormalize_positions(double *x0, double *x1, double *x2);
static void calc_speed(double *x0, double *x1, double *x2, double dt);

static int open_jpl_file(struct swe_data *swed, double *ss, char *fname, char *fpath, char *serr);

char *CALL_CONV swe_version(char *s)
{
  strcpy(s, SE_VERSION);
  return s;
}

int32 CALL_CONV swe_ctx_get_denum(struct swe_data *swed)
{
  return swi_get_denum(swed, SEI_SUN, 0);
}

int32 CALL_CONV swe_get_denum(void)
{
  return swe_ctx_get_denum(&swed);
}


#ifndef NO_SWE_GLP	// -DNO_SWE_GLP to suppress this function
#  ifndef _WIN32
#    ifdef __GNUC__
// The following define is actually forbidden. 
// It would be better to compile with -D_GNU_SOURCE.
#      ifndef __USE_GNU
#        define __USE_GNU
#      endif
#      include <dlfcn.h>		// must be linked with -ldl
#    endif
#    include <stdlib.h>             // realpath(), free()
#  endif // !_WIN32
// Returns the path of the library (of the executable, if statically
// linked), with symbolic links resolved. s must hold AS_MAXCH bytes.
char *CALL_CONV swe_get_library_path(char *s)
{
  *s = '\0';
#  ifdef _WIN32
  // the module that contains this function: the DLL, or the executable
  // if the library is linked statically
  HMODULE hm = NULL;
  DWORD n = 0;
  if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                         (LPCSTR) (void *) swe_get_library_path, &hm))
    n = GetModuleFileNameA(hm, s, (DWORD) AS_MAXCH);
  if (n >= AS_MAXCH) n = AS_MAXCH - 1;  // truncated
  s[n] = '\0';
#  else
  const char *name = "/proc/self/exe";
  char *rp;
#    ifdef __GNUC__
  Dl_info dli;
  if (dladdr((void *) swe_version, &dli) != 0 && dli.dli_fname != NULL)
    name = dli.dli_fname;
#    endif
  rp = realpath(name, NULL);            // resolves all symlinks, malloc'd
  strncpy(s, rp != NULL ? rp : name, AS_MAXCH - 1);
  s[AS_MAXCH - 1] = '\0';
  free(rp);
#  endif
  return s;
}
#else	// NO_SWE_GLP
// we need this function because swetest requires it
char *CALL_CONV swe_get_library_path(char *s)
{
  *s = '\0';
  return s;
}
#endif	// NO_SWE_GLP
	
/* The routine called by the user.
 * It checks whether a position for the same planet, the same t, and the
 * same flag bits has already been computed. 
 * If yes, this position is returned. Otherwise it is computed.
 * -> If the SEFLG_SPEED flag has been specified, the speed will be returned
 * at offset 3 of position array x[]. Its precision is probably better 
 * than 0.002"/day.
 * -> If the SEFLG_SPEED3 flag has been specified, the speed will be computed
 * from three positions. This speed is less accurate than SEFLG_SPEED,
 * i.e. better than 0.1"/day. And it is much slower. It is used for 
 * program tests only.
 * -> If no speed flag has been specified, no speed will be returned.
 */
/* date of the current swe_calc() call. sweph() chooses the ephemeris file
 * by this date also for the other positions computed in the same call,
 * e.g. the light-time corrected ones, which are computed for slightly
 * earlier dates. Otherwise, near the start of a file, a true position and
 * its light-time corrected position could come from two different files;
 * for the Moon this gave errors of up to 13 mas (2026-11-22). */
/* (swed.tjd_calc, swed.have_tjd_calc) */
/* SE_SIDBIT_PREC_ORIG replaces the precession and nutation models; the next
 * swe_set_sid_mode() without this bit restores the previous ones (until
 * 27-nov-2026 they remained in force for all later calculations) */
/* (swed.prec_orig_active, swed.prec_orig_saved[]) */
static int32 swecalc_1(struct swe_data *swed, double tjd, int ipl, int32 iflag, double *xx, char *serr, int32 is_first_init);

int32 CALL_CONV swe_ctx_calc(struct swe_data *swed, double tjd, int ipl, int32 iflag, 
	double *xx, char *serr) 
{
  int32 retc;
  double tjd_calc_sv;
  AS_BOOL have_tjd_calc_sv;
  /* first, so that the first initialisation does not wipe swed.tjd_calc */
  int32 is_first_init = swi_init_swed_if_start(swed);
  tjd_calc_sv = swed->tjd_calc;
  have_tjd_calc_sv = swed->have_tjd_calc;
  /* the old Moshier flag (value 4 in SE2) means the Swiss Ephemeris */
  if (iflag & SEFLG_MOSEPH_SE2) {
    iflag &= ~SEFLG_MOSEPH_SE2;
    if (!(iflag & SEFLG_EPHMASK))
      iflag |= SEFLG_SWIEPH;
  }
  swed->tjd_calc = tjd;
  swed->have_tjd_calc = TRUE;
  retc = swecalc_1(swed, tjd, ipl, iflag, xx, serr, is_first_init);
  swed->tjd_calc = tjd_calc_sv;
  swed->have_tjd_calc = have_tjd_calc_sv;
  return retc;
}

int32 CALL_CONV swe_calc(double tjd, int ipl, int32 iflag, 
	double *xx, char *serr)
{
  return swe_ctx_calc(&swed, tjd, ipl, iflag, xx, serr);
}


static int32 swecalc_1(struct swe_data *swed, double tjd, int ipl, int32 iflag, 
	double *xx, char *serr, int32 is_first_init) 
{
  int i, j;
  int32 iplmoon = 0, iflgsave = iflag;
  int32 epheflag;
  AS_BOOL use_speed3 = FALSE;
  struct save_positions *sd;
  double x[6], *xs, x0[24], x2[24];
  double dt;
  if (serr != NULL) 
    *serr = '\0';
  /* function calls for Pluto with asteroid number 134340
   * are treated as calls for Pluto as main body SE_PLUTO.
   * Reason: Our numerical integrator takes into account Pluto
   * perturbation and therefore crashes with body 134340 Pluto. */
  if (ipl == SE_AST_OFFSET + 134340)
    ipl = SE_PLUTO;
  /* if ephemeris flag != ephemeris flag of last call,
   * we clear the save area, to prevent swecalc() using
   * previously computed data for current calculation.
   * except with ipl = SE_ECL_NUT which is not dependent 
   * on ephemeris, and except if change is from 
   * ephemeris = 0 to ephemeris = SEFLG_DEFAULTEPH
   * or vice-versa.
   */
  epheflag = iflag & SEFLG_EPHMASK;
  if (epheflag & SEFLG_JPLEPH) {
    epheflag = SEFLG_JPLEPH;
  } else  {
    epheflag = SEFLG_SWIEPH;
  }
  if (is_first_init == 1 && serr != NULL) {  /* swi_init_swed_if_start() in swe_calc() */
    strcpy(serr, "Please call swe_set_ephe_path() or swe_set_jplfile() before calling swe_calc() or swe_calc_ut()");
  }
  if (swed->last_epheflag != epheflag) {
    swi_free_planets(swed);
    /* close and free ephemeris files */
    if (ipl != SE_ECL_NUT) {  /* because file will not be reopened with this ipl */
      if (swed->jpl_file_is_open) {
	swi_close_jpl_file(swed);
	swed->jpl_file_is_open = FALSE;
      }
      for (i = 0; i < SEI_NEPHFILES; i ++) {
	swi_swed_fclose(swed, i);
      }
      swed->last_epheflag = epheflag;
    }
  }
  /* high precision speed prevails fast speed */
  if ((iflag & SEFLG_SPEED3) && (iflag & SEFLG_SPEED))
    iflag = iflag & ~SEFLG_SPEED3;
  if (iflag & SEFLG_SPEED3) 
    use_speed3 = TRUE;
  /* topocentric with SEFLG_SPEED is not good if aberration is included. 
   * in such cases we calculate speed from three positions */
  if ((iflag & SEFLG_SPEED) && (iflag & SEFLG_TOPOCTR) && !(iflag & SEFLG_NOABERR)) 
    use_speed3 = TRUE;
  /* cartesian flag excludes radians flag */
  if ((iflag & SEFLG_XYZ) && (iflag & SEFLG_RADIANS))
    iflag = iflag & ~SEFLG_RADIANS;
/*  if (iflag & SEFLG_ICRS)
    iflag |= SEFLG_J2000;*/
  /* planetary center of body or planetary moon: either planet is called
   * with SEFLG_CENTER_BODY or center of body with ipl = 9n99 is called.
   * we want to handle both cases the same way. */
  // planet is called with SE_PLUTO etc. and SEFLG_CENTER_BODY:
  // get number of center of body 
  if ((iflag & SEFLG_CENTER_BODY) && ipl <= SE_PLUTO && (iflag & SEFLG_TEST_PLMOON) != SEFLG_TEST_PLMOON) {
    iplmoon = ipl * 100 + 9099; // planetary center of body
  }
  // planet center of body or planetary moon is called using 9... number:
  // moon number and planet number
  if (ipl >= SE_PLMOON_OFFSET && ipl < SE_AST_OFFSET && (iflag & SEFLG_TEST_PLMOON) != SEFLG_TEST_PLMOON) {
    iplmoon = ipl; // planetary center of body or planetary moon
    ipl = (int) ((ipl - 9000) / 100);
    iflag |= SEFLG_CENTER_BODY;
  }
  // with Mercury to Mars, we do not have center of body different from barycenter
  if ((iflag & SEFLG_CENTER_BODY) && ipl <= SE_MARS && (iplmoon % 100) == 99) {
    iplmoon = 0;
    iflag &= ~SEFLG_CENTER_BODY;
  }
  if ((iflag & SEFLG_CENTER_BODY) || iplmoon > 0)
    swi_force_app_pos_etc(swed);
  /* pointer to save area */
  if (ipl < SE_NPLANETS && ipl >= SE_SUN) {
    sd = &swed->savedat[ipl];
//    if (iflag & SEFLG_CENTER_BODY)
//      sd = &swed.savedat[SE_NPLANETS];
  } else {
    /* other bodies, e.g. asteroids called with ipl = SE_AST_OFFSET + MPC# */
    sd = &swed->savedat[SE_NPLANETS];
  }
  /* 
   * if position is available in save area, it is returned.
   * this is the case, if tjd = tsave and iflag = iflgsave.
   * coordinate flags can be neglected, because save area 
   * provides all coordinate types.
   * if ipl > SE_AST(EROID)_OFFSET, ipl must be checked, 
   * because all asteroids called by MPC number share the same
   * save area.
   */ 
  if (sd->tsave == tjd && tjd != 0 && ipl == sd->ipl && iplmoon == 0) {
    if ((sd->iflgsave & ~SEFLG_COORDSYS) == (iflag & ~SEFLG_COORDSYS)) 
      goto end_swe_calc;
  }
  /* 
   * otherwise, new position must be computed 
   */
  if (!use_speed3) {
    /* 
     * with high precision speed from one call of swecalc() 
     * (FAST speed)
     */
    sd->tsave = tjd;
    sd->ipl = ipl;
    if ((sd->iflgsave = swi_swecalc(swed, tjd, ipl, iplmoon, iflag, sd->xsaves, serr)) == ERR) 
      goto return_error;
  } else {
    /* 
     * with speed from three calls of swecalc(), slower and less accurate.
     * (SLOW speed, for test only)
     */
    sd->tsave = tjd;
    sd->ipl = ipl;
    switch(ipl) {
      case SE_MOON:
	dt = MOON_SPEED_INTV;
	break;
      case SE_OSCU_APOG:
      case SE_TRUE_NODE:
	dt = NODE_CALC_INTV; // dt = NODE_CALC_INTV_MOSH; ???
	break;
      default:
	dt = PLAN_SPEED_INTV;
	break;
    } 
    if ((sd->iflgsave = swi_swecalc(swed, tjd-dt, ipl, iplmoon, iflag, x0, serr)) == ERR)
      goto return_error; 
    if ((sd->iflgsave = swi_swecalc(swed, tjd+dt, ipl, iplmoon, iflag, x2, serr)) == ERR)
      goto return_error; 
    if ((sd->iflgsave = swi_swecalc(swed, tjd, ipl, iplmoon, iflag, sd->xsaves, serr)) == ERR)
      goto return_error; 
    denormalize_positions(x0, sd->xsaves, x2);
    /* half of the step actually used: tjd - dt and tjd + dt are rounded to
     * the resolution of a JD (4.7e-10 day near JD 2.45e6, 9e-6 of dt for the
     * Moon); the difference of the two is exact */
    calc_speed(x0, sd->xsaves, x2, ((tjd + dt) - (tjd - dt)) / 2);
  }
  end_swe_calc:
  if (iflag & SEFLG_EQUATORIAL) {
    xs = sd->xsaves+12;	/* equatorial coordinates */
  } else {
    xs = sd->xsaves;	/* ecliptic coordinates */
  }
  if (iflag & SEFLG_XYZ)
    xs = xs+6;		/* cartesian coordinates */
  if (ipl == SE_ECL_NUT) {
    i = 4;
  } else {
    i = 3;
  }
  for (j = 0; j < i; j++)
    x[j] = *(xs + j);
  for (j = i; j < 6; j++)
    x[j] = 0;
  if (iflag & (SEFLG_SPEED3 | SEFLG_SPEED)) {
    for (j = 3; j < 6; j++)
      x[j] = *(xs + j);
  }
  if (iflag & SEFLG_RADIANS) {
    if (ipl == SE_ECL_NUT) {
      for (j = 0; j < 4; j++)
        x[j] *= DEGTORAD;
    } else {
      for (j = 0; j < 2; j++)
        x[j] *= DEGTORAD;
      if (iflag & (SEFLG_SPEED3 | SEFLG_SPEED)) {
        for (j = 3; j < 5; j++) 
	  x[j] *= DEGTORAD;
      }
    }
  }
  for (i = 0; i <= 5; i++)
    xx[i] = x[i];
  //iflag = sd->iflgsave | (iflag & SEFLG_COORDSYS);
  // iflag from previous call of swe_calc(), without coordinate system flags
  iflag = sd->iflgsave & ~SEFLG_COORDSYS; 
  // add correct coordinate system flags
  iflag |= (iflgsave & SEFLG_COORDSYS); 
  /* if no ephemeris has been specified, do not return chosen ephemeris */
  if ((iflgsave & SEFLG_EPHMASK) == 0)
    iflag = iflag & ~SEFLG_DEFAULTEPH;
  return iflag;
return_error:
  for (i = 0; i <= 5; i++)
    xx[i] = 0;
  return ERR; 
}

int32 CALL_CONV swe_ctx_calc_ut(struct swe_data *swed, double tjd_ut, int32 ipl, int32 iflag, 
	double *xx, char *serr) 
{
  double deltat;
  int32 retval = OK;
  int32 epheflag = 0;
  //iflag = swi_plaus_iflag(iflag, ipl, tjd_ut, serr); // deactivated by Dieter 20-oct-2026
  epheflag = iflag & SEFLG_EPHMASK;
  if (epheflag == 0) {
    epheflag = SEFLG_SWIEPH;
    // active again since 27-nov-2026 (deactivated 20-oct-2026): the return
    // value contains SEFLG_SWIEPH as documented, and swe_calc() is not
    // called a second time because the returned ephemeris bit was missing
    iflag |= SEFLG_SWIEPH;
  }
  deltat = swe_ctx_deltat_ex(swed, tjd_ut, epheflag, serr); // "iflag" replaced by "epheflag" 20-oct-2026
  retval = swe_ctx_calc(swed, tjd_ut + deltat, ipl, iflag, xx, serr);
  /* if ephe required is not ephe returned, adjust delta t: */
  if ((retval & SEFLG_EPHMASK) != epheflag) {
    deltat = swe_ctx_deltat_ex(swed, tjd_ut, retval, NULL);
    retval = swe_ctx_calc(swed, tjd_ut + deltat, ipl, iflag, xx, NULL);
  }
  return retval;
}

int32 CALL_CONV swe_calc_ut(double tjd_ut, int32 ipl, int32 iflag, 
	double *xx, char *serr)
{
  return swe_ctx_calc_ut(&swed, tjd_ut, ipl, iflag, xx, serr);
}


/* local variables and parameters of swecalc(), shared with the
 * functions for the kinds of bodies (until 3.01 one function of 520 lines) */
struct swecalc_vars {
  struct swe_data *swed;
  double tjd;
  int ipl;
  int32 iplmoon, iflag;
  double *x;
  char *serr;
  int i;
  int ipli, ipli_ast, ifno;
  int retc;
  int32 epheflag;
  struct plan_data *pdp, *pedp, *psdp, *ndp;
  double *xp, *xp2;
  double ss[3];
  char serr2[AS_MAXCH];
};
#define SWECALC_NEXT  (-1000)	/* continue after the branch */
#define SWECALC_ERROR (-1001)	/* goto return_error */

/* swecalc(): ecl_nut (until 3.01 a branch of swecalc()) */
static int32 swecalc_ecl_nut(struct swecalc_vars *v)
{
  v->x[0] = v->swed->oec.eps + v->swed->nut.nutlo[1];	/* true ecliptic */
  v->x[1] = v->swed->oec.eps;			/* mean ecliptic */
  v->x[2] = v->swed->nut.nutlo[0];		/* nutation in longitude */
  v->x[3] = v->swed->nut.nutlo[1];		/* nutation in obliquity */
  /*if ((iflag & SEFLG_RADIANS) == 0)*/
    for (v->i = 0; v->i <= 3; v->i++)
	v->x[v->i] *= RADTODEG;
  return(v->iflag);
  return SWECALC_NEXT;
}

/* swecalc(): moon (until 3.01 a branch of swecalc()) */
static int32 swecalc_moon(struct swecalc_vars *v)
{
  /* internal planet number */
  v->ipli = SEI_MOON;
  v->pdp = &v->swed->pldat[v->ipli];
  v->xp = v->pdp->xreturn;
  switch(v->epheflag) {
    case SEFLG_JPLEPH:
	v->retc = jplplan(v->swed, v->tjd, v->ipli, v->iflag, DO_SAVE, NULL, NULL, NULL, v->serr);
	/* read error or corrupt file */
	if (v->retc == ERR) 
	  return SWECALC_ERROR;
      /* jpl ephemeris not on disk or date beyond ephemeris range 
	 *     or file corrupt */
      /* BEYOND_EPH_LIMITS: no Moshier fallback in SE3 (2026-11-19) */
      if (v->retc == NOT_AVAILABLE || v->retc == BEYOND_EPH_LIMITS) {
	  return SWECALC_ERROR;
	}
	break;
    case SEFLG_SWIEPH:
	v->retc = swi_sweplan(v->swed, v->tjd, v->ipli, SEI_FILE_PLANET, v->iflag, DO_SAVE,
			NULL, NULL, NULL, NULL, v->serr);
	if (v->retc == ERR)
	  return SWECALC_ERROR;
      if (v->retc == NOT_AVAILABLE) 
	  return SWECALC_ERROR;
	break;
    default:
	break;
  } 
  /* heliocentric, lighttime etc. */
  if ((v->retc = swi_app_pos_etc_moon(v->swed, v->iflag, v->serr)) != OK)
    return SWECALC_ERROR; /* retc may be wrong with sidereal calculation */
  return SWECALC_NEXT;
}

/* swecalc(): sunbary (until 3.01 a branch of swecalc()) */
static int32 swecalc_sunbary(struct swecalc_vars *v)
{
  /* barycentric sun must be handled separately because of
   * the following reasons:
   * ordinary planetary computations use the function 
   * main_planet() and its subfunction jplplan(),
   * see further below.
   * now, these functions need the swisseph internal 
   * planetary indices, where SEI_EARTH = SEI_SUN = 0.
   * therefore they don't know the difference between
   * a barycentric sun and a barycentric earth and 
   * always return barycentric earth.
   * to avoid this problem, many functions would have to
   * be changed. as an alternative, we choose a more 
   * separate handling. */
  v->ipli = SEI_SUN;	/* = SEI_EARTH ! */
  v->xp = v->pedp->xreturn;
  switch(v->epheflag) {
    case SEFLG_JPLEPH:
	/* open ephemeris, if still closed */
	if (!v->swed->jpl_file_is_open) {
	  v->retc = open_jpl_file(v->swed, v->ss, v->swed->jplfnam, v->swed->ephepath, v->serr);
	  if (v->retc != OK)
	    goto sweph_sbar;
	}
	v->retc = swi_pleph(v->swed, v->tjd, J_SUN, J_SBARY, v->psdp->x, v->serr);
	if (v->retc == ERR || v->retc == BEYOND_EPH_LIMITS) {
	  swi_close_jpl_file(v->swed);
	  v->swed->jpl_file_is_open = FALSE;
	  return SWECALC_ERROR;
	}
      /* jpl ephemeris not on disk or date beyond ephemeris range 
	 *     or file corrupt */
      if (v->retc == NOT_AVAILABLE) {
	  v->iflag = (v->iflag & ~SEFLG_JPLEPH) | SEFLG_SWIEPH;
	  if (v->serr != NULL && strlen(v->serr) + 30 < AS_MAXCH)
	    strcat(v->serr, " \ntrying Swiss Eph; ");
	  goto sweph_sbar;
	}
	v->psdp->teval = v->tjd;
	break;
    case SEFLG_SWIEPH:
	sweph_sbar:
	/* sweplan() provides barycentric sun as a by-product in save area;
	 * it is saved in swed.pldat[SEI_SUNBARY].x */
	v->retc = swi_sweplan(v->swed, v->tjd, SEI_EARTH, SEI_FILE_PLANET, v->iflag, DO_SAVE, NULL, NULL, NULL, NULL, v->serr);
	if (v->retc == ERR || v->retc == NOT_AVAILABLE)
	  return SWECALC_ERROR;
	v->psdp->teval = v->tjd;
	/* pedp->teval = tjd; */
	break;
    default:
	return ERR;
	break;
  }
  /* flags */
  if ((v->retc = swi_app_pos_etc_sbar(v->swed, v->iflag, v->serr)) != OK)
    return SWECALC_ERROR; 
  /* iflag has possibly changed */
  v->iflag = v->pedp->xflgs;
  /* barycentric sun is now in save area of barycentric earth.
   * (pedp->xreturn = swed.pldat[SEI_EARTH].xreturn).
   * in case a barycentric earth computation follows for the same
   * date, the planetary functions will return the barycentric 
   * SUN unless we force a new computation of pedp->xreturn.
   * this can be done by initializing the save of iflag.
   */
  v->pedp->xflgs = -1;
  return SWECALC_NEXT;
}

/* swecalc(): planet (until 3.01 a branch of swecalc()) */
static int32 swecalc_planet(struct swecalc_vars *v)
{
  if (v->iflag & SEFLG_HELCTR) {
    if (v->ipl == SE_SUN) {
	/* heliocentric position of Sun does not exist */
	for (v->i = 0; v->i < 24; v->i++)
	  v->x[v->i] = 0;
	return v->iflag;
    } 
  } else if (v->iflag & SEFLG_BARYCTR) {
    ;
  } else {		/* geocentric */
    if (v->ipl == SE_EARTH) {
	/* geocentric position of Earth does not exist */
	for (v->i = 0; v->i < 24; v->i++)
	  v->x[v->i] = 0;
	return v->iflag;
    }
  }
  /* internal planet number */
  v->ipli = pnoext2int[v->ipl];
  v->pdp = &v->swed->pldat[v->ipli];
  v->xp = v->pdp->xreturn;
  v->retc = main_planet(v->swed, v->tjd, v->ipli, v->iplmoon, v->epheflag, v->iflag, v->serr);
  if (v->retc == ERR)
    return SWECALC_ERROR;
  /* iflag has possibly changed in main_planet() */
  v->iflag = v->pdp->xflgs;
  return SWECALC_NEXT;
}

/* swecalc(): mean_node (until 3.01 a branch of swecalc()) */
static int32 swecalc_mean_node(struct swecalc_vars *v)
{
  if ((v->iflag & SEFLG_HELCTR) || (v->iflag & SEFLG_BARYCTR)) {
    /* heliocentric/barycentric lunar node not allowed */
    for (v->i = 0; v->i < 24; v->i++)
	v->x[v->i] = 0;
    return v->iflag;
  }
  v->ndp = &v->swed->nddat[SEI_MEAN_NODE];
  v->xp = v->ndp->xreturn;
  v->xp2 = v->ndp->x;
  v->retc = swi_mean_node(v->swed, v->tjd, v->epheflag, v->xp2, v->serr);
  if (v->retc == ERR)
    return SWECALC_ERROR;
  /* speed (is almost constant; variation < 0.001 arcsec) */
  v->retc = swi_mean_node(v->swed, v->tjd - MEAN_NODE_SPEED_INTV, v->epheflag, v->xp2+3, v->serr);
  if (v->retc == ERR)
    return SWECALC_ERROR;
  v->xp2[3] = swe_difrad2n(v->xp2[0], v->xp2[3]) / MEAN_NODE_SPEED_INTV;
  v->xp2[4] = v->xp2[5] = 0;
  v->ndp->teval = v->tjd;
  v->ndp->xflgs = -1; 	
  /* lighttime etc. */
  if ((v->retc = swi_app_pos_etc_mean(v->swed, SEI_MEAN_NODE, v->iflag, v->serr)) != OK)
    return SWECALC_ERROR;
  /* to avoid infinitesimal deviations from latitude = 0 
   * that result from conversions */
  if (!(v->iflag & SEFLG_SIDEREAL) && !(v->iflag & SEFLG_J2000)) {
    v->ndp->xreturn[1] = 0.0;	/* ecl. latitude       */
    v->ndp->xreturn[4] = 0.0;	/*               speed */
    v->ndp->xreturn[5] = 0.0;	/*      radial   speed */
    v->ndp->xreturn[8] = 0.0;	/* z coordinate        */
    v->ndp->xreturn[11] = 0.0;	/*               speed */
  }
  if (v->retc == ERR)
    return SWECALC_ERROR;
  return SWECALC_NEXT;
}

/* swecalc(): mean_apog (until 3.01 a branch of swecalc()) */
static int32 swecalc_mean_apog(struct swecalc_vars *v)
{
  if ((v->iflag & SEFLG_HELCTR) || (v->iflag & SEFLG_BARYCTR)) {
    /* heliocentric/barycentric lunar apogee not allowed */
    for (v->i = 0; v->i < 24; v->i++)
	v->x[v->i] = 0;
    return v->iflag;
  }
  v->ndp = &v->swed->nddat[SEI_MEAN_APOG];
  v->xp = v->ndp->xreturn;
  v->xp2 = v->ndp->x;
  v->retc = swi_mean_apog(v->swed, v->tjd, v->epheflag, v->xp2, v->serr);
  if (v->retc == ERR)
    return SWECALC_ERROR;
  /* speed (is not constant! variation ~= several arcsec) */
  v->retc = swi_mean_apog(v->swed, v->tjd - MEAN_NODE_SPEED_INTV, v->epheflag, v->xp2+3, v->serr);
  if (v->retc == ERR)
    return SWECALC_ERROR;
  for(v->i = 0; v->i <= 1; v->i++)
    v->xp2[3+v->i] = swe_difrad2n(v->xp2[v->i], v->xp2[3+v->i]) / MEAN_NODE_SPEED_INTV;
  v->xp2[5] = 0;
  v->ndp->teval = v->tjd;
  v->ndp->xflgs = -1; 	
  /* lighttime etc. */
  if ((v->retc = swi_app_pos_etc_mean(v->swed, SEI_MEAN_APOG, v->iflag, v->serr)) != OK)
    return SWECALC_ERROR;
  /* to avoid infinitesimal deviations from r-speed = 0 
   * that result from conversions */
  v->ndp->xreturn[5] = 0.0;	/*               speed */
  if (v->retc == ERR)
    return SWECALC_ERROR;
  return SWECALC_NEXT;
}

/* swecalc(): true_node (until 3.01 a branch of swecalc()) */
static int32 swecalc_true_node(struct swecalc_vars *v)
{
  if ((v->iflag & SEFLG_HELCTR) || (v->iflag & SEFLG_BARYCTR)) {
    /* heliocentric/barycentric lunar node not allowed */
    for (v->i = 0; v->i < 24; v->i++)
	v->x[v->i] = 0;
    return v->iflag;
  }
  v->ndp = &v->swed->nddat[SEI_TRUE_NODE];
  v->xp = v->ndp->xreturn;
  v->retc = lunar_osc_elem(v->swed, v->tjd, SEI_TRUE_NODE, v->iflag, v->serr); 
  v->iflag = v->ndp->xflgs;
  /* to avoid infinitesimal deviations from latitude = 0 
   * that result from conversions */
  if (!(v->iflag & SEFLG_SIDEREAL) && !(v->iflag & SEFLG_J2000)) {
    v->ndp->xreturn[1] = 0.0;	/* ecl. latitude       */
    v->ndp->xreturn[4] = 0.0;	/*               speed */
    v->ndp->xreturn[8] = 0.0;	/* z coordinate        */
    v->ndp->xreturn[11] = 0.0;	/*               speed */
  }
  if (v->retc == ERR)
    return SWECALC_ERROR;
  return SWECALC_NEXT;
}

/* swecalc(): oscu_apog (until 3.01 a branch of swecalc()) */
static int32 swecalc_oscu_apog(struct swecalc_vars *v)
{
  if ((v->iflag & SEFLG_HELCTR) || (v->iflag & SEFLG_BARYCTR)) {
    /* heliocentric/barycentric lunar apogee not allowed */
    for (v->i = 0; v->i < 24; v->i++)
	v->x[v->i] = 0;
    return v->iflag;
  }
  v->ndp = &v->swed->nddat[SEI_OSCU_APOG];
  v->xp = v->ndp->xreturn;
  v->retc = lunar_osc_elem(v->swed, v->tjd, SEI_OSCU_APOG, v->iflag, v->serr); 
  v->iflag = v->ndp->xflgs;
  if (v->retc == ERR)
    return SWECALC_ERROR;
  return SWECALC_NEXT;
}

/* swecalc(): intp_apog (until 3.01 a branch of swecalc()) */
static int32 swecalc_intp_apog(struct swecalc_vars *v)
{
  if ((v->iflag & SEFLG_HELCTR) || (v->iflag & SEFLG_BARYCTR)) {
    /* heliocentric/barycentric lunar apogee not allowed */
    for (v->i = 0; v->i < 24; v->i++)
	v->x[v->i] = 0;
    return v->iflag;
  }
  if (v->tjd < MOSHLUEPH_START || v->tjd > MOSHLUEPH_END) {
    for (v->i = 0; v->i < 24; v->i++)
	v->x[v->i] = 0;
    if (v->serr != NULL) {
	char sd0[60], sd1[60], sd2[60];
	sprintf(v->serr, "interpolated apsides not available at %s; restricted to %s - %s",
		swi_jd_and_date(v->swed, v->tjd, sd0), swi_jd_and_date(v->swed, MOSHLUEPH_START, sd1), swi_jd_and_date(v->swed, MOSHLUEPH_END, sd2));
    }
    return ERR;
  }
  v->ndp = &v->swed->nddat[SEI_INTP_APOG];
  v->xp = v->ndp->xreturn;
//    printf("iflag= %d -- %d \n", iflag & SEFLG_EPHMASK, SEFLG_MOSEPH);
  v->retc = intp_apsides(v->swed, v->tjd, SEI_INTP_APOG, v->iflag, v->serr); 
  v->iflag = v->ndp->xflgs;
  if (v->retc == ERR)
    return SWECALC_ERROR;
  return SWECALC_NEXT;
}

/* swecalc(): intp_perg (until 3.01 a branch of swecalc()) */
static int32 swecalc_intp_perg(struct swecalc_vars *v)
{
  if ((v->iflag & SEFLG_HELCTR) || (v->iflag & SEFLG_BARYCTR)) {
    /* heliocentric/barycentric lunar apogee not allowed */
    for (v->i = 0; v->i < 24; v->i++)
	v->x[v->i] = 0;
    return v->iflag;
  }
  if (v->tjd < MOSHLUEPH_START || v->tjd > MOSHLUEPH_END) {
    for (v->i = 0; v->i < 24; v->i++)
	v->x[v->i] = 0;
    if (v->serr != NULL) {
	char sd0[60], sd1[60], sd2[60];
	sprintf(v->serr, "interpolated apsides not available at %s; restricted to %s - %s",
		swi_jd_and_date(v->swed, v->tjd, sd0), swi_jd_and_date(v->swed, MOSHLUEPH_START, sd1), swi_jd_and_date(v->swed, MOSHLUEPH_END, sd2));
    }
    return ERR;
  }
  v->ndp = &v->swed->nddat[SEI_INTP_PERG];
  v->xp = v->ndp->xreturn;
  v->retc = intp_apsides(v->swed, v->tjd, SEI_INTP_PERG, v->iflag, v->serr); 
  v->iflag = v->ndp->xflgs;
  if (v->retc == ERR)
    return SWECALC_ERROR;
  return SWECALC_NEXT;
}

/* swecalc(): asteroid (until 3.01 a branch of swecalc()) */
static int32 swecalc_asteroid(struct swecalc_vars *v)
{
  /* internal planet number */
  if (v->ipl < SE_NPLANETS) {
    v->ipli = pnoext2int[v->ipl];
  } else if (v->ipl <= SE_AST_OFFSET + MPC_VESTA && v->ipl > SE_AST_OFFSET) {
    v->ipli = SEI_CERES + v->ipl - SE_AST_OFFSET - 1;
    v->ipl = SE_CERES + v->ipl - SE_AST_OFFSET - 1;
  } else {			/* any asteroid except*/
    v->ipli = SEI_ANYBODY;
  }
  if (v->ipli == SEI_ANYBODY) {
    v->ipli_ast = v->ipl;
  } else {
    v->ipli_ast = v->ipli;
  }
  v->pdp = &v->swed->pldat[v->ipli];
  v->xp = v->pdp->xreturn;
  if (v->ipli_ast > SE_AST_OFFSET) {
    v->ifno = SEI_FILE_ANY_AST;
  } else if (v->ipli_ast > SE_PLMOON_OFFSET) {
    v->ifno = SEI_FILE_ANY_AST;
  } else {
    v->ifno = SEI_FILE_PLANET;
  }
  if (v->ipli == SEI_CHIRON && (v->tjd < CHIRON_START || v->tjd > CHIRON_END)) {
    if (v->serr != NULL) {
	char sd0[60], sd1[60], sd2[60];
	sprintf(v->serr, "Chiron not available at %s; restricted to %s - %s",
		swi_jd_and_date(v->swed, v->tjd, sd0), swi_jd_and_date(v->swed, CHIRON_START, sd1), swi_jd_and_date(v->swed, CHIRON_END, sd2));
    }
    return ERR;
  }
  if (v->ipli == SEI_PHOLUS && (v->tjd < PHOLUS_START || v->tjd > PHOLUS_END)) {
    if (v->serr != NULL) {
	char sd0[60], sd1[60], sd2[60];
	sprintf(v->serr, "Pholus not available at %s; restricted to %s - %s",
		swi_jd_and_date(v->swed, v->tjd, sd0), swi_jd_and_date(v->swed, PHOLUS_START, sd1), swi_jd_and_date(v->swed, PHOLUS_END, sd2));
    }
    return ERR;
  }
  if (v->ipli >= SEI_CERES && v->ipli <= SEI_VESTA && (v->tjd < MAINAST_START || v->tjd > MAINAST_END)) {
    if (v->serr != NULL) {
	char snam[AS_MAXCH], sd0[60], sd1[60], sd2[60];
	swi_body_name_for_msg(v->ipli, snam);
	sprintf(v->serr, "%s not available at %s; restricted to %s - %s",
		snam, swi_jd_and_date(v->swed, v->tjd, sd0), swi_jd_and_date(v->swed, MAINAST_START, sd1), swi_jd_and_date(v->swed, MAINAST_END, sd2));
    }
    return ERR;
  }
  /* earth and sun are also needed */
  v->retc = main_planet(v->swed, v->tjd, SEI_EARTH, 0, v->epheflag, v->iflag, v->serr);
  if (v->retc == ERR) 
    return SWECALC_ERROR;
  /* iflag (ephemeris bit) has possibly changed in main_planet() */
  v->iflag = v->swed->pldat[SEI_EARTH].xflgs;
  /* asteroid */
  if (v->serr != NULL) {
    strcpy(v->serr2, v->serr); 
    *v->serr = '\0';
  }
  /* asteroid */
  v->retc = swi_sweph(v->swed, v->tjd, v->ipli_ast, v->ifno, v->iflag, v->psdp->x, DO_SAVE, NULL, v->serr);
  if (v->retc == ERR || v->retc == NOT_AVAILABLE) 
    return SWECALC_ERROR;
  v->retc = swi_app_pos_etc_plan(v->swed, v->ipli_ast, 0, v->iflag, v->serr);
  if (v->retc == ERR)
    return SWECALC_ERROR;
  /* app_pos_etc_plan() might have failed, if t(light-time)
   * is beyond ephemeris range. 
   */
  if (v->retc == NOT_AVAILABLE || v->retc == BEYOND_EPH_LIMITS) {
    return SWECALC_ERROR;
  }
  /* add warnings from earth/sun computation */
  if (v->serr != NULL && *v->serr == '\0' && *v->serr2 != '\0') {
    strcpy(v->serr, "sun: ");
    // 5 + AS_MAXCH - 6 + 1 bytes (until 3.01.01 one byte too many; sec-07)
    v->serr2[AS_MAXCH-6] = '\0';
    strcat(v->serr, v->serr2);
  }
  return SWECALC_NEXT;
}

/* swecalc(): fict (until 3.01 a branch of swecalc()) */
static int32 swecalc_fict(struct swecalc_vars *v)
{
  /* internal planet number */
  v->ipli = SEI_ANYBODY;
  v->pdp = &v->swed->pldat[v->ipli];
  v->xp = v->pdp->xreturn;
  /* the earth for geocentric position */
  v->retc = main_planet(v->swed, v->tjd, SEI_EARTH, 0, v->epheflag, v->iflag, v->serr);
  /* iflag (ephemeris bit) has possibly changed in main_planet() */
  v->iflag = v->swed->pldat[SEI_EARTH].xflgs;
  /* planet from osculating elements */
  if (swi_osc_el_plan(v->swed, v->tjd, v->pdp->x, v->ipl-SE_FICT_OFFSET, v->ipli, v->pedp->x, v->psdp->x, v->serr) != OK)
    return SWECALC_ERROR;
  if (v->retc == ERR)
    return SWECALC_ERROR;
  v->retc = swi_app_pos_etc_plan_osc(v->swed, v->ipl, v->ipli, v->iflag, v->serr);
  if (v->retc == ERR)
    return SWECALC_ERROR;
  /* app_pos_etc_plan_osc() might have failed, if t(light-time)
   * is beyond ephemeris range. 
   */
  if (v->retc == NOT_AVAILABLE || v->retc == BEYOND_EPH_LIMITS) {
    return SWECALC_ERROR;
  }
  return SWECALC_NEXT;
}

/* swecalc(): invalid (until 3.01 a branch of swecalc()) */
static int32 swecalc_invalid(struct swecalc_vars *v)
{
  if (v->serr != NULL) {
    sprintf(v->serr, "illegal planet number %d.", v->ipl);
  }
  return SWECALC_ERROR;
  return SWECALC_NEXT;
}

int32 swi_swecalc(struct swe_data *swed, double tjd, int ipl, int32 iplmoon, int32 iflag, double *x, char *serr) 
{
  struct swecalc_vars sv, *v = &sv;
  int32 rc;
  v->swed = swed; v->tjd = tjd; v->ipl = ipl; v->iplmoon = iplmoon;
  v->iflag = iflag; v->x = x; v->serr = serr;
  v->epheflag = SEFLG_DEFAULTEPH;
  v->pedp = &swed->pldat[SEI_EARTH];
  v->psdp = &swed->pldat[SEI_SUNBARY];
  //if (serr != NULL)
  //  *serr = '\0';  // is done in calling function
  v->serr2[0] = '\0';
  /****************************************** 
   * iflag plausible?                       * 
   ******************************************/
  v->iflag = swi_plaus_iflag(v->swed, v->iflag, v->ipl, v->tjd, v->serr);
  /****************************************** 
   * which ephemeris is wanted, which is used?
   * Two ephemerides are possible: SWIEPH, JPLEPH.
   * JPLEPH is best, SWIEPH is nearly as good.
   * The availability of the various ephemerides depends on the installed
   * ephemeris files in the users ephemeris directory. This can change at
   * any time.
   * Swisseph should try to fulfil the wish of the user for a specific
   * ephemeris, but use a less precise one if the desired ephemeris is not
   * available for the given date and body. 
   * If internal ephemeris errors are detected (data error, file length error)
   * an error is returned.
   * If the time range is bad but another ephemeris can deliver this range,
   * the other ephemeris is used.
   * If no ephemeris is specified, DEFAULTEPH is assumed as desired.
   * DEFAULTEPH is defined at compile time, usually as JPLEPH.
   * The caller learns from the return flag which ephemeris was used.
   * ephe_flag is extracted from iflag, but can change later if the
   * desired ephe is not available.
   ******************************************/
  if (v->iflag & SEFLG_SWIEPH)
    v->epheflag = SEFLG_SWIEPH;
  if (v->iflag & SEFLG_JPLEPH)
    v->epheflag = SEFLG_JPLEPH;
  if (!v->swed->ephe_path_is_set && !v->swed->jpl_file_is_open)
    swe_ctx_set_ephe_path(v->swed, NULL);
  if ((v->iflag & SEFLG_SIDEREAL) && !v->swed->ayana_is_set)
    swe_ctx_set_sid_mode(v->swed, SE_SIDM_FAGAN_BRADLEY, 0, 0);
  /****************************************** 
   * obliquity of ecliptic 2000 and of date * 
   ******************************************/
  swi_check_ecliptic(v->swed, v->tjd, v->iflag);
  /******************************************
   * nutation                               * 
   ******************************************/
  swi_check_nutation(v->swed, v->tjd, v->iflag);
  /****************************************** 
   * select planet and ephemeris            * 
   *                                        * 
   * ecliptic and nutation                  * 
   ******************************************/
  if (v->ipl == SE_ECL_NUT) {
    rc = swecalc_ecl_nut(v);
  /****************************************** 
   * moon                                   * 
   ******************************************/
  } else if (v->ipl == SE_MOON) {
    rc = swecalc_moon(v);
  /********************************************** 
   * barycentric sun                            * 
   * (only JPL and SWISSEPH ephemerises)        *
   **********************************************/
  } else if (v->ipl == SE_SUN && (v->iflag & SEFLG_BARYCTR)) {
    rc = swecalc_sunbary(v);
  /****************************************** 
   * mercury - pluto                        * 
   ******************************************/
  } else if (v->ipl == SE_SUN 	/* main planet */
	  || v->ipl == SE_MERCURY
	  || v->ipl == SE_VENUS
	  || v->ipl == SE_MARS
	  || v->ipl == SE_JUPITER
	  || v->ipl == SE_SATURN
	  || v->ipl == SE_URANUS
	  || v->ipl == SE_NEPTUNE
	  || v->ipl == SE_PLUTO
	  || v->ipl == SE_EARTH) {
    rc = swecalc_planet(v);
  /*********************i************************ 
   * mean lunar node                            * 
   * for comment s. moshmoon.c, swi_mean_node() *
   **********************************************/
  } else if (v->ipl == SE_MEAN_NODE) {
    rc = swecalc_mean_node(v);
  /********************************************** 
   * mean lunar apogee ('dark moon', 'lilith')  *
   * for comment s. moshmoon.c, swi_mean_apog() *
   **********************************************/
  } else if (v->ipl == SE_MEAN_APOG) {
    rc = swecalc_mean_apog(v);
  /*********************************************** 
   * osculating lunar node ('true node')         *    
   ***********************************************/
  } else if (v->ipl == SE_TRUE_NODE) {
    rc = swecalc_true_node(v);
  /*********************************************** 
   * osculating lunar apogee                     *    
   ***********************************************/
  } else if (v->ipl == SE_OSCU_APOG) {
    rc = swecalc_oscu_apog(v);
  /*********************************************** 
   * interpolated lunar apogee                   *    
   ***********************************************/
  } else if (v->ipl == SE_INTP_APOG) {
    rc = swecalc_intp_apog(v);
  /*********************************************** 
   * interpolated lunar perigee                  *    
   ***********************************************/
  } else if (v->ipl == SE_INTP_PERG) {
    rc = swecalc_intp_perg(v);
  /*********************************************** 
   * minor planets                               *    
   ***********************************************/
  } else if (v->ipl == SE_CHIRON 
    || v->ipl == SE_PHOLUS
    || v->ipl == SE_CERES		/* Ceres - Vesta */
    || v->ipl == SE_PALLAS		
    || v->ipl == SE_JUNO	
    || v->ipl == SE_VESTA
    || v->ipl > SE_PLMOON_OFFSET
    || v->ipl > SE_AST_OFFSET // obsolete after previous condition
    ) {
    rc = swecalc_asteroid(v);
  /*********************************************** 
   * fictitious planets                          *    
   * (Isis-Transpluto and Uranian planets)       *
   ***********************************************/
  } else if (v->ipl >= SE_FICT_OFFSET && v->ipl <= SE_FICT_MAX) {
    rc = swecalc_fict(v);
  /*********************************************** 
   * invalid body number                         *    
   ***********************************************/
  } else {
    rc = swecalc_invalid(v);
  }
  if (rc == SWECALC_ERROR)
    goto return_error;
  if (rc != SWECALC_NEXT)
    return rc;
  for (v->i = 0; v->i < 24; v->i++)
    v->x[v->i] = v->xp[v->i];
  return(v->iflag);
  /*********************************************** 
   * return error                                * 
   ***********************************************/
  return_error:;
  for (v->i = 0; v->i < 24; v->i++)
    v->x[v->i] = 0;
  return ERR;
}

void swi_free_planets(struct swe_data *swed)
{
  int i;
  /* free planets data space */
  for (i = 0; i < SEI_NPLANETS; i++) {
    if (swed->pldat[i].segp != NULL) {
      free((void *) swed->pldat[i].segp);
    }
    if (swed->pldat[i].refep != NULL) {
      free((void *) swed->pldat[i].refep);
    }
    memset((void *) &swed->pldat[i], 0, sizeof(struct plan_data));
  }
  for (i = 0; i <= SE_NPLANETS; i++) /* "<=" is correct! see decl. */
    memset((void *) &swed->savedat[i], 0, sizeof(struct save_positions));
  /* clear node data space */
  for (i = 0; i < SEI_NNODE_ETC; i++) {
    memset((void *) &swed->nddat[i], 0, sizeof(struct plan_data));
  }
}

/* Function initialises swed structure. 
 * Returns 1 if initialisation is done, otherwise 0 */
int32 swi_init_swed_if_start(struct swe_data *swed)
{
  /* initialisation of swed, when called first time from */
  if (!swed->swed_is_initialised) {
    memset((void *) swed, 0, sizeof(struct swe_data));
    strcpy(swed->ephepath, SE_EPHE_PATH);
    strcpy(swed->jplfnam, SE_FNAME_DFT);
    /* = swe_set_tid_acc(SE_TIDAL_AUTOMATIC), which calls this function */
    swed->tid_acc = SE_TIDAL_DEFAULT;
    swed->is_tid_acc_manual = FALSE;
    swed->lapse_rate = SE_LAPSE_RATE;
    swed->saved_sundec = 99;
    swed->ecl_hor_save = -1;
    swed->nut_hor_save = -1;
    swed->swed_is_initialised = TRUE;
    return 1;
  }
  return 0;
}

/* closes all open files, frees space of planetary data, 
 * deletes memory of all computed positions 
 */
static void swi_close_keep_topo_etc(struct swe_data *swed) 
{
  int i;
  /* close SWISSEPH files */
  for (i = 0; i < SEI_NEPHFILES; i ++) {
    swi_swed_fclose(swed, i);
  }
  swi_free_planets(swed);
  memset((void *) &swed->oec, 0, sizeof(struct epsilon));
  memset((void *) &swed->oec2000, 0, sizeof(struct epsilon));
  memset((void *) &swed->nut, 0, sizeof(struct nut));
  memset((void *) &swed->nut2000, 0, sizeof(struct nut));
  memset((void *) &swed->nutv, 0, sizeof(struct nut));
  memset((void *) &swed->astro_models, 0, SEI_NMODELS * sizeof(int32));
  swed->prec_orig_active = FALSE;
  /* close JPL file */
  swi_close_jpl_file(swed);
  swed->jpl_file_is_open = FALSE;
  swed->jpldenum = 0;
  /* close fixed stars */
  if (swed->fixfp != NULL) {
    fclose(swed->fixfp);
    swed->fixfp = NULL;
  }
  swed->fixstar_builtin = FALSE;
  swi_fict_free(swed);  // seorbel.txt is searched again (since 3.02)
  /* a tidal acceleration set with swe_set_tid_acc() stays (manual 10.3;
   * until 11-dec-2026 swe_set_ephe_path() and swe_set_jpl_file() set it
   * back to automatic); an automatic one is set again for the new files */
  if (!swed->is_tid_acc_manual)
    swe_ctx_set_tid_acc(swed, SE_TIDAL_AUTOMATIC);
  swed->is_old_starfile = FALSE;
  swed->i_saved_planet_name = 0;
  *(swed->saved_planet_name) = '\0';
  swed->timeout = 0;
}

/* closes all open files, frees space of planetary data, 
 * deletes memory of all computed positions 
 */
void CALL_CONV swe_ctx_close(struct swe_data *swed) 
{
  int i;
  /* close SWISSEPH files */
  for (i = 0; i < SEI_NEPHFILES; i ++) {
    swi_swed_fclose(swed, i);
  }
  swi_builtin_fclose_all(swed);
  swi_free_planets(swed);
  memset((void *) &swed->oec, 0, sizeof(struct epsilon));
  memset((void *) &swed->oec2000, 0, sizeof(struct epsilon));
  memset((void *) &swed->nut, 0, sizeof(struct nut));
  memset((void *) &swed->nut2000, 0, sizeof(struct nut));
  memset((void *) &swed->nutv, 0, sizeof(struct nut));
  memset((void *) &swed->astro_models, 0, SEI_NMODELS * sizeof(int32));
  /* close JPL file */
  swi_close_jpl_file(swed);
  swed->jpl_file_is_open = FALSE;
  swed->jpldenum = 0;
  /* close fixed stars */
  if (swed->fixfp != NULL) {
    fclose(swed->fixfp);
    swed->fixfp = NULL;
  }
  swed->fixstar_builtin = FALSE;
  swi_fict_free(swed);  // seorbel.txt is searched again (since 3.02)
  swe_ctx_set_tid_acc(swed, SE_TIDAL_AUTOMATIC);
  swed->geopos_is_set = FALSE;
  swed->ayana_is_set = FALSE;
  swed->is_old_starfile = FALSE;
  swed->i_saved_planet_name = 0;
  *(swed->saved_planet_name) = '\0';
  memset((void *) &swed->topd, 0, sizeof(struct topo_data));
  memset((void *) &swed->sidd, 0, sizeof(struct sid_data));
  swed->timeout = 0;
  swed->last_epheflag = 0;
  if (swed->dpsi != NULL) {
    free(swed->dpsi);
    swed->dpsi = NULL;
  }
  if (swed->deps != NULL) {
    free(swed->deps);
    swed->deps = NULL;
  }
  swed->eop_dpsi_loaded = 0;
  if (swed->n_fixstars_records > 0) {
    free(swed->fixed_stars);
    swed->fixed_stars = NULL;
    swed->n_fixstars_real = 0;
    swed->n_fixstars_named = 0;
    swed->n_fixstars_records = 0;
  }
  // the stars of the last calls (until 3.01 they survived swe_close(), and
  // a new star file gave the data of the old one for these stars)
  memset((void *) &swed->fsc, 0, sizeof(struct fixstar_cache));
  *swed->helc.fixstar_mag_star = '\0';
/*  swed.ephe_path_is_set = FALSE;
  *swed.ephepath = '\0'; */
}

void CALL_CONV swe_close(void)
{
  swe_ctx_close(&swed);
}

/* context API (since 3.01.00): a new context (state) of the library, with the
 * settings of the default state of a new thread after its first call
 * (swi_init_swed_if_start()). NULL if there is not enough memory. */
swe_ctx *CALL_CONV swe_ctx_new(void)
{
  struct swe_data *ctx;
  /* calloc(): swed_is_initialised = FALSE, so that swi_init_swed_if_start()
   * sets the defaults */
  if ((ctx = (struct swe_data *) calloc(1, sizeof(struct swe_data))) == NULL)
    return NULL;
  swi_init_swed_if_start(ctx);
  return ctx;
}

/* end of a context from swe_ctx_new(): closes its files and frees its
 * memory as swe_close(), then frees the context. ctx = NULL is allowed. */
void CALL_CONV swe_ctx_free(swe_ctx *ctx)
{
  if (ctx == NULL)
    return;
  swe_ctx_close(ctx);
  free(ctx);
}


/* the ephemeris path that swe_set_ephe_path(path) sets, into s:
 * the environment variable SE_EPHE_PATH has priority, then path,
 * then the default SE_EPHE_PATH; with DIR_GLUE at the end.
 * Also used by init_dt() (swephlib.c) before the path has been set.
 */
void swi_choose_ephe_path(const char *path, char *s)
{
  int i;
  char *sp;
  if ((sp = getenv("SE_EPHE_PATH")) != NULL
    && strlen(sp) != 0
    && strlen(sp) <= AS_MAXCH-1-13) {
    strcpy(s, sp);
  } else if (path == NULL || *path == '\0') {
    strcpy(s, SE_EPHE_PATH);
  } else if (strlen(path) <= AS_MAXCH-1-13) {
    strcpy(s, path);
  } else {
    strcpy(s, SE_EPHE_PATH);
  }
  i = (int) strlen(s);
  if (*s != '\0' && *(s + i - 1) != *DIR_GLUE)
    strcat(s, DIR_GLUE);
}

/* sets ephemeris file path.
 * also closes the ephemeris files and deletes the computed positions (as
 * swe_close() does), so that swe_calc() won't return planet positions
 * previously computed from other ephemerides; the fixed star data stay
 * (a new star file needs swe_close() first, manual 2.2) */
void CALL_CONV swe_ctx_set_ephe_path(struct swe_data *swed, const char *path)
{
  int iflag;
  int32 denum = 0;
  char s[AS_MAXCH];
  double xx[6];
  /* close all open files and delete all planetary data */
  swi_close_keep_topo_etc(swed);
  swi_init_swed_if_start(swed);
  swed->ephe_path_is_set = TRUE;
  swi_choose_ephe_path(path, s);
  strcpy(swed->ephepath, s);  
//swe_set_interpolate_nut(TRUE);
  /* try to open lunar ephemeris, in order to get DE number and set
   * tidal acceleration of the Moon */
  iflag = SEFLG_SWIEPH|SEFLG_J2000|SEFLG_TRUEPOS|SEFLG_ICRS;
  swed->last_epheflag = 2;
  swe_ctx_calc(swed, J2000, SE_MOON, iflag, xx, NULL);
  if (swed->fidat[SEI_FILE_PLANET].fptr != NULL) {
    denum = swed->fidat[SEI_FILE_PLANET].sweph_denum;
  } 
  swi_close_keep_topo_etc(swed);
  swed->ephe_path_is_set = TRUE;
  strcpy(swed->ephepath, s);
  if (denum > 0) {
    swed->fidat[SEI_FILE_MOON].sweph_denum = denum;
    swi_set_tid_acc(swed, 0, 0, denum, NULL);
  }
}

void CALL_CONV swe_set_ephe_path(const char *path)
{
  swe_ctx_set_ephe_path(&swed, path);
}


static void load_dpsi_deps(struct swe_data *swed)
{
  FILE *fp;
  char s[AS_MAXCH];
  char *cpos[20];
  int n = 0, iyear, mjd = 0, mjdsv = 0;
  double dpsi, deps, TJDOFS = 2400000.5;
  if (swed->eop_dpsi_loaded > 0) 
    return;
  fp = swi_fopen(swed, -1, DPSI_DEPS_IAU1980_FILE_EOPC04, swed->ephepath, NULL);
  if (fp == NULL) {
    swed->eop_dpsi_loaded = ERR;
    return;
  }
  if ((swed->dpsi = (double *) calloc((size_t) SWE_DATA_DPSI_DEPS, sizeof(double))) == NULL) {
    swed->eop_dpsi_loaded = ERR;
    return;
  }
  if ((swed->deps = (double *) calloc((size_t) SWE_DATA_DPSI_DEPS, sizeof(double))) == NULL) {
    swed->eop_dpsi_loaded = ERR;
    return;
  }
  swed->eop_tjd_beg_horizons = DPSI_DEPS_IAU1980_TJD0_HORIZONS;
  while (fgets(s, AS_MAXCH, fp) != NULL) {
    // lines with fewer than 10 fields are skipped, and the table ends at
    // SWE_DATA_DPSI_DEPS days (until 3.01.01 NULL pointers to atoi() and
    // a write past the table; T. van der Ham, 7-dec-2026, sec-13)
    if (swi_cutstr(s, " ", cpos, 16) < 10)
      continue;
    if ((iyear = atoi(cpos[0])) == 0) 
      continue;
    if (n >= SWE_DATA_DPSI_DEPS)
      break;
    mjd = atoi(cpos[3]);
    /* is file in one-day steps? */
    if (mjdsv > 0 && mjd - mjdsv != 1) {
      /* we cannot return error but we note it as follows: */
      swed->eop_dpsi_loaded = -2;
      fclose(fp);
      return;
    }
    if (n == 0)
      swed->eop_tjd_beg = mjd + TJDOFS;
    swed->dpsi[n] = atof(cpos[8]);
    swed->deps[n] = atof(cpos[9]);
/*    fprintf(stderr, "n=%d, tjd=%f, dpsi=%f, deps=%f\n", n, mjd + 2400000.5, swed.dpsi[n] * 1000, swed.deps[n] * 1000);exit(0);*/
    n++;
    mjdsv = mjd;
  }
  swed->eop_tjd_end = mjd + TJDOFS;
  swed->eop_dpsi_loaded = 1;
  fclose(fp);
  /* file finals.all may have some more data, and especially estimations 
   * for the near future */
  fp = swi_fopen(swed, -1, DPSI_DEPS_IAU1980_FILE_FINALS, swed->ephepath, NULL);
  if (fp == NULL) 
    return; /* return without error as existence of file is not mandatory */
  while (fgets(s, AS_MAXCH, fp) != NULL) {
    mjd = atoi(s + 7);
    if (mjd + TJDOFS <= swed->eop_tjd_end)
      continue;
    if (n >= SWE_DATA_DPSI_DEPS) {
      fclose(fp);
      return;
    }
    /* are data in one-day steps? */
    if (mjdsv > 0 && mjd - mjdsv != 1) {
      /* no error, as we do have data; however, if this file is usefull,
       * then swed.eop_dpsi_loaded will be set to 2 */
      swed->eop_dpsi_loaded = -3;
      fclose(fp);
      return;
    }
    /* dpsi, deps Bulletin B */
    dpsi = atof(s + 167);
    deps = atof(s + 178);
    if (dpsi == 0) {
      /* try dpsi, deps Bulletin A */
      dpsi = atof(s + 98);
      deps = atof(s + 118);
    }
    if (dpsi == 0) {
      swed->eop_dpsi_loaded = 2;
      /*printf("dpsi from %f to %f \n", swed.eop_tjd_beg, swed.eop_tjd_end);*/
      fclose(fp);
      return;
    }
    swed->eop_tjd_end = mjd + TJDOFS;
    swed->dpsi[n] = dpsi / 1000.0;
    swed->deps[n] = deps / 1000.0;
    /*fprintf(stderr, "tjd=%f, dpsi=%f, deps=%f\n", mjd + 2400000.5, swed.dpsi[n] * 1000, swed.deps[n] * 1000);*/
    n++;
    mjdsv = mjd;
  }
  swed->eop_dpsi_loaded = 2;
  fclose(fp);
}

/* sets jpl file name.
 * also closes the ephemeris files and deletes the computed positions (as
 * swe_close() does), so that swe_calc() won't return planet positions
 * previously computed from other ephemerides; the fixed star data stay */
void CALL_CONV swe_ctx_set_jpl_file(struct swe_data *swed, const char *fname)
{
  char *sp, s[AS_MAXCH];
  int retc;
  double ss[3];
  /* close all open files and delete all planetary data */
  swi_close_keep_topo_etc(swed);
  swi_init_swed_if_start(swed);
  /* if path is contained in fname, it is filled into the path variable */
  if (strlen(fname) >= AS_MAXCH) {
     strncpy(s, fname, AS_MAXCH - 1);
     s[AS_MAXCH - 1] = '\0';
  } else {
    strcpy(s, fname);
  }
  sp = strrchr(s, (int) *DIR_GLUE);
  if (sp == NULL) {
    sp = s;
  } else {
    sp = sp + 1;
  }
  if (strlen(sp) >= AS_MAXCH)
    sp[AS_MAXCH - 1] = '\0';
  strcpy(swed->jplfnam, sp);
  /* open ephemeris */
  retc = open_jpl_file(swed, ss, swed->jplfnam, swed->ephepath, NULL);
  if (retc == OK) {
    if (swed->jpldenum >= 403) {
      /*if (INCLUDE_CODE_FOR_DPSI_DEPS_IAU1980) */
	load_dpsi_deps(swed);
    }
  }
}

void CALL_CONV swe_set_jpl_file(const char *fname)
{
  swe_ctx_set_jpl_file(&swed, fname);
}


/* calculates obliquity of ecliptic and stores it together
 * with its date, sine, and cosine
 */
void swi_calc_epsilon(struct swe_data *swed, double tjd, int32 iflag, struct epsilon *e)
{
    e->teps = tjd;
    e->eps = swi_epsiln(swed, tjd, iflag);
    e->seps = sin(e->eps);
    e->ceps = cos(e->eps);
}

/* computes a main planet from any ephemeris, if it 
 * has not yet been computed for this date.
 * since a geocentric position requires the earth, the
 * earth's position will be computed as well. With SWISSEPH
 * files the barycentric sun will be done as well.
 *
 * tjd 		= julian day
 * ipli		= body number
 * epheflag	= which ephemeris? JPL, SWISSEPH
 * iflag	= other flags
 *
 * the geocentric apparent position of ipli (or whatever has
 * been specified in iflag) will be saved in
 * &swed.pldat[ipli].xreturn[];
 *
 * the barycentric position J2000
 * will be kept in 
 * &swed.pldat[ipli].x[];
 */
static int main_planet(struct swe_data *swed, double tjd, int ipli, int iplmoon, int32 epheflag, int32 iflag,
		       char *serr)
{
  int retc;
  if ((iflag & SEFLG_CENTER_BODY) 
    && ipli >= SE_MARS && ipli <= SE_PLUTO) {
    //ipli_com = ipli * 100 + 9099;
    /* jupiter center of body, relative to jupiter barycenter */
    retc = swi_sweph(swed, tjd, iplmoon, SEI_FILE_ANY_AST, iflag, NULL, DO_SAVE, NULL, serr);
    if (retc == ERR || retc == NOT_AVAILABLE) 
      return ERR;
  }
  switch(epheflag) {
    case SEFLG_JPLEPH:
      retc = jplplan(swed, tjd, ipli, iflag, DO_SAVE, NULL, NULL, NULL, serr);
      /* read error or corrupt file */
      if (retc == ERR) 
	return ERR;
      /* jpl ephemeris not on disk or date beyond ephemeris range */
      /* BEYOND_EPH_LIMITS: no Moshier fallback in SE3 (2026-11-19) */
      if (retc == NOT_AVAILABLE || retc == BEYOND_EPH_LIMITS) {
	return ERR;
      }
      /* geocentric, lighttime etc. */
      if (ipli == SEI_SUN) {
	retc = swi_app_pos_etc_sun(swed, iflag, serr)/**/;
      } else {
	retc = swi_app_pos_etc_plan(swed, ipli, iplmoon, iflag, serr);
      }
      if (retc == ERR)
	return ERR;
      /* t for light-time beyond ephemeris range */
      if (retc == NOT_AVAILABLE) {
	return ERR;
      }
      break;
    case SEFLG_SWIEPH:
      /* compute barycentric planet (+ earth, sun, moon) */
      retc = swi_sweplan(swed, tjd, ipli, SEI_FILE_PLANET, iflag, DO_SAVE, NULL, NULL, NULL, NULL, serr);
      if (retc == ERR)
	return ERR;
      /* if sweph file not found */
      if (retc == NOT_AVAILABLE) 
	return ERR;
      /* geocentric, lighttime etc. */
      if (ipli == SEI_SUN) {
	retc = swi_app_pos_etc_sun(swed, iflag, serr)/**/;
      } else {
	retc = swi_app_pos_etc_plan(swed, ipli, iplmoon, iflag, serr);
      }
      if (retc == ERR)
	return ERR;
      /* if sweph file for t(lighttime) not found */
      if (retc == NOT_AVAILABLE) 
	return ERR;
      break;
    default:
      break;
  } 
  return OK;
}

/* Computes a main planet from any ephemeris or returns
 * it again, if it has been computed before.
 * In barycentric equatorial position of the J2000 equinox.
 * The earth's position is computed as well. With SWISSEPH
 * and JPL ephemeris the barycentric sun is computed, too.
 *
 * tjd 		= julian day
 * ipli		= body number
 * epheflag	= which ephemeris? JPL, SWISSEPH
 * iflag	= other flags
 * xp, xe, xs, and xm are the pointers, where the program
 * either finds or stores (if not found) the barycentric 
 * positions of the following bodies:
 * xp		planet
 * xe		earth
 * xs		sun
 */
int swi_main_planet_bary(struct swe_data *swed, double tjd, int ipli, int32 epheflag, int32 iflag, AS_BOOL do_save,
		       double *xp, double *xe, double *xs, double *xm, 
		       char *serr)
{
  int retc;
  switch(epheflag) {
    case SEFLG_JPLEPH:
      retc = jplplan(swed, tjd, ipli, iflag, do_save, xp, xe, xs, serr);
      /* read error or corrupt file */
      if (retc == ERR || retc == BEYOND_EPH_LIMITS) 
	return retc;
      /* jpl ephemeris not on disk or date beyond ephemeris range */
      if (retc == NOT_AVAILABLE) {
	return ERR;
      }
      break;
    case SEFLG_SWIEPH:
      /* compute barycentric planet (+ earth, sun, moon) */
      retc = swi_sweplan(swed, tjd, ipli, SEI_FILE_PLANET, iflag, do_save, xp, xe, xs, xm, serr);
      if (retc == ERR)
	return ERR;
      /* if sweph file not found */
      if (retc == NOT_AVAILABLE) 
	return ERR;
      break;
    default:
      break;
  } 
  return OK;
}

/* SWISSEPH 
 * this routine computes heliocentric cartesian equatorial coordinates
 * of equinox 2000 of
 * geocentric moon
 * 
 * tjd 		julian date
 * iflag	flag
 * do_save	save J2000 position in save area pdp->x ?
 * xp		array of 6 doubles for lunar position and speed
 * serr		error string
 */
static int swemoon(struct swe_data *swed, double tjd, int32 iflag, AS_BOOL do_save, double *xpret, char *serr)
{
  int i, retc;
  struct plan_data *pdp = &swed->pldat[SEI_MOON];
  int32 speedf1, speedf2;
  double xx[6], *xp;
  if (do_save) {
    xp = pdp->x;
  } else {
    xp = xx;
  }
  /* if planet has already been computed for this date, return 
   * if speed flag has been turned on, recompute planet */
  speedf1 = pdp->xflgs & SEFLG_SPEED;
  speedf2 = iflag & SEFLG_SPEED;
  if (tjd == pdp->teval 
	&& pdp->iephe == SEFLG_SWIEPH
	&& (!speedf2 || speedf1)) {
    xp = pdp->x;
  } else {
    /* call sweph for moon */
    retc = swi_sweph(swed, tjd, SEI_MOON, SEI_FILE_PLANET, iflag, NULL, do_save, xp, serr);
    if (retc != OK)
      return(retc);
    if (do_save) {
      pdp->teval = tjd;
      pdp->xflgs = -1;
      pdp->iephe = SEFLG_SWIEPH;
    }
  }
  if (xpret != NULL)
    for (i = 0; i <= 5; i++)
      xpret[i] = xp[i];
  return(OK);
}

/* SWISSEPH 
 * this function computes 
 * 1. a barycentric planet 
 * plus, under certain conditions, 
 * 2. the barycentric sun, 
 * 3. the barycentric earth, and 
 * 4. the geocentric moon,
 * in barycentric cartesian equatorial coordinates J2000.
 *
 * these are the data needed for calculation of light-time etc.
 *
 * tjd 		julian date
 * ipli		SEI_ planet number
 * ifno		ephemeris file number
 * do_save	write new positions in save area
 * xp		array of 6 doubles for planet's position and velocity
 * xpe                                 earth's  
 * xps                                 sun's
 * xpm                                 moon's
 * serr		error string
 *
 * xp - xpm can be NULL. if do_save is TRUE, all of them can be NULL.
 * the positions will be written into the save area (swed.pldat[ipli].x)
 */
int swi_sweplan(struct swe_data *swed, double tjd, int ipli, int ifno, int32 iflag, AS_BOOL do_save,
		   double *xpret, double *xperet, double *xpsret, double *xpmret,
		   char *serr)
{
  int i, retc;
  int do_earth = FALSE, do_moon = FALSE, do_sunbary = FALSE;
  struct plan_data *pdp = &swed->pldat[ipli];
  struct plan_data *pebdp = &swed->pldat[SEI_EMB];
  struct plan_data *psbdp = &swed->pldat[SEI_SUNBARY];
  struct plan_data *pmdp = &swed->pldat[SEI_MOON];
  double xxp[6], xxm[6], xxs[6], xxe[6];
  double *xp, *xpe, *xpm, *xps;
  int32 speedf1, speedf2;
  /* xps (barycentric sun) may be necessary because some planets on sweph 
   * file are heliocentric, other ones are barycentric. without xps, 
   * the heliocentric ones cannot be returned barycentrically.
   */
  if (do_save || ipli == SEI_SUNBARY || (pdp->iflg & SEI_FLG_HELIO) 
    || xpsret != NULL || (iflag & SEFLG_HELCTR)) 
    do_sunbary = TRUE;
  if (do_save || ipli == SEI_EARTH || xperet != NULL)
    do_earth = TRUE;
  if (ipli == SEI_MOON) { 
    do_earth = TRUE;
    do_sunbary = TRUE;
  }
  if (do_save || ipli == SEI_MOON || ipli == SEI_EARTH || xperet != NULL || xpmret != NULL)
    do_moon = TRUE;
  if (do_save)  {
    xp = pdp->x;
    xpe = pebdp->x;
    xps = psbdp->x;
    xpm = pmdp->x;
  } else {
    xp = xxp;
    xpe = xxe;
    xps = xxs;
    xpm = xxm;
  }
  speedf2 = iflag & SEFLG_SPEED;
  /* barycentric sun */
  if (do_sunbary) {
    speedf1 = psbdp->xflgs & SEFLG_SPEED;
    /* if planet has already been computed for this date, return 
     * if speed flag has been turned on, recompute planet */
    if (tjd == psbdp->teval 
	  && psbdp->iephe == SEFLG_SWIEPH
	  && (!speedf2 || speedf1)) {
      for (i = 0; i <= 5; i++)
	xps[i] = psbdp->x[i];
    } else {
      retc = swi_sweph(swed, tjd, SEI_SUNBARY, SEI_FILE_PLANET, iflag, NULL, do_save, xps, serr);/**/
      if (retc != OK)
	return(retc);
    }
    if (xpsret != NULL)
      for (i = 0; i <= 5; i++)
	xpsret[i] = xps[i];
  }
  /* moon */
  if (do_moon) {
    speedf1 = pmdp->xflgs & SEFLG_SPEED;
    if (tjd == pmdp->teval 
	  && pmdp->iephe == SEFLG_SWIEPH
	  && (!speedf2 || speedf1)) {
      for (i = 0; i <= 5; i++)
	xpm[i] = pmdp->x[i];
    } else {
      retc = swi_sweph(swed, tjd, SEI_MOON, SEI_FILE_PLANET, iflag, NULL, do_save, xpm, serr);
      if (retc == ERR) 
	return(retc);
      /* if moon file doesn't exist */
      if (swed->fidat[SEI_FILE_PLANET].fptr == NULL) {
	return(ERR);
      }
    }
    if (xpmret != NULL)
      for (i = 0; i <= 5; i++)
	xpmret[i] = xpm[i];
  }
  /* barycentric earth */
  if (do_earth) {
    speedf1 = pebdp->xflgs & SEFLG_SPEED;
    if (tjd == pebdp->teval 
	  && pebdp->iephe == SEFLG_SWIEPH
	  && (!speedf2 || speedf1)) {
      for (i = 0; i <= 5; i++)
	xpe[i] = pebdp->x[i];
    } else {
      retc = swi_sweph(swed, tjd, SEI_EMB, SEI_FILE_PLANET, iflag, NULL, do_save, xpe, serr);
      if (retc != OK)
	return(retc);
      /* earth from emb and moon */
      swi_embofs(xpe, xpm);
      /* speed is needed, if
       * 1. true position is being computed before applying light-time etc.
       *    this is the position saved in pdp->x.
       *    in this case, speed is needed for light-time correction.
       * 2. the speed flag has been specified.
       */
      if (xpe == pebdp->x || (iflag & SEFLG_SPEED))
	swi_embofs(xpe+3, xpm+3);
    } 
    if (xperet != NULL)
      for (i = 0; i <= 5; i++)
	xperet[i] = xpe[i];
  } 
  if (ipli == SEI_MOON) {
    for (i = 0; i <= 5; i++)
      xp[i] = xpm[i];
  } else if (ipli == SEI_EARTH) {
    for (i = 0; i <= 5; i++)
      xp[i] = xpe[i];
  } else if (ipli == SEI_SUN) {
    for (i = 0; i <= 5; i++)
      xp[i] = xps[i];
  } else {
    /* planet */
    speedf1 = pdp->xflgs & SEFLG_SPEED;
    if (tjd == pdp->teval 
	  && pdp->iephe == SEFLG_SWIEPH
	  && (!speedf2 || speedf1)) {
      for (i = 0; i <= 5; i++)
	xp[i] = pdp->x[i];
      return(OK);
    } else {
      retc = swi_sweph(swed, tjd, ipli, ifno, iflag, NULL, do_save, xp, serr);
      if (retc != OK)
	return(retc);
      /* if planet is heliocentric, it must be transformed to barycentric */
      if (pdp->iflg & SEI_FLG_HELIO) {
	/* now barycentric planet */
	for (i = 0; i <= 2; i++) 
	  xp[i] += xps[i];
	if (do_save || (iflag & SEFLG_SPEED))
	  for (i = 3; i <= 5; i++) 
	    xp[i] += xps[i];
      }
    }
  }
  if (xpret != NULL)
    for (i = 0; i <= 5; i++)
      xpret[i] = xp[i];
  return(OK);
}

/* jpl ephemeris.
 * this function computes 
 * 1. a barycentric planet position
 * plus, under certain conditions,
 * 2. the barycentric sun, 
 * 3. the barycentric earth,
 * in barycentric cartesian equatorial coordinates J2000.

 * tjd		julian day
 * ipli		sweph internal planet number
 * do_save	write new positions in save area
 * xp		array of 6 doubles for planet's position and speed vectors
 * xpe		                       earth's
 * xps		                       sun's
 * serr		pointer to error string
 *
 * xp - xps can be NULL. if do_save is TRUE, all of them can be NULL.
 * the positions will be written into the save area (swed.pldat[ipli].x)
 */
static int jplplan(struct swe_data *swed, double tjd, int ipli, int32 iflag, AS_BOOL do_save,
		   double *xpret, double *xperet, double *xpsret, char *serr)
{
  int i, retc;
  AS_BOOL do_earth = FALSE, do_sunbary = FALSE;
  double ss[3];
  double xxp[6], xxe[6], xxs[6];
  double *xp, *xpe, *xps;
  int ictr = J_SBARY;
  struct plan_data *pdp = &swed->pldat[ipli];
  struct plan_data *pedp = &swed->pldat[SEI_EARTH];
  struct plan_data *psdp = &swed->pldat[SEI_SUNBARY];
  iflag = SEFLG_JPLEPH; /* currently not used, but this stops compiler warning */
  /* we assume Teph ~= TDB ~= TT. The maximum error is < 0.002 sec, 
   * corresponding to an ephemeris error < 0.001 arcsec for the moon */
  /* double tjd_tdb, T;
     T = (tjd - 2451545.0)/36525.0;
     tjd_tdb = tjd + (0.001657 * sin(628.3076 * T + 6.2401)
		+ 0.000022 * sin(575.3385 * T + 4.2970)
		+ 0.000014 * sin(1256.6152 * T + 6.1969)) / 8640.0;*/
  if (do_save) {
    xp = pdp->x;
    xpe = pedp->x;
    xps = psdp->x;
  } else {
    xp = xxp;
    xpe = xxe;
    xps = xxs;
  }
  if (do_save || ipli == SEI_EARTH || xperet != NULL 
    || (ipli == SEI_MOON)) /* && (iflag & (SEFLG_HELCTR | SEFLG_BARYCTR | SEFLG_NOABERR)))) */
    do_earth = TRUE;
  if (do_save || ipli == SEI_SUNBARY || xpsret != NULL 
    || (ipli == SEI_MOON)) /* && (iflag & (SEFLG_HELCTR | SEFLG_NOABERR)))) */
    do_sunbary = TRUE;
  if (ipli == SEI_MOON)
    ictr = J_EARTH;
  /* open ephemeris, if still closed */
  if (!swed->jpl_file_is_open) {
    retc = open_jpl_file(swed, ss, swed->jplfnam, swed->ephepath, serr);
    if (retc != OK)
      return (retc);
  }
  if (do_earth) {
    /* barycentric earth */
    if (tjd != pedp->teval || tjd == 0) {
      retc = swi_pleph(swed, tjd, J_EARTH, J_SBARY, xpe, serr);
      if (do_save) {
	pedp->teval = tjd;
	pedp->xflgs = -1;	/* new light-time etc. required */
	pedp->iephe = SEFLG_JPLEPH;
      }
      if (retc != OK) {
	swi_close_jpl_file(swed);
	swed->jpl_file_is_open = FALSE;
	return retc;
      }
    } else {
      xpe = pedp->x;
    }
    if (xperet != NULL)
      for (i = 0; i <= 5; i++)
	xperet[i] = xpe[i];
      
  } 
  if (do_sunbary) {
    /* barycentric sun */
    if (tjd != psdp->teval || tjd == 0) {
      retc = swi_pleph(swed, tjd, J_SUN, J_SBARY, xps, serr);
      if (do_save) {
	psdp->teval = tjd;
	psdp->xflgs = -1;
	psdp->iephe = SEFLG_JPLEPH;
      }
      if (retc != OK) {
	swi_close_jpl_file(swed);
	swed->jpl_file_is_open = FALSE;
	return retc;
      }
    } else {
      xps = psdp->x;
    }
    if (xpsret != NULL)
      for (i = 0; i <= 5; i++)
	xpsret[i] = xps[i];
  }
  /* earth is wanted */
  if (ipli == SEI_EARTH) {
    for (i = 0; i <= 5; i++)
      xp[i] = xpe[i];
  /* sunbary is wanted */
  } if (ipli == SEI_SUNBARY) {
    for (i = 0; i <= 5; i++)
      xp[i] = xps[i];
  /* other planet */
  } else {
    /* if planet already computed */
    if (tjd == pdp->teval && pdp->iephe == SEFLG_JPLEPH) {
      xp = pdp->x;
    } else {
      retc = swi_pleph(swed, tjd, pnoint2jpl[ipli], ictr, xp, serr);
      if (do_save) {
	pdp->teval = tjd;
	pdp->xflgs = -1;
	pdp->iephe = SEFLG_JPLEPH;
      }
      if (retc != OK) {
	swi_close_jpl_file(swed);
	swed->jpl_file_is_open = FALSE;
	return retc;
      }
    }
  }
  if (xpret != NULL)
    for (i = 0; i <= 5; i++)
      xpret[i] = xp[i];
  return (OK);
}

/* calculates the nutation matrix
 * nu		pointer to nutation data structure
 * oe		pointer to epsilon data structure
 */
static void nut_matrix(struct nut *nu, struct epsilon *oe) 
{
  double psi, eps;
  double sinpsi, cospsi, sineps, coseps, sineps0, coseps0;
  psi = nu->nutlo[0];
  eps = oe->eps + nu->nutlo[1];
  sinpsi = sin(psi);
  cospsi = cos(psi);
  sineps0 = oe->seps;
  coseps0 = oe->ceps;
  sineps = sin(eps);
  coseps = cos(eps);
  nu->matrix[0][0] = cospsi;
  nu->matrix[0][1] = sinpsi * coseps;
  nu->matrix[0][2] = sinpsi * sineps;
  nu->matrix[1][0] = -sinpsi * coseps0;
  nu->matrix[1][1] = cospsi * coseps * coseps0 + sineps * sineps0;
  nu->matrix[1][2] = cospsi * sineps * coseps0 - coseps * sineps0;
  nu->matrix[2][0] = -sinpsi * sineps0;
  nu->matrix[2][1] = cospsi * coseps * sineps0 - sineps * coseps0;
  nu->matrix[2][2] = cospsi * sineps * sineps0 + coseps * coseps0;
}

/* lunar osculating elements, i.e.
 * osculating node ('true' node) and
 * osculating apogee ('black moon', 'lilith').
 * tjd		julian day
 * ipl		body number, i.e. SEI_TRUE_NODE or SEI_OSCU_APOG
 * iflag	flags (which ephemeris, nutation, etc.)
 * serr		error string
 *
 * definitions and remarks:
 * the osculating node and the osculating apogee are defined
 * as the orbital elements of the momentary lunar orbit.
 * their advantage is that when the moon crosses the ecliptic,
 * it is really at the osculating node, and when it passes
 * its greatest distance from earth it is really at the
 * osculating apogee. with the mean elements this is not
 * the case. (some define the apogee as the second focus of 
 * the lunar ellipse. but, as seen from the geocenter, both 
 * points are in the same direction.)
 * problems:
 * the osculating apogee is given in the 'New International
 * Ephemerides' (Editions St. Michel) as the 'True Lilith'.
 * however, this name is misleading. this point is based on
 * the idea that the lunar orbit can be approximated by an
 * ellipse. 
 * arguments against this: 
 * 1. this procedure considers celestial motions as two body
 *    problems. this is quite good for planets, but not for
 *    the moon. the strong gravitational attraction of the sun 
 *    destroys the idea of an ellipse.
 * 2. the NIE 'True Lilith' has strong oscillations around the
 *    mean one with an amplitude of about 30 degrees. however,
 *    when the moon is in apogee, its distance from the mean
 *    apogee never exceeds 5 degrees.
 * besides, the computation of NIE is INACCURATE. the mistake 
 * reaches 20 arc minutes.
 * According to Santoni, the point was calculated using 'les 58
 * premiers termes correctifs au Perigee moyen' published by
 * Chapront and Chapront-Touze. And he adds: "Nous constatons
 * que meme en utilisant ces 58 termes CORRECTIFS, l'erreur peut
 * atteindre 0,5d!" (p. 13) We avoid this error, computing the
 * orbital elements directly from the position and the speed vector.
 *
 * how about the node? it is less problematic, because we
 * we needn't derive it from an orbital ellipse. we can say:
 * the axis of the osculating nodes is the intersection line of
 * the actual orbital plane of the moon and the plane of the 
 * ecliptic. or: the osculating nodes are the intersections of
 * the two great circles representing the momentary apparent 
 * orbit of the moon and the ecliptic. in this way they make
 * some sense. then, the nodes are really an axis, and they
 * have no geocentric distance. however, in this routine
 * we give a distance derived from the osculating ellipse.
 * the node could also be defined as the intersection axis
 * of the lunar orbital plane and the solar orbital plane,
 * which is not precisely identical to the ecliptic. this 
 * would make a difference of several arcseconds.
 *
 * is it possible to keep the idea of a continuously moving
 * apogee that is exact at the moment when the moon passes
 * its greatest distance from earth?
 * to achieve this, we would probably have to interpolate between 
 * the actual apogees. 
 * the nodes could also be computed by interpolation. the resulting
 * nodes would deviate from the so-called 'true node' by less than
 * 30 arc minutes.
 *
 * sidereal and j2000 true node are first computed for the ecliptic
 * of epoch and then precessed to ecliptic of t0(ayanamsa) or J2000.
 * there is another procedure that computes the node for the ecliptic
 * of t0(ayanamsa) or J2000. it is excluded by
 * #ifdef SID_TNODE_FROM_ECL_T0
 */ 
/* lunar_osc_elem(), part 1: three positions of the Moon with speed, for
 * tjd - speed_intv, tjd + speed_intv, tjd (only tjd without speed). Returns
 * ERR if lunar_osc_elem() must return ERR, else OK with the code of the
 * last computation in *retcp (until 3.01 part of lunar_osc_elem()). */
static int lunar_osc_positions(struct swe_data *swed, double tjd, int32 epheflag, int32 iflag, int istart, double xpos[3][6], double *speed_intv, int *retcp, char *serr)
{
  int i;
  int ipli = SEI_MOON;
  int retc = *retcp;
  double *xp;
  double t, dt;
  switch(epheflag) {
    case SEFLG_JPLEPH:
      (*speed_intv) = NODE_CALC_INTV;
      for (i = istart; i <= 2; i++) {
	if (i == 0) {
	  t = tjd - (*speed_intv);
        } else if (i == 1) {
	  t = tjd + (*speed_intv);
        } else  {
	  t = tjd;
	}
	xp = xpos[i];
	retc = jplplan(swed, t, ipli, iflag, NO_SAVE, xp, NULL, NULL, serr);
	/* read error or corrupt file */
	if (retc == ERR)
	  return(ERR);
	/* light-time-corrected moon for apparent node 
	 * this makes a difference of several milliarcseconds with
	 * the node and 0.1" with the apogee.
	 * the simple formual 'x[j] -= dt * speed' should not be 
	 * used here. the error would be greater than the advantage
	 * of computation speed. */
	if ((iflag & SEFLG_TRUEPOS) == 0 && retc >= OK) { 
	  dt = sqrt(square_sum(xpos[i])) * AUNIT / CLIGHT / 86400.0;     
	  retc = jplplan(swed, t-dt, ipli, iflag, NO_SAVE, xpos[i], NULL, NULL, serr);/**/
	  /* read error or corrupt file */
	  if (retc == ERR)
	    return(ERR);
        }
	/* jpl ephemeris not on disk, or date beyond ephemeris range */
	/* BEYOND_EPH_LIMITS: no Moshier fallback in SE3 (2026-11-19) */
	if (retc == NOT_AVAILABLE || retc == BEYOND_EPH_LIMITS) 
	  return ERR;
	/* precession and nutation etc. */
	retc = swi_plan_for_osc_elem(swed, iflag|SEFLG_SPEED, t, xpos[i]); /* retc is always ok */
      }
      break;
    case SEFLG_SWIEPH:
      (*speed_intv) = NODE_CALC_INTV;
      for (i = istart; i <= 2; i++) {
	if (i == 0) {
	  t = tjd - (*speed_intv);
        } else if (i == 1) {
	  t = tjd + (*speed_intv);
        } else  {
	  t = tjd;
	}
	retc = swemoon(swed, t, iflag | SEFLG_SPEED, NO_SAVE, xpos[i], serr);/**/
	if (retc == ERR)
	  return(ERR);
	/* light-time-corrected moon for apparent node (~ 0.006") */
	if ((iflag & SEFLG_TRUEPOS) == 0 && retc >= OK) { 
	  dt = sqrt(square_sum(xpos[i])) * AUNIT / CLIGHT / 86400.0;     
	  retc = swemoon(swed, t-dt, iflag | SEFLG_SPEED, NO_SAVE, xpos[i], serr);/**/
	  if (retc == ERR)
	    return(ERR);
        }
	if (retc == NOT_AVAILABLE) 
	  return ERR;
	/* precession and nutation etc. */
	retc = swi_plan_for_osc_elem(swed, iflag|SEFLG_SPEED, t, xpos[i]); /* retc is always ok */
      }
      break;
    default:
      break;
  } 
  *retcp = retc;
  return OK;
}

/* lunar_osc_elem(), part 2: three nodes (direction); position and speed of
 * the node are set by lunar_osc_apogee() (until 3.01 part of
 * lunar_osc_elem()) */
static void lunar_osc_node(double tjd, int32 epheflag, int istart, double xpos[3][6], double xx[3][6], struct plan_data *ndnp)
{
  int i, j;
  double fac, sgn;
  /* three nodes */
  for (i = istart; i <= 2; i++) {
    if (fabs(xpos[i][5]) < 1e-15)
      xpos[i][5] = 1e-15;
    fac = xpos[i][2] / xpos[i][5];
    sgn = xpos[i][5] / fabs(xpos[i][5]);
    for (j = 0; j <= 2; j++)
      xx[i][j] = (xpos[i][j] - fac * xpos[i][j+3]) * sgn;
  }
  /* now we have the correct direction of the node, the
   * intersection of the lunar plane and the ecliptic plane.
   * the distance is the distance of the point where the tangent
   * of the lunar motion penetrates the ecliptic plane.
   * this can be very large, e.g. j2415080.37372.
   * below, a new distance will be derived from the osculating 
   * ellipse. 
   */
  // position and speed of the node: lunar_osc_apogee(), with the distance
  // from the osculating ellipse and the speed as central difference (until
  // 3.02 also set here, the speed with the derivative at tjd + speed_intv,
  // and always overwritten there)
  ndnp->teval = tjd;
  ndnp->iephe = epheflag;
}

/* lunar_osc_elem(), part 3: three apogees, with the distance of the node
 * corrected from the osculating ellipse; position and speed of apogee and
 * node (until 3.01 part of lunar_osc_elem()) */
static void lunar_osc_apogee(struct swe_data *swed, double tjd, int32 epheflag, int32 iflag, int istart, double speed_intv, double xpos[3][6], double xx[3][6], struct plan_data *ndnp)
{
  int i, j;
  struct plan_data *ndap;
  double xxa[3][6], xnorm[6], r[6];
  double rxy, rxyz;
  double sinnode, cosnode, sinincl, cosincl, sinu, cosu, sinE, cosE;
  double uu, ny, sema, ecce, Gmsm, c2, v2, pp;
  ndap = &swed->nddat[SEI_OSCU_APOG];
  Gmsm = GEOGCONST * (1 + 1 / EARTH_MOON_MRAT) /AUNIT/AUNIT/AUNIT*86400.0*86400.0;
  /* three apogees */
  for (i = istart; i <= 2; i++) {
    /* node */
    rxy =  sqrt(xx[i][0] * xx[i][0] + xx[i][1] * xx[i][1]);
    cosnode = xx[i][0] / rxy;	
    sinnode = xx[i][1] / rxy;
    /* inclination */
    swi_cross_prod(xpos[i], xpos[i]+3, xnorm);
    rxy =  xnorm[0] * xnorm[0] + xnorm[1] * xnorm[1];
    c2 = (rxy + xnorm[2] * xnorm[2]);
    rxyz = sqrt(c2);
    rxy = sqrt(rxy);
    sinincl = rxy / rxyz;
    cosincl = sqrt(1 - sinincl * sinincl);
    /* argument of latitude */
    cosu = xpos[i][0] * cosnode + xpos[i][1] * sinnode;
    sinu = xpos[i][2] / sinincl;	
    uu = atan2(sinu, cosu);	
    /* semi-axis */
    rxyz = sqrt(square_sum(xpos[i]));
    v2 = square_sum((xpos[i]+3));
    sema = 1 / (2 / rxyz - v2 / Gmsm);	
    /* eccentricity */
    pp = c2 / Gmsm;
    ecce = sqrt(1 - pp / sema);	
    /* eccentric anomaly */
    cosE = 1 / ecce * (1 - rxyz / sema);	
    sinE = 1 / ecce / sqrt(sema * Gmsm) * dot_prod(xpos[i], (xpos[i]+3));
    /* true anomaly */
    ny = 2 * atan(sqrt((1+ecce)/(1-ecce)) * sinE / (1 + cosE));
    /* distance of apogee from ascending node */
    xxa[i][0] = swi_mod2PI(uu - ny + PI);
    xxa[i][1] = 0;			/* latitude */
    xxa[i][2] = sema * (1 + ecce);	/* distance */
    /* transformation to ecliptic coordinates */
    swi_polcart(xxa[i], xxa[i]);
    swi_coortrf2(xxa[i], xxa[i], -sinincl, cosincl);
    swi_cartpol(xxa[i], xxa[i]);
    /* adding node, we get apogee in ecl. coord. */
    xxa[i][0] += atan2(sinnode, cosnode);
    swi_polcart(xxa[i], xxa[i]);
    /* new distance of node from orbital ellipse:
     * true anomaly of node: */
    ny = swi_mod2PI(ny - uu);
    /* eccentric anomaly */
    cosE = cos(2 * atan(tan(ny / 2) / sqrt((1+ecce) / (1-ecce))));
    /* new distance */
    r[0] = sema * (1 - ecce * cosE);
    /* old node distance */
    r[1] = sqrt(square_sum(xx[i]));
    /* correct length of position vector */
    for (j = 0; j <= 2; j++)
      xx[i][j] *= r[0] / r[1];
  }
  /* save position and speed */
  for (i = 0; i <= 2; i++) {
    /* apogee */
    ndap->x[i] = xxa[2][i];
    if (iflag & SEFLG_SPEED) {
      ndap->x[i+3] = (xxa[1][i] - xxa[0][i]) / speed_intv / 2;
    } else {
      ndap->x[i+3] = 0;
    }
    ndap->teval = tjd;
    ndap->iephe = epheflag;
    /* node */
    ndnp->x[i] = xx[2][i];
    if (iflag & SEFLG_SPEED) {
      ndnp->x[i+3] = (xx[1][i] - xx[0][i]) / speed_intv / 2;/**/    
    } else {
      ndnp->x[i+3] = 0;
    }
  }
}

/* lunar_osc_elem(), part 4: polar and equatorial coordinates of the node
 * or the apogee ndp, sidereal and J2000 (until 3.01 the body of a loop in
 * lunar_osc_elem()) */
static int lunar_osc_coord(struct swe_data *swed, struct plan_data *ndp, double tjd, int32 iflag, struct epsilon *oe, char *serr)
{
  int i;
  double x[6], daya[2];
#ifdef SID_TNODE_FROM_ECL_T0
  struct sid_data *sip = &swed->sidd;
#endif
  memset((void *) ndp->xreturn, 0, 24 * sizeof(double));
  /* cartesian ecliptic */
  for (i = 0; i <= 5; i++) 
    ndp->xreturn[6+i] = ndp->x[i];
  /* polar ecliptic */
  swi_cartpol_sp(ndp->xreturn+6, ndp->xreturn);
  /* cartesian equatorial */
  swi_coortrf2(ndp->xreturn+6, ndp->xreturn+18, -oe->seps, oe->ceps);
  if (iflag & SEFLG_SPEED)
    swi_coortrf2(ndp->xreturn+9, ndp->xreturn+21, -oe->seps, oe->ceps);
#ifdef SID_TNODE_FROM_ECL_T0
  /* sideral: we return NORMAL equatorial coordinates, there are no
   * sidereal ones */
  if (iflag & SEFLG_SIDEREAL) {
    /* to J2000 */
    swi_precess(swed, ndp->xreturn+18, sip->t0, iflag, J_TO_J2000);
    if (iflag & SEFLG_SPEED)
	swi_precess_speed(swed, ndp->xreturn+21, sip->t0, iflag, J_TO_J2000);
    if (!(iflag & SEFLG_J2000)) {
	/* to tjd */
	swi_precess(swed, ndp->xreturn+18, tjd, iflag, J2000_TO_J);
	if (iflag & SEFLG_SPEED)
	  swi_precess_speed(swed, ndp->xreturn+21, tjd, iflag, J2000_TO_J);
    }
  }
#endif
  if (!(iflag & SEFLG_NONUT)) {
    swi_coortrf2(ndp->xreturn+18, ndp->xreturn+18, -swed->nut.snut, swed->nut.cnut);
    if (iflag & SEFLG_SPEED)
	swi_coortrf2(ndp->xreturn+21, ndp->xreturn+21, -swed->nut.snut, swed->nut.cnut);
  }
  if (iflag & SEFLG_SPEED)
    swi_equ_speed_obliquity_rate(swed, ndp->xreturn+18, oe, iflag);
  /* polar equatorial */
  swi_cartpol_sp(ndp->xreturn+18, ndp->xreturn+12);
  ndp->xflgs = iflag;
  ndp->iephe = iflag & SEFLG_EPHMASK;
#ifdef SID_TNODE_FROM_ECL_T0
  /* node and apogee are already referred to t0; 
   * nothing has to be done */
#else
  if (iflag & SEFLG_SIDEREAL) {
    /* node and apogee are referred to t; 
     * the ecliptic position must be transformed to t0 */
    /* rigorous algorithm */
    if ((swed->sidd.sid_mode & SE_SIDBIT_ECL_T0) 
      || (swed->sidd.sid_mode & SE_SIDBIT_SSY_PLANE)) {
	for (i = 0; i <= 5; i++)
	  x[i] = ndp->xreturn[18+i];
	/* remove nutation */
	if (!(iflag & SEFLG_NONUT))
	  swi_nutate(swed, x, iflag, TRUE);
	/* precess to J2000 */
	swi_precess(swed, x, tjd, iflag, J_TO_J2000);
	if (iflag & SEFLG_SPEED)
	  swi_precess_speed(swed, x, tjd, iflag, J_TO_J2000);
      if (swed->sidd.sid_mode & SE_SIDBIT_ECL_T0) {
	  swi_trop_ra2sid_lon(swed, x, ndp->xreturn+6, ndp->xreturn+18, iflag);
	  /* project onto solar system equator */
      } else if (swed->sidd.sid_mode & SE_SIDBIT_SSY_PLANE) {
        swi_trop_ra2sid_lon_sosy(swed, x, ndp->xreturn+6, iflag);
	}
	/* to polar */
	swi_cartpol_sp(ndp->xreturn+6, ndp->xreturn);
      swi_cartpol_sp(ndp->xreturn+18, ndp->xreturn+12);
    /* traditional algorithm;
     * this is a bit clumsy, but allows us to keep the
     * sidereal code together */
    } else {
	swi_cartpol_sp(ndp->xreturn+6, ndp->xreturn); 
	if (swi_get_ayanamsa_with_speed(swed, ndp->teval, iflag, daya, serr) == ERR)
	  return ERR;
	ndp->xreturn[0] -= daya[0] * DEGTORAD;
	ndp->xreturn[3] -= daya[1] * DEGTORAD;
	swi_polcart_sp(ndp->xreturn, ndp->xreturn+6); 
    }
  } else if (iflag & SEFLG_J2000) {
    /* node and apogee are referred to t; 
     * the ecliptic position must be transformed to J2000 */
    for (i = 0; i <= 5; i++)
      x[i] = ndp->xreturn[18+i];
    /* precess to J2000 */
    swi_precess(swed, x, tjd, iflag, J_TO_J2000);
    if (iflag & SEFLG_SPEED)
      swi_precess_speed(swed, x, tjd, iflag, J_TO_J2000);
    for (i = 0; i <= 5; i++)
      ndp->xreturn[18+i] = x[i];
    swi_cartpol_sp(ndp->xreturn+18, ndp->xreturn+12);
    swi_coortrf2(ndp->xreturn+18, ndp->xreturn+6, swed->oec2000.seps, swed->oec2000.ceps);
    if (iflag & SEFLG_SPEED)
      swi_coortrf2(ndp->xreturn+21, ndp->xreturn+9, swed->oec2000.seps, swed->oec2000.ceps);
    swi_cartpol_sp(ndp->xreturn+6, ndp->xreturn);
  }
#endif
  /********************** 
   * radians to degrees *
   **********************/
  /*if (!(iflag & SEFLG_RADIANS)) {*/
    for (i = 0; i < 2; i++) {
      ndp->xreturn[i] *= RADTODEG;	/* ecliptic */
      ndp->xreturn[i+3] *= RADTODEG;
      ndp->xreturn[i+12] *= RADTODEG;	/* equator */
      ndp->xreturn[i+15] *= RADTODEG;
    }
    ndp->xreturn[0] = swe_degnorm(ndp->xreturn[0]);
    ndp->xreturn[12] = swe_degnorm(ndp->xreturn[12]);
  /*}*/
  return OK;
}

static int lunar_osc_elem(struct swe_data *swed, double tjd, int ipl, int32 iflag, char *serr) 
{
  int j, istart;
  int32 epheflag = SEFLG_DEFAULTEPH; 
  int retc = ERR; 
  int32 flg1, flg2;
  struct plan_data *ndp, *ndnp;
  struct epsilon *oe;
  double speed_intv = NODE_CALC_INTV;	/* to silence gcc warning */
  double xpos[3][6], xx[3][6];
  int32 speedf1, speedf2;
#ifdef SID_TNODE_FROM_ECL_T0
  struct sid_data *sip = &swed->sidd;
  struct epsilon oectmp;
#endif
  oe = &swed->oec;
#ifdef SID_TNODE_FROM_ECL_T0
  if (iflag & SEFLG_SIDEREAL) {
    swi_calc_epsilon(swed, sip->t0, iflag, &oectmp);
    oe = &oectmp;
  } else if (iflag & SEFLG_J2000) {
    oe = &swed->oec2000;
  }
#endif
  ndp = &swed->nddat[ipl];
  /* if elements have already been computed for this date, return 
   * if speed flag has been turned on, recompute */
  flg1 = iflag & ~SEFLG_EQUATORIAL & ~SEFLG_XYZ;
  flg2 = ndp->xflgs & ~SEFLG_EQUATORIAL & ~SEFLG_XYZ;
  speedf1 = ndp->xflgs & SEFLG_SPEED;
  speedf2 = iflag & SEFLG_SPEED;
  if (tjd == ndp->teval 
	&& tjd != 0 
	&& flg1 == flg2
	&& (!speedf2 || speedf1)) {
    ndp->xflgs = iflag;
    ndp->iephe = iflag & SEFLG_EPHMASK;
    return OK;
  }
  /* the geocentric position vector and the speed vector of the
   * moon make up the lunar orbital plane. the position vector 
   * of the node is along the intersection line of the orbital 
   * plane and the plane of the ecliptic.
   * to calculate the osculating node, we need one lunar position
   * with speed.
   * to calculate the speed of the osculating node, we need 
   * three lunar positions and the speed of each of them.
   * this is relatively cheap, if the jpl-moon or the swisseph
   * moon is used. 
   * the same is also true for the osculating apogee: we need 
   * three lunar positions and speeds.
   */
  /*********************************************
   * now three lunar positions with speeds     * 
   *********************************************/
  if (iflag & SEFLG_SWIEPH) {
    epheflag = SEFLG_SWIEPH;
  } else if (iflag & SEFLG_JPLEPH) {
    epheflag = SEFLG_JPLEPH;
  }
  /* there may be a moon of wrong ephemeris in save area
   * force new computation: */
  swed->pldat[SEI_MOON].teval = 0;
  if (iflag & SEFLG_SPEED) {
    istart = 0;
  } else {
    istart = 2;
  }
  if (serr != NULL)
    *serr = '\0';
  three_positions:
  // three positions (since 3.02 in a function)
  if (lunar_osc_positions(swed, tjd, epheflag, iflag, istart, xpos, &speed_intv, &retc, serr) == ERR)
    return ERR;
  if (retc == NOT_AVAILABLE || retc == BEYOND_EPH_LIMITS)
    goto three_positions;
  /*********************************************
   * node with speed                           * 
   *********************************************/
  /* node is always needed, even if apogee is wanted */
  ndnp = &swed->nddat[SEI_TRUE_NODE];
  lunar_osc_node(tjd, epheflag, istart, xpos, xx, ndnp);
  /************************************************************
   * apogee with speed                                        * 
   * must be computed anyway to get the node's distance       *
   ************************************************************/
  lunar_osc_apogee(swed, tjd, epheflag, iflag, istart, speed_intv, xpos, xx, ndnp);
  /**********************************************************************
   * precession and nutation have already been taken into account
   * because the computation is on the basis of lunar positions
   * that have gone through swi_plan_for_osc_elem. 
   * light-time is already contained in lunar positions.
   * now compute polar and equatorial coordinates:
   **********************************************************************/
  for (j = 0; j <= 1; j++) {
    if (j == 0) {
      ndp = &swed->nddat[SEI_TRUE_NODE];
    } else {
      ndp = &swed->nddat[SEI_OSCU_APOG];
    }
    if (lunar_osc_coord(swed, ndp, tjd, iflag, oe, serr) == ERR)
      return ERR;
  }
  return OK;
}

/* lunar osculating elements, i.e.
 */ 
static int intp_apsides(struct swe_data *swed, double tjd, int ipl, int32 iflag, char *serr) 
{
  int i;
  int32 flg1, flg2;
  struct plan_data *ndp;
  struct epsilon *oe;
  struct nut *nut;
  double daya[2];
  double speed_intv = 0.1;
  double t, dt;
  double xpos[3][6], xx[6], x[6];
  int32 speedf1, speedf2;
  oe = &swed->oec;
  nut = &swed->nut;
  ndp = &swed->nddat[ipl];
  /* if same calculation was done before, return
   * if speed flag has been turned on, recompute */
  flg1 = iflag & ~SEFLG_EQUATORIAL & ~SEFLG_XYZ;
  flg2 = ndp->xflgs & ~SEFLG_EQUATORIAL & ~SEFLG_XYZ;
  speedf1 = ndp->xflgs & SEFLG_SPEED;
  speedf2 = iflag & SEFLG_SPEED;
  if (tjd == ndp->teval 
	&& tjd != 0 
	&& flg1 == flg2
	&& (!speedf2 || speedf1)) {
    ndp->xflgs = iflag;
    ndp->iephe = iflag; // iflag & SEFLG_MOSEPH;    ???
    return OK;
  }
  /*********************************************
   * now three apsides * 
   *********************************************/
  for (t = tjd - speed_intv, i = 0; i < 3; t += speed_intv, i++) {
    if (! (iflag & SEFLG_SPEED) && i != 1) continue;
    swi_intp_apsides(t, xpos[i], ipl);
  }
  /************************************************************
   * apsis with speed                                         * 
   ************************************************************/
  for (i = 0; i < 3; i++) {
    xx[i] = xpos[1][i];
    xx[i+3] = 0;
  }
  if (iflag & SEFLG_SPEED) {
    xx[3] = swe_difrad2n(xpos[2][0], xpos[0][0]) / speed_intv / 2.0;
    xx[4] = (xpos[2][1] - xpos[0][1]) / speed_intv / 2.0;
    xx[5] = (xpos[2][2] - xpos[0][2]) / speed_intv / 2.0;
  }
  memset((void *) ndp->xreturn, 0, 24 * sizeof(double));
  /* ecliptic polar to cartesian */
  swi_polcart_sp(xx, xx);
  /* light-time */
  if (!(iflag & SEFLG_TRUEPOS)) {
    dt = sqrt(square_sum(xx)) * AUNIT / CLIGHT / 86400.0;     
    for (i = 0; i <= 2; i++)
      xx[i] -= dt * xx[i+3];
  }
  for (i = 0; i <= 5; i++) 
    ndp->xreturn[i+6] = xx[i];
  /*printf("%.10f, %.10f, %.10f, %.10f\n", xx[0] /DEGTORAD, xx[1] / DEGTORAD, xx [2], xx[3] /DEGTORAD);*/
  /* equatorial cartesian */
  swi_coortrf2(ndp->xreturn+6, ndp->xreturn+18, -oe->seps, oe->ceps);
  if (iflag & SEFLG_SPEED)
    swi_coortrf2(ndp->xreturn+9, ndp->xreturn+21, -oe->seps, oe->ceps);
  ndp->teval = tjd;
  ndp->xflgs = iflag;
  ndp->iephe = iflag & SEFLG_EPHMASK;
  if (iflag & SEFLG_SIDEREAL) {
    /* apogee is referred to t; 
     * the ecliptic position must be transformed to t0 */
    /* rigorous algorithm */
    if ((swed->sidd.sid_mode & SE_SIDBIT_ECL_T0) 
	|| (swed->sidd.sid_mode & SE_SIDBIT_SSY_PLANE)) {
      for (i = 0; i <= 5; i++)
	x[i] = ndp->xreturn[18+i];
      /* precess to J2000 */
      swi_precess(swed, x, tjd, iflag, J_TO_J2000);
      if (iflag & SEFLG_SPEED)
	swi_precess_speed(swed, x, tjd, iflag, J_TO_J2000);
      if (swed->sidd.sid_mode & SE_SIDBIT_ECL_T0) {
	swi_trop_ra2sid_lon(swed, x, ndp->xreturn+6, ndp->xreturn+18, iflag);
      /* project onto solar system equator */
      } else if (swed->sidd.sid_mode & SE_SIDBIT_SSY_PLANE) {
	swi_trop_ra2sid_lon_sosy(swed, x, ndp->xreturn+6, iflag);
      }
      /* to polar */
      swi_cartpol_sp(ndp->xreturn+6, ndp->xreturn);
      swi_cartpol_sp(ndp->xreturn+18, ndp->xreturn+12);
    } else {
    /* traditional algorithm */
      swi_cartpol_sp(ndp->xreturn+6, ndp->xreturn); 
      if (swi_get_ayanamsa_with_speed(swed, ndp->teval, iflag, daya, serr) == ERR)
        return ERR;
      ndp->xreturn[0] -= daya[0] * DEGTORAD;
      ndp->xreturn[3] -= daya[1] * DEGTORAD;
      swi_polcart_sp(ndp->xreturn, ndp->xreturn+6); 
      swi_cartpol_sp(ndp->xreturn+18, ndp->xreturn+12);
    }
  } else if (iflag & SEFLG_J2000) {
    /* node and apogee are referred to t; 
     * the ecliptic position must be transformed to J2000 */
    for (i = 0; i <= 5; i++)
      x[i] = ndp->xreturn[18+i];
    /* precess to J2000 */
    swi_precess(swed, x, tjd, iflag, J_TO_J2000);
    if (iflag & SEFLG_SPEED)
      swi_precess_speed(swed, x, tjd, iflag, J_TO_J2000);
    for (i = 0; i <= 5; i++)
      ndp->xreturn[18+i] = x[i];
    swi_cartpol_sp(ndp->xreturn+18, ndp->xreturn+12);
    swi_coortrf2(ndp->xreturn+18, ndp->xreturn+6, swed->oec2000.seps, swed->oec2000.ceps);
    if (iflag & SEFLG_SPEED)
      swi_coortrf2(ndp->xreturn+21, ndp->xreturn+9, swed->oec2000.seps, swed->oec2000.ceps);
    swi_cartpol_sp(ndp->xreturn+6, ndp->xreturn);
  } else {
    /* tropical ecliptic positions */
    /* precession has already been taken into account, but not nutation */
    if (!(iflag & SEFLG_NONUT)) {
      swi_nutate(swed, ndp->xreturn+18, iflag, FALSE);
    }
    /* equatorial polar */
    swi_cartpol_sp(ndp->xreturn+18, ndp->xreturn+12);
    /* ecliptic cartesian */
    swi_coortrf2(ndp->xreturn+18, ndp->xreturn+6, oe->seps, oe->ceps);
    if (iflag & SEFLG_SPEED)
      swi_coortrf2(ndp->xreturn+21, ndp->xreturn+9, oe->seps, oe->ceps);
    if (!(iflag & SEFLG_NONUT)) {
      swi_coortrf2(ndp->xreturn+6, ndp->xreturn+6, nut->snut, nut->cnut);
      if (iflag & SEFLG_SPEED)
	swi_coortrf2(ndp->xreturn+9, ndp->xreturn+9, nut->snut, nut->cnut);
    }
    /* ecliptic polar */
    swi_cartpol_sp(ndp->xreturn+6, ndp->xreturn);
  }
  /********************** 
   * radians to degrees *
   **********************/
  /*if (!(iflag & SEFLG_RADIANS)) {*/
  for (i = 0; i < 2; i++) {
    ndp->xreturn[i] *= RADTODEG;		/* ecliptic */
    ndp->xreturn[i+3] *= RADTODEG;
    ndp->xreturn[i+12] *= RADTODEG;	/* equator */
    ndp->xreturn[i+15] *= RADTODEG;
  }
  ndp->xreturn[0] = swe_degnorm(ndp->xreturn[0]);
  ndp->xreturn[12] = swe_degnorm(ndp->xreturn[12]);
  /*}*/
  return OK;
}

/* transforms the position of the moon in a way we can use it
 * for calculation of osculating node and apogee:
 * precession and nutation (attention to speed vector!)
 * according to flags
 * iflag	flags
 * tjd          time for which the element is computed
 *              i.e. date of ecliptic
 * xx           array equatorial cartesian position and speed
 * serr         error string
 */
int swi_plan_for_osc_elem(struct swe_data *swed, int32 iflag, double tjd, double *xx)
{
  int i;
  double x[6];
  struct nut nuttmp;
  struct nut *nutp = &nuttmp;	/* dummy assign, to silence gcc warning */
  struct epsilon *oe = &swed->oec;
  struct epsilon oectmp;
  /* ICRS to J2000 */
  if (!(iflag & SEFLG_ICRS) && swi_get_denum(swed, SEI_SUN, iflag) >= 403) {
    swi_bias(swed, xx, tjd, iflag, FALSE);
  }/**/
  /************************************************
   * precession, equator 2000 -> equator of date  *
   * attention: speed vector has to be rotated,   *
   * but daily precession 0.137" may not be added!*/
#ifdef SID_TNODE_FROM_ECL_T0
  struct sid_data *sip = &swed->sidd;
  /* For sidereal calculation we need node refered*
   * to ecliptic of t0 of ayanamsa                *
   ************************************************/
  if (iflag & SEFLG_SIDEREAL) {
    tjd = sip->t0;
    swi_precess(swed, xx, tjd, iflag, J2000_TO_J);
    swi_precess(swed, xx+3, tjd, iflag, J2000_TO_J); 
    swi_calc_epsilon(swed, tjd, iflag, &oectmp);
    oe = &oectmp;
  } else if (!(iflag & SEFLG_J2000)) {
#endif
    swi_precess(swed, xx, tjd, iflag, J2000_TO_J);
    swi_precess(swed, xx+3, tjd, iflag, J2000_TO_J); 
    /* epsilon */
    if (tjd == swed->oec.teps) {
      oe = &swed->oec;
    } else if (tjd == J2000) {
      oe = &swed->oec2000;
    } else {
      swi_calc_epsilon(swed, tjd, iflag, &oectmp);
      oe = &oectmp;
    }
#ifdef SID_TNODE_FROM_ECL_T0
  } else {	/* if SEFLG_J2000 */
    oe = &swed->oec2000;
  }
#endif
  /************************************************
   * nutation                                     *
   * again: speed vector must be rotated, but not *
   * added 'speed' of nutation                    *
   ************************************************/
  if (!(iflag & SEFLG_NONUT)) {
    if (tjd == swed->nut.tnut) {
      nutp = &swed->nut;
    } else if (tjd == J2000) {
      nutp = &swed->nut2000;
    } else if (tjd == swed->nutv.tnut) {
      nutp = &swed->nutv;
    } else {
      nutp = &nuttmp;
      swi_nutation(swed, tjd, iflag, nutp->nutlo);
      nutp->tnut = tjd;
      nutp->snut = sin(nutp->nutlo[1]);
      nutp->cnut = cos(nutp->nutlo[1]);
      nut_matrix(nutp, oe);
    }
    for (i = 0; i <= 2; i++) {
      x[i] = xx[0] * nutp->matrix[0][i] + 
	     xx[1] * nutp->matrix[1][i] + 
	     xx[2] * nutp->matrix[2][i];
    }
    /* speed:
     * rotation only */
    for (i = 0; i <= 2; i++) {
      x[i+3] = xx[3] * nutp->matrix[0][i] + 
	       xx[4] * nutp->matrix[1][i] + 
	       xx[5] * nutp->matrix[2][i];
    }
    for (i = 0; i <= 5; i++) 
      xx[i] = x[i];
  }
  /************************************************
   * transformation to ecliptic                   *
   ************************************************/
  swi_coortrf2(xx, xx, oe->seps, oe->ceps);
  swi_coortrf2(xx+3, xx+3, oe->seps, oe->ceps);
#ifdef SID_TNODE_FROM_ECL_T0
  if (iflag & SEFLG_SIDEREAL) {
    /* subtract ayan_t0 */
    swi_cartpol_sp(xx, xx);
    xx[0] -= sip->ayan_t0;
    swi_polcart_sp(xx, xx);
  } else 
#endif
  if (!(iflag & SEFLG_NONUT)) {
    swi_coortrf2(xx, xx, nutp->snut, nutp->cnut);
    swi_coortrf2(xx+3, xx+3, nutp->snut, nutp->cnut);
  }
  return(OK);
}

static void denormalize_positions(double *x0, double *x1, double *x2) 
{
  int i;
  /* x*[0] = ecliptic longitude, x*[12] = rectascension */
  for (i = 0; i <= 12; i += 12) {
    if (x1[i] - x0[i] < -180)
      x0[i] -= 360;
    if (x1[i] - x0[i] > 180)
      x0[i] += 360;
    if (x1[i] - x2[i] < -180)
      x2[i] -= 360;
    if (x1[i] - x2[i] > 180)
      x2[i] += 360;
  }
}

static void calc_speed(double *x0, double *x1, double *x2, double dt)
{
  int i, j, k;
  double b;
  for (j = 0; j <= 18; j += 6) {
    for (i = 0; i < 3; i++) {
      k = j + i;
      /* derivative at the middle point x1 of the parabola through x0, x1,
       * x2 (until 27-nov-2026 (2 * a + b) / dt with a = (x2 + x0) / 2 - x1,
       * the derivative at x2: for the topocentric Moon up to 1.3e-3 deg/day off) */
      b = (x2[k] - x0[k]) / 2;
      x1[k+3] = b / dt;
    }
  }
}

void swi_check_ecliptic(struct swe_data *swed, double tjd, int32 iflag)
{
  /* the obliquity depends on SEFLG_JPLHOR, SEFLG_JPLHOR_APPROX; recompute if they change */
  int32 hor = iflag & (SEFLG_JPLHOR | SEFLG_JPLHOR_APPROX);
  if (hor != swed->ecl_hor_save) {
    swed->oec.teps = 0;
    swed->oec2000.teps = 0;
    swed->ecl_hor_save = hor;
  }
  if (swed->oec2000.teps != J2000) {
    swi_calc_epsilon(swed, J2000, iflag, &swed->oec2000);
  }
  if (tjd == J2000) {
    swed->oec.teps = swed->oec2000.teps;
    swed->oec.eps = swed->oec2000.eps;
    swed->oec.seps = swed->oec2000.seps;
    swed->oec.ceps = swed->oec2000.ceps;
    return;
  }
  if (swed->oec.teps != tjd || tjd == 0) {
    swi_calc_epsilon(swed, tjd, iflag, &swed->oec);
  }
}

/* computes nutation, if it is wanted and has not yet been computed.
 * if speed flag has been turned on since last computation, 
 * nutation is recomputed */
void swi_check_nutation(struct swe_data *swed, double tjd, int32 iflag)
{
  int32 speedf1, speedf2;
  double t;
  /* nutation depends on SEFLG_JPLHOR, SEFLG_JPLHOR_APPROX; recompute if they change */
  int32 hor = iflag & (SEFLG_JPLHOR | SEFLG_JPLHOR_APPROX);
  if (hor != swed->nut_hor_save) {
    swed->nut.tnut = 0;
    swed->nut_hor_save = hor;
  }
  speedf1 = swed->nutflag & SEFLG_SPEED;
  speedf2 = iflag & SEFLG_SPEED;
  if (!(iflag & SEFLG_NONUT)
	&& (tjd != swed->nut.tnut || tjd == 0
	|| (!speedf1 && speedf2))) {
    swi_nutation(swed, tjd, iflag, swed->nut.nutlo);
    swed->nut.tnut = tjd;
    swed->nut.snut = sin(swed->nut.nutlo[1]);
    swed->nut.cnut = cos(swed->nut.nutlo[1]);
    swed->nutflag = iflag;
    nut_matrix(&swed->nut, &swed->oec);
    if (iflag & SEFLG_SPEED) {
      /* once more for 'speed' of nutation, which is needed for 
       * planetary speeds */
      t = tjd - NUT_SPEED_INTV;
      swi_nutation(swed, t, iflag, swed->nutv.nutlo);
      swed->nutv.tnut = t;
      swed->nutv.snut = sin(swed->nutv.nutlo[1]);
      swed->nutv.cnut = cos(swed->nutv.nutlo[1]);
      nut_matrix(&swed->nutv, &swed->oec);
    } 
  } 
} 

/* function
 * - corrects nonsensical iflags
 * - completes incomplete iflags
 */
int32 swi_plaus_iflag(struct swe_data *swed, int32 iflag, int32 ipl, double tjd, char *serr)
{
  int32 epheflag = 0;
  int jplhor_model = swed->astro_models[SE_MODEL_JPLHOR_MODE];
  int jplhora_model = swed->astro_models[SE_MODEL_JPLHORA_MODE];
  if (jplhor_model == 0) jplhor_model = SEMOD_JPLHOR_DEFAULT;
  if (jplhora_model == 0) jplhora_model = SEMOD_JPLHORA_DEFAULT;
  /* either Horizons mode or simplified Horizons mode, not both */
  if (iflag & SEFLG_JPLHOR)
    iflag &= ~SEFLG_JPLHOR_APPROX;
  /* if topocentric bit, turn helio- and barycentric bits off;
   */
  if (iflag & SEFLG_TOPOCTR) {
    iflag = iflag & ~(SEFLG_HELCTR | SEFLG_BARYCTR); 
  }
  /* if barycentric bit, turn heliocentric bit off */
  if (iflag & SEFLG_BARYCTR) 
    iflag = iflag & ~(SEFLG_HELCTR); 
  if (iflag & SEFLG_HELCTR) 
    iflag = iflag & ~(SEFLG_BARYCTR); 
  /* if heliocentric or barycentric bit, turn light deflection off.
   * Aberration is turned off too, except for heliocentric positions of
   * the Moon (app_pos_etc_moon()), the planets Mercury - Pluto, the Earth
   * and the asteroids (app_pos_etc_plan()): there the
   * observer is the center of the Sun, and its velocity relative to the
   * solar system barycenter (up to ca. 15 m/s, i.e. ca. 0.01") causes an
   * aberration. (Earth and asteroids since 29-nov-2026, Dieter: "please
   * do so"; planetary moons and centers of body not.)
   */
  if (iflag & (SEFLG_HELCTR|SEFLG_BARYCTR)) {
    iflag |= SEFLG_NOGDEFL; /*iflag |= SEFLG_TRUEPOS;*/
    if (!((iflag & SEFLG_HELCTR)
        && (ipl == SE_MOON || (ipl >= SE_MERCURY && ipl <= SE_PLUTO)
          || ipl == SE_EARTH || (ipl >= SE_CHIRON && ipl <= SE_VESTA)
          || ipl > SE_AST_OFFSET)))
      iflag |= SEFLG_NOABERR;
  }
  /* if no_precession bit is set, set also no_nutation bit */
  if (iflag & SEFLG_J2000)
    iflag |= SEFLG_NONUT;
  /* if sidereal bit is set, set also no_nutation bit *
   * also turn JPL Horizons mode off */
  if (iflag & SEFLG_SIDEREAL) {
    iflag |= SEFLG_NONUT;
    iflag = iflag & ~(SEFLG_JPLHOR | SEFLG_JPLHOR_APPROX);
  }
  /* if truepos is set, turn off grav. defl. and aberration */
  if (iflag & SEFLG_TRUEPOS)
    iflag |= (SEFLG_NOGDEFL | SEFLG_NOABERR);
  /* the old Moshier flag (value 4 in SE2): Swiss Ephemeris, bit removed */
  iflag &= ~SEFLG_MOSEPH_SE2;
  if (iflag & SEFLG_SWIEPH)
    epheflag = SEFLG_SWIEPH;
  if (iflag & SEFLG_JPLEPH)
    epheflag = SEFLG_JPLEPH;
  if (epheflag == 0)
    epheflag = SEFLG_DEFAULTEPH;
  iflag = (iflag & ~SEFLG_EPHMASK) | epheflag;
  /* SEFLG_JPLHOR and SEFLG_JPLHOR_APPROX only with the JPL file: they are
   * test features for comparisons with JPL Horizons. If they are removed,
   * a warning is returned in serr. */
  if (!(epheflag & SEFLG_JPLEPH)) {
    if ((iflag & (SEFLG_JPLHOR | SEFLG_JPLHOR_APPROX)) && serr != NULL)
      strcpy(serr, "JPL Horizons mode (SEFLG_JPLHOR, SEFLG_JPLHOR_APPROX) only with the JPL file; ignored");
    iflag = iflag & ~(SEFLG_JPLHOR | SEFLG_JPLHOR_APPROX);
  }
  /* planets that have no JPL Horizons mode */
  if (ipl == SE_OSCU_APOG || ipl == SE_TRUE_NODE 
      || ipl == SE_MEAN_APOG || ipl == SE_MEAN_NODE
      || ipl == SE_INTP_APOG || ipl == SE_INTP_PERG) 
    iflag = iflag & ~(SEFLG_JPLHOR | SEFLG_JPLHOR_APPROX);
  if (ipl >= SE_FICT_OFFSET && ipl <= SE_FICT_MAX)
    iflag = iflag & ~(SEFLG_JPLHOR | SEFLG_JPLHOR_APPROX);
  /* SEFLG_JPLHOR requires SEFLG_ICRS, if calculated with * precession/nutation IAU 1980 and corrections dpsi, deps */
  if (iflag & SEFLG_JPLHOR) {
    if (swed->eop_dpsi_loaded <= 0) {
      if (serr != NULL) {
	switch (swed->eop_dpsi_loaded) {
	  case 0:
	    strcpy(serr, "you did not call swe_set_jpl_file(); default to SEFLG_JPLHOR_APPROX");
	    break;
	  case -1:
	    strcpy(serr, "file eop_1962_today.txt not found; default to SEFLG_JPLHOR_APPROX");
	    break;
	  case -2:
	    strcpy(serr, "file eop_1962_today.txt corrupt; default to SEFLG_JPLHOR_APPROX");
	    break;
	  case -3:
	    strcpy(serr, "file eop_finals.txt corrupt; default to SEFLG_JPLHOR_APPROX");
	    break;
	}
      }
      iflag &= ~SEFLG_JPLHOR;
      iflag |= SEFLG_JPLHOR_APPROX;
    }
  }
  if (iflag & SEFLG_JPLHOR) 
    iflag |= SEFLG_ICRS;
  if ((iflag & SEFLG_JPLHOR_APPROX) && jplhora_model == SEMOD_JPLHORA_2)
    iflag |= SEFLG_ICRS;
  return iflag;
}


/* set geographic position and altitude of observer */
void CALL_CONV swe_ctx_set_topo(struct swe_data *swed, double geolon, double geolat, double geoalt)
{
  swi_init_swed_if_start(swed);
  if (swed->geopos_is_set == TRUE
    && swed->topd.geolon == geolon
    && swed->topd.geolat == geolat
    && swed->topd.geoalt == geoalt) {
    return;
  }
  swed->topd.geolon = geolon;
  swed->topd.geolat = geolat;
  swed->topd.geoalt = geoalt;
  swed->geopos_is_set = TRUE;
  /* to force new calculation of observer position vector */
  swed->topd.teval = 0;
  /* to force new calculation of light-time etc. 
   */
  swi_force_app_pos_etc(swed);
}

void CALL_CONV swe_set_topo(double geolon, double geolat, double geoalt)
{
  swe_ctx_set_topo(&swed, geolon, geolat, geoalt);
}

/* the functions that compute for a place of their own (geopos: eclipses,
 * occultations, rise and set, Gauquelin sectors, heliacal events) set it
 * with swe_ctx_set_topo() for their calculations; since 3.01.00 they keep the
 * geographic position of the caller: swi_topo_save() at the start,
 * swi_topo_restore() at the end. Until 3.00.0x, topocentric positions
 * referred to the place of the last such call. */
void swi_topo_save(struct swe_data *swed, struct topo_save *ts)
{
  ts->geolon = swed->topd.geolon;
  ts->geolat = swed->topd.geolat;
  ts->geoalt = swed->topd.geoalt;
  ts->is_set = swed->geopos_is_set;
}

void swi_topo_restore(struct swe_data *swed, struct topo_save *ts)
{
  if (ts->is_set) {
    swe_ctx_set_topo(swed, ts->geolon, ts->geolat, ts->geoalt);
    return;
  }
  /* no position was set before the call */
  if (!swed->geopos_is_set
    && swed->topd.geolon == ts->geolon
    && swed->topd.geolat == ts->geolat
    && swed->topd.geoalt == ts->geoalt)
    return;
  swed->topd.geolon = ts->geolon;
  swed->topd.geolat = ts->geolat;
  swed->topd.geoalt = ts->geoalt;
  swed->geopos_is_set = FALSE;
  swed->topd.teval = 0;
  swi_force_app_pos_etc(swed);
}

void swi_force_app_pos_etc(struct swe_data *swed)
{
  int i;
  for (i = 0; i < SEI_NPLANETS; i++)
    swed->pldat[i].xflgs = -1;
  for (i = 0; i < SEI_NNODE_ETC; i++)
    swed->nddat[i].xflgs = -1;
  for (i = 0; i <= SE_NPLANETS; i++) { // "=" because save area for asteroids > SE_AST_OFFSET is at i == SE_NPLANETS
    swed->savedat[i].tsave = 0;
    swed->savedat[i].iflgsave = -1;
  }
}

int swi_get_observer(struct swe_data *swed, double tjd, int32 iflag, 
	AS_BOOL do_save, double *xobs, char *serr)
{
  int i;
  double sidt, delt, tjd_ut, eps, epsm, nut, nutlo[2];
  double ce, se, cn, sn, y, z;
  double f = EARTH_OBLATENESS;
  double re = EARTH_RADIUS; 
  double cosfi, sinfi, cc, ss, cosl, sinl, h;
  if (!swed->geopos_is_set) {
    if (serr != NULL)
      strcpy(serr, "geographic position has not been set");
    return ERR;
  }
  /* geocentric position of observer depends on sidereal time,
   * which depends on UT. 
   * compute UT from ET. this UT will be slightly different
   * from the user's UT, but this difference is extremely small.
   */
  delt = swe_ctx_deltat_ex(swed, tjd, iflag, serr);
  tjd_ut = tjd - delt;
  /* the observer is fixed to the true pole and the true equator: apparent
   * sidereal time and true obliquity, also with SEFLG_NONUT; the vector is
   * rotated to the mean equator of date below (until 27-nov-2026 mean
   * sidereal time on the mean equator, which misplaced the observer by up to
   * the nutation, 9 arcsec, and the topocentric Moon by up to 0.16 arcsec) */
  epsm = swi_epsiln(swed, tjd, iflag);
  swi_nutation(swed, tjd, iflag & ~SEFLG_NONUT, nutlo);
  eps = epsm + nutlo[1];
  nut = nutlo[0];
  sidt = swe_ctx_sidtime0(swed, tjd_ut, eps * RADTODEG, nut * RADTODEG);
  sidt *= 15;	/* in degrees */
  /* length of position and speed vectors;
   * The height above sea level must be taken into account.
   * With the moon, an altitude of 3000 m makes a difference 
   * of about 2 arc seconds.
   * Topographic maps usually indicate the orthometric height
   * based on the geoid. GPS, depending on the device, could 
   * indicate either ellipsoidal or geoidal heights.
   * However, the Swiss Ephemeris functions (as also Horizons) 
   * require ellipsoidal heights as input values.
   * (The geoid, which is defined by the average sea level, 
   * i.e. by all points of same gravitational potential, 
   * is of irregular shape and is not considered here.
   * The rotational ellipsoid is an approximation to the shape
   * of the earth that can be handled easily in maths.) 
   * The difference between the geoid and the ellipsoid is between 
   * +85 and -105 m, depending on the geographic location.
   * The resulting error in position is roughly 0.1 arcsec 
   * with the Moon and a lot smaller with the planets.
   */
  cosfi = cos(swed->topd.geolat * DEGTORAD);
  sinfi = sin(swed->topd.geolat * DEGTORAD);
  cc= 1 / sqrt(cosfi * cosfi + (1-f) * (1-f) * sinfi * sinfi); 
  ss= (1-f) * (1-f) * cc; 
  /* add sidereal time */
  cosl = cos((swed->topd.geolon + sidt) * DEGTORAD);
  sinl = sin((swed->topd.geolon + sidt) * DEGTORAD);
  h = swed->topd.geoalt;
  xobs[0] = (re * cc + h) * cosfi * cosl;
  xobs[1] = (re * cc + h) * cosfi * sinl;
  xobs[2] = (re * ss + h) * sinfi;
  /* polar coordinates */
  swi_cartpol(xobs, xobs);
  /* speed */
  xobs[3] = EARTH_ROT_SPEED;		
  xobs[4] = xobs[5] = 0;
  swi_polcart_sp(xobs, xobs);
  /* to AUNIT */
  for (i = 0; i <= 5; i++)
    xobs[i] /= AUNIT;
  /* true equator of date -> mean equator of date (inverse nutation matrix):
   * to the true ecliptic, longitude - nutation, to the mean equator */
  for (i = 0; i <= 3; i += 3) {
    ce = cos(eps); se = sin(eps);
    y = xobs[i+1] * ce + xobs[i+2] * se; z = -xobs[i+1] * se + xobs[i+2] * ce;
    xobs[i+1] = y; xobs[i+2] = z;
    cn = cos(nut); sn = sin(nut);
    y = xobs[i+0] * cn + xobs[i+1] * sn; z = -xobs[i+0] * sn + xobs[i+1] * cn;
    xobs[i+0] = y; xobs[i+1] = z;
    ce = cos(-epsm); se = sin(-epsm);
    y = xobs[i+1] * ce + xobs[i+2] * se; z = -xobs[i+1] * se + xobs[i+2] * ce;
    xobs[i+1] = y; xobs[i+2] = z;
  }
  /* precess to J2000 */
  swi_precess(swed, xobs, tjd, iflag, J_TO_J2000);
  /*if (iflag & SEFLG_SPEED)*/
    swi_precess_speed(swed, xobs, tjd, iflag, J_TO_J2000);
  /* J2000 to ICRS: the observer is added to positions in the ICRS, which
   * get the frame bias only afterwards (app_pos_etc_*, "ICRS to J2000");
   * neglected until 27-nov-2026: up to 0.7 m, topocentric Moon 0.4 mas */
  if (!(iflag & SEFLG_ICRS) && swi_get_denum(swed, SEI_EARTH, iflag) >= 403)
    swi_bias(swed, xobs, tjd, iflag | SEFLG_SPEED, TRUE);
  /* save */
  if (do_save) {
    for (i = 0; i <= 5; i++)
      swed->topd.xobs[i] = xobs[i];
    swed->topd.teval = tjd;
    swed->topd.tjd_ut = tjd_ut;	/* -> save area */
  }
  return OK;
}

static int open_jpl_file(struct swe_data *swed, double *ss, char *fname, char *fpath, char *serr)
{
  int retc;
  retc = swi_open_jpl_file(swed, ss, fname, fpath, serr);
  if (retc == OK) {
    swed->jpldenum = swi_get_jpl_denum(swed);
    swed->jpl_file_is_open = TRUE;
    swi_set_tid_acc(swed, 0, 0, swed->jpldenum, serr);
  }
  return retc;
}



