/* SWISSEPH

   Ephemeris files: open, close, file names, constants, segments,
   planets and asteroids from the files (sweph()), built-in files
   (until 3.01 part of sweph.c)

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
#include "swejpl.h"
#include "swephexp.h"
#include "sweph.h"
#include "swephlib.h"

// for built-in .se3 files
#ifndef SE3_NOBUILTIN 
#  define SE3_BUILTIN   	TRUE
#else
#  define SE3_BUILTIN 	FALSE
#endif

// for built-in se3 files, we use fmemopen(), if available
// otherwise tmpfile(); fmemopen() exists in glibc, and in Apple's libc
// since macOS 10.13 and iOS 11 (__API_AVAILABLE(macos(10.13), ios(11.0))
// in its _stdio.h); the minimum OS version of the build is predefined by
// clang. Windows has no fmemopen().
#ifndef HAVE_FMEMOPEN
#  if defined(__GLIBC__)
#    define HAVE_FMEMOPEN 1
#  elif defined(__APPLE__) && defined(__ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__)
#    if __ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__ >= 101300
#      define HAVE_FMEMOPEN 1
#    else
#      define HAVE_FMEMOPEN 0
#    endif
#  elif defined(__APPLE__) && defined(__ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__)
#    if __ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__ >= 110000
#      define HAVE_FMEMOPEN 1
#    else
#      define HAVE_FMEMOPEN 0
#    endif
#  else
#    define HAVE_FMEMOPEN 0
#  endif
#endif

#if SE3_BUILTIN && !HAVE_FMEMOPEN
/* Without fmemopen(), my_fmemopen() copies a built-in file into a temporary
 * file. To copy each one only once, the two temporary files are kept open
 * until swe_close(): ephe_fclose() does not close them when the library
 * closes an ephemeris file internally (change of file, swe_set_ephe_path()),
 * and the next opening rewinds them. */
/* (swed.builtin_fp[]) */
#endif
static void ephe_fclose(struct swe_data *swed, FILE *fp);
static void gen_filename_range(double tjd, int ipli, double *tnom0, double *tnom1);
static AS_BOOL ephe_file_exists(struct swe_data *swed, char *fname);
static int get_new_segment(struct swe_data *swed, double tjd, int ipli, int ifno, char *serr);
static int read_const(struct swe_data *swed, int ifno, char *serr);
static int do_fread(struct swe_data *swed, void *targ, int size, int count, int corrsize, 
		    FILE *fp, int32 fpos, int freord, int fendian, int ifno, 
		    char *serr);
static void rot_back(struct swe_data *swed, int ipl);

/* closes an ephemeris file; a temporary copy of a built-in file stays open
 * for the next use (see builtin_fp[]) */
static void ephe_fclose(struct swe_data *swed, FILE *fp)
{
#if SE3_BUILTIN && !HAVE_FMEMOPEN
  if (fp == swed->builtin_fp[0] || fp == swed->builtin_fp[1])
    return;
#endif
  fclose(fp);
}

/* closes the temporary copies of the built-in files (swe_close()) */
void swi_builtin_fclose_all(struct swe_data *swed)
{
#if SE3_BUILTIN && !HAVE_FMEMOPEN
  int i;
  for (i = 0; i < 2; i++) {
    if (swed->builtin_fp[i] != NULL)
      fclose(swed->builtin_fp[i]);
    swed->builtin_fp[i] = NULL;
  }
#endif
}

void swi_swed_fclose(struct swe_data *swed, int ifno) 
{
  if (swed->fidat[ifno].fptr != NULL) 
    ephe_fclose(swed, swed->fidat[ifno].fptr);
  memset((void *) &swed->fidat[ifno], 0, sizeof(struct file_data));
}

/* nominal range of the ephemeris file that swi_gen_filename() names for
 * tjd and ipli: the dates [*tnom0, *tnom1) for which it names the same file.
 * planet files cover NCTIES centuries each and overlap their neighbours by
 * some days; the other files cover all dates.
 * the century rule must be the same as in swi_gen_filename().
 * (from segfix.patch of Yuriy Krymlov, 2026) */
static void gen_filename_range(double tjd, int ipli, double *tnom0, double *tnom1)
{
  int icty, y0, y1;
  int ncties = (int) NCTIES;
  int jmon, jday, jyear;
  double jut;
  if (ipli < 0 || ipli >= SEI_NPLANETS || ipli == SEI_ANYBODY) {
    *tnom0 = -1e30;
    *tnom1 = 1e30;
    return;
  }
  swe_revjul(tjd, tjd >= 2305447.5, &jyear, &jmon, &jday, &jut);
  icty = jyear / 100;
  if (jyear < 0 && jyear % 100 != 0)
    icty -= 1;
  while (icty % ncties != 0)
    icty--;
  y0 = icty * 100;
  y1 = y0 + ncties * 100;
  /* swi_gen_filename() uses the gregorian calendar from 1600 on */
  *tnom0 = swe_julday(y0, 1, 1, 0, y0 >= 1600);
  *tnom1 = swe_julday(y1, 1, 1, 0, y1 >= 1600);
}

/* TRUE if the ephemeris file fname can be opened: on disk in the
 * ephemeris path, or built in (sepl_18, sepl_12) */
static AS_BOOL ephe_file_exists(struct swe_data *swed, char *fname)
{
  FILE *fptest;
#if SE3_BUILTIN
  if (strstr(fname, "sepl_18.") != NULL || strstr(fname, "sepl_12.") != NULL)
    return TRUE;
#endif
  if ((fptest = swi_fopen(swed, -1, fname, swed->ephepath, NULL)) == NULL)
    return FALSE;
  fclose(fptest);
  return TRUE;
}

/* "JD 4825621.5 = 01.07.8500" for messages: Julian day and calendar date
 * as swetest -fT prints it (dd.mm.yyyy, "j" appended for Julian calendar
 * dates, i.e. before 15.10.1582, time only if not 0h; tjd is TT);
 * s needs at least 60 bytes (added 2026-11-19) */
char *swi_jd_and_date(struct swe_data *swed, double tjd, char *s)
{
  int iyear, imon, iday;
  int32 ih, im, isec, isgn;
  int gregflag = SE_GREG_CAL;
  double hour, dsecfr;
  // huge, NaN or inf: no date (until 3.01.01 a huge tjd overflowed s;
  // T. van der Ham, 7-dec-2026, sec-06); the limit 1e10 keeps the year
  // of swe_revjul() inside int
  if (!(fabs(tjd) < 1e10)) {
    sprintf(s, "JD %e", tjd);
    return s;
  }
  if (fabs(tjd * 10 - floor(tjd * 10 + 0.5)) < 1e-6)
    sprintf(s, "JD %.1f = ", tjd);
  else
    sprintf(s, "JD %.6f = ", tjd);
  if (tjd < 2299160.5)
    gregflag = SE_JUL_CAL;
  swe_revjul(tjd, gregflag, &iyear, &imon, &iday, &hour);
  sprintf(s + strlen(s), "%02d.%02d.%04d", iday, imon, iyear);
  if (gregflag == SE_JUL_CAL)
    strcat(s, "j");
  if (hour != 0) {
    swe_ctx_split_deg(swed, hour, SE_SPLIT_DEG_ROUND_SEC, &ih, &im, &isec, &dsecfr, &isgn);
    sprintf(s + strlen(s), " %d:%02d:%02d TT", ih, im, isec);
  }
  return s;
}

/* 
 * this function looks for an ephemeris file, 
 * opens it, if not yet open,
 * reads constants, if not yet read,
 * computes a planet, if not yet computed 
 * attention: asteroids are heliocentric
 *            other planets barycentric
 * 
 * tjd 		julian date
 * ipli		SEI_ planet number
 * ifno		ephemeris file number
 * xsunb	INPUT (!) array of 6 doubles containing barycentric sun
 *              (must be given with asteroids)
 * do_save	boolean: save result in save area
 * xp		return array of 6 doubles for planet's position
 * serr		error string
 */
/* swi_sweph(): find and open the ephemeris file for the date tsel and
 * read its constants; with the first-day rule and the nominal range of the
 * file. fname receives the file name. Returns OK, NOT_AVAILABLE or the
 * code of read_const() (until 3.01 part of swi_sweph()). */
static int sweph_find_file(struct swe_data *swed, double tsel, int ipli, int ifno, char *fname, double *tjd_nom, double *tnom1_prev, AS_BOOL *prev_absent, char *serr)
{
  int retc, subdirlen;
  char s[2 * AS_MAXCH], subdirnam[AS_MAXCH], *sp;
  struct file_data *fdp = &swed->fidat[ifno];
  swi_gen_filename(tsel, ipli, fname); 
  strcpy(subdirnam, fname);
  // asteroids (without main) and planetary moons are in subdirectories
  // get name of subdirectory:
  sp = strrchr(subdirnam, (int) *DIR_GLUE);
  if (sp != NULL) {
    *sp = '\0';
    subdirlen = (int) strlen(subdirnam);
  } else {
    subdirlen = 0;
  }
  strcpy(s, fname);
again:
  // printf("%d: %s - %s \n", ifno, s, fname);
  fdp->fptr = swi_fopen(swed, ifno, s, swed->ephepath, serr);
#if SE3_BUILTIN
  if (fdp->fptr == NULL) {
    if (strstr(s, "sepl_18.") != NULL || strstr(s, "sepl_12.") != NULL) {
      fdp->fptr = swi_fopen_embedded(swed, ifno, fname, NULL, serr);
      strcpy(fdp->fnam, fname); // necessary to pass file name check in read_const()
    }
  }
#endif 
  if (fdp->fptr == NULL) {
    // if it is a planetary moon, also try without the directory "sat/"
    if (ipli > SE_PLMOON_OFFSET && ipli < SE_AST_OFFSET) { 
	if (subdirlen > 0 && strncmp(s, subdirnam, (size_t) subdirlen) == 0) {
	  swi_strcpy(s, s + subdirlen + 1);	/* remove "sat/" etc. */
	  goto again;
	}
    /*
     * if it is a numbered asteroid file, try also for short files (..s.se1)
     * On the second try, the inserted 's' will be seen and not tried again.
     */
    } else if (ipli > SE_AST_OFFSET) { 
	char *spp;
	spp = strchr(s, '.');
	if (spp > s && *(spp-1) != 's') {	/* no 's' before '.' ? */
	  sprintf(spp, "s.%s", SE1_FILE_SUFFIX);	/* insert an 's' */
	  goto again;
	}
	/*
	 * if we still have 'ast0' etc. in front of the filename, 
	 * we remove it now, remove the 's' also, 
	 * and try in the main ephemeris directory instead of the 
	 * asteroid subdirectory.
	 */
      spp--;	/* point to the character before '.' which must be a 's' */
	swi_strcpy(spp, spp + 1);	/* remove the s */
	if (subdirlen > 0 && strncmp(s, subdirnam, (size_t) subdirlen) == 0) {
	  swi_strcpy(s, s + subdirlen + 1);	/* remove "ast0/" etc. */
	  goto again;
	}
    }
    return(NOT_AVAILABLE);
  }
  /* during the search error messages may have been built, delete them */
  if (serr != NULL) *serr = '\0';	
  retc = read_const(swed, ifno, serr);
  if (retc != OK)
    return(retc);
  // dieter 24 april 2026; since 22 Nov 2026 the same rule as in SE2
  // tjd too close to file start => use previous file.
  // Only if it is another file and it exists (on disk or built in): it is
  // missing before the first file, if the user does not have it, and for
  // an asteroid file the name does not depend on the date.
  // (Dieter's SE3 version until 22 Nov 2026: 0.5 days, sepl files only,
  // and a date less than 0.5 days before the file end from the next file.)
  if (tsel < swed->fidat[ifno].tfstart + 1) {
    char fname2[AS_MAXCH];
    swi_gen_filename(tsel - 1000, ipli, fname2);
    if (strcmp(fname2, fname) != 0 && ephe_file_exists(swed, fname2)) {
      ephe_fclose(swed, fdp->fptr);
      fdp->fptr = NULL;
      (*tnom1_prev) = swed->fidat[ifno].tfstart + 1;
      strcpy(fname, fname2);
      strcpy(s, fname);
      fdp->fptr = swi_fopen(swed, ifno, s, swed->ephepath, serr);
#if SE3_BUILTIN
      if (fdp->fptr == NULL) {
        if (strstr(s, "sepl_18.") != NULL || strstr(s, "sepl_12.") != NULL) {
          fdp->fptr = swi_fopen_embedded(swed, ifno, fname, NULL, serr);
          strcpy(fdp->fnam, fname); // necessary to pass file name check in read_const()
        }
      }
#endif
      if (fdp->fptr == NULL)
        return(NOT_AVAILABLE);
      // the message of the failed swi_fopen() above, if the built-in data were used
      if (serr != NULL) *serr = '\0';
      retc = read_const(swed, ifno, serr);
      if (retc != OK)
        return(retc);
      (*tjd_nom) = tsel - 1000;
    } else {
      (*prev_absent) = TRUE;
    }
  }
  /* the range of dates this file serves, as the rule above chooses it:
   * the nominal range of the file actually opened, and the first day of a
   * file (tjd < tfstart + 1) belongs to the previous file, if that exists.
   * Otherwise an open file would serve dates for which a new search
   * chooses another file, and the result would depend on history.
   * The first-day rule applies also to a file opened by the rule itself
   * (the previous file): its own first day belongs to its predecessor.
   *
   * The first day is excluded without opening the previous file to see
   * whether it exists, unless the rule above has just looked for it and
   * found it missing. Excluding the day when its owner is not yet known
   * only narrows the range this open file serves: a call in that day
   * closes the file, and the fresh search above makes the probe and
   * chooses as before. (Until 29-nov-2026 the previous file was opened
   * here every time; James, groups.io #13627: a chart 1.21 times slower
   * with swe_close() after each calculation.) */
  gen_filename_range((*tjd_nom), ipli, &fdp->tnom0, &fdp->tnom1);
  /* (*tjd_nom) differs from tsel only where the first-day rule above opened
   * the previous file (it differs from tjd also when the file is opened
   * by an evaluation within a day of the swe_calc() date; until
   * 29-nov-2026 compared with tjd: tnom1 = 0 then, with reopens after
   * JD 0 and history-dependent results before, James, groups.io #13627) */
  if ((*tjd_nom) != tsel)
    fdp->tnom1 = (*tnom1_prev);
  if (fdp->tnom0 > -1e29 && fdp->tnom0 < fdp->tfstart + 1 && !(*prev_absent))
    fdp->tnom0 = fdp->tfstart + 1;
  return OK;
}

/* swi_sweph(): error message for a date beyond the limits of the file
 * fname (until 3.01 part of swi_sweph()) */
static void sweph_range_msg(struct swe_data *swed, double tjd, int ipli, struct file_data *fdp, char *fname, char *serr)
{
  char s[2 * AS_MAXCH], *sp;
  char sd1[60], sd2[60];
  char s2[AS_MAXCH];
  if (serr != NULL) {
    sp = strrchr(fname, (int) *DIR_GLUE);
    if (sp != NULL) {
      sp++;
    } else {
      sp = fname;
    }
    strcpy(s2, sp);
    if (ipli > SE_AST_OFFSET) {
      sprintf(s, "asteroid No. %d (%s): ", ipli - SE_AST_OFFSET, s2);
    } else if (ipli > SE_PLMOON_OFFSET) {
	if (strstr(fname, "99.") != NULL) 
	  sprintf(s, "plan. COB No. %d (%s): ", ipli, s2);
	else
	  sprintf(s, "plan. moon No. %d (%s): ", ipli, s2);
    } else if (ipli > SEI_SUNBARY) {
      sprintf(s, "asteroid eph. file (%s): ", s2);
    } else if (ipli != SEI_MOON) {
      sprintf(s, "planets eph. file (%s): ", s2);
    } else {
      sprintf(s, "moon eph. file (%s): ", s2);
    }
    if (tjd < fdp->tfstart) {
	sprintf(s + strlen(s), "%s < lower limit %s;", 
		  swi_jd_and_date(swed, tjd, sd1), swi_jd_and_date(swed, fdp->tfstart, sd2)); 
    } else {
	sprintf(s + strlen(s), "%s > upper limit %s;", 
		  swi_jd_and_date(swed, tjd, sd1), swi_jd_and_date(swed, fdp->tfend, sd2)); 
    }
    if (strlen(serr) + strlen(s) < AS_MAXCH)
	strcat(serr, s);
  }
}

int swi_sweph(struct swe_data *swed, double tjd, int ipli, int ifno, int32 iflag, double *xsunb, AS_BOOL do_save, double *xpret, char *serr)
{
  int i, ipl, retc;
  char fname[AS_MAXCH];
  double t, tsv;       
  double tsel = tjd;    /* date by which the file is chosen, see below */
  double tjd_nom = tjd; /* a date in the nominal range of the file opened */
  double tnom1_prev = 0; /* end of that range if the previous file was opened */
  AS_BOOL prev_absent = FALSE; /* the first-day rule below looked for the
                                * previous file and it is not there */
  double xemb[6], xx[6], *xp;
  struct plan_data *pdp;
  struct plan_data *pedp = &swed->pldat[SEI_EARTH];
  struct plan_data *psdp = &swed->pldat[SEI_SUNBARY];
  struct file_data *fdp = &swed->fidat[ifno];
  int32 speedf1, speedf2;
  AS_BOOL need_speed;
  ipl = ipli;
  if (ipli > SE_AST_OFFSET) 
    ipl = SEI_ANYBODY;
  if (ipli > SE_PLMOON_OFFSET) 
    ipl = SEI_ANYBODY;
  pdp = &swed->pldat[ipl];
  if (do_save) {
    xp = pdp->x;
  } else {
    xp = xx;
  }
  /* if planet has already been computed for this date, return.
   * if speed flag has been turned on, recompute planet */
  speedf1 = pdp->xflgs & SEFLG_SPEED;
  speedf2 = iflag & SEFLG_SPEED;
  if (tjd == pdp->teval 
	&& pdp->iephe == SEFLG_SWIEPH
	&& (!speedf2 || speedf1)
        && ipl < SEI_ANYBODY) {
    if (xpret != NULL)
      for (i = 0; i <= 5; i++)
	xpret[i] = pdp->x[i];
    return(OK);
  }
  /****************************** 
   * get correct ephemeris file * 
   ******************************/
  /* the file is chosen by the date tsel: the date of the current swe_calc()
   * call, if tjd is near it (light-time corrected positions of this call),
   * otherwise tjd itself */
  if (swed->have_tjd_calc && fabs(tjd - swed->tjd_calc) <= 1)
    tsel = swed->tjd_calc;
  tjd_nom = tsel;
reselect:
  prev_absent = FALSE;
  if (fdp->fptr != NULL) {
    /* if tjd is beyond file range, close old file.
     * if new asteroid, close old file.
     * if tsel is beyond the file's nominal range (in the overlap with the
     * neighbouring file), close it too: otherwise the file used in the
     * overlap would depend on the order of earlier calls. */
    if (tjd < fdp->tfstart || tjd > fdp->tfend
      || tsel < fdp->tnom0 || tsel >= fdp->tnom1
      || (ipl == SEI_ANYBODY && ipli != pdp->ibdy)) { 	
      ephe_fclose(swed, fdp->fptr);
      fdp->fptr = NULL;
      if (pdp->refep != NULL) 
	free((void *) pdp->refep);
      pdp->refep = NULL;
      if (pdp->segp != NULL)
	free((void *) pdp->segp);
      pdp->segp = NULL;
    }
  }
  /* if sweph file not open, find and open it */
  if (fdp->fptr == NULL) {
    // since 3.02 in a function
    retc = sweph_find_file(swed, tsel, ipli, ifno, fname, &tjd_nom, &tnom1_prev, &prev_absent, serr);
    if (retc != OK)
      return(retc);
  }
  /* if first ephemeris file (J-3000), it might start a mars period
   * after -3000. if last ephemeris file (J3000), it might end a
   * 4000-day-period before 3000. */
  if ((tjd < fdp->tfstart || tjd > fdp->tfend) && tsel != tjd) {
    /* the file chosen by the date of the swe_calc() call does not contain
     * tjd: choose the file by tjd itself */
    ephe_fclose(swed, fdp->fptr);
    fdp->fptr = NULL;
    tsel = tjd;
    tjd_nom = tjd;
    goto reselect;
  }
  if (tjd < fdp->tfstart || tjd > fdp->tfend) {
    sweph_range_msg(swed, tjd, ipli, fdp, fname, serr);  // since 3.02 a function
    return(NOT_AVAILABLE);
  }
  /******************************
   * get planet's position      
   ******************************/
  /* the body must be in the open file: .se3 files can lack asteroids for
   * which chopt3 had no input data (e.g. Ceres .. Vesta outside the JPL
   * SB441 range); without this check, constants and segments left from
   * another file would be used */
  if (ipl != SEI_ANYBODY) {
    for (i = 0; i < fdp->npl; i++)
      if (fdp->ipl[i] == ipli)
	break;
    if (i == fdp->npl) {
      if (serr != NULL) {
	char snam[AS_MAXCH];
	swi_body_name_for_msg(ipli, snam);
	sprintf(serr, "%s is not in ephemeris file %s", snam, fdp->fnam);
      }
      return(NOT_AVAILABLE);
    }
  }
  /* get new segment, if necessary */
  if (pdp->segp == NULL || tjd < pdp->tseg0 || tjd > pdp->tseg1) {
    retc = get_new_segment(swed, tjd, ipl, ifno, serr);
    if (retc != OK)
      return(retc);
    /* rotate cheby coeffs back to equatorial system.
     * if necessary, add reference orbit. */
    if (pdp->iflg & SEI_FLG_ROTATE) {
      rot_back(swed, ipl); /**/
    } else {
      pdp->neval = pdp->ncoe;
    }
  }
  /* evaluate chebyshew polynomial for tjd */
  t = (tjd - pdp->tseg0) / pdp->dseg;
  t = t * 2 - 1;
  /* speed is needed, if
   * 1. true position is being computed before applying light-time etc.
   *    this is the position saved in pdp->x.
   *    in this case, speed is needed for light-time correction.
   * 2. the speed flag has been specified.
   */
  need_speed = (do_save || (iflag & SEFLG_SPEED));
  for (i = 0; i <= 2; i++) {
    xp[i]  = swi_echeb (t, pdp->segp+(i*pdp->ncoe), pdp->neval);
    if (need_speed) {
      xp[i+3] = swi_edcheb(t, pdp->segp+(i*pdp->ncoe), pdp->neval) / pdp->dseg * 2;
    } else {
      xp[i+3] = 0;	/* von Alois als billiger fix, evtl. illegal */
    }
  }
  /* if planet wanted is barycentric sun:
   * current sepl* files have do not have barycentric sun,
   * but have heliocentric earth and barycentric earth.
   * So barycentric sun and must be computed
   * from heliocentric earth and barycentric earth: the 
   * computation above gives heliocentric earth, therefore we
   * have to compute barycentric earth and subtract heliocentric
   * earth from it. this may be necessary with calls from 
   * sweplan() and from app_pos_etc_sun() (light-time). */
  if (ipl == SEI_SUNBARY && (pdp->iflg & SEI_FLG_EMBHEL)) {
    /* sweph() calls sweph() !!! for EMB.
     * Attention: a new calculation must be forced in any case.
     * Otherwise EARTH (instead of EMB) will possibly taken from 
     * save area.
     * to force new computation, set pedp->teval = 0 and restore it
     * after call of sweph(EMB). 
     */
    tsv = pedp->teval;
    pedp->teval = 0;
    retc = swi_sweph(swed, tjd, SEI_EMB, ifno, iflag | SEFLG_SPEED, NULL, NO_SAVE, xemb, serr);
    if (retc != OK) 
      return(retc);
    pedp->teval = tsv;
    for (i = 0; i <= 2; i++)
      xp[i] = xemb[i] - xp[i];
    if (need_speed)
      for (i = 3; i <= 5; i++) 	
	xp[i] = xemb[i] - xp[i];
  }
  /* asteroids are heliocentric.
   * if JPL or SWISSEPH, convert to barycentric */
  if (xsunb != NULL && ((iflag & SEFLG_JPLEPH) || (iflag & SEFLG_SWIEPH))) {
    if (ipl >= SEI_ANYBODY) {
      for (i = 0; i <= 2; i++)
	xp[i] += xsunb[i];
      if (need_speed)
	for (i = 3; i <= 5; i++)
	  xp[i] += xsunb[i];
    }
  }
  if (do_save) {
    pdp->teval = tjd;
    pdp->xflgs = -1;	/* do new computation of light-time etc. */
    if (ifno == SEI_FILE_PLANET || ifno == SEI_FILE_PLANET) {
      pdp->iephe = SEFLG_SWIEPH;/**/
    } else {
      pdp->iephe = psdp->iephe;
    }
  }
  if (xpret != NULL)
    for (i = 0; i <= 5; i++)
      xpret[i] = xp[i];
  return(OK);
}

/*
 * Alois 2.12.98: inserted error message generation for file not found 
 */
FILE *swi_fopen(struct swe_data *swed, int ifno, char *fname, char *ephepath, char *serr)
{
  int np, i, j;
  FILE *fp = NULL;
  char *fnamp, fn[AS_MAXCH];
  char *cpos[20];
  char s[2 * AS_MAXCH];
  char s1[AS_MAXCH];
  if (ifno >= 0) {
    fnamp = swed->fidat[ifno].fnam;
  } else {
    fnamp = fn; 
  }
  strcpy(s1, ephepath);
  np = swi_cutstr(s1, PATH_SEPARATOR, cpos, 20);
  *s = '\0';
  for (i = 0; i < np; i++) {
    strcpy(s, cpos[i]);
    if (strcmp(s, ".") == 0 || *s == '\0') {
      /* current directory: "./", because a file name without directory
       * marks the built-in ephemeris (swe_get_current_file_data()) */
      strcpy(s, ".");
      strcat(s, DIR_GLUE);
    } else {
      j = (int) strlen(s);
      if (*s != '\0' && *(s + j - 1) != *DIR_GLUE)
	strcat(s, DIR_GLUE);
    }
    if (strlen(s) + strlen(fname) < AS_MAXCH) {
      strcat(s, fname);
    } else {
      if (serr != NULL)
	sprintf(serr, "error: file path and name must be shorter than %d.", AS_MAXCH);
      return NULL;
    }
    strcpy(fnamp, s);
    fp = fopen(fnamp, BFILE_R_ACCESS);
    if (fp != NULL) 
      return fp;
  }
  sprintf(s, "SwissEph file '%s' not found in PATH '%s'", fname, ephepath);
  s[AS_MAXCH-1] = '\0';		/* s must not be longer then AS_MAXCH */
  if (serr != NULL) {
    if (*serr != '\0' && strlen(serr) + strlen(s) + 3 < AS_MAXCH) 
      sprintf(serr + strlen(serr), "; %s", s);
    else 
      strcpy(serr, s);
  }
  return NULL;
}

#if SE3_BUILTIN
extern const unsigned char _binary_sepl_18_se3_start[];
extern const unsigned char *_binary_sepl_18_se3_end;
extern const unsigned char _binary_sepl_12_se3_start[];
extern const unsigned char *_binary_sepl_12_se3_end;
/* opens built-in file ibuiltin (0 = sepl_18, 1 = sepl_12) as a stream */
static FILE *my_fmemopen(struct swe_data *swed, const void *data, size_t len, int ibuiltin, char *serr)
{
    // printf("__glibc__ %d -- have_fmemopen %d\n", __GLIBC__, HAVE_FMEMOPEN);
#  if HAVE_FMEMOPEN
    FILE *fp = fmemopen((void *)data, len, "rb");
    if (!fp && serr != NULL) 
      strcpy(serr, "fmemopen() failed");
    // printf("using fmemopen()\n");
#  else
    FILE *fp = swed->builtin_fp[ibuiltin];
    if (fp != NULL) {	/* copied before (see builtin_fp[]) */
      rewind(fp);
      return fp;
    }
    fp = tmpfile();
    if (!fp) {
      if (serr != NULL) 
        strcpy(serr, "tmpfile() failed in my_fmemopen()");
    } else if (fwrite(data, 1, len, fp) != len) {
      fclose(fp);
      fp = NULL;
      if (serr != NULL) 
        strcpy(serr, "tmpfile() failed in my_fmemopen()");
    } else {
      rewind(fp);
      swed->builtin_fp[ibuiltin] = fp;
    }
    // printf("using tmpfile()\n");
#  endif
    return fp;
}

FILE *swi_fopen_embedded(struct swe_data *swed, int ifno, char *fname, char *ephepath, char *serr)
{
  FILE *fp = NULL;
  char s[2 * AS_MAXCH];
  size_t len;
  if (strstr(fname, "sepl_18") != NULL) {
    len = (size_t) ( _binary_sepl_18_se3_end - _binary_sepl_18_se3_start);
    fp = my_fmemopen(swed, (void *)_binary_sepl_18_se3_start, len, 0, serr);
    if (fp != NULL) 
      return fp;
  }
  if (strstr(fname, "sepl_12") != NULL) {
    len = (size_t) (_binary_sepl_12_se3_end - _binary_sepl_12_se3_start);
    fp = my_fmemopen(swed, (void *)_binary_sepl_12_se3_start, len, 1, serr);
    if (fp != NULL) 
      return fp;
  }
  sprintf(s, "embedded SwissEph file '%s' could not be opened", fname);
  s[AS_MAXCH-1] = '\0';		/* s must not be longer then AS_MAXCH */
  if (serr != NULL)
    strcpy(serr, s);
  return NULL;
}

#endif

int32 swi_get_denum(struct swe_data *swed, int32 ipli, int32 iflag)
{
  struct file_data *fdp = NULL;
  if (iflag & SEFLG_JPLEPH) {
    if (swed->jpldenum > 0) {
      return swed->jpldenum;
    } else {
      return SE_DE_NUMBER;
    }
  }
  if (ipli > SE_AST_OFFSET) {
    fdp = &swed->fidat[SEI_FILE_ANY_AST];
  } else if (ipli > SE_PLMOON_OFFSET) {
    fdp = &swed->fidat[SEI_FILE_ANY_AST];
  } else {
    fdp = &swed->fidat[SEI_FILE_PLANET];
  }
  if (fdp != NULL) {
    if (fdp->sweph_denum != 0) {
      return fdp->sweph_denum;
    } else {
      return SE_DE_NUMBER;
    }
  }
  return SE_DE_NUMBER;
}

/* name of a body for error messages: SEI_ number of a body in a planet
 * file, or asteroid number + SE_AST_OFFSET */
void swi_body_name_for_msg(int ibdy, char *s)
{
  static const char *nam[] = {"Chiron", "Pholus", "Ceres", "Pallas", "Juno", "Vesta"};
  if (ibdy > SE_AST_OFFSET)
    sprintf(s, "asteroid %d", ibdy - SE_AST_OFFSET);
  else if (ibdy >= SEI_CHIRON && ibdy <= SEI_VESTA)
    strcpy(s, nam[ibdy - SEI_CHIRON]);
  else
    sprintf(s, "object %d", ibdy);
}

/* fetch chebyshew coefficients from sweph file for
 * tjd 		time
 * ipli		planet number
 * ifno		file number
 * serr		error string
 */
static int get_new_segment(struct swe_data *swed, double tjd, int ipli, int ifno, char *serr) 
{
  int i, j, k, m, n, o, icoord, retc;
  int32 iseg;
  int32 fpos;
  int nsizes, nsize[6];
  int nco;
  int idbl;
  unsigned char c[4];
  struct plan_data *pdp = &swed->pldat[ipli];
  struct file_data *fdp = &swed->fidat[ifno];
  FILE *fp = fdp->fptr;
  int freord  = (int) fdp->iflg & SEI_FILE_REORD;
  int fendian = (int) fdp->iflg & SEI_FILE_LITENDIAN;
  uint32 longs[MAXORD+1];
  /* compute segment number */
  // Dieter on 6 March 2026, bugfix for SE3: replaces previous line by next few lines
  // It fixes the problem that older ephemeris files may start later than the 
  // starting date mentioned in them
  iseg = (int32) floor((tjd - pdp->tfstart) / pdp->dseg); 
  if (iseg < 0) {
    /* name the requested body (pdp->ibdy), not fdp->ipl[0], which is the
     * first body of the file, i.e. another body in a planet file
     * (changed 2026-11-18) */
    if (serr != NULL) {
      char snam[AS_MAXCH], sd0[60], sd1[60], sd2[60];
      swi_body_name_for_msg(pdp->ibdy, snam);
      sprintf(serr, "%s not available at %s; restricted to %s - %s", snam,
	      swi_jd_and_date(swed, tjd, sd0), swi_jd_and_date(swed, pdp->tfstart, sd1), swi_jd_and_date(swed, pdp->tfend, sd2));
    }
    return(NOT_AVAILABLE);
  } // end of new code from 6 March 2026
  /* tjd after the end of this body's data: in .se3 files an asteroid can
   * end before the file end (e.g. Ceres .. Vesta at the end of the JPL
   * SB441 range, chopt3 -pa); the file range check does not see this */
  if (tjd > pdp->tfend) {
    if (serr != NULL) {
      char snam[AS_MAXCH], sd0[60], sd1[60], sd2[60];
      swi_body_name_for_msg(pdp->ibdy, snam);
      sprintf(serr, "%s not available at %s; restricted to %s - %s", snam,
	      swi_jd_and_date(swed, tjd, sd0), swi_jd_and_date(swed, pdp->tfstart, sd1), swi_jd_and_date(swed, pdp->tfend, sd2));
    }
    return(NOT_AVAILABLE);
  }
  /*if (tjd - pdp->tfstart < 0)
      return(NOT_AVAILABLE);*/
  /* tjd == tfend passes the range check, but gives iseg == nndx, i.e. the
   * index entry after the last segment, and garbage coefficients (an
   * asteroid file at its upper limit gave r = 38 au instead of 3.5 au).
   * Use the last segment, which ends at tfend. (fixed 2026-11-16) */
  if (iseg >= pdp->nndx && pdp->nndx > 0)
    iseg = pdp->nndx - 1;
  pdp->tseg0 = pdp->tfstart + iseg * pdp->dseg;
  pdp->tseg1 = pdp->tseg0 + pdp->dseg;
  /* get file position of coefficients from file */
  fpos = pdp->lndx0 + iseg * 3;
  retc = do_fread(swed, (void *) &fpos, 3, 1, 4, fp, fpos, freord, fendian, ifno, serr);
  if (retc != OK)
    goto return_error_gns;
  fseek(fp, fpos, SEEK_SET);
  /* clear space of chebyshew coefficients */
  if (pdp->segp == NULL)
    pdp->segp = (double *) malloc((size_t) pdp->ncoe * 3 * 8);
  memset((void *) pdp->segp, 0, (size_t) pdp->ncoe * 3 * 8);
  /* read coefficients for 3 coordinates */
  for (icoord = 0; icoord < 3; icoord++) {
    idbl = icoord * pdp->ncoe;
    /* first read header */
    /* first bit indicates number of sizes of packed coefficients */
    retc = do_fread(swed, (void *) &c[0], 1, 2, 1, fp, SEI_CURR_FPOS, freord, fendian, ifno, serr);
    if (retc != OK)
      goto return_error_gns;
    if (c[0] & 128) {
      nsizes = 6;
      retc = do_fread(swed, (void *) (c+2), 1, 2, 1, fp, SEI_CURR_FPOS, freord, fendian, ifno, serr);
      if (retc != OK)
	goto return_error_gns;
      nsize[0] = (int) c[1] / 16;
      nsize[1] = (int) c[1] % 16;
      nsize[2] = (int) c[2] / 16;
      nsize[3] = (int) c[2] % 16;
      nsize[4] = (int) c[3] / 16;
      nsize[5] = (int) c[3] % 16;
      nco = nsize[0] + nsize[1] + nsize[2] + nsize[3] + nsize[4] + nsize[5];
    } else {
      nsizes = 4;
      nsize[0] = (int) c[0] / 16;
      nsize[1] = (int) c[0] % 16;
      nsize[2] = (int) c[1] / 16;
      nsize[3] = (int) c[1] % 16;
      nco = nsize[0] + nsize[1] + nsize[2] + nsize[3];
    }
    /* there may not be more coefficients than interpolation
     * order + 1 */
    if (nco > pdp->ncoe) {
      if (serr != NULL) {
	sprintf(serr, "error in ephemeris file: %d coefficients instead of %d. ", nco, pdp->ncoe);
	if (strlen(serr) + strlen(fdp->fnam) < AS_MAXCH - 1) {
	  sprintf(serr, "error in ephemeris file %s: %d coefficients instead of %d. ", fdp->fnam, nco, pdp->ncoe);
	}
      }
      free(pdp->segp);
      pdp->segp = NULL;
      return (ERR);
    }
    /* now unpack */
    for (i = 0; i < nsizes; i++) {
      if (nsize[i] == 0) 
	continue;
      if (i < 4) {
	j = (4 - i);
	k = nsize[i];
	retc = do_fread(swed, (void *) &longs[0], j, k, 4, fp, SEI_CURR_FPOS, freord, fendian, ifno, serr);
	if (retc != OK)
	  goto return_error_gns;
	for (m = 0; m < k; m++, idbl++) {
	  if (longs[m] & 1) 	/* will be negative */
	    pdp->segp[idbl] = -(((longs[m]+1) / 2) / 1e+9 * pdp->rmax / 2); 
	  else
	    pdp->segp[idbl] = (longs[m] / 2) / 1e+9 * pdp->rmax / 2;
	}
      } else if (i == 4) {		/* half byte packing */
	j = 1;
	k = (nsize[i] + 1) / 2;
	retc = do_fread(swed, (void *) longs, j, k, 4, fp, SEI_CURR_FPOS, freord, fendian, ifno, serr);
	if (retc != OK)
	  goto return_error_gns;
	for (m = 0, j = 0; 
	     m < k && j < nsize[i]; 
	     m++) {
	  for (n = 0, o = 16; 
	       n < 2 && j < nsize[i]; 
	       n++, j++, idbl++, longs[m] %= o, o /= 16) {
	    if (longs[m] & o) 
	      pdp->segp[idbl] = 
		   -(((longs[m]+o) / o / 2) * pdp->rmax / 2 / 1e+9);
	    else
	      pdp->segp[idbl] = (longs[m] / o / 2) * pdp->rmax / 2 / 1e+9;
	  } 
	}
      } else if (i == 5) {		/* quarter byte packing */
	j = 1;
	k = (nsize[i] + 3) / 4;
	retc = do_fread(swed, (void *) longs, j, k, 4, fp, SEI_CURR_FPOS, freord, fendian, ifno, serr);
	if (retc != OK)
	  goto return_error_gns;
	for (m = 0, j = 0; 
	     m < k && j < nsize[i]; 
	     m++) {
	  for (n = 0, o = 64; 
	       n < 4 && j < nsize[i]; 
	       n++, j++, idbl++, longs[m] %= o, o /= 4) {
	    if (longs[m] & o) 
	      pdp->segp[idbl] = 
		   -(((longs[m]+o) / o / 2) * pdp->rmax / 2 / 1e+9);
	    else
	      pdp->segp[idbl] = (longs[m] / o / 2) * pdp->rmax / 2 / 1e+9;
	  } 
	}
      }
    }
  }
  return(OK);
return_error_gns:
  swe_ctx_close(swed);
  return ERR;
}

/* SWISSEPH
 * reads constants on ephemeris file
 * ifno         file #
 * serr         error string
 */
#define RC_FILE_DAMAGE (-2)	// read_const(): file damaged, message letter in *smsg

/* read_const(), part 1: the text lines of the file header (version, file
 * name, copyright, elements of an asteroid); sastnam receives the MPC
 * number and name (until 3.01 part of read_const()) */
static int read_const_text(struct swe_data *swed, struct file_data *fdp, int ifno, char *sastnam, char **smsg, char *serr)
{
  char *sp;
  char s[AS_MAXCH*2], s2[AS_MAXCH];
  int i;
  int lastnam = 19;
  FILE *fp = fdp->fptr;
  /************************************* 
   * version number of file            *
   *************************************/
  sp = fgets(s, AS_MAXCH, fp);
  if (sp == NULL || strstr(sp, "\r\n") == NULL) {
    return RC_FILE_DAMAGE;
  }
  sp = strchr(s, '\r');
  *sp = '\0';
  sp = s;
  while (isdigit((int) *sp) == 0 && *sp != '\0')
    sp++;
  if (*sp == '\0') {
    *smsg = "a";
    return RC_FILE_DAMAGE;
  }
  /* version unused so far */ 
  fdp->fversion = atoi(sp);
  /************************************* 
   * correct file name?                *
   *************************************/
  sp = fgets(s, AS_MAXCH, fp);
  if (sp == NULL || strstr(sp, "\r\n") == NULL) {
    *smsg = "b";
    return RC_FILE_DAMAGE;
  }
  /* file name, without path */
  sp = strrchr(fdp->fnam, (int) *DIR_GLUE);
  if (sp == NULL) {
    sp = fdp->fnam;
  } else {
    sp++;
  }
  strcpy(s2, sp);
  /* to lower case */
  for (sp = s2; *sp != '\0'; sp++)
    *sp = tolower((int) *sp);
  /* prepare string of should-be file name */
  sp = s + strlen(s) - 1;
  // sp >= s: an empty line (until 3.01.01 read s[-1]; sec-11)
  while (sp >= s && (*sp == '\n' || *sp == '\r' || *sp == ' ')) {
    *sp = '\0';
    sp--;
  }
  for (sp = s; *sp != '\0'; sp++)
    *sp = tolower((int) *sp);
  if (strcmp(s2, s) != 0) {
    if (serr != NULL) {
      // %.80s: the line comes from the file (until 3.01.01 up to 253
      // bytes, overflow of serr; T. van der Ham, 7-dec-2026, sec-11)
      sprintf(serr, "Ephemeris file name '%.80s' wrong; rename '%.80s' ", s2, s);
    }
    return ERR;
  }
  /************************************* 
   * copyright                         *
   *************************************/
  sp = fgets(s, AS_MAXCH, fp);
  if (sp == NULL || strstr(sp, "\r\n") == NULL) {
    *smsg = "c";
    return RC_FILE_DAMAGE;
  }
  /**************************************** 
   * orbital elements, if single asteroid *
   ****************************************/
  if (ifno == SEI_FILE_ANY_AST) {
    sp = fgets(s, AS_MAXCH * 2, fp);
    if (sp == NULL || strstr(sp, "\r\n") == NULL) {
      *smsg = "d";
      return RC_FILE_DAMAGE;
    }
    /* MPC number and name; will be analyzed below:
     * search "asteroid name" */
    while(*sp == ' ') sp++;
    while(isdigit((int) *sp)) sp++;
    sp++;
    i = (int) (sp - s);
    // sastnam has 41 bytes (until 3.01.01 an MPC number of 21 or more
    // digits overflowed it; T. van der Ham, 7-dec-2026, sec-11)
    if (lastnam + i > 40)
      i = 40 - lastnam;
    strncpy(sastnam, s, lastnam+i);	// fixed 19-nov-19
    *(sastnam+lastnam+i) = '\0';
    /* save elements, they are required for swe_plan_pheno() */
    strcpy(swed->astelem, s);
    /* required for magnitude */
    swed->ast_H = atof(s + 35 + i);
    swed->ast_G = atof(s + 42 + i);
    if (swed->ast_G == 0) swed->ast_G = 0.15;
    /* diameter in kilometers, not always given: */
    strncpy(s2, s+51+i, 7);
    *(s2 + 7) = '\0';
    swed->ast_diam = atof(s2);
    if (swed->ast_diam == 0) {
      /* estimate the diameter from magnitude; assume albedo = 0.15 */
      swed->ast_diam = 1329/sqrt(0.15) * pow(10, -0.2 * swed->ast_H);
    }
  }
  return OK;
}

/* read_const(), part 2: byte order of the file (until 3.01 part of
 * read_const()) */
static int read_const_byteorder(FILE *fp, struct file_data *fdp, int *freord, int *fendian, char **smsg)
{
  char *c, c2, *sp;
  int i;
  int32 lng, testendian;
  /************************************* 
   * one int32 for test of byte order   * 
   *************************************/
  if (fread((void *) &testendian, 4, 1, fp) != 1) {
    *smsg = "e";
    return RC_FILE_DAMAGE;
  }
  /* is byte order correct?            */
  if (testendian == SEI_FILE_TEST_ENDIAN) {
    (*freord) = SEI_FILE_NOREORD;
  } else {
    (*freord) = SEI_FILE_REORD;
    sp = (char *) &lng;
    c = (char *) &testendian;
    for (i = 0; i < 4; i++)
      *(sp+i) = *(c+3-i);
    if (lng != SEI_FILE_TEST_ENDIAN) {
      *smsg = "f";
      return RC_FILE_DAMAGE;
    }
  }
  /* is file bigendian or littlendian? 
   * test first byte of test integer, which is highest if bigendian */
  c = (char *) &testendian;
  c2 = SEI_FILE_TEST_ENDIAN / 16777216L;
  if (*c == c2) {
    (*fendian) = SEI_FILE_BIGENDIAN;
  } else {
    (*fendian) = SEI_FILE_LITENDIAN;
  }
  fdp->iflg = (int32) (*freord) | (*fendian);
  return OK;
}

/* read_const(), part 3: the name of an asteroid (until 3.01 part of
 * read_const()) */
static int read_const_astnam(struct file_data *fdp, FILE *fp, int ifno, char *sastnam, char **smsg)
{
  char s[AS_MAXCH*2], *sp;
  int i;
  int lastnam = 19;
  /************************************* 
   * asteroid name                     * 
   *************************************/
  if (ifno == SEI_FILE_ANY_AST) {
    char sastno[12];
    int j;
    /* name of asteroid is taken from orbital elements record
     * read above */
    j = 4;	/* old astorb.dat had only 4 characters for MPC# */
    while (sastnam[j] != ' ' && j < 10)	/* new astorb.dat has 5 */
      j++;
    strncpy(sastno, sastnam, j);
    sastno[j] = '\0';
    i = (int) atol(sastno);
    if (i == fdp->ipl[0] - SE_AST_OFFSET ||
        i == fdp->ipl[0] // planetary moon
	) {
      /* element record is from bowell database */
      strncpy(fdp->astnam, sastnam+j+1, lastnam);
      fdp->astnam[lastnam] = '\0';
      /* overread old ast. name field */
      if (fread((void *) s, 30, 1, fp) != 1) {
	*smsg = "j";
        return RC_FILE_DAMAGE;
      }
    } else {
      /* older elements record structure: the name
       * is taken from old name field */
      if (fread((void *) fdp->astnam, 30, 1, fp) != 1) {
	*smsg = "k";
        return RC_FILE_DAMAGE;
      }
    }
    /* in worst case strlen of not null terminated area! */
    i = (int) (strlen(fdp->astnam) - 1);
    if (i < 0) 
      i = 0;
    sp = fdp->astnam + i;
    // not beyond the start of the name (since 3.02; a name of blanks only made
    // the loop leave the buffer and write before it)
    while(sp > fdp->astnam && *sp == ' ') {
      sp--;
    }
    if (*sp == ' ')
      *sp = '\0';
    else
      sp[1] = '\0';
    if ((sp = strstr(fdp->astnam, "  ")) != NULL)
      *sp = '\0';
  }
  return OK;
}

/* read_const(), part 4: the constants of the planet kpl of the file (until
 * 3.01 the body of a loop in read_const()) */
static int read_const_planet(struct swe_data *swed, struct file_data *fdp, int ifno, int kpl, FILE *fp, int freord, int fendian, char **smsg, char *serr)
{
  int ipli, retc;
  int32 lng;
  double doubles[20];
  struct plan_data *pdp;
  /* get SEI_ planet number */
  ipli = fdp->ipl[kpl];
  // body numbers: SEI_ planets, planetary moons, asteroids (since 3.02;
  // until 3.01.01 any number indexed pldat[]; T. van der Ham, 7-dec-2026,
  // sec-10)
  if (ipli < 0 || (ipli >= SEI_NPLANETS && ipli < SE_PLMOON_OFFSET)) {
    *smsg = "o";
    return RC_FILE_DAMAGE;
  }
  if (ipli >= SE_AST_OFFSET) {
    pdp = &swed->pldat[SEI_ANYBODY];
  } else if (ipli >= SE_PLMOON_OFFSET) {
    pdp = &swed->pldat[SEI_ANYBODY];
  } else {
    pdp = &swed->pldat[ipli];
  }
  pdp->ibdy = ipli;
  /* file position of planet's index */
  retc = do_fread(swed, (void *) &pdp->lndx0, 4, 1, 4, fp, SEI_CURR_FPOS,
freord, fendian, ifno, serr);
  if (retc != OK)
    return ERR;
  /* flags: helio/geocentric, rotation, reference ellipse */
  retc = do_fread(swed, (void *) &pdp->iflg, 1, 1, sizeof(int32), fp,
SEI_CURR_FPOS, freord, fendian, ifno, serr);
  if (retc != OK)
    return ERR;
  /* number of chebyshew coefficients / segment  */
  /* = interpolation order +1                    */
  retc = do_fread(swed, (void *) &pdp->ncoe, 1, 1, sizeof(int), fp,
SEI_CURR_FPOS, freord, fendian, ifno, serr);
  if (retc != OK)
    return ERR;
  // 1 .. MAXORD + 1 coefficients (since 3.02; until 3.01.01 more overflowed
  // rot_back() and do_fread(); T. van der Ham, 7-dec-2026, sec-09)
  if (pdp->ncoe < 1 || pdp->ncoe > MAXORD + 1) {
    *smsg = "p";
    return RC_FILE_DAMAGE;
  }
  /* rmax = normalisation factor */
  retc = do_fread(swed, (void *) &lng, 4, 1, 4, fp, SEI_CURR_FPOS, freord,
fendian, ifno, serr);
  if (retc != OK)
    return ERR;
  pdp->rmax = lng / 1000.0; 
  // planet's center of body, e.g. 9599 for Jupiter or Mars moons
  if (ipli >= SE_PLMOON_OFFSET && ipli < SE_AST_OFFSET) {
    if ((ipli % 100) == 99 || (ipli - 9000) / 100 == SE_MARS)
	pdp->rmax = lng / 1000000.0;
  }
  /* start and end epoch of planetary ephemeris,   */
  /* segment length, and orbital elements          */
  retc = do_fread(swed, (void *) doubles, 8, 10, 8, fp, SEI_CURR_FPOS, freord,
fendian, ifno, serr);
  if (retc != OK)
    return ERR;
  // plausible dates and segment length, NaN-safe (since 3.02; until 3.01.01
  // infinite or NaN dates passed; T. van der Ham, 7-dec-2026, sec-09)
  if (!(doubles[0] > -1e9 && doubles[1] < 1e9 && doubles[0] < doubles[1]
    && doubles[2] > 0 && (doubles[1] - doubles[0]) / doubles[2] < 1e8)) {
    *smsg = "q";
    return RC_FILE_DAMAGE;
  }
  pdp->tfstart  = doubles[0];
  pdp->tfend    = doubles[1];
  pdp->dseg     = doubles[2];
  pdp->nndx     = (int32) ((doubles[1] - doubles[0] + 0.1) /doubles[2]);
  pdp->telem    = doubles[3];
  pdp->prot     = doubles[4];
  pdp->dprot    = doubles[5];
  pdp->qrot     = doubles[6];
  pdp->dqrot    = doubles[7];
  pdp->peri     = doubles[8];
  pdp->dperi    = doubles[9];
  /* a segment still held from the previous file of this planet is not
   * valid any more: its tseg0/tseg1 may still contain the next dates, and
   * then it would be used instead of the new file; also, the new file may
   * have another ncoe. This applies to all planets of the file, not only
   * to the planet that caused the switch and not only to planets with a
   * reference ellipse. */
  if (pdp->segp != NULL) {
    free((void *) pdp->segp);
    pdp->segp = NULL;
  }
  /* alloc space for chebyshew coefficients */
  /* if reference ellipse is used, read its coefficients */
  if (pdp->iflg & SEI_FLG_ELLIPSE) {
    if (pdp->refep != NULL) { /* if switch to other eph. file */
      free((void *) pdp->refep);
	pdp->refep = NULL;    /* 2015-may-5 */  
      if (pdp->segp != NULL) {        
        free((void *) pdp->segp);     /* array of coefficients of */
        pdp->segp = NULL;     /* ephemeris segment        */  
      }
    }
    pdp->refep = (double *) malloc((size_t) pdp->ncoe * 2 * 8); 
    retc = do_fread(swed, (void *) pdp->refep, 8, 2*pdp->ncoe, 8, fp,
SEI_CURR_FPOS, freord, fendian, ifno, serr); 
    if (retc != OK) {
	free(pdp->refep);  /* 2015-may-5 */
	pdp->refep = NULL;  /* 2015-may-5 */
	return ERR;
    }
  }/**/
  return OK;
}

static int read_const(struct swe_data *swed, int ifno, char *serr) 
{ 
  char s[AS_MAXCH*2];
  char sastnam[41];
  int kpl;
  int retc;
  int fendian, freord;
  FILE *fp;
  int32 lng;
  uint32 ulng;
  int32 flen, fpos;
  short nplan;
  double doubles[20];
  struct file_data *fdp = &swed->fidat[ifno];
  char *serr_file_damage = "Ephemeris file %s is damaged (0%s). ";
  char *smsg = "";
  int nbytes_ipl = 2;
  fp = fdp->fptr;
  // text lines, byte order (since 3.02 in functions)
  retc = read_const_text(swed, fdp, ifno, sastnam, &smsg, serr);
  if (retc == RC_FILE_DAMAGE)
    goto file_damage;
  if (retc != OK)
    goto return_error;
  if (read_const_byteorder(fp, fdp, &freord, &fendian, &smsg) != OK)
    goto file_damage;
  /************************************* 
   * length of file correct?           * 
   *************************************/
  retc = do_fread(swed, (void *) &lng, 4, 1, 4, fp, SEI_CURR_FPOS, freord,
fendian, ifno, serr);
  if (retc != OK)
    goto return_error;
  fpos = ftell(fp);
  if (fseek(fp, 0L, SEEK_END) != 0) {
    smsg = "g";
    goto file_damage;
  }
  flen = ftell(fp);
  if (lng != flen) {
    smsg = "h";
    goto file_damage;
  }
  /********************************************************** 
   * DE number of JPL ephemeris which this file is based on * 
   **********************************************************/
  retc = do_fread(swed, (void *) &fdp->sweph_denum, 4, 1, 4, fp, fpos, freord,
fendian, ifno, serr);
  if (retc != OK)
    goto return_error;
  /************************************* 
   * start and end epoch of file       * 
   *************************************/
  retc = do_fread(swed, (void *) &fdp->tfstart, 8, 1, 8, fp, SEI_CURR_FPOS,
freord, fendian, ifno, serr);
  if (retc != OK)
    goto return_error;
  retc = do_fread(swed, (void *) &fdp->tfend, 8, 1, 8, fp, SEI_CURR_FPOS, freord,
fendian, ifno, serr);
  if (retc != OK)
    goto return_error;
//fprintf(stderr, "%.1f - %.1f\n", fdp->tfstart, fdp->tfend);
  /************************************* 
   * how many planets are in file?     * 
   *************************************/
  retc = do_fread(swed, (void *) &nplan, 2, 1, 2, fp, SEI_CURR_FPOS, freord, fendian, ifno, serr);
  if (retc != OK)
    goto return_error;
  if (nplan > 256) {
    nbytes_ipl = 4;
    nplan %= 256;
  }
  if (nplan < 1 || nplan > 20) {
    smsg = "i";
    goto file_damage;
  }
  fdp->npl = nplan;
  /* which ones?                       */
  retc = do_fread(swed, (void *) fdp->ipl, nbytes_ipl, (int) nplan, sizeof(int), fp, SEI_CURR_FPOS,
freord, fendian, ifno, serr);
  if (retc != OK)
    goto return_error;
  // asteroid name (since 3.02 in a function)
  if (read_const_astnam(fdp, fp, ifno, sastnam, &smsg) != OK)
    goto file_damage;
  /************************************* 
   * check CRC                         * 
   *************************************/
  fpos = ftell(fp);
  /* read CRC from file */
  retc = do_fread(swed, (void *) &ulng, 4, 1, 4, fp, SEI_CURR_FPOS, freord,
fendian, ifno, serr);
  if (retc != OK)
    goto return_error;
  /* read check area from file */
  fseek(fp, 0L, SEEK_SET);
  /* must check that defined length of s is less than fpos;
   * until 3.01.01 fpos - 1 > 2 * AS_MAXCH, i.e. one byte too many (sec-11) */
  if (fpos <= 0 || fpos > 2 * AS_MAXCH) {
    smsg = "l";
    goto file_damage;
  }
  if (fread((void *) s, (size_t) fpos, 1, fp) != 1) {
    smsg = "m";
    goto file_damage;
  }
  if (swi_crc32((unsigned char *) s, (int) fpos) != ulng) {
    smsg = "n";
    goto file_damage;
  }
  fseek(fp, fpos+4, SEEK_SET);
  /************************************* 
   * read general constants            * 
   *************************************/
  /* clight, aunit, helgravconst, ratme, sunradius 
   * these constants are currently not in use */
  retc = do_fread(swed, (void *) &doubles[0], 8, 5, 8, fp, SEI_CURR_FPOS, freord,
fendian, ifno, serr);
  if (retc != OK)
    goto return_error;
  swed->gcdat.clight       = doubles[0];
  swed->gcdat.aunit        = doubles[1];
  swed->gcdat.helgravconst = doubles[2];
  swed->gcdat.ratme        = doubles[3];
  swed->gcdat.sunradius    = doubles[4];
  /************************************* 
   * read constants of planets         * 
   *************************************/
  for (kpl = 0; kpl < fdp->npl; kpl++) {
    retc = read_const_planet(swed, fdp, ifno, kpl, fp, freord, fendian, &smsg, serr);
    if (retc == RC_FILE_DAMAGE)
      goto file_damage;
    if (retc != OK)
      goto return_error;
  }
  return(OK);
file_damage:
  if (serr != NULL) {
    *serr = '\0';
    if (strlen(serr_file_damage) + strlen(fdp->fnam) + strlen(smsg) < AS_MAXCH) {
      sprintf(serr, serr_file_damage, fdp->fnam, smsg);
    }
  }
return_error:
  swe_ctx_close(swed);
  return(ERR);
}

/* SWISSEPH
 * reads from a file and, if necessary, reorders bytes 
 * targ 	target pointer
 * size		size of item to be read
 * count	number of items
 * corrsize	in what size should it be returned 
 *		(e.g. 3 byte int -> 4 byte int)
 * fp		file pointer
 * fpos		file position: if (fpos >= 0) then fseek
 * freord	reorder bytes or no
 * fendian	little/bigendian
 * ifno		file number
 * serr		error string
 */
static int do_fread(struct swe_data *swed, void *trg, int size, int count, int corrsize, FILE *fp, int32 fpos, int freord, int fendian, int ifno, char *serr)
{
  int i, j, k; 
  int totsize;
  unsigned char space[1000];
  unsigned char *targ = (unsigned char *) trg;
  totsize = size * count;
  if (fpos >= 0) 
    fseek(fp, fpos, SEEK_SET);
  /* if no byte reorder has to be done, and read size == return size */
  if (!freord && size == corrsize) {
    if (fread((void *) targ, (size_t) totsize, 1, fp) == 0) {
      if (serr != NULL) {
	strcpy(serr, "Ephemeris file is damaged (1). ");
	if (strlen(serr) + strlen(swed->fidat[ifno].fnam) < AS_MAXCH - 1) {
	  sprintf(serr, "Ephemeris file %s is damaged (2).", swed->fidat[ifno].fnam);
	}
      }
      return(ERR);
    } else
      return(OK);
  } else {
    // space[] limits a read with byte reordering (since 3.02; until 3.01.01
    // a damaged file overflowed it; T. van der Ham, 7-dec-2026, sec-09)
    if (totsize < 0 || totsize > (int) sizeof(space)) {
      if (serr != NULL)
	strcpy(serr, "Ephemeris file is damaged (5). ");
      return(ERR);
    }
    if (fread((void *) &space[0], (size_t) totsize, 1, fp) == 0) {
      if (serr != NULL) {
	strcpy(serr, "Ephemeris file is damaged (3). ");
	if (strlen(serr) + strlen(swed->fidat[ifno].fnam) < AS_MAXCH - 1) {
	  sprintf(serr, "Ephemeris file %s is damaged (4).", swed->fidat[ifno].fnam);
	}
      }
      return(ERR);
    }
    if (size != corrsize) {
      memset((void *) targ, 0, (size_t) count * corrsize);
    }
    for(i = 0; i < count; i++) {
      for (j = size-1; j >= 0; j--) {
	if (freord) {
	  k = size-j-1;
	} else {
	  k = j;
	}
        if (size != corrsize) {
          if ((fendian == SEI_FILE_BIGENDIAN && !freord) ||
              (fendian == SEI_FILE_LITENDIAN &&  freord))
	    k += corrsize - size;
	}
        targ[i*corrsize+k] = space[i*size+j];
      }
    }
  }
  return(OK);
}

/* SWISSEPH
 * adds reference orbit to chebyshew series (if SEI_FLG_ELLIPSE),
 * rotates series to mean equinox of J2000
 *
 * ipli		planet number
 */
static void rot_back(struct swe_data *swed, int ipli)
{
  int i;
  double t, tdiff;
  double qav, pav, dn;
  double omtild, com, som, cosih2;
  double x[MAXORD+1][3];
  double uix[3], uiy[3], uiz[3];
  double xrot, yrot, zrot;
  double *chcfx, *chcfy, *chcfz;
  double *refepx, *refepy;
  // epsilon as used in chopt.c
  // double eps2000 = 0.409092804;       	// eps 2000 in radians 
  double seps2000 = 0.39777715572793088;  	// sin(eps2000) 
  double ceps2000 = 0.91748206215761929;	// cos(eps2000) 
  struct plan_data *pdp = &swed->pldat[ipli];
  int nco = pdp->ncoe;
  t = pdp->tseg0 + pdp->dseg / 2;
  chcfx = pdp->segp;
  chcfy = chcfx + nco;
  chcfz = chcfx + 2 * nco;
  tdiff= (t - pdp->telem) / 365250.0;
  if (ipli == SEI_MOON) {
    dn = pdp->prot + tdiff * pdp->dprot;
    i = (int) (dn / TWOPI);
    dn -= i * TWOPI;
    qav = (pdp->qrot + tdiff * pdp->dqrot) * cos(dn);
    pav = (pdp->qrot + tdiff * pdp->dqrot) * sin(dn);
  } else {
    qav = pdp->qrot + tdiff * pdp->dqrot;
    pav = pdp->prot + tdiff * pdp->dprot;
  }
  /*calculate cosine and sine of average perihelion longitude. */
  for (i = 0; i < nco; i++) {
    x[i][0] = chcfx[i];
    x[i][1] = chcfy[i];
    x[i][2] = chcfz[i];
  }
  if (pdp->iflg & SEI_FLG_ELLIPSE) {
    refepx = pdp->refep;
    refepy = refepx + nco;
    omtild = pdp->peri + tdiff * pdp->dperi;
    i = (int) (omtild / TWOPI);
    omtild -= i * TWOPI;
    com = cos(omtild);
    som = sin(omtild);
    /*add reference orbit.  */ 
    for (i = 0; i < nco; i++) {
      x[i][0] = chcfx[i] + com * refepx[i] - som * refepy[i];
      x[i][1] = chcfy[i] + com * refepy[i] + som * refepx[i];
    }
  }
  /* construct right handed orthonormal system with first axis along
     origin of longitudes and third axis along angular momentum    
     this uses the standard formulas for equinoctal variables   
     (see papers by broucke and by cefola).      */
  cosih2 = 1.0 / (1.0 + qav * qav + pav * pav);
  /*     calculate orbit pole. */
  uiz[0] = 2.0 * pav * cosih2;
  uiz[1] = -2.0 * qav * cosih2;
  uiz[2] = (1.0 - qav * qav - pav * pav) * cosih2;
  /*     calculate origin of longitudes vector. */
  uix[0] = (1.0 + qav * qav - pav * pav) * cosih2;
  uix[1] = 2.0 * qav * pav * cosih2;
  uix[2] = -2.0 * pav * cosih2;
  /*     calculate vector in orbital plane orthogonal to origin of    
        longitudes.                                               */ 
  uiy[0] =2.0 * qav * pav * cosih2;
  uiy[1] =(1.0 - qav * qav + pav * pav) * cosih2;
  uiy[2] =2.0 * qav * cosih2;
  /*     rotate to actual orientation in space.         */ 
  for (i = 0; i < nco; i++) {
    xrot = x[i][0] * uix[0] + x[i][1] * uiy[0] + x[i][2] * uiz[0];
    yrot = x[i][0] * uix[1] + x[i][1] * uiy[1] + x[i][2] * uiz[1];
    zrot = x[i][0] * uix[2] + x[i][1] * uiy[2] + x[i][2] * uiz[2];
    if (fabs(xrot) + fabs(yrot) + fabs(zrot) >= 1e-14) 
      pdp->neval = i;
    x[i][0] = xrot;
    x[i][1] = yrot;
    x[i][2] = zrot;
    if (ipli == SEI_MOON) {
      /* rotate to j2000 equator */
      x[i][1] = ceps2000 * yrot - seps2000 * zrot;
      x[i][2] = seps2000 * yrot + ceps2000 * zrot;
    }
  }
  for (i = 0; i < nco; i++) {
    chcfx[i] = x[i][0];
    chcfy[i] = x[i][1];
    chcfz[i] = x[i][2];
  }
}

/* Adjust position from Earth-Moon barycenter to Earth
 *
 * xemb = hel./bar. position or velocity vectors of emb (input)
 *                                                  earth (output)
 * xmoon= geocentric position or velocity vector of moon
 */
void swi_embofs(double *xemb, double *xmoon)
{
  int i;
  for (i = 0; i <= 2; i++)
    xemb[i] -= xmoon[i] / (EARTH_MOON_MRAT + 1.0);
}

// returns data from internal file structures sweph.fidat
// used in last call to swe_calc() or swe_fixstar()
// ifno = 0     planet file sepl_xxx or jpl file
// ifno = 1     moon file semo_xxx  (obsolete)
// ifno = 2     main asteroid file seas_xxx (obsolete)
// ifno = 3     other asteroid or planetary moon file, if such object was computed
// ifno = 4     star file
// Return value: full file pathname, or NULL if no data
// tfstart = start date of file,
// tfend   = end data of fila,
// denum   = jpl ephemeris number 406 or 431 from which file was derived
// all three return values are zero for a jpl file or a star file.
const char *CALL_CONV swe_ctx_get_current_file_data(struct swe_data *swed, int ifno, double *tfstart, double *tfend, int *denum)
{
  if (ifno < 0 || ifno > 4) return NULL;
  struct file_data *pfp = &swed->fidat[ifno];
  if (strlen(pfp->fnam) == 0) return NULL;
  *tfstart = pfp->tfstart;
  *tfend = pfp->tfend;
  *denum = pfp->sweph_denum;
  return pfp->fnam;
}

const char *CALL_CONV swe_get_current_file_data(int ifno, double *tfstart, double *tfend, int *denum)
{
  return swe_ctx_get_current_file_data(&swed, ifno, tfstart, tfend, denum);
}

/* names of bodies: from the asteroid files and seasnam.txt (until 3.01
 * in sweph.c) */

/* catalog number at the start of a seasnam.txt line, or -1 for comment
 * and empty lines (the number may be in brackets) */
static int seasnam_line_number(char *s)
{
  char *sp = s;
  while (*sp == ' ' || *sp == '\t' || *sp == '(' || *sp == '[' || *sp == '{')
    sp++;
  if (!isdigit((int) *sp))
    return -1;
  return atoi(sp);
}

/* seasnam.txt is normally sorted by catalog number (mpc2seasnam.pl writes
 * it in MPCORB order, 895910 lines in 2026). Binary search over the file
 * positions; afterwards fp is at the start of a line not later than the
 * line of asteroid ipli, in a sorted file within a few kB of it. */
static void seasnam_seek(FILE *fp, int ipli)
{
  char si[AS_MAXCH];
  long lo = 0, hi, mid, pos;
  int n;
  if (fseek(fp, 0L, SEEK_END) != 0 || (hi = ftell(fp)) <= 0) {
    fseek(fp, 0L, SEEK_SET);
    return;
  }
  /* the line of ipli starts in [lo, hi]; lo is always a line start */
  while (hi - lo > 4096) {
    mid = lo + (hi - lo) / 2;
    fseek(fp, mid, SEEK_SET);
    n = -1;
    pos = hi;
    if (fgets(si, AS_MAXCH, fp) != NULL) {	/* skip rest of a line */
      pos = ftell(fp);
      while (pos < hi && fgets(si, AS_MAXCH, fp) != NULL) {
	if ((n = seasnam_line_number(si)) >= 0)
	  break;
	pos = ftell(fp);
      }
    }
    if (n < 0 || pos >= hi)
      hi = mid;
    else if (n < ipli)
      lo = pos;
    else
      hi = pos;
  }
  fseek(fp, lo, SEEK_SET);
}

char *CALL_CONV swe_ctx_get_planet_name(struct swe_data *swed, int ipl, char *s) 
{
  int i;
  int32 retc;
  double xp[6];
  swi_init_swed_if_start(swed);
  /* function calls for Pluto with asteroid number 134340
   * are treated as calls for Pluto as main body SE_PLUTO */
  if (ipl == SE_AST_OFFSET + 134340)
    ipl = SE_PLUTO;
  if (ipl != 0 && ipl == swed->i_saved_planet_name) {
    strcpy(s, swed->saved_planet_name);
    return s;
  }
  switch(ipl) {
    case SE_SUN: 
      strcpy(s, SE_NAME_SUN);
      break;
    case SE_MOON: 
      strcpy(s, SE_NAME_MOON);
      break;
    case SE_MERCURY: 
      strcpy(s, SE_NAME_MERCURY);
      break;
    case SE_VENUS: 
      strcpy(s, SE_NAME_VENUS);
      break;
    case SE_MARS: 
      strcpy(s, SE_NAME_MARS);
      break;
    case SE_JUPITER: 
      strcpy(s, SE_NAME_JUPITER);
      break;
    case SE_SATURN: 
      strcpy(s, SE_NAME_SATURN);
      break;
    case SE_URANUS: 
      strcpy(s, SE_NAME_URANUS);
      break;
    case SE_NEPTUNE: 
      strcpy(s, SE_NAME_NEPTUNE);
      break;
    case SE_PLUTO: 
      strcpy(s, SE_NAME_PLUTO);
      break;
    case SE_MEAN_NODE: 
      strcpy(s, SE_NAME_MEAN_NODE);
      break;
    case SE_TRUE_NODE: 
      strcpy(s, SE_NAME_TRUE_NODE);
      break;
    case SE_MEAN_APOG: 
      strcpy(s, SE_NAME_MEAN_APOG);
      break;
    case SE_OSCU_APOG: 
      strcpy(s, SE_NAME_OSCU_APOG);
      break;  
    case SE_INTP_APOG: 
      strcpy(s, SE_NAME_INTP_APOG);
      break;  
    case SE_INTP_PERG: 
      strcpy(s, SE_NAME_INTP_PERG);
      break;  
    case SE_EARTH: 
      strcpy(s, SE_NAME_EARTH);
      break;
    case SE_CHIRON: 
    case SE_AST_OFFSET + MPC_CHIRON: 
      strcpy(s, SE_NAME_CHIRON);
      break;
    case SE_PHOLUS: 
    case SE_AST_OFFSET + MPC_PHOLUS: 
      strcpy(s, SE_NAME_PHOLUS);
      break;
    case SE_CERES: 
    case SE_AST_OFFSET + MPC_CERES: 
      strcpy(s, SE_NAME_CERES);
      break;
    case SE_PALLAS: 
    case SE_AST_OFFSET + MPC_PALLAS: 
      strcpy(s, SE_NAME_PALLAS);
      break;
    case SE_JUNO: 
    case SE_AST_OFFSET + MPC_JUNO: 
      strcpy(s, SE_NAME_JUNO);
      break;
    case SE_VESTA: 
    case SE_AST_OFFSET + MPC_VESTA: 
      strcpy(s, SE_NAME_VESTA);
      break;
    default: 
      /* fictitious planets */
      if (ipl >= SE_FICT_OFFSET && ipl <= SE_FICT_MAX) {
        swi_get_fict_name(swed, ipl - SE_FICT_OFFSET, s);
        break;
      }
      /* asteroids */
      if (ipl > SE_PLMOON_OFFSET || ipl > SE_AST_OFFSET) { // 2nd condition obsolete
	/* if name is already available */
	if (ipl == swed->fidat[SEI_FILE_ANY_AST].ipl[0]) {
	  strcpy(s, swed->fidat[SEI_FILE_ANY_AST].astnam);
        /* else try to get it from ephemeris file */
	} else {
	  retc = swi_sweph(swed, J2000, ipl, SEI_FILE_ANY_AST, 0, NULL, NO_SAVE, xp, NULL);
	  if (retc != ERR && retc != NOT_AVAILABLE) {
	    strcpy(s, swed->fidat[SEI_FILE_ANY_AST].astnam);
	  } else {
	    if (ipl > SE_AST_OFFSET) {
	      sprintf(s, "%d: not found (asteroid)", ipl - SE_AST_OFFSET);
	    } else {
	      sprintf(s, "%d: not found (planetary moon)", ipl);
	    }
	  }
	}
        /* If there is a provisional designation only in ephemeris file,
         * we look for a name in seasnam.txt, which can be updated by
         * the user.
         * Some old ephemeris files return a '?' in the first position.
         * There are still a couple of unnamed bodies that got their
         * provisional designation before 1925, when the current method
         * of provisional designations was introduced. They have an 'A'
         * as the first character, e.g. A924 RC. 
         * The file seasnam.txt may contain comments starting with '#'.
         * There must be at least two columns: 
         * 1. asteroid catalog number
         * 2. asteroid name
         * The asteroid number may or may not be in brackets
         */
        if (ipl > SE_AST_OFFSET && (s[0] == '?' || isdigit((int) s[1]))) {
          int ipli = (int) (ipl - SE_AST_OFFSET), iplf = 0;
          FILE *fp;
          char si[AS_MAXCH], *sp, *sp2;
          if ((fp = swi_fopen(swed, -1, SE_ASTNAMFILE, swed->ephepath, NULL)) != NULL) {
           /* pass 0: binary search (sorted file); pass 1, only if the
            * number was not found: whole file, as before (unsorted file) */
           int pass, found = FALSE;
           for (pass = 0; pass < 2 && !found; pass++) {
            if (pass == 0)
              seasnam_seek(fp, ipli);
            else
              fseek(fp, 0L, SEEK_SET);
            iplf = 0;
            while(ipli != iplf && (sp = fgets(si, AS_MAXCH, fp)) != NULL) {
              while (*sp == ' ' || *sp == '\t' 
                     || *sp == '(' || *sp == '[' || *sp == '{')
                sp++;
              if (*sp == '#' || *sp == '\r' || *sp == '\n' || *sp == '\0')
                continue;
              /* catalog number of body of current line */
              iplf = atoi(sp);
              if (pass == 0 && iplf > ipli)
                break;	/* sorted file: ipli is not in it */
              if (ipli != iplf)
                continue;
              found = TRUE;
              /* set pointer after catalog number */
              sp = strpbrk(sp, " \t");
              if (sp == NULL)
                continue; /* there is no name */
              while (*sp == ' ' || *sp == '\t')
                sp++;
              sp2 = strpbrk(sp, "#\r\n");
              if (sp2 != NULL)
                *sp2 = '\0'; 
              if (*sp == '\0')
                continue;
              swi_right_trim(sp);
              strcpy(s, sp);
            }
           }
            fclose(fp);
          }
        }
      } else  {
	i = ipl;
	sprintf(s, "%d", i);
      }
      break;
  }
  if (strlen(s) < 80) {
    swed->i_saved_planet_name = ipl;
    strcpy(swed->saved_planet_name, s);
  }
  return s;
}

char *CALL_CONV swe_get_planet_name(int ipl, char *s)
{
  return swe_ctx_get_planet_name(&swed, ipl, s);
}
