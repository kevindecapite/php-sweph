# PHP Extension for Swiss Ephemeris

## IMPORTANT: PLEASE READ

**2026-03-24**

This repository has been transferred from its original location courtesy of
@cyjoelchen.

If you are using the old repository URL in any of your workflows, please
update it to:

https://github.com/kevindecapite/php-sweph

This is the new home for this extension, where it will be maintained
indefinitely. Contributions are welcome!

## Introduction

`php-sweph` is a native PHP extension for the Swiss Ephemeris library
developed by Astrodienst.

The extension is statically linked with `libswe.a` and provides direct
access to Swiss Ephemeris functions from PHP.

No external executable, such as `swetest`, and no external calculation
service are required.

The extension supports astronomical calculations for both tropical
and sidereal astrology.

## Swiss Ephemeris 3.02.00

This version integrates Swiss Ephemeris 3.02.00 and provides:

- 103 PHP functions
- 246 PHP constants
- Built-in planetary ephemeris data
- Built-in fixed-star and fictitious-body data
- Support for external Swiss Ephemeris and JPL ephemeris files
- Additional ephemeris metadata and configuration functions
- Corrected PHP type declarations
- Improved memory management and input string safety
- Extended regression test coverage

### Additional PHP functions

The following functions have been added to the PHP extension:

| Function | Description |
| --- | --- |
| `swe_get_denum()` | Returns the Development Ephemeris number. |
| `swe_set_lapse_rate()` | Configures the atmospheric temperature lapse rate. |
| `swe_set_interpolate_nut()` | Enables or disables nutation interpolation. |

The new Swiss Ephemeris context-based `swe_ctx_*` API is not yet
exposed by this PHP extension.

### Migration from Swiss Ephemeris 2

Existing applications should consult the
[Migration guide](doc/migration-3.02.md) before upgrading.

The guide explains changes in ephemeris data handling, constants,
PHP function signatures, return values and numerical results.

## PHP Compatibility

Previous releases of this extension have been tested with:

- PHP 7.4
- PHP 8.0
- PHP 8.1
- PHP 8.2
- PHP 8.3
- PHP 8.4
- PHP 8.5

The Swiss Ephemeris 3.02.00 integration has been successfully
tested with PHP 8.6.1 on macOS ARM64.

All 90 regression tests passed in this environment:

| Result | Count |
| --- | ---: |
| Passed | 90 |
| Failed | 0 |
| Warnings | 0 |
| Skipped | 0 |

Compatibility of this integration with other PHP versions and
platforms is subject to further regression testing.

## License

`php-sweph` is work derived from the original release of the
Astrodienst Swiss Ephemeris library.

To use `php-sweph`, the licensing conditions imposed by Astrodienst
for Swiss Ephemeris must be fulfilled.

A copy of the Swiss Ephemeris license is available in:

- [Swiss Ephemeris License](sweph/src/LICENSE)
- [GNU Affero General Public License](sweph/src/agpl-3.0.txt)

Since Swiss Ephemeris release 2.10.01, the GPL license has been
replaced with the AGPL license as one of the options in
Astrodienst's dual licensing model.

See also the [php-sweph license](LICENSE.md).

## Installation

### Requirements

Building the extension requires:

- PHP with matching development tools
- `phpize`
- `php-config`
- A C compiler
- `make`
- Autoconf
- Git

The PHP development tools must match the PHP installation for
which the extension is being built.

This is particularly important on systems with multiple installed
PHP versions.

### Linux

On Debian and Ubuntu, the required development tools are typically
available through the following packages:

```bash
sudo apt install build-essential autoconf git php-dev
```

When using a version-specific PHP installation, install the
corresponding PHP development package instead.

### macOS

On macOS, PHP and the required build tools can be installed using
Homebrew.

Install the Xcode Command Line Tools if they are not already
available:

```bash
xcode-select --install
```

Install PHP and the additional build tools:

```bash
brew install php autoconf
```

### Verify the PHP build environment

Before compiling, verify that PHP and its development tools
belong to the same installation:

```bash
php -v
phpize --version
php-config --version
```

### Obtain the source code

```bash
git clone https://github.com/kevindecapite/php-sweph.git
cd php-sweph
```

This project uses tagged releases.

For production installations, select an appropriate stable release
tag before building.

Available release tags can be listed with:

```bash
git tag --list
```

Development branches may contain changes that have not yet been
released or fully validated.

### Compile the extension

From the repository root:

```bash
phpize
./configure
make
```

The Swiss Ephemeris static library is built as part of the
extension build process when required.

After a successful build, the extension is available at:

```text
modules/swephp.so
```

### Test before installing

The compiled extension can be tested directly without installing
it into the system PHP configuration:

```bash
php -n -d "extension=$PWD/modules/swephp.so" -r '
echo "Swiss Ephemeris: ", swe_version(), PHP_EOL;
'
```

For this integration, the expected output is:

```text
Swiss Ephemeris: 3.02.00
```

Run the regression tests:

```bash
NO_INTERACTION=1 REPORT_EXIT_STATUS=1 make test
```

### Install the extension

After a successful build and test:

```bash
make install
```

If the PHP extension directory requires elevated permissions:

```bash
sudo make install
```

The installation directory can be determined with:

```bash
php-config --extension-dir
```

### Enable the extension

Determine the PHP configuration files used by your installation:

```bash
php --ini
```

Add the following directive to the appropriate `php.ini` file
or to a separate configuration file in PHP's scanned
configuration directory:

```ini
extension=swephp.so
```

For example, a separate configuration file may be named:

```text
swephp.ini
```

Do not add the extension directive more than once.

PHP CLI, PHP-FPM and Apache may use different configuration files
or separate PHP installations.

When using PHP-FPM or Apache, enable the extension for the PHP
installation used by the web application and reload or restart
the corresponding service.

### Verify the installation

```bash
php --ri swephp
```

The output should include:

| Setting | Value |
| --- | --- |
| swephp support | enabled |
| library (libswe.a) version | 3.02.00 |

The actual default ephemeris path is also displayed.

Alternatively, verify the installed extension using:

```bash
php -r 'echo swe_version(), PHP_EOL;'
```

## Ephemeris Data Files

### Built-in ephemeris data

Swiss Ephemeris 3 includes planetary ephemeris data compiled into
the library.

The built-in planetary ephemeris covers approximately
1200 CE to 2400 CE.

Fixed-star and fictitious-body data are also compiled into
the library.

For supported celestial objects and dates within the built-in
range, no external ephemeris data files are required.

### External ephemeris data

External files may still be required for:

- Calculations outside the built-in date range
- Additional asteroids and other celestial objects
- Planetary moons
- Direct JPL ephemeris calculations
- Optional replacement data

External ephemeris files can be obtained from Astrodienst:

https://www.astro.com/ftp/swisseph/

Configure their location from PHP using:

```php
swe_set_ephe_path('/path/to/ephemeris');
```

The `SE_EPHE_PATH` environment variable can also be used to
configure the ephemeris search path.

If set to a non-empty value, this environment variable takes
precedence over the path supplied to `swe_set_ephe_path()`.

### Ephemeris flags

Swiss Ephemeris 3 no longer provides the independent Moshier
ephemeris as used in earlier versions.

For compatibility, `SEFLG_MOSEPH` remains available as an alias
of `SEFLG_SWIEPH`.

New applications should use `SEFLG_SWIEPH` for standard
Swiss Ephemeris calculations.

## PHP Examples

### Calculate a planetary position

The following example calculates the tropical geocentric
position of the Sun for January 1, 2000, at 12:00 UT.

```php
<?php

declare(strict_types=1);

$jd = swe_julday(2000, 1, 1, 12.0, SE_GREG_CAL);

$result = swe_calc_ut(
    $jd,
    SE_SUN,
    SEFLG_SWIEPH | SEFLG_SPEED
);

if ($result['rc'] < 0) {
    throw new RuntimeException($result['serr']);
}

printf("Swiss Ephemeris: %s\n", swe_version());
printf("Julian day: %.6f\n", $jd);
printf("Longitude: %.9f\n", $result[0]);
printf("Latitude: %.9f\n", $result[1]);
printf("Distance: %.9f AU\n", $result[2]);
printf("Longitude speed: %.9f deg/day\n", $result[3]);
```

### Calculate planetary positions

```php
<?php

declare(strict_types=1);

$jd = swe_julday(2000, 1, 1, 12.0, SE_GREG_CAL);

$planets = [];

for ($planet = SE_SUN; $planet <= SE_PLUTO; $planet++) {
    $result = swe_calc_ut(
        $jd,
        $planet,
        SEFLG_SWIEPH | SEFLG_SPEED
    );

    if ($result['rc'] < 0) {
        throw new RuntimeException($result['serr']);
    }

    $planets[] = [
        'name' => swe_get_planet_name($planet),
        'longitude' => $result[0],
        'latitude' => $result[1],
        'distance' => $result[2],
        'speed' => $result[3],
    ];
}

echo json_encode(
    $planets,
    JSON_PRETTY_PRINT | JSON_THROW_ON_ERROR
);
```

### Calculate sidereal positions

Swiss Ephemeris also supports sidereal calculations using
different ayanamsa models.

This example uses the True Citra ayanamsa.

```php
<?php

declare(strict_types=1);

swe_set_sid_mode(SE_SIDM_TRUE_CITRA, 0.0, 0.0);

$jd = swe_julday(2000, 1, 1, 12.0, SE_GREG_CAL);

$result = swe_calc_ut(
    $jd,
    SE_SUN,
    SEFLG_SWIEPH | SEFLG_SIDEREAL | SEFLG_SPEED
);

if ($result['rc'] < 0) {
    throw new RuntimeException($result['serr']);
}

printf("Sidereal longitude: %.9f\n", $result[0]);
printf("Ayanamsa: %.9f\n", swe_get_ayanamsa_ut($jd));
```

### Calculate house cusps

The following example calculates Placidus house cusps for
Taipei, Taiwan.

```php
<?php

declare(strict_types=1);

$jd = swe_julday(2000, 1, 1, 12.0, SE_GREG_CAL);

$latitude = 25.05;
$longitude = 121.5;

$result = swe_houses($jd, $latitude, $longitude, 'P');

if ($result === null || $result['rc'] < 0) {
    throw new RuntimeException('House calculation failed.');
}

for ($house = 1; $house <= 12; $house++) {
    printf(
        "House %02d: %.9f\n",
        $house,
        $result['cusps'][$house]
    );
}
```

### Command-line usage

PHP functions can also be executed directly from the command line:

```bash
php -r 'echo swe_version(), PHP_EOL;'
```

```bash
php -r 'var_dump(swe_get_denum());'
```

The expected output for the built-in DE441 ephemeris is:

```text
int(441)
```

## Documentation

### PHP Extension Documentation

- [PHP API Reference (Markdown)](doc/doc.md)
- [PHP API Reference (HTML)](doc/doc.html)
- [Migration guide for Swiss Ephemeris 3.02.00](doc/migration-3.02.md)

### Swiss Ephemeris Documentation

- [Programmer's Manual (Markdown)](sweph/doc/swephprg3.md)
- [Programmer's Manual (PDF)](sweph/doc/swephprg3.pdf)
- [General Documentation (Markdown)](sweph/doc/swisseph3.md)
- [General Documentation (PDF)](sweph/doc/swisseph3.pdf)

The official Swiss Ephemeris 3 repository is available at:

https://github.com/aloistr/swisseph3

### Inline documentation

The PHP extension API documentation is maintained directly in
`swephp.c` using POD (Plain Old Documentation).

To view the inline documentation:

```bash
perldoc swephp.c
```

### Regenerate the PHP API documentation

Documentation generation requires Perl with `pod2html`
and Pandoc.

On macOS, Pandoc can be installed with:

```bash
brew install pandoc
```

On Debian and Ubuntu:

```bash
sudo apt install pandoc
```

From the repository root, regenerate both documentation formats:

```bash
(
    set -e

    tmpdir="$(mktemp -d)"
    trap 'rm -rf "$tmpdir"' EXIT

    pod2html \
        --infile=swephp.c \
        --outfile="$tmpdir/doc.html" \
        --cachedir="$tmpdir" \
        --title="php-sweph API Reference"

    pandoc \
        --from=html \
        --to=gfm \
        --wrap=none \
        "$tmpdir/doc.html" \
        --output="$tmpdir/doc.md"

    mv "$tmpdir/doc.html" doc/doc.html
    mv "$tmpdir/doc.md" doc/doc.md
)
```

These documentation tools are not required to build or run
the PHP extension.

## IDE Support

The PHP extension includes typed declarations in:

```text
swephp.stub.php
```

The stub file defines PHP function signatures and is used to
generate the extension's argument information headers:

```text
swephp_arginfo.h
swephp_legacy_arginfo.h
```

The stub should not be loaded as an ordinary PHP application file.

A separate PhpStorm integration project is also available:

https://github.com/arcpointgroup/phpstorm-library-plugin

Its coverage of newly introduced functions and signatures may
depend on the version being used.

## Development

### Local development

The extension can be compiled and tested without installing it
globally:

```bash
phpize
./configure
make
```

Load the local extension for command-line testing:

```bash
php -n -d "extension=$PWD/modules/swephp.so" -r '
echo swe_version(), PHP_EOL;
'
```

### Regression tests

Run the complete test suite:

```bash
NO_INTERACTION=1 REPORT_EXIT_STATUS=1 make test
```

Run an individual test:

```bash
NO_INTERACTION=1 REPORT_EXIT_STATUS=1 \
    make test TESTS=tests/swe_calc.phpt
```

To test the extension independently of an externally configured
ephemeris path:

```bash
env -u SE_EPHE_PATH \
    NO_INTERACTION=1 \
    REPORT_EXIT_STATUS=1 \
    make test TESTS=tests
```

The test suite includes checks for:

- Planetary calculations
- Fixed-star calculations
- House calculations
- Tropical and sidereal calculations
- Date and calendar conversions
- Delta T
- Eclipses and occultations
- Rising, setting and meridian transits
- Atmospheric refraction
- Heliacal phenomena
- Orbital nodes and apsides
- PHP input and return types
- Optional and nullable parameters
- Backward compatibility
- Input string handling
- Ephemeris metadata
- Atmospheric lapse rate configuration
- Nutation interpolation

When changing PHP function signatures, update the stub file
and regenerate the corresponding argument information headers.

When updating the embedded Swiss Ephemeris library, perform
a clean rebuild to avoid linking against an older `libswe.a`.

### Docker development

A Docker-based development environment is also provided.

Build the development image:

```bash
docker build -t php_sweph .
```

Start the container:

```bash
docker run --rm --name php-sweph -dit \
    -v "$PWD:/root/php-sweph" php_sweph
```

Open an interactive shell:

```bash
docker exec -it php-sweph bash
```

The existing `build-se` script can be used within its intended
development environment:

```bash
./build-se
```

Unlike the local build procedure, this script also installs
the extension and modifies PHP configuration.

When finished:

```bash
exit
docker stop php-sweph
```

The container is removed automatically because it was started
with the `--rm` option.

## Troubleshooting

### Extension is not loaded

Check the PHP configuration:

```bash
php --ini
php -m
php --ri swephp
```

### Unexpected extension version

Verify the version of the loaded Swiss Ephemeris library:

```bash
php -r 'echo swe_version(), PHP_EOL;'
```

Compare it with the locally compiled extension:

```bash
php -n -d "extension=$PWD/modules/swephp.so" -r '
echo swe_version(), PHP_EOL;
'
```

Different results may indicate that the system PHP installation
is still loading an older extension.

### PHP build environment mismatch

Check the PHP executable and development tools:

```bash
command -v php
command -v phpize
command -v php-config

php -v
phpize --version
php-config --version
```

### Missing ephemeris files

Verify the calculation date, celestial object and requested
ephemeris flags.

Check whether the required data are included in the built-in
ephemeris or require external files.

Also check whether the `SE_EPHE_PATH` environment variable is
overriding the configured ephemeris path.

Additional troubleshooting information is available in the
[project Wiki](https://github.com/kevindecapite/php-sweph/wiki).

## Contributing

Contributions are welcome.

Please read the [contribution guidelines](CONTRIBUTING.md)
before submitting changes.

### If you have collaborator access

1. Open or select a GitHub issue describing the work.
2. Synchronize your local repository with the upstream project.
3. Create a dedicated working branch.
4. Implement the changes and run the regression tests.
5. Write clear, focused commit messages.
6. Push the working branch.
7. Create a pull request.
8. Request a review from another collaborator.
9. Merge the pull request after approval.

### If you are not a collaborator

1. Fork the repository and clone your fork locally.
2. Configure the upstream remote.
3. Synchronize your local repository with the upstream project.
4. Open or select a GitHub issue.
5. Create a dedicated working branch.
6. Implement and test your changes.
7. Update the documentation where appropriate.
8. Write clear, focused commit messages.
9. Push the working branch to your fork.
10. Create a pull request to the upstream repository.
11. Respond to code review feedback.

Changes to astronomical calculations should be verified against
the corresponding native Swiss Ephemeris functions.

Preserving backward compatibility for existing PHP applications
is an important consideration when introducing API changes.

## Acknowledgements

Swiss Ephemeris is developed and maintained by Astrodienst.

Thanks to the original php-sweph authors, maintainers and
contributors, including @cyjoelchen and @kevindecapite, for
making the Swiss Ephemeris library available to PHP developers.

