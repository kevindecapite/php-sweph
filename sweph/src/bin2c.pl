#!/usr/bin/perl
use strict;
use warnings;
use File::Basename;

sub symbase_from_path {
  my ($path) = @_;
  my $b = basename($path);
  $b =~ s/[^A-Za-z0-9_]/_/g;
  $b = "_$b" if $b =~ /^[0-9]/;
  return "_binary_${b}";
}

sub slurp_bin {
  my ($path) = @_;
  open my $fh, '<:raw', $path or die "cannot open $path: $!\n";
  local $/;
  my $data = <$fh>;
  close $fh;
  return $data;
}

sub emit_c_bytes {
  my ($out, $data) = @_;
  my @b = unpack('C*', $data);
  my $n = @b;
  if ($n == 0) {
    print $out "  0\n";
    return;
  }
  for (my $i = 0; $i < $n; $i += 12) {
    my $end = $i + 11;
    $end = $n - 1 if $end >= $n;
    print $out "  ";
    for (my $j = $i; $j <= $end; $j++) {
      printf $out "0x%02x", $b[$j];
      print $out "," if $j != $n - 1;
      print $out " " if $j != $end;
    }
    print $out "\n";
  }
}

# the copyright and license notice of the Swiss Ephemeris source files
sub notice {
  return <<'EOT';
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
EOT
}

sub main {
  die "usage: $0 input.bin output.c\n" unless @ARGV == 2;
  my ($infile, $outfile) = @ARGV;
  my $sym = symbase_from_path($infile);
  my $data = slurp_bin($infile);
  open my $out, '>:raw', $outfile or die "cannot write $outfile: $!\n";
  print $out "/* generated from $infile - do not edit */\n";
  print $out notice();
  print $out "#include <stddef.h>\n\n";
  print $out "const unsigned char ${sym}_start\[\] = {\n";
  emit_c_bytes($out, $data);
  print $out "};\n\n";
  print $out "const unsigned char *${sym}_end = ${sym}_start + sizeof(${sym}_start);\n";
  close $out or die "cannot close $outfile: $!\n";
}

main();
