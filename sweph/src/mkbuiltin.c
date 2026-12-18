// mkbuiltin: writes the built-in data of the library as C constants, parsed
// with the parsers of the library itself (since 3.02):
//   mkbuiltin stars ephe/optional/sefstars.txt sefstars_dat.c
//   mkbuiltin fict ephe/optional/seorbel.txt seorbel_dat.c
// Not part of the library; made with 'make builtin'.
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
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "swephexp.h"
#include "sweph.h"

// stubs: the generated data itself is not linked into mkbuiltin (so the
// members sefstars_dat.o etc. of libswe.a are not needed)
const struct fixed_star swi_builtin_stars[1];
const int swi_builtin_nstars = 0;
const struct fict_body swi_builtin_fict[1];
const int swi_builtin_nfict = 0;
const int swi_builtin_fict_lastline = 0;

// a double with the fewest digits that give back exactly the same value
// (e.g. 163.7409, not 163.74090000000001); ten buffers for one printf()
static char *dbl(double x)
{
  static char buf[10][40];
  static int ib = 0;
  char *s = buf[ib];
  int prec;
  ib = (ib + 1) % 10;
  // whole numbers without exponent, e.g. 2415020
  if (x == floor(x) && fabs(x) < 1e15) {
    sprintf(s, "%.0f", x);
    return s;
  }
  for (prec = 1; prec <= 17; prec++) {
    sprintf(s, "%.*g", prec, x);
    if (strtod(s, NULL) == x)
      break;
  }
  return s;
}

// a string as C literal (quotes and backslashes escaped)
static void put_cstring(FILE *fp, const char *s)
{
  fputc('"', fp);
  for (; *s != '\0'; s++) {
    if (*s == '"' || *s == '\\')
      fputc('\\', fp);
    fputc(*s, fp);
  }
  fputc('"', fp);
}

// the copyright and license notice of the Swiss Ephemeris source files
static const char *notice =
  "/* Copyright (C) 1997 - 2026 Astrodienst AG, Switzerland.  All rights reserved.\n"
  "\n"
  "  License conditions\n"
  "  ------------------\n"
  "\n"
  "  This file is part of Swiss Ephemeris.\n"
  "\n"
  "  Swiss Ephemeris is distributed with NO WARRANTY OF ANY KIND.  No author\n"
  "  or distributor accepts any responsibility for the consequences of using it,\n"
  "  or for whether it serves any particular purpose or works at all, unless he\n"
  "  or she says so in writing.  \n"
  "\n"
  "  Swiss Ephemeris is made available by its authors under a dual licensing\n"
  "  system. The software developer, who uses any part of Swiss Ephemeris\n"
  "  in his or her software, must choose between one of the two license models,\n"
  "  which are\n"
  "  a) GNU Affero General Public License (AGPL)\n"
  "  b) Swiss Ephemeris Professional License\n"
  "\n"
  "  The choice must be made before the software developer distributes software\n"
  "  containing parts of Swiss Ephemeris to others, and before any public\n"
  "  service using the developed software is activated.\n"
  "\n"
  "  If the developer choses the AGPL software license, he or she must fulfill\n"
  "  the conditions of that license, which includes the obligation to place his\n"
  "  or her whole software project under the AGPL or a compatible license.\n"
  "  See https://www.gnu.org/licenses/agpl-3.0.html\n"
  "\n"
  "  If the developer choses the Swiss Ephemeris Professional license,\n"
  "  he must follow the instructions as found in http://www.astro.com/swisseph/ \n"
  "  and purchase the Swiss Ephemeris Professional Edition from Astrodienst\n"
  "  and sign the corresponding license contract.\n"
  "\n"
  "  The License grants you the right to use, copy, modify and redistribute\n"
  "  Swiss Ephemeris, but only under certain conditions described in the License.\n"
  "  Among other things, the License requires that the copyright notices and\n"
  "  this notice be preserved on all copies.\n"
  "\n"
  "  Authors of the Swiss Ephemeris: Dieter Koch and Alois Treindl\n"
  "\n"
  "  The authors of Swiss Ephemeris have no control or influence over any of\n"
  "  the derived works, i.e. over software or services created by other\n"
  "  programmers which use Swiss Ephemeris functions.\n"
  "\n"
  "  The names of the authors or of the copyright holder (Astrodienst) must not\n"
  "  be used for promoting any software, product or service which uses or contains\n"
  "  the Swiss Ephemeris. This copyright notice is the ONLY place where the\n"
  "  names of the authors can legally appear, except in cases where they have\n"
  "  given special permission in writing.\n"
  "\n"
  "  The trademarks 'Swiss Ephemeris' and 'Swiss Ephemeris inside' may be used\n"
  "  for promoting such software, products or services.\n"
  "*/\n";

// the star records of the star file, in file order, as swi_builtin_stars[]
static int write_stars(char *fin, char *fout)
{
  char s[AS_MAXCH], serr[AS_MAXCH];
  struct fixed_star fs;
  FILE *fpi, *fpo;
  int n = 0;
  if ((fpi = fopen(fin, "r")) == NULL || (fpo = fopen(fout, "w")) == NULL) {
    fprintf(stderr, "cannot open %s or %s\n", fin, fout);
    return ERR;
  }
  fprintf(fpo, "/* generated by mkbuiltin from %s - do not edit */\n", fin);
  fputs(notice, fpo);
  fprintf(fpo, "#include \"swephexp.h\"\n#include \"sweph.h\"\n\n");
  fprintf(fpo, "// skey, starname, starbayer, starno, epoch, ra, de, ramot, demot, radvel,\n");
  fprintf(fpo, "// parall, mag, recno (as fixstar_cut_string() gives them)\n");
  fprintf(fpo, "const struct fixed_star swi_builtin_stars[] = {\n");
  while (fgets(s, AS_MAXCH, fpi) != NULL) {
    // the records that load_all_fixed_stars() reads
    if (*s == '#' || *s == '\n' || *s == '\r' || *s == '\0')
      continue;
    memset(&fs, 0, sizeof(fs));
    if (swi_fixstar_parse_record(&swed, s, &fs, serr) == ERR) {
      fprintf(stderr, "%s: %s\n", fin, serr);
      return ERR;
    }
    fprintf(fpo, "  {\"\", ");
    put_cstring(fpo, fs.starname);
    fprintf(fpo, ", ");
    put_cstring(fpo, fs.starbayer);
    fprintf(fpo, ", \"\", %s, %s, %s, %s, %s, %s, %s, %s, 0},\n",
      dbl(fs.epoch), dbl(fs.ra), dbl(fs.de), dbl(fs.ramot), dbl(fs.demot), dbl(fs.radvel), dbl(fs.parall), dbl(fs.mag));
    n++;
  }
  fprintf(fpo, "};\n\nconst int swi_builtin_nstars = %d;\n", n);
  fclose(fpi);
  fclose(fpo);
  fprintf(stderr, "%s: %d stars\n", fout, n);
  return OK;
}

// the fictitious bodies of seorbel.txt, parsed by swi_fict_parse_file(), as
// swi_builtin_fict[]
static int write_fict(char *fin, char *fout)
{
  struct fict_body *b;
  struct fict_expr *e;
  int n, lastline, k, i, j;
  FILE *fpi, *fpo;
  if ((fpi = fopen(fin, "r")) == NULL || (fpo = fopen(fout, "w")) == NULL) {
    fprintf(stderr, "cannot open %s or %s\n", fin, fout);
    return ERR;
  }
  if (swi_fict_parse_file(fpi, &b, &n, &lastline) == ERR) {
    fprintf(stderr, "%s: out of memory\n", fin);
    return ERR;
  }
  fprintf(fpo, "/* generated by mkbuiltin from %s - do not edit */\n", fin);
  fputs(notice, fpo);
  fprintf(fpo, "#include \"swephexp.h\"\n#include \"sweph.h\"\n\n");
  fprintf(fpo, "// iline, nfields, epoch_ok, tjd0, equinox, tequ, 6 elements {has_terms, ntok,\n");
  fprintf(fpo, "// tokens {kind, val}}, name, geo (as swi_fict_parse_file() gives them)\n");
  fprintf(fpo, "const struct fict_body swi_builtin_fict[] = {\n");
  for (k = 0; k < n; k++) {
    fprintf(fpo, "  {%d, %d, %d, %s, %d, %s, {\n", b[k].iline, b[k].nfields, b[k].epoch_ok,
      dbl(b[k].tjd0), b[k].equinox, dbl(b[k].tequ));
    for (i = 0; i < 6; i++) {
      e = &b[k].el[i];
      fprintf(fpo, "    {%d, %d, {", e->has_terms, e->ntok);
      for (j = 0; j < e->ntok; j++)
        fprintf(fpo, "%s{'%c', %s}", j > 0 ? ", " : "", e->tok[j].kind, dbl(e->tok[j].val));
      fprintf(fpo, "}}%s\n", i < 5 ? "," : "");
    }
    fprintf(fpo, "    }, ");
    put_cstring(fpo, b[k].name);
    fprintf(fpo, ", %d},\n", b[k].geo);
  }
  fprintf(fpo, "};\n\nconst int swi_builtin_nfict = %d;\n", n);
  fprintf(fpo, "const int swi_builtin_fict_lastline = %d;\n", lastline);
  fclose(fpi);
  fclose(fpo);
  free(b);
  fprintf(stderr, "%s: %d bodies\n", fout, n);
  return OK;
}

int main(int argc, char **argv)
{
  if (argc == 4 && strcmp(argv[1], "stars") == 0)
    return write_stars(argv[2], argv[3]) == OK ? 0 : 1;
  if (argc == 4 && strcmp(argv[1], "fict") == 0)
    return write_fict(argv[2], argv[3]) == OK ? 0 : 1;
  fprintf(stderr, "usage: mkbuiltin stars sefstars.txt sefstars_dat.c\n");
  fprintf(stderr, "       mkbuiltin fict seorbel.txt seorbel_dat.c\n");
  return 1;
}
