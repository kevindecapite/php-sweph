/* SWISSEPH

   Fixed stars: star files, search by name and number, positions and
   magnitudes (until 3.01 part of sweph.c)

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

/* function formats the input search name of a star:
 * - remove white spaces
 * - traditional name to lower case (Bayer designation remains as it is)
 */
static int32 fixstar_format_search_name(char *star, char *sstar, char *serr)
{
  char *sp;
  size_t cmplen;
  strncpy(sstar, star, SWI_STAR_LENGTH);
  sstar[SWI_STAR_LENGTH] = '\0';
  // remove whitespaces from search name
  while ((sp = strchr(sstar, ' ')) != NULL)
    swi_strcpy(sp, sp+1);
  /* traditional name of star to lower case;
   * keep uppercase with Bayer/Flamsteed designations after comma */
  for (sp = sstar; *sp != '\0' && *sp != ','; sp++) 
    *sp = tolower((int) *sp);
  cmplen = strlen(sstar);
  if (cmplen == 0) {
    if (serr != NULL)
      sprintf(serr, "swe_fixstar(): star name empty");
    return ERR; 
  }
  return OK;
}

/* function saves a fixstar in fixed stars list
 */
static int32 save_star_in_struct(struct swe_data *swed, int nrecs, struct fixed_star *fstp, char *serr)
{
  int sizestru = sizeof(struct fixed_star);
  struct fixed_star *ftarget, *fs;
  char *serr_alloc = "error in function load_all_fixed_stars(): could not resize fixed stars array";
  // on failure the old array stays in swed->fixed_stars, and
  // load_all_fixed_stars() frees it (until 3.01 it was lost)
  if ((fs = (struct fixed_star *) realloc(swed->fixed_stars, nrecs * sizestru)) == NULL) {
    if (serr != NULL) strcpy(serr, serr_alloc);
    return ERR;
  }
  swed->fixed_stars = fs;
  ftarget = swed->fixed_stars + (nrecs - 1);
  memcpy((void *) ftarget, (void *) fstp, sizestru);
  ftarget->recno = nrecs;
  return OK;
}

/* function for sorting fixed stars with qsort() */
static int CMP_CALL_CONV fixedstar_name_compare(const void *star1, const void *star2)
{
  const struct fixed_star *fs1 = (const struct fixed_star *) star1;
  const struct fixed_star *fs2 = (const struct fixed_star *) star2;
  int r = strcmp(fs1->skey, fs2->skey);
  /* one key for several records (e.g. a name used for two stars): keep the
   * order of the star file; qsort() and bsearch() leave the order and the
   * element found among equal keys unspecified (until 27-nov-2026) */
  if (r == 0)
    r = fs1->recno - fs2->recno;
  return r;
}

/* help function for finding a fixed star with bsearch() */
static int CMP_CALL_CONV fstar_node_compare(const void *node1, const void *node2)
{
  const struct fixed_star *n1 = (const struct fixed_star *) node1;
  const struct fixed_star *n2 = (const struct fixed_star *) node2;
  return strcmp(n1->skey, n2->skey);
}

static int32 fixstar_cut_string(struct swe_data *swed, char *srecord, char *star, struct fixed_star *stardata, char *serr);

// opens the star file into swed->fixfp: sefstars.txt in the ephemeris path,
// else the old fixstars.cat there; without a file (since 3.02) the built-in
// stars swi_builtin_stars[] (swed->fixstar_builtin, fixfp stays NULL; not
// with SE3_NOBUILTIN); the search happens once, until swe_close() or
// swe_set_ephe_path(); ERR if nothing, with the message of the first search
static int32 open_star_file(struct swe_data *swed, char *serr)
{
  swed->is_old_starfile = FALSE;
  if (swed->fixstar_builtin)
    return OK;
  if ((swed->fixfp = swi_fopen(swed, SEI_FILE_FIXSTAR, SE_STARFILE, swed->ephepath, serr)) != NULL)
    return OK;
  if ((swed->fixfp = swi_fopen(swed, SEI_FILE_FIXSTAR, SE_STARFILE_OLD, swed->ephepath, NULL)) != NULL) {
    swed->is_old_starfile = TRUE;
    return OK;
  }
#ifndef SE3_NOBUILTIN
  swed->fixstar_builtin = TRUE;
  strcpy(swed->fidat[SEI_FILE_FIXSTAR].fnam, SE_STARFILE);
  if (serr != NULL)
    *serr = '\0';
  return OK;
#endif
  /* no fixed star file available, error message is already in serr. */
  return ERR;
}

// parses one data record of the star file into stardata (for the program
// mkbuiltin, which writes the built-in stars; since 3.02)
int32 swi_fixstar_parse_record(struct swe_data *swed, char *srecord, struct fixed_star *stardata, char *serr)
{
  char s[AS_MAXCH + 20];
  strncpy(s, srecord, AS_MAXCH + 19);
  s[AS_MAXCH + 19] = '\0';
  return fixstar_cut_string(swed, s, NULL, stardata, serr);
}

// the star name that swe_fixstar() and swe_fixstar_mag() return: as
// fixstar_cut_string() writes it, "name,bayer" only if short enough
static void star_name_of_record(struct fixed_star *stardata, char *star)
{
  strcpy(star, stardata->starname);
  if (strlen(stardata->starname) + strlen(stardata->starbayer) + 1 < SWI_STAR_LENGTH - 1)
    sprintf(star + strlen(star), ",%s", stardata->starbayer);
}

/* function cuts a comma-separated fixed star data record from sefstars.txt
 * and fills it into a struct fixed_star.
 */
static int32 fixstar_cut_string(struct swe_data *swed, char *srecord, char *star, struct fixed_star *stardata, char *serr)
{
  int i;
  char s[AS_MAXCH + 20];
  char *sde_d;
  char *cpos[20];
  double epoch, radv, parall, mag;
  double ra_s, ra_pm, de_pm, ra, de;
  double ra_h, ra_m, de_d, de_m, de_s;
  strcpy(s, srecord);
  i = swi_cutstr(s, ",", cpos, 20);
  /* return trad. name, nomeclature name */
  swi_right_trim(cpos[0]);
  swi_right_trim(cpos[1]);
  if (i < 14) {
    if (serr != NULL) {
      if (i >= 2) {
	// fields cut to 80 bytes (until 3.01.01 long fields overflowed serr;
	// T. van der Ham, 7-dec-2026, sec-08)
	sprintf(serr, "data of star '%.80s,%.80s' incomplete", cpos[0], cpos[1]);
      } else {
        if (strlen(s) > 200) s[200] = '\0';
	sprintf(serr, "invalid line in fixed stars file: '%s'", s);
      }
    }
    return ERR;
  }
  if (strlen(cpos[0]) > SWI_STAR_LENGTH)
    cpos[0][SWI_STAR_LENGTH] = '\0';
  if (strlen(cpos[1]) > SWI_STAR_LENGTH-1)
    cpos[1][SWI_STAR_LENGTH-1] = '\0';
  if (star != NULL) {
    strcpy(star, cpos[0]);
    if (strlen(cpos[0]) + strlen(cpos[1]) + 1 < SWI_STAR_LENGTH - 1)
      sprintf(star + strlen(star), ",%s", cpos[1]);
  }
  strcpy(stardata->starname, cpos[0]);
  strcpy(stardata->starbayer, cpos[1]);
  // star data
  epoch = atof(cpos[2]);
  ra_h = atof(cpos[3]);
  ra_m = atof(cpos[4]);
  ra_s = atof(cpos[5]);
  de_d = atof(cpos[6]);
  sde_d = cpos[6];
  de_m = atof(cpos[7]);
  de_s = atof(cpos[8]);
  ra_pm = atof(cpos[9]);
  de_pm = atof(cpos[10]);
  radv = atof(cpos[11]);
  parall = atof(cpos[12]);
  if (parall < 0) parall = -parall;	// to fix bug like old Rasalgheti
  mag = atof(cpos[13]);
  /****************************************
   * position and speed (equinox)
   ****************************************/
  /* ra and de in degrees */
  ra = (ra_s / 3600.0 + ra_m / 60.0 + ra_h) * 15.0;
  if (strchr(sde_d, '-') == NULL) {
    de = de_s / 3600.0 + de_m / 60.0 + de_d;
  } else {
    de = -de_s / 3600.0 - de_m / 60.0 + de_d;
  }
  /* speed in ra and de, degrees per century */
  if (swed->is_old_starfile == TRUE) {
    ra_pm = ra_pm * 15 / 3600.0;
    de_pm = de_pm / 3600.0;
  } else {
    ra_pm = ra_pm / 10.0 / 3600.0;
    de_pm = de_pm / 10.0 / 3600.0;
    parall /= 1000.0;
  }
  /* parallax, degrees */
  if (parall > 1) {
    parall = (1 / parall / 3600.0);
  } else {
    parall /= 3600;
  }
  /* radial velocity in AU per century */
  radv *= KM_S_TO_AU_CTY;
  /*printf("ra=%.17f,de=%.17f,ma=%.17f,md=%.17f,pa=%.17f,rv=%.17f\n",ra,de,ra_pm,de_pm,parall,radv);*/
  /* radians */
  ra *= DEGTORAD;
  de *= DEGTORAD;
  ra_pm *= DEGTORAD;
  de_pm *= DEGTORAD;
  ra_pm /= cos(de); /* catalogues give proper motion in RA as great circle */
  parall *= DEGTORAD;
  stardata->epoch = epoch;
  stardata->ra = ra;
  stardata->de = de;
  stardata->ramot = ra_pm;
  stardata->demot = de_pm;
  stardata->parall = parall;
  stardata->radvel = radv;
  stardata->mag = mag;
  return OK;
}

/* function loads all fixed stars from file sefstars.txt,
 * into swed.fixed_stars, which is a pointer to an array
 * of struct fixed_stars.
 * Every star has a record with its Bayer/Flamsteed designation 
 * as its search key.
 * Every star also has a record with its sequential number in
 * the file as its search key. (Good for calculating all stars in a loop.)
 * If a star has a traditional name, we create a record that has 
 * this name as its search key.
 * The array is sorted in ascending order by search key. 
 *
 * If an error occurs, the function returns value ERR.
 * If the stars were loaded at an earlier time the function returns
 * value -2, without doing anything and without error string.
 * On success, the function returns value OK.
 * */
static int32 load_all_fixed_stars(struct swe_data *swed, char *serr) 
{
  int32 retc = OK;
  int nstars = 0, nrecs = 0, nnamed = 0, ibuiltin;
  char s[AS_MAXCH], *sp;
  char srecord[AS_MAXCH];
  struct fixed_star fstdata;
  char last_starbayer[SWI_STAR_LENGTH + 1];
  *last_starbayer = '\0';
  if (swed->n_fixstars_records > 0) {
    return -2;
  }
  if (swed->fixfp == NULL && open_star_file(swed, serr) == ERR)
    return ERR;
  if (swed->fixfp != NULL)
    rewind(swed->fixfp);
  swed->fixed_stars = NULL;
  // the records of the star file, or of the built-in stars (since 3.02)
  for (ibuiltin = 0; ; ) {
    if (swed->fixstar_builtin) {
      if (ibuiltin >= swi_builtin_nstars)
        break;
      fstdata = swi_builtin_stars[ibuiltin++];
    } else {
      if (fgets(s, AS_MAXCH, swed->fixfp) == NULL)
        break;
      // skip comment lines
      if (*s == '#') continue;
      if (*s == '\n') continue;
      if (*s == '\r') continue;
      if (*s == '\0') continue;
      strcpy(srecord, s);
      retc = fixstar_cut_string(swed, srecord, NULL, &fstdata, serr);
      if (retc == ERR) goto return_err;
    }
    // if star has a traditional name, save it with that name as its search key
    if (*fstdata.starname != '\0') {
      nrecs++;
      nnamed++;
      strcpy(fstdata.skey, fstdata.starname);
      // remove white spaces from star name
      while ((sp = strchr(fstdata.skey, ' ')) != NULL)
	swi_strcpy(sp, sp+1);
      // star name to lowercase and compare with search string
      for (sp = fstdata.skey; *sp != '\0'; sp++) 
	*sp = tolower((int) *sp);
      if ((retc = save_star_in_struct(swed, nrecs, &fstdata, serr)) == ERR) goto return_err;
    }
    // also save it with Bayer designation as search key;
    // only if it has not been saved already
    if (strcmp(fstdata.starbayer, last_starbayer) == 0)
      continue;
    nstars++;
    nrecs++;
    //sprintf(fstdata.skey, "~%s", fstdata.starbayer); // ~ sorts after alnum
    sprintf(fstdata.skey, ",%s", fstdata.starbayer); // , sorts before alnum
    // remove white spaces from star bayer name
    while ((sp = strchr(fstdata.skey, ' ')) != NULL)
      swi_strcpy(sp, sp+1);
    strcpy(last_starbayer, fstdata.starbayer);
    if ((retc = save_star_in_struct(swed, nrecs, &fstdata, serr)) == ERR) goto return_err;
    // also save it with sequential star number as search key (NO!!!!)
    // nrecs++;
    // sprintf(fstdata.skey, "%07d", nstars);
    // if ((retc = save_star_in_struct(nrecs, &fstdata, serr)) == ERR) return ERR;
  }
  swed->n_fixstars_real = nstars;
  swed->n_fixstars_named = nnamed;
  swed->n_fixstars_records = nrecs;
  // fprintf(stderr, "nstars=%d, nrecords=%d\n", nstars, nrecs);	
  // an empty star file: no array, nothing to sort (since 3.02; until 3.01
  // qsort() got a null pointer, undefined by the C standard)
  if (nrecs > 0 && swed->fixed_stars != NULL)
    (void) qsort ((void *) swed->fixed_stars, (size_t) nrecs, sizeof (struct fixed_star),
                    (int (CMP_CALL_CONV *)(const void *,const void *))(fixedstar_name_compare));
  return retc;
  return_err:
  // a partly read star file: free the array; n_fixstars_records is still 0,
  // so swe_close() would not free it, and the next call would lose it
  // (until 3.01)
  if (swed->fixed_stars != NULL) {
    free(swed->fixed_stars);
    swed->fixed_stars = NULL;
  }
  return ERR;
}

/* function calculates a fixstar from a star data struct 
 * input:
 * struct fixed_star stardata      fixed star data struct
 * double tjd        julian daynumber 
 * int32 iflag       SEFLG_ specifications
 * output:
 * char *star        star name, Bayer designation
 * double xx[6]      position and speed
 * char *serr        error return string
 */
/* position of a fixed star from its parsed data, for both families of
 * functions; with star != NULL the name "name,bayer" is written into star
 * (swe_fixstar2()); swe_fixstar() writes its name itself (until 3.01 it
 * passed the record of the star file, which was parsed here) */
static int32 fixstar_calc(struct swe_data *swed, struct fixed_star *stardata, double tjd, int32 iflag, char *star, double *xx, char *serr)
{
  int i;
  int32 retc = OK;
  double epoch, radv, parall;
  double ra_pm, de_pm, ra, de, t;
  double daya[2], rdist, rdot, r, vr, *v;
  double x[6], xxsv[6], xobs[6], xobs_dt[6], *xpo = NULL, *xpo_dt = NULL;
  double xearth[6], xearth_dt[6], xsun[6], xsun_dt[6];
  double dt = PLAN_SPEED_INTV * 0.1;
  int32 epheflag, iflgsave;
  struct epsilon *oe = &swed->oec2000;
  iflgsave = iflag;
  iflag |= SEFLG_SPEED; /* we need this in order to work correctly */
  if (serr != NULL)
    *serr = '\0';
  iflag = swi_plaus_iflag(swed, iflag, -1, tjd, serr);
  epheflag = iflag & SEFLG_EPHMASK;
  if (swi_init_swed_if_start(swed) == 1 && serr != NULL) {
    strcpy(serr, "Please call swe_set_ephe_path() or swe_set_jplfile() before calling swe_fixstar() or swe_fixstar_ut()");
  }
  if (swed->last_epheflag != epheflag) {
    swi_free_planets(swed);
    /* close and free ephemeris files */
    if (swed->jpl_file_is_open) {
      swi_close_jpl_file(swed);
      swed->jpl_file_is_open = FALSE;
    }
    for (i = 0; i < SEI_NEPHFILES; i ++) {
      swi_swed_fclose(swed, i);
    }
    swed->last_epheflag = epheflag;
  }
  /* high precision speed prevails fast speed */
  /* JPL Horizons is only reproduced with SEFLG_JPLEPH */
  if (iflag & SEFLG_SIDEREAL && !swed->ayana_is_set)
    swe_ctx_set_sid_mode(swed, SE_SIDM_FAGAN_BRADLEY, 0, 0);
  /****************************************** 
   * obliquity of ecliptic 2000 and of date * 
   ******************************************/
  swi_check_ecliptic(swed, tjd, iflag);
  /******************************************
   * nutation                               * 
   ******************************************/
  swi_check_nutation(swed, tjd, iflag);
  if (star != NULL)
    sprintf(star, "%s,%s", stardata->starname, stardata->starbayer);
  epoch = stardata->epoch;
  ra_pm = stardata->ramot; de_pm = stardata->demot;
  radv = stardata->radvel; parall = stardata->parall; 
  ra = stardata->ra; de = stardata->de;
  if (epoch == 1950) {
    t= (tjd - B1950);	/* days since 1950.0 */
  } else { /* epoch == 2000 */
    t= (tjd - J2000);	/* days since 2000.0 */
  }
  x[0] = ra;
  x[1] = de;
  x[2] = 1;	
  if (parall == 0) {
    rdist = 1000000000;  
  } else {
    rdist = 1.0 / (parall * RADTODEG * 3600) * PARSEC_TO_AUNIT;	
    //rdist += t * radv / 36525.0;
  }
// rdist = 10000;  // to reproduce pre-SE2.07 star positions
  x[2] = rdist;
  x[3] = ra_pm / 36525.0;
  x[4] = de_pm / 36525.0;
  x[5] = radv / 36525.0;
  // Cartesian space motion vector
  swi_polcart_sp(x, x);
  /******************************************
   * FK5
   ******************************************/
  if (epoch == 1950) {
    swi_FK4_FK5(x, B1950);
    swi_precess(swed, x, B1950, 0, J_TO_J2000);
    swi_precess(swed, x+3, B1950, 0, J_TO_J2000);
  } 
  /* FK5 to ICRF, if jpl ephemeris is referred to ICRF.
   * With data that are already ICRF, epoch = 0 */
  if (epoch != 0) {
    swi_icrs2fk5(x, iflag, TRUE); /* backward, i. e. to icrf */
    /* with ephemerides < DE403, we now convert to J2000 */
    if (swi_get_denum(swed, SEI_SUN, iflag) >= 403) {
      swi_bias(swed, x, J2000, SEFLG_SPEED, FALSE);
    }
  }
  /**************************************************** 
   * earth/sun 
   * for parallax, light deflection, and aberration,
   ****************************************************/
  /* also with SEFLG_HELCTR, which needs the Sun for the parallax (until
   * 11-dec-2026 not computed then: the Sun of an earlier call was used) */
  if (!(iflag & SEFLG_BARYCTR)) {
    if ((retc =  swi_main_planet_bary(swed, tjd - dt, SEI_EARTH, epheflag, iflag, NO_SAVE, xearth_dt, xearth_dt, xsun_dt, NULL, serr)) != OK) {
      return ERR;
    }
    if ((retc =  swi_main_planet_bary(swed, tjd, SEI_EARTH, epheflag, iflag, DO_SAVE, xearth, xearth, xsun, NULL, serr)) != OK) {
      return ERR;
    }
  }
  /************************************
   * observer: geocenter or topocenter
   ************************************/
  /* if topocentric position is wanted  */
  if (iflag & SEFLG_TOPOCTR) { 
    if (swi_get_observer(swed, tjd - dt, iflag | SEFLG_NONUT, NO_SAVE, xobs_dt, serr) != OK)
      return ERR;
    if (swi_get_observer(swed, tjd, iflag | SEFLG_NONUT, NO_SAVE, xobs, serr) != OK)
      return ERR;
    /* barycentric position of observer */
    for (i = 0; i <= 5; i++) {
      xobs[i] = xobs[i] + xearth[i];	
      xobs_dt[i] = xobs_dt[i] + xearth_dt[i];	
    }
  } else if (!(iflag & SEFLG_BARYCTR) && !(iflag & SEFLG_HELCTR)) {
    /* barycentric position of geocenter */
    for (i = 0; i <= 5; i++) {
      xobs[i] = xearth[i];
      xobs_dt[i] = xearth_dt[i];
    }
  }
  /************************************
   * position and speed at tjd        *
   ************************************/
  /* for parallax */ 
  if (iflag & SEFLG_HELCTR) {
    xpo = xsun;//psdp->x;
    xpo_dt = xsun_dt; 
  } else if (iflag & SEFLG_BARYCTR) {
    xpo = NULL;		/* no parallax, if barycentric */
    xpo_dt = NULL;
  } else {
    xpo = xobs;
    xpo_dt = xobs_dt;
  }
  if (xpo == NULL) {
    for (i = 0; i <= 2; i++) {
      x[i] += t * x[i+3];	
    }
  } else {
    for (i = 0; i <= 2; i++) {
      x[i] += t * x[i+3];
      x[i] -= xpo[i];
      x[i+3] -= xpo[i+3];
    }
  }
  /* distance speed from the geometric position and velocity. Aberration
   * and light deflection turn the direction and keep the distance, but
   * their speeds come from differences of positions as long as the star's
   * distance: rounding noise up to 3e-10 of the distance per day, up to
   * 100 % of the distance speed (30-nov-2026). The radial component of the
   * velocity is set to rdot before the conversion to polar coordinates. */
  v = x + 3;
  rdot = dot_prod(x, v) / sqrt(square_sum(x));
  /************************************
   * relativistic deflection of light *
   ************************************/
  if ((iflag & SEFLG_TRUEPOS) == 0 && (iflag & SEFLG_NOGDEFL) == 0) {
    swi_deflect_light(swed, x, 0, iflag & SEFLG_SPEED);
  }
  /**********************************
   * 'annual' aberration of light   *
   * speed is incorrect !!!         *
   **********************************/
  if ((iflag & SEFLG_TRUEPOS) == 0 && (iflag & SEFLG_NOABERR) == 0)
    swi_aberr_light_ex(x, xpo, xpo_dt, dt, iflag & SEFLG_SPEED);
  /* ICRS to J2000 */
  if (!(iflag & SEFLG_ICRS) && (swi_get_denum(swed, SEI_SUN, iflag) >= 403 || (iflag & SEFLG_BARYCTR))) {
    swi_bias(swed, x, tjd, iflag, FALSE);
  }/**/
  /* save J2000 coordinates; required for sidereal positions */
  for (i = 0; i <= 5; i++)
    xxsv[i] = x[i];
  /************************************************
   * precession, equator 2000 -> equator of date *
   ************************************************/
  /*x[0] = -0.374018403; x[1] = -0.312548592; x[2] = -0.873168719;*/
  if ((iflag & SEFLG_J2000) == 0) {
    swi_precess(swed, x, tjd, iflag, J2000_TO_J);
    if (iflag & SEFLG_SPEED)
      swi_precess_speed(swed, x, tjd, iflag, J2000_TO_J);
    oe = &swed->oec;
  } else
    oe = &swed->oec2000;
  /************************************************
   * nutation                                     *
   ************************************************/
  if (!(iflag & SEFLG_NONUT))
    swi_nutate(swed, x, iflag, FALSE);
if ((0)) {
  double r = sqrt(x[0] * x[0] + x[1] * x[1] + x[2] * x[2]);
  printf("%.17f %.17f %f\n", x[0]/r, x[1]/r, x[2]/r);
}
  /************************************************
   * transformation to ecliptic.                  *
   * with sidereal calc. this will be overwritten *
   * afterwards.                                  *
   ************************************************/
  if ((iflag & SEFLG_EQUATORIAL) == 0) {
    swi_coortrf2(x, x, oe->seps, oe->ceps);
    if (iflag & SEFLG_SPEED)
      swi_coortrf2(x+3, x+3, oe->seps, oe->ceps);
    if (!(iflag & SEFLG_NONUT)) {
      swi_coortrf2(x, x, swed->nut.snut, swed->nut.cnut);
      if (iflag & SEFLG_SPEED)
	swi_coortrf2(x+3, x+3, swed->nut.snut, swed->nut.cnut);
    }
    if (iflag & SEFLG_SPEED)
      swi_ecl_speed_obliquity_rate(swed, x, oe, iflag);
  }
//  printf("%.17f, %.17f\n", x[0], x[3]);
  /************************************
   * sidereal positions               *
   ************************************/
  if (iflag & SEFLG_SIDEREAL) {
    /* rigorous algorithm */
    if (swed->sidd.sid_mode & SE_SIDBIT_ECL_T0) {
      if (swi_trop_ra2sid_lon(swed, xxsv, x, xxsv, iflag) != OK)
        return ERR;
      if (iflag & SEFLG_EQUATORIAL) {
        for (i = 0; i <= 5; i++)
          x[i] = xxsv[i];
      }
    /* project onto solar system equator */
    } else if (swed->sidd.sid_mode & SE_SIDBIT_SSY_PLANE) {
      if (swi_trop_ra2sid_lon_sosy(swed, xxsv, x, iflag) != OK)
	return ERR;
      if (iflag & SEFLG_EQUATORIAL) {
        for (i = 0; i <= 5; i++)
          x[i] = xxsv[i];
      }
    /* traditional algorithm */
    } else {
      swi_cartpol_sp(x, x); 
      // ACHTUNG: siehe Z. 2770!!!!!
      if (swi_get_ayanamsa_with_speed(swed, tjd, iflag, daya, serr) == ERR)
        return ERR;
      x[0] -= daya[0] * DEGTORAD;
      x[3] -= daya[1] * DEGTORAD;
      swi_polcart_sp(x, x); 
    }
  } 
  /* distance speed = rdot (see above) */
  v = x + 3;
  r = sqrt(square_sum(x));
  vr = dot_prod(x, v) / r;
  for (i = 0; i <= 2; i++)
    x[i+3] += (rdot - vr) * x[i] / r;
  /************************************************
   * transformation to polar coordinates          *
   ************************************************/
  if ((iflag & SEFLG_XYZ) == 0)
    swi_cartpol_sp(x, x); 
  /********************** 
   * radians to degrees *
   **********************/
  if ((iflag & SEFLG_RADIANS) == 0 && (iflag & SEFLG_XYZ) == 0) {
    for (i = 0; i < 2; i++) {
      x[i] *= RADTODEG;
      x[i+3] *= RADTODEG;
    }
  }
  for (i = 0; i <= 5; i++)
    xx[i] = x[i];
  if (!(iflgsave & SEFLG_SPEED)) {
    for (i = 3; i <= 5; i++)
      xx[i] = 0;
  }
  /* if no ephemeris has been specified, do not return chosen ephemeris */
  if ((iflgsave & SEFLG_EPHMASK) == 0)
    iflag = iflag & ~SEFLG_DEFAULTEPH;
  iflag = iflag & ~SEFLG_SPEED;
  return iflag;
}

/* function searches a star in fixed stars list, i.e. the data loaded from file 
 * sefstars.txt
 */
static int32 search_star_in_list(struct swe_data *swed, char *sstar, struct fixed_star *stardata, char *serr)
{
  int i, star_nr = 0, ndata = 0, len;
  char *sp;
  char searchkey[AS_MAXCH];
  AS_BOOL is_bayer = FALSE;
  struct fixed_star *stardatap;
  struct fixed_star *stardatabegp;
  if (*sstar == ',') {
    is_bayer = TRUE;
  } else if (isdigit((int) *sstar)) {
    star_nr = atoi(sstar);
  } else {
    if ((sp = strchr(sstar, ',')) != NULL) {
      swi_strcpy(sstar, sp);
      is_bayer = TRUE;
    }
  }
  if (star_nr > 0) {
    if (star_nr > swed->n_fixstars_real) {
      if (serr != NULL) 
	sprintf(serr, "error, swe_fixstar(): sequential fixed star number %d is not available", star_nr);
      return ERR;
    }
    *stardata = swed->fixed_stars[star_nr - 1]; // keys start from 1
    //printf("seq.number: %s, %s, %s, %f\n", stardata.skey, stardata.starname, stardata.starbayer, stardata.mag);
    return OK;
  /* traditional name with wildcard '%' at end of string */
  } else if (!is_bayer && (sp = strchr(sstar, '%')) != NULL) {
    stardatabegp = &(swed->fixed_stars[swed->n_fixstars_real]);
    ndata = swed->n_fixstars_named;
    if (sp - sstar != strlen(sstar) - 1) {
      if (serr != NULL)
	sprintf(serr, "error, swe_fixstar(): invalid search string %s", sstar);
      return ERR;
    }
    strcpy(searchkey, sstar);
    len = (int) (strlen(sstar) - 1);
    searchkey[len] = '\0';
    for (i = 0; i < ndata; i++) {
      if (strncmp(stardatabegp[i].skey, sstar, len) == 0) {
        *stardata = stardatabegp[i];
	return OK;
      }
    }
    if (serr != NULL)
      sprintf(serr, "error, swe_fixstar(): star search string %s did not match", sstar);
    return ERR;
  /* traditional name or Bayer/Flamsteed: find it with binary search */
  } else {
    strcpy(searchkey, sstar);
    stardatap = NULL;
    // an empty star file: no array to search (since 3.02; until 3.01
    // bsearch() got a null pointer, undefined by the C standard)
    if (swed->fixed_stars != NULL) {
      if (is_bayer) {
        //*searchkey = '~';
        //stardatabegp = &(swed.fixed_stars[swed.n_fixstars_real + swed.n_fixstars_named]);
        //stardatabegp = &(swed.fixed_stars[0]);
        stardatabegp = swed->fixed_stars;
        ndata = swed->n_fixstars_real;
      } else {
        stardatabegp = &(swed->fixed_stars[swed->n_fixstars_real]);
        ndata = swed->n_fixstars_named;
      }
      if (ndata > 0)
        stardatap = (struct fixed_star *) bsearch((void *) searchkey, 
	         (void *) stardatabegp, (size_t) ndata,
	         sizeof (struct fixed_star), 
	         fstar_node_compare);
    }
    if (stardatap == NULL) {
      if (serr != NULL) 
	sprintf(serr, "error, swe_fixstar2(): could not find star name %s", sstar); /* until 28-nov-2026 "swe_fixstar()" */
      return ERR;
    }
    /* several records with this key: the first one of the star file */
    while (stardatap > stardatabegp && strcmp((stardatap - 1)->skey, searchkey) == 0)
      stardatap--;
    *stardata = *stardatap;
    //printf("name search: %s, %s, %s, %f\n", stardata.skey, stardata.starname, stardata.starbayer, stardata.mag);
    return OK;
  }
}

static AS_BOOL get_builtin_star(char *star, char *sstar, char *srecord)
{
  /* some stars are built-in, because they are required for Hindu
   * sidereal ephemerides */
  /* Ayanamsha SE_SIDM_TRUE_CITRA */
  if (strncmp(star, "spica", 5) == 0 || strncmp(star, "Spica", 5) == 0) {
    strcpy(srecord, "Spica,alVir,ICRS,13,25,11.57937,-11,09,40.7501,-42.35,-30.67,1,13.06,0.97,-10,3672");
    strcpy(sstar, "spica");
    return TRUE;
  /* Ayanamsha SE_SIDM_TRUE_REVATI */
  } else if (strstr(star, ",zePsc") != NULL || strncmp(star, "revati", 6) == 0 || strncmp(star, "Revati", 6) == 0) {
    strcpy(srecord, "Revati,zePsc,ICRS,01,13,43.88735,+07,34,31.2745,145,-55.69,15,18.76,5.187,06,174");
    strcpy(sstar, "revati");
    return TRUE;
  /* Ayanamsha SE_SIDM_TRUE_PUSHYA */
  } else if (strstr(star, ",deCnc") != NULL || strncmp(star, "pushya", 6) == 0 || strncmp(star, "Pushya", 6) == 0 ) {
    strcpy(srecord, "Pushya,deCnc,ICRS,08,44,41.09921,+18,09,15.5034,-17.67,-229.26,17.14,24.98,3.94,18,2027");
    strcpy(sstar, "pushya");
    return TRUE;
  /* Ayanamsha SE_SIDM_TRUE_SHEORAN */
  } else if (strstr(star, ",deCnc") != NULL) {
    strcpy(srecord, "Pushya,deCnc,ICRS,08,44,41.09921,+18,09,15.5034,-17.67,-229.26,17.14,24.98,3.94,18,2027");
    strcpy(sstar, "pushya");
    return TRUE;
  /* Ayanamsha SE_SIDM_TRUE_MULA */
  } else if (strstr(star, ",laSco") != NULL || strncmp(star, "mula", 6) == 0 || strncmp(star, "Mula", 6) == 0) {
    strcpy(srecord, "Mula,laSco,ICRS,17,33,36.52012,-37,06,13.7648,-8.53,-30.8,-3,5.71,1.62,-37,11673");
    strcpy(sstar, "mula");
    return TRUE;
  /* Ayanamsha SE_SIDM_GALCENT_0SAG */
  /* Ayanamsha SE_SIDM_GALCENT_COCHRANE */
  /* Ayanamsha SE_SIDM_GALCENT_RGILBRAND */
  } else if (strstr(star, ",SgrA*") != NULL) {
    /* ICRS, as in sefstars.txt (Simbad); until 27-nov-2026 marked 2000 (FK5): 34 mas */
    strcpy(srecord, "Gal. Center,SgrA*,ICRS,17,45,40.03599,-29,00,28.1699,-2.755718425,-5.547,0.0,0.125,999.99,0,0");
    strcpy(sstar, ",SgrA*");
    return TRUE;
  /* Ayanamsha SE_SIDM_GALEQU_IAU1958 */
  } else if (strstr(star, ",GP1958") != NULL) {
    strcpy(srecord, "Gal. Pole IAU1958,GP1958,1950,12,49,0.0,27,24,0.0,0.0,0.0,0.0,0.0,0.0,0,0");
    strcpy(sstar, ",GP1958");
    return TRUE;
  /* Ayanamsha SE_SIDM_GALEQU_TRUE */
  } else if (strstr(star, ",GPol") != NULL) {
    strcpy(srecord, "Gal. Pole,GPol,ICRS,12,51,36.7151981,27,06,11.193172,0.0,0.0,0.0,0.0,0.0,0,0");
    strcpy(sstar, ",GPol");
    return TRUE;
  /* Ayanamsha SE_SIDM_GALEQU_MULA */
  } else if (strstr(star, ",GPol") != NULL) {
    strcpy(srecord, "Gal. Pole,GPol,ICRS,12,51,36.7151981,27,06,11.193172,0.0,0.0,0.0,0.0,0.0,0,0");
    strcpy(sstar, ",GPol");
    return TRUE;
  }
  return FALSE;
}

/**********************************************************
 * function gets fixstar positions
 * parameters:
 * star 	name of star or line number in star file 
 *		(start from 1, don't count comment).
 *    		If no error occurs, the name of the star is returned
 *	        in the format trad_name, nomeclat_name
 *
 * tjd 		absolute julian day
 * iflag	s. swecalc(); speed bit does not function
 * x		pointer to 6 doubles for returning position coordinates
 * serr		error return string
**********************************************************/
int32 CALL_CONV swe_ctx_fixstar2(struct swe_data *swed, char *star, double tjd, int32 iflag, 
  double *xx, char *serr)
{
  int i;
  AS_BOOL is_builtin_star = FALSE;
  char sstar[SWI_STAR_LENGTH + 1];
  //static TLS char slast_stardata[AS_MAXCH];
  char srecord[AS_MAXCH + 20];	/* 20 byte for SE_STARFILE */
  int retc;
  int32 retc_load;
  char serr_load[AS_MAXCH];
  struct fixed_star stardata;
  if (serr != NULL)
    *serr = '\0';
  /* first: the first initialisation, later in this call, erased the star
   * file and the stars read below (until 11-dec-2026) */
  swi_init_swed_if_start(swed);
  // loads stars unless loaded with an earlier call of function; if this fails,
  // built-in stars are still found, and the load error is kept for the case
  // that the star is not found (since 3.02)
  retc_load = load_all_fixed_stars(swed, serr);
  *serr_load = 0;
  if (retc_load == ERR && serr != NULL)
    strcpy(serr_load, serr);
  retc = fixstar_format_search_name(star, sstar, serr);
  if (retc == ERR)
    goto return_err;
  /* star elements from last call: */
  if (swed->n_fixstars_records > 0 && strcmp(swed->fsc.fs2_name, sstar) == 0) {
 //   strcpy(srecord, slast_stardata);
    stardata = swed->fsc.fs2_data;
    goto found;
  }
  if (get_builtin_star(star, sstar, srecord)) {
    is_builtin_star = TRUE;
  }
  if (is_builtin_star) {
    retc = fixstar_cut_string(swed, srecord, star, &stardata, serr);
    //printf("builtin: %s, %s, %s, %f\n", stardata.skey, stardata.starname, stardata.starbayer, stardata.mag);
    goto found;
  /* sequential fixed star number: get it from array directly */
  } 
  retc = search_star_in_list(swed, sstar, &stardata, serr);
  if (retc == ERR) {
    // the star file could not be read: that is the reason (until 3.01 the
    // message was "could not find star name")
    if (retc_load == ERR && serr != NULL && *serr_load != 0)
      strcpy(serr, serr_load);
    goto return_err;
  }
  /******************************************************/
  found:
  //strcpy(slast_stardata, srecord);
  swed->fsc.fs2_data = stardata;
  strcpy(swed->fsc.fs2_name, sstar);
  if ((retc = fixstar_calc(swed, &stardata, tjd, iflag, star, xx, serr)) == ERR)
    goto return_err;
  return iflag;
  return_err:
  for (i = 0; i <= 5; i++)
    xx[i] = 0;
  return retc;
}

int32 CALL_CONV swe_fixstar2(char *star, double tjd, int32 iflag, 
  double *xx, char *serr)
{
  return swe_ctx_fixstar2(&swed, star, tjd, iflag, xx, serr);
}


int32 CALL_CONV swe_ctx_fixstar2_ut(struct swe_data *swed, char *star, double tjd_ut, int32 iflag, 
  double *xx, char *serr)
{
  double deltat;
  int32 retflag;
  int32 epheflag = 0;
  iflag = swi_plaus_iflag(swed, iflag, -1, tjd_ut, serr);
  epheflag = iflag & SEFLG_EPHMASK;
  if (epheflag == 0) {
    epheflag = SEFLG_SWIEPH;
    iflag |= SEFLG_SWIEPH;
  }
  deltat = swe_ctx_deltat_ex(swed, tjd_ut, iflag, serr);
  /* if ephe required is not ephe returned, adjust delta t: */
  retflag = swe_ctx_fixstar2(swed, star, tjd_ut + deltat, iflag, xx, serr);
  if (retflag != ERR && (retflag & SEFLG_EPHMASK) != epheflag) {
    deltat = swe_ctx_deltat_ex(swed, tjd_ut, retflag, NULL);
    retflag = swe_ctx_fixstar2(swed, star, tjd_ut + deltat, iflag, xx, NULL);
  }
  return retflag;
}

int32 CALL_CONV swe_fixstar2_ut(char *star, double tjd_ut, int32 iflag, 
  double *xx, char *serr)
{
  return swe_ctx_fixstar2_ut(&swed, star, tjd_ut, iflag, xx, serr);
}


/**********************************************************
 * get fixstar magnitude
 * parameters:
 * star 	name of star or line number in star file 
 *		(start from 1, don't count comment).
 *    		If no error occurs, the name of the star is returned
 *	        in the format trad_name, nomeclat_name
 *
 * mag 		pointer to a double, for star magnitude
 * serr		error return string
**********************************************************/
int32 CALL_CONV swe_ctx_fixstar2_mag(struct swe_data *swed, char *star, double *mag, char *serr)
{
  char sstar[SWI_STAR_LENGTH + 1];
  //static TLS char slast_stardata[AS_MAXCH];
  int retc;
  int32 retc_load;
  char serr_load[AS_MAXCH];
  struct fixed_star stardata;
  if (serr != NULL)
    *serr = '\0';
  /* first: the first initialisation, later in this call, erased the star
   * file and the stars read below (until 11-dec-2026) */
  swi_init_swed_if_start(swed);
  // loads stars unless loaded with an earlier call of function; if this fails,
  // built-in stars are still found, and the load error is kept for the case
  // that the star is not found (since 3.02)
  retc_load = load_all_fixed_stars(swed, serr);
  *serr_load = 0;
  if (retc_load == ERR && serr != NULL)
    strcpy(serr_load, serr);
  retc = fixstar_format_search_name(star, sstar, serr);
  if (retc == ERR)
    goto return_err;
  /* star elements from last call: */
  if (swed->n_fixstars_records > 0 && strcmp(swed->fsc.fs2mag_name, sstar) == 0) {
 //   strcpy(srecord, slast_stardata);
    stardata = swed->fsc.fs2mag_data;
    goto found;
  }
  retc = search_star_in_list(swed, sstar, &stardata, serr);
  if (retc == ERR) {
    // the star file could not be read: that is the reason (until 3.01 the
    // message was "could not find star name")
    if (retc_load == ERR && serr != NULL && *serr_load != 0)
      strcpy(serr, serr_load);
    goto return_err;
  }
  /******************************************************/
  found:
  swed->fsc.fs2mag_data = stardata;
  strcpy(swed->fsc.fs2mag_name, sstar);
  *mag = stardata.mag;
  sprintf(star, "%s,%s", stardata.starname, stardata.starbayer);
  return OK;
  return_err:
  *mag = 0;
  return retc;
}

int32 CALL_CONV swe_fixstar2_mag(char *star, double *mag, char *serr)
{
  return swe_ctx_fixstar2_mag(&swed, star, mag, serr);
}


// does the record of a built-in star match the search name (same rules as
// for a line of the star file in swi_fixstar_load_record())
static AS_BOOL builtin_star_matches(const struct fixed_star *fs, char *sstar, size_t cmplen, AS_BOOL is_bayer)
{
  char fstar[SWI_STAR_LENGTH + 3], *sp;
  if (is_bayer) {
    // the line from its first comma: ",bayer,..."
    sprintf(fstar, ",%s,", fs->starbayer);
    return strncmp(fstar, sstar, cmplen) == 0;
  }
  // traditional name without blanks, lower case
  strcpy(fstar, fs->starname);
  while ((sp = strchr(fstar, ' ')) != NULL)
    swi_strcpy(sp, sp+1);
  if (strlen(fstar) < cmplen)
    return FALSE;
  for (sp = fstar; *sp != '\0'; sp++)
    *sp = tolower((int) *sp);
  return strncmp(fstar, sstar, cmplen) == 0;
}

/* searches a star for swe_fixstar() and swe_fixstar_mag(): by number (the
 * n-th data record), Bayer designation (",alTau") or traditional name, in
 * the star file line by line or (since 3.02) in the built-in stars; writes
 * the parsed data into stardata and the returned name into star (until 3.01
 * the record of the file into srecord) */
static int32 swi_fixstar_load_record(struct swe_data *swed, char *star, struct fixed_star *stardata, char *serr)
{
  char s[AS_MAXCH + 20], *sp, *sp2;	/* 20 byte for SE_STARFILE */
  char srecord[AS_MAXCH + 20];
  char sstar[SWI_STAR_LENGTH + 1];
  char fstar[SWI_STAR_LENGTH + 1];
  int i, star_nr = 0;
  int line = 0;
  int fline = 0;
  int32 retc = OK;
  AS_BOOL  is_bayer = FALSE;
  size_t cmplen;
  size_t slen;
  /* function formats the input search name of a star:
   * - remove white spaces
   * - traditional name to lower case (Bayer designation remains as it is)
   */
  retc = fixstar_format_search_name(star, sstar, serr);
  if (retc == ERR)
    return ERR;
  // search name is Bayer designation
  if (*sstar == ',') {
    is_bayer = TRUE;
  // search name star number in sefstars.txt
  } else if (isdigit((int) *sstar)) {
    star_nr = atoi(sstar);
  // traditional name: cut off Bayer designation
  } else {
    if ((sp = strchr(sstar, ',')) != NULL)
      *sp = '\0';
  }
  cmplen = strlen(sstar);
  /******************************************************
   * Star file
   * close to the beginning, a few stars selected by Astrodienst.
   * These can be accessed by giving their number instead of a name.
   * All other stars can be accessed by name.
   * Comment lines start with # and are ignored.
   ******************************************************/
  if (swed->fixfp == NULL && open_star_file(swed, serr) == ERR)
    return ERR;
  // the built-in stars (since 3.02): one data record per star, in file order
  if (swed->fixstar_builtin) {
    for (i = 0; i < swi_builtin_nstars; i++) {
      if (star_nr > 0 ? star_nr == i + 1 : builtin_star_matches(&swi_builtin_stars[i], sstar, cmplen, is_bayer)) {
        *stardata = swi_builtin_stars[i];
        star_name_of_record(stardata, star);
        return OK;
      }
    }
    goto not_found;
  }
  rewind(swed->fixfp);
  while (fgets(s, AS_MAXCH, swed->fixfp) != NULL) {
    fline++;	
    // skip comment lines
    if (*s == '#') continue;
    line++;
    // search string is star number in sefstars.txt
    if (star_nr == line) {
      goto found;
    } else if (star_nr > 0) {
      continue;
    }
    // invalid line without comma
    if ((sp = strchr(s, ',')) == NULL) {
      if (serr != NULL) {
	sprintf(serr, "star file %s damaged at line %d", SE_STARFILE, fline);
      }
      return ERR;
    } 
    // search string is Bayer or Flamsteed designation
    if (is_bayer) {
      if (strncmp(sp, sstar, cmplen) == 0) {
        goto found;
      } else {
        continue;
      }
    }
    // search string is traditional name
    *sp = '\0';	/* cut off after first field to get star name, ',' -> '\0' */
    slen = strlen(s);
    // fstar has SWI_STAR_LENGTH + 1 bytes (until 3.01.01 SE_MAX_STNAME was
    // the limit: overflow; T. van der Ham, 7-dec-2026, sec-05)
    if (slen > SWI_STAR_LENGTH) slen = SWI_STAR_LENGTH;
    memcpy(fstar, s, slen);
    fstar[slen] = '\0';  /* force termination */
    *sp = ',';  /* add comma again */
    // remove white spaces from star name
    while ((sp = strchr(fstar, ' ')) != NULL)
      swi_strcpy(sp, sp+1);
    i = (int) strlen(fstar);
    // length of star name differs from length of search string: continue
    if (i < (int) cmplen)
      continue;
    // star name to lowercase and compare with search string
    for (sp2 = fstar; *sp2 != '\0'; sp2++) {
      *sp2 = tolower((int) *sp2);
    }
    if (strncmp(fstar, sstar, cmplen) == 0) 
      goto found;
  }
  not_found:
  if (serr != NULL) {
    sprintf(serr, "star  not found");
    if (strlen(serr) + strlen(star) < AS_MAXCH) {
      sprintf(serr, "star %s not found", star);
    }
  }
  return ERR;
  found:
  strcpy(srecord, s);
  return fixstar_cut_string(swed, srecord, star, stardata, serr);
}


/**********************************************************
 * get fixstar positions
 * parameters:
 * star 	name of star or line number in star file 
 *		(start from 1, don't count comment).
 *    		If no error occurs, the name of the star is returned
 *	        in the format trad_name, nomeclat_name
 *
 * tjd 		absolute julian day
 * iflag	s. swecalc(); speed bit does not function
 * x		pointer for returning the ecliptic coordinates
 * serr		error return string
**********************************************************/
int32 CALL_CONV swe_ctx_fixstar(struct swe_data *swed, char *star, double tjd, int32 iflag, 
  double *xx, char *serr)
{
  int i;
  char sstar[SWI_STAR_LENGTH + 1];
  char srecord[AS_MAXCH + 20], *sp;	/* 20 byte for SE_STARFILE */
  struct fixed_star stardata;
  int retc;
  if (serr != NULL)
    *serr = '\0';
  /* first: the first initialisation, later in this call, erased the star
   * file and the stars read below (until 11-dec-2026) */
  swi_init_swed_if_start(swed);
  retc = fixstar_format_search_name(star, sstar, serr);
  if (retc == ERR)
    goto return_err;
  if (*sstar == ',') {
    ; // is Bayer designation
  } else if (isdigit((int) *sstar)) {
    ; // is a sequential star number
  } else {
    if ((sp = strchr(sstar, ',')) != NULL) // cut off Bayer, if trad. name
      *sp = '\0';
  }
  /* star data from last call: */
  if (*swed->fsc.fs_name != '\0' && strcmp(swed->fsc.fs_name, sstar) == 0) {
    stardata = swed->fsc.fs_data;
    star_name_of_record(&stardata, star);
    goto found;
  }
  if (get_builtin_star(star, sstar, srecord)) {
    if ((retc = fixstar_cut_string(swed, srecord, star, &stardata, serr)) == ERR)
      goto return_err;
    goto found;
  }
  /******************************************************
   * Star file
   * close to the beginning, a few stars selected by Astrodienst.
   * These can be accessed by giving their number instead of a name.
   * All other stars can be accessed by name.
   * Comment lines start with # and are ignored.
   ******************************************************/
  if ((retc = swi_fixstar_load_record(swed, star, &stardata, serr)) != OK)
    goto return_err;
  found:
  swed->fsc.fs_data = stardata;
  strcpy(swed->fsc.fs_name, sstar);
  if ((retc = fixstar_calc(swed, &stardata, tjd, iflag, NULL, xx, serr)) == ERR)
    goto return_err;
  return iflag;
  return_err:
  for (i = 0; i <= 5; i++)
    xx[i] = 0;
  return retc;
}

int32 CALL_CONV swe_fixstar(char *star, double tjd, int32 iflag, 
  double *xx, char *serr)
{
  return swe_ctx_fixstar(&swed, star, tjd, iflag, xx, serr);
}


int32 CALL_CONV swe_ctx_fixstar_ut(struct swe_data *swed, char *star, double tjd_ut, int32 iflag, 
  double *xx, char *serr)
{
  double deltat;
  int32 retflag;
  int32 epheflag = 0;
  iflag = swi_plaus_iflag(swed, iflag, -1, tjd_ut, serr);
  epheflag = iflag & SEFLG_EPHMASK;
  if (epheflag == 0) {
    epheflag = SEFLG_SWIEPH;
    iflag |= SEFLG_SWIEPH;
  }
  deltat = swe_ctx_deltat_ex(swed, tjd_ut, iflag, serr);
  /* if ephe required is not ephe returned, adjust delta t: */
  retflag = swe_ctx_fixstar(swed, star, tjd_ut + deltat, iflag, xx, serr);
  if (retflag != ERR && (retflag & SEFLG_EPHMASK) != epheflag) {
    deltat = swe_ctx_deltat_ex(swed, tjd_ut, retflag, NULL);
    retflag = swe_ctx_fixstar(swed, star, tjd_ut + deltat, iflag, xx, NULL);
  }
  return retflag;
}

int32 CALL_CONV swe_fixstar_ut(char *star, double tjd_ut, int32 iflag, 
  double *xx, char *serr)
{
  return swe_ctx_fixstar_ut(&swed, star, tjd_ut, iflag, xx, serr);
}


/**********************************************************
 * get fixstar magnitude
 * parameters:
 * star 	name of star or line number in star file 
 *		(start from 1, don't count comment).
 *    		If no error occurs, the name of the star is returned
 *	        in the format trad_name, nomeclat_name
 *
 * mag 		pointer to a double, for star magnitude
 * serr		error return string
**********************************************************/
int32 CALL_CONV swe_ctx_fixstar_mag(struct swe_data *swed, char *star, double *mag, char *serr)
{
  char sstar[SWI_STAR_LENGTH + 1];
  char *sp;
  struct fixed_star stardata;
  int retc;
  if (serr != NULL)
    *serr = '\0';
  /* first: the first initialisation, later in this call, erased the star
   * file and the stars read below (until 11-dec-2026) */
  swi_init_swed_if_start(swed);
  retc = fixstar_format_search_name(star, sstar, serr);
  if (retc == ERR)
    goto return_err;
  if (*sstar == ',') {
    ; // is Bayer designation
  } else if (isdigit((int) *sstar)) {
    ; // is a sequential star number
  } else {
    if ((sp = strchr(sstar, ',')) != NULL) // cut off Bayer, if trad. name
      *sp = '\0';
  }
  /* star data from last call: */
  if (*swed->fsc.fsmag_name != '\0' && strcmp(swed->fsc.fsmag_name, sstar) == 0) {
    stardata = swed->fsc.fsmag_data;
    star_name_of_record(&stardata, star);
    goto found;
  }
  /******************************************************
   * Star file
   * close to the beginning, a few stars selected by Astrodienst.
   * These can be accessed by giving their number instead of a name.
   * All other stars can be accessed by name.
   * Comment lines start with # and are ignored.
   ******************************************************/
  if ((retc = swi_fixstar_load_record(swed, star, &stardata, serr)) != OK)
    goto return_err;
  found:
  swed->fsc.fsmag_data = stardata;
  strcpy(swed->fsc.fsmag_name, sstar);
  *mag = stardata.mag;  // magnitude V
  return OK;
  return_err:
  *mag = 0;
  return retc;
}

int32 CALL_CONV swe_fixstar_mag(char *star, double *mag, char *serr)
{
  return swe_ctx_fixstar_mag(&swed, star, mag, serr);
}
