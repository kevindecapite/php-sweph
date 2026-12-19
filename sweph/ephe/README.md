# Swiss Ephemeris data directory

Since Swiss Ephemeris 3.02.00, this extension includes built-in
planetary ephemeris data, fixed-star data and fictitious body
orbital elements.

## Built-in data

- Planetary ephemeris files sepl_12.se3 and sepl_18.se3
- Fixed-star catalogue
- Fictitious body orbital elements

The built-in planetary ephemeris covers approximately
1200 CE to 2400 CE.

No external ephemeris files are required to run the existing
PHP extension test suite.

## External data

For an extended calculation range or additional objects,
download the required compatible ephemeris files from the
official Swiss Ephemeris repository:

https://github.com/aloistr/swisseph3

External data can be stored in this directory or configured
using swe_set_ephe_path().

The SE_EPHE_PATH environment variable takes precedence over
the path passed to swe_set_ephe_path().

Optional sefstars.txt and seorbel.txt files can be used to
override the built-in catalogues.

Legacy planetary, lunar and main asteroid .se1 files from
Swiss Ephemeris 2 are not compatible with Swiss Ephemeris 3.
Individual asteroid .se1 files are still supported.
