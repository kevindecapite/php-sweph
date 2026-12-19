## Documentation of Swiss Ephemeris 3

The documentation is maintained in Markdown:

- swisseph3/     general documentation, one file per chapter (NN*.md), images in swisseph3/media/
- swephprg3.md   programming interface

The PDF and HTM files are created out of the .md files with the Perl script
mk_pdf.pl (pandoc and weasyprint), see makefile:

    make pdf      swisseph3.pdf, swephprg3.pdf
    make htm      swisseph3.htm, swephprg3.htm (one file each, images embedded)

The .md files are maintained at Astrodienst outside git; do not edit them here.
