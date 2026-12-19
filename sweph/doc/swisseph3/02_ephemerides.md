# Description of the ephemerides

*This chapter describes the data behind the Swiss Ephemeris: the planetary and lunar ephemeris, a compression of JPL DE441, and its precision; the lunar and planetary nodes and apsides; the asteroids; the centres of body and the planetary moons; comets and interstellar objects; fixed stars; hypothetical bodies; and the sidereal zodiac with its ayanamshas.*

## Planetary and lunar ephemerides

### Two ephemerides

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

### Precision of the compressed ephemeris {#precision-of-the-compressed-ephemeris}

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

### The Swiss Ephemeris Compared with the Astronomical Almanac and JPL Horizons

The Swiss Ephemeris reproduces the Astronomical Almanac to the last digit and JPL Horizons to about 1 mas (with the JPL file). Apparent positions differ from Horizons by about 53 mas because Horizons uses older precession and nutation models. Details and test instructions, and a note on the accuracy of the JPL ephemerides themselves: Appendices C and D.

### How a position is computed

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

## Lunar and Planetary Nodes and Apsides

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

## Asteroids

### Which asteroids are available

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

### Discovery, numbers and names

A newly discovered asteroid first receives a provisional designation, such as 2026 AP15. When its orbit is sufficiently well known, the Minor Planet Center (MPC) gives it a number. Only then can it be named. The discoverer may propose a name within ten years after numbering; after that, the WGSBN may assign a name itself. The WGSBN (Working Group Small Body Nomenclature of the International Astronomical Union) votes on the proposals. A name becomes official when it is published in the WGSBN Bulletin, together with a short citation explaining it. Names have at most 16 characters, are written in the Latin script and keep their diacritical marks, e.g. 9605 A Coruña. Names of a commercial nature are not permitted, and political or military persons or events only 100 years after the death or the event.

Most numbered asteroids have no name. Of the 895910 asteroids in our name list of 29 November 2026, 26454 had a name; the others have their provisional designation as their name. Two unnamed asteroids discovered before 1925, when the present system of provisional designations was introduced, have designations beginning with A: 20958 (A900 MA) and 23400 (A913 CF).

New names are published regularly; for example, the WGSBN Bulletin of 30 November 2026 named 26 asteroids. An asteroid file contains the name the asteroid had when the file was computed. For a later name, the Swiss Ephemeris looks in the file [seasnam.txt]{.file}, which lists the number and name or designation of every numbered asteroid. The distribution contains a recent version; users can update it themselves from the MPC list of names (see the programmer's documentation).

*Sources: WGSBN, Minor Planet Naming Guidelines, version 1.1 (22 February 2025), <https://www.wgsbn-iau.org/documentation/NamesAndCitations.pdf>; WGSBN, <https://www.wgsbn-iau.org/>.*

### Where the orbits come from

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

### How the positions are computed

Our program numint3 computes the motion of each asteroid by numerical integration. It goes back to the numerical integrator of the solar system in Stephen L. Moshier’s program DE118i, which Dieter Koch adapted for the Swiss Ephemeris from 1996 on.

The program starts from the orbit at the date for which the elements are given and integrates step by step backward to 3000 BCE (1500 for short files) and forward to 3000 CE (2100). It takes into account:

-   the attraction of the Sun, the planets, the Moon and Pluto, with their positions from JPL’s planetary ephemeris DE441;

-   the attraction of the 16 most massive asteroids (Ceres, Pallas, Vesta, Juno, Hygiea, Davida, Interamnia, Europa, Sylvia, Eunomia, Psyche, Camilla, Thisbe, Iris, Euphrosyne, Cybele), with their positions and masses from JPL;

-   the effects of general relativity.

The step size depends on how close the asteroid comes to the Sun: from 8 days for distant bodies down to 3 hours for those that come closest. The results are then compressed into the files, using the same method as for the planets.

**Why 16 asteroids?** JPL Horizons, the reference that most people use to check asteroid positions, works with exactly these 16 asteroids. Our positions are therefore computed in the same way as those of Horizons and can be checked against them. In tests we also computed asteroids with all 343 main-belt asteroids of JPL’s planetary ephemeris. Over 1500 to 2100 this moved the positions of typical asteroids by about 2 arcseconds (as seen from the Sun).

**Distant bodies.** For Kuiper Belt objects, the other large Kuiper Belt objects (such as Eris, Haumea or Makemake) matter more than the main-belt asteroids. Between 3000 BCE and 3000 CE they change the positions by up to 10 arcseconds. Between 1920 and 2050 their effect is below 0.02 arcsecond. Horizons does not include them either. We may add them later for distant bodies, together with further large Kuiper Belt objects whose orbits become well established.

Files made before November 2026 were computed with only Ceres, Pallas and Vesta as perturbing asteroids. They are replaced as the asteroids are recomputed.

### How accurate the positions are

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

### Chaotic orbits and time limits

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

### Ceres, Pallas, Juno, Vesta

Ceres, Pallas, Juno and Vesta are among the 16 asteroids that JPL computed together with its planetary ephemeris DE441 (ephemeris SB441-N16). Since November 2026 their positions in the planetary files sepl\*.se3 are taken directly from this JPL ephemeris and compressed in the same way as the planets. The compressed positions agree with JPL’s to 0.016 arcsecond or better as seen from the Sun, and to 0.03 arcsecond or better as seen from the Earth.

Their positions are available from 2 January 7801 BCE (astronomical year -7800) to 1 January 8400 CE.

Before November 2026 these four asteroids were computed with our own program and only three perturbing asteroids. Between 1600 and 2100 the new positions differ from the old ones by up to 6 arcseconds as seen from the Sun and up to 11 arcseconds as seen from the Earth (both for Vesta); between 1920 and 2050 by up to 1.2 arcseconds as seen from the Sun.

### Chiron

Positions of Chiron can be computed for the time between 675 CE and 4650 CE. Close encounters with Saturn in 720 CE and 4606 CE make its orbit chaotic before and after this period.

Chiron and Pholus are contained in the planetary files sepl\*.se3. In November 2026 both were recomputed with our program numint3, with the 16 perturbing asteroids described above. Between 1600 and 2100 their positions changed by at most 0.06 arcsecond.

Do not rely on earlier Chiron ephemerides supplying a Chiron for Caesar’s, Jesus’ or Buddha’s birth chart. They are meaningless.

### Pholus

Pholus is a minor planet with an orbit similar to Chiron’s. It was discovered in 1992. Because of close encounters with Saturn, its orbit becomes chaotic before 2959 BCE and after 7309 CE.

### Asteroid 99942 Apophis

99942 Apophis is a near-Earth asteroid which will pass the Earth very closely on 13 April 2029. Its ephemeris is made from JPL Horizons data. For the year 2029 there is the additional file 99999942 with a step of 10 minutes (see above).

After the close approach of 2029 its orbit becomes uncertain. With versions of Horizons before November 2026, the ephemeris of Apophis after 2029 depended considerably on the start date and step width one used; as pointed out by Jon Giorgini in a mail to Dieter Koch of 1 April 2020, this variation was smaller than the uncertainty of the orbit. An update of Horizons in November 2026 avoids this problem. We will update the ephemeris of Apophis after the close approach of 2029.

More information on Apophis: <https://www.astro.com/astrowiki/en/Apophis_(asteroid_99942)> (retrieved 28 October 2026)

## Planetary Centers of Body (COB) and Planetary Moons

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

## Comets and Interstellar Objects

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

## Fixed stars and Galactic Center

A database of about 1100 fixed stars and other objects (e.g. the Galactic Center, galaxies) is included in the Swiss Ephemeris, with 1358 entries, as some stars appear under several names. The precision is about 0.001".

This database was originally based on the star catalogue of Steve Moshier. It was improved in 1999 by Valentin Abramov, Tartu, Estonia. He reordered the stars by constellation, added some stars, many names and alternative spellings of names.

In Jan. 2018 (version 2.07), the fixed stars file [sefstars.txt]{.file} was last updated with data from the SIMBAD database.

Since release 3.02.00 the data of [sefstars.txt]{.file} and of [seorbel.txt]{.file} (the "hypothetical" bodies, see below) are built into the library, so that fixed stars and these bodies work without data files. The two files are in the folder ephe/optional of the distribution; a copy in the ephemeris path is needed only to change the data or to add your own stars and bodies, and it has priority over the built-in data.

## "Hypothetical" bodies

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

## Sidereal Ephemerides for Astrology

### The problem of defining the zodiac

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

### The ayanamshas of the Swiss Ephemeris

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

### Conclusions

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

### More benefits from our new sidereal algorithms: standard equinoxes and precession-corrected transits {#sid-std-equinox}

Method no. 3, the transformation to the ecliptic of t0, opens two more possibilities:

You can compute positions referred to any equinox, 2000, 1950, 1900, or whatever you want. This is sometimes useful when Swiss Ephemeris data ought to be compared with astronomical data, which are often referred to a standard equinox.

There are predefined sidereal modes for these standard equinoxes:

18\) J2000

19\) J1900

20\) B1950

Moreover, it is possible to compute precession-corrected transits or synastries with very high precision. An astrological transit is defined as the passage of a planet over the position in your birth chart. Usually, astrologers assume that tropical positions on the ecliptic of the transit time have to be compared with the positions on the tropical ecliptic of the birth date. But it has been argued by some people that a transit would have to be referred to the ecliptic of the birth date. With the new Swiss Ephemeris algorithm (method no. 3) it is possible to compute the positions of the transit planets referred to the ecliptic of the birth date, i.e. the so-called precession-corrected transits. This is more precise than just correcting for the precession in longitude (see details in the programmer\'s documentation swephprg3.pdf, chapter "Sidereal mode functions").

