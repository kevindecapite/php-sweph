::: {.cover}
[Swiss Ephemeris]{.cover-title}

Revision 17-dec-2026 10:52

**Release 3.02.00**

![](swisseph3/media/image1.png)

**Computer ephemeris for developers of astrological software**

Developed by Dieter Koch and Alois Treindl

© 1997 - 2026 by Astrodienst AG, Dammstr. 27, CH-8702 Zollikon / Zürich, Switzerland

Email of developers: via mailing list <https://groups.io/g/swisseph/>
:::

Contents


# 1 Introduction

The Swiss Ephemeris (abbreviated SE, SwissEph) is a high-precision astronomical calculation library and software toolset primarily intended for developers of astrological software. Developed by Astrodienst AG in Zurich and maintained since 1997, it is widely regarded as the industry standard for astrological software worldwide.

It includes

-   ephemerides for the Sun, the Moon, the planets over a time span of 30000 years, tropical and sidereal

-   ascendant, midheaven, many astrological house systems

-   almost 900000 asteroids,

-   planetary moons,

-   nodes and apsides of the Moon and the planets

-   historically relevant fixed stars

-   some "hypothetical" objects,

-   solar eclipses, lunar eclipses, occultations of planets or stars by the Moon,

-   rising, culminating, and setting times, heliacal phenomena

The precision of the Swiss Ephemeris is as good as the Astronomical Almanac, which follows current standards of ephemeris calculation.

The Swiss Ephemeris package is distributed with its full source code in C, a collection of ephemeris files, a few sample programs and the Swiss Ephemeris graphical label. The C source code is portable across different platforms and hardware architectures.

## 1.1 Licensing

The Swiss Ephemeris is not a product for end users. It is a toolset for programmers to build into their astrological software.

The Swiss Ephemeris is made available by its authors under a dual licensing system. The software developer, who uses any part of Swiss Ephemeris in his or her software, must choose between one of the two license models, which are:

a\) GNU Affero General Public License (AGPL)

b\) Swiss Ephemeris Professional License.

The choice must be made before the software developer distributes software containing parts of the Swiss Ephemeris to others, and before any public service using the developed software is activated.

If the developer chooses the AGPL software license, he or she must fulfill the conditions of that license, which includes the obligation to place his or her whole software project under the AGPL or a compatible license. See <https://www.gnu.org/licenses/agpl-3.0.html>.

If the developer chooses the Swiss Ephemeris Professional license, he or she must follow the instructions as found in <https://www.astro.com/swisseph/>, purchase the Swiss Ephemeris Professional Edition from Astrodienst and sign the corresponding license contract.

The Swiss Ephemeris Professional Edition is a license only, based on a signed contract, which you email to order@astro.com. The software and data are downloaded from the public GitHub repository.

**Professional license**: The price of a six-year license is Swiss Francs (CHF) 700 (<https://www.astro.com/swisseph/swephprice_e.htm>).


# 2 Description of the ephemerides

*This chapter describes the data behind the Swiss Ephemeris: the planetary and lunar ephemeris, a compression of JPL DE441, and its precision; the lunar and planetary nodes and apsides; the asteroids; the centres of body and the planetary moons; comets and interstellar objects; fixed stars; hypothetical bodies; and the sidereal zodiac with its ayanamshas.*

## 2.1 Planetary and lunar ephemerides

### 2.1.1 Two ephemerides

The Swiss Ephemeris package enables planetary and lunar computations from any of the following two astronomical ephemerides:

1\. The compressed ephemeris based on the JPL Ephemeris DE441 (124 MB)

2\. The original JPL Ephemeris DE441 (2.8 GB)

#### The Swiss Ephemeris (compression of JPL DE441) {-}

The core of the Swiss Ephemeris is a compression of the JPL-Ephemeris DE441, which covers roughly the time range 13000 BCE to 17000 CE. Using a sophisticated mechanism, we succeeded in reducing JPL\'s 2.8 GB storage to about 124 MB. On average, the compressed ephemeris deviates from DE441 by only 0.04 to 0.21 milliarcseconds (mas); even the largest deviations are only 0.3 to 1.2 mas for the Sun and the planets and 1.7 mas for the Moon.

This compressed ephemeris is the default ephemeris provided by the Swiss Ephemeris.

The compressed ephemeris is stored in 51 files of 600 years each: [seplmXX.se3]{.file} before and [sepl_XX.se3]{.file} after the beginning of the common era, where XX is the starting year divided by 100. Unlike SE2, which has separate files for the Moon ([semo]{.file}) and the main asteroids ([seas]{.file}), an SE3 file contains all bodies of its time range: the Sun, the Moon, Mercury to Pluto and the Earth-Moon barycenter, and, where their ephemerides exist, Ceres, Pallas, Juno, Vesta, Chiron and Pholus (time ranges in the section "Chaotic orbits and time limits"). A file therefore contains 11 to 17 bodies; all 17 are only in the files from [sepl_06.se3]{.file} to [sepl_42.se3]{.file} (600 CE - 4799 CE). The data of [sepl_12.se3]{.file} and [sepl_18.se3]{.file} (1200 CE to 2400 CE) are also built into the library; see the chapter on programming.

| File | Time range | File | Time range |
|-------------|------------------------------|-------------|------------------------------|
| [seplm132.se3]{.file} | 10 Aug 13000 BCE - 12602 BCE | [seplm126.se3]{.file} | 12601 BCE - 12002 BCE |
| [seplm120.se3]{.file} | 12001 BCE - 11402 BCE | [seplm114.se3]{.file} | 11401 BCE - 10802 BCE |
| [seplm108.se3]{.file} | 10801 BCE - 10202 BCE | [seplm102.se3]{.file} | 10201 BCE - 9602 BCE |
| [seplm96.se3]{.file} | 9601 BCE - 9002 BCE | [seplm90.se3]{.file} | 9001 BCE - 8402 BCE |
| [seplm84.se3]{.file} | 8401 BCE - 7802 BCE | [seplm78.se3]{.file} | 7801 BCE - 7202 BCE |
| [seplm72.se3]{.file} | 7201 BCE - 6602 BCE | [seplm66.se3]{.file} | 6601 BCE - 6002 BCE |
| [seplm60.se3]{.file} | 6001 BCE - 5402 BCE | [seplm54.se3]{.file} | 5401 BCE - 4802 BCE |
| [seplm48.se3]{.file} | 4801 BCE - 4202 BCE | [seplm42.se3]{.file} | 4201 BCE - 3602 BCE |
| [seplm36.se3]{.file} | 3601 BCE - 3002 BCE | [seplm30.se3]{.file} | 3001 BCE - 2402 BCE |
| [seplm24.se3]{.file} | 2401 BCE - 1802 BCE | [seplm18.se3]{.file} | 1801 BCE - 1202 BCE |
| [seplm12.se3]{.file} | 1201 BCE - 602 BCE | [seplm06.se3]{.file} | 601 BCE - 2 BCE |
| [sepl_00.se3]{.file} | 1 BCE - 599 CE | [sepl_06.se3]{.file} | 600 CE - 1199 CE |
| [sepl_12.se3]{.file} | 1200 CE - 1799 CE | [sepl_18.se3]{.file} | 1800 CE - 2399 CE |
| [sepl_24.se3]{.file} | 2400 CE - 2999 CE | [sepl_30.se3]{.file} | 3000 CE - 3599 CE |
| [sepl_36.se3]{.file} | 3600 CE - 4199 CE | [sepl_42.se3]{.file} | 4200 CE - 4799 CE |
| [sepl_48.se3]{.file} | 4800 CE - 5399 CE | [sepl_54.se3]{.file} | 5400 CE - 5999 CE |
| [sepl_60.se3]{.file} | 6000 CE - 6599 CE | [sepl_66.se3]{.file} | 6600 CE - 7199 CE |
| [sepl_72.se3]{.file} | 7200 CE - 7799 CE | [sepl_78.se3]{.file} | 7800 CE - 8399 CE |
| [sepl_84.se3]{.file} | 8400 CE - 8999 CE | [sepl_90.se3]{.file} | 9000 CE - 9599 CE |
| [sepl_96.se3]{.file} | 9600 CE - 10199 CE | [sepl_102.se3]{.file} | 10200 CE - 10799 CE |
| [sepl_108.se3]{.file} | 10800 CE - 11399 CE | [sepl_114.se3]{.file} | 11400 CE - 11999 CE |
| [sepl_120.se3]{.file} | 12000 CE - 12599 CE | [sepl_126.se3]{.file} | 12600 CE - 13199 CE |
| [sepl_132.se3]{.file} | 13200 CE - 13799 CE | [sepl_138.se3]{.file} | 13800 CE - 14399 CE |
| [sepl_144.se3]{.file} | 14400 CE - 14999 CE | [sepl_150.se3]{.file} | 15000 CE - 15599 CE |
| [sepl_156.se3]{.file} | 15600 CE - 16199 CE | [sepl_162.se3]{.file} | 16200 CE - 16799 CE |
| [sepl_168.se3]{.file} | 16800 CE - 16 Feb 16997 CE |  |  |

#### The original JPL Ephemeris DE441 {-}

The Swiss Ephemeris also understands JPL's original precision state-of-the-art ephemeris DE441 ("DE" standing for "Development Ephemeris"). If you prefer to use DE441 directly, you have to download the 2.8 GB JPL ephemeris file on your computer.

Note that for most applications *it makes little sense to get the full JPL file*: the compressed ephemeris is very precise (see "Precision of the compressed ephemeris" below) and needs less than 5 % of its storage.

The time range of the JPL ephemeris DE441 is:

Start date 9 Dec 13002 BCE (-13001) Jul. = JD -3027215.5

End date 11 Jan 17000 CE Greg. = JD 7930192.5

Several older versions of the JPL Ephemeris are still available. The version is indicated by the DE-number. A higher number indicates a more recent version. The Swiss Ephemeris can handle any JPL file from DE200 upwards.

#precision-of-the-compressed-ephemeris 2.1.2 Precision of the compressed ephemeris {#precision-of-the-compressed-ephemeris}

We compared the compressed files with the JPL file [de441.eph]{.file} at 8.3 million dates for each body (every 1.3171 days over the whole time range), both computed with [swe_calc()]{.fn}. Deviation in mas (1 mas = 0.001\"):

| **Body** | **geocentric apparent, largest** | **geocentric apparent, average** | **barycentric geometric, largest** | **barycentric geometric, average** |
|----------|----------------------------------|----------------------------------|------------------------------------|------------------------------------|
| Sun      | 0.32                             | 0.05                             | (\*)                               | (\*)                               |
| Moon     | 1.71                             | 0.20                             | 0.19                               | 0.04                               |
| Mercury  | 0.40                             | 0.05                             | 0.69                               | 0.11                               |
| Venus    | 1.12                             | 0.06                             | 0.30                               | 0.06                               |
| Mars     | 0.53                             | 0.04                             | 0.15                               | 0.02                               |
| Jupiter  | 0.83                             | 0.14                             | 0.71                               | 0.14                               |
| Saturn   | 1.12                             | 0.17                             | 1.17                               | 0.17                               |
| Uranus   | 1.07                             | 0.20                             | 1.13                               | 0.20                               |
| Neptune  | 0.96                             | 0.19                             | 0.94                               | 0.19                               |
| Pluto    | 1.16                             | 0.21                             | 1.20                               | 0.21                               |
| Earth    |                                  |                                  | 0.19                               | 0.04                               |

(\*) The Sun is too close to the barycentre for an angle to be meaningful; its barycentric position deviates by at most 0.17 km.

The deviations do not grow toward the ends of the time range, and they are much smaller than the uncertainty of DE441 itself.

### 2.1.3 The Swiss Ephemeris Compared with the Astronomical Almanac and JPL Horizons

The Swiss Ephemeris reproduces the Astronomical Almanac to the last digit and JPL Horizons to about 1 mas (with the JPL file). Apparent positions differ from Horizons by about 53 mas because Horizons uses older precession and nutation models. Details and test instructions, and a note on the accuracy of the JPL ephemerides themselves: Appendices C and D.

### 2.1.4 How a position is computed

After reading the barycentric positions from the ephemeris files, the Swiss Ephemeris applies the following steps (details in Appendix J):

1.  Light-time: the planet is computed for the moment when the light we see left it.
2.  Conversion from the barycentre of the solar system to the centre of the Earth.
3.  Deflection of light by the gravity of the Sun.
4.  Annual aberration of light, caused by the motion of the observer.
5.  Frame bias, from the ICRS to the mean equator and equinox of J2000.
6.  Precession: Vondrák et al. (2011) between the years 0 and 4000, with a smooth transition to Owen (1990) outside this period.
7.  Nutation, which gives the true equinox of date.
8.  Transformation from equatorial to ecliptic coordinates.

The same transformations are applied to the speeds of the planets. The compression of the ephemeris files is also described in Appendix J.

The JPL ephemerides are defined in TDB; the Swiss Ephemeris evaluates them with TT (TDB - TT is below 2 ms). This causes differences from JPL Horizons of less than 1 mas for the Moon and less than 0.1 mas for the planets (measured: 0.73 and 0.09 mas).

## 2.2 Lunar and Planetary Nodes and Apsides

The Swiss Ephemeris computes the following lunar points as bodies of [swe_calc()]{.fn}, and the nodes and apsides of the planets with [swe_nod_aps()]{.fn}. Their definitions, history and precision are described in Appendix H.

| Point                          | Astrological names               | Body / flag                  |
|--------------------------------|----------------------------------|------------------------------|
| mean lunar node                | mean node                        | `SE_MEAN_NODE` (10)            |
| true lunar node (osculating)   | true node                        | `SE_TRUE_NODE` (11)            |
| mean lunar apogee              | Lilith, Black Moon               | `SE_MEAN_APOG` (12)            |
| osculating lunar apogee        | True Lilith, True Dark Moon      | `SE_OSCU_APOG` (13)            |
| interpolated lunar apogee      | Lilith (natural apogee)           | `SE_INTP_APOG` (21)            |
| interpolated lunar perigee     | Priapus                          | `SE_INTP_PERG` (22)            |
| planetary nodes and apsides    |                                  | [swe_nod_aps()]{.fn} with `SE_NODBIT_MEAN` (1), `SE_NODBIT_OSCU` (2), `SE_NODBIT_OSCU_BAR` (4), `SE_NODBIT_FOPOINT` (256: focal point instead of aphelion) |

For the planets, the Swiss Ephemeris offers mean and osculating nodes and apsides (Appendix H).
The best choice of method will probably be:

-   For Mercury -- Neptune: mean nodes and apsides.

-   For asteroids that belong to the inner asteroid belt: osculating nodes/apsides from a heliocentric ellipse.

-   For Pluto and transjovian asteroids: osculating nodes/apsides from a barycentric ellipse.

## 2.3 Asteroids

### 2.3.1 Which asteroids are available

The four main asteroids Ceres, Pallas, Juno and Vesta, as well as 2060 Chiron and 5145 Pholus, are contained in the planetary ephemeris files sepl\*.se3, together with the Sun, the Moon and the planets.

All other numbered asteroids have files of their own. Their names contain the asteroid number:

    se00433.se1    asteroid 433 (Eros), long file
    se00433s.se1   asteroid 433, short file
    s123456.se1    asteroid 123456, long file
    s123456s.se1   asteroid 123456, short file

The files are stored in subdirectories by thousands: ast0/ contains the asteroids 1 to 999, ast123/ the asteroids 123000 to 123999, and so on.

-   **Short files** cover the years 1500 to 2100. Every numbered asteroid has a short file.

-   **Long files** cover the years 3000 BCE to 3000 CE. They exist for the named asteroids, because these are the ones astrologers use most, and for some other bodies of special interest.

In November 2026, 895910 asteroids were numbered. There were 895906 short files, one for every numbered asteroid except Ceres, Pallas, Juno and Vesta, which are in the planetary files, and 25802 long files. Every few months about 20000 asteroids receive new numbers; we then compute their files and add them to the distribution.

A few objects without an official number have files with pseudo-numbers from 99999000 upwards, for example comets (1P/Halley as 99999044), interstellar objects (1I/’Oumuamua as 99999045) and some distant bodies not yet numbered. Two of these files describe only a short period of a very close approach to the Earth, computed with a step of 10 minutes:

-   99999942: asteroid 99942 Apophis during the year 2029 (close approach to the Earth on 13 April 2029),

-   99999943: asteroid 367943 Duende during the year 2013 (close approach on 15 February 2013).

All pseudo-numbered files are computed from data of JPL Horizons.

### 2.3.2 Discovery, numbers and names

A newly discovered asteroid first receives a provisional designation, such as 2026 AP15. When its orbit is sufficiently well known, the Minor Planet Center (MPC) gives it a number. Only then can it be named. The discoverer may propose a name within ten years after numbering; after that, the WGSBN may assign a name itself. The WGSBN (Working Group Small Body Nomenclature of the International Astronomical Union) votes on the proposals. A name becomes official when it is published in the WGSBN Bulletin, together with a short citation explaining it. Names have at most 16 characters, are written in the Latin script and keep their diacritical marks, e.g. 9605 A Coruña. Names of a commercial nature are not permitted, and political or military persons or events only 100 years after the death or the event.

Most numbered asteroids have no name. Of the 895910 asteroids in our name list of 29 November 2026, 26454 had a name; the others have their provisional designation as their name. Two unnamed asteroids discovered before 1925, when the present system of provisional designations was introduced, have designations beginning with A: 20958 (A900 MA) and 23400 (A913 CF).

New names are published regularly; for example, the WGSBN Bulletin of 30 November 2026 named 26 asteroids. An asteroid file contains the name the asteroid had when the file was computed. For a later name, the Swiss Ephemeris looks in the file [seasnam.txt]{.file}, which lists the number and name or designation of every numbered asteroid. The distribution contains a recent version; users can update it themselves from the MPC list of names (see the programmer's documentation).

*Sources: WGSBN, Minor Planet Naming Guidelines, version 1.1 (22 February 2025), <https://www.wgsbn-iau.org/documentation/NamesAndCitations.pdf>; WGSBN, <https://www.wgsbn-iau.org/>.*

### 2.3.3 Where the orbits come from

An ephemeris can only be as good as the orbit it starts from. An orbit is determined from all observations of an asteroid, which usually cover only the last few decades.

-   **Most asteroids:** we use the orbital elements of the asteroid database astorb.dat of Lowell Observatory (Flagstaff, Arizona), which is updated daily.

-   **The 362 largest asteroids and Kuiper Belt objects:** for these we do not compute the orbits ourselves but take the positions directly from JPL’s ephemeris SB441-N373. JPL computed this ephemeris together with its planetary ephemeris DE441, including the mutual attraction of these 373 bodies. Exceptions are 28978 Ixion and 307261 Mani, which agree better with JPL Horizons when computed with our own method.

-   **Asteroids with a short observation arc:** when the observations of an asteroid cover less than one orbital period, orbit solutions that fit the same observations can still differ, and the differences grow over the centuries. For these asteroids (mostly centaurs and trans-Neptunian objects) we use, since December 2026, the orbital elements of JPL’s Small-Body Database, i.e. the orbit that Horizons uses, with full precision. Example: 7066 Nessus was observed only from 1993 to 2009, 16 years of its 121-year orbit. Computed from the elements of astorb.dat, its positions differed from Horizons by up to 1312 arcseconds between 1600 and 2100; computed from the elements of JPL, by less than 0.01 arcsecond. Of the 50 named asteroids computed this way, 49 agree with Horizons within 0.05 arcsecond between 1600 and 2100 (as seen from the Sun), and 8405 Asbolus, which passed Saturn at 0.43 AU in 1702, within 0.5 arcsecond.

-   **Near-Earth asteroids and other special cases:** for about 2700 asteroids our files are made from positions computed by JPL Horizons. These are:

    -   2293 asteroids that cross the orbit of the Earth (94 named, 2199 unnamed);

    -   239 asteroids that do not cross the Earth’s orbit but come closer than 0.05 AU (7.5 million km) to Mercury, Venus or Mars between 1900 and 2100;

    -   about 160 further asteroids for which files computed with our own program showed the largest differences from Horizons.

    For the first two groups too, files computed with our own program differed more or less consistently from Horizons, so we use Horizons’ positions instead. Because Horizons provides asteroid positions only from 1600 on, these files cover the years 1600 to 2100 (Apophis to 2200). They are short files, even for named asteroids such as 1566 Icarus or 3200 Phaethon.

    Very close encounters are a particular difficulty for a numerical integration: our program cannot follow an asteroid precisely through them, e.g. 217628 Lugh with its close approach to the Earth in October 2026, 99942 Apophis in April 2029, or 1862 Apollo before 1870 CE, when it passed Venus at less than twice the distance of the Moon.

When an asteroid has been observed again, its orbit improves. We recompute an asteroid when its observation period has grown by more than 5 percent since its file was made, and also when it has received a name, because it then needs a long file.

### 2.3.4 How the positions are computed

Our program numint3 computes the motion of each asteroid by numerical integration. It goes back to the numerical integrator of the solar system in Stephen L. Moshier’s program DE118i, which Dieter Koch adapted for the Swiss Ephemeris from 1996 on.

The program starts from the orbit at the date for which the elements are given and integrates step by step backward to 3000 BCE (1500 for short files) and forward to 3000 CE (2100). It takes into account:

-   the attraction of the Sun, the planets, the Moon and Pluto, with their positions from JPL’s planetary ephemeris DE441;

-   the attraction of the 16 most massive asteroids (Ceres, Pallas, Vesta, Juno, Hygiea, Davida, Interamnia, Europa, Sylvia, Eunomia, Psyche, Camilla, Thisbe, Iris, Euphrosyne, Cybele), with their positions and masses from JPL;

-   the effects of general relativity.

The step size depends on how close the asteroid comes to the Sun: from 8 days for distant bodies down to 3 hours for those that come closest. The results are then compressed into the files, using the same method as for the planets.

**Why 16 asteroids?** JPL Horizons, the reference that most people use to check asteroid positions, works with exactly these 16 asteroids. Our positions are therefore computed in the same way as those of Horizons and can be checked against them. In tests we also computed asteroids with all 343 main-belt asteroids of JPL’s planetary ephemeris. Over 1500 to 2100 this moved the positions of typical asteroids by about 2 arcseconds (as seen from the Sun).

**Distant bodies.** For Kuiper Belt objects, the other large Kuiper Belt objects (such as Eris, Haumea or Makemake) matter more than the main-belt asteroids. Between 3000 BCE and 3000 CE they change the positions by up to 10 arcseconds. Between 1920 and 2050 their effect is below 0.02 arcsecond. Horizons does not include them either. We may add them later for distant bodies, together with further large Kuiper Belt objects whose orbits become well established.

Files made before November 2026 were computed with only Ceres, Pallas and Vesta as perturbing asteroids. They are replaced as the asteroids are recomputed.

### 2.3.5 How accurate the positions are

We compared our files with JPL Horizons for 100 randomly chosen asteroids (numbers 100000 to 119999). The table shows, for each period, the largest difference of each asteroid, as seen from the Sun (heliocentric), in arcseconds:

| period    | half of the asteroids below | 90 % of the asteroids below | largest difference |
|-----------|-----------------------------|-----------------------------|--------------------|
| 1920-2050 | 0.25                        | 0.66                        | 1.7                |
| 1900-2100 | 0.31                        | 0.78                        | 2.0                |
| 1700-1900 | 0.73                        | 1.96                        | 8.9                |
| 1600-1700 | 0.98                        | 2.59                        | 8.7                |

Seen from the Earth (geocentric), the same asteroids give the following differences, in arcseconds. They are larger because most asteroids are closer to the Earth than to the Sun for part of the time, and the same distance in space then appears as a larger angle:

| period    | half of the asteroids below | 90 % of the asteroids below | largest difference |
|-----------|-----------------------------|-----------------------------|--------------------|
| 1920-2050 | 0.46                        | 1.16                        | 4.0                |
| 1900-2100 | 0.56                        | 1.42                        | 5.4                |
| 1700-1900 | 1.28                        | 3.55                        | 26.0               |
| 1600-1700 | 1.78                        | 4.91                        | 23.5               |

For the older files made with only three perturbing asteroids, the values were about four to six times larger, for example 1.08 instead of 0.25 arcsecond (heliocentric) and 1.85 instead of 0.46 arcsecond (geocentric) for half of the asteroids between 1920 and 2050, and 5.68 instead of 0.98 arcsecond (heliocentric) between 1600 and 1700.

What remains is most likely the difference between the orbit determinations of Lowell Observatory, which we use, and of JPL, which Horizons uses. Both fit the same observations, but in slightly different ways. Near the time of the observations they agree very well; the further we go into the past, the more their predictions diverge.

Horizons provides asteroid positions only from 1600 on. For earlier times nobody can check the positions against observations. Every orbit also has an uncertainty of its own, which grows into the past. For Chiron, for example, JPL gives an uncertainty (3 sigma) of 0.015 arcsecond for today and of 3.7 arcseconds for the year 1700.

### 2.3.6 Chaotic orbits and time limits

Some asteroids come so close to a planet that their further path depends very sensitively on tiny details of their orbit. Before such an encounter (or after it, for the future), their positions cannot be computed reliably any more.

Our program detects this. For asteroids that cross the orbit of a planet, it computes the orbit a second time with very slightly changed elements. Where the two computations differ by more than 5 degrees, the file ends. Example: 8709 Kadlu passes Mars at 0.018 AU (2.7 million km) in the year 1006. With its present orbit, its positions can be computed reliably back to about 340 CE.

The time ranges of the asteroid ephemerides are:

| Asteroids                     | Time range           |
|-------------------------------|----------------------|
| Ceres, Pallas, Juno, Vesta    | 7800 BCE - 8400 CE   |
| Chiron                        | 675 CE - 4650 CE     |
| Pholus                        | 2959 BCE - 7309 CE   |
| other orbit crossers          | 1600 CE - 2100 CE    |
| other named asteroids         | 3000 BCE - 3000 CE   |
| unnamed asteroids             | 1500 CE - 2100 CE    |

### 2.3.7 Ceres, Pallas, Juno, Vesta

Ceres, Pallas, Juno and Vesta are among the 16 asteroids that JPL computed together with its planetary ephemeris DE441 (ephemeris SB441-N16). Since November 2026 their positions in the planetary files sepl\*.se3 are taken directly from this JPL ephemeris and compressed in the same way as the planets. The compressed positions agree with JPL’s to 0.016 arcsecond or better as seen from the Sun, and to 0.03 arcsecond or better as seen from the Earth.

Their positions are available from 2 January 7801 BCE (astronomical year -7800) to 1 January 8400 CE.

Before November 2026 these four asteroids were computed with our own program and only three perturbing asteroids. Between 1600 and 2100 the new positions differ from the old ones by up to 6 arcseconds as seen from the Sun and up to 11 arcseconds as seen from the Earth (both for Vesta); between 1920 and 2050 by up to 1.2 arcseconds as seen from the Sun.

### 2.3.8 Chiron

Positions of Chiron can be computed for the time between 675 CE and 4650 CE. Close encounters with Saturn in 720 CE and 4606 CE make its orbit chaotic before and after this period.

Chiron and Pholus are contained in the planetary files sepl\*.se3. In November 2026 both were recomputed with our program numint3, with the 16 perturbing asteroids described above. Between 1600 and 2100 their positions changed by at most 0.06 arcsecond.

Do not rely on earlier Chiron ephemerides supplying a Chiron for Caesar’s, Jesus’ or Buddha’s birth chart. They are meaningless.

### 2.3.9 Pholus

Pholus is a minor planet with an orbit similar to Chiron’s. It was discovered in 1992. Because of close encounters with Saturn, its orbit becomes chaotic before 2959 BCE and after 7309 CE.

### 2.3.10 Asteroid 99942 Apophis

99942 Apophis is a near-Earth asteroid which will pass the Earth very closely on 13 April 2029. Its ephemeris is made from JPL Horizons data. For the year 2029 there is the additional file 99999942 with a step of 10 minutes (see above).

After the close approach of 2029 its orbit becomes uncertain. With versions of Horizons before November 2026, the ephemeris of Apophis after 2029 depended considerably on the start date and step width one used; as pointed out by Jon Giorgini in a mail to Dieter Koch of 1 April 2020, this variation was smaller than the uncertainty of the orbit. An update of Horizons in November 2026 avoids this problem. We will update the ephemeris of Apophis after the close approach of 2029.

More information on Apophis: <https://www.astro.com/astrowiki/en/Apophis_(asteroid_99942)> (retrieved 28 October 2026)

## 2.4 Planetary Centers of Body (COB) and Planetary Moons

Although nobody ever finds it worth mentioning and hardly anybody is aware of it, all hitherto ephemerides and astrology softwares provide only the **barycenter** of the Jupiter system, i.e. the center of mass of Jupiter together with all his moons, not the center of Jupiter's body or the real planet. And the same holds for all the other planets that have moons, except the earth. We call the center of the real planets the **centers of body (COB)**.

The difference between the barycenters and the COBs are small. The maximum geocentric angular distances are as follows:

| Planet  | largest distance         | at JD     |
|---------|--------------------------|-----------|
| Mars    | 0.2 m (irrelevant to us) |           |
| Jupiter | 0.075 arcsec             | 2468233.5 |
| Saturn  | 0.053 arcsec             | 2463601.5 |
| Uranus  | 0.0032 arcsec            | 2446650.5 |
| Neptune | 0.0036 arcsec            | 2449131.5 |
| Pluto   | 0.088 arcsec             | 2437372.5 |

(from one-day-step calculations over 150 years)

Swiss Ephemeris versions 2.10 and higher can provide positions of the **centers of body of the planets** as well as some **planetary moons**, thanks to a joint effort by Walter Pullen and Dieter Koch.

The ephemerides were downloaded from JPL Horizons and then compressed using the Astrodienst software *chopt*, the same software that is also used to generate asteroid ephemeris files.

Currently, not all planetary moons are available to Swiss Ephemeris users.

*Software developers who want to implement COB have to know that the performance of this calculation is not as good as with the barycenters. The files cover the years 1800 to 2199, except Phobos (1900 - 2047), Deimos and Mimas (1800 - 2099), Proteus (1900 - 2099) and the Pluto system (1801 - 2198).*

## 2.5 Comets and Interstellar Objects

The Swiss Ephemeris provides ephemerides of a few selected comets under the following pseudo-MPC numbers:

| Number   | Name in the file | Object |
|----------|------------------|--------|
| 99999032 | Churyumov-Ger | Comet 67P/Churyumov-Gerasimenko |
| 99999043 | Neowise | Comet C/2020 F3 (NEOWISE) |
| 99999044 | Halley | Comet 1P/Halley |
| 99999046 | Hale-Bopp | Comet Hale-Bopp (C/1995 O1) |
| 99999047 | West | Comet West (C/1975 V1-A) |
| 99999045 | Oumuamua | 1I/'Oumuamua (A/2017 U1) |

The ephemerides of these objects were downloaded from JPL Horizons and compressed in the format of Swiss Ephemeris data files.

## 2.6 Fixed stars and Galactic Center

A database of about 1100 fixed stars and other objects (e.g. the Galactic Center, galaxies) is included in the Swiss Ephemeris, with 1358 entries, as some stars appear under several names. The precision is about 0.001".

This database was originally based on the star catalogue of Steve Moshier. It was improved in 1999 by Valentin Abramov, Tartu, Estonia. He reordered the stars by constellation, added some stars, many names and alternative spellings of names.

In Jan. 2018 (version 2.07), the fixed stars file [sefstars.txt]{.file} was last updated with data from the SIMBAD database.

Since release 3.02.00 the data of [sefstars.txt]{.file} and of [seorbel.txt]{.file} (the "hypothetical" bodies, see below) are built into the library, so that fixed stars and these bodies work without data files. The two files are in the folder ephe/optional of the distribution; a copy in the ephemeris path is needed only to change the data or to add your own stars and bodies, and it has priority over the built-in data.

## 2.7 "Hypothetical" bodies

We include some astrological factors in SE that have no astronomical basis, i.e. they have never been observed physically. As the Swiss Ephemeris is used by astrology softwares, we decided to drop our scientific view in this area and also support who use these 'hypothetical' objects. Neither of our scientific sources, JPL or Steve Moshier, have anything to do with this part of the Swiss Ephemeris.

| Body                                | Body number         | Origin                                                              |
|-------------------------------------|---------------------|---------------------------------------------------------------------|
| Cupido, Hades, Zeus, Kronos, Apollon, Admetos, Vulkanus, Poseidon (Uranian planets) | 40-47 (`SE_CUPIDO` ... `SE_POSEIDON`) | German astrologers Witte and Sieggrün (Hamburg school) |
| Transpluto (Isis)                   | 48 (`SE_ISIS`)        | French astronomer M.E. Sevin, 1946                                  |
| Nibiru                              | 49 (`SE_NIBIRU`)      | Zecharia Sitchin; orbital elements by Christian Woeltge             |
| Harrington                          | 50 (`SE_HARRINGTON`)  | Harrington, The Astronomical Journal 96(4), 1988                    |
| Neptune according to Leverrier, Adams | 51, 52 (`SE_NEPTUNE_LEVERRIER`, `SE_NEPTUNE_ADAMS`) | predictions before the discovery of Neptune |
| Pluto according to Lowell, Pickering | 53, 54 (`SE_PLUTO_LOWELL`, `SE_PLUTO_PICKERING`) | predictions before the discovery of Pluto |
| Vulcan                              | 55 (`SE_VULCAN`)      | orbital elements by L.H. Weston                                     |
| Selena / White Moon                 | 56 (`SE_WHITE_MOON`)  | Russian astrologer Pavel Globa, 1980s                               |
| Proserpina                          | 57 (`SE_PROSERPINA`)  | data from Valentin Abramov (file [seorbel.txt]{.file})                       |
| Dr. Waldemath's Black Moon          | 58 (`SE_WALDEMATH`)   | Dr. Waldemath, Monthly Weather Review 1/1898                        |

None of these bodies has ever been observed. Their background, orbital elements and the critique of their models are described in Appendix I.

## 2.8 Sidereal Ephemerides for Astrology

### 2.8.1 The problem of defining the zodiac

Western astrology mostly uses the *tropical* zodiac, in which 0° Aries is fixed at the vernal point. The vernal point is the point where the Sun is located at the spring equinox. By contrast, *sidereal* astrology uses a *sidereal* zodiac whose initial point is defined relative to the fixed stars. Sidereal astrology has a western as well as an eastern tradition.

Since the vernal point performs a slow movement relative to the fixed stars, i.e. the so-called precession of the equinox (1° in 71.6 years), the tropical and the sidereal zodiacs slowly drift apart. About 1500 - 2000 years ago, both zodiacs almost perfectly agreed with each other. However, in our time, the difference between them amounts to more than 20° and continues increasing.

Nowadays, sidereal ephemerides are derived from tropical ephemerides by subtracting some difference value called *ayanamsha*. The Sanskrit term *ayanāṃśaḥ* is composed of the words *ayanam*, \"course (of the Sun), half-year\" and *aṃśaḥ*, \"part\", thus literally means \"part of the course\". It refers to the distance of a solstice from the initial point of the cardinal zodiac sign that is associated with it. This distance equals the distance of the vernal point from the sidereal Aries point. (The correct pronunciation of *ayanāṃśaḥ* is with "sh", although many write and pronounce it with an "s".)

Thus, sidereal planetary positions are usually computed from tropical positions using the equation:

sidereal_position = tropical_position -- ayanamsha(t)

where *ayanamsha* is the difference between the two zodiacs at a given epoch.

The value of the *ayanamsha* of date is usually computed from the ayanamsha value at a particular start date and the speed of the vernal point, the so-called *precession rate,* in ecliptic longitude.

The zero point of the sidereal zodiac is therefore traditionally defined by the equation:

sidereal_0\_Aries = tropical_0\_Aries + ayanamsha(t).

While the definition of the tropical zodiac is well defined and never questioned by astrologers, sidereal astrologers unfortunately disagree about the initial point of the sidereal zodiac. There are numerous theories about it, and, consequently, a considerable number of different *ayanamshas*. New *ayanamshas* are invented almost every year. Beginners in sidereal astrology are confronted with the difficult problem of deciding which *ayanamsha* to use, unless they choose to follow the recommendation of their teacher. Hindu astrologers and their western disciples mostly use the so-called *Lahiri ayanamsha*, whereas the western sidereal tradition mostly uses the *Fagan/Bradley ayanamsha*.

As has been stated, the number of existing *ayanamshas* is considerable. The Swiss Ephemeris offers more than forty of them. At first glance, they all look arbitrary in their definitions, and there is no striking evidence -- from a mere astronomical point of view -- for any of them. However, a historical study shows at least that many of them are related to each other and the basic approaches are not so many.

### 2.8.2 The ayanamshas of the Swiss Ephemeris

The Swiss Ephemeris has 47 predefined ayanamshas. They are selected with [swe_set_sid_mode()]{.fn}; [swe_get_ayanamsa_name()]{.fn} returns the names given below. Their traditions and definitions are described in Appendix F.

| No. | Constant | Name | Described in |
|----:|----------|------|--------------|
| 0 | `SE_SIDM_FAGAN_BRADLEY` | Fagan/Bradley | [F, Babylonian](#apf-babylonian) |
| 1 | `SE_SIDM_LAHIRI` | Lahiri | [F, Spica/Citra](#apf-spica) |
| 2 | `SE_SIDM_DELUCE` | De Luce | [F, Other](#apf-other) |
| 3 | `SE_SIDM_RAMAN` | Raman | [F, Other](#apf-other) |
| 4 | `SE_SIDM_USHASHASHI` | Usha/Shashi | [F, Hipparchan](#apf-hipparchan) |
| 5 | `SE_SIDM_KRISHNAMURTI` | Krishnamurti | [F, Krishnamurti](#apf-kp) |
| 6 | `SE_SIDM_DJWHAL_KHUL` | Djwhal Khul | [F, Other](#apf-other) |
| 7 | `SE_SIDM_YUKTESHWAR` | Yukteshwar | [F, Other](#apf-other) |
| 8 | `SE_SIDM_JN_BHASIN` | J.N. Bhasin | [F, Other](#apf-other) |
| 9 | `SE_SIDM_BABYL_KUGLER1` | Babylonian/Kugler 1 | [F, Babylonian](#apf-babylonian) |
| 10 | `SE_SIDM_BABYL_KUGLER2` | Babylonian/Kugler 2 | [F, Babylonian](#apf-babylonian) |
| 11 | `SE_SIDM_BABYL_KUGLER3` | Babylonian/Kugler 3 | [F, Babylonian](#apf-babylonian) |
| 12 | `SE_SIDM_BABYL_HUBER` | Babylonian/Huber | [F, Babylonian](#apf-babylonian) |
| 13 | `SE_SIDM_BABYL_ETPSC` | Babylonian/Eta Piscium | [F, Babylonian](#apf-babylonian) |
| 14 | `SE_SIDM_ALDEBARAN_15TAU` | Babylonian/Aldebaran = 15 Tau | [F, Babylonian](#apf-babylonian) |
| 15 | `SE_SIDM_HIPPARCHOS` | Hipparchos | [F, Hipparchan](#apf-hipparchan) |
| 16 | `SE_SIDM_SASSANIAN` | Sassanian | [F, Hipparchan](#apf-hipparchan) |
| 17 | `SE_SIDM_GALCENT_0SAG` | Galact. Center = 0 Sag | [F, Galactic Center](#apf-galcent) |
| 18 | `SE_SIDM_J2000` | J2000 | [standard equinoxes](#sid-std-equinox) |
| 19 | `SE_SIDM_J1900` | J1900 | [standard equinoxes](#sid-std-equinox) |
| 20 | `SE_SIDM_B1950` | B1950 | [standard equinoxes](#sid-std-equinox) |
| 21 | `SE_SIDM_SURYASIDDHANTA` | Suryasiddhanta | [F, Suryasiddhanta](#apf-surya) |
| 22 | `SE_SIDM_SURYASIDDHANTA_MSUN` | Suryasiddhanta, mean Sun | [F, Suryasiddhanta](#apf-surya) |
| 23 | `SE_SIDM_ARYABHATA` | Aryabhata | [F, Suryasiddhanta](#apf-surya) |
| 24 | `SE_SIDM_ARYABHATA_MSUN` | Aryabhata, mean Sun | [F, Suryasiddhanta](#apf-surya) |
| 25 | `SE_SIDM_SS_REVATI` | SS Revati | [F, Suryasiddhanta](#apf-surya) |
| 26 | `SE_SIDM_SS_CITRA` | SS Citra | [F, Spica/Citra](#apf-spica) |
| 27 | `SE_SIDM_TRUE_CITRA` | True Citra | [F, Spica/Citra](#apf-spica) |
| 28 | `SE_SIDM_TRUE_REVATI` | True Revati | [F, Suryasiddhanta](#apf-surya) |
| 29 | `SE_SIDM_TRUE_PUSHYA` | True Pushya (PVRN Rao) | [F, Suryasiddhanta](#apf-surya) |
| 30 | `SE_SIDM_GALCENT_RGILBRAND` | Galactic Center (Gil Brand) | [F, Galactic Center](#apf-galcent) |
| 31 | `SE_SIDM_GALEQU_IAU1958` | Galactic Equator (IAU1958) | [F, Galactic Equator](#apf-galequ) |
| 32 | `SE_SIDM_GALEQU_TRUE` | Galactic Equator | [F, Galactic Equator](#apf-galequ) |
| 33 | `SE_SIDM_GALEQU_MULA` | Galactic Equator mid-Mula | [F, Galactic Equator](#apf-galequ) |
| 34 | `SE_SIDM_GALALIGN_MARDYKS` | Skydram (Mardyks) | [F, Galactic Equator](#apf-galequ) |
| 35 | `SE_SIDM_TRUE_MULA` | True Mula (Chandra Hari) | [F, Other](#apf-other) |
| 36 | `SE_SIDM_GALCENT_MULA_WILHELM` | Dhruva/Gal.Center/Mula (Wilhelm) | [F, Galactic Center](#apf-galcent) |
| 37 | `SE_SIDM_ARYABHATA_522` | Aryabhata 522 | [F, Suryasiddhanta](#apf-surya) |
| 38 | `SE_SIDM_BABYL_BRITTON` | Babylonian/Britton | [F, Babylonian](#apf-babylonian) |
| 39 | `SE_SIDM_TRUE_SHEORAN` | \"Vedic\"/Sheoran | [F, Other](#apf-other) |
| 40 | `SE_SIDM_GALCENT_COCHRANE` | Cochrane (Gal.Center = 0 Cap) | [F, Galactic Center](#apf-galcent) |
| 41 | `SE_SIDM_GALEQU_FIORENZA` | Galactic Equator (Fiorenza) | [F, Galactic Equator](#apf-galequ) |
| 42 | `SE_SIDM_VALENS_MOON` | Vettius Valens | [F, Babylonian](#apf-babylonian) |
| 43 | `SE_SIDM_MANJULA` | Lahiri 1940 | [F, Spica/Citra](#apf-spica) |
| 44 | `SE_SIDM_LAHIRI_VP285` | Lahiri VP285 | [F, Spica/Citra](#apf-spica) |
| 45 | `SE_SIDM_KRISHNAMURTI_VP291` | Krishnamurti-Senthilathiban | [F, Krishnamurti](#apf-kp) |
| 46 | `SE_SIDM_LAHIRI_ICRC` | Lahiri ICRC | [F, Spica/Citra](#apf-spica) |
| 255 | `SE_SIDM_USER` | user-defined ayanamsha | swephprg |

### 2.8.3 Conclusions

We have found that there are basically five definitions, not counting the manifold variations:

1.  the Babylonian zodiac with Spica at 29 Virgo or Aldebaran at 15 Taurus:

    a)  Fagan/Bradley;
    b)  refined with Aldebaran at 15 Tau;
    c)  P. Huber;
    d)  J.P. Britton.

2.  the Greek-Hindu-Arabic zodiac with the zero point between 10 and 20' east of zeta Piscium:

    a)  Hipparchus;
    b)  Ushâshashî;
    c)  Sassanian;
    d)  true Revati ayanamsha.

3.  the Hindu astrological zodiac with Spica at 0 Libra:

    a)  Lahiri.

4.  ayanamshas based on the Kaliyuga year 3600 or the 23rd year of life of Aryabhata.

5.  galactic ayanamshas based on the position of the galactic centre or the galactic nodes (= intersection points of the galactic equator with the ecliptic).

The first one is historically the oldest one, but we are not sure about its precise astronomical definition. It could have been Aldebaran at 15 Taurus and Antares at 15 Scorpio.

Ayanamshas with different precession rates, and the question on which ecliptic the ayanamsha is measured, are discussed in Appendix G.

#sid-std-equinox 2.8.4 More benefits from our new sidereal algorithms: standard equinoxes and precession-corrected transits {#sid-std-equinox}

Method no. 3, the transformation to the ecliptic of t0, opens two more possibilities:

You can compute positions referred to any equinox, 2000, 1950, 1900, or whatever you want. This is sometimes useful when Swiss Ephemeris data ought to be compared with astronomical data, which are often referred to a standard equinox.

There are predefined sidereal modes for these standard equinoxes:

18\) J2000

19\) J1900

20\) B1950

Moreover, it is possible to compute precession-corrected transits or synastries with very high precision. An astrological transit is defined as the passage of a planet over the position in your birth chart. Usually, astrologers assume that tropical positions on the ecliptic of the transit time have to be compared with the positions on the tropical ecliptic of the birth date. But it has been argued by some people that a transit would have to be referred to the ecliptic of the birth date. With the new Swiss Ephemeris algorithm (method no. 3) it is possible to compute the positions of the transit planets referred to the ecliptic of the birth date, i.e. the so-called precession-corrected transits. This is more precise than just correcting for the precession in longitude (see details in the programmer\'s documentation swephprg3.pdf, chapter "Sidereal mode functions").


# 3 Kinds of positions

The Swiss Ephemeris computes positions as seen from different centres, and as apparent, true or astrometric positions.

| Position       | seen from                                                      | flag or function                     |
|----------------|----------------------------------------------------------------|--------------------------------------|
| geocentric     | centre of the Earth (default)                                  | -                                    |
| topocentric    | observer on the surface of the Earth                           | `SEFLG_TOPOCTR`, with [swe_set_topo()]{.fn}   |
| heliocentric   | centre of the Sun                                              | `SEFLG_HELCTR`                         |
| barycentric    | centre of gravity of the solar system, close to the centre of the Sun | `SEFLG_BARYCTR`                 |
| planetocentric | centre of another body of the solar system (planet, moon, asteroid) | [swe_calc_pctr()]{.fn}                      |

## 3.1 Apparent, true and astrometric positions

"Apparent" means that the position where we see the planet is used, not the one where it actually is. Because the light\'s speed is finite, a planet is never seen exactly where it is (see [How a position is computed](#how-a-position-is-computed): light-time and aberration). Astronomers therefore make a difference between apparent and true positions. This effect is at most about 1 arc minute (Mercury). Traditional astrology works with apparent positions, which are the default; true positions are computed with `SEFLG_TRUEPOS`.

Most astrological ephemerides provide apparent positions. However, the use of apparent positions presupposes that astrological effects can be derived from one of the four fundamental forces of physics. On the other hand, many astrologers believe that astrological \"effects\" are a synchronistic phenomenon analogous to the quantum entanglement in quantum physics. If that were correct, they may consider to work with true positions. True positions (rather than apparent ones) were given in \"The Complete Planetary Ephemeris 1950-2000 A.D.", Hieratic Publishing Co., 1975.

Moreover, the Swiss Ephemeris supports so-called astrometric positions (`SEFLG_ASTROMETRIC`), which are used by astronomers when they measure positions of celestial bodies with respect to fixed stars. Astrometric positions are not used by astrologers.

## 3.2 Topocentric positions

More precisely speaking, common ephemerides tell us the position where the observer would see a planet if they stood in the center of the Earth and could see the sky. However, it has often been argued that a planet's position ought to be referred to the geographic position of the observer (or the birth place). This can make a difference of several arc seconds with the planets and even more than a degree with the Moon! Such a position referred to the birth place is called the *topocentric* planetary position. The observation of transits over the Moon may help to find out whether or not this method works better.

For topocentric calculations, we need not only the geographic position, but also the altitude above sea. An altitude of 3000 m (e.g. Mexico City) could make a difference of more than 1 arc second with the Moon. With other bodies, this effect is of the amount of a 0.01".

Geographic coordinates and altitudes refer to the WGS84 ellipsoid (a = 6378137 m, 1/f = 298.257223563), as with GPS and *Horizons*. Note, however, that altitudes on maps and geographic works are measured relative to the geoid, i.e. the equipotential surface that represents the mean sea level. The geoid differs from the ellipsoid by between +85 and -105 m, depending on the geographic location. Local irregularities of the geoid have been neglected. The resulting error with lunar topocentric positions could reach about 0.06 arcsec with *Horizons*. SE's topocentric lunar positions can differ from JPL *Horizons* positions by 0.1 arc sec. With the planets, the agreement is a lot better.

With the lunar nodes and apogees, SE does not make a difference between topocentric and geocentric positions. There are many ways to define these points. The simplest one is to understand them as axes rather than points somewhere in space. In this case, the geocentric and the topocentric positions are identical, because an axis is an infinite line that always points to the same direction, independent of the observer\'s position.


# 4 Eclipses, Occultations, Heliacal Events, and Other Planetary Phenomena

*The Swiss Ephemeris finds solar and lunar eclipses and occultations by the Moon and computes their circumstances; it computes risings, settings and meridian transits, phases, elongations, apparent diameters and magnitudes, and the heliacal events of the Moon, the planets and the stars.*

## 4.1 Eclipses, occultations, risings, settings, and other planetary phenomena

The Swiss Ephemeris also includes functions for many calculations concerning solar and lunar eclipses. You can:

-   search for eclipses or occultations, globally or for a given geographical position;

-   compute global or local circumstances of eclipses or occultations;

-   compute the geographical position where an eclipse is central.

Moreover, you can compute for all planets and asteroids:

-   risings and settings (also for stars);

-   midheaven and lower heaven transits (also for stars);

-   height of a body above the horizon (refracted and true, also for stars);

-   phase angle;

-   phase (illumined fraction of disc);

-   elongation (angular distance between a planet and the Sun);

-   apparent diameter of a planetary disc;

-   apparent magnitude.

## 4.2 Heliacal Events of the Moon, Planets and Stars

### 4.2.1 Introduction

The Swiss Ephemeris computes heliacal events. The heliacal rising and setting of planets and stars was very important for ancient Babylonian and Greek astronomy and astrology. Also, first and last visibility of the Moon can be calculated, which are important for many calendars, e.g. the Islamic, Babylonian and ancient Jewish calendars.

The heliacal events that can be determined are:

-   **Inferior planets**

    -   Heliacal rising (morning first)

    -   Heliacal setting (evening last)

    -   Evening first

    -   Morning last

-   **Superior planets and stars**

    -   Heliacal rising

    -   Heliacal setting

-   **Moon**

    -   Evening first

    -   Morning last

The acronychal risings and settings (also called cosmical settings) of superior planets are a different matter. They are not implemented.

The principles behind the calculation are based on the visibility criterion of Schaefer \[1993, 2000\], which includes dependencies on aspects of:

-   **Position of celestial objects**

    like the position and magnitude of the Sun, Moon and the studied celestial object,

-   **Location and optical properties observer**

    like his/her location (longitude, latitude, height), age, acuity and possible magnification of optical instruments (like binoculars)

-   **Meteorological circumstances**

    mainly expressed in the astronomical extinction coefficient, which is determined by temperature, air pressure, humidity, visibility range (air quality).

-   **Contrast between studied object and sky background**

    The observer's eye can on detect a certain amount of contract and this contract threshold is the main body of the calculations

In the following sections above aspects will be discussed briefly and an idea will be given what functions are available to calculate the heliacal events. Lastly the future developments will be discussed.

### 4.2.2 Aspect determining visibility

The theory behind this visibility criterion is explained by Schaefer \[1993, 2000\] and the implemented by Reijs \[2003\] and Koch \[2009\]. The general ideas behind this theory are explained in the following subsections.

#### Position of celestial objects {-}

To determine the visibility of a celestial object it is important to know where the studied celestial object is and what other light sources are in the sky. Thus beside determining the position of the studied object and its magnitude, it also involves calculating the position of the Sun (the main source of light) and the Moon. This is common functions performed by Swiss Ephemeris.

#### Geographic location {-}

The location of the observer determines the topocentric coordinates (incl. influence of refraction) of the celestial object and his/her height (and altitude of studied object) will have influence on the amount of airmass that is in the path of celestial object's light.

#### Optical properties of observer {-}

The observer's eyes will determine the resolution and the contrast differences he/she can perceive (depending on age and acuity), furthermore the observer might use optical instruments (like binocular or telescope).

#### Meteorological circumstances {-}

The meteorological circumstances are very important for determining the visibility of the celestial object. These circumstances influence the transparency of the airmass (due to Rayleigh & aerosol scattering and ozone & water absorption) between the celestial object and the observer's eye. This result in the astronomical extinction coefficient (AEC: ktot). As this is a complex environment, it is sometimes 'easier' to use a certain AEC, instead of calculating it from the meteorological circumstances.

The parameters are stored in the `datm` (Pressure \[mbar\], Temperature \[C\], Relative humidity \[%\], AEC \[-\]) array.

#### Contrast between object and sky background {-}

All the above aspects influence the perceived brightness of the studied celestial object and its background sky. The contrast threshold between the studied object and the background will determine if the observer can detect the studied object.

### 4.2.3 Functions to determine the heliacal events

Two functions are used to calculate the heliacal events:

#### Determining the contrast threshold (swe_vis_limit_magn) {-}

Based on all the aspects mentioned earlier, the contrast threshold is determined, which decides if the studied object is visible by the observer or not.

#### Iterations to determine when the studied object is really visible (swe_heliacal_ut) {-}

In general this procedure works in such a way that it finds (through iterations) the day that conjunction/opposition between Sun and studied object happens and then it determines, close to Sun's rise or set (depending on the heliacal event), when the studied object is visible (by using the **swe_vis_limit_magn** function).

#### Geographic limitations of swe_heliacal_ut() and strange behavior of planets in high geographic latitudes {-}

Results beyond about 60 degrees geographic latitude are unreliable, because the heliacal phenomena of the planets become erratic there; at very high latitudes often no heliacal event is found. We found cases of strange planetary behavior even at 55N.

An example:

At 0E, 55N, with an extinction coefficient 0.2, Mars had a heliacal rising on 25 Nov. 1957. But during the following weeks and months Mars did not constantly increase its height above the horizon before Sunrise. In contrary, it disappeared again, i.e. it did a "morning last" on 18 Feb. 1958. Three months later, on 14 May 1958, it did a second morning first (heliacal rising). The heliacal setting or evening last took place on 14 June 1959.

Currently, this special case is not handled by [swe_heliacal_ut()]{.fn}. The function cannot detect "morning lasts" of Mars and following "second heliacal risings". The function only provides the heliacal rising of 25 Nov. 1957 and the next ordinary heliacal rising in its ordinary synodic cycle which took place on 11 June 1960.

#### Visibility of Venus and the Moon during day {-}

For the Moon, [swe_heliacal_ut()]{.fn} calculates the evening first and the morning last. For each event, the function returns the optimum visibility and a time of visibility start and visibility end. Note, that on the day of its morning last or evening first, the Moon is often visible for almost the whole day. It even happens that the crescent first becomes visible in the morning after its rising, then disappears, and again reappears during culmination, because the observation conditions are better as the Moon stands high above the horizon. The function [swe_heliacal_ut()]{.fn} does not handle this in detail. Even if the Moon is visible after Sunrise, the function assumes that the end time of observation is at Sunrise. The evening fist is handled in the same way.

With Venus, we have a similar situation. Venus is often accessible to naked eye observation during day, and sometimes even during inferior conjunction, but usually only at a high altitude above the horizon. This means that it may be visible in the morning at its heliacal rising, then disappear and reappear during culmination. (Whoever does not believe me, please read the article by H.B. Curtis listed under "References".) The function [swe_heliacal_ut()]{.fn} does not handle this case. If binoculars or a telescope is used, Venus may be even observable during most of the day on which it first appears in the east.

### 4.2.4 References

-   Caldwell, J.A.R., Laney, C.D., First visibility of the lunar crescent,

    <https://web.archive.org/web/20130408063940/https://www.saao.ac.za/public-info/Sun-Moon-stars/Moon-index/lunar-crescent-visibility/first-visibility-of-lunar-crescent/>, last updated 2010, retrieved in web archive on 6 April 2026.

-   H.B. Curtis, Venus Visible at inferior conjunction, in : Popular Astronomy vol. 18 (1936), p. 44; online at <http://articles.adsabs.harvard.edu/cgi-bin/nph-iarticle_query?1936PA.....44...18C&data_type=PDF_HIGH&whole_paper=YES&type=PRINTER&filetype=.pdf>, retrieved 6 April 2026.

-   Hoffman, R.E., Rational design of lunar-visibility criteria, The observatory, Vol. 125, June 2005, No. 1186, pp 156-168.

-   Reijs, V.M.M., Extinction angle and heliacal events, <https://www.archaeocosmology.org/eng/extinction.htm>, last update 2007, retrieved 6 April 2026.

-   Schaefer, B., Astronomy and the limit of vision, Vistas in astronomy, 36:311, 1993

-   Schaefer, B., New methods and techniques for historical astronomy and archeoastronomy, Archeoastronomy, Vol. XV, 2000, page 121-136

-   Schoch, K., Astronomical and calendrical tables in Langdon. S., Fotheringham, K.J., The Venus tables of Amninzaduga: A solution of Babylonian chronology by means of Venus observations of the first dynasty, Oxford, 1928.

# 5 Sidereal Time, Ascendant, MC, Houses, Vertex

*This chapter describes sidereal time, the 25 house systems of the Swiss Ephemeris (with a table of their codes), the Vertex, the East Point and related points, house cusps beyond the polar circles, and the house position and the Gauquelin sector of a planet.*

The Swiss Ephemeris package also includes a function that computes the Ascendant, the MC, the houses, the Vertex, and the Equatorial Ascendant (sometimes called \"East Point\").

## 5.1 Sidereal Time

*Note:* sidereal time is a measure of time, based on the rotation of the Earth, and is needed for the calculation of the houses. It has nothing to do with the sidereal zodiac or with sidereal ephemerides (see [Sidereal Ephemerides for Astrology](#sidereal-ephemerides-for-astrology)).

The Swiss Ephemeris uses sidereal time based on the IAU2006/2000 precession/nutation model.

As this solution is not good for the whole time range of JPL Ephemeris DE441, we only use it between 1850 and 2050. Outside this period, we use a solution based on the long term precession model Vondrak 2011, nutation IAU2000 and the mean motion of the Earth according to Simon & alii 1994. To make the function continuous we add some constant values to our long-term function before 1850 and after 2050.

Vondrak/Capitaine/Wallace, \"New precession expressions, valid for long time intervals\", in A&A 534, A22(2011).

Simon & alii, \"Precession formulae and mean elements for the Moon and the Planets\", A&A 282 (1994), p. 675/678.

## 5.2 Astrological House Systems

The following house methods have been implemented. The code is the character passed to [swe_houses()]{.fn}; [swe_house_name()]{.fn} returns the name.

| Code | Name                                 | Described in |
|------|--------------------------------------|--------------|
| A, E | equal                                | [Equal Systems](#hs-equal) |
| B    | Alcabitius                           | [Alcabitus system](#hs-alcabitius) |
| C    | Campanus                             | [Campanus](#hs-campanus) |
| D    | equal (MC)                           | [Equal Systems](#hs-equal) |
| F    | Carter poli-equ.                     | [Axial rotation systems](#hs-axial) |
| G    | Gauquelin sectors                    | [Gauquelin sectors](#hs-gauquelin) |
| H    | horizon/azimut                       | [Horizontal system](#hs-horizon) |
| I    | Sunshine                             | [Sunshine house system](#hs-sunshine) |
| i    | Sunshine/alt.                        | [Sunshine house system](#hs-sunshine) |
| J    | Savard-A                             | [Savard-A house system](#hs-savard) |
| K    | Koch                                 | [Koch/GOH](#hs-koch) |
| L    | Pullen SD                            | [Pullen house systems](#hs-pullen) |
| M    | Morinus                              | [The Morinus system](#hs-morinus) |
| N    | equal/1=Aries                        | [Equal Systems](#hs-equal) |
| O    | Porphyry                             | [Porphyry and related](#hs-porphyry) |
| P    | Placidus                             | [Placidus](#hs-placidus) |
| Q    | Pullen SR                            | [Pullen house systems](#hs-pullen) |
| R    | Regiomontanus                        | [Regiomontanus](#hs-regio) |
| S    | Sripati                              | [Porphyry and related](#hs-porphyry) |
| T    | Polich/Page                          | [The Polich-Page system](#hs-polich) |
| U    | Krusinski-Pisa-Goelzer               | [Krusinski/Pisa/Goelzer](#hs-kpg) |
| V    | equal/Vehlow                         | [Equal Systems](#hs-equal) |
| W    | equal/ whole sign                    | [Equal Systems](#hs-equal) |
| X    | axial rotation system/Meridian houses | [Axial rotation systems](#hs-axial) |
| Y    | APC houses                           | [APC house system](#hs-apc) |

#hs-placidus 5.2.1 Placidus {#hs-placidus}

This system is named after the Italian monk Placidus de Titis (1590-1668). The cusps are defined by divisions of semidiurnal and seminocturnal arcs. The 11th cusp is the point on the ecliptic that has completed 2/3 of its semidiurnal arc, the 12th cusp the point that has completed 1/3 of it. The 2nd cusp has completed 2/3 of its seminocturnal arc, and the 3rd cusp 1/3.

#hs-koch 5.2.2 Koch/GOH {#hs-koch}

This system is called after the German astrologer Walter Koch (1895-1970). Actually it was invented by Fiedrich Zanzinger and Heinz Specht, but it was made known by Walter Koch. In German-speaking countries, it is also called the \"Geburtsorthäusersystem\" (GOHS), i.e. the \"Birth place house system\". Walter Koch thought that this system was more related to the birth place than other systems, because all house cusps are computed with the \"polar height of the birth place\", which has the same value as the geographic latitude.

This argumentation shows actually a poor understanding of celestial geometry. With the Koch system, the house cusps are actually defined by horizon lines at different times. To calculate the cusps 11 and 12, one can take the time it took the MC degree to move from the horizon to the culmination, divide this time into three and see what ecliptic degree was on the horizon at the thirds. There is no reason why this procedure should be more related to the birth place than other house methods.

#hs-regio 5.2.3 Regiomontanus {#hs-regio}

Named after the Johannes Müller (called \"Regiomontanus\", because he stemmed from Königsberg) (1436-1476).

The equator is divided into 12 equal parts and great circles are drawn through these divisions and the north and south points on the horizon. The intersection points of these circles with the ecliptic are the house cusps.

#hs-campanus 5.2.4 Campanus {#hs-campanus}

Named after Giovanni di Campani (1233-1296).

The vertical great circle from east to west is divided into 12 equal parts and great circles are drawn through these divisions and the north and south points on the horizon. The intersection points of these circles with the ecliptic are the house cusps.

#hs-equal 5.2.5 Equal Systems {#hs-equal}

#### Whole Sign houses {-}

The first house starts at the beginning of the zodiac sign in which the ascendant is. Each house covers a complete sign. This method was used in Hellenistic astrology and is still used in Hindu astrology. It is thought to be the oldest house system. It fell into disuse in Western astrology in the Middle Ages, was rediscovered in the 1980s and 1990s, and has become popular again since then (see Robert Hand, *Whole Sign Houses: The Oldest House System*, 2000).

#### Whole Sign houses starting at 0° Aries {-}

The first house starts at the beginning of Aries.

#### Equal houses from Ascendant {-}

The zodiac is divided into 12 houses of 30 degrees each starting from the Ascendant.

#### Equal houses from Midheaven {-}

The zodiac is divided into 12 houses of 30 degrees each starting from MC + 90 degrees.

#### Vehlow-equal system {-}

Equal houses with the Ascendant positioned in the middle of the first house.

#hs-porphyry 5.2.6 Porphyry Houses and Related House Systems {#hs-porphyry}

#### Porphyry Houses {-}

Each quadrants is trisected in three equal parts on the ecliptic.

#### Sripati Houses {-}

This is a traditional Indian house system. In a first step, Porphyry houses are calculated. The cusps of each new house will be the midpoint between the last and the current. So house 1 will be equal to:

> H1\' = (H1 - H12) / 2 + H12
>
> H2\' = (H2 - H1) / 2 + H1

And so on.

#hs-axial 5.2.7 Axial rotation systems {#hs-axial}

#### Meridian system {-}

The equator is partitioned into 12 equal parts starting from the ARMC. Then the ecliptic points are computed that have these divisions as their right ascension. Note: The ascendant is different from the 1st house cusp.

#### Carter's poli-equatorial houses {-}

The equator is partitioned into 12 equal parts starting from the right ascension of the ascendant. Then the ecliptic points are computed that have these divisions as their right ascension. Note: The MC is different from the 10th house cusp.

The prefix "poli-" might stand for "polar". (Speculation by DK.)

Carter's own words:

"\...the houses are demarcated by circles passing through the celestial poles and dividing the equator into twelve equal arcs, the cusp of the 1st house passing through the ascendant. This system, therefore, agrees with the natural rotation of the heavens and also produces, as the Ptolemaic (equal) does not, distinctive cusps for each house \..."

-   Charles Carter (1947, 2nd ed. 1978) Essays on the Foundations of Astrology. Theosophical Publishing House, London. p. 158-159.

-   <http://www.exeterastrologygroup.org.uk/2014/12/charles-carters-forgotten-house-system.html> retrieved 6 April 2026

#hs-morinus 5.2.8 The Morinus system {#hs-morinus}

The equator is divided into 12 equal parts starting from the ARMC. The resulting 12 points on the equator are transformed into ecliptic coordinates. Note: The Ascendant is different from the 1st cusp, and the MC is different from the 10th cusp.

#hs-horizon 5.2.9 Horizontal system {#hs-horizon}

The house cusps are defined by division of the horizon into 12 directions. The first house cusp is not identical with the Ascendant but is located precisely in the east.

#hs-polich 5.2.10 The Polich-Page ("topocentric") system {#hs-polich}

This system was introduced in 1961 by Wendel Polich and A.P. Nelson Page. Its construction is rather abstract: The tangens of the polar height of the 11th house is the tangens of the geo. latitude divided by 3. (2/3 of it are taken for the 12th house cusp.) The philosophical reasons for this algorithm are obscure. Nor is this house system more "topocentric" (i.e. birth-place-related) than any other house system. (c.f. the misunderstanding with the "birth place system".) The "topocentric" house cusps are close to Placidus house cusps except for high geographical latitudes. It also works for latitudes beyond the polar circles, wherefore some consider it to be an improvement of the Placidus system. However, the striking philosophical idea behind Placidus, i.e. the division of diurnal and nocturnal arcs of points of the zodiac, is completely abandoned.

#hs-alcabitius 5.2.11 Alcabitus system {#hs-alcabitius}

A method of house division which first appears with the Hellenistic astrologer Rhetorius (500 A.D.) but is named after Alcabitius, an Arabic astrologer, who lived in the 10th century A.D. This is the system used in a few remaining examples of ancient Greek horoscopes.

The MC and ASC are the 10th- and 1st- house cusps. The remaining cusps are determined by the trisection of the semidiurnal and seminocturnal arcs of the ascendant, measured on the celestial equator. The houses are formed by great circles that pass through these trisection points and the celestial north and south poles.

#hs-gauquelin 5.2.12 Gauquelin sectors {#hs-gauquelin}

This is the "house" system used by the Gauquelin and their epigones and critics in statistical investigations in Astrology. Basically, it is identical with the Placidus house system, i.e. diurnal and nocturnal arcs of ecliptic points or planets are subdivided. There are a couple of differences, though.

-   Up to 36 "sectors" (or house cusps) are used instead of 12 houses.

-   The sectors are counted in clockwise direction.

-   There are so-called plus (+) and minus (--) zones. The plus zones are the sectors that turned out to be significant in statistical investigations, e.g. many top sportsmen turned out to have their Mars in a plus zone. The plus sectors are the sectors 36 -- 3, 9 -- 12, 19 -- 21, 28 -- 30.

-   More sophisticated algorithms are used to calculate the exact house position of a planet (see chapters 6.4 and 6.5 on house positions and Gauquelin sector positions of planets).

#hs-kpg 5.2.13 Krusinski/Pisa/Goelzer system {#hs-kpg}

This house system was first published in 1994/1995 by three different authors independently of each other:

-   by Bogdan Krusinski (Poland).

-   by Milan Pisa (Czech Republic) under the name "Amphora house system".

-   by Georg Goelzer (Switzerland) under the name "Ich-Kreis-Häusersystem" ("I-Circle house system").

Krusinski defines the house system as "... based on the great circle passing through ascendant and zenith. This circle is divided into 12 equal parts (1st cusp is ascendant, 10th cusp is zenith), then the resulting points are projected onto the ecliptic through meridian circles. The house cusps in space are half-circles perpendicular to the equator and running from the north to the south celestial pole through the resulting cusp points on the house circle. The points where they cross the ecliptic mark the ecliptic house cusps." (Krusinski, e-mail to Dieter Koch)

It may seem hard to believe that three persons could have discovered the same house system at almost the same time. But apparently this is what happened. Some more details are given here, in order to refute wrong accusations from the Czech side against Krusinski of having "stolen" the house system.

Out of the documents that Milan Pisa sent to Dieter Koch, the following are to be mentioned: Private correspondence from 1994 and 1995 on the house system between Pisa and German astrologers Böer and Schubert-Weller, two type-written (apparently unpublished) treatises in German on the house system dated from 1994. A printed booklet of 16 pages in Czech from 1997 on the theory of the house system ("Algoritmy noveho systemu astrologickych domu"). House tables computed by Michael Cifka for the geographical latitude of Prague, copyrighted from 1996. The house system was included in the Czech astrology software Astrolog v. 3.2 (APAS) in 1998. Pisa's first publication on the house system happened in spring 1997 in "Konstelace" No. 22, the periodical of the Czech Astrological Society.

Bogdan Krusinski first published the house system at an astrological congress in Poland, the "\"XIV Szkola Astrologii Humanistycznej\" held by Dr Leszek Weres, which took place between 15.08.1995 and 28.08.1995 in Pogorzelica at cost of the Baltic Sea." Since then Krusinski has distributed printed house tables for the Polish geographical latitudes 49-55° and floppy disks with house tables for latitudes 0-90°. In 1996, he offered his program code to Astrodienst for implementation of this house system into Astrodienst's then astronomical software Placalc. (At that time, however, Astrodienst was not interested in it.) In May 1997, Krusinski put the data on the web at

http://www.ci.uw.edu.pl/\~bogdan/astrol.htm (now at <http://www.astrologia.pl/main/domy.html>, retrieved 6 April 2026 ).

In February 2006 he sent Swiss-Ephemeris-compatible program code in C for this house system to Astrodienst. This code was included into Swiss Ephemeris Version 1.70 and released on 8 March 2006.

Georg Goelzer describes the same house system in his book "Der Ich-Kosmos", which appeared in July 1995 at Dornach, Switzerland (Goetheanum). The book has a second volume with house tables according to the house method under discussion. The house tables were created by Ulrich Leyde. Goelzer also uses a house calculation programme which has the time stamp "9 April 1993" and produces the same house cusps.

By March 2006, when the house system was included in the Swiss Ephemeris under the name of "Krusinski houses", neither Krusinski nor Astrodienst knew about the works of Pisa and Goelzer. Goelzer heard of his co-discoverers only in 2012 and then contacted Astrodienst.

**Conclusion**: It seems that the house system was first "discovered" and published by Goelzer, but that Pisa and Krusinski also "discovered" it independently. We do not consider this a great miracle because the number of possible house constructions is quite limited.

#hs-apc 5.2.14 APC house system {#hs-apc}

This house system was introduced by the Dutch astrologer L. Knegt and is used by the Dutch Werkgemeenschap van Astrologen (WvA, also known as "Ram school").

The parallel of declination that goes through the ascendant is divided in six equal parts both above and below the horizon. Position circles through the north and the south point on the horizon are drawn through the division points. The house cusps are where the position circles intersect the ecliptic.

**Note**, the house cusps 11, 12, 2, and 3 are not exactly opposite the cusps 5, 6, 8, and 9.

#hs-sunshine 5.2.15 Sunshine house system {#hs-sunshine}

This house system was invented by Bob Makransky and published in 1988 in his book *Primary Directions. A Primer of Calculation* (free download: <https://archive.org/details/bob-makransky-primary-directions-a-primer-of-calculations-i> retrieved 6 April 2026 ).

The diurnal and nocturnal arcs of the Sun are trisected, and great circles are drawn through these trisection points and the north and the south point on the horizon. The intersection points of these great circles with the ecliptic are the house cusps. Note that the cusps 11, 12, 2, and 3 are not in exact opposition to the cusps 5, 6, 8, and 9.

For the polar region and during times where the Sun does not rise or set, the diurnal and nocturnal arc are assumed to be either 180° or 0°. If the diurnal arc is 0°, the house cusps 8 -- 12 coincide with the meridian. If the nocturnal arc is 0°, the cusps 2 -- 6 coincide with the meridian. As with the closely related Regiomontanus system, an MC below the horizon and IC above the horizon are exchanged.

#hs-pullen 5.2.16 Pullen house systems {#hs-pullen}

#### Pullen SD (Sinusoidal Delta, also known as "Neo-Porphyry") {-}

This house system was invented in 1994 by Walter Pullen, the author of the astrology software Astrolog. Like the Porphyry house system, this house system is based on the idea that the division of the houses must be relative to the ecliptic sections of the quadrants only, not relative to the equator or diurnal arcs. For this reason, Pullen originally called it "Neo-Porphyry". However, the sizes of the houses of a quadrant are not equal. Pullen describes it as follows:

"Like Porphyry except instead of simply trisecting quadrants, fit the house widths to a sine wave such that the 2nd/5th/8th/11th houses are expanded or compressed more based on the relative size of their quadrants."

In practice, an ideal house size of 30° each is assumed, then half of the deviation of the quadrant from 90° is added to the middle house of the quadrant. The remaining half is bisected again into quarters, and a quarter is added to each of the remaining houses. Pullen himself puts it as follows:

<pre class="chart">
"Sinusoidal Delta" (formerly "Neo-Porphyry") houses

Asc        12th       11th       MC         9th        8th        7th
|          |          |          |          |          |          |
+----------+----------+----------+----------+----------+----------+
angle      angle      angle      angle      angle      angle
x+n        x          x+n        x+3n       x+4n       x+3n
</pre>

In January 2016, in a discussion in the Swiss Ephemeris Yahoo Group, Alois Treindl criticized that Pullen's code only worked as long as the quadrants were greater than 30°, whereas negative house sizes resulted for the middle house of quadrants smaller than 30°. It was agreed upon that in such cases the size of the house had to be set to 0.

-   <https://groups.io/g/swisseph/message/5522> and the discussion that followed.

#### Pullen SR (Sinusoidal Ratio) {-}

On 24 Jan. 2016, during the above-mentioned discussion in the Swiss Ephemeris Yahoo Group, Walter Pullen proposed a better solution of a sinusoidal division of the quadrants, which does not suffer from the same problem. He wrote:

"It\'s possible to do other than simply add sine wave offsets to houses (the \"Sinusoidal Delta\" house system above). Instead, let\'s proportion or ratio the entire house sizes themselves to each other based on the sine wave constants, or multiply instead of add. That results in using a \"sinusoidal ratio\" instead of a \"sinusoidal delta\", so this alternate method could be called \"Sinusoidal Ratio houses\". As before, let \"x\" be the smallest house in the compressed quadrant. There\'s a ratio \"r\" multiplied by it to get the slightly larger 10th and 12th houses. The value \"r\" starts out at 1.0 for 90 degree quadrants, and gradually increases as quadrant sizes differ. Houses in the large quadrant have \"r\" multiplied to \"x\" 3 times (or 4 times for the largest quadrant). That results in the (0r, 1r, 3r, 4r) distribution from the sine wave above. This is summarized in the chart below:"

<pre class="chart">
"Sinusoidal Ratio" houses

Asc        12th       11th       MC         9th        8th        7th
|          |          |          |          |          |          |
+----------+----------+----------+----------+----------+----------+
angle      angle      angle      angle      angle      angle
rx         x          rx         r^3x       r^4x       r^3x
</pre>

"The unique values for \"r\" and \"x\" can be computed based on the quadrant size \"q\", given the equations rx + x + rx = q, r^3^x + r^4^x + r^3^x = 180 - q."

<https://groups.io/g/swisseph/message/5522> and the discussion that followed.

#hs-savard 5.2.17 Savard-A house system {#hs-savard}

This house system was described by John Savard (in 2002 or earlier), who attributed it to Albategnius (al-Battani). Al-Battani does not describe it; the house system in his work is the one known today as Alcabitius. Experts in historical house systems could not identify an older source, so it is most likely a modern invention (discussion on the Swiss Ephemeris mailing list, June 2021, <https://groups.io/g/swisseph/message/10105> and the following messages).

The construction is similar to Campanus. Campanus divides the prime vertical between the East point and the zenith into three equal arcs of 30°; the great circles through the north and south points of the horizon and through these division points intersect the ecliptic at the cusps of houses 11 and 12. In the Savard-A system, for a geographic latitude φ, the circle parallel to the equator at 2/3 φ intersects the prime vertical at the point for house 11, and the circle at 1/3 φ at the point for house 12. From there it proceeds like Campanus. At high latitudes the system approaches Campanus.

## 5.3 Vertex, Antivertex, East Point and Equatorial Ascendant etc.

The *Vertex* is the point of the ecliptic that is located precisely in western direction. The *Antivertex* is the opposition point and indicates the precise east in the horoscope. It is identical to the 1st house cusp in the horizon house system.

There is a lot of confusion about this, because there is also another point which is called the \"East Point\" but is usually not located in the east. In celestial geometry, the expression \"East Point\" means the point on the horizon which is in precise eastern direction. The equator goes through this point as well, at a right ascension which is equal to ARMC + 90 degrees. On the other hand, what some astrologers call the \"East Point\" is the point on the ecliptic whose right ascension is equal to ARMC + 90 (i.e. the right ascension of the horizontal East Point). This point can deviate from eastern direction by 23.45 degrees, the amount of the ecliptic obliquity. For this reason, the term \"East Point\" is not very well-chosen for this ecliptic point, and some astrologers (M. Munkasey) prefer to call it the *Equatorial Ascendant*, because it is identical to the Ascendant at a geographical latitude 0.

The Equatorial Ascendant is identical to the first house cusp of the *axial rotation system*.

**Note**: If a projection of the horizontal East Point on the ecliptic is wanted, it might seem more reasonable to use a projection rectangular to the ecliptic, not rectangular to the equator as is done by the users of the \"East Point\". The planets, as well, are not projected on the ecliptic in a right angle to the ecliptic.

The Swiss Ephemeris supports three more points connected with the house and angle calculation. They are part of Michael Munkasey\'s system of the *8 Personal Sensitive Points* (PSP). The PSP include the *Ascendant*, the *MC*, the *Vertex*, the *Equatorial Ascendant*, the *Aries Point*, the *Lunar Node*, and the *\"Co-Ascendant\"* and the *\"Polar Ascendant\"*.

The term *\"Co-Ascendant\"* seems to have been **invented twice** by two different people, and it **can mean two different things**. The one \"Co-Ascendant\" was invented by Walter Koch. To calculate it, one has to take the ARIC as an ARMC and compute the corresponding Ascendant for the birth place. The \"Co-Ascendant\" is then the opposition to this point.

The second \"Co-Ascendant\" stems from Michael Munkasey. It is the Ascendant computed for the natal ARMC and a latitude which has the value 90° - birth_latitude.

The \"Polar Ascendant\" finally was introduced by Michael Munkasey. It is the opposition point of Walter Koch\'s version of the \"Co-Ascendant\". However, the \"Polar Ascendant\" is not the same as an Ascendant computed for the birth time and one of the geographic poles of the Earth. At the geographic poles, the Ascendant is always 0 Aries or 0 Libra. This is not the case for Munkasey\'s \"Polar Ascendant\".

## 5.4 House cusps beyond the polar circle

Beyond the polar circle, we proceed as follows:

1.  We make sure that the ascendant is always in the eastern hemisphere.

2.  Placidus and Koch house cusps sometimes can, sometimes cannot be computed beyond the polar circles. Even the MC doesn\'t exist always, if one defines it in the Placidus manner. Our function therefore automatically switches to Porphyry houses (each quadrant is divided into three equal parts) and returns a warning.

3.  Beyond the polar circles, the MC is sometimes below the horizon. The geometrical definition of the Campanus and Regiomontanus systems requires in such cases that the MC and the IC are swapped. The whole house system is then oriented in clockwise direction.

There are similar problems with the Vertex and the horizon house system for birth places in the tropics. The Vertex is defined as the point on the ecliptic that is located in precise western direction. The ecliptic east point is the opposition point and is called the Antivertex. Our program code makes sure that the Vertex (and the cusps 11, 12, 1, 2, 3 of the horizon house system) is always located in the western hemisphere. Note that for birthplaces on the equator the Vertex is always 0 Aries or 0 Libra.

Of course, there are no problems in the calculation of the Equatorial Ascendant for any place on Earth.

*Note that some astrological softwares or house tables may treat polar house cusps differently.*

See also the article "Astrology in polar regions and on the southern hemisphere": <https://www.astro.com/astrologia/in_polar_asc_e.htm>

## 5.5 House position of a planet

The Swiss Ephemeris also provides a function to compute the house position of a given body. This function can be used either to determine the house number of a planet or to compute its position in a *house horoscope*. (A house horoscope is a chart in which all houses are stretched or compressed to a size of 30 degrees. For unequal house systems, this means that the zodiac is distorted and the signs of the zodiac do not measure 30 degrees.

Note that the actual house position of a planet is not always the one that it seems to be in in an ordinary chart drawing. Because the planets are not always exactly located on the ecliptic, having an ecliptic latitude, they may seemingly be located in the first house, but actually be visible above the horizon. In such a case, our program function will place the body in the 12th (or 11th or 10th) house, depending on the celestial geometry of the house system a the given geographic altitude. However, it is possible to get a house position in the "traditional" way, if one sets the ecliptic latitude to zero.

Although it is not possible to compute Placidus house cusps beyond the polar circle, this function will also provide Placidus house positions for polar regions. The situation is as follows:

The Placidus method works with the semidiurnal and seminocturnal arcs of the planets. Because in higher geographic latitudes some celestial bodies (the ones within the circumpolar circle) never rise or set, such arcs do not exist. To avoid this problem, it has been proposed in such cases to start the diurnal motion of a circumpolar body at its "midnight" culmination and its nocturnal motion at its midday culmination. This procedure seems to have been proposed by Otto Ludwig in 1930. It allows to define a planet\'s house position even if it is within the circumpolar region, and even if you are born in the northernmost settlement of Greenland. However, this does not mean that it be possible to compute ecliptical house cusps for such locations. If one tried that, it would turn out that e.g. an 11th house cusp did not exist, but there were two 12th house cusps.

Note however, that circumpolar bodies may jump from the 7th house directly into the 12th one or from the 1st one directly into the 6th one.

The Walter Koch method, on the other hand, cannot be helped even with this method. For some bodies it may work even beyond the polar circle, but for some it may fail even for latitudes beyond 60 degrees. With fixed stars, it may even fail in central Europe or USA. (Dieter Koch regrets the connection of his name with such a badly defined house system)

Note that Koch planets do strange jumps when they cross the meridian. This is not a computation error but an effect of the awkward definition of this house system. A planet can be east of the meridian but be located in the 9th house, or west of the meridian and in the 10th house. It is possible to avoid this problem or to make Koch house positions agree better with the Huber "hand calculation" method, if one sets the ecliptic latitude of the planets to zero. But this is not more correct from a geometrical point of view.

## 5.6 Gauquelin sector position of a planet

The calculation of the Gauquelin sector position of a planet is based on the same idea as the Placidus house system, i.e. diurnal and nocturnal arcs of ecliptic points or planets are subdivided.

Three different algorithms have been used by Gauquelin and others to determine the sector position of a planet.

1.  We can take the ecliptic point of the planet (ecliptical latitude ignored) and calculate the fraction of its diurnal or nocturnal arc it has completed

2.  We can take the true planetary position (taking into account ecliptical latitude) for the same calculation.

3.  We can use the exact times for rise and set of the planet to determine the ratio between the time the planet has already spent above (or below) the horizon and its diurnal (or nocturnal) arc. Times of rise and set are defined by the appearance or disappearance of the center of the planet's disks.

All three methods are supported by the Swiss Ephemeris.

Methods 1 and 2 also work for polar regions. The Placidus algorithm is used, and the Otto Ludwig method applied with circumpolar bodies. I.e. if a planet does not have a rise and set, the "midnight" and "midday" culminations are used to define its semidiurnal and seminocturnal arcs.

With method 3, we don't try to do similar. Because planets do not culminate exactly in the north or south, a planet can actually rise on the western part of the horizon in high geographic latitudes. Therefore, it does not seem appropriate to use meridian transits as culmination times. On the other hand, true culmination times are not always available. E.g. close to the geographic poles, the Sun culminates only twice a year.


# 6 ΔT (Delta T)

*ΔT is the difference between Terrestrial Time, used for the ephemerides, and Universal Time, used for houses and sidereal time. The Swiss Ephemeris uses the values of Morrison et al. (2021) from -720 to 1962, the formula of JPL Horizons before -720, and the values of the Astronomical Almanac and the IERS from 1962 on.*

Ephemerides of planets are calculated using so called *Terrestrial Time* (which replaces former *Ephemeris Time* (ET)). Terrestrial time is a perfectly uniform time measure based on atomic clocks (SI seconds). Computations of sidereal time and houses, on the other hand, are calculated using *Universal Time* (UT). Universal Time is based on the rotational period of the Earth (the day), which is not perfectly uniform. The difference between TT (ET) and UT is called ΔT ("Delta T"), and is defined as ΔT = TT -- UT.

The Earth\'s rotation decreases slowly at the rate of roughly 0.5 -- 1 second per year, but in an irregular and unpredictable way. The value of ΔT cannot be calculated with accuracy for the future or the remote past. Exact values of ΔT can only be determined in hindsight from astronomical observations. Observations of solar and lunar eclipses made by ancient Babylonians, Chinese, Greeks, Arabs, and scholars of the European Renaissance and early Modern Era can be used to determine the approximate value of ΔT for historical epochs after 720 BCE. For the more remote past or for the future, estimations must be made. Numerous occultations of stars by the Moon have provided more exact values for ΔT for epochs after 1700. Since 1962, ΔT has been determined from extremely accurate measurements of the Earth rotation by the *International Earth Rotation and Reference Systems Service* (IERS).

The Swiss Ephemeris uses the ΔT values published in:

-   Morrison, L.V., Stephenson, F.R., Hohenkerk, C.Y., and Zawilski, M., \"Addendum 2020 to 'Measurement of the Earth\'s rotation: 720 BC to AD 2015'\", Royal Society Proceedings A 477 (2021),

    <https://royalsocietypublishing.org/rspa/article/477/2246/20200776/82346/Addendum-2020-to-Measurement-of-the-Earth-s>, retrieved 18 October 2026.

These values are used for the years -720 to 1962. Before -720, we use the formula given in the manual of JPL Horizons (<https://ssd.jpl.nasa.gov/horizons/manual.html#frames>, chapter "Universal Time (TDB -> UT Conversion)"), so that our values agree with Horizons. From 1962 on, we use the values provided by the Astronomical Almanac, pp. K8-9, and by the IERS. From 1974 on, ΔT can be calculated from data of the IERS:

-   (UT1-TAI) from: <https://datacenter.iers.org/data/latestVersion/EOP_C01_IAU2000_1900-now.txt>

-   (UT1-UTC, daily values) from: <https://datacenter.iers.org/data/latestVersion/EOP_20u24_C04_0h_dPsi_dEps_1962-now.txt> (retrieved 20 October 2026)

ΔT = TAI-UT1 + 32.184 sec = (TAI-UTC) - (UT1-UTC) + 32.184 sec

Monthly values of ΔT can be found here:

-   ΔT (3 months behind): <http://maia.usno.navy.mil/ser7/deltat.data>, retrieved 6 April 2026

-   ΔT predictions: <https://maia.usno.navy.mil/ser7/deltat.preds>, retrieved 6 April 2026

For epochs before 1962, the ΔT function of the Swiss Ephemeris adjusts for a value of secular tidal acceleration ndot that is consistent with the ephemeris used (DE441 has ndot = -25.936 arcsec/cty^2^, DE431 has ndot = -25.80 arcsec/cty^2^). The ΔT values of Morrison et al. (2021) are based on ndot = -25.82 arcsec/cty^2^, those of the Astronomical Almanac on ndot = -26 arcsec/cty^2^.

For the time after the last tabulated value, we use a polynomial of 3rd degree based on data given by Stephenson, Morrison and Hohenkerk (2016) until the year 2500, and a parabola after that. A linear term is added that makes a slow transition from the table to the formula over a period of 100 years.

References

-   Borkowski, K. M., \"ELP2000-85 and the Dynamical Time - Universal Time relation,\" Astronomy and Astrophysics 205, L8-L10 (1988)

-   Chapront-Touze, Michelle, and Jean Chapront, Lunar Tables and Programs from 4000 B.C. to A.D. 8000, Willmann-Bell 1991

-   Espenak, Fred, and Jean Meeus, "Five-millennium Catalog of Lunar Eclipses --1900 to +3000", 2009, p. 18ff.,

    <http://eclipse.gsfc.nasa.gov/5MCSE/TP2009-214174.pdf> (retrieved 6 April 2026) .

-   Explanatory Supplement of the Astronomical Almanac, University Science Books, 1992, Mill Valley, CA, p. 265ff.

-   Morrison, L. V. and F. R. Stephenson, Sun and Planetary System, vol 96,73 eds. W. Fricke, G. Teleki, Reidel, Dordrecht (1982)

-   Morrison, L. V., and F.R. Stephenson, "Historical Values of the Earth's Clock Error T and the Calculation of Eclipses", JHA xxxv (2004), pp.327-336

-   Stephenson, F. R., and L. V. Morrison, \"Long-term changes in the rotation of the Earth: 700 BCE to CE 1980\", Philosophical Transactions of the Royal Society of London, Series A 313, 47-70 (1984)

-   Stephenson, F. R., and M. A. Houlden, Atlas of Historical Eclipse Maps, Cambridge U. Press (1986)

-   Stephenson, F.R. & Morrison, L.V., \"Long-Term Fluctuations in the Earth\'s Rotation: 700 BCE to CE 1990\", in: Philosophical Transactions of the Royal Society of London, Ser. A, 351 (1995), 165-202.

-   Stephenson, F. Richard, Historical Eclipses and Earth\'s Rotation, Cambridge U. Press (1997)

-   Stephenson, F.R., Morrison, L.V., and Hohenkerk, C.Y., \"Measurement of the Earth\'s Rotation: 720 BCE to CE 2015\", Royal Society Proceedings A, 7 Dec 2016,

    [http://rspa.royalsocietypublishing.org/lookup/doi/10.1098/rspa.2016.0404](https://royalsocietypublishing.org/doi/10.1098/rspa.2016.0404), retrieved 6 April 2026.

-   Morrison, Zawilski, Hohenkerk and Stephenson, \"Addendum 2020 to 'Measurement of the Earth's rotation: 720 BC to AD 2015'\", Royal Society Proceedings A, 17 Feb 2021,

    <https://royalsocietypublishing.org/rspa/article/477/2246/20200776/82346/Addendum-2020-to-Measurement-of-the-Earth-s> (retrieved 18 October 2026)

-   For a comprehensive collection of publications and formulae, see R.H. van Gent at\
    <https://webspace.science.uu.nl/~gent0113/deltat/deltat_modern.htm>, retrieved 6 April 2026.


# 7 Programming Environment

The Swiss Ephemeris is a library written in portable C. The same code can be used for creation of Windows DLLs and link libraries. All data files are fully portable between different hardware architectures.

## 7.1 Source code and data files

The source code, the documentation and the compressed ephemeris files are maintained in the public GitHub repositories <https://github.com/aloistr/swisseph3> (Swiss Ephemeris 3) and <https://github.com/aloistr/swisseph> (Swiss Ephemeris 2). The readme file in the repository describes what can be downloaded and from where.

The library contains a built-in ephemeris for the years 1200 CE to 2400 CE (the files sepl_12.se3 and sepl_18.se3). For the whole time range of DE441, install the 51 ephemeris files sepl\*.se3, which cover 600 years each (see chapter 2).

## 7.2 Programming interface and test programs

All functions of the library are described in the programmer's documentation "Swiss Ephemeris 3 - Programming interface" (swephprg).

The test program swetest computes positions and many other results from the command line; its source code [swetest.c]{.file} and the small sample programs [swemini.c]{.file} and [swectx.c]{.file} (contexts) are part of the source code. A Linux (x86-64) version of swetest can be downloaded from <https://github.com/aloistr/swisseph3/tree/main/bin>, a Windows version (swetest.exe, with swedll64.dll) from <https://github.com/aloistr/swisseph3/tree/main/windows>, and an online version is found at <https://www.astro.com/swisseph/swetest.htm>.

## 7.3 State, threads and contexts

Between two calls, the library keeps data that later calls use: the settings (e.g. the ephemeris path, the geographic position of the observer, the sidereal mode), the open ephemeris files, and some results of earlier calls. Together these data are called the state of the library. Every thread of a program has its own state, so several threads can compute at the same time, each with its own settings.

Since release 3.01.00 a program can also create further states, called contexts, e.g. one for each observer or sidereal mode, and pass them to the context functions swe_ctx_X(). Programs that do not use contexts need no change. See chapter 20 "Contexts" of the programmer's documentation; the sample program [swectx.c]{.file} shows their use.

## 7.4 Windows

The folder windows of the repository, <https://github.com/aloistr/swisseph3/tree/main/windows>, contains the DLLs swedll32.dll and swedll64.dll with their import libraries, the programs swetest.exe and swevents.exe (64 bit), the sample program swewin32.exe (32 bit) with its source code, and declarations of the DLL functions for Visual Basic and VBA. The DLLs have the same names and export the same functions as the DLLs of release 2.10.04 and, since 3.01.00, the context functions. Like those, they are built with clang-cl, the clang compiler with the command-line options of Microsoft's compiler, and lld-link, the LLVM linker for Windows programs.

## 7.5 Mailing list

For more information, please check the archive of the Swiss Ephemeris mailing list, by topic or by message:

<https://groups.io/g/swisseph/topics>

<https://groups.io/g/swisseph/messages>

#appendices 8 Appendices {#appendices}

#a.-the-gravity-deflection-for-a-planet-passing-behind-the-sun 8.1 A. The gravity deflection for a planet passing behind the Sun {#a.-the-gravity-deflection-for-a-planet-passing-behind-the-sun}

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

#b.-asteroid-names-and-numbers 8.2 B. Asteroid names and numbers {#b.-asteroid-names-and-numbers}

An asteroid is selected by its catalogue number, which is given by the Minor Planet Center (MPC) of the IAU. In the programming interface, the body number is `SE_AST_OFFSET` (10000) plus the catalogue number; for example, 433 Eros is body 10433. In swetest, an asteroid is selected with -ps and -xs followed by its number, e.g. -ps -xs433 for Eros.

Lists of the asteroid names with their numbers:

-   The file [seasnam.txt]{.file} in the ephemeris directory contains the numbers and names of all named asteroids. [swe_calc()]{.fn} takes the asteroid names from this file. It can be updated from the list of the Minor Planet Center (see the programmer's documentation).

-   Minor Planet Center, list of named asteroids: <https://www.minorplanetcenter.net/iau/lists/MPNames.html>

-   Astrodienst, alphabetical lists of the named asteroids with their numbers: <https://www.astro.com/swisseph/astlist_e.htm>

On www.astro.com, asteroids can also be selected by name in the Extended Chart Selection (Additional objects), from a list of about 26500 asteroids named officially by the IAU, which is updated periodically from the list of the Minor Planet Center.

Which asteroid files are available, and how they were computed, is described in section [Asteroids](#asteroids).

#c.-how-to-compare-the-swiss-ephemeris-with-ephemerides-of-the-jpl-horizons-system 8.3 C. How to Compare the Swiss Ephemeris with Ephemerides of the JPL Horizons System {#c.-how-to-compare-the-swiss-ephemeris-with-ephemerides-of-the-jpl-horizons-system}

Time and again people complain that they find serious differences between the Swiss Ephemeris and JPL Horizons.

Comparing the Swiss Ephemeris with output from JPL Horizons is unfortunately not trivial. In the following, examples are given how you could proceed to arrive at “identical” positions. All numbers given below are from tests made in November 2026 with Swiss Ephemeris 3.00.00. For all tests of this appendix, the output of swetest of Swiss Ephemeris 3 is identical to that of version 2.10.04.

*(Moved from section 2.1.2, 25-nov-26.)*

### 8.3.1 Swiss Ephemeris and JPL Horizons System of NASA

The Swiss Ephemeris can reproduc **astrometric planetary positions ICRF/J2000** of the JPL Horizons System precisely. However, there is a constant offset of about 53 mas (milli-arcseconds) in RA with **apparent positions**. The same deviations also occur if Horizons is compared with the example calculations given in the Astronomical Almanac.

With ephemerides relative to the equinox of date, Horizons uses a different reference ecliptic than Astronomical Almanac and the Swiss Ephemeris. It follows IERS Conventions 1996 (p. 22), which recommend the old precession model IAU 1976 (Lieske) and nutation IAU 1980 (Wahr). On the other hand, the Astronomical Almanac and the Swiss Ephemeris follow IERS Conventions 2003 and 2010 with more recent precession and nutation models. As a result of the different reference ecliptics used, there is the mentioned constant offset of 53 mas in RA between Horizons and the Swiss Ephemeris.

It should be understood that these differences in apparent ephemerides are not the result of an error on the side of the Swiss Ephemeris and much less on the side of Horizons. Both systems are valid. According to private communication with Jon Giorgini (5 April 2021), there are also (low-priority) plans to implement the more recent conventions in Horizons *as an option*. With this option, the 53 mas-difference should disappear and the remaining error of about 1 mas will be due to free core nutation, which is considered by Horizons, but not by the Swiss Ephemeris.

With the JPL file [de441.eph]{.file}, the Swiss Ephemeris can reproduce Horizons positions (swetest option -jplhora), with input time in TT and, from version 3.00 on, also in UT. With the compressed files sepl\*.se3 the Horizons mode is ignored with a warning; these files reproduce the positions of the JPL file on average within 0.2 mas; even the largest deviations are only 1.2 mas, for the Moon 1.7 mas (see "Precision of the compressed ephemeris").

More information on this and technical details are found in the programmer's documentation and in the source code in file swephlib.h.

IERS Conventions 1996, 2003, and 2010 can be read or downloaded from here:

<http://www.iers.org/IERS/EN/DataProducts/Conventions/conventions.html> (retrieved 6 April 2026)

Many thanks to Jon Giorgini, developer of the Horizons System, for explaining us the methods used at JPL.

### 8.3.2 What you need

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

### 8.3.3 Test 1: Astrometric positions, ICRF/J2000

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

### 8.3.4 Test 2: Apparent positions in ICRF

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

### 8.3.5 Test 3: Apparent positions, true equinox of date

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

### 8.3.6 Test 4: Heliocentric positions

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


### 8.3.7 Test 5: Ephemerides before 1962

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

### 8.3.8 Test 6: Jupiter versus Jupiter barycentre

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

### 8.3.9 Test 7: Jupiter’s centre of body

Since Swiss Ephemeris version 2.10 (Nov. 2020), the centre of Jupiter’s body can also be calculated. The Horizons request and data are those of target 599 in test 6.

swetest:

    swetest -bj2457686.5 -n3 -s1 -p5 -cob -jplhora -ejplde441.eph -fTadlb -ep -head
    25.10.2016  189.39698285700 -2.83794548367  189.74974948068  1.11320977361
    26.10.2016  189.58872260017 -2.91826566233  189.95744511760  1.11446074900
    27.10.2016  189.77992549427 -2.99825660142  190.16450621981  1.11574853197

The same output can also be generated with -pv -xv9599 instead of -p5 -cob. Compared with Horizons target 599, the difference is 0.24 to 0.48 mas.

Important: All hitherto ephemerides and astrology softwares provide only the barycentre of the Jupiter system, i.e. the centre of mass of Jupiter together with all its moons, not the centre of Jupiter’s body or the real planet.

Software developers who want to implement centres of body have to know that the performance of this calculation is not as good as with the barycentres. Moreover, the time range is limited by the files: for Jupiter (sat/sepm9599.se1) from 27 Dec 1799 to 30 Dec 2199.

### 8.3.10 Test 8: Geocentric position of a planetary moon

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

### 8.3.11 Test 9: Planetocentric position of a planetary moon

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

### 8.3.12 Test 10: Topocentric position of a planet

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

### 8.3.13 On the Actual Accuracy of JPL Ephemerides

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

#d.-how-to-compare-the-swiss-ephemeris-with-ephemerides-of-the-astronomical-almanac-apparent-positions 8.4 D. How to compare the Swiss Ephemeris with Ephemerides of the Astronomical Almanac (apparent positions) {#d.-how-to-compare-the-swiss-ephemeris-with-ephemerides-of-the-astronomical-almanac-apparent-positions}

*(Moved from section 2.1.2, 25-nov-26.)*

### 8.4.1 Swiss Ephemeris and the Astronomical Almanac

The JPL ephemeris files contain barycentric equatorial cartesian positions relative to the equinox 2000/ICRS. These are converted to apparent geocentric ecliptical positions relative to the true equinox of date. SE does this using the algorithms and constants of the Astronomical Almanac as described in the "Explanatory Supplement to the Astronomical Almanac" (1992). We also implemented the IERS Conventions 2010 and more recent models of precession, nutation, and Delta T.

Using the Swiss Ephemeris, it is possible to reproduce the planetary and lunar tables given in the Astronomical Almanac to the last digit. However, you have to make sure that both the AA edition and the Swiss Ephemeris version you are using are recent, because the astronomical models of both have been updated several times over the last 20 years.

#test-1-astronomical-almanac-online 8.4.2 Test 1: Astronomical Almanac online {#test-1-astronomical-almanac-online}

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

#test-2-astronomical-almanac-printed 8.4.3 Test 2: Astronomical Almanac printed {#test-2-astronomical-almanac-printed}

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

#e.-how-to-compare-the-swiss-ephemeris-lahiri-ayanamsha-with-indian-astronomical-ephemeris-iae 8.5 E. How to compare the Swiss Ephemeris Lahiri Ayanamsha with *Indian Astronomical Ephemeris* (IAE) {#e.-how-to-compare-the-swiss-ephemeris-lahiri-ayanamsha-with-indian-astronomical-ephemeris-iae}

### Problems {-}

The ayanamsha values and explanations given in *Indian Astronomical Ephemeris* are confusing, and older issues are hard to get. In May 2020, Dieter Koch asked the publisher of IAE, the *Positional Astronomy Centre (PAC)* in Kolkata, for precise information. On 29 June 2020, L.M. Jyoti of PAC replied: the questions were not answered in detail, but he confirmed the correctness of the findings below. Two questions remain open:

1. Which precession model is used? IAE 1989, p. 525, says that Newcomb's precession was discontinued from 1985 on and replaced by IAU 1976 (Lieske). IAE 2019, p. 445, describes both the IAU 1976 model and the IAU 2000A model, without saying which one is used.

2. Which initial value is used? Originally, Lahiri ayanamsha was 23°15'00" on 21 March 1956, 0:00 ET. IAE 1989, p. 556, footnote: "According to new determination of the location of equinox this initial value has been revised to 23°15'00.658" and used in computing the mean ayanamsha with effect from 1985". But IAE 2019, p. 385, gives exactly 23°15'00" for this date. One cannot be mean and the other true, because nutation on that date was over 16".

### True ayanamshas in IAE {-}

IAE 2019, p. 427, gives true ayanamshas for 2019 and part of 2020, with a precision of 0.1". They can be reproduced very precisely if the initial value 23°15'00.658" is taken as true (not mean) ayanamsha, with precession IAU 1976 (Lieske) and nutation 1980 (Wahr):

    swetest -b1.1.2019 -ut0 -pb -sid1 -sidbit8192 -fTL -s3 -n130

The parameter -sidbit8192 makes the program use this ayanamsha's original precession model, IAU 1976. It is a test option only; see the warning at the end of this appendix.

![](swisseph3/media/image34.png){width="2.325in" height="3.338888888888889in"}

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

![](swisseph3/media/image35.png){width="2.1944444444444446in" height="3.35625in"}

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

![](swisseph3/media/image36.png)

On p. 445, it gives the following mean ayanamshas:

![](swisseph3/media/image37.jpeg)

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

![](swisseph3/media/image38.png)

    swetest -b21.3.1956 -p -sid46 -sidbit8192
    TT: 2435553.500000000 ayanamsa = 23°15' 0.0000 (Lahiri ICRC)

For the 1st of Phalguna = 20 February 1959 it gives 23°17'16":

    swetest -b20.2.1959 -p -sid46 -sidbit8192
    TT: 2436619.500000000 ayanamsa = 23°17'15.9648 (Lahiri ICRC)

*Rashtriya Panchang* of 1961, with the same ayanamsha, gives 23°18'47" for the 1^st^ of Caitra = 22 March 1961:

![](swisseph3/media/image39.png)

    swetest -b22.3.1961 -p -sid46 -sidbit8192
    TT: 2437380.500000000 ayanamsa = 23°18'47.3511 (Lahiri ICRC)

*Rashtriya Panchang* of 2019, 1^st^ of Caitra = 22 March 2019:

![](swisseph3/media/image40.png)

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

## 8.6 F. Ayanamshas: traditions and definitions

*(Moved from section 2.8, 25-nov-26.)*

#apf-babylonian 8.6.1 The Babylonian tradition and the Fagan/Bradley ayanamsha {#apf-babylonian}

There have been several attempts to calculate the zero point of the Babylonian ecliptic from cuneiform lunar and planetary tablets. Positions were given relative to some siderealy fixed reference point. The main problem in fixing the zero point is the inaccuracy of ancient observations. Around 1900 F.X. Kugler found that the Babylonian star positions fell into three groups:

9-11) Kugler ayanamshas:

9) ayanamsha = -5°40´, t0 = -100

10\) ayanamsha = -4°16´, t0 = -100 Spica at 29 vi 26

11\) ayanamsha = -3°25´, t0 = -100

In 1958, Peter Huber reviewed the topic in the light of new material and found:

12\) Huber ayanamsha:

ayanamsha = -4°28´ +/- 20´, t0 = --100 Spica at 29 vi 07'59"

The standard deviation was 1°08'.

(**Note**, this ayanamsha was corrected with SE version 2.05. A wrong value of -4°34' had been taken over from Mercier, "Studies on the Transmission of Medieval Mathematical Astronomy", IIb, p. 49.)

In 1977 Raymond Mercier noted that the zero point might have been defined as the ecliptic point that culminated simultaneously with the star eta Piscium (Al Pherg). For this possibility, we compute:

13\) Eta Piscium ayanamsha:

ayanamsha = -5°04'46", t0 = --129 Spica at 29 vi 21

Around 1950, Cyril Fagan, the founder of the modern western sidereal astrology, reintroduced the old Babylonian zodiac into astrology, placing the fixed star Spica near 29°00 Virgo. As a result of "rigorous statistical investigation" (astrological!) of solar and lunar ingress charts, Donald Bradley decided that the sidereal longitude of the vernal point had to be computed from Spica at 29 vi 06\'05\" disregarding its proper motion. Fagan and Bradley defined their \"synetic vernal point\" as:

0\) Fagan/Bradley ayanamsha:

ayanamsha = 24°02'31.36" for 1 Jan. 1950 with Spica at 29 vi 06\'05\" (without aberration)

(For the year --100, this ayanamsha places Spica at 29 vi 07'32".)

The difference between P. Huber's zodiac and the Fagan/Bradley ayanamsha is smaller than 1'.

According to a text by Fagan (found on the internet), Bradley \"once opined in print prior to \"New Tool\" that it made more sense to consider Aldebaran and Antares, at 15 degrees of their respective signs, as prime fiducials than it did to use Spica at 29 Virgo\". Such statements raise the question if the sidereal zodiac ought to be tied up to one of those stars.

For this possibility, Swiss Ephemeris gives an Aldebaran ayanamsha:

14\) Aldebaran-Antares ayanamsha:

ayanamsha with Aldebaran at 15 ta 00'00" and Antares at 15 sc 00'17" around the year --100.

The difference between this ayanamsha and the Fagan/Bradley one is 1'06".

In 2010, the astronomy historian John P. Britton made another investigation in cuneiform astronomical tablets and corrected Huber's by a 7 arc minutes.

38\) Britton ayanamsha:

ayanamsha = -3.2° +- 0.09° (= 5'24"); t0 = 1 Jan. 0 Spica at 29 vi 14'58".

(For the year -100, this ayanamsha places Spica at 29 vi 15'02".)

This ayanamsha deviates from the Fagan/Bradley aynamsa by 7 arc min.

Sources:

-   Raymond Mercier, "Studies in the Medieval Conception of Precession", in \'Archives Internationales d\'Histoire des Sciences\', (1976) 26:197-220 (part I), and (1977) 27:33-71 (part II);

-   Cyril Fagan and Brigadier R.C. Firebrace, -Primer of Sidereal Astrology, Isabella, MO, USA 1971;

-   P. Huber, „Über den Nullpunkt der babylonischen Ekliptik", in: Centaurus 1958, 5, pp. 192-208;

-   John P. Britton, \"Studies in Babylonian lunar theory: part III. The introduction of the uniform zodiac\", in Arch. Hist. Exact. Sci. (2010)64:617-663, p. 630.

42\) Vettius Valens ayanamsha:

ayanamsha = 2.9422°; t0 = 1 Jan. 150

The ayanamsha used by Greek astrologers in late antiquity does not have a clear-cut definition. However, from extant charts it is known that the ayanamsha was about -3° in the year 150 CE. This ayanamsha is derived from Vettius Valens' (2nd century CE) lunar positions, according to:

-   James H. Holden, "The Classical Zodiac", in: AFA Journal of Research, vol. 7, no. 2 1995, p. 12.

#apf-hipparchan 8.6.2 The Hipparchan tradition {#apf-hipparchan}

Raymond Mercier has shown that all of the ancient Greek and the medieval Arabic astronomical works located the zero point of the ecliptic somewhere between 10 and 22 arc minutes east of the star zeta Piscium. He is of the opinion that this definition goes back to the great Greek astronomer Hipparchus.

Mercier points out that according to Hipparchus' star catalogue, the stars alpha Arietis, beta Arietis, zeta Piscium, and Spica are in a very precise alignment on a great circle which goes through that zero point near zeta Piscium. Moreover, this great circle was identical with the horizon once a day at Hipparchus' geographical latitude of 36°. In other words, the zero point rose at the same time when the three mentioned stars in Aries and Pisces rose and when Spica set.

This would of course be a nice definition for the zero point, but unfortunately the stars were not really in such precise alignment. They were only assumed to be so.

Mercier gives the following ayanamshas for Hipparchus and Ptolemy (who used the same star catalogue as Hipparchus):

15\) Hipparchus ayanamsha:

ayanamsha = -9°20' 27 June --128 (jd 1674484) zePsc 29pi33'49" Hipparchus

(According to Mercier's calculations, the Hipparchan zero point should have been between 12 and 22 arc min east of zePsc, but the Hipparchan ayanamsha, as given by Mercier, has actually the zero point 26' east of zePsc. This comes from the fact that Mercier refers to the Hipparchan position of zeta Piscium, which was at least rounded to 10', if correct at all.)

Using the information that Aries rose when Spica set at a geographical latitude of 36 degrees, the precise ayanamsha would be -8°58'13" for 27 June --128 (jd 1674484) and zePsc would be found at 29pi12', which is too far from the place where it ought to be.

Mercier also discusses the old Indian precession models and zodiac point definitions. He notes that, in the Sûryasiddhânta, the star zeta Piscium (in Sanskrit Revatî) has almost the same position as in the Greek sidereal zodiac, i.e. 29°50' in Pisces. On the other hand, however, Spica (in Sanskrit Citrâ) is given the longitude 30° Virgo. Unfortunately, these positions of Revatî and Citrâ/Spica are incompatible; either Spica or Revatî must be considered wrong.

Moreover, if the precession model of the Sûryasiddânta is used to compute an ayanamsha for the date of Hipparchus, it will turn out to be --9°14'01", which is very close to the Hipparchan value. The same calculation can be done with the Âryasiddânta (another ancient Indian astronomy work), and the ayanamsha for Hipparchos' date will be --9°14'55". For the Siddânta Shiromani (again another such work) the zero point turns out to be Revatî itself. By the way, this is also the zero point chosen by Copernicus! So, there is an astonishing agreement between Indian and Western traditions!

The same zero point near the star Revatî is also used by the so-called Ushâ-Shashî ayanamsha. It differs from the Hipparchan one by only 11 arc minutes.

4\) Usha-Shashi ayanamsha:

ayanamsha = 18°39'39.46 1 Jan. 1900

zePsc (Revatî) 29pi50' (today), 29pi45' (Hipparchus' epoch)

The Greek-Arabic-Hindu ayanamsha was zero around 560 CE. The tropical and the sidereal zero points were at exactly the same place.

In the year 556, under the Sassanian ruler Khusrau Anûshirwân, the astronomers of Persia met to correct their astronomical tables, the so-called Zîj al-Shâh. These tables are no longer extant, but they were the basis of later Arabic tables, the ones of al-Khwârizmî and the Toledan tables.

One of the most important cycles in Persian astronomy/astrology was the synodic cycle of Jupiter, which started and ended with the conjunctions of Jupiter with the Sun. This cycle happened to end in the year 564, and the conjunction of Jupiter with the Sun took place only one day after the spring equinox. And the spring equinox took place precisely 10 arcmin east of zePsc. This may be a mere coincidence from a present-day astronomical point of view, but for scientists of those days this was the moment to redefine all astronomical data.

Mercier also shows that in the precession (trepidation) model used in that time and in other models used later by Arabic astronomers, precession was considered to be a phenomenon connected with "the movement of Jupiter, the calendar marker of the night sky, in its relation to the Sun, the time keeper of the daily sky". Such theories were of course wrong from a modern point of view, but they show how important that date was considered to be.

After the Sassanian reform of astronomical tables, we have a new definition of the Greek-Arabic-Hindu sidereal zodiac (this is not explicitly stated by Mercier, though):

16\) Sassanian ayanamsha:

ayanamsha = 0 18 Mar 564, 7:53:23 UT (jd /ET 1927135.8747793) Sassanian zePsc 29pi49\'59\"

The same zero point then reappears with a precision of 1' in the Toledan tables, the Khwârizmian tables, the Sûrya Siddhânta, and the Ushâ-Shashî ayanamsha.

Sources:

-   Raymond Mercier, "Studies in the Medieval Conception of Precession", in Archives Internationales d\'Histoire des Sciences, (1976) 26:197-220 (part I), and (1977) 27:33-71 (part II)

#apf-surya 8.6.3 Suryasiddhanta and Aryabhata {#apf-surya}

The explanations given above are mainly taken from the article by Mercier. However, it is possible to derive ayanamshas from ancient Indian works themselves.

The planetary theory of the main work of ancient Indian astronomy, the Suryasiddhanta, uses the so-called Kaliyuga era as its zero point, i.e. the 18th February 3102 BCE, 0:00 local time at Ujjain, which is at geographic longitude of 75.7684565 east (Mahakala temple). This era is henceforth called "K0s". This is also the zero date for the planetary theory of the ancient Indian astronomer Aryabhata, with the only difference that he reckons from Sunrise of the same date instead of midnight. We call this Aryabhatan Kaliyuga era "K0a".

Aryabhata mentioned that he was 23 years old when exactly 3600 years had elapsed since the beginning of the Kaliyuga era. If 3600 years with a year length as defined by the Aryabhata are counted from K0a, we arrive at the 21st March, 499 CE, 6:56:55.57 UT. At this point of time, the mean Sun is assumed to have returned to the beginning of the sidereal zodiac, and we can try to derive an ayanamsha from this information. There are two possible solutions, though:

1.  We can find the place of the mean Sun at that time using modern astronomical algorithms and define this point as the beginning of the sidereal zodiac.

2.  Since Aryabhata believed that the zodiac began at the vernal point, we can take the vernal point of this date as the zero point.

The same calculations can be done based on K0s and the year length of the Suryasiddhanta. The resulting date of Kali 3600 is the same day but about half an hour later: 7:30:31.57 UT.

Algorithms for the mean Sun were taken from: Simon et alii, "Numerical expressions for precession formulae and mean elements for the Moon and the planets", in: Astron. Astrophys. 282,663-683 (1994).

21-22) Suryasiddhanta/equinox ayanamshas with zero year 499 CE

21\) ayanamsha = 0 21 Mar 499, 7:30:31.57 UT = 12:33:36 LMT at Ujjain, 75.7684565 E

> Based on Suryasiddhanta: ingress of mean Sun into Aries at point of mean equinox of date.

22\) ayanamsha = -0.21463395

> Based on Suryasiddhanta again, but assuming ingress of mean Sun into Aries at true position of mean Sun at the same epoch.

23-24) Aryabhata/equinox ayanamshas with zero year 499 CE

23\) ayanamsha = 0 21 Mar 499, 6:56:55.57 UT = 12 LMT, local noon at Ujjain, 75.7684565 E.

> Based on Aryabhata, ingress of mean Sun into Aries at point of mean equinox of date.

24\) ayanamsha = -0.23763238

> Based on Aryabhata again, but assuming ingress of mean Sun into Aries at true position of mean Sun at the same epoch.

According to Govindasvamin (850 n. Chr.), Aryabhata and his disciples taught that the vernal point was at the beginning of sidereal Aries in the year 522 CE (= Shaka 444). This tradition probably goes back to an erroneous interpretation of Aryabhata\'s above-mentioned statement that he was 23 years old when 3600 had elapsed after the beginning of the Kaliyuga. For the sake of completeness, we therefore add the following ayanamsha:

37\) Aryabhata/equinox ayanamsha with zero year 522 CE

ayanamsha = 0 21.3.522, 5:46:44 UT

Ayanamshas can also be derived from star positions given in the Suryasiddhanta. E.g., it states that the star Revati/zeta Piscium is at polar ecliptic longitude 359°50'.

25\) Ayanamsha having Revati/zeta Piscium at polar longitude 359°50' in 499 CE

ayanamsha = -0.79167046 21 Mar 499, 7:30:31.57 UT = noon at Ujjain, 75.7684565 E.

Revati/zePsc at polar ecliptic longitude 359°50'

28\) True Revati ayanamsha

Revati/zePsc is always exactly at longitude 359°50' (not polar!).

(Note, this was incorrectly implemented in SE 2.00 -- SE 2.04. The Position of Revati was 0°. Only from SE 2.05 on, this ayanamsha is correct.)

Unfortunately, other star positions given in Suryasiddhanta are not compatible with the one of Revati. In particular the star Spica/Citra, which is stated to be at 180° exactly, has been used to create another bunch of ayanamshas (see next chapter).

Siddhantas usually assume the star Pushya (delta Cancri = Asellus Australis) at 106°. PVR Narasimha Rao believes this star to be the best anchor point for a sidereal zodiac. In the Kalapurusha theory, which assigns zodiac signs to parts of the human body, the sign of Cancer is assigned to the heart, and according to Vedic spiritual literature, the root of human existence is in the heart. Mr. Narasimha Rao therefore proposed the following ayanamsha:

29\) True Pushya paksha ayanamsha

Pushya/deCnC is always exactly at longitude 106°.

Sources:

-   Surya-Siddhanta: A Text Book of Hindu Astronomy by Ebenezer Burgess, ed. Phanindralal Gangooly (1989/1997) with a 45-page commentary by P. C. Sengupta (1935).

-   D. Pingree, \"Precession and Trepidation in Indian Astronomy\", in JHA iii (1972), pp. 28f.

#apf-spica 8.6.4 The Spica/Citra tradition and the Lahiri ayanamsha {#apf-spica}

For instructions how to reproduce ayanamsha values given in *Indian Astronomical Ephemeris* (IAE), *Indian Ephemeris and Nautical Almanac* (IENA), *Rashtriya Panchang*, and the Report of the *Indian Calendar Reform Committee* (ICRC), please read Appendix E of this documentation.

1\) Lahiri ayanamsha (according to IAE 1985, our standard Lahiri ayanamsha):

ayanamsha = 23°15\' 00.658\" 21 March 1956, 0:00 TDT Lahiri, Spica (2000) 179°58\'58"

46\) Lahiri ayanamsha (according to ICRC, and pre-1985 IAE and IENA):

ayanamsha = 23°15\' 00.0\" 21 March 1956, 0:00 TDT Lahiri, Spica (2000) 179°58\'59"

The "Lahiri ayanamsha" was introduced by the *Indian Calendar Reform Committee* (ICRC) on the occasion of the Indian calendar reform in 1955, when the ayanamsha based on the star Spica/Citra was declared the Indian standard. It was used henceforth not only in astrology but also for sidereal ephemerides and calendars published in India. However, the idea that the zodiac should be oriented towards the star Spica (Citra in Sanskrti) is older. The Indian astronomy historian S. B. Dixit (also written Dikshit) in his important work *History of Indian Astronomy* (= *Bharatiya Jyotih Shastra*) in 1896 arrived at the conclusion that, given the prominence that Vedic religion gave to the cardinal points of the tropical year, the Indian calendar should be reformed and no longer be calculated relative to the sidereal, but to the tropical zodiac. However, if such a reform could not be brought about due to the rigid conservatism of contemporary Vedic culture, then the ayanamsha should be chosen in such a way that the sidereal zero point would be in opposition to Spica. In this way, it would be in accordance with Grahalaghava, a work by the 16th century astronomer Ganeśa Daivajña which was still in use in the 20th century among Indian calendar makers. (*History of Indian Astronomy*, Part II, p. 323ff.).

Moreover, the Suryasiddhanta, the "standard work" of ancient Hindu astronomy, which was written in the first centuries CE, already placed Spica/Citra at 180°. Unfortunately, this statement is in contradiction with the positions of other stars, in particular with zeta Piscium/Revati at 359°50', which has caused a lot of confusion.

The ayanamsha based on the star Spica/Citra became known as "Lahiri ayanamsha". It was named after the Calcuttan astronomer and astrologer Nirmala Chandra Lahiri (1906-1980), who was a member of the Calendar Reform Committee that in 1955 made it the standard for Hindu sidereal calendars.

The committee decreed that the ayanamsha had the value 23°15\' 00\" on the 21 March 1956, 0:00 Ephemeris Time. It became the basis of ayanamsha values given in *Indian Ephemeris and Nautical Almanac (IENA)*, in *Indian Astronomical Ephemeris (IAE)*, as well as for the *Rashtriya Panchang* ("National Calendar/Almanac"). Although not explicitly mentioned, this ayanamsha value is *true, not mean*, as can be concluded from the values given in the 5-year calendar that is included in the Report of the ICRC.

(Side note concerning the decisions of the ICRC, in the words of Vishvas Vasuki in the Bharatiyavidvatparishat forum: "The committee created a civil solar calendar (equinox to equinox), a religious solar calendar based on a fixed ayanAMsha (=deviation from equinoctial colure) (23° 15') to prevent further drift from seasons, a religious lunar calendar closely tied to the religious solar calendar, an asterism tracking variable ayanAMsha (23°15'0", with annual correction) for the nakShatra wheel. The reason for standardizing religious calendars was to be able to determine office holidays.")

The definition of the ayanamsha was corrected in *Indian Astronomical Ephemeris* 1985 (see 1989, page 556, footnote):

\"According to new determination of the location of equinox this initial value has been revised to 23°15\'00.658\" and used in computing the mean ayanamsha with effect from 1985\'.\"

Exact information about the reasons for this change is unfortunately not given or is hard to get hold of. The mention of "mean ayanamsha" is misleading, though. Again, the value 23°15\'00.658\" is true ayanamsha, i.e. it includes nutation and is relative to the true equinox of date. This must be concluded, at least, from true ayanamsha values published in yearly editions of the *Indian Astronomical Ephemeris (IAE)*.

For a comparison of Lahiri ayanamsa values and sidereal ephemerides with values given in *Indian Astronomical Ephemeris*, see Appendix E.

43\) Lahiri (1940) ayanamsha:

ayanamsha = 22°26\'45.50\" J1900.0 = 31 Dec. 1899, 12:00 TT Spica (2000) at 179°59\'52\"

In 1940, however, Lahiri had published a different Citra ayanamsha in his Bengali book *Panchanga Darpan*. Here, the value of "mean ayanamsha" is given as 22°26'45.50" in 1900, whereas the official value for the same date is 22°27'38". With the standard Lahiri ayanamsha, the position of Spica is "wrong", i.e. it deviates from 180° by about an arc minute, whereas with this other ayanamsha it is almost exact. Lahiri obviously wanted to place the star exactly at 180° for current years. The standard Lahiri position of Spica is 179°59'04 in the year 2000, and 179°59'08 in 1900. According to the definition given in *Panchanga Darpan*, however calculated with rigorous precession algorithms, the position of Spica in 2000 was 179°59\'52".

The same book (*Panchanga Darpan*) was reprinted in 1967 and 1985, thus long after the standard definition of the Lahiri ayanamsha had been published by the Calendar Reform Committee. Thus, apparently, still considered this his definition of ayanamsha more correct than the one chosen by the ICRC.

44\) Lahiri (1972, vernal equinox 285) ayanamsha:

ayanamsha = 0° 22 March 285 17:54:02 TT (Lahiri original: 17:48 ET) Spica (2000) at 179°58\'35"

> **mean** Sun's ingress in Aries (using formulae from Simon et alii (1994))
>
> (**true** Sun's ingress was on 20 March 19:18:33 TT)

In his "Tables of the Sun", p. IX, however, which appeared in 1972, Lahiri again gave a different definition of his ayanamsha:

"For this purpose, the star *Spica* (α Virginis) has been assigned a *Nirayaṇa* (i.e. sidereal; D.K.) longitude of 180°. But as the star has got proper motion, it cannot indicate a fixed initial point for all times, even when a fixed value of longitude is assigned to it. It has therefore been considered expedient to adopt the vernal equinoctial point of any specified date for this purpose. The mean equinoctial point of the mean vernal equinox day of 285 A.D., which occurred on March 22, 17^h^ 48^m^ Ephemeris time or 15^h^ 57^m^ U.T. of that year, has accordingly been adopted as the fixed initial point of the Sidereal or Indian *Nirayaṇa* system of Astronomy."

Exactly the same initial date, however in Indian Standard Time, he gave in 1980, in the preface of his *Indian Ephemeris*. However, the star Spica/Citra still does play an important part:

\"The initial point of this nirayana or sidereal zodiac was the same as the equinoctial point \... of the vernal equinox day of 285 A.D., the mean equinox of the year occurring on Sunday March 22, 21h 27m I S.T. At that time both the sayana (= tropical, D.K.) and the nirayana (= sidereal) longitudes of the star Citra (Spica) were the same as 180°00\'03\", and the longitude of the Mean Moon was 351°67 and of Mean Sun 360°00. It was thus a mean new-moon day also.\"

Thus, Lahiri actually wanted to base his ayanamsha on the mean equinox of a \"zero ayanamsha year\". I.e. the zero date of his ayanamsha should be the moment when the \*mean\* Sun was at zero aries tropically (mean equinox of date). Moreover, he wanted to have a mean new-moon on the same day also and the star Citra/Spica at tropical 0° Libra/Tula exactly. (For testing, such an ayanamsha was added to the Swiss Ephemeris as ayanamsha No. 44.)

However, then Lahiri continues:

\"Due to proper motion of the star, the nirayana longitude of Spica has however diminished by 65\" during the period of 1695 years from 285 A.D. and now 179°58\'58\" according to the above ayanamsa system.\"

And:

\"The *Indian Astronomical Ephemeris* of the Government of India has adopted, on the basis of the recommendations of the *Calendar Reform Committee*, a value of ayanamsa which is less by only 5.8\" than the above.\"

Apparently, this difference was small enough for him so that he considered it insignificant and, \"for the sake of uniformity\", took over the standard ayanamsha recommended by the CRC. The ayanamsha values and sidereal positions of the Sun and the Moon which he gives in his ephemeris are in perfect agreement with the standard ayanamsha, not with the above-given definition.

As to the 5.8\" difference, it must be added that it is only found with the Newcomb precession model. If a modern standard model like IAU2006 or Vondrák is used, then the difference amounts to 23\".

In "Tables of the Sun", Lahiri derives an ayanamsha value of 22°27'43.5" for "1900, Jan. 0 (= 31 Dec. 1899; D.K.), 19^h^ 31^m^ ET". Using a version of swetest which calculates uses Newcomb precession (the formulation of Kinoshita 1975), the following ayanamsha results for the same date:

    swetest -b31.12.1899 -t19:31 -p -nonut -p0 -sid44 -sidbit4096
    22°27'44.02069.

However, since Lahiri considered his zero date as essential to his ayanamsha, the Swiss Ephemeris calculates it using the modern precession model Vondrák 2011, which for the same date provides the value 22°28\' 0.90375.

From all this, it is obvious that there are several "Lahiri ayanamshas", and the standard Lahiri ayanamsha which was adopted by the ICRC is not exactly what he had intended.

26\) Ayanamsha having Spica/Citra at polar longitude 180° in 499 CE

ayanamsha = 2.11070444 21 Mar 499, 7:30:31.57 UT = noon at Ujjain, 75.7684565 E

Spica at polar ecliptic longitude 180° on equinox 499 Spica (2000) 180°50\' 3

As has been stated, the Suryasiddhanta gives the position of Spica/Citra as 180° in **polar** longitude (ecliptic longitude, but projection along meridian lines).

27\) True Chitrapaksha ayanamsha

Spica is always exactly at 180° or 0° Libra in ecliptic longitude (not polar!).

Usually, ayanamshas are defined by an epoch and an initial ayanamsha offset. However, if one wants to make sure that a particular fixed star always remains at a precise position, e. g. Spica at 180°, it does not work this way because the star has some proper motion and is not really fixed relative to a fixed reference frame.

In the year 285, when the star was conjunct the autumnal equinox, its position was 180°00'17 (swetest -b1.1.285 -pf -xfSpica -sid1 -true -bary -head -fTPL -s365 -n2). Only in the year 675 CE, its position was exactly 180°. The motion of the star is partly caused by its proper motion. Another part of its motion is apparent only, due to the so-called planetary precession, which causes very slow changes in the orientation of the ecliptic plane. As can be seen from the description of the other "Lahiri" or Spica-related ayanamshas, non of them has Spica exactly at 180° on 1 Jan. 2000.

The correct procedure, in order to have the star at a constant position, is to calculate the tropical position of Spica for the date and subtract it from the tropical position of the planet.

Many thanks to Vinay Jha, PVR Narasimha Rao, and Avtar Krishen Kaul, and D. Senthilathiban for their help in our attempt to understand this complicated matter.

#apf-kp 8.6.5 Krishnamurti ayanamshas {#apf-kp}

The Swiss Ephemeris also has two ayanamshas named after the Indian astrologer K.S. Krishnamurti (1908-1972). They are very close to the Lahiri ayanamsha, with a difference of only 4 to 5 arcmin. In fact, he says that the difference between his ans Lahiri's ayanamsha is "negligible" (Krishnamurti, *Reader 1*, p. 57), but modern Hindu astrologers won't be happy with an uncertainty of several minutes of arc.

Unfortunately, Krishnamurti did not give very precise information about the definition of his ayanamsha (*Reader 1*, pp. 54-59). He says that the ayanamsha was zero in the year 291 CE, however, he does not give an exact date, which leaves an uncertainty in ayanamsha of 50". D. Senthilathiban assumes, following an old Indian tradition, that Krishnamurti must have had in mind the date of the equinox. Based on this assumption, the Swiss Ephemeris offers an ayanamsha defined as follows:

45\) Krishnamurti/Senthilathiban ayanamsha (derived from zero ayanamsha year 291)

ayanamsha = 0, t0 = 21 March 291 CE, 6:10:29 TT (=4:02:45 UT) Spica at 180° 5\'13

The exact timing was derived using the Swiss Ephemeris and based on the precession theory Vondrák 2011. Senthilathiban gives a slightly different time, 4:09 UT. This difference corresponds to less than 1 milliarcsec in precession and can be neglected. On the other hand, since Senthilathiban prefers to use the IAU standard model IAU 2006, whereas the Swiss Ephemeris uses precession Vondrák, his ayanamsha calculation for the year 2000 differs by about 0.2 arcsec from ours. This difference should be considered negligible, too. Modern calculation of precession will improve in the future, and this will lead to small changes in this ayanamsha, as well. The Vondrák model is particularly good for remote epochs.

In addition to the statement that zero ayanamsha year was 291, Krishnamurti also provides a table of ayanamsha values for the years 1840 to 2001 (*Reader 1*, p. 58). Unfortunately, the above ayanamsha definition based on the equinox of 291 CE does not agree well with this table. It provides values which are about 1 arcmin too high. Since Krishnamurti wrote in a time when the precession model of Newcomb was used, the comparison must of course be done using this precesion model.

A better representation of the table values is given by our other Krishnamurti ayanamsha:

5\) Krishnamurti ayanamsha (derived from his ayanamsha table)

ayanamsha = 22.363889, t0 = 1 Jan 1900, Spica at 180° 4\'52

This ayanamsha was provided by Graham Dawson (astrology program "Solar Fire"), who had taken it over from Robert Hand's program "Nova". We do not know who developed it and using what method. Assuming that the table values refer to 1 January of each year, the agreement is very good, with only a few exceptions. However, it must also be stated that Krishnamurti's table is not plausible for all years. This is obvious for the years 1918-1921 where identical values are repeated in a way that is not possible with a precession rate of about 50" per year.

![](swisseph3/media/image2.png)

The ayanamsha based on the year 291 (No. 45), if calculated using Newcomb precession, is about 54" arcsec higher than the one based on Krishnamurti's tables (No. 5). (With a modern precession it is even 72-73" higher).

Senthilathiban in his book, p. 126ff., proposes a different representation of the Krishnamurti table values, assuming that they are referred to the 13/14 April of each year, i.e. the date of the ingress of the Sun into sidereal Aries. While this assumption is possible, we cannot be certain about it since Krishnamurti himself does not tell us. In addition, the agreement of the two ayanamshas (Krishnamurti table ayanamsha and Krishnamurti/Senthilathiban) becomes even worse, not better.

Sources:

-   Burgess, E., *The Surya Siddanta*. A Text-book of Hindu Astronomy, Delhi, 2000 (MLBD).

-   Dikshit, S(ankara) B(alkrishna), *Bharatiya Jyotish Sastra (History of Indian Astronomy)* (Tr. from Marathi), Govt. of India, 1969, part I & II.

-   Kollerstrom, Nick, „The Star Zodiac of Antiquity", in: *Culture & Cosmos*, Vol. 1, No.2, 1997).

-   Lahiri, N. C., *Panchanga Darpan* (in Bengali), Calcutta, 1967 (Astro Research Bureau).

-   Lahiri, N. C., *Tables of the Sun*, Calcutta, 1952 (Astro Research Bureau).

-   Saha, M. N., and Lahiri, N. C., *Report of the Calendar Reform Committee*, C.S.I.R., New Delhi, 1955.

-   The *Indian Astronomical Ephemeris* for the year 1989, Delhi (Positional Astronomy Centre, India Meteorological Department)

-   P.V.R. Narasimha Rao, \"Introducing Pushya-paksha Ayanamsha\" (2013), <https://vedicastrologer.org/articles/pp_ayanamsa.pdf> retrieved 6 April 2026.

-   D. Senthilathiban, *Study of KP Ayanamsa with Modern Precession Theories*, Seoul, 2019.

#apf-galcent 8.6.6 The sidereal zodiac and the Galactic Center {#apf-galcent}

The definition of the tropical zodiac is very simple and convincing. It starts at one of the two intersection points of the ecliptic and the celestial equator. Similarly, the definition for the house circle which is said to be an analogy of the zodiac, is very simple. It starts at one of the two intersection points of the ecliptic and the local horizon. Unfortunately, sidereal traditions do not provide such a simple definition for the sidereal zodiac. The sidereal zodiac is always fixed at some anchor star such as Citra (Spica), Revati (zeta Piscium), or Aldebaran and Antares.

Nobody can tell why any of these stars should be so important that it could be used as an anchor point for the zodiac. In addition, all these solutions are unattractive in that the fixed stars actually are not fixed forever but have a small proper motion which over a long period of time (such as several millennia) can result in a considerable change in position. While it is possible to tie the zodiac to the star Spica in a way that it remains at 0° Libra for all times, all other stars would change their positions relative to Spica and relative to this zodiac and would not be fixed at all. The appearance of the sky changes over long periods of time. In 100000 years, the constellations will look very different from now, and the nakshatras (lunar mansions) will get confused. For this reason, a zodiac defined by positions of stars is not able to provide an everlasting reference frame.

For such or also other reasons, some astrologers (Raymond Mardyks, Ernst Wilhelm, Rafael Gil Brand, Nick Anthony Fiorenza) have tried to define the sidereal zodiac using either the galactic centre or the node of the galactic equator with the ecliptic. It is obvious that this kind of solution, which would not depend on the position of a single star anymore, could provide a philosophically more convincing and very stable definition of the zodiac. Fixed stars would be allowed to change their positions over very long periods of time, but the zodiac could still be considered fixed and "sidereal".

The Swiss astrologer Bruno Huber has pointed out that every time the Galactic Center enters the next tropical sign, the vernal point enters the preceding sidereal sign. E.g., around the time the vernal point will enter Aquarius (at the beginning of the so-called Age of Aquarius), the Galactic Center will enter from Sagittarius into Capricorn. Huber also notes that the ruler of the tropical sign of the Galactic Center is always the same as the ruler of the sidereal sign of the vernal point (at the moment it is Jupiter, but it will be Saturn in a few hundred years).

17\) Galactic Center at 0 Sagittarius (and the beginning of nakshatra Mula)

A correction of the Fagan ayanamsha by about 2 degrees or a correction of the Lahiri ayanamsha by 3 degrees would place the Galactic Center at 0° Sagittarius. Philosophically, this would obviously make some sense. Therefore, we added an ayanamsha fixed at the Galactic Center in 1999 in Swiss Ephemeris 1.50, when we introduced sidereal ephemerides.

40\) Galactic Center at 0 Capricorn (Cochrane Ayanamsha)

A modification of this ayanamsha was proposed by David Cochrane in 2017. He believes that it makes more sense to put the Galactic Centre at 0° Capricorn.

36\) Dhruva Galactic Center Middle Mula Ayanamsha (Ernst Wilhelm)

A different solution was proposed by the American astrologer Ernst Wilhelm in 2004. He projects the galactic centre on the ecliptic in polar projection, i.e. along a great circle that passes through the celestial north pole (in Sanskrit dhruva) and the galactic centre. The point at which this great circle cuts the ecliptic is defined as the middle of the nakshatra Mula, which corresponds to sidereal 6°40' Sagittarius.

For Hindu astrologers who follow a tradition oriented towards the star Revati (ζ Piscium), this solution may be particularly interesting because when the galactic centre is in the middle of Mula, then Revati is almost exactly at the position it has in Suryasiddhanta, namely 29°50 Pisces. Also interesting in this context is the fact that the meaning of the Sanskrit word mūlam is "root, origin". Mula may have been the first of the 27 nakshatras in very ancient times, before the Vedic nakshatra circle and the Hellenistic zodiac were conflated and Ashvini, beginning at 0° Aries, became the first nakshatra.

Sources:

-   private communication with D. Koch.

30\) Galactic Centre in the Golden Section Scorpio/Aquarius (Rafael Gil Brand)

Another ayanamsha based on the galactic centre was proposed by the German-Spanish astrologer Rafael Gil Brand. Gil Brand places the galactic centre at the golden section between 0° Scorpio and 0° Aquarius. The axis between 0° Leo and 0° Aquarius is the axis of the astrological ruler system.

This ayanamsha is very close to the ayanamsha of the important Hindu astrologer B.V. Raman. (see below)

Sources:

-   Rafael Gil Brand, Himmlische Matrix. Die Bedeutung der Würden in der Astrologie, Mössingen (Chiron), 2014.

-   Rafael Gil Brand, \"Umrechnung von tropischen in siderische Positionen\",

    <https://www.astrologie-zentrum.net/index.php/de/?view=article&id=5:umrechnung&catid=8> retrieved 6 April 2026.

#apf-galequ 8.6.7 The sidereal zodiac and the Galactic Equator {#apf-galequ}

Another way to define the ayanamsha based on our galaxy would be to start the sidereal ecliptic at the intersection point of the ecliptic and the galactic plane (henceforth called the "galactic node"). At present, this point is located near 0 Capricorn. This definition of the ayanamsha would be analogous to the definitions of the tropical ecliptic and the house circle, both of which are also based on intersections of great circles. However, defining this galactic-ecliptic intersection point or node as sidereal 0 Aries would mean to break completely with the tradition, because it is far away from the traditional sidereal zero points.

The following ayanamshas belong in this category:

34\) Skydram Ayanamsha (Raymond Mardyks)

(also known as Galactic Alignment Ayanamsha)

This ayanamsha was proposed in 1991 by the American astrologer Raymond Mardyks. It had the value 30° on the autumn equinox 1998. Consequently, the node (intersection point) of the galactic equator with the ecliptic was very close to sidereal 0° Sagittarius on the same date, and there was an interesting "cosmic alignment": The galactic pole pointed exactly towards the autumnal equinoctial point, and the galactic-ecliptic node coincided with the winter solstitial point (tropical 0° Capricorn).

Mardyks\' calculation is based on the galactic coordinate system that was defined by the International Astronomical Union in 1958.

Source:

-   Raymond Mardyks, "When Stars Touch the Earth", in: The Mountain Astrologer Aug./Sept. 1991, pp. 1-4 and 47-48.

-   Private communication between R. Mardyks and D. Koch in April 2016.

41\) Galactic Node at 5 Sagittarius (Fiorenza Ayanamsha)

Another ayanamsha based on the galactic equator. It was invented by Nick Anthony Fiorenza and published in his book "The Star Chart. Sidereal Astrology and the Fixed Stars" in 2001. Fiorenza thinks that 1 Jan. 2000 should be taken as the date of the alignment of the solstitial points with the galactic node. He assumes an ayanamsha value of exactly 25° on this date. Thus, the vernal point fell on exactly 5° Pisces in 2000.

Source:

-   <https://web.archive.org/web/20160205070740/https://www.lunarplanner.com/siderealastrology.html> (retrieved in web archive 6 April 2026)

31\) Ayanamsha based on the Galactic Equator IAU 1958

This ayanamsha is based on galactic pole as defined by the IAU in 1958, and it is assumed that the galactic equator intersects with the ecliptic at sidereal 0° Sagittarius. This ayanamsha differs from the Skydram ayanamsha by only 19 arc seconds, but from Fiorenza's ayanamsha by slightly more than 5°.

32\) Galactic Node at 0° Sagittarius

The galactic pole IAU 1958 is in fact outdated. According to more recent observations and calculations from the year 2010, the galactic node with the ecliptic must be corrected by 3\'11\", and the \"Galactic Alignment\" preponed to 1994 (instead of 1998). With this ayanamsha, the galactic node is fixed exactly at sidereal 0° Sagittarius.

Source:

-   Liu/Zhu/Zhang, \"Reconsidering the galactic coordinate system\", Astronomy & Astrophysics No. AA2010, Oct. 2010, p. 8.

33\) Ardra Galactic Plane Ayanamsha

(= Galactic equator cuts ecliptic in the middle of Mula and the beginning of Ardra)

With this ayanamsha, the galactic equator cuts the ecliptic exactly in the middle of the nakshatra Mula. This means that the Milky Way passes through the middle of this lunar mansion. Here again, it is interesting that the Sanskrit word mūlam means \"root, origin\", and it seems that the circle of the lunar mansions originally began with this nakshatra. On the opposite side, the galactic equator cuts the ecliptic exactly at the beginning of the nakshatra Ārdrā (\"the moist, green, succulent one\", feminine).

This ayanamsha was introduced by the American astrologer Ernst Wilhelm in 2004. He used a calculation of the galactic node by D. Koch from the year 2001, which had a small error of 2 arc seconds. The current implementation of this ayanamsha is based on a new position of the Galactic pole found by Chinese astronomers in 2010.

#apf-other 8.6.8 Other ayanamshas {#apf-other}

35\) True Mula Ayanamsha (K. Chandra Hari)

With this ayanamsha, the star Mula (λ Scorpionis) is assumed at 0° Sagittarius.

The Indian astrologer Chandra Hari is of the opinion that the lunar mansion Mula corresponds to the Muladhara Chakra. He refers to the doctrine of the Kalapurusha which assigns the 12 zodiac signs to parts of the human body. The initial point of Aries is considered to correspond to the crown and Pisces to the feet of the cosmic human being. In addition, Chandra Hari notes that Mula has the advantage to be located near the galactic centre and to have "no proper motion". This ayanamsha is very close to the Fagan/Bradley ayanamsha. Chandra Hari believes it defines the original Babylonian zodiac.

(In reality, however, the star Mula (λ Scorpionis) has a small proper motion, too. As has been stated, the position of the galactic centre was not known to the ancient peoples. However, they were aware of the fact that the Milky Way crossed the ecliptic in this region of the sky.)

Sources:

-   K. Chandra Hari, \"On the Origin of Sidereal Zodiac and Astronomy\", in: Indian Journal of History of Science, 33(4) 1998.

-   Chandra Hari, \"Ayanāṃśa\", xa.yimg.com/kq/groups/26252194/1355927039/name/Ayanamsha.pdf (no longer exists).

-   <http://www.indiadivine.org/content/topic/1229109-true-ayanamsha-views-of-chandra-hari/> (retrieved 6 April 2026).

The following ayanamshas were provided by Graham Dawson ("Solar Fire"), who had taken them over from Robert Hand's Program "Nova". Some were also contributed by David Cochrane. Explanations by D. Koch:

2\) De Luce Ayanamsha

This ayanamsha was proposed by the American astrologer Robert DeLuce (1877-1964). It is fixed at the birth of Jesus, theoretically at 1 January 1 CE. However, DeLuce de facto used an ayanamsha of 26°24\'47 in the year 1900, which corresponds to 4 June 1 BCE as zero ayanamsha date.

DeLuce believes that this ayanamsha was also used in ancient India. He draws this conclusion from the fact that the important ancient Indian astrologer Varahamihira, who assumed the solstices on the ingress days of the Sun into sidereal Cancer and Capricorn, allegedly lived in the 1st century BCE. This dating of Varahamihira has recently become popular under the influence of Hindu nationalist ideology (Hindutva). However, historically, it cannot be maintained. Varahamihira lived and wrote in the 6th century CE.

Sources:

-   Robert DeLuce, Constellational Astrology According to the Hindu System, Los Angeles, 1963, p. 5.

3\) Raman Ayanamsha

This ayanamsha was used by the great Indian astrologer Bangalore Venkata Raman (1912-1998). It is based on a statement by the medieval astronomer Bhaskara II (1184-1185), who assumed an ayanamsha of 11° in the year 1183 (according to Information given by Chandra Hari, unfortunately without giving his source). Raman himself mentioned the year 389 CE as year of zero ayanamsha in his book Hindu Predictive Astrology, pp. 378-379.

Although this ayanamsha is very close to the galactic ayanamsha of Gil Brand, Raman apparently did not think of the possibility to define the zodiac using the galactic centre.

Sources:

-   Chandra Hari, \"Ayanāṃśa\", xa.yimg.com/kq/groups/26252194/1355927039/name/Ayanamsha.pdf (no longer exists).

-   B.V. Raman, Hindu Predictive Astrology, pp. 378-379.

7\) Shri Yukteshwar Ayanamsha

This ayanamsha was allegedly recommended by Swami Shri Yukteshwar Giri (1855-1936). We have taken over its definition from Graham Dawson. However, the definition given by Yukteshwar himself in the introduction of his work The Holy Science is a confusing. According to his "astronomical reference books", the ayanamsha on the spring equinox 1894 was 20°54'36". At the same time he believed that this was the distance of the spring equinox from the star Revati, which he put at the initial point of Aries. However, this is wrong, because on that date, Revati was actually 18°24' away from the vernal point. The error is explained from the fact that Yukteshwar used the zero ayanamsha year 499 CE and an inaccurate Suryasiddhantic precession rate of 360°/24000 years = 54 arcsec/year. Moreover, Yukteshwar is wrong in assigning the above-mentioned ayanamsha value to the year 1894; in reality it applies to 1893.

Since Yukteshwar's precession rate is wrong by 4" per year, astro.com cannot reproduce his horoscopes accurately for epochs far from 1900. In 2000, the difference amounts to 6'40".

Although this ayanamsha differs only a few arc seconds from the galactic ayanamsha of Gil Brand, Yukteshwar obviously did not intend to define the zodiac using the galactic centre. He actually intended a Revati-oriented ayanamsha, but committed the above-mentioned errors in his calculation.

Source:

-   Swami Sri Yukteswar, The Holy Science, 1949, Yogoda Satsanga Society of India.

8\) JN Bhasin Ayanamsha

This ayanamsha was used by the Indian astrologer J.N. Bhasin (1908-1983).

ayanamsha = 21°21'56.0" (mean, without nutation), t0 = J1900 = 31 Dec 1899, 12:00 TT

The value was supplied by David Cochrane; we have no other sources for this ayanamsha.

6\) Djwhal Khul Ayanamsha

This ayanamsha is based on the assumption that the Age of Aquarius will begin in the year 2117. This assumption is maintained by a theosophical society called Ageless Wisdom, and bases itself on a channeled message given in 1940 by a certain spiritual master called Djwhal Khul.

Graham Dawson commented it as follows (E-mail to Alois Treindl of 12 July 1999): "The \"Djwhal Khul\" ayanamsha originates from information in an article in the Journal of Esoteric Psychology, Volume 12, No 2, pp91-95, Fall 1998-1999 publ. Seven Ray Institute). It is based on an inference that the Age of Aquarius starts in the year 2117. I decided to use the 1st of July simply to minimize the possible error given that an exact date is not given."

On 7 July 2020, Clifford Ribaudo sent us additional information in a mail to Alois Treindl:\
"Also, I know the "real\" source of the 2117 date for the DK (= Djwhal Khul) Ayanamsa and the original provenance of it. It was not Lindsay or Robbins or the journal of Esoteric Psychology. My friend Keith Bailey, inherited a whole bunch of papers from Marion Walter's who was one of the members of the "DINA" group discussed in Alice Bailey's books. DK answered a question from Roberto Assagioli and in the answer he mentioned that "he would suggest the start of the Aquarian Age was 177 years from the date of writing.". A copy of that letter was given to Robbins and then at some point he mentioned it in Journal of Esoteric Psychology."

Sources:

-   Philipp Lindsay, "The Beginning of the Age of Aquarius: 2,117 A.D.",

    <https://web.archive.org/web/20160811110513/http://esotericastrologer.org/newsletters/the-age-of-aquarius-ray-and-zodiac-cycles/> (retrieved in web archive 6 April 2026).

-   Esoteric Psychology, Volume 12, No 2, pp91-95, Fall 1998-1999 publ. Seven Ray Institute.

39\) "Vedic Ayanamsha" according to Sunil Sheoran

This ayanamsha is derived from ancient Indian time cycles and astronomical information given in the Mahabharata. Its author, Mr. Sunil Sheoran, therefore calls this ayanamsha \"Vedic\".

Essential in Sheoran\'s argumentation is the assumption that the two Mahabharatan solar eclipses that were observed from Kurukshetra and Dvaraka were 18 years apart, not 36 years as is taught by tradition and the Mahabharata itself. Also essential to Sheoran\'s theory is his assumption that the traditional lengths of the yugas are too high and that in reality a period of four yugas (caturyuga/mahāyuga) should be 120 years rather than 12000 divine years or 4320000 human years. From the mentioned eclipse pair and historical considerations, he derives that the Mahabharata war must have taken place in the year 827 BCE. Then he dates the beginning of the last Manvantara on the winter solstice 4174 BCE. This is Sheoran\'s ayanamsha zero date, to which he assigns the ayanamsha value -60°.

Moreover it must be mentioned that in Sheoran's opinion the nakshatra circle does not begin at the initial point of the zodiac, but that 0° Aries corresponds to 3°20' in Ashvini.

Unfortunately, there are serious problems at least in Sheoran linguistic argumentation. As to the time distance between the two eclipses, the Mahabharata itself states: ṣaṭtriṃśe varṣe, MBh 16.1.1 and 16.2.2. The correct translation of this expression is \"in the 36th year\", whereas Sheoran mistakenly attempts to read it as \"3 x 6 = 18 years\". In addition, in texts to do with the durations of the yugas Sheoran reads sahasrāṇi as \"10\" instead of \"1000\" and śatāni as \"1\" instead of \"100\". Unfortunately, Sanskrit dictionaries and grammar do not allow such translations.

Source:

-   Sunil Sheoran, \"The Science of Time and Timeline of World History\", 2017, <https://archive.org/details/the-science-of-time-and-timeline-of-world-history-sunil-sheoran-2017/mode/2up?q=18th> retrieved in web archive 6 April 2026.




## 8.7 G. Ayanamshas and precession

*(Moved from section 2.8, 25-nov-26.)*

### 8.7.1 Ayanamshas with different precession rates

Some Hindu astrologers use ayanamshas based on a special precession rate which is different from the modern precession algorithm used by the Swiss Ephemeris. Usually, it is the precession rate used by the inventor of these ayanamshas. They should be aware, however, that this approach makes only sense if the tropical ephemeris they use is based on exactly the same precession model. It is wrong to assume that tropical ephemerides are an absolute datum.

Modern ephemerides are generated relative to the *sidereal* reference frame ICRF (International Celestial Reference Frame), which is close to the mean equinox on 1 Jan. 2000, 12:00 TT. These *sidereal* "raw" ephemerides are transformed into *tropical* ephemerides using a modern precession model. There are several such models. Precession IAU 1976 (Lieske) is still used by JPL Horizons. The current standard model recommended by the IAU is IAU 2006 (Capitaine). The Swiss Ephemeris currently uses the precession model Vondrák (2011), which is particularly good for very-long-term ephemerides. It follows that tropical ephemerides will be different depending on the precession model that is used to generate them. The differences will be extremely small for planetary positions in current decades and centuries, but will grow considerably for remote epochs. It also follows that *if sidereal positions are calculated using a precession model different from the one that was used to create the tropical ephemerides, this is an inconsistent approach*. *In principle, the same precession model should be used for ayanamsha as was used for the creation of the underlying tropical ephemeris.*

Now, we have the following problem: Some ayanamshas were defined at a time when a different precession model was in use, either the precession model of Simon Newcomb (1895) or the precession model IAU 1976. Using different precession models, we will have differences in all the three, tropical planetary positions, sidereal ephemeris positions, and ayanamsha values. Let us study these differences in a table that shows all the three for an ayanamsha that has its zero date on the equinox of the year 291 CE, on 21 March jul., 6:03 TT. (V stands for precession Vondrák; N for precession Newcomb):

| Year | diff. trop. long. Sun (prec V-N) in " | diff. ayanamsha (prec V-N) in " | diff. sid. long. Sun (prec V-N) in " | diff. sid. long. Sun minus 17.650216" |
|-----:|-----:|-----:|-----:|-----:|
| -3000 | 81.648098 | 64.059809 | 17.588289 | -0.061927 |
| -2500 | 77.891205 | 60.280286 | 17.610918 | -0.039297 |
| -2000 | 67.756729 | 50.128935 | 17.627794 | -0.022422 |
| -1500 | 55.131415 | 37.492205 | 17.639210 | -0.011006 |
| -1000 | 42.521677 | 24.875658 | 17.646019 | -0.004197 |
| -500 | 31.328666 | 13.679394 | 17.649271 | -0.000944 |
| 0 | 22.109197 | 4.458959 | 17.650238 | 0.000022 |
| equ. 291 | 17.650216 | 0.000000 | 17.650216 | 0.000000 |
| 500 | 14.821773 | -2.828337 | 17.650110 | -0.000106 |
| 1000 | 9.060393 | -8.589402 | 17.649795 | -0.000421 |
| 1500 | 4.277578 | -13.372189 | 17.649767 | -0.000449 |
| 1600 | 3.393108 | -14.256697 | 17.649806 | -0.000410 |
| 1700 | 2.525093 | -15.124766 | 17.649859 | -0.000357 |
| 1800 | 1.671280 | -15.978645 | 17.649925 | -0.000291 |
| 1900 | 0.829937 | -16.820066 | 17.650003 | -0.000213 |
| 2000 | 0.000011 | -17.650081 | 17.650093 | -0.000123 |
| 2100 | -0.818850 | -18.469044 | 17.650194 | -0.000022 |
| 2200 | -1.626143 | -19.276451 | 17.650307 | 0.000091 |
| 2300 | -2.420577 | -20.071012 | 17.650435 | 0.000219 |
| 2400 | -3.199913 | -20.850493 | 17.650580 | 0.000364 |
| 2500 | -3.960945 | -21.611692 | 17.650747 | 0.000531 |
| 3000 | -7.300452 | -24.952670 | 17.652218 | 0.002002 |
| 3500 | -9.010479 | -26.666760 | 17.656281 | 0.006065 |
| 4000 | -7.165941 | -24.832623 | 17.666682 | 0.016466 |

As can be seen, the choice of precession model has a noticeable impact on tropical ephemerides and the ayanamsha value. However, the difference in sidereal ephemerides remains almost constant for the whole period considered.

Now, let us assume this ayanamsha was introduced at a time when Newcomb precession was used, but we use tropical positions based on the modern precession model by Vondrak. *If we still want to keep the sidereal ephemerides unchanged*, the above table shows that we need not necessarily use the old precession model of Newcomb; instead, we can use modern precession Vondrák instead, but have to subtract a constant value of 17.65022\". The sidereal ephemeris will then remain identical, but the tropical ephemeris and the ayanamsha will change. Here, we must understand that the ayanamsha should not be taken as an absolute value, it should only indicate the difference between our tropical and our sidereal ephemeris. With a future update of the precession model in the Swiss Ephemeris, the tropical ephemeris and ayanamsha will change, but the sidereal ephemeris will not, because the ayanamsha value will be adjusted automatically.

Let us also study an explicit comparison of tropical and sidereal positions of the Sun based on both precession models Vondrák (V) and Newcomb (N) and also using the above-mentioned correction to the ayanamsha:

| Epoch | Prec. | tropical Sun | sidereal Sun | ayanamsha |
|------|:---:|-----:|-----:|-----:|
| -1000 | V | 271°14'15.75001 | 289°05'52.63883 | 342°08'23.11118 |
| -1000 | N | 271°14'58.27229 | 289°05'52.63457 | 342°09'05.63773 |
| eq291 | V | 359°59'42.34978 | 0°00'00.00000 | 359°59'42.34978 |
| eq291 | N | 0°00'00.00000 | 0°00'00.00000 | 0°00'00.00000 |
| 1900 | V | 280°08'54.75103 | 257°46'10.69049 | 22°22'44.06054 |
| 1900 | N | 280°08'55.58096 | 257°46'10.69027 | 22°22'44.89070 |
| 2000 | V | 279°51'44.39186 | 256°05'12.79708 | 23°46'31.59478 |
| 2000 | N | 279°51'44.39187 | 256°05'12.79695 | 23°46'31.59492 |

As can be seen, the tropical positions of the Sun and the ayanamshas, resulting from the two different precession models, are identical only at the initial epoch of the JPL ephemeris, on 1 Jan. 2000, whereas at other epochs they are different from each other. On the other hand, the sidereal positions of the Sun are practically identical at all times, independently of the precession model chosen.

Unfortunately, this makes the search for the "correct ayanamsha" even more confused than many believe. Sidereal astrologers use to ask the question whether Lahiri or Krishnamurti or whatever ayanamsha should be used, and they believe that the ayanamsha can be defined by some fixed value at some initial epoch. However, this is not correct. The start value or start date of an ayanamsha, as well as its value on any other date, depend on the precession model inherent in the tropical ephemeris used. This fact is usually forgotten.

Note, however, that this correction method is not used with all ayanamshas. The above example uses the equinox of the year 291 as zero ayanamsha date, which is actually the initial date of the Krishnamurti/Senthilathiban ayanamsha. In reality, the described correction method is not applied here. The ayanamsha is calculated using the current precession model of the Swiss Ephemeris (Vondrak 2011) without any correction. Sidereal ephemerides will be allowed to change whenever the precession model will be updated.

Nor should the correction be done with the definition of Lahiri ayanamsha as given by Lahiri himself in the preface of the 1980 edition of his "Indian ephemeris", where zero ayanamsha is defined as the mean Sun on the equinox in the year 285. When the Swiss Ephemeris updates the precession model, then the zero ayanamsha date will have to be corrected, and the ayanamsha calculation will also be done using the new precession model without any correction. This will have some impact on sidereal ephemerides, however an unavoidable one.

Moreover, a correction is not required with True Chitra Paksha ayanamsha and some other ayanamshas where the ayanamsha is based on the real position of a fixed star. When the Swiss Ephemeris updates the precession model, this will have practically no impact on the sidereal ephemerides or ayanamsha.

On the other hand, with the other definition of Lahiri ayanamsha as used by *Indian Astronomical Ephemeris*, a correction will be required because the definition is not based on some astronomical object or event, but on an arbitrary value at an arbitrary epoch, based on the precession model IAU 1976. A small correction will therefore be required to the ayanamsha in order to provide identical sidereal positions while using our standard precession model Vondrák 2011.

For each ayanamsha, a decision has to be taken individually what kind of approach is required.

We hope that the Swiss Ephemeris, from version 2.09 on, handles this correctly, and the user should not have to worry about precession models. One should be aware, however, that the values given for some ayanamshas will be different from those given in older literature. The reason is that the older literature defines the ayanamsha value based on a different tropical ephemeris (and precession model) than the Swiss Ephemeris.

The following ayanamshas have been corrected since version 2.09 by the following values:

| No. | Ayanamsha | Correction | Precession model |
|---:|------|-----:|------|
| 0 | Fagan-Bradley | 0.41256" | Newcomb |
| 1 | Lahiri | -0.13036" | IAU 1976 |
| 3 | Raman | 0.82800" | Newcomb |
| 5 | Krishnamurti | 0.82800" | Newcomb |
| 43 | Lahiri (1967) | 0.82800" | Newcomb (new ayanamsha!) |

### 8.7.2 On which ecliptic is the ayanamsha measured?

1\. The traditional algorithm (implemented in Swiss Ephemeris as default mode)

As has been stated, sidereal planetary positions are computed from the following equation:

sidereal_position = tropical_position -- ayanamsha,

The ayanamsha of a given date t is computed from an initial value of the ayanamsha at some initial date (e.g. t0 = 1 Jan 1900) and the speed of the vernal point, the so-called precession rate:

ayanamsha(t) = ayanamsha(t0) + precession(t-t0).

Unfortunately, this procedure is not really clean because the two formulae do not operate on exactly the same plane. It may work sufficiently well in an ordinary astrologer's practice. However, if very high accuracy is wanted over a long period of time, then this approach is too simplistic.

The precession of the equinox is not only a matter of ecliptical longitude, but a more complex phenomenon. It has two components:

a)  The soli-lunar precession: The combined gravitational pull of the Sun and the Moon on the equatorial bulge of the Earth causes the Earth axis to move very slowly, in the way of a spinning top. As a result of this movement, the vernal point moves around the ecliptic with a speed of about 50" per year. This cycle has a period of roughly 26000 years.

b)  The planetary precession: The Earth orbit itself is not fixed. The gravitational influence from the planets causes it to slowly change its orientation. As a result, the obliquity of the ecliptic currently decreases by 47" per century. This change also has some impact on the position of the vernal point. (Note, however, that relative to the ecliptic of a fixed date, the equator keeps an almost constant angle, with a change of only a couple of 0.06" cty-2.)

Because the ecliptic plane is not fixed, it is not fully correct to subtract an ayanamsha from the tropical position in order to get a sidereal position. Let us take, e.g., the Fagan/Bradley ayanamsha, which can be defined by:

ayanamsha = 24°02'31.36" + P(Je-Js),

where Js is the initial epoch or start date of the ayanamsha, in our case 1 Jan. 1950, and Je is the "end date" for which the ayanamsha is to be calculated.

24°02'31.36" is the value of the ayanamsha on the initial date Js = 1 Jan 1950. It is obviously measured on the ecliptic of Js itself. P(Je-Js) is the distance of the vernal point at the end epoch Je from the position of the vernal point on the start epoch Js = 1 Jan 1950. Again, this distance is measured on the ecliptic of Js.

Now, the value of ayanamsha is subtracted from a planetary position which is referred to the ecliptic of the epoch Je, (not Js!). This approach is not really correct. The error may be very small, but the ecliptic of Js and the ecliptic of Je are not exactly in the same plane.

Precession polynomials found in astronomical literature are also relative to Js. E.g. Indian Astronomical Ephemeris 1989 (IAE 1989), p. 525, gives the following formula:

P~N~ = (5029.0966 + 2.22226 \* T-0.000042 \* T^2^) \* t + (1.11161 - 0.000127 \* T) \* t^2^ - 0.000113 \* t^3^\
t= (Je - Js) / 36525 ; T= (Js-2451545) / 36525

If the start date Js is J2000 (i.e. 1 Jan. 2000, 12:00 TT), then the formula can also be written simpler:

P~N~ = 5029.0966 \* t + 1.11161 \* t^2^ - 0.000113\*t^3^

According to IAE 1989, the resulting value PN is "referred to the fixed ecliptic and equinox of Js". Thus, in a really correct calculation this value should not be applied to a planetary or star position relative to the ecliptic and equinox of Je. However, this is exactly what is done when sidereal ephemerides are calculated from tropical ones.

As a result, an object that does not move relative to a fixed sidereal reference frame, still has an apparent motion relative a sidereal zodiac. If we compute its precise tropical position for several dates and then subtract the Fagan/Bradley or Lahiri ayanamsha for the same dates in order to get its sidereal position, then these positions will all be slightly different. This difference can be considerable over long periods of time. Let us give two examples to illustrate this phenomenon.

Long-term ephemeris of some fictitious star near the ecliptic that has no proper motion (small change in longitude):

| **Date** | **Longitude**   | **Latitude**   |
|----------|-----------------|----------------|
| -12000   | 335°16\'55.2211 | 0°55\'48.9448  |
| -11000   | 335°16\'54.9139 | 0°47\'55.3635  |
| -10000   | 335°16\'46.5976 | 0°40\'31.4551  |
| -9000    | 335°16\'32.6822 | 0°33\'40.6511  |
| -8000    | 335°16\'16.2249 | 0°27\'23.8494  |
| -7000    | 335°16\'00.1841 | 0°21\'41.0200  |
| -6000    | 335°15\'46.8390 | 0°16\'32.9298  |
| -5000    | 335°15\'37.4554 | 0°12\'01.7396  |
| -4000    | 335°15\'32.2252 | 0°08\'10.3657  |
| -3000    | 335°15\'30.4535 | 0°05\'01.3407  |
| -2000    | 335°15\'30.9235 | 0°02\'35.9871  |
| -1000    | 335°15\'32.3268 | 0°00\'54.2786  |
| 0        | 335°15\'33.6425 | -0°00\'04.7450 |
| 1000     | 335°15\'34.3645 | -0°00\'22.4060 |
| 2000     | 335°15\'34.5249 | -0°00\'00.0196 |
| 3000     | 335°15\'34.5216 | 0°01\'01.1573  |

Long-term ephemeris of some fictitious star with high ecliptic latitude and no proper motion (bigger change in longitude value):

| **Date** | **Longitude**  | **Latitude**   |
|----------|----------------|----------------|
| -12000   | 25°48\'34.9812 | 58°55\'17.4484 |
| -11000   | 25°33\'30.5709 | 58°53\'56.6536 |
| -10000   | 25°18\'18.1058 | 58°53\'20.5302 |
| -9000    | 25°03\'09.2517 | 58°53\'26.8693 |
| -8000    | 24°48\'12.6320 | 58°54\'12.3747 |
| -7000    | 24°33\'33.6267 | 58°55\'34.7330 |
| -6000    | 24°19\'16.3325 | 58°57\'33.3978 |
| -5000    | 24°05\'25.4844 | 59°00\'08.8842 |
| -4000    | 23°52\'06.9457 | 59°03\'21.4346 |
| -3000    | 23°39\'26.8689 | 59°07\'10.0515 |
| -2000    | 23°27\'30.5098 | 59°11\'32.3495 |
| -1000    | 23°16\'21.6081 | 59°16\'25.0618 |
| 0        | 23°06\'02.6324 | 59°21\'44.7241 |
| 1000     | 22°56\'35.5649 | 59°27\'28.1195 |
| 2000     | 22°48\'02.6254 | 59°33\'32.3371 |
| 3000     | 22°40\'26.4786 | 59°39\'54.5816 |

Exactly the same kind of thing happens to sidereal planetary positions if one calculates them in the traditional way. They are actually given relative to a moving reference frame. The "fixed zodiac" is not really fixed. When observed over long periods of time in quick motion, it seems to wobble.

The wobbling of the ecliptic plane also influences ayanamshas that are referred to the nodes of the galactic equator with the ecliptic.

2\. Consistent ayanamsha relative to the ecliptic of date (implemented in Swiss Ephemeris \>=2.09 as an option)

As described above, the traditional approach is to calculate the ayanamsha relative to the ecliptic of Js and then apply this value to tropical positions relative to the eclipitic of Je. This procedure is obviously inconsistent.

A possible consistent solution would be to calculate the precession and ayanamsha relative to the eclipitic of the end epoch Je rather than to the ecliptic of the start epoch Js. Then this value would be subtracted from tropical planetary or star positions on epoch Je. Although the wobbling effect still remains, and positions of a fixed object will have slightly different positions at different date, this procedure is at least consistent in itself.

The following table shows the differences of solar positions gained in this way from solar positions gained in the traditional (inconsistent) way based on Lahiri ayanamsha. The solar positions are always calculated form 1 January in the Gregorian year.

| Year | Diff. (") | Year | Diff. (") | Year | Diff. (") | Year | Diff. (") |
|-----:|-----------:|-----:|-----------:|-----:|-----------:|-----:|-----------:|
| -3000 | -9.633 | 1000 | -0.334 | 1960 | 0.000 | 2200 | -0.015 |
| -2500 | -8.472 | 1500 | -0.067 | 1980 | 0.000 | 2300 | -0.029 |
| -2000 | -7.049 | 1600 | -0.040 | 2000 | -0.000 | 2400 | -0.046 |
| -1500 | -5.528 | 1700 | -0.020 | 2020 | -0.001 | 2500 | -0.066 |
| -1000 | -4.052 | 1800 | -0.007 | 2040 | -0.002 | 3000 | -0.190 |
| -500 | -2.735 | 1900 | -0.001 | 2060 | -0.003 | 3500 | -0.304 |
| 0 | -1.656 | 1920 | -0.000 | 2080 | -0.004 | 4000 | -0.357 |
| 500 | -0.854 | 1940 | 0.000 | 2100 | -0.005 |  |  |

Note that the differences are around a millisecond of arc or below for current decades, but greater than an arc second 2000 years ago.

However, if the reference epoch is in the remote past, e.g. when ayanamsha is calculated from a zero ayanamsha epoch on the equinox 285 CE, then the differences are near zero only near that epoch, but amount to 0.65" in 2020:

| Year | Diff. (") | Year | Diff. (") | Year | Diff. (") | Year | Diff. (") |
|-----:|-----------:|-----:|-----------:|-----:|-----------:|-----:|-----------:|
| -3000 | -4.209 | 1000 | -0.161 | 1960 | -0.623 | 2200 | -0.727 |
| -2500 | -3.250 | 1500 | -0.395 | 1980 | -0.633 | 2300 | -0.765 |
| -2000 | -2.279 | 1600 | -0.446 | 2000 | -0.642 | 2400 | -0.799 |
| -1500 | -1.408 | 1700 | -0.496 | 2020 | -0.651 | 2500 | -0.828 |
| -1000 | -0.720 | 1800 | -0.546 | 2040 | -0.660 | 3000 | -0.895 |
| -500 | -0.258 | 1900 | -0.595 | 2060 | -0.669 | 3500 | -0.810 |
| 0 | -0.032 | 1920 | -0.604 | 2080 | -0.677 | 4000 | -0.572 |
| 500 | -0.016 | 1940 | -0.614 | 2100 | -0.686 |  |  |

3\. Projection onto the ecliptic of t0 (implemented in Swiss Ephemeris as an option)

The opposite solution, which would also be consistent, would be to project the planetary positions of end date Je onto the ecliptic of the start date of the ayanamsha JS using a correct coordinate transformation. E.g., for the Fagan/Bradley ayanamsha, this would be the mean ecliptic of 1950; for the Lahiri ayanamsha, the mean ecliptic of 21 March 1956.

If we follow this method, the wobbling effect described above under (1) (traditional ayanamsha method) will not occur, and an object that has no proper motion will keep its position forever.

The differences from the traditional method look quite similar to method 2 above, where the calculation is consistently done relative to the ecliptic of date:

| Year | Diff. (") | Year | Diff. (") | Year | Diff. (") | Year | Diff. (") |
|-----:|-----------:|-----:|-----------:|-----:|-----------:|-----:|-----------:|
| -3000 | -9.522 | 1000 | -0.337 | 1960 | 0.000 | 2200 | -0.008 |
| -2500 | -9.089 | 1500 | -0.058 | 1980 | 0.000 | 2300 | -0.014 |
| -2000 | -7.970 | 1600 | -0.033 | 2000 | -0.000 | 2400 | -0.019 |
| -1500 | -6.402 | 1700 | -0.016 | 2020 | -0.001 | 2500 | -0.024 |
| -1000 | -4.763 | 1800 | -0.005 | 2040 | -0.001 | 3000 | 0.030 |
| -500 | -3.207 | 1900 | -0.000 | 2060 | -0.002 | 3500 | 0.318 |
| 0 | -1.897 | 1920 | -0.000 | 2080 | -0.003 | 4000 | 0.967 |
| 500 | -0.939 | 1940 | 0.000 | 2100 | -0.004 |  |  |

A comparison of the two consistent methods 2 and 3 provides the following differences, which are considerably smaller:

| Year | Diff. (") | Year | Diff. (") | Year | Diff. (") | Year | Diff. (") |
|-----:|-----------:|-----:|-----------:|-----:|-----------:|-----:|-----------:|
| -3000 | -0.111 | 1000 | 0.003 | 1960 | 0.000 | 2200 | -0.006 |
| -2500 | 0.617 | 1500 | -0.009 | 1980 | 0.000 | 2300 | -0.015 |
| -2000 | 0.921 | 1600 | -0.006 | 2000 | 0.000 | 2400 | -0.027 |
| -1500 | 0.874 | 1700 | -0.004 | 2020 | -0.000 | 2500 | -0.042 |
| -1000 | 0.711 | 1800 | -0.002 | 2040 | -0.001 | 3000 | -0.219 |
| -500 | 0.472 | 1900 | -0.000 | 2060 | -0.001 | 3500 | -0.621 |
| 0 | 0.241 | 1920 | 0.000 | 2080 | -0.001 | 4000 | -1.324 |
| 500 | 0.084 | 1940 | 0.000 | 2100 | -0.002 |  |  |

A philosophical side note: This method is geometrically more correct than the traditional one, but still has a problem. For, if we want to refer everything to the ecliptic of some initial date t0, we will have to choose that date very carefully. Its ecliptic ought to be of "cosmic" importance. The ecliptic of 1950 or the one of 1900 or 1956 (Lahiri) are obviously meaningless and not suitable as a reference plane. So, how about some historical date on which the tropical and the sidereal zero point coincided? Although this may be considered as a kind of cosmic anniversary (the ancient Indians and Sassanians did so), the ecliptic plane of that time does not have an "eternal" value. E.g., it is different from the ecliptic plane of the previous anniversary around the year 26000 BCE, and it is also different from the ecliptic plane of the next cosmic anniversary around the year 26000 CE.

Thus, it may be wiser to use method 2, i.e. a consistent ayanamsha calculation on the ecliptic of date.

Method 3 can also be used for computations of the following kind:

c)  Astronomers may want to calculate positions referred to a standard equinox like J2000, B1950, or B1900, or to any other equinox.

d)  Astrologers may be interested in the calculation of precession-corrected transits. See explanations in the next chapter.

e)  The algorithm can be applied to any user-defined sidereal mode, if the ecliptic of its reference date is considered to be astrologically significant.

f)  The algorithm makes the problems of the traditional method visible. It shows the dimensions of the inherent inaccuracy of the traditional method. (Calculate some star position using the traditional method and compare it to the same star's position if calculated using this method.)

For the planets and for centuries close to t0, the difference from the traditional procedure will be only a few arc seconds in longitude. Note that the Sun will have an ecliptical latitude of several arc minutes after a few centuries.

For the lunar nodes, the procedure is as follows:

Because the lunar nodes have to do with eclipses, they are actually points on the ecliptic of date, i.e. on the tropical zodiac. Therefore, we first compute the nodes as points on the ecliptic of date and then project them onto the sidereal zodiac. This procedure is very close to the traditional method of computing sidereal positions (a matter of arc seconds). However, the nodes will have a latitude of a couple of arc minutes.

For the axes and houses, we compute the points where the horizon or the house lines intersect with the sidereal plane of the zodiac, not with the ecliptic of date. Here, there are greater deviations from the traditional procedure. If t is 2000 years from t0, the difference between the ascendant positions might well be 1/2 degree.

4\. Fixed-star-bound ecliptic (implemented in Swiss Ephemeris for some selected stars)

One can use a stellar object as an anchor for the sidereal zodiac and make sure that a particular stellar object is always at a certain position on the ecliptic of date. E.g. one might want to have Spica always at 0 Libra or the Galactic Center always at 0 Sagittarius. There is nothing against this method from a geometrical point of view. But it must be noted that this system is not really fixed either, because it is still based on the true ecliptic of date, which is actually moving. Moreover, the fixed stars that are used as anchor stars have a small proper motion, as well. Thus, if Spica is assumed as a fixed point, then its proper motion, its aberration, its gravitational deflection, and its parallax will necessarily affect the position and motion of all other stars (in addition to their own proper motion, aberration, etc.). Note, the Galactic Centre (Sgr A\*) is not really fixed either, but has a small apparent motion that reflects the motion of the Sun around it.

This solution has been implemented for the following stars and fixed positions:

-   Spica/Citra at 180° ("True Chitra Paksha Ayanamsha")

-   Revati (zeta Piscium) at 359°50'

-   Pushya (Asellus Australis) at 106° (PVR Narasimha Rao)

-   Mula (lambda Scorpionis) at 240° (Chandra Hari)

-   Galactic centre at 0° Sagittarius

-   Galactic centre at 0° Capricorn (David Cochrane)

-   Galactic centre at golden section between 0° Sco and 0° Aqu (R. Gil Brand)

-   Polar longitude of galactic centre in the middle of nakshatra Mula (E. Wilhelm)

With Swiss Ephemeris versions before 2.05, the apparent position of the star relative to the mean ecliptic plane of date was used as the reference point of the zodiac. E.g. with the True Chitra ayanamsha, the star Chitra/Spica had the apparent position 180° exactly. However, the true position was slightly different. Since version 2.05, the star is always exactly at 180°, not only its apparent, but also its true position.

5\. Galactic-equator-based ayanamshas (implemented in Swiss Ephemeris)

Some ayanamshas are based on the galactic node, i.e. the intersection of the galactic equator with the mean ecliptic of date. These ayanamshas include:

-   Galactic equator (IAU 1958)

-   Galactic equator true/modern

-   Galactic equator in middle of Mula

(Note, the Mardyks ayanamsha, although derived from the galactic equator, does not work like this. It is calculated using the method described above under 1).)

The galactic node is calculated from the true position of the galactic pole, not the apparent one. As a result, if the position of the galactic pole is calculated using the ayanamsha that has the galactic node at 0° Sagittarius, then the true position of the pole is exactly at sidereal 150°, but its apparent position is slightly different from that.

Here again, it must be stated that the ecliptic plane used is the true ecliptic of date, which is moving, with the only difference that the initial point is defined by the intersection of the ecliptic with the galactic equator.

6\. The long-term mean Earth-Sun plane (not implemented in Swiss Ephemeris)

To avoid the problem of choice of a reference ecliptic, one could use a kind of "average ecliptic". The mechanism of the planetary precession mentioned above works in a similar way as the mechanism of the luni-solar precession. The motion of the Earth orbit can be compared to a spinning top, with the Earth mass equally distributed around the whole orbit. The other planets, especially Venus and Jupiter, cause it to move around an average position. But unfortunately, this "long-term mean Earth-Sun plane" is not really stable either, and therefore not suitable as a fixed reference frame.

The period of this cycle is about 75000 years. The angle between the long-term mean plane and the ecliptic of date is currently about 1°33', but it varies considerably. (This cycle must not be confused with the period between two maxima of the ecliptic obliquity, which is about 40000 years and often mentioned in the context of planetary precession. This is the time it takes the vernal point to return to the node of the ecliptic (its rotation point), and therefore the oscillation period of the ecliptic obliquity.)

7\. The solar system rotation plane (implemented in Swiss Ephemeris as an option)

The solar system as a whole has a rotation axis, too, and its equator is quite close to the ecliptic, with an inclination of 1°34'44" against the ecliptic of the year 2000. This plane is extremely stable and perhaps the only convincing candidate for a fixed zodiac plane.

This method avoids the problem of method 3). No particular ecliptic has to be chosen as a reference plane. The only remaining problem is the choice of the zero point.

It does not make much sense to use this algorithm for predefined sidereal modes. One can use it for user-defined ayanamshas.



## 8.8 H. Lunar and planetary nodes and apsides: background

*(Moved from section 2.2, 25-nov-26.)*

### 8.8.1 Mean Lunar Node and Mean Lunar Apogee (Lilith, Black Moon in astrology)

JPL ephemerides do not include a mean lunar node or mean lunar apsis (perigee/apogee). We therefore have to derive them from different sources.

Our mean node and mean apogee are computed from Moshier\'s lunar routine, which is an adjustment of the ELP2000-85 lunar theory to the JPL ephemeris on the interval from 3000 BCE to 3000 CE. Its deviation from the mean node of ELP2000-85 is 0 for J2000 and remains below 20 arc seconds for the whole period. With the apogee, the deviation reaches 3 arc minutes at 3000 BCE.

We use the Moshier mean node for the whole time range of DE441, i.e. for -13000 to +17000, but add corrections that make it lie in the middle of the monthly oscillations of the osculating node. The same method is used for a lunar mean apsis consistent with DE441. The estimated precision of both mean elements is 1 arcsec in the remote past and future. (If SE is run with DE431, the node and apsis are corrected with values consistent with DE431.)

The Swiss Ephemeris apogee differs from the ephemeris given by Joëlle de Gravelaine in her book *Lilith, der schwarze Mond* (Astrodata 1990) by several arc minutes. The mean apogee (or perigee) moves along the mean lunar orbit which has an inclination of 5 degrees. Therefore, it has to be projected on the ecliptic. As a result of this projection, we also provide an ecliptic latitude of the apogee, which will be of importance if declinations are used.

There may be still another problem. The \'first\' focal point does not coincide with the geocenter but with the barycenter of the Earth-Moon-system. The difference is about 4700 km. If one took this into account, it would result in a monthly oscillation of the Black Moon. If one defines the Black Moon as the apogee, this oscillation would be about +/- 40 arc minutes. If one defines it as the second focus, the effect is a lot greater: +/- 6 degrees. However, we have neglected this effect.

\[added by Alois 7-feb-2005, arising out of a discussion with Juan Revilla\] The concept of \'mean lunar orbit\' means that short term. e.g. monthly, fluctuations must not be taken into account. In the temporal average, the EMB coincides with the geocenter. Therefore, when mean elements are computed, it is correct only to consider the geocenter, not the Earth-Moon Barycenter.

Computing topocentric positions of mean elements is meaningless and should not be done.

Notes on astrological terminology

Astrological Lilith or the Dark Moon is either the apogee ("aphelion") of the lunar orbital ellipse or, according to some, its empty focal point. Seen from the geocenter, this makes no difference. Both of them are located in exactly the same direction. However, the definition chosen makes a difference for topocentric ephemerides.

The opposite point of the apogee, the lunar perigee or orbital point closest to the Earth, is also known as Priapus among astrologers. However, if Lilith is understood as the second focal point, an opposite point makes no sense, of course.

Originally, the term "Dark Moon" stood for a hypothetical second body that was believed to move around the Earth. Amongst astrologers, there are still ephemerides circulating for such a body, but modern celestial mechanics clearly exclude the possibility of an object with the alleged characteristics. Later, the term "Dark Moon" was used for the lunar apogee.

### 8.8.2 The True Node

The \'true\' lunar node is usually considered the osculating node element of the momentary lunar orbit. I.e., the nodes are the points where the osculating ellipse of the lunar orbit intersects the plane of the ecliptic.

The nodes are considered important in astrology because they are connected with eclipses. They are the meeting points of the Sun and the Moon. From this point of view, a more correct definition may be: *The axis of the lunar nodes is the intersection line of the momentary orbital plane of the Moon and the momentary orbital plane of the ecliptic*.

There is a minor problem: Because of the monthly motion of the Earth around the Earth-Moon barycenter, the Sun is not exactly on the ecliptic but has a latitude, which, however, is always below an arc second. Therefore, the momentary plane of the Sun\'s motion is not identical with the ecliptic. If the momentary plane of the Sun were used instead of the ecliptic, the position of the true node would result different by several arc seconds. However, the Swiss Ephemeris ignores this "effect" with the true lunar node.

The advantage of the \'true\' nodes against the mean ones is that when the Moon is in exact conjunction with them, it actually has a zero latitude. This is not the case with the mean nodes.

In the strict sense of the word, even the \"true\" nodes are true only twice a month, viz. at the times when the Moon crosses the ecliptic. Positions given for the times in between those two points are based on the idea that celestial orbits can be approximated by momentary elliptical elements or great circles or orbital planes. The monthly oscillation of the node is explained by the strong perturbation of the lunar orbit by the Sun. A different approach for the "true" node that would make sense, would be to interpolate between the true node passages. The monthly oscillation of the node would be suppressed: The maximum deviation from the conventional "true" node would be about 20 arc minutes.

The true lunar node can be computed both either from the compressed or from the original JPL ephemeris.

JPL-derived node -- node based on our compressed ephemeris \~ 0.1 arc second.

A distance of the true node from the earth center can be calculated on the basis of the osculating ellipse of date.

Small discontinuities in ephemeris of true node and apogee based on compressed file

If our compressed lunar ephemeris in files sepl\*.se3 (or semo\*.se1 in SE 2) are used, then small discontinuities occur every 27.55 days at the segment boundaries of the compressed lunar orbit. The errors are very small, but can be inconvenient if a smooth function is required for the osculating node and apogee. This problem cannot be fixed easily. It does not occur if an original JPL ephemeris is used.

### 8.8.3 The Osculating Apogee (astrological True Lilith or True Dark Moon)

The position of a \'true Lilith\' is given in the New International Ephemerides (NIE, Editions St. Michel) and in Francis Santoni's *Ephemerides de la lune noire vraie 1910-2010* (Editions St. Michel, 1993). Both ephemerides coincide precisely.

The relation of this point to the mean apogee is not exactly of the same kind as the relation between the true node and the mean node. Like the \'true\' node, it can be considered as an osculating orbital element of the lunar motion. However, there is an important difference: The apogee contains the concept of the ellipse, whereas the node can be defined without the concept of an orbital ellipse. As has been shown above, the node can be derived from orbital planes or great circles, which is not possible with the apogee. Now, ellipses are good as a description of planetary orbits because planetary orbits are close to a two-body problem. However, they are not good for the lunar orbit, which is strongly perturbed by the gravity of the Sun (three-body problem). *The lunar orbit is far from being an ellipse!*

The osculating apogee is \'true\' twice a month: when it is in exact conjunction with the Moon, the Moon is most distant from the Earth; and when it is in exact opposition to the Moon, the Moon is closest to the Earth. The motion in between those two points, is an oscillation with the period of a month. This oscillation is largely an artifact caused by the reduction of the Moon's orbit to a two-body problem. The amplitude of the oscillation of the *osculating* apogee around the mean apogee is +/- 30 degrees, while the *actual* apogee\'s deviation from the mean one never exceeds 5 degrees.

There is a small difference between the NIE\'s \'true Lilith\' and our osculating apogee, which results from an inaccuracy in NIE. The error reaches 20 arc minutes. According to Santoni, the point was calculated using \'les 58 premiers termes correctifs au perigée moyen\' published by Chapront and Chapront-Touzé. And he adds: "Nous constatons que même en utilisant ces 58 termes correctifs, l\'erreur peut atteindre 0,5d!" (p. 13) We avoid this error, computing the orbital elements from the position and speed vectors of the Moon. (By the way, there is also an error of +/- 1 arc minute in NIE\'s true node. The reason is probably the same.)

The osculating apogee can be computed both either from the compressed or from the original JPL ephemeris.

JPL-derived apogee -- apogee based on our compressed ephemeris \~ 0.9 arc second

There are small discontinuities in ephemeris of true node and apogee based on compressed file. See the remarks in "The True Node" above.

### 8.8.4 The Interpolated or Natural Apogee and Perigee (astrological Lilith and Priapus)

As has been stated above, the osculating lunar apogee (so-called 'true Lilith') is a mathematical construct which assumes that the motion of the Moon is a two-body problem. This solution is obviously too simplistic. Although Kepler ellipses are a good means to describe planetary orbits, they fail with the orbit of the Moon, which is strongly perturbed by the gravitational pull of the Sun. This solar perturbation results in gigantic monthly oscillations in the ephemeris of the osculating apsides (the amplitude is 30 degrees). These oscillations have to be considered an *artifact* of the insufficient model. They do not really show a motion of the apsides.

There have been several other attempts to solve the problem of a \'true\' apogee. They are listed in Santoni\'s *Ephemerides de la lune noire vraie* mentioned above. With all of them, a value is added to the mean apogee depending on the angular distance of the Sun from the mean apogee. There is something to this idea. The actual apogees that take place once a month differ from the mean apogee by never more than 5 degrees and seem to move along a regular curve that is a function of the elongation of the mean apogee.

However, this curve does not have exactly the shape of a sine, contrary to what is assumed by all of those correction tables. And most of them have an amplitude of more than 10 degrees, which is a lot too high. The most realistic solution so far was the one proposed by Henry Gouchon in *Dictionnaire Astrologique*, Paris 1992, which is based on an amplitude of 5 degrees.

A more sensible solution seems to be an interpolation between the real passages of the Moon through its apogees and perigees. It turns out that the motions of the lunar perigee and apogee form curves of different quality and the two points are usually not in opposition to each other. They are more or less opposite points only at times when the Sun is in conjunction with one of them or at an angle of 90° from them. The amplitude of their oscillation about the mean position is 5 degrees for the apogee and 25 degrees for the perigee.

In the German astrology magazine *Meridian* 1/95, Dieter Koch has published a table that allows the user to calculate such more realistic apogees and perigees of the Moon. (Unfortunately, "Meridian" confused the labels of the columns of the apogee and the perigee.)

This solution has been called the \"*interpolated*\" or \"realistic\" apogee and perigee by Dieter Koch in his publications. Juan Revilla prefers to call them the \"*natural*\" apogee and perigee. Today, Dieter Koch would prefer the designation \"natural\". The designation \"interpolated\" is misleading, because it associates something that astrologers used to do every day in old days, when they still used to work with printed ephemerides and house tables.

Unfortunately, conventional interpolation algorithms do not work well here. The supporting points are too far apart in order to provide a good interpolation, the error estimation is greater than 1 degree for the perigee. Therefore, Dieter chose a different solution. He derived the \"interpolation\" from the analytical lunar theory which we have in the form of Moshier\'s lunar ephemeris.

Literature (in German):

-   Dieter Koch, \"Was ist Lilith und welche Ephemeride ist richtig\", Meridian 1/95

-   Dieter Koch and Bernhard Rindgen, \"Lilith und Priapus\", Frankfurt/Main, 2000.

-   Juan Revilla, \"The Astronomical Variants of the Lunar Apogee - Black Moon\".

    <https://web.archive.org/web/20210827191115/https://www.expreso.co.cr/centaurs/blackmoon/barycentric.html> retrieved in web archive on 6 April 2026

### 8.8.5 Planetary Nodes and Apsides

Differences between the Swiss Ephemeris and other ephemerides of the osculating nodes and apsides of the planets are most likely due to different planetary ephemerides being used for their calculation. Small differences in the planetary ephemerides lead to greater differences in nodes and apsides.

Definitions of the nodes

The lunar nodes are defined by the intersection axis of the lunar orbital plane with the plane of the ecliptic. At the lunar nodes, the Moon crosses the plane of the ecliptic, and its ecliptic latitude changes sign. There are similar nodes for the planets, but their definition is more difficult or complicated. Planetary nodes can be defined in the following ways:

-   1\) They can be understood as an axis defined by the intersection line of two orbital planes. E.g., the nodes of Mars are defined by the intersection line of the orbital plane of Mars with the plane of the ecliptic (or the orbital plane of the Earth).

However, as Michael Erlewine points out in his elaborate web page on this topic\
(<https://medium.com/@MichaelErlewine/interface-planetary-nodes-963cc571e454>, retrieved 6 April 2026), planetary nodes could be defined for any couple of planets. E.g. there is also an intersection line for the two orbital planes of Mars and Saturn. Such non-ecliptic nodes have not been implemented in the Swiss Ephemeris.

Because such lines are, in principle, infinite, the heliocentric and the geocentric positions of the planetary nodes will be the same. There are astrologers that use such heliocentric planetary nodes in geocentric charts.

The ascending and the descending node will, in this case, be in precise opposition.

-   2\) There is a second definition that leads to different geocentric ephemerides. The planetary nodes can be understood, not as an infinite axis, but as the two points at which a planetary orbit intersects with the ecliptic plane.

For the lunar nodes and heliocentric planetary nodes, this definition makes no difference from the definition 1). However, it does make a difference for geocentric planetary nodes, where the nodal points on the planet's orbit are transformed to the geocenter. The two points will not be in opposition, or they will only roughly be so with the outer planets. The advantage of these nodes is that when a planet is in conjunction with its node, then its ecliptic latitude will be zero. This is not true when a planet is in geocentric conjunction with its heliocentric node. (And neither is it always true for inner the planets Mercury and Venus.)

There is another possibility, not implemented in the Swiss ephemeris: E.g., instead of considering the points of the Mars orbit that are located in the ecliptic plane, one might consider the points of the Earth's orbit that are located in the orbital plane of Mars. If one takes these points geocentrically, the ascending and the descending node will always form an approximate square. This possibility has not been implemented in the Swiss Ephemeris.

-   3\) Third, the planetary nodes could be defined as the intersection points of the plane defined by their momentary geocentric position and motion with the plane of the ecliptic. Here again, the ecliptic latitude would change sign at the moment when the planet is in conjunction with one of its nodes. This possibility has not been implemented in the Swiss Ephemeris.

Possible definitions for apsides and focal points

The lunar apsides - the lunar apogee and lunar perigee - have already been discussed further above. Similar points exist for the planets, as well, and they have been considered by astrologers. Also, as with the lunar apsides, there is a similar disagreement:

One may consider either the planetary *apsides*, i.e. the two points on a planetary orbit that are closest to the Sun and most distant from the Sun, resp. The former point is called the "*perihelion*" and the latter one the "*aphelion*". For a geocentric chart, these points could be transformed from the heliocenter to the geocenter.

However, Bernard Fitzwalter and Raymond Henry prefer to use the second focal points of the planetary orbits. And they call them the "black stars" or the "black Suns of the planets". The heliocentric positions of these points are identical to the heliocentric positions of the aphelia, but geocentric positions are not identical, because the focal points are much closer to the Sun than the aphelia. Most of them are even inside the Earth orbit.

The Swiss Ephemeris supports both points of view, the perihelion-aphelion pairs as well as the focal points.

Special case: the Earth

The Earth is a special case. Instead of the motion of the Earth herself, the heliocentric motion of the Earth-Moon-Barycenter (EMB) is used to determine the osculating perihelion.

There is no node of the Earth orbit itself.

There is an axis around which the Earth\'s orbital plane slowly rotates due to planetary precession. The position points of this axis are not calculated by the Swiss Ephemeris.

Special case: the Sun

In addition to the Earth (EMB) apsides, our software computes so-to-say \"apsides\" of the solar orbit around the Earth, i.e. points on the orbit of the Sun where it is closest to and where it is farthest from the Earth. These points form an opposition and are used by some astrologers, e.g. by the Dutch astrologer George Bode or the Swiss astrologer Liduina Schmed. The \"perigee\", located at about 13 Capricorn, is called the \"Black Sun\", the other one, in Cancer, is called the \"Diamond\".

Mean and osculating positions

There are serious problems about the ephemerides of planetary nodes and apsides. There are mean ones and osculating ones. Both are well-defined points in astronomy, but this does not necessarily mean that these definitions make sense for astrology. Mean points, on the one hand, are not true, i.e. if a planet is in precise conjunction with its mean node, this does not mean it is crossing the ecliptic plane exactly at that moment. Osculating points, on the other hand, are based on the idealization of the planetary motions as two-body problems, where the gravity of the Sun and a single planet is considered and all other influences neglected. There are no planetary nodes or apsides, at least today, that really deserve the label \"true\".

Mean positions

Mean nodes and apsides can be computed for the Moon, the Earth and the planets Mercury -- Neptune. They are taken from the planetary theory VSOP87. The Swiss Ephemeris *cannot* calculate mean nodes and apsides for Pluto and the asteroids, because there is no planetary theory for them.

Although NASA has published mean elements for the planets Mercury -- Pluto based on the JPL ephemeris DE200, we do not use them. Their validity is limited to a 250 year period, because only linear rates are given, and because they are not based on a planetary theory.

<https://web.archive.org/web/20060105122500/http://ssd.jpl.nasa.gov/elem_planets.html> (retrieved in web archive 6 April 2026), \"mean orbit solutions from a 250 yr. least squares fit of the DE 200 planetary ephemeris to a Keplerian orbit where each element is allowed to vary linearly with time")

The differences between the DE200 and the VSOP87 mean elements are considerable, though:

|         | **Node** | **Perihelion** |           |
|---------|----------|----------------|-----------|
| Mercury | 3"       | 4"             |           |
| Venus   | 3"       | 107"           |           |
| Earth   | \-       | 35"            |           |
| Mars    | 74"      | 4"             |           |
| Jupiter | 330"     | 1850"          |           |
| Saturn  | 178"     | 1530"          |           |
| Uranus  | 806"     | 6540"          |           |
| Neptune | 225"     | 11600"         | (>3 deg!) |

Osculating nodes and apsides

Nodes and apsides can also be derived from the osculating orbital elements of a body, the parameters that define an ideal unperturbed elliptic (two-body) orbit for a given time. Celestial bodies would follow such orbits *if perturbations were to cease suddenly or if there were only two bodies (the Sun and the planet) involved in the motion and the motion were an ideal ellipse*. This ideal assumption makes it obvious that it would be misleading to call such nodes or apsides \"true\". It is more appropriate to call them \"osculating\". Osculating nodes and apsides are \"true\" only at the precise moments, when the body passes through them, but for the times in between, they are a mere mathematical construct, nothing to do with the nature of an orbit.

We tried to solve the problem by *interpolating* between actual passages of the planets through their nodes and apsides. However, this method works only with Mercury. With all other planets, the supporting points are too far apart as to allow a sensible interpolation.

There is another problem about heliocentric ellipses. E.g. Neptune\'s orbit has often two perihelia and two aphelia (i. e. minima and maxima in heliocentric distance) within one revolution. As a result, there is a wild oscillation of the osculating or \"true\" perihelion (and aphelion), which is not due to a transformation of the orbital ellipse but rather due to the deviation of the heliocentric orbit from an elliptic shape. Neptune's orbit cannot be adequately represented by a heliocentric ellipse.

In actuality, Neptune's orbit is not heliocentric at all. The double perihelia and aphelia are an effect of the motion of the Sun about the solar system barycenter. This motion is a lot faster than the motion of Neptune, and Neptune cannot \"react\" to such fast displacements of the Sun. As a result, Neptune seems to move around the barycenter (or a mean Sun) rather than around the real Sun. In fact, Neptune\'s orbit around the barycenter is therefore closer to an ellipse than his orbit around the Sun. The same is also true, though less obvious, for Saturn, Uranus and Pluto, but not for Jupiter and the inner planets.

This fundamental problem about osculating ellipses of planetary orbits does of course not only affect the apsides but also the nodes.

As a solution, it seems reasonable to compute the osculating elements of slow planets from their barycentric motions rather than from their heliocentric motions. This procedure makes sense especially for Neptune, but also for all planets beyond Jupiter. It is always closer to the mean apsides and nodes for planets that such points are defined for. For Pluto and all trans-Saturnian asteroids, this solution may be used as a substitute for \"mean\" nodes and apsides. Note, however, that there are considerable differences between barycentric osculating and mean nodes and apsides for Saturn, Uranus, and Neptune. (A few degrees! But heliocentric osculating nodes and apsides are worse.)

Anyway, neither the heliocentric nor the barycentric ellipse is a perfect representation of the nature of a planetary orbit. So, astrologers should not expect anything very reliable here either!



## 8.9 I. Hypothetical bodies: background

*(Moved from section 2.7, 25-nov-26.)*

### 8.9.1 Uranian planets (Hamburg planets: Cupido, Hades, Zeus, Kronos, Apollon, Admetos, Vulkanus, Poseidon)

There have been discussions whether these factors are to be called \'planets\' or \'Transneptunian points\'. However, their inventors, the German astrologers Witte and Sieggrün, considered them to be planets. Moreover, they behave like planets in as far as they circle around the Sun and appear to be subject to its gravity.

On the other hand, if we look at their orbital elements, it is obvious that these are highly unrealistic. Some of their orbits are perfect circles, which is not possible in reality. The inclination of the orbits is zero, which is very improbable, too. The revised elements published by James Neely in Matrix Journal VII (1980) show small eccentricities for the four Witte planets, but they are still smaller than the eccentricity of Venus which has an almost circular orbit. This is again very improbable.

There are even more problems. An ephemeris computed with such elements describes an unperturbed motion, i.e. it takes into account only the Sun\'s gravity, not the gravitational influences of the other planets. This may result in an error of a degree within the 20th century, and greater errors for earlier centuries.

Also note that none of the real transneptunian objects that have been discovered since 1992 can be identified with any of the Uranian planets.

SE uses James Neely\'s revised orbital elements, because they allegedly agree better with the original position tables of Witte and Sieggrün.

The hypothetical planets can be used with any of the two ephemeris flags (compressed Swiss Ephemeris or original JPL ephemeris). The solar position required for geocentric positions will then be taken from the ephemeris specified.

### 8.9.2 Transpluto (Isis)

This hypothetical planet was postulated 1946 by the French astronomer M.E. Sevin because of otherwise unexplainable gravitational perturbations in the orbits of Uranus and Neptune. In telescope observations, no such planet was discovered. All of the transneptunian bodies that have been discovered since 1992 are very different from Isis-Transpluto.

Sevin's theory has been superseded by other attempts during the following decades, which proceeded from better observational data. They resulted in bodies and orbits completely different from what astrologers know as \'Isis-Transpluto\'.

Sevin\'s Transpluto is computed from a simple Kepler ellipse, without an orbital inclination and disregarding the perturbations by other planets\' gravities. The resulting ephemeris could at best give a very rough position. Note that Neptune was more than a degree away from its theoretical position predicted by Leverrier and Adams.

(The small ecliptic latitude in positions of Transpluto results from the fact that its orbital elements are referred to epoch 5 October 1772, whereas the orientation of the ecliptic changes with time.)

The elements used by SE were taken from \"Die Sterne\" 3/1952, p. 70. The article does not say which equinox they are referred to. Therefore, we fitted it to the ephemeris of Isis by the German publisher ASTRON which apparently used the equinox of 1945 (which, however, is rather unusual!). (*Ephemeriden, 1850-2050, Ceres, Pallas, Juno, Vesta, Cheiron, Isis*, ASTRON-Verlag Hamburg, Germany, 1988.)

### 8.9.3 Harrington

This is another attempt to predict Planet X\'s orbit and position from perturbations in the orbits of Uranus and Neptune. It was published in The Astronomical Journal 96(4), October 1988, p. 1476ff. Its precision is meant to be of the order of +/- 30 degrees. According to Harrington there was also the possibility that it was actually located in the opposite constellation, i.e. Taurus instead of Scorpio. The planet has a mean solar distance of about 100 AU and a period of about 1000 years.

### 8.9.4 Nibiru

A highly speculative planet derived from the theory of Zecharia Sitchin, a \"paleoastronomer\" and alleged sumerologist. The orbital elements have been supplied by Christian Woeltge, Hannover. This planet is at least interesting because of its bizarre orbit. It moves in clockwise direction and has a period of 3600 years. Its orbit is extremely eccentric. It has its perihelion within the asteroid belt, while its aphelion lies at about 12 times the mean distance of Pluto. Despite its retrograde motion, it seems to move counterclockwise in recent centuries like the other planets. The reason is that it is so slow that it does not even compensate the precession of the equinoxes.

### 8.9.5 Vulcan

This is a 'hypothetical' planet inside the orbit of Mercury (not identical to the "Uranian" planet Vulkanus). Orbital elements according to L.H. Weston. Note that the speed of this "planet" does not agree with the Kepler laws. It is too fast by 10 degrees per year.

### 8.9.6 Selena/White Moon

This is a 'hypothetical' second Moon of the Earth (or a third one, after the "Black Moon"), introduced by the Russian astrologer Pavel Globa in the 1980s (<https://heavensmoon.co.uk/what-is-white-moon-selena/>, retrieved 31 oct. 2026). Its distance from the Earth is more than 20 times the distance of the Moon and it moves around the Earth in 7 years. Its orbit is a perfect, unperturbed circle. The physical existence of such a body is not possible. The gravities of Sun, Earth, and Moon would strongly perturb its orbit.

### 8.9.7 Dr. Waldemath's Black Moon

This is another hypothetical second Moon of the Earth, postulated by a Dr. Waldemath in the Monthly Wheather Review 1/1898. Its distance from the Earth is 2.67 times the distance of the Moon, its daily motion about 3 degrees. The orbital elements have been derived from Waldemath's original data. There are significant differences from elements used in earlier versions of Solar Fire, due to different interpretations of the values given by Waldemath. After a discussion between Graham Dawson and Dieter Koch it has been agreed that the new solution is more likely to be correct. The new ephemeris does not agree with Delphine Jay's ephemeris either, which is obviously inconsistent with Waldemath's data.

This body has never been confirmed. With its alleged 700-km diameter and an apparent diameter of 2.5 arc min, it should have been detected very soon after Waldemath's publication.

### 8.9.8 The Planets X of Leverrier, Adams, Lowell and Pickering

These are the hypothetical planets that have led to the discovery of Neptune and Pluto or at least have been brought into connection with them. Their enormous deviations from true Neptune and Pluto may be interesting for astrologers who work with hypothetical bodies. E.g. the ephemerides of Leverrier and Adams are good only around the 1840ies, the discovery epoch of Neptune. To check this, call the program swetest as follows:

    swetest -p8 -dU -b1.1.1770 -n8 -s7305 -hel -fPTLBR -head

(i.e.: compute planet 8 (Neptune) - planet \'U\' (Leverrier), from 1.1.1770, 8 times, in 7305-day-steps, heliocentrically. You can do this from the Internet web page [swetest.htm](https://www.astro.com/swisseph/swetest.htm). The output will be:)

|  |  | **difference in  longitude** | **difference in  latitude** | **difference in  solar distance** |
|---|---|---|---|---|
| Nep-Lev | 01.01.1770 | -18°0'52.3811 | 0°55'0.0332 | -6.610753489 |
| Nep-Lev | 01.01.1790 | -8°42'9.1113 | 1°42'55.7192 | -4.257690148 |
| Nep-Lev | 02.01.1810 | -3°49'45.2014 | 1°35'12.0858 | -2.488363869 |
| Nep-Lev | 02.01.1830 | -1°38'2.8076 | 0°35'57.0580 | -2.112570665 |
| Nep-Lev | 02.01.1850 | 1°44'23.0943 | -0°43'38.5357 | -3.340858070 |
| Nep-Lev | 02.01.1870 | 9°17'34.4981 | -1°39'24.1004 | -5.513270186 |
| Nep-Lev | 02.01.1890 | 21°20'56.6250 | -1°38'43.1479 | -7.720578177 |
| Nep-Lev | 03.01.1910 | 36°27'56.1314 | -0°41'59.4866 | -9.265417529 |

It can be seen that the error is in about 2 degrees between 1830 and 1850 and grows very fast beyond that period.



## 8.10 J. Computation of positions: details

*(Moved from sections 2.1.4 and 2.1.5, 25-nov-26.)*

### 8.10.1 The details of coordinate transformation

The following conversions are applied to the coordinates after reading the raw positions from the ephemeris files:

**Correction for light-time**

Since a planet\'s light needs time to reach the Earth, it is never seen where it actually is, but where it was some time ago. Light-time amounts to a few minutes with the inner planets and a few hours with distant planets like Uranus, Neptune and Pluto. For the Moon, the light-time correction is about one second. With planets, light-time correction may be of the order of 20" in position, with the Moon 0.5"

**Conversion from the solar system barycenter to the geocenter**

Original JPL data are referred to the center of the gravity of the solar system. Apparent planetary positions are referred to an imaginary observer at the center of the Earth.

**Light deflection by the gravity of the Sun**

In the gravitational fields of the Sun and the planets, light rays are bent. However, within the solar system only the Sun has enough mass to deflect light significantly. Gravity deflection is greatest for distant planets and stars, but never greater than 1.8". When a planet disappears behind the Sun, the Explanatory Supplement recommends to set the deflection = 0. To avoid discontinuities, we chose a different procedure. See Appendix A.

**"Annual" aberration of light**

The velocity of light is finite, and therefore the apparent direction of a moving body from a moving observer is never the same as it would be if both the planet and the observer stood still. For comparison: If you run through the rain, the rain seems to come from ahead even though it actually comes from above. Aberration of a planet's light may reach 20".

**Frame Bias (ICRS to J2000)**

JPL ephemerides since DE403/DE404 are referred to the International Celestial Reference System, a time-independent, non-rotating reference system which was introduced by the IAU in 1997. The planetary positions and speed vectors are rotated to the J2000 system. This transformation makes a difference of only about 0.0068 arc seconds in right ascension.

**Precession**

Precession is the motion of the vernal equinox on the ecliptic. It results from the gravitational pull of the Sun, the Moon, and the planets on the equatorial bulge of the Earth. After the correction for *frame bias*, the planetary positions are referred to the mean equinox of the year 2000. After the application of the precession matrix, we get apparent planetary positions referred to the mean equinox of date.

We use the precession model Vondrák & alii (2011) for the period between the years 0 and 4000 and make a smooth transition to precession Owen (1990) within 200 years before and after this period. Owen's precession is also used by JPL Horizons for long-term ephemerides. With Vondrák's precession, ecliptic latitudes of the Sun are not good in the remote past.

**Nutation (true equinox of date)**

Nutation is a short-period oscillation of the vernal equinox. It results from the Moon's gravity pulling on the equatorial bulge of the Earth. The period of nutation is identical to the period of a cycle of the lunar node, i.e. 18.6 years. The difference between the true and the mean vernal point is always below 17". The Swiss Ephemeris uses the nutation model IAU 2000B (Mathews).

IAU 2000B is used instead of the full model IAU 2000A for speed: with IAU 2000A, [swe_calc()]{.fn} of the Moon at a new date takes five times as long. The two fixed offsets that IAU 2000B has in place of the planetary terms (-0.135 mas in longitude, +0.388 mas in obliquity) are not applied either. Between 1900 and 2100, the celestial pole of date therefore differs from that of IAU 2000A by up to 1.4 mas (with the offsets, it would be 1.1 mas). The authors keep this model as the default (November 2026).

**Transformation from equatorial to ecliptic coordinates**

After all the conversions described above, we have arrived at equatorial cartesian coordinates relative to the true equinox of date. In a final step we transform the equatorial cartesian coordinates into ecliptic polar coordinates.

**On the handling of planetary velocities**

For *precise speed* of the planets and the Moon, we had to make a special effort, because the *Explanatory Supplement* does not give algorithms that apply the above-mentioned transformations to speed. The easiest way would have been to compute three positions in a small interval and determine the speed from the derivation of the parabola going through them. However, double float calculation does not guarantee a precision better than 0.1"/day. Depending on the time difference between the positions, speed is either good near station or during fast motion. Derivation from more positions and higher order polynomials would not help either.

For these reasons, we worked out a way to apply directly all the transformations to the barycentric speeds that can be derived from JPL or Swiss Ephemeris. The precision of daily motion is now better than 0.002" for all planets, and the computation is even a lot faster than it would have been from three positions. A position with speed takes in average only 1.66 times longer than one without speed, if a position from the original JPL or the compressed Swiss Ephemeris is computed.

### 8.10.2 The Swiss Ephemeris compression mechanism

The idea behind our mechanism of ephemeris compression was developed by Dr. Peter Kammeyer of the U.S. Naval Observatory in 1987.

It works as follows: The ephemerides of the Moon and the inner planets require by far the greatest part of the storage. A more sophisticated mechanism is required for these than for the outer planets. Instead of the positions, we store the differences between JPL and the mean orbits of the analytical theory VSOP87. These differences are a lot smaller than the position values, wherefore they require less storage. They are stored in Chebyshew polynomials covering a period of an anomalistic cycle. (By the way, this is the reason, why our compressed ephemeris does not cover the time range of the full JPL ephemeris. The first ephemeris file begins on the date on which the last of the inner planets (including Mars) passes its first perihelion after the start date of the JPL ephemeris.)

With the outer planets from Jupiter through Pluto, we use a simpler mechanism. We rotate the positions provided by the JPL ephemeris to the mean plane of the planet. This has the advantage that only two coordinates have high values, whereas the third one becomes very small. The data are stored in Chebyshew polynomials that cover a period of 4000 days each. (This is the reason, why the compressed ephemeris stops before the end date of the JPL ephemeris.)



## 8.11 K. Editing and release history

### 8.11.1 Editing history

| Date | Change |
|-------------|--------------------------------------------------------------------|
| <span class="nowrap">14-sep-1997</span> - <span class="nowrap">23-apr-2013</span> | Dieter and Alois: documentation written and extended with each release up to 1.79 |
| <span class="nowrap">11-feb-2014</span> | Dieter: many additions for v. 2.00 |
| <span class="nowrap">18-mar-2015</span> | Dieter: documentation of APC house system and Pushya ayanamsha |
| <span class="nowrap">21-oct-2015</span> | Dieter: small correction in documentation of Lahiri ayanamsha |
| <span class="nowrap">3-feb-2016</span> | Dieter: documentation of house systems updated (equal, Porphyry, Pullen, Sripati) |
| <span class="nowrap">22-apr-2016</span> | Dieter: documentation of ayanamsha revised |
| <span class="nowrap">10-jan-2017</span> | Dieter: new Delta T |
| <span class="nowrap">29-nov-2017</span> | Dieter: update for comparison SwissEph - JPL Horizons using SE2.07; Ch. 2.1.6 added |
| <span class="nowrap">4-jan-2018</span> | Dieter: “Vedic”/Sheoran ayanamsha added |
| <span class="nowrap">13-jun-2019</span> | Dieter: small corrections for version 2.08 |
| <span class="nowrap">11-sep-2019</span> | Simon Hren, documentation reformatted, merged with a recent unpublished update by Dieter |
| <span class="nowrap">6-jan-2020</span> | A few corrections by Simon Hren and updates by Dieter |
| <span class="nowrap">24-jun-2020</span> | Dieter: Chapters on ayanamsha improved; appendix E on Swiss Ephemeris versus IAE, IENA, RP |
| <span class="nowrap">24-jun-2020</span> | Dieter: Appendix C: added Test 2a concerning inertial apparent positions with JPL Horizons |
| <span class="nowrap">27-jun-2020</span> | Dieter: small corrections in chapter 7 on Delta T |
| <span class="nowrap">29-jun-2020</span> | Dieter: small changes in Appendix E |
| <span class="nowrap">1-dec-2020</span> | Dieter: several Additions in Appendix E, concerning the centers of body of the planets, planetary moons, comets and 99942 Apophis |
| <span class="nowrap">9-dec-2020</span> | Dieter: “AD” replaced by “CE” and “BC” replaced by “BCE”. |
| <span class="nowrap">15-dec-2020</span> | Alois: minor corrections |
| <span class="nowrap">6-apr-2021</span> | Dieter: Improved chapter 2.1.2.2. “Swiss Ephemeris and JPL Horizons System of Nasa” |
| <span class="nowrap">27-aug-2022</span> | Alois: minor edits |
| <span class="nowrap">7-apr-2026</span> | Dieter: update for SE 3.0 |
| <span class="nowrap">24-nov-2026</span> | Alois: chapter 2.3 Asteroids and Appendix C updated, as for SE 2.10.04 |
| <span class="nowrap">25-nov-2026</span> | Alois: revision of the whole documentation: more compact, background moved to appendices, precision of the compressed ephemeris, Delta T, house systems and ayanamsha tables updated |


### 8.11.2 Swiss Ephemeris release history

| Release | Date | Changes |
|------------|--------------|----------------------------------------------------------|
| <span class="nowrap">1.00 - 1.31</span> | <span class="nowrap">30-sept-1997</span> - <span class="nowrap">12-jan-1999</span> | first releases; NEW: topocentric planets and house positions (1.20), time range extended to 10800 years (1.30), eclipses (1.31) |
| <span class="nowrap">1.40 - 1.80</span> | <span class="nowrap">19-apr-1999</span> - <span class="nowrap">3-sep-2013</span> | NEW: planetary phenomena (1.40), sidereal ephemerides (1.50), occultations of planets (1.64), Morinus houses (1.66), IAU resolutions up to 2005 and "interpolated" lunar apsides (1.70), dual license (1.74), heliacal events (1.76), precession according to Vondrak et alii 2012 (1.78) |
| <span class="nowrap">2.00</span> | <span class="nowrap">11-feb-2014</span> | Swiss Ephemeris now based on JPL ephemeris DE431 |
| <span class="nowrap">2.01</span> | <span class="nowrap">18-mar-2015</span> | bug fixes for version 2.00 |
| <span class="nowrap">2.02</span> | <span class="nowrap">11-aug-2015</span> | new functions [swe_deltat_ex()]{.fn} and [swe_get_ayanamsa_ex()]{.fn}; bug fixes. |
| <span class="nowrap">2.03</span> | <span class="nowrap">16-oct-2015</span> | Swiss Ephemeris thread safe; minor bug fixes |
| <span class="nowrap">2.04</span> | <span class="nowrap">21-oct-2015</span> | V. 2.03 had DLL with calling convention __cdecl; we return to _stdcall |
| <span class="nowrap">2.05</span> | <span class="nowrap">27-may-2016</span> | new house methods, new ayanamshas, minor bug fixes |
| <span class="nowrap">2.06</span> | <span class="nowrap">10-jan-2017</span> | new Delta T, minor bug fixes |
| <span class="nowrap">2.07</span> | <span class="nowrap">10-jan-2018</span> | better performance of [swe_fixstar()]{.fn} and [swe_rise_trans()]{.fn} |
| <span class="nowrap">2.08</span> | <span class="nowrap">13-jun-2019</span> | update of Delta T and minor bug fixes |
| <span class="nowrap">2.09</span> | <span class="nowrap">22-jul-2020</span> | Improved Placidus houses, sidereal ephemerides, planetary magnitudes; minor bug fixes |
| <span class="nowrap">2.10</span> | <span class="nowrap">10-dec-2020</span> | NEW: planetary moons |
| <span class="nowrap">2.10.03</span> | <span class="nowrap">27-aug-2022</span> | Update Moon magnitude |
| <span class="nowrap">2.10.03.final</span> | <span class="nowrap">14-apr-2026</span> | Last release of cumulated bug fixes before SE 3 |
| <span class="nowrap">2.10.04</span> | <span class="nowrap">23-nov-2026</span> | Updated asteroids, new Delta T model, DE441 as default JPL ephemeris, new Windows DLLs |
| <span class="nowrap">3.00</span> | <span class="nowrap">4-dec-2026</span> | SE 3.0 based on JPL ephemeris DE441 |



