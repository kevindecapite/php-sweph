# Appendices {#appendices}

## A. The gravity deflection for a planet passing behind the Sun {#a.-the-gravity-deflection-for-a-planet-passing-behind-the-sun}

The calculation of the apparent position of a planet involves a relativistic effect, which is the curvature of space by the gravity field of the Sun. This can also be described by a semi-classical algorithm, where the photon travelling from the planet to the observer is deflected in the Newtonian gravity field of the Sun, where the photon has a non-zero mass arising from its energy. To get the correct relativistic result, a correction factor 2.0 must be included in the calculation.

A problem arises when a planet disappears behind the solar disk, as seen from the Earth. This happens often.

> **Planet Number of passes behind the Sun between 3000 BCE and 3000 CE**
>
> Mercury 1723
>
> Venus 456
>
> Mars 412
>
> Jupiter 793
>
> Saturn 428
>
> Uranus 1376
>
> Neptune 543
>
> Pluto 57

A typical occultation of a planet by the Solar disk, which has a diameter of approx. 0.5 degree, has a duration of about 12 hours. For the outer planets it is mostly the speed of the Earth\'s movement which determines this duration.

Strictly speaking, there is no apparent position of a planet when it is eclipsed by the Sun. No photon from the planet reaches the observer\'s eye on Earth. Should one drop gravitational deflection, but keep aberration and light-time correction, or should one switch completely from apparent positions to true positions for occulted planets? In both cases, one would come up with an ephemeris which contains discontinuities, when at the moment of occultation at the Solar limb suddenly an effect is switched off.

Discontinuities in the ephemeris need to be avoided for several reasons. On the level of physics, there cannot be a discontinuity. The planet cannot jump from one position to another. On the level of mathematics, a non-steady function is a nightmare for computing any derived phenomena from this function, e.g. the time and duration of an astrological transit over a natal body, or an aspect of the planet.

Nobody seems to have handled this problem before in astronomical literature. To solve this problem, we have used the following approach: We replace the Sun, which is totally opaque for electromagnetic waves and not transparent for the photons coming from a planet behind it, by a transparent gravity field. This gravity field has the same strength and spatial distribution as the gravity field of the Sun. For photons from occulted planets, we compute their path and deflection in this gravity field, and from this calculation we get reasonable apparent positions also for occulted planets.

The calculation has been carried out with a semi-classical Newtonian model, which can be expected to give the correct relativistic result when it is multiplied with a correction factor 2. The mass of the Sun is mostly concentrated near its center; the outer regions of the Solar sphere have a low mass density. We used the a mass density distribution from the Solar standard model, assuming it to have spherical symmetry (our Sun mass distribution m® is from Michael Stix, The Sun, p. 47). The path of photons through this gravity field was computed by numerical integration. The application of this model in the actual ephemeris could then be greatly simplified by deriving an effective Solar mass which a photon "sees" when it passes close by or "through" the Sun. This effective mass depends only from the closest distance to the Solar center which a photon reaches when it travels from the occulted planet to the observer. The dependence of the effective mass from the occulted planet\'s distance is so small that it can be neglected for our target precision of 0.001 arc seconds.

For a remote planet just at the edge of the Solar disk the gravity deflection is about 1.8", always pointing away from the center of the Sun. This means that the planet is already slightly behind the Solar disk (with a diameter of 1800") when it appears to be at the limb, because the light bends around the Sun. When the planet now passes on a central path behind the Solar disk, the virtual gravity deflection we compute increases to 2.57 times the deflection at the limb, and this maximum is reached at about 0.24 of the Solar radius. Closer to the Solar center, the deflection drops and reaches zero for photons passing centrally through the Sun\'s gravity field.

We have discussed our approach with Dr. Myles Standish from JPL and here is his comment (private email to Alois Treindl, 12-Sep-1997):

> *"\... it seems that your approach is entirely reasonable and can be easily justified as long as you choose a reasonable model for the density of the Sun. The solution may become more difficult if an ellipsoidal Sun is considered, but certainly that is an additional refinement which cannot be crucial."*

## B. Asteroid names and numbers {#b.-asteroid-names-and-numbers}

An asteroid is selected by its catalogue number, which is given by the Minor Planet Center (MPC) of the IAU. In the programming interface, the body number is `SE_AST_OFFSET` (10000) plus the catalogue number; for example, 433 Eros is body 10433. In swetest, an asteroid is selected with -ps and -xs followed by its number, e.g. -ps -xs433 for Eros.

Lists of the asteroid names with their numbers:

-   The file [seasnam.txt]{.file} in the ephemeris directory contains the numbers and names of all named asteroids. [swe_calc()]{.fn} takes the asteroid names from this file. It can be updated from the list of the Minor Planet Center (see the programmer's documentation).

-   Minor Planet Center, list of named asteroids: <https://www.minorplanetcenter.net/iau/lists/MPNames.html>

-   Astrodienst, alphabetical lists of the named asteroids with their numbers: <https://www.astro.com/swisseph/astlist_e.htm>

On www.astro.com, asteroids can also be selected by name in the Extended Chart Selection (Additional objects), from a list of about 26500 asteroids named officially by the IAU, which is updated periodically from the list of the Minor Planet Center.

Which asteroid files are available, and how they were computed, is described in section [Asteroids](#asteroids).

##  C. How to Compare the Swiss Ephemeris with Ephemerides of the JPL Horizons System {#c.-how-to-compare-the-swiss-ephemeris-with-ephemerides-of-the-jpl-horizons-system}

Time and again people complain that they find serious differences between the Swiss Ephemeris and JPL Horizons.

Comparing the Swiss Ephemeris with output from JPL Horizons is unfortunately not trivial. In the following, examples are given how you could proceed to arrive at “identical” positions. All numbers given below are from tests made in November 2026 with Swiss Ephemeris 3.00.00. For all tests of this appendix, the output of swetest of Swiss Ephemeris 3 is identical to that of version 2.10.04.

*(Moved from section 2.1.2, 25-nov-26.)*

### Swiss Ephemeris and JPL Horizons System of NASA

The Swiss Ephemeris can reproduc **astrometric planetary positions ICRF/J2000** of the JPL Horizons System precisely. However, there is a constant offset of about 53 mas (milli-arcseconds) in RA with **apparent positions**. The same deviations also occur if Horizons is compared with the example calculations given in the Astronomical Almanac.

With ephemerides relative to the equinox of date, Horizons uses a different reference ecliptic than Astronomical Almanac and the Swiss Ephemeris. It follows IERS Conventions 1996 (p. 22), which recommend the old precession model IAU 1976 (Lieske) and nutation IAU 1980 (Wahr). On the other hand, the Astronomical Almanac and the Swiss Ephemeris follow IERS Conventions 2003 and 2010 with more recent precession and nutation models. As a result of the different reference ecliptics used, there is the mentioned constant offset of 53 mas in RA between Horizons and the Swiss Ephemeris.

It should be understood that these differences in apparent ephemerides are not the result of an error on the side of the Swiss Ephemeris and much less on the side of Horizons. Both systems are valid. According to private communication with Jon Giorgini (5 April 2021), there are also (low-priority) plans to implement the more recent conventions in Horizons *as an option*. With this option, the 53 mas-difference should disappear and the remaining error of about 1 mas will be due to free core nutation, which is considered by Horizons, but not by the Swiss Ephemeris.

With the JPL file [de441.eph]{.file}, the Swiss Ephemeris can reproduce Horizons positions (swetest option -jplhora), with input time in TT and, from version 3.00 on, also in UT. With the compressed files sepl\*.se3 the Horizons mode is ignored with a warning; these files reproduce the positions of the JPL file on average within 0.2 mas; even the largest deviations are only 1.2 mas, for the Moon 1.7 mas (see "Precision of the compressed ephemeris").

More information on this and technical details are found in the programmer's documentation and in the source code in file swephlib.h.

IERS Conventions 1996, 2003, and 2010 can be read or downloaded from here:

<http://www.iers.org/IERS/EN/DataProducts/Conventions/conventions.html> (retrieved 6 April 2026)

Many thanks to Jon Giorgini, developer of the Horizons System, for explaining us the methods used at JPL.

### What you need

The Swiss Ephemeris test program swetest, in its most recent version.

It can be downloaded from the Swiss Ephemeris 3 repository on GitHub:

-   Linux (x86-64): https://github.com/aloistr/swisseph3/tree/main/bin
-   Windows: https://github.com/aloistr/swisseph3/tree/main/windows (swetest.exe, which needs swedll64.dll from the same folder)

Alternatively, you could use the online Swiss Ephemeris test page at

-   https://www.astro.com/swisseph/swetest.htm

If you use swetest on your own computer, you need the JPL data file [de441.eph]{.file} in your ephemeris path. The swetest option -ejplde441.eph tells swetest to use it. Using the online test page will be easier, because you need not worry about correct installation, and you will have the JPL data file available.

You can also use the compressed files sepl\*.se3, which contain the planets and the Moon (for the year 2016: sepl_18.se3; the files sepl_12.se3 and sepl_18.se3, 1200 CE to 2400 CE, are also built into the library). Then the results differ from those with the JPL file by the error of the compression, which is at most about 1 to 2 milliarcseconds (mas). But the options -jplhora and -jplhor, which reproduce the reference frame used by Horizons for apparent positions of date (tests 3 to 10), work only with the JPL file. With the compressed files they are ignored (with a warning), and apparent positions of date then differ from Horizons as described at the end of test 3.

JPL Horizons can be used:

-   with the web interface: https://ssd.jpl.nasa.gov/horizons/app.html

-   with the Horizons API (for scripts and repeated tests): https://ssd.jpl.nasa.gov/api/horizons.api

In both cases, choose an “Observer table”, the time scale TT (terrestrial time), angles in degrees and extra precision. In swetest, a date given with -b and without -ut is in TT, as is a Julian day given with -bj.

The examples below use the Horizons API with the program curl, which is available on Linux, macOS and Windows 10 and later. Each request is one command; the lines end with a backslash, so that the command can be pasted into a Unix shell as it is (on Windows, write it on one line without the backslashes). Horizons answers with a text that contains a header, the data between the lines \$\$SOE and \$\$EOE, and an explanation of the columns. Only the data lines are shown below. With `CSV_FORMAT`=‘YES’ the columns are separated by commas; the first column is the Julian day (TT), the next two are flags (daylight and moon above the horizon, only for topocentric requests), then follow the requested quantities.

Planets with moons: the Swiss Ephemeris gives the barycentre of the planet with its moons (see test 6). For Jupiter to Pluto, compare with the Horizons targets 5, 6, 7, 8, 9 (barycentres), not with 599, 699 etc. (the planet bodies).

### Test 1: Astrometric positions, ICRF/J2000

Mars as seen from the geocentre, 25 to 27 October 2016, astrometric right ascension and declination (Horizons quantity 1).

Horizons API request:

    curl -s -G https://ssd.jpl.nasa.gov/api/horizons.api \
    --data-urlencode "format=text" --data-urlencode "COMMAND='499'" \
    --data-urlencode "OBJ_DATA='NO'" --data-urlencode "MAKE_EPHEM='YES'" \
    --data-urlencode "EPHEM_TYPE='OBSERVER'" --data-urlencode "CENTER='500@399'" \
    --data-urlencode "TLIST='2457686.500000000' '2457687.500000000' '2457688.500000000'" \
    --data-urlencode "TLIST_TYPE='JD'" --data-urlencode "TIME_TYPE='TT'" \
    --data-urlencode "QUANTITIES='1'" --data-urlencode "ANG_FORMAT='DEG'" \
    --data-urlencode "EXTRA_PREC='YES'" --data-urlencode "CSV_FORMAT='YES'" \
    --data-urlencode "CAL_FORMAT='JD'"

Horizons data (JD TT, right ascension and declination in degrees):

    2457686.500000000, , , 290.601363741, -24.159374526,
    2457687.500000000, , , 291.371749213, -24.041966988,
    2457688.500000000, , , 292.142485196, -23.920696928,

swetest:

    swetest -bj2457686.5 -n3 -s1 -p4 -j2000 -icrs -noaberr -nodefl -ejplde441.eph -fTad -ep -head
    25.10.2016  290.60136375450 -24.15937452363
    26.10.2016  291.37174922689 -24.04196698592
    27.10.2016  292.14248520964 -23.92069692574

(-j2000 -icrs: ICRF/J2000 frame; -noaberr -nodefl: no aberration, no light deflection; -fTad: date, right ascension and declination in degrees; -ep: more decimals.)

The difference is 0.05 mas. With the compressed files instead of -ejplde441.eph it is 0.07 mas.

### Test 2: Apparent positions in ICRF

The same as test 1, but with Horizons quantity 45 (apparent right ascension and declination in ICRF).

Horizons API request:

    curl -s -G https://ssd.jpl.nasa.gov/api/horizons.api \
    --data-urlencode "format=text" --data-urlencode "COMMAND='499'" \
    --data-urlencode "OBJ_DATA='NO'" --data-urlencode "MAKE_EPHEM='YES'" \
    --data-urlencode "EPHEM_TYPE='OBSERVER'" --data-urlencode "CENTER='500@399'" \
    --data-urlencode "TLIST='2457686.500000000' '2457687.500000000' '2457688.500000000'" \
    --data-urlencode "TLIST_TYPE='JD'" --data-urlencode "TIME_TYPE='TT'" \
    --data-urlencode "QUANTITIES='45'" --data-urlencode "ANG_FORMAT='DEG'" \
    --data-urlencode "EXTRA_PREC='YES'" --data-urlencode "CSV_FORMAT='YES'" \
    --data-urlencode "CAL_FORMAT='JD'"

Horizons data (JD TT, apparent right ascension and declination in ICRF, degrees):

    2457686.500000000, , , 290.599900608, -24.159764613,
    2457687.500000000, , , 291.370259376, -24.042366117,
    2457688.500000000, , , 292.140968896, -23.921105301,

swetest:

    swetest -bj2457686.5 -n3 -s1 -p4 -j2000 -icrs -ejplde441.eph -fTad -ep -head
    25.10.2016  290.59990062222 -24.15976461108
    26.10.2016  291.37025938960 -24.04236611471
    27.10.2016  292.14096890947 -23.92110529902

Difference: 0.05 mas.

### Test 3: Apparent positions, true equinox of date

Horizons quantities 2 (apparent right ascension and declination of date) and 31 (ecliptic longitude and latitude of date). For these, Horizons uses the older IAU 1976 precession and IAU 1980 nutation (see section “Swiss Ephemeris and JPL Horizons System of NASA”). The swetest option -jplhora reproduces this frame.

Horizons API request:

    curl -s -G https://ssd.jpl.nasa.gov/api/horizons.api \
    --data-urlencode "format=text" --data-urlencode "COMMAND='499'" \
    --data-urlencode "OBJ_DATA='NO'" --data-urlencode "MAKE_EPHEM='YES'" \
    --data-urlencode "EPHEM_TYPE='OBSERVER'" --data-urlencode "CENTER='500@399'" \
    --data-urlencode "TLIST='2457686.500000000' '2457687.500000000' '2457688.500000000'" \
    --data-urlencode "TLIST_TYPE='JD'" --data-urlencode "TIME_TYPE='TT'" \
    --data-urlencode "QUANTITIES='2,31'" --data-urlencode "ANG_FORMAT='DEG'" \
    --data-urlencode "EXTRA_PREC='YES'" --data-urlencode "CSV_FORMAT='YES'" \
    --data-urlencode "CAL_FORMAT='JD'"

Horizons data (JD TT, apparent right ascension and declination of date, ecliptic longitude and latitude of date, degrees):

    2457686.500000000, , , 290.852020529, -24.124729253, 288.9700709, -2.0525054,
    2457687.500000000, , , 291.621969555, -24.006179518, 289.6832955, -2.0365322,
    2457688.500000000, , , 292.392251091, -23.883771303, 290.3981125, -2.0204724,

swetest (-fTadlb: date, right ascension, declination, ecliptic longitude and latitude):

    swetest -bj2457686.5 -n3 -s1 -p4 -jplhora -ejplde441.eph -fTadlb -ep -head
    25.10.2016  290.85202055550 -24.12472920112  288.97007091318 -2.05250515688
    26.10.2016  291.62196956892 -24.00617946029  289.68329550666 -2.03653198433
    27.10.2016  292.39225106344 -23.88377124163  290.39811243390 -2.02047214246

Difference: 0.24 mas in right ascension and declination, 0.96 mas in ecliptic longitude and latitude (Horizons gives the ecliptic coordinates with 7 decimals only, i.e. 0.36 mas).

Without -jplhora, swetest gives positions according to the current IAU models (as the Astronomical Almanac). For dates between 1962 and 2026, for which Horizons uses observed Earth orientation data, they differ from Horizons by an almost constant offset in right ascension of 50 to 54 mas (52 mas in this example); the declinations agree within about 1 mas. In ecliptic coordinates the difference is 46 to 49 mas in longitude and up to 41 mas in latitude; the obliquity of the ecliptic used by Horizons (IAU 1980) is 35 mas larger than that of the current IAU model. The offset comes from the older IAU 1976/1980 precession-nutation theory used by Horizons (Swiss Ephemeris uses the IAU 2000/2006 theory), from the free nutation, which Swiss Ephemeris does not consider, and from a small remainder of unknown origin. Outside this period the difference grows; for Mars it is on average about 0.16 arcsec around 1900, 0.27 arcsec around 2100 and 1 arcsec around 1600.

### Test 4: Heliocentric positions

Mars as seen from the Sun (Horizons center 500\@10). The heliocentric positions of the Swiss Ephemeris include the light-time and the aberration caused by the motion of the Sun around the barycentre of the solar system (up to about 0.01"), for the planets, the Earth, the Moon and the asteroids (not for planetary moons and centers of body). There is no deflection of light for an observer at the Sun. With the option -noaberr (SEFLG_NOABERR), the Swiss Ephemeris gives astrometric heliocentric positions.

Astrometric right ascension and declination (Horizons quantity 1: light-time, but no aberration and no deflection of light):

    curl -s -G https://ssd.jpl.nasa.gov/api/horizons.api \
    --data-urlencode "format=text" --data-urlencode "COMMAND='499'" \
    --data-urlencode "OBJ_DATA='NO'" --data-urlencode "MAKE_EPHEM='YES'" \
    --data-urlencode "EPHEM_TYPE='OBSERVER'" --data-urlencode "CENTER='500@10'" \
    --data-urlencode "TLIST='2457686.500000000' '2457687.500000000' '2457688.500000000'" \
    --data-urlencode "TLIST_TYPE='JD'" --data-urlencode "TIME_TYPE='TT'" \
    --data-urlencode "QUANTITIES='1'" --data-urlencode "ANG_FORMAT='DEG'" \
    --data-urlencode "EXTRA_PREC='YES'" --data-urlencode "CSV_FORMAT='YES'" \
    --data-urlencode "CAL_FORMAT='JD'"

Horizons data (JD TT, astrometric right ascension and declination ICRF, degrees):

    2457686.500000000, , , 335.886762057, -11.970978760,
    2457687.500000000, , , 336.488994703, -11.735213729,
    2457688.500000000, , , 337.090240853, -11.498172547,

swetest:

    swetest -bj2457686.5 -n3 -s1 -p4 -hel -noaberr -j2000 -icrs -ejplde441.eph -fTad -ep -head
    25.10.2016  335.88676206732 -11.97097875564
    26.10.2016  336.48899471360 -11.73521372451
    27.10.2016  337.09024086362 -11.49817254247

Difference: 0.04 mas.

Apparent ecliptic positions (suggested by Dieter Koch): Horizons quantity 31 gives, "for a non-Earth observer, IAU76/80 standard epoch (J2000) Earth ecliptic longitude and latitude of the target centers' apparent position, with light-time, gravitational deflection of light, and stellar aberrations" (Horizons column description).

    curl -s -G https://ssd.jpl.nasa.gov/api/horizons.api \
    --data-urlencode "format=text" --data-urlencode "COMMAND='499'" \
    --data-urlencode "OBJ_DATA='NO'" --data-urlencode "MAKE_EPHEM='YES'" \
    --data-urlencode "EPHEM_TYPE='OBSERVER'" --data-urlencode "CENTER='500@10'" \
    --data-urlencode "TLIST='2457686.500000000' '2457687.500000000' '2457688.500000000'" \
    --data-urlencode "TLIST_TYPE='JD'" --data-urlencode "TIME_TYPE='TT'" \
    --data-urlencode "QUANTITIES='31'" --data-urlencode "ANG_FORMAT='DEG'" \
    --data-urlencode "EXTRA_PREC='YES'" --data-urlencode "CSV_FORMAT='YES'" \
    --data-urlencode "CAL_FORMAT='JD'"

Horizons data (JD TT, ecliptic longitude and latitude J2000, degrees):

    2457686.500000000, , , 333.2945586, -1.7951611,
    2457687.500000000, , , 333.9296465, -1.7901713,
    2457688.500000000, , , 334.5647784, -1.7849614,

swetest:

    swetest -bj2457686.5 -n3 -s1 -p4 -hel -j2000 -icrs -jplhor -ejplde441.eph -fTlb -ep -head
    25.10.2016  333.29455860995 -1.79516107533
    26.10.2016  333.92964652440 -1.79017134084
    27.10.2016  334.56477839318 -1.78496140888

Difference: at most 0.09 mas, below the rounding of the Horizons values (7 decimals, 0.18 mas). The option -jplhor is needed because Horizons defines the J2000 ecliptic with the obliquity of IAU 1976/1980 (84381.448"), the Swiss Ephemeris with that of IAU 2006 (84381.406"); without it, the latitude differs by 19 mas.

Horizons quantity 18 ("Heliocentric ecliptic lon. & lat.") is described as "Geometric heliocentric J2000 ecliptic longitude and latitude of target center at the instant light leaves it to be observed at print time (print time minus down-leg light-time)". It gives the same values as quantity 31, with one decimal less.


### Test 5: Ephemerides before 1962

Mars on 25 to 27 October 1800, apparent positions of date (quantities 2 and 31), same swetest options as in test 3.

Horizons API request:

    curl -s -G https://ssd.jpl.nasa.gov/api/horizons.api \
    --data-urlencode "format=text" --data-urlencode "COMMAND='499'" \
    --data-urlencode "OBJ_DATA='NO'" --data-urlencode "MAKE_EPHEM='YES'" \
    --data-urlencode "EPHEM_TYPE='OBSERVER'" --data-urlencode "CENTER='500@399'" \
    --data-urlencode "TLIST='2378793.500000000' '2378794.500000000' '2378795.500000000'" \
    --data-urlencode "TLIST_TYPE='JD'" --data-urlencode "TIME_TYPE='TT'" \
    --data-urlencode "QUANTITIES='2,31'" --data-urlencode "ANG_FORMAT='DEG'" \
    --data-urlencode "EXTRA_PREC='YES'" --data-urlencode "CSV_FORMAT='YES'" \
    --data-urlencode "CAL_FORMAT='JD'"

Horizons data:

    2378793.500000000, , , 49.431228792, 17.235898346, 51.5928490, -0.9812184,
    2378794.500000000, , , 49.110893537, 17.207694844, 51.2900167, -0.9289468,
    2378795.500000000, , , 48.781398629, 17.177210435, 50.9781913, -0.8760407,

swetest:

    swetest -b25.10.1800 -n3 -p4 -jplhora -ejplde441.eph -fTadlb -ep -head
    25.10.1800  49.43122844439  17.23589830850  51.59284864293 -0.98121838600
    26.10.1800  49.11089318991  17.20769480662  51.29001633692 -0.92894677075
    27.10.1800  48.78139828215  17.17721039689  50.97819097186 -0.87604065358

Difference: 1.2 to 1.3 mas.

If comparing BCE dates, please note that the Swiss Ephemeris uses astronomical year numbering whereas JPL Horizons uses historical year numbering. The latter omits the year 0, so that the astronomical year 0 corresponds to the historical year 1 BCE. For the Sun on 1 and 2 January 9901 BCE in Horizons, the year must be entered as -9900 in swetest (not -9901). The API request below gives the dates as Julian days, which avoids the problem.

Horizons API request (Sun, COMMAND=‘10’):

    curl -s -G https://ssd.jpl.nasa.gov/api/horizons.api \
    --data-urlencode "format=text" --data-urlencode "COMMAND='10'" \
    --data-urlencode "OBJ_DATA='NO'" --data-urlencode "MAKE_EPHEM='YES'" \
    --data-urlencode "EPHEM_TYPE='OBSERVER'" --data-urlencode "CENTER='500@399'" \
    --data-urlencode "TLIST='-1894917.500000000' '-1894916.500000000'" \
    --data-urlencode "TLIST_TYPE='JD'" --data-urlencode "TIME_TYPE='TT'" \
    --data-urlencode "QUANTITIES='2,31'" --data-urlencode "ANG_FORMAT='DEG'" \
    --data-urlencode "EXTRA_PREC='YES'" --data-urlencode "CSV_FORMAT='YES'" \
    --data-urlencode "CAL_FORMAT='JD'"

Horizons data (the ecliptic longitude and latitude are compared):

    -1894917.50000000, , , 204.200229325, -10.421880725, 206.2243356, -0.0001315,
    -1894916.50000000, , , 205.111718256, -10.781008767, 207.1895614, -0.0001634,

swetest:

    swetest -b1.1.-9900 -n2 -p0 -jplhora -ejplde441.eph -fTlb -ep -head
    01.01.-9900j  206.22433468694 -0.00013115477
    02.01.-9900j  207.18956052972 -0.00016302139

Difference: 3.5 mas.

### Test 6: Jupiter versus Jupiter barycentre

Horizons target 599 (Jupiter) against swetest -p5.

Horizons API request:

    curl -s -G https://ssd.jpl.nasa.gov/api/horizons.api \
    --data-urlencode "format=text" --data-urlencode "COMMAND='599'" \
    --data-urlencode "OBJ_DATA='NO'" --data-urlencode "MAKE_EPHEM='YES'" \
    --data-urlencode "EPHEM_TYPE='OBSERVER'" --data-urlencode "CENTER='500@399'" \
    --data-urlencode "TLIST='2457686.500000000' '2457687.500000000' '2457688.500000000'" \
    --data-urlencode "TLIST_TYPE='JD'" --data-urlencode "TIME_TYPE='TT'" \
    --data-urlencode "QUANTITIES='2,31'" --data-urlencode "ANG_FORMAT='DEG'" \
    --data-urlencode "EXTRA_PREC='YES'" --data-urlencode "CSV_FORMAT='YES'" \
    --data-urlencode "CAL_FORMAT='JD'"

Horizons data:

    2457686.500000000, , , 189.396982812, -2.837945527, 189.7497495, 1.1132097,
    2457687.500000000, , , 189.588722565, -2.918265712, 189.9574451, 1.1144607,
    2457688.500000000, , , 189.779925492, -2.998256668, 190.1645062, 1.1157484,

swetest:

    swetest -bj2457686.5 -n3 -s1 -p5 -jplhora -ejplde441.eph -fTadlb -ep -head
    25.10.2016  189.39697790515 -2.83794289675  189.74974391541  1.11321021208
    26.10.2016  189.58871247754 -2.91826076160  189.95743389388  1.11446129186
    27.10.2016  189.77991623814 -2.99825251991  190.16449611428  1.11574866338

Here we find a difference that did not appear with Mars: 40 mas. This is explained by the fact that the Swiss Ephemeris provides the position of the barycentre of the system of Jupiter with its moons, whereas Horizons target 599 is the planet itself.

With Horizons target 5 (Jupiter barycentre), i.e. the same request with COMMAND=‘5’, the Horizons data are:

    2457686.500000000, , , 189.396977861, -2.837942941, 189.7497439, 1.1132101,
    2457687.500000000, , , 189.588712442, -2.918260811, 189.9574339, 1.1144612,
    2457688.500000000, , , 189.779916236, -2.998252586, 190.1644961, 1.1157486,

and the difference from the swetest output above is 0.24 to 0.41 mas.

A similar effect occurs with the other planets that have moons. With Mars, the moons are so small that the effect does not appear in our comparison.

The JPL ephemeris DE441 does not provide the position of the centre of the disk of a planet, but only the centre of gravity of the planet’s satellite system.

### Test 7: Jupiter’s centre of body

Since Swiss Ephemeris version 2.10 (Nov. 2020), the centre of Jupiter’s body can also be calculated. The Horizons request and data are those of target 599 in test 6.

swetest:

    swetest -bj2457686.5 -n3 -s1 -p5 -cob -jplhora -ejplde441.eph -fTadlb -ep -head
    25.10.2016  189.39698285700 -2.83794548367  189.74974948068  1.11320977361
    26.10.2016  189.58872260017 -2.91826566233  189.95744511760  1.11446074900
    27.10.2016  189.77992549427 -2.99825660142  190.16450621981  1.11574853197

The same output can also be generated with -pv -xv9599 instead of -p5 -cob. Compared with Horizons target 599, the difference is 0.24 to 0.48 mas.

Important: All hitherto ephemerides and astrology softwares provide only the barycentre of the Jupiter system, i.e. the centre of mass of Jupiter together with all its moons, not the centre of Jupiter’s body or the real planet.

Software developers who want to implement centres of body have to know that the performance of this calculation is not as good as with the barycentres. Moreover, the time range is limited by the files: for Jupiter (sat/sepm9599.se1) from 27 Dec 1799 to 30 Dec 2199.

### Test 8: Geocentric position of a planetary moon

This test requires the ephemeris files sepm\* of the directory sat. Io (Horizons target 501), geocentric, apparent positions of date (quantities 2 and 31).

Horizons API request:

    curl -s -G https://ssd.jpl.nasa.gov/api/horizons.api \
    --data-urlencode "format=text" --data-urlencode "COMMAND='501'" \
    --data-urlencode "OBJ_DATA='NO'" --data-urlencode "MAKE_EPHEM='YES'" \
    --data-urlencode "EPHEM_TYPE='OBSERVER'" --data-urlencode "CENTER='500@399'" \
    --data-urlencode "TLIST='2457686.500000000' '2457687.500000000' '2457688.500000000'" \
    --data-urlencode "TLIST_TYPE='JD'" --data-urlencode "TIME_TYPE='TT'" \
    --data-urlencode "QUANTITIES='2,31'" --data-urlencode "ANG_FORMAT='DEG'" \
    --data-urlencode "EXTRA_PREC='YES'" --data-urlencode "CSV_FORMAT='YES'" \
    --data-urlencode "CAL_FORMAT='JD'"

Horizons data:

    2457686.500000000, , , 189.392032664, -2.836723330, 189.7447214, 1.1123936,
    2457687.500000000, , , 189.584387619, -2.915157982, 189.9522428, 1.1156213,
    2457688.500000000, , , 189.792966290, -3.005217220, 190.1792182, 1.1144498,

swetest:

    swetest -bj2457686.5 -n3 -s1 -pv -xv9501 -jplhora -ejplde441.eph -fTadlb -ep -head
    25.10.2016  189.39203269123 -2.83672327795  189.74472142397  1.11239364475
    26.10.2016  189.58438765090 -2.91515793018  189.95224278109  1.11562138336
    27.10.2016  189.79296627975 -3.00521714807  190.17921813674  1.11444990991

(For the numbering of the planetary moons, we use Horizons’ number + 9000, thus for Io 9000+501.) Difference: 0.26 to 0.46 mas.

### Test 9: Planetocentric position of a planetary moon

Io as seen from Jupiter (Horizons center 500\@599, i.e. Jupiter, centre of body), quantity 1 (astrometric, ICRF).

Horizons API request:

    curl -s -G https://ssd.jpl.nasa.gov/api/horizons.api \
    --data-urlencode "format=text" --data-urlencode "COMMAND='501'" \
    --data-urlencode "OBJ_DATA='NO'" --data-urlencode "MAKE_EPHEM='YES'" \
    --data-urlencode "EPHEM_TYPE='OBSERVER'" --data-urlencode "CENTER='500@599'" \
    --data-urlencode "TLIST='2457686.500000000' '2457687.500000000' '2457688.500000000'" \
    --data-urlencode "TLIST_TYPE='JD'" --data-urlencode "TIME_TYPE='TT'" \
    --data-urlencode "QUANTITIES='1'" --data-urlencode "ANG_FORMAT='DEG'" \
    --data-urlencode "EXTRA_PREC='YES'" --data-urlencode "CSV_FORMAT='YES'" \
    --data-urlencode "CAL_FORMAT='JD'"

Horizons data:

    2457686.500000000, , , 184.721291959, -3.156546561,
    2457687.500000000, , , 26.237872466, 12.675203108,
    2457688.500000000, , , 229.952562594, -20.550150774,

swetest:

    swetest -bj2457686.5 -n3 -s1 -pv -xv9501 -pc9599 -j2000 -icrs -noaberr -nodefl -ejplde441.eph -fTad -ep -head
    25.10.2016  184.72129510785 -3.15654801427
    26.10.2016  26.23787562381  12.67520432412
    27.10.2016  229.95256665102 -20.55015171381

For quantity 45 (apparent, ICRF), use the same request with QUANTITIES=‘45’, and swetest without -noaberr -nodefl. Horizons data:

    2457686.500000000, , , 184.723479483, -3.157483958,
    2457687.500000000, , , 26.235776236, 12.674457400,
    2457688.500000000, , , 229.954234375, -20.550493277,

swetest:

    swetest -bj2457686.5 -n3 -s1 -pv -xv9501 -pc9599 -j2000 -icrs -ejplde441.eph -fTad -ep -head
    25.10.2016  184.72348263173 -3.15748541093
    26.10.2016  26.23577939340  12.67445861606
    27.10.2016  229.95423843257 -20.55049421763

Difference: 14 mas in both cases. Depending on the selected moon, the accuracy will usually be better than 1 arcsec, but not always. With some very fast-moving moons, such as Phobos and Deimos, we cannot reach that.

Before a comparison is made, it should be made sure that Horizons has not updated the ephemeris of the moon since our file was made. Horizons gives the date of its ephemeris in the header of its output (“Revised”); the date of the Swiss Ephemeris file is in its header. If the Horizons date is younger, then our file may be outdated.

Please note that for quantity 2 (apparent right ascension and declination of date) agreement between Horizons and swetest is not possible in planetocentric mode, because Horizons uses the equator of the planet (e.g. Jupiter) whereas swetest always uses the true equator of date of the Earth.

If you want to compare other quantities in planetocentric mode, read the explanations at the end of the Horizons output to understand what exactly Horizons does, and find out if swetest can do the same. In case it does not work, you are welcome to ask for help in the Swiss Ephemeris mailing list.

### Test 10: Topocentric position of a planet

Venus as seen from Jerusalem (geographic longitude 35.233305 E, latitude 31.766694 N, altitude 0), 1 and 2 September 2015, 5h TT, apparent positions of date (quantities 2 and 31).

Horizons API request (the observer is given with CENTER=‘coord\@399’, `COORD_TYPE`=‘GEODETIC’ and `SITE_COORD`=‘longitude,latitude,altitude in km’):

    curl -s -G https://ssd.jpl.nasa.gov/api/horizons.api \
    --data-urlencode "format=text" --data-urlencode "COMMAND='299'" \
    --data-urlencode "OBJ_DATA='NO'" --data-urlencode "MAKE_EPHEM='YES'" \
    --data-urlencode "EPHEM_TYPE='OBSERVER'" --data-urlencode "CENTER='coord@399'" \
    --data-urlencode "TLIST='2457266.708333333' '2457267.708333333'" \
    --data-urlencode "TLIST_TYPE='JD'" --data-urlencode "TIME_TYPE='TT'" \
    --data-urlencode "QUANTITIES='2,31'" --data-urlencode "ANG_FORMAT='DEG'" \
    --data-urlencode "EXTRA_PREC='YES'" --data-urlencode "CSV_FORMAT='YES'" \
    --data-urlencode "CAL_FORMAT='JD'" --data-urlencode "COORD_TYPE='GEODETIC'" \
    --data-urlencode "SITE_COORD='35.233305,31.766694,0'"

Horizons data (the flags \* and m after the date: daylight, Moon above the horizon):

    2457266.708333333,*,m, 135.133735844, 9.053781649, 134.9240535, -7.6248476,
    2457267.708333333,*,m, 134.985403678, 9.211971677, 134.7370776, -7.5147578,

swetest:

    swetest -bj2457266.708333333 -n2 -s1 -p3 -jplhora -topo35.233305,31.766694,0 -ejplde441.eph -fTadlb -ep -head
    01.09.2015 5:00:00 TT  135.13373582304  9.05378189712  134.92405336790 -7.62484746438
    02.09.2015 5:00:00 TT  134.98540358858  9.21197191575  134.73707742116 -7.51475764890

Difference: 0.9 mas.

### On the Actual Accuracy of JPL Ephemerides

According to a paper by Standish and others on DE403, the accuracy of this ephemeris can be partly estimated from its difference from DE200. (E.M. Standish, X.X. Newhall, J.G. Williams, and W.M. Folkner, JPL Planetary and Lunar Ephemerides, DE403/LE403, JPL Interoffice Memorandum IOM 314.10-127, May 22, 1995, pp. 7f.)

So, what can be said regarding the actual accuracy of modern JPL ephemerides?

For the Moon, Sun, Mercury and Venus, the differences between DE441 and DE431 are considerably greater in the long term than the differences between the older DE431 and DE406. It is only from about 1800/1850 onwards that the differences between DE441 and DE431 become smaller than those between DE431 and DE406.

In other words: No trend towards improvement is discernible in the long-term ephemerides of the Sun, Moon, Mercury and Venus, and we do not know exactly how accurate they are.

Only for the outer planets a reduction in the differences is discernible even in the more distant past.

The following tables give an impression of the changes between DE431 and DE441:

*Moon, position (DE441) -- position (DE431) in TT*

| *Year* | *dL*    | *dB*    |
|--------|---------|---------|
| -2999  | -375\"  | -0.52\" |
| 1000   | -2.84\" | -0.38\" |
| 1500   | -0.35\" | -0.04\" |
| 2000   | 0.00\"  | 0.00\"  |
| 2500   | 0.50\"  | -0.01\" |

*Sun, position (DE441) -- position (DE431) in TT*

| *Year* | *dL*    |
|--------|---------|
| -2999  | -2.97\" |
| 1000   | -0.11\" |
| 1500   | -0.03\" |
| 2000   | 0.00\"  |
| 2500   | -0.03\" |

*Pluto, position (DE441) -- position (DE431) in TT*

| *Year* | *dL*    |
|--------|---------|
| -2999  | -3.17\" |
| -1000  | -8.64\" |
| 1000   | -5.47\" |
| 0      | -9.78\" |
| 1000   | -5.47\" |
| 1500   | -2.92\" |
| 2000   | -0.01\" |
| 2500   | 2.2\"   |

##  D. How to compare the Swiss Ephemeris with Ephemerides of the Astronomical Almanac (apparent positions) {#d.-how-to-compare-the-swiss-ephemeris-with-ephemerides-of-the-astronomical-almanac-apparent-positions}

*(Moved from section 2.1.2, 25-nov-26.)*

### Swiss Ephemeris and the Astronomical Almanac

The JPL ephemeris files contain barycentric equatorial cartesian positions relative to the equinox 2000/ICRS. These are converted to apparent geocentric ecliptical positions relative to the true equinox of date. SE does this using the algorithms and constants of the Astronomical Almanac as described in the "Explanatory Supplement to the Astronomical Almanac" (1992). We also implemented the IERS Conventions 2010 and more recent models of precession, nutation, and Delta T.

Using the Swiss Ephemeris, it is possible to reproduce the planetary and lunar tables given in the Astronomical Almanac to the last digit. However, you have to make sure that both the AA edition and the Swiss Ephemeris version you are using are recent, because the astronomical models of both have been updated several times over the last 20 years.

### Test 1: Astronomical Almanac online {#test-1-astronomical-almanac-online}

Unfortunately, AA's geocentric equatorial coordinates of the planets are currently (April 2026) not available online.

In AA 2016 the position of Mars for 25 Oct 2016, 0:00 TT, was given as:

    Mars 19 23 24.488 -24 07 29.03 1.2088279

Call swetest using the following parameters (all outputs below are from swetest 3.00.00 with the JPL file [de441.eph]{.file}, November 2026):

    swetest -b25.10.2016 -p4 -fTPADR -ejplde441.eph

    date (dmy) 25.10.2016 greg.   0:00:00 TT		version 3.00.00
    UT:  2457686.499207094     delta t: 68.507111 sec
    TT:  2457686.500000000
    Epsilon (t/m)     23°26' 5.1018   23°26'13.5306
    Nutation          -0° 0' 7.1942   -0° 0' 8.4288
    25.10.2016 Mars              19h23'24.4884  -24° 7'29.0250    1.208903220

There was a difference in the distance value R. The reason is that AA combines apparent RA and DE with true distance.

To arrive at the same distance value, call swetest as follows:

    swetest -b25.10.2016 -p4 -fTPR -ejplde441.eph -true

    25.10.2016 Mars               1.208827909

which is identical to AA, but has more digits.

With the compressed files (without -ejplde441.eph) the result is the same, except -24° 7'29.0251 instead of 29.0250.

### Test 2: Astronomical Almanac printed {#test-2-astronomical-almanac-printed}

You need to get a printed AA of a recent year or pages B68-B70 from AA 2016 in google books.

Page B68 gives an example how to calculate the apparent position of Venus for 17 April 2016 12:00 UT1, assuming Delta T as 68s.

On p. B69, the corresponding TT is given as JD 2457496.000787.

On p. B70, the result is given as RA = 0h55m53.8912s, DE = 4°23\'25.333\".

The Swiss Ephemeris provides the same result if called with the following parameters:

    swetest -bj2457496.000787 -p3 -fTPAD -ejplde441.eph

    date (dmy) 17.4.2016 greg.   12:01:07.997 TT		version 3.00.00
    UT:  2457495.999997064     delta t: 68.250541 sec
    TT:  2457496.000787000
    Epsilon (t/m)     23°26' 5.0046   23°26'13.7749
    Nutation          -0° 0' 3.8526   -0° 0' 8.7703
    17.04.2016 12:01:08 TT Venus              0h55'53.8911    4°23'25.3325

The compressed files give the same result. The AA 2016 values were computed with JPL ephemeris DE430; with DE441 the Swiss Ephemeris still agrees with the AA within 0.0001 seconds of time in RA and 0.001" in declination.

You may find that there is a difference of about 0.053 arcsec between JPL Horizons and Astronomical Almanac/Swiss Ephemeris. For more information on this, see Appendix C.

## E. How to compare the Swiss Ephemeris Lahiri Ayanamsha with *Indian Astronomical Ephemeris* (IAE) {#e.-how-to-compare-the-swiss-ephemeris-lahiri-ayanamsha-with-indian-astronomical-ephemeris-iae}

### Problems {-}

The ayanamsha values and explanations given in *Indian Astronomical Ephemeris* are confusing, and older issues are hard to get. In May 2020, Dieter Koch asked the publisher of IAE, the *Positional Astronomy Centre (PAC)* in Kolkata, for precise information. On 29 June 2020, L.M. Jyoti of PAC replied: the questions were not answered in detail, but he confirmed the correctness of the findings below. Two questions remain open:

1. Which precession model is used? IAE 1989, p. 525, says that Newcomb's precession was discontinued from 1985 on and replaced by IAU 1976 (Lieske). IAE 2019, p. 445, describes both the IAU 1976 model and the IAU 2000A model, without saying which one is used.

2. Which initial value is used? Originally, Lahiri ayanamsha was 23°15'00" on 21 March 1956, 0:00 ET. IAE 1989, p. 556, footnote: "According to new determination of the location of equinox this initial value has been revised to 23°15'00.658" and used in computing the mean ayanamsha with effect from 1985". But IAE 2019, p. 385, gives exactly 23°15'00" for this date. One cannot be mean and the other true, because nutation on that date was over 16".

### True ayanamshas in IAE {-}

IAE 2019, p. 427, gives true ayanamshas for 2019 and part of 2020, with a precision of 0.1". They can be reproduced very precisely if the initial value 23°15'00.658" is taken as true (not mean) ayanamsha, with precession IAU 1976 (Lieske) and nutation 1980 (Wahr):

    swetest -b1.1.2019 -ut0 -pb -sid1 -sidbit8192 -fTL -s3 -n130

The parameter -sidbit8192 makes the program use this ayanamsha's original precession model, IAU 1976. It is a test option only; see the warning at the end of this appendix.

![](./media/image34.png){width="2.325in" height="3.338888888888889in"}

    swetest -b1.1.2019 -ut0 -pb -sid1 -sidbit8192 -fTL -s3 -n11
    
    01.01.2019 24° 7' 5.9864
    04.01.2019 24° 7' 6.5976
    07.01.2019 24° 7' 7.3284
    10.01.2019 24° 7' 7.8480
    13.01.2019 24° 7' 8.1073
    16.01.2019 24° 7' 8.3970
    19.01.2019 24° 7' 9.0676
    22.01.2019 24° 7' 9.8815
    25.01.2019 24° 7'10.2273
    28.01.2019 24° 7'10.4251
    31.01.2019 24° 7'10.9122

The agreement is perfect; a few values outside this list differ by 0.1", apparently from a different rounding. In the table of IAE 2020, the rounded values often differ by 0.1"; the reason is unknown:

![](./media/image35.png){width="2.1944444444444446in" height="3.35625in"}

    swetest -b1.1.2020 -ut0 -pb -sid1 -sidbit8192 -fTL -s3 -n11
    
    01.01.2020 24° 7'54.8411
    04.01.2020 24° 7'55.0918
    07.01.2020 24° 7'55.5135
    10.01.2020 24° 7'56.2988
    13.01.2020 24° 7'57.0629
    16.01.2020 24° 7'57.3750
    19.01.2020 24° 7'57.6643
    22.01.2020 24° 7'58.3258
    25.01.2020 24° 7'59.0403
    28.01.2020 24° 7'59.4289
    31.01.2020 24° 7'59.5804

The table of IAE 1989, p. 512, is reproduced equally well, except for apparent typos (10 May 1989: 23°42'37.4128, IAE 23°42'37.0).

### Mean ayanamshas in IAE {-}

Mean ayanamshas are harder to reproduce, although they should differ from the true ones only by the nutation ("True Ayanamsa = Mean Ayanamsa + Nutation in Longitude", IAE). It is also not clear what epoch "1989.0" means. With precession IAU 1976 and "1989.0" = 1 Jan., 0:00 TT, IAE 1989, p. 512, compares as follows:

    swetest -b1.1.1950 -nonut -fPZ -p -sid1 -sidbit8192 |grep ayanamsa
    TT:  2433282.5   ayanamsa =   23°09'31.2618 (Lahiri) (IAE 1989: 23°09'30.79") diff = 0.47"

    swetest -b1.1.1989 -nonut -fPZ -p -sid1 -sidbit8192 |grep ayanamsa
    TT:  2447527.5   ayanamsa =   23°42'12.3796 (Lahiri) (IAE 1989: 23°42'12.34") diff = 0.04"

    swetest -b1.1.1990 -nonut -fPZ -p -sid1 -sidbit8192 |grep ayanamsa
    TT:  2447892.5   ayanamsa =   23°43'02.6338 (Lahiri) (IAE 1989: 23°43'02.62") diff = 0.01"

The 1950 value is identical to the one in *Indian Ephemeris and Nautical Almanac* (IENA) 1965, i.e. it was apparently taken over from a time before IAU 1976 existed, not computed anew.

IAE 2019, p. 429, with 1 Jan., 12:00 TT:

    swetest -b1.1.2000 -t12 -p -sid1 -fTL -nonut -sidbit8192
    TT: 2451545.0 ayanamsa = 23°51'25.5324 (Lahiri) (IAE 2019: 23°51'25.53") diff = 0.00"

    swetest -b1.1.2019 -t12 -p -sid1 -fTL -nonut -sidbit8192
    TT: 2458485.0 ayanamsa = 24° 7'21.1353 (Lahiri) (IAE 2019: 24°07'21.20") diff = 0.06"

    swetest -b1.1.2020 -t12 -p -sid1 -fTL -nonut -sidbit8192
    TT: 2458850.0 ayanamsa = 24° 8'11.3962 (Lahiri) (IAE 2019: 24°08'11.46") diff = 0.06"

No other precession model gives a better agreement.

### Mean ayanamshas in IENA {-}

IENA, the predecessor of IAE until 1978, still used the original ICRC definition (exactly 23°15' on 21 March 1956); its values must therefore be compared with Swiss Ephemeris ayanamsha No. 46 (`SE_SIDM_LAHIRI_ICRC`). The edition of 1973 explains the calculation as follows (it does not say whether the value of 1956 is true or mean ayanamsha, nor which nutation was subtracted):

![](./media/image36.png)

On p. 445, it gives the following mean ayanamshas:

![](./media/image37.jpeg)

The above formula with the Besselian epoch gives:

| Epoch  | JD               | Ayanamsha (degrees) | Ayanamsha      |
|--------|------------------|--------------------:|---------------:|
| 1950.0 | 2433282.42345905 | 23.1585533205       | 23°09'30.79195 |
| 1973.0 | 2441682.99403101 | 23.4797232708       | 23°28'47.00377 |
| 1974.0 | 2442048.23622979 | 23.4936879217       | 23°29'37.27652 |

The Swiss Ephemeris uses a rigorous calculation of Newcomb precession (Kinoshita 1975) instead of this formula:

    swetest -pb -fTL -bj2433282.42345905 -nonut -sid46 -sidbit8192 -s3 -n1
    31.12.1949 22:09:47 TT 23° 9'30.7205 (diff = 0.07")
    swetest -pb -fTL -bj2441682.99403101 -nonut -sid46 -sidbit8192 -s3 -n1
    31.12.1972 11:51:24 TT 23°28'46.9331 (diff = 0.07")
    swetest -pb -fTL -bj2442048.23622979 -nonut -sid46 -sidbit8192 -s3 -n1
    31.12.1973 17:40:10 TT 23°29'37.2059 (diff = 0.07")

The initial date of the formula, 1900 Jan 0.5 ET = 31 Dec. 1899, 12 ET, gives:

    swetest -pb -fTL -bj2415020.0 -nonut -sid1 -sidbit8192 -s3 -n1
    31.12.1899 12:00:00 TT 22°27'37.5471 (diff 0.1")

The constant difference of 0.07" might come from our initial mean value: we subtracted Woolard nutation (published 1953) from the true value 23°15', but IENA/IAE used it only from 1960 on. With true ayanamshas of IENA an error of about 0.1" remains, for unknown reasons.

### ICRC report and Rashtriya Panchang {-}

The *Report of the ICRC* gives the ayanamsha 23°15'0" for the 1^st^ of Caitra = 21 March 1956 (there are no page numbers):

![](./media/image38.png)

    swetest -b21.3.1956 -p -sid46 -sidbit8192
    TT: 2435553.500000000 ayanamsa = 23°15' 0.0000 (Lahiri ICRC)

For the 1st of Phalguna = 20 February 1959 it gives 23°17'16":

    swetest -b20.2.1959 -p -sid46 -sidbit8192
    TT: 2436619.500000000 ayanamsa = 23°17'15.9648 (Lahiri ICRC)

*Rashtriya Panchang* of 1961, with the same ayanamsha, gives 23°18'47" for the 1^st^ of Caitra = 22 March 1961:

![](./media/image39.png)

    swetest -b22.3.1961 -p -sid46 -sidbit8192
    TT: 2437380.500000000 ayanamsa = 23°18'47.3511 (Lahiri ICRC)

*Rashtriya Panchang* of 2019, 1^st^ of Caitra = 22 March 2019:

![](./media/image40.png)

    swetest -b22.3.2019 -p -sid1 -sidbit8192
    TT: 2458564.500000000 ayanamsa = 24° 7'16.2053 (Lahiri)

### Conclusion {-}

IENA and IAE explain their ayanamsha calculation incompletely, and their tables contain rounding errors and typos. Nevertheless the Swiss Ephemeris agrees with them to a second of arc or better:

-   Since 1985, IAE true ayanamshas are based on precession IAU 1976 and nutation 1980 (Wahr); the Swiss Ephemeris reproduces them accurately with ayanamsha No. 1 (`SE_SIDM_LAHIRI`), with unexplained exceptions (IAE 2020).

-   Before 1985, IENA/IAE used Newcomb precession and Woolard nutation; their true ayanamshas are reproduced within 0.1" with ayanamsha No. 46 (`SE_SIDM_LAHIRI_ICRC`).

**Important:** In your software, *you should **not** use the option -sidbit8192* or the `SE_SIDBIT`... flag that corresponds to it. It only serves to test IAE values of ayanamsha. *Nor should you aim at exact agreement with IAE values* (up to 2020 at least), because they are based on outdated precession and nutation models. The option has practically no effect on planetary positions, e.g. for the Sun in 3000 BCE:

    swetest -b21.3.-3000 -ut0 -p0 -sid1 -fTPL -s3 -n1 -nonut -sidbit8192
    date (dmy) 21.3.-3000 jul. 0:00:00 UT version 3.00.00
    UT: 625387.500000000 delta t: 73306.651185 sec
    TT: 625388.348456611 ayanamsa = 314°45'13.0882 (Lahiri)
    Epsilon (m) 24° 1'34.0133
    21.03.-3000 Sun 21°22'53.5432

    swetest -b21.3.-3000 -ut0 -p0 -sid1 -fTPL -s3 -n1 -nonut
    date (dmy) 21.3.-3000 jul. 0:00:00 UT version 3.00.00
    UT: 625387.500000000 delta t: 73306.651185 sec
    TT: 625388.348456611 ayanamsa = 314°44'39.6207 (Lahiri)
    Epsilon (m) 24° 1'15.3999
    21.03.-3000 Sun 21°22'53.6664

The position of the Sun is practically the same; only the ayanamsha differs, because one is relative to a tropical ephemeris based on precession IAU 1976, the other relative to one based on the modern precession Vondrák 2011 (which is the desirable one). For more on this, see Appendix G, "Ayanamshas with different precession rates".
