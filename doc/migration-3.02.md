# Migrating to Swiss Ephemeris 3.02.00

## Overview

This update integrates Swiss Ephemeris 3.02.00 into php-sweph,
replacing Swiss Ephemeris 2.10.03.

In addition to the library update, the PHP extension introduces
additional public functions and constants, corrected PHP type
declarations, improved wrapper safety, and extended regression tests.

## Ephemeris data

Swiss Ephemeris 3 includes built-in planetary ephemeris data covering
approximately 1200 CE to 2400 CE.

For standard calculations within this range, separate planetary
ephemeris files are normally not required.

The fixed-star catalogue and fictitious-body definitions are also
compiled into the library.

The obsolete bundled Swiss Ephemeris 2 data files have been removed:

- seas_18.se1
- semo_18.se1
- sepl_18.se1
- sefstars.txt

Calculations outside the built-in planetary date range require
appropriate external Swiss Ephemeris 3 planetary data files (.se3).

Additional objects, such as certain asteroids and planetary moons,
may require separate ephemeris files.

External JPL ephemeris files are not distributed with this extension.

Applications can continue to configure an external ephemeris directory
using swe_set_ephe_path(). The SE_EPHE_PATH environment variable can
override the configured path.

## Numerical results

Swiss Ephemeris 3 uses updated astronomical models and ephemeris data.

Numerical results are not expected to be identical to those produced
by Swiss Ephemeris 2.10.03.

Applications should review their numerical regression tests and
validate differences using suitable astronomical tolerances.

In particular, small changes may affect calculations close to
astrological sign boundaries, house cusps, nakshatra boundaries,
and event times.

## Ephemeris flags and constants

### SEFLG_MOSEPH

Swiss Ephemeris 3 no longer provides an independent Moshier ephemeris
calculation method.

For compatibility, SEFLG_MOSEPH remains defined as an alias of
SEFLG_SWIEPH.

Applications should use SEFLG_SWIEPH for Swiss Ephemeris calculations.

### SE_TIDAL_MOSEPH

SE_TIDAL_MOSEPH has been removed from the upstream library and is
therefore no longer available in a build using Swiss Ephemeris 3.

Review application code that references this constant.

### Default ephemeris and tidal acceleration

The default JPL Development Ephemeris number is DE441.

SE_DE_NUMBER is available as a PHP constant, and the default tidal
acceleration constant SE_TIDAL_DEFAULT reflects the upstream value.

Applications should not assume that these values remain unchanged
between Swiss Ephemeris releases.

### Additional public constants

The extension exposes additional constants for:

- Astronomic calculation flags
- Sidereal calculation options
- Eclipses and occultations
- Heliacal events and visibility
- Astronomical unit conversions
- Automatic Delta T configuration
- Ephemeris metadata
- Planetary moon identification
- JPL ephemeris filenames

Internal testing flags and unsupported experimental constants are
not exposed through the PHP API.

## Additional PHP functions

### swe_get_denum(): int

Returns the JPL Development Ephemeris number reported by Swiss Ephemeris.

This differs from swe_version(), which returns the Swiss Ephemeris
library version.

### swe_set_lapse_rate(float $lapse_rate): void

Sets the atmospheric temperature lapse rate in K/m for refraction
calculations.

The default value is 0.0065 K/m.

Example:

    swe_set_lapse_rate(0.0065);

### swe_set_interpolate_nut(bool $do_interpolate): void

Enables or disables nutation interpolation.

Interpolation can improve performance in calculation sequences,
with small numerical differences compared with direct calculations.

Example:

    swe_set_interpolate_nut(true);

    // Perform calculations.

    swe_set_interpolate_nut(false);

Use direct calculations when interpolation is not desired.

## PHP type declarations

PHP stubs and generated arginfo files have been updated to reflect
the actual parameter and return types of the C wrappers.

Changes include:

- Replacing invalid PHP double type declarations with float.
- Correcting the return type of swe_d2l() to int.
- Correcting the return type of swe_get_current_file_data() to array|null.
- Declaring void return types for configuration functions.
- Correcting nullable parameters and return types.
- Preserving established parameter names for named arguments.

Existing valid calculation behavior is preserved by design.

Applications using Reflection, generated IDE stubs, or static
analysis may observe corrected type information.

## Calendar compatibility

The calendar functions intentionally preserve historical php-sweph
behavior.

For swe_julday() and swe_revjul():

| Calendar argument | Calendar |
|-------------------|----------|
| Omitted           | Gregorian |
| SE_GREG_CAL (1)   | Gregorian |
| SE_JUL_CAL (0)    | Julian |
| Explicit null    | Julian |

Explicit null is supported without the previous PHP deprecation warning.

For new application code, use SE_GREG_CAL or SE_JUL_CAL explicitly.

Unlike these two functions, swe_date_conversion() accepts a string
calendar identifier:

- 'g' for Gregorian calendar
- 'j' for Julian calendar

The PHP stub has been corrected to match this existing behavior.

## Ephemeris file metadata

swe_get_current_file_data() returns an array or null.

Swiss Ephemeris 3 combines planetary and lunar ephemeris data.
The former separate Moon and main asteroid file indices are obsolete.

Applications should not assume that a valid calculation requires
a separate semo_18.se1 file or that file metadata always identifies
an external filesystem path.

## Optional and nullable parameters

The following existing PHP API declarations are now supported
consistently by the C wrappers:

- swe_set_ephe_path() with an omitted or null path.
- swe_rise_trans() with a null star name.
- swe_rise_trans_true_hor() with a null star name.

An empty star name remains supported.

Existing NULL return behavior for empty house-system identifiers and
empty longitude/latitude direction strings has been preserved.

## Wrapper error handling and memory safety

This update includes corrections for:

- Bounded copying of fixed-star and object names.
- Prevention of modifications to PHP-owned input strings.
- Removal of an unnecessary PHP memory allocation in
  swe_set_ephe_path().
- Correct handling of negative return codes in rise and set calculations.
- Correctly sized and initialized buffers in selected native wrappers.
- Correct parameter parsing and return types in selected wrappers.

Circumpolar objects may return a negative status instead of an event
time. Applications should check the return code before accessing
event-time arrays.

## Validation

The extension includes 90 PHPT regression tests, covering existing
functionality and the additional compatibility and safety checks.

All 90 PHPT regression tests passed on the following platforms:

| Platform | PHP | Result |
| --- | --- | --- |
| macOS ARM64 (Homebrew) | 8.6.1 | 90/90 PASS |
| Debian 13 ARM64 | 8.6.0 | 90/90 PASS |
| Debian 13 AMD64 (Plesk) | 8.6.1 | 90/90 PASS |

The GitHub Actions test matrix also passed for all supported PHP
versions: 7.4 and 8.0 through 8.6 (workflow run #11, commit a0307b7).

Numerical validation on Debian ARM64 and AMD64 covered 112 reference
records, including tropical and True Citra sidereal calculations.

All 672 numerical result values were identical between native C and
PHP on each tested Linux architecture.

The comparison between ARM64 and AMD64 also produced identical
results for all 672 numerical values.

These results apply to the tested reference cases and platforms.

The full upstream Swiss Ephemeris test suite has different data
requirements and is not equivalent to the php-sweph regression suite.

## Scope

The regular public PHP API contains 103 functions and 246 constants
in the Swiss Ephemeris 3.02.00 development build.

The new Swiss Ephemeris context API is not included in this update.

Internal experimental functions and unsupported testing interfaces
remain outside the scope of this integration.

## Upstream documentation

The original Swiss Ephemeris 3.02.00 documentation is included in:

- sweph/doc/swisseph3.md
- sweph/doc/swisseph3.pdf
- sweph/doc/swephprg3.md
- sweph/doc/swephprg3.pdf

For upstream source code and release information, see:

https://github.com/aloistr/swisseph3

https://github.com/aloistr/swisseph3/releases/tag/v3.02.00
