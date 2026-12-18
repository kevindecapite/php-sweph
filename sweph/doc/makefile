# makefile to create the PDF and HTM documentation of Swiss Ephemeris 3 out of the .md files
# tools: perl, pandoc, weasyprint (PDF only), fonts DejaVu Sans / DejaVu Sans Mono
# swisseph3/: chapter files NN*.md of the general documentation, images in swisseph3/media/
# The .md files are maintained at Astrodienst outside git; do not edit them here.

all:	pdf htm

pdf:	swisseph3.pdf swephprg3.pdf

htm:	swisseph3.htm swephprg3.htm

swisseph3.pdf:	swisseph3/*.md swisseph3/media/* mk_pdf.pl
	perl mk_pdf.pl swisseph3 -oswisseph3.pdf

swisseph3.htm:	swisseph3/*.md swisseph3/media/* mk_pdf.pl
	perl mk_pdf.pl swisseph3 -htm -oswisseph3.htm

swephprg3.pdf:	swephprg3.md mk_pdf.pl
	perl mk_pdf.pl swephprg3.md

swephprg3.htm:	swephprg3.md mk_pdf.pl
	perl mk_pdf.pl swephprg3.md -htm

.PHONY:	all pdf htm
