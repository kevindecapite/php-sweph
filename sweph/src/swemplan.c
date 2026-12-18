/* SWISSEPH
   Moshier planet routines

   modified for SWISSEPH by Dieter Koch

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
//#include "swemptab.h"

#define TIMESCALE 3652500.0

#define mods3600(x) ((x) - 1.296e6 * floor ((x)/1.296e6))

#define FICT_GEO 1
#define KGAUSS_GEO 0.0000298122353216 /* Earth only */
/* #define KGAUSS_GEO 0.00002999502129737  Earth + Moon */



static int read_elements_file(struct swe_data *swed, int32 ipl, double tjd, 
  double *tjd0, double *tequ, 
  double *mano, double *sema, double *ecce, 
  double *parg, double *node, double *incl,
  char *pname, int32 *fict_ifl, char *serr);

/* orbital elements of planets that are computed from osculating elements
 *   epoch
 *   equinox
 *   mean anomaly,
 *   semi axis,
 *   eccentricity,
 *   argument of perihelion,
 *   ascending node
 *   inclination
 */
#define SE_NEELY                /* use James Neely's revised elements 
                                 *      of Uranian planets*/
static const char *plan_fict_nam[SE_NFICT_ELEM] =
  {"Cupido", "Hades", "Zeus", "Kronos", 
   "Apollon", "Admetos", "Vulkanus", "Poseidon",
   "Isis-Transpluto", "Nibiru", "Harrington",
   "Leverrier", "Adams",
   "Lowell", "Pickering",};

char *swi_get_fict_name(struct swe_data *swed, int32 ipl, char *snam) 
{
  if (read_elements_file(swed, ipl, 0, NULL, NULL, 
       NULL, NULL, NULL, NULL, NULL, NULL, 
       snam, NULL, NULL) == ERR)
    strcpy(snam, "name not found");
  return snam;
}

static const double plan_oscu_elem[SE_NFICT_ELEM][8] = {
#ifdef SE_NEELY
  {J1900, J1900, 163.7409, 40.99837, 0.00460, 171.4333, 129.8325, 1.0833},/* Cupido Neely */ 
  {J1900, J1900,  27.6496, 50.66744, 0.00245, 148.1796, 161.3339, 1.0500},/* Hades Neely */
  {J1900, J1900, 165.1232, 59.21436, 0.00120, 299.0440,   0.0000, 0.0000},/* Zeus Neely */
  /* Kronos: 64.81690 as in seorbel.txt and in the older (non-Neely) set of SE2,
   * 64.816896; Cupido, Hades, Zeus keep their older semi-axes, too; until
   * 27-nov-2026 64.81960 */
  {J1900, J1900, 169.0193, 64.81690, 0.00305, 208.8801,   0.0000, 0.0000},/* Kronos Neely */ 
  {J1900, J1900, 138.0533, 70.29949, 0.00000,   0.0000,   0.0000, 0.0000},/* Apollon Neely */
  {J1900, J1900, 351.3350, 73.62765, 0.00000,   0.0000,   0.0000, 0.0000},/* Admetos Neely */
  {J1900, J1900,  55.8983, 77.25568, 0.00000,   0.0000,   0.0000, 0.0000},/* Vulcanus Neely */
  {J1900, J1900, 165.5163, 83.66907, 0.00000,   0.0000,   0.0000, 0.0000},/* Poseidon Neely */
#else
  {J1900, J1900, 104.5959, 40.99837,  0, 0, 0, 0}, /* Cupido   */
  {J1900, J1900, 337.4517, 50.667443, 0, 0, 0, 0}, /* Hades    */
  {J1900, J1900, 104.0904, 59.214362, 0, 0, 0, 0}, /* Zeus     */
  {J1900, J1900,  17.7346, 64.816896, 0, 0, 0, 0}, /* Kronos   */
  {J1900, J1900, 138.0354, 70.361652, 0, 0, 0, 0}, /* Apollon  */
  {J1900, J1900,  -8.678,  73.736476, 0, 0, 0, 0}, /* Admetos  */
  {J1900, J1900,  55.9826, 77.445895, 0, 0, 0, 0}, /* Vulkanus */
  {J1900, J1900, 165.3595, 83.493733, 0, 0, 0, 0}, /* Poseidon */
#endif
  /* Isis-Transpluto; elements from "Die Sterne" 3/1952, p. 70ff. 
   * Strubell does not give an equinox. 1945 is taken to best reproduce 
   * ASTRON ephemeris. (This is a strange choice, though.)
   * The epoch is 1772.76. The year is understood to have 366 days.
   * The fraction is counted from 1 Jan. 1772 */
  {2368547.66, 2431456.5, 0.0, 77.775, 0.3, 0.7, 0, 0},
  /* Nibiru, elements from Christian Woeltge, Hannover */
  {1856113.380954, 1856113.380954, 0.0, 234.8921, 0.981092, 103.966, -44.567, 158.708},
  /* Harrington, elements from Astronomical Journal 96(4), Oct. 1988 */
  {2374696.5, J2000, 0.0, 101.2, 0.411, 208.5, 275.4, 32.4},
  /* Leverrier's Neptune, 
	according to W.G. Hoyt, "Planets X and Pluto", Tucson 1980, p. 63 */
  {2395662.5, 2395662.5, 34.05, 36.15, 0.10761, 284.75, 0, 0}, 
  /* Adam's Neptune */
  {2395662.5, 2395662.5, 24.28, 37.25, 0.12062, 299.11, 0, 0}, 
  /* Lowell's Pluto */
  {2425977.5, 2425977.5, 281, 43.0, 0.202, 204.9, 0, 0}, 
  /* Pickering's Pluto */
  {2425977.5, 2425977.5, 48.95, 55.1, 0.31, 280.1, 100, 15}, /**/
};

/* computes a planet from osculating elements *
 * tjd		julian day
 * ipl		body number
 * ipli 	body number in planetary data structure
 * iflag	flags
 */
int swi_osc_el_plan(struct swe_data *swed, double tjd, double *xp, int ipl, int ipli, double *xearth, double *xsun, char *serr)
{
  double pqr[9], x[6];
  double eps, K, fac, rho, cose, sine;
  double alpha, beta, zeta, sigma, M2, Msgn, M_180_or_0;
  double tjd0, tequ, mano, sema, ecce, parg, node, incl, dmot;
  double cosnode, sinnode, cosincl, sinincl, cosparg, sinparg;
  double M, E;
  struct plan_data *pedp = &swed->pldat[SEI_EARTH];
  struct plan_data *pdp = &swed->pldat[ipli];
  int32 fict_ifl = 0;
  int i;
  /* orbital elements, either from file or, if file not found,
   * from above built-in set  
   */
  if (read_elements_file(swed, ipl, tjd, &tjd0, &tequ, 
       &mano, &sema, &ecce, &parg, &node, &incl, 
       NULL, &fict_ifl, serr) == ERR)
    return ERR;
  dmot = 0.9856076686 * DEGTORAD / sema / sqrt(sema);	/* daily motion */
  if (fict_ifl & FICT_GEO)
    dmot /= sqrt(SUN_EARTH_MRAT);
  cosnode = cos(node);
  sinnode = sin(node);
  cosincl = cos(incl);
  sinincl = sin(incl); 
  cosparg = cos(parg);
  sinparg = sin(parg);
  /* Gaussian vector */
  pqr[0] = cosparg * cosnode - sinparg * cosincl * sinnode;
  pqr[1] = -sinparg * cosnode - cosparg * cosincl * sinnode;
  pqr[2] = sinincl * sinnode;
  pqr[3] = cosparg * sinnode + sinparg * cosincl * cosnode;
  pqr[4] = -sinparg * sinnode + cosparg * cosincl * cosnode;
  pqr[5] = -sinincl * cosnode;
  pqr[6] = sinparg * sinincl;
  pqr[7] = cosparg * sinincl;
  pqr[8] = cosincl;
  /* Kepler problem */
  E = M = swi_mod2PI(mano + (tjd - tjd0) * dmot); /* mean anomaly of date */
  /* better E for very high eccentricity and small M */
  if (ecce > 0.975) {
    M2 = M * RADTODEG;
    if (M2 > 150 && M2 < 210) {
      M2 -= 180;
      M_180_or_0 = 180;
    } else
      M_180_or_0 = 0;
    if (M2 > 330) 
      M2 -= 360;
    if (M2 < 0) {
      M2 = -M2;
      Msgn = -1;
    } else
      Msgn = 1;
    if (M2 < 30) {
      M2 *= DEGTORAD;
      alpha = (1 - ecce) / (4 * ecce + 0.5);
      beta = M2 / (8 * ecce + 1);
      zeta = pow(beta + sqrt(beta * beta + alpha * alpha), 1/3);
      sigma = zeta - alpha / 2;
      sigma = sigma - 0.078 * sigma * sigma * sigma * sigma * sigma / (1 + ecce);
      E = Msgn * (M2 + ecce * (3 * sigma - 4 * sigma * sigma * sigma))
			+ M_180_or_0;
    }
  }
  E = swi_kepler(E, M, ecce);
  /* position and speed, referred to orbital plane */
  if (fict_ifl & FICT_GEO)
    K = KGAUSS_GEO / sqrt(sema);
  else
    K = KGAUSS / sqrt(sema);
  cose = cos(E);
  sine = sin(E);
  fac = sqrt((1 - ecce) * (1 + ecce));
  rho = 1 - ecce * cose;
  x[0] = sema * (cose - ecce);
  x[1] = sema * fac * sine;
  x[3] = -K * sine / rho;
  x[4] = K * fac * cose / rho;
  /* transformation to ecliptic */
  xp[0] = pqr[0] * x[0] + pqr[1] * x[1];
  xp[1] = pqr[3] * x[0] + pqr[4] * x[1];
  xp[2] = pqr[6] * x[0] + pqr[7] * x[1];
  xp[3] = pqr[0] * x[3] + pqr[1] * x[4];
  xp[4] = pqr[3] * x[3] + pqr[4] * x[4];
  xp[5] = pqr[6] * x[3] + pqr[7] * x[4];
  /* transformation to equator */
  eps = swi_epsiln(swed, tequ, 0);
  swi_coortrf(xp, xp, -eps);
  swi_coortrf(xp+3, xp+3, -eps);
  /* precess to J2000 */
  if (tequ != J2000) {
    swi_precess(swed, xp, tequ, 0, J_TO_J2000);
    swi_precess(swed, xp+3, tequ, 0, J_TO_J2000);
  }
  /* to solar system barycentre */
  if (fict_ifl & FICT_GEO) {
    for (i = 0; i <= 5; i++) {
      xp[i] += xearth[i];
    }
  } else {
	for (i = 0; i <= 5; i++) {
	  xp[i] += xsun[i];
	}
  }
  if (pdp->x == xp) {
    pdp->teval = tjd;	/* for precession! */
    pdp->iephe = pedp->iephe;
  }
  return OK;
}

/* note: input parameter tjd is required for T terms in elements */
/* seorbel.txt (since 3.02): the file is parsed once into struct fict_body
 * records (until swe_close() or swe_set_ephe_path()); without a file the
 * built-in records swi_builtin_fict[] (made by mkbuiltin from the same
 * parser) are used. A field with t terms becomes a list of tokens, and
 * fict_eval_expr() does the same operations in the same order as
 * check_t_terms() of 3.01, which parsed the field on every call. */

// tokens of a field with t terms, e.g. "252.8987988 + 707550.7341 * T";
// a field that cannot be read gets no end token (invalid)
static void fict_parse_expr(char *sinp, struct fict_expr *e)
{
  int i, n = 0;
  char *sp = sinp, *sp0;
  e->has_terms = (strpbrk(sinp, "+-") != NULL);
  while (n < SWI_FICT_NTOK) {
    while (*sp != '\0' && strchr(" \t", *sp) != NULL)
      sp++;
    if (strchr("+-", *sp) || *sp == '\0') {
      e->tok[n].kind = (*sp == '\0') ? 'E' : *sp;
      e->tok[n].val = 0;
      n++;
      if (*sp == '\0')
        break;
      sp++;
    } else {
      sp0 = sp;
      while (*sp != '\0' && strchr("* \t", *sp) != NULL)
        sp++;
      e->tok[n].kind = 'X';
      e->tok[n].val = 0;
      if (*sp != '\0' && strchr("tT", *sp) != NULL) {
        // a T, T1 .. T4
        sp++;
        if (*sp != '\0' && strchr("+-", *sp)) {
          e->tok[n].kind = 'T';
        } else if ((i = atoi(sp)) <= 4 && i >= 0) {
          e->tok[n].kind = 'T';
          e->tok[n].val = i;
        }
      } else if (atof(sp) != 0 || *sp == '0') {
        // a number
        e->tok[n].kind = 'N';
        e->tok[n].val = atof(sp);
      }
      n++;
      while (*sp != '\0' && strchr("0123456789.", *sp))
        sp++;
      // a character that is not part of a term (until 3.01.01 an endless
      // loop, e.g. "163.74x"; T. van der Ham, 7-dec-2026, sec-14)
      if (sp == sp0)
        break;
    }
  }
  e->ntok = n;
}

// value of a field at t days after the epoch: 1 with additional terms,
// 0 without, ERR for an invalid field
static int fict_eval_expr(double t, const struct fict_expr *e, double *doutp)
{
  int k, isgn = 1, z = 0;
  double tt[5], fac;
  tt[0] = t / 36525;
  tt[1] = tt[0];
  tt[2] = tt[1] * tt[1];
  tt[3] = tt[2] * tt[1];
  tt[4] = tt[3] * tt[1];
  *doutp = 0;
  fac = 1;
  for (k = 0; k < e->ntok; k++) {
    switch (e->tok[k].kind) {
      case '+':
      case '-':
      case 'E':
        if (z > 0)
          *doutp += fac;
        isgn = 1;
        if (e->tok[k].kind == '-')
          isgn = -1;
        fac = 1 * isgn;
        if (e->tok[k].kind == 'E')
          return e->has_terms;
        break;
      case 'N':
        fac *= e->tok[k].val;
        z++;
        break;
      case 'T':
        fac *= tt[(int) e->tok[k].val];
        z++;
        break;
      default:
        z++;
        break;
    }
  }
  return ERR;
}

// epoch or equinox field: J2000, B1950, J1900 (and jdate for the equinox) or
// a Julian day; 0 ok, 1 jdate, -1 invalid
static int fict_parse_date(char *sp, AS_BOOL is_equinox, double *tjd)
{
  int i;
  if (is_equinox) {
    while (*sp == ' ' || *sp == '\t')
      sp++;
  }
  for (i = 0; i < 5 && sp[i] != '\0'; i++)
    sp[i] = tolower(sp[i]);
  *tjd = 0;
  if (strncmp(sp, "j2000", 5) == OK)
    *tjd = J2000;
  else if (strncmp(sp, "b1950", 5) == OK)
    *tjd = B1950;
  else if (strncmp(sp, "j1900", 5) == OK)
    *tjd = J1900;
  else if (is_equinox && strncmp(sp, "jdate", 5) == OK)
    return 1;
  else if (*sp == 'j' || *sp == 'b')
    return -1;
  else
    *tjd = atof(sp);
  return 0;
}

// reads seorbel.txt (or another file of that format) into *pbody (malloc,
// *pn records, one per data line, also the invalid ones); *plastline: the
// last data line (for messages); ERR if out of memory
int swi_fict_parse_file(FILE *fp, struct fict_body **pbody, int *pn, int *plastline)
{
  char s[AS_MAXCH], *sp, *cpos[20];
  int i, iline = 0, n = 0, nmax = 0;
  struct fict_body *b = NULL, *bp;
  *pbody = NULL;
  *pn = 0;
  *plastline = 0;
  while (fgets(s, AS_MAXCH, fp) != NULL) {
    iline++;
    sp = s;
    while (*sp == ' ' || *sp == '\t')
      sp++;
    swi_strcpy(s, sp);
    if (*s == '#' || *s == '\r' || *s == '\n' || *s == '\0')
      continue;
    if ((sp = strchr(s, '#')) != NULL)
      *sp = '\0';
    if (n >= nmax) {
      nmax += 50;
      if ((bp = (struct fict_body *) realloc(b, nmax * sizeof(struct fict_body))) == NULL) {
        free(b);
        return ERR;
      }
      b = bp;
    }
    bp = &b[n++];
    memset(bp, 0, sizeof(struct fict_body));
    bp->iline = iline;
    *plastline = iline;
    bp->nfields = swi_cutstr(s, ",", cpos, 20);
    if (bp->nfields < 9)
      continue;
    bp->epoch_ok = (fict_parse_date(cpos[0], FALSE, &bp->tjd0) == 0);
    bp->equinox = fict_parse_date(cpos[1], TRUE, &bp->tequ);
    for (i = 0; i < 6; i++)
      fict_parse_expr(cpos[2 + i], &bp->el[i]);
    // name
    sp = cpos[8];
    while (*sp == ' ' || *sp == '\t')
      sp++;
    swi_right_trim(sp);
    strncpy(bp->name, sp, AS_MAXCH - 1);
    // geocentric
    if (bp->nfields > 9) {
      for (sp = cpos[9]; *sp != '\0'; sp++)
        *sp = tolower(*sp);
      bp->geo = (strstr(cpos[9], "geo") != NULL);
    }
  }
  *pbody = b;
  *pn = n;
  return OK;
}

// frees the bodies read from seorbel.txt (swe_close(), swe_set_ephe_path())
void swi_fict_free(struct swe_data *swed)
{
  if (swed->fict_state == 1 && swed->fict != NULL)
    free(swed->fict);
  swed->fict = NULL;
  swed->nfict = 0;
  swed->fict_lastline = 0;
  swed->fict_state = 0;
}

// the bodies: seorbel.txt in the ephemeris path, read once, or the built-in
// ones; FALSE if neither (SE3_NOBUILTIN without a file; the message of
// swi_fopen() is then in serr, as until 3.01 on every call)
static AS_BOOL fict_load(struct swe_data *swed, char *serr)
{
  FILE *fp;
  struct fict_body *b;
  int n, lastline;
  if (swed->fict_state != 0)
    return TRUE;
  if ((fp = swi_fopen(swed, -1, SE_FICTFILE, swed->ephepath, serr)) != NULL) {
    if (swi_fict_parse_file(fp, &b, &n, &lastline) == ERR) {
      fclose(fp);
      if (serr != NULL)
        strcpy(serr, "out of memory reading seorbel.txt");
      return FALSE;
    }
    fclose(fp);
    swed->fict = b;
    swed->nfict = n;
    swed->fict_lastline = lastline;
    swed->fict_state = 1;
    return TRUE;
  }
#ifndef SE3_NOBUILTIN
  swed->fict = (struct fict_body *) swi_builtin_fict;
  swed->nfict = swi_builtin_nfict;
  swed->fict_lastline = swi_builtin_fict_lastline;
  swed->fict_state = 2;
  if (serr != NULL)
    *serr = '\0';
  return TRUE;
#endif
  return FALSE;
}

static int read_elements_file(struct swe_data *swed, int32 ipl, double tjd, 
  double *tjd0, double *tequ, 
  double *mano, double *sema, double *ecce, 
  double *parg, double *node, double *incl,
  char *pname, int32 *fict_ifl, char *serr)
{
  int k, iplan, retc;
  char serri[AS_MAXCH];
  double tt = 0;
  struct fict_body *bp = NULL;
  if (!fict_load(swed, serr)) {
    /* file does not exist, use built-in bodies */
    if (ipl >= SE_NFICT_ELEM) {
      if (serr != NULL)
        sprintf(serr, "error no elements for fictitious body no %7.0f", (double) ipl);
      return ERR;
    }
    if (tjd0 != NULL)
      *tjd0 = plan_oscu_elem[ipl][0];			/* epoch */
    if (tequ != NULL)
      *tequ = plan_oscu_elem[ipl][1];			/* equinox */
    if (mano != NULL)
      *mano = plan_oscu_elem[ipl][2] * DEGTORAD;	/* mean anomaly */
    if (sema != NULL)
      *sema = plan_oscu_elem[ipl][3];			/* semi-axis */
    if (ecce != NULL)
      *ecce = plan_oscu_elem[ipl][4];			/* eccentricity */
    if (parg != NULL)
      *parg = plan_oscu_elem[ipl][5] * DEGTORAD;	/* arg. of peri. */
    if (node != NULL)
      *node = plan_oscu_elem[ipl][6] * DEGTORAD;	/* asc. node */
    if (incl != NULL)
      *incl = plan_oscu_elem[ipl][7] * DEGTORAD;	/* inclination */
    if (pname != NULL)
      strcpy(pname, plan_fict_nam[ipl]);
    return OK;
  }
  /* 
   * find the elements: the ipl-th valid record; an invalid line before it
   * is an error (as when the file was read line by line until 3.01)
   */
  iplan = -1;
  for (k = 0; k < swed->nfict; k++) {
    sprintf(serri, "error in file %s, line %7.0f:", SE_FICTFILE, (double) swed->fict[k].iline);
    if (swed->fict[k].nfields < 9) {
      if (serr != NULL)
        sprintf(serr, "%s nine elements required", serri);
      return ERR;
    }
    iplan++;
    if (iplan == ipl) {
      bp = &swed->fict[k];
      break;
    }
  }
  if (bp == NULL) {
    if (serr != NULL) {
      sprintf(serri, "error in file %s, line %7.0f:", SE_FICTFILE, (double) swed->fict_lastline);
      sprintf(serr, "%s elements for planet %7.0f not found", serri, (double) ipl);
    }
    return ERR;
  }
  /* epoch of elements */
  if (tjd0 != NULL) {
    if (!bp->epoch_ok) {
      if (serr != NULL)
        sprintf(serr, "%s invalid epoch", serri);
      return ERR;
    }
    *tjd0 = bp->tjd0;
    tt = tjd - *tjd0;
  }
  /* equinox */
  if (tequ != NULL) {
    if (bp->equinox < 0) {
      if (serr != NULL)
        sprintf(serr, "%s invalid equinox", serri);
      return ERR;
    }
    *tequ = (bp->equinox == 1) ? tjd : bp->tequ;
  }
  /* mean anomaly t0 */
  if (mano != NULL) {
    retc = fict_eval_expr(tt, &bp->el[0], mano);
    *mano = swe_degnorm(*mano);
    if (retc == ERR) {
      if (serr != NULL)
        sprintf(serr, "%s mean anomaly value invalid", serri);
      return ERR;
    }
    /* if mean anomaly has t terms (which happens with fictitious 
     * planet Vulcan), we set
     * epoch = tjd, so that no motion will be added anymore 
     * equinox = tjd */
    if (retc == 1)
      *tjd0 = tjd;
    *mano *= DEGTORAD;
  }
  /* semi-axis */
  if (sema != NULL) {
    retc = fict_eval_expr(tt, &bp->el[1], sema);
    if (*sema <= 0 || retc == ERR) {
      if (serr != NULL)
        sprintf(serr, "%s semi-axis value invalid", serri);
      return ERR;
    }
  }
  /* eccentricity */
  if (ecce != NULL) {
    retc = fict_eval_expr(tt, &bp->el[2], ecce);
    if (*ecce >= 1 || *ecce < 0 || retc == ERR) {
      if (serr != NULL)
        sprintf(serr, "%s eccentricity invalid (no parabolic or hyperbolic orbits allowed)", serri);
      return ERR;
    }
  }
  /* perihelion argument */
  if (parg != NULL) {
    retc = fict_eval_expr(tt, &bp->el[3], parg);
    *parg = swe_degnorm(*parg);
    if (retc == ERR) {
      if (serr != NULL)
        sprintf(serr, "%s perihelion argument value invalid", serri);
      return ERR;
    }
    *parg *= DEGTORAD;
  }
  /* node */
  if (node != NULL) {
    retc = fict_eval_expr(tt, &bp->el[4], node);
    *node = swe_degnorm(*node);
    if (retc == ERR) {
      if (serr != NULL)
        sprintf(serr, "%s node value invalid", serri);
      return ERR;
    }
    *node *= DEGTORAD;
  }
  /* inclination */
  if (incl != NULL) {
    retc = fict_eval_expr(tt, &bp->el[5], incl);
    *incl = swe_degnorm(*incl);
    if (retc == ERR) {
      if (serr != NULL)
        sprintf(serr, "%s inclination value invalid", serri);
      return ERR;
    }
    *incl *= DEGTORAD;
  }
  /* planet name */
  if (pname != NULL)
    strcpy(pname, bp->name);
  /* geocentric */
  if (fict_ifl != NULL && bp->geo)
    *fict_ifl |= FICT_GEO;
  return OK;
}
