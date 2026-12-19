# Sidereal Time, Ascendant, MC, Houses, Vertex

*This chapter describes sidereal time, the 25 house systems of the Swiss Ephemeris (with a table of their codes), the Vertex, the East Point and related points, house cusps beyond the polar circles, and the house position and the Gauquelin sector of a planet.*

The Swiss Ephemeris package also includes a function that computes the Ascendant, the MC, the houses, the Vertex, and the Equatorial Ascendant (sometimes called \"East Point\").

## Sidereal Time

*Note:* sidereal time is a measure of time, based on the rotation of the Earth, and is needed for the calculation of the houses. It has nothing to do with the sidereal zodiac or with sidereal ephemerides (see [Sidereal Ephemerides for Astrology](#sidereal-ephemerides-for-astrology)).

The Swiss Ephemeris uses sidereal time based on the IAU2006/2000 precession/nutation model.

As this solution is not good for the whole time range of JPL Ephemeris DE441, we only use it between 1850 and 2050. Outside this period, we use a solution based on the long term precession model Vondrak 2011, nutation IAU2000 and the mean motion of the Earth according to Simon & alii 1994. To make the function continuous we add some constant values to our long-term function before 1850 and after 2050.

Vondrak/Capitaine/Wallace, \"New precession expressions, valid for long time intervals\", in A&A 534, A22(2011).

Simon & alii, \"Precession formulae and mean elements for the Moon and the Planets\", A&A 282 (1994), p. 675/678.

## Astrological House Systems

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

### Placidus {#hs-placidus}

This system is named after the Italian monk Placidus de Titis (1590-1668). The cusps are defined by divisions of semidiurnal and seminocturnal arcs. The 11th cusp is the point on the ecliptic that has completed 2/3 of its semidiurnal arc, the 12th cusp the point that has completed 1/3 of it. The 2nd cusp has completed 2/3 of its seminocturnal arc, and the 3rd cusp 1/3.

### Koch/GOH {#hs-koch}

This system is called after the German astrologer Walter Koch (1895-1970). Actually it was invented by Fiedrich Zanzinger and Heinz Specht, but it was made known by Walter Koch. In German-speaking countries, it is also called the \"Geburtsorthäusersystem\" (GOHS), i.e. the \"Birth place house system\". Walter Koch thought that this system was more related to the birth place than other systems, because all house cusps are computed with the \"polar height of the birth place\", which has the same value as the geographic latitude.

This argumentation shows actually a poor understanding of celestial geometry. With the Koch system, the house cusps are actually defined by horizon lines at different times. To calculate the cusps 11 and 12, one can take the time it took the MC degree to move from the horizon to the culmination, divide this time into three and see what ecliptic degree was on the horizon at the thirds. There is no reason why this procedure should be more related to the birth place than other house methods.

### Regiomontanus {#hs-regio}

Named after the Johannes Müller (called \"Regiomontanus\", because he stemmed from Königsberg) (1436-1476).

The equator is divided into 12 equal parts and great circles are drawn through these divisions and the north and south points on the horizon. The intersection points of these circles with the ecliptic are the house cusps.

### Campanus {#hs-campanus}

Named after Giovanni di Campani (1233-1296).

The vertical great circle from east to west is divided into 12 equal parts and great circles are drawn through these divisions and the north and south points on the horizon. The intersection points of these circles with the ecliptic are the house cusps.

### Equal Systems {#hs-equal}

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

### Porphyry Houses and Related House Systems {#hs-porphyry}

#### Porphyry Houses {-}

Each quadrants is trisected in three equal parts on the ecliptic.

#### Sripati Houses {-}

This is a traditional Indian house system. In a first step, Porphyry houses are calculated. The cusps of each new house will be the midpoint between the last and the current. So house 1 will be equal to:

> H1\' = (H1 - H12) / 2 + H12
>
> H2\' = (H2 - H1) / 2 + H1

And so on.

### Axial rotation systems {#hs-axial}

#### Meridian system {-}

The equator is partitioned into 12 equal parts starting from the ARMC. Then the ecliptic points are computed that have these divisions as their right ascension. Note: The ascendant is different from the 1st house cusp.

#### Carter's poli-equatorial houses {-}

The equator is partitioned into 12 equal parts starting from the right ascension of the ascendant. Then the ecliptic points are computed that have these divisions as their right ascension. Note: The MC is different from the 10th house cusp.

The prefix "poli-" might stand for "polar". (Speculation by DK.)

Carter's own words:

"\...the houses are demarcated by circles passing through the celestial poles and dividing the equator into twelve equal arcs, the cusp of the 1st house passing through the ascendant. This system, therefore, agrees with the natural rotation of the heavens and also produces, as the Ptolemaic (equal) does not, distinctive cusps for each house \..."

-   Charles Carter (1947, 2nd ed. 1978) Essays on the Foundations of Astrology. Theosophical Publishing House, London. p. 158-159.

-   <http://www.exeterastrologygroup.org.uk/2014/12/charles-carters-forgotten-house-system.html> retrieved 6 April 2026

### The Morinus system {#hs-morinus}

The equator is divided into 12 equal parts starting from the ARMC. The resulting 12 points on the equator are transformed into ecliptic coordinates. Note: The Ascendant is different from the 1st cusp, and the MC is different from the 10th cusp.

### Horizontal system {#hs-horizon}

The house cusps are defined by division of the horizon into 12 directions. The first house cusp is not identical with the Ascendant but is located precisely in the east.

### The Polich-Page ("topocentric") system {#hs-polich}

This system was introduced in 1961 by Wendel Polich and A.P. Nelson Page. Its construction is rather abstract: The tangens of the polar height of the 11th house is the tangens of the geo. latitude divided by 3. (2/3 of it are taken for the 12th house cusp.) The philosophical reasons for this algorithm are obscure. Nor is this house system more "topocentric" (i.e. birth-place-related) than any other house system. (c.f. the misunderstanding with the "birth place system".) The "topocentric" house cusps are close to Placidus house cusps except for high geographical latitudes. It also works for latitudes beyond the polar circles, wherefore some consider it to be an improvement of the Placidus system. However, the striking philosophical idea behind Placidus, i.e. the division of diurnal and nocturnal arcs of points of the zodiac, is completely abandoned.

### Alcabitus system {#hs-alcabitius}

A method of house division which first appears with the Hellenistic astrologer Rhetorius (500 A.D.) but is named after Alcabitius, an Arabic astrologer, who lived in the 10th century A.D. This is the system used in a few remaining examples of ancient Greek horoscopes.

The MC and ASC are the 10th- and 1st- house cusps. The remaining cusps are determined by the trisection of the semidiurnal and seminocturnal arcs of the ascendant, measured on the celestial equator. The houses are formed by great circles that pass through these trisection points and the celestial north and south poles.

### Gauquelin sectors {#hs-gauquelin}

This is the "house" system used by the Gauquelin and their epigones and critics in statistical investigations in Astrology. Basically, it is identical with the Placidus house system, i.e. diurnal and nocturnal arcs of ecliptic points or planets are subdivided. There are a couple of differences, though.

-   Up to 36 "sectors" (or house cusps) are used instead of 12 houses.

-   The sectors are counted in clockwise direction.

-   There are so-called plus (+) and minus (--) zones. The plus zones are the sectors that turned out to be significant in statistical investigations, e.g. many top sportsmen turned out to have their Mars in a plus zone. The plus sectors are the sectors 36 -- 3, 9 -- 12, 19 -- 21, 28 -- 30.

-   More sophisticated algorithms are used to calculate the exact house position of a planet (see chapters 6.4 and 6.5 on house positions and Gauquelin sector positions of planets).

### Krusinski/Pisa/Goelzer system {#hs-kpg}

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

### APC house system {#hs-apc}

This house system was introduced by the Dutch astrologer L. Knegt and is used by the Dutch Werkgemeenschap van Astrologen (WvA, also known as "Ram school").

The parallel of declination that goes through the ascendant is divided in six equal parts both above and below the horizon. Position circles through the north and the south point on the horizon are drawn through the division points. The house cusps are where the position circles intersect the ecliptic.

**Note**, the house cusps 11, 12, 2, and 3 are not exactly opposite the cusps 5, 6, 8, and 9.

### Sunshine house system {#hs-sunshine}

This house system was invented by Bob Makransky and published in 1988 in his book *Primary Directions. A Primer of Calculation* (free download: <https://archive.org/details/bob-makransky-primary-directions-a-primer-of-calculations-i> retrieved 6 April 2026 ).

The diurnal and nocturnal arcs of the Sun are trisected, and great circles are drawn through these trisection points and the north and the south point on the horizon. The intersection points of these great circles with the ecliptic are the house cusps. Note that the cusps 11, 12, 2, and 3 are not in exact opposition to the cusps 5, 6, 8, and 9.

For the polar region and during times where the Sun does not rise or set, the diurnal and nocturnal arc are assumed to be either 180° or 0°. If the diurnal arc is 0°, the house cusps 8 -- 12 coincide with the meridian. If the nocturnal arc is 0°, the cusps 2 -- 6 coincide with the meridian. As with the closely related Regiomontanus system, an MC below the horizon and IC above the horizon are exchanged.

### Pullen house systems {#hs-pullen}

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

### Savard-A house system {#hs-savard}

This house system was described by John Savard (in 2002 or earlier), who attributed it to Albategnius (al-Battani). Al-Battani does not describe it; the house system in his work is the one known today as Alcabitius. Experts in historical house systems could not identify an older source, so it is most likely a modern invention (discussion on the Swiss Ephemeris mailing list, June 2021, <https://groups.io/g/swisseph/message/10105> and the following messages).

The construction is similar to Campanus. Campanus divides the prime vertical between the East point and the zenith into three equal arcs of 30°; the great circles through the north and south points of the horizon and through these division points intersect the ecliptic at the cusps of houses 11 and 12. In the Savard-A system, for a geographic latitude φ, the circle parallel to the equator at 2/3 φ intersects the prime vertical at the point for house 11, and the circle at 1/3 φ at the point for house 12. From there it proceeds like Campanus. At high latitudes the system approaches Campanus.

## Vertex, Antivertex, East Point and Equatorial Ascendant etc.

The *Vertex* is the point of the ecliptic that is located precisely in western direction. The *Antivertex* is the opposition point and indicates the precise east in the horoscope. It is identical to the 1st house cusp in the horizon house system.

There is a lot of confusion about this, because there is also another point which is called the \"East Point\" but is usually not located in the east. In celestial geometry, the expression \"East Point\" means the point on the horizon which is in precise eastern direction. The equator goes through this point as well, at a right ascension which is equal to ARMC + 90 degrees. On the other hand, what some astrologers call the \"East Point\" is the point on the ecliptic whose right ascension is equal to ARMC + 90 (i.e. the right ascension of the horizontal East Point). This point can deviate from eastern direction by 23.45 degrees, the amount of the ecliptic obliquity. For this reason, the term \"East Point\" is not very well-chosen for this ecliptic point, and some astrologers (M. Munkasey) prefer to call it the *Equatorial Ascendant*, because it is identical to the Ascendant at a geographical latitude 0.

The Equatorial Ascendant is identical to the first house cusp of the *axial rotation system*.

**Note**: If a projection of the horizontal East Point on the ecliptic is wanted, it might seem more reasonable to use a projection rectangular to the ecliptic, not rectangular to the equator as is done by the users of the \"East Point\". The planets, as well, are not projected on the ecliptic in a right angle to the ecliptic.

The Swiss Ephemeris supports three more points connected with the house and angle calculation. They are part of Michael Munkasey\'s system of the *8 Personal Sensitive Points* (PSP). The PSP include the *Ascendant*, the *MC*, the *Vertex*, the *Equatorial Ascendant*, the *Aries Point*, the *Lunar Node*, and the *\"Co-Ascendant\"* and the *\"Polar Ascendant\"*.

The term *\"Co-Ascendant\"* seems to have been **invented twice** by two different people, and it **can mean two different things**. The one \"Co-Ascendant\" was invented by Walter Koch. To calculate it, one has to take the ARIC as an ARMC and compute the corresponding Ascendant for the birth place. The \"Co-Ascendant\" is then the opposition to this point.

The second \"Co-Ascendant\" stems from Michael Munkasey. It is the Ascendant computed for the natal ARMC and a latitude which has the value 90° - birth_latitude.

The \"Polar Ascendant\" finally was introduced by Michael Munkasey. It is the opposition point of Walter Koch\'s version of the \"Co-Ascendant\". However, the \"Polar Ascendant\" is not the same as an Ascendant computed for the birth time and one of the geographic poles of the Earth. At the geographic poles, the Ascendant is always 0 Aries or 0 Libra. This is not the case for Munkasey\'s \"Polar Ascendant\".

## House cusps beyond the polar circle

Beyond the polar circle, we proceed as follows:

1.  We make sure that the ascendant is always in the eastern hemisphere.

2.  Placidus and Koch house cusps sometimes can, sometimes cannot be computed beyond the polar circles. Even the MC doesn\'t exist always, if one defines it in the Placidus manner. Our function therefore automatically switches to Porphyry houses (each quadrant is divided into three equal parts) and returns a warning.

3.  Beyond the polar circles, the MC is sometimes below the horizon. The geometrical definition of the Campanus and Regiomontanus systems requires in such cases that the MC and the IC are swapped. The whole house system is then oriented in clockwise direction.

There are similar problems with the Vertex and the horizon house system for birth places in the tropics. The Vertex is defined as the point on the ecliptic that is located in precise western direction. The ecliptic east point is the opposition point and is called the Antivertex. Our program code makes sure that the Vertex (and the cusps 11, 12, 1, 2, 3 of the horizon house system) is always located in the western hemisphere. Note that for birthplaces on the equator the Vertex is always 0 Aries or 0 Libra.

Of course, there are no problems in the calculation of the Equatorial Ascendant for any place on Earth.

*Note that some astrological softwares or house tables may treat polar house cusps differently.*

See also the article "Astrology in polar regions and on the southern hemisphere": <https://www.astro.com/astrologia/in_polar_asc_e.htm>

## House position of a planet

The Swiss Ephemeris also provides a function to compute the house position of a given body. This function can be used either to determine the house number of a planet or to compute its position in a *house horoscope*. (A house horoscope is a chart in which all houses are stretched or compressed to a size of 30 degrees. For unequal house systems, this means that the zodiac is distorted and the signs of the zodiac do not measure 30 degrees.

Note that the actual house position of a planet is not always the one that it seems to be in in an ordinary chart drawing. Because the planets are not always exactly located on the ecliptic, having an ecliptic latitude, they may seemingly be located in the first house, but actually be visible above the horizon. In such a case, our program function will place the body in the 12th (or 11th or 10th) house, depending on the celestial geometry of the house system a the given geographic altitude. However, it is possible to get a house position in the "traditional" way, if one sets the ecliptic latitude to zero.

Although it is not possible to compute Placidus house cusps beyond the polar circle, this function will also provide Placidus house positions for polar regions. The situation is as follows:

The Placidus method works with the semidiurnal and seminocturnal arcs of the planets. Because in higher geographic latitudes some celestial bodies (the ones within the circumpolar circle) never rise or set, such arcs do not exist. To avoid this problem, it has been proposed in such cases to start the diurnal motion of a circumpolar body at its "midnight" culmination and its nocturnal motion at its midday culmination. This procedure seems to have been proposed by Otto Ludwig in 1930. It allows to define a planet\'s house position even if it is within the circumpolar region, and even if you are born in the northernmost settlement of Greenland. However, this does not mean that it be possible to compute ecliptical house cusps for such locations. If one tried that, it would turn out that e.g. an 11th house cusp did not exist, but there were two 12th house cusps.

Note however, that circumpolar bodies may jump from the 7th house directly into the 12th one or from the 1st one directly into the 6th one.

The Walter Koch method, on the other hand, cannot be helped even with this method. For some bodies it may work even beyond the polar circle, but for some it may fail even for latitudes beyond 60 degrees. With fixed stars, it may even fail in central Europe or USA. (Dieter Koch regrets the connection of his name with such a badly defined house system)

Note that Koch planets do strange jumps when they cross the meridian. This is not a computation error but an effect of the awkward definition of this house system. A planet can be east of the meridian but be located in the 9th house, or west of the meridian and in the 10th house. It is possible to avoid this problem or to make Koch house positions agree better with the Huber "hand calculation" method, if one sets the ecliptic latitude of the planets to zero. But this is not more correct from a geometrical point of view.

## Gauquelin sector position of a planet

The calculation of the Gauquelin sector position of a planet is based on the same idea as the Placidus house system, i.e. diurnal and nocturnal arcs of ecliptic points or planets are subdivided.

Three different algorithms have been used by Gauquelin and others to determine the sector position of a planet.

1.  We can take the ecliptic point of the planet (ecliptical latitude ignored) and calculate the fraction of its diurnal or nocturnal arc it has completed

2.  We can take the true planetary position (taking into account ecliptical latitude) for the same calculation.

3.  We can use the exact times for rise and set of the planet to determine the ratio between the time the planet has already spent above (or below) the horizon and its diurnal (or nocturnal) arc. Times of rise and set are defined by the appearance or disappearance of the center of the planet's disks.

All three methods are supported by the Swiss Ephemeris.

Methods 1 and 2 also work for polar regions. The Placidus algorithm is used, and the Otto Ludwig method applied with circumpolar bodies. I.e. if a planet does not have a rise and set, the "midnight" and "midday" culminations are used to define its semidiurnal and seminocturnal arcs.

With method 3, we don't try to do similar. Because planets do not culminate exactly in the north or south, a planet can actually rise on the western part of the horizon in high geographic latitudes. Therefore, it does not seem appropriate to use meridian transits as culmination times. On the other hand, true culmination times are not always available. E.g. close to the geographic poles, the Sun culminates only twice a year.

